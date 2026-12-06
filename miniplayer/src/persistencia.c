#include "persistencia.h"
#include "musica.h"

#include <errno.h>
#include <limits.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

/* ------------------------------------------------------------------ */
/* Contexto privado do percurso (lse_percorrer so entrega a carga).    */
/* Solucao sequencial: nao reentrante e nao thread-safe.               */
/* Reinicializado a cada chamada de biblioteca_salvar.                 */
/* ------------------------------------------------------------------ */
typedef struct {
    FILE *arquivo;   /* NULL durante a fase de validacao */
    int erro;        /* 1 se algum registro e invalido ou uma escrita falhou */
} t_ctx_salvar;

static t_ctx_salvar ctx_salvar;

/* Texto valido: terminado em '\0' dentro do vetor, 1..79 bytes,
   sem ';', CR ou LF (o NUL embutido e impossivel apos o primeiro '\0'). */
static int texto_valido(const char *s, size_t capacidade) {
    if (memchr(s, '\0', capacidade) == NULL) return 0;
    size_t n = strlen(s);
    if (n < 1 || n > 79) return 0;
    return strpbrk(s, ";\r\n") == NULL;
}

static int musica_valida(const t_musica *m) {
    if (m == NULL) return 0;
    if (!texto_valido(m->titulo, sizeof m->titulo)) return 0;
    if (!texto_valido(m->artista, sizeof m->artista)) return 0;
    if (m->duracao < 0) return 0;
    return 1;
}

static void cb_validar(void *carga) {
    if (ctx_salvar.erro) return;
    if (!musica_valida((const t_musica *)carga)) {
        ctx_salvar.erro = 1;
    }
}

static void cb_escrever(void *carga) {
    if (ctx_salvar.erro) return;
    const t_musica *m = carga;
    if (fprintf(ctx_salvar.arquivo, "%d;%s;%s;%d\n",
                m->id, m->titulo, m->artista, m->duracao) < 0) {
        ctx_salvar.erro = 1;
    }
}

int biblioteca_salvar(const t_lse *biblioteca, const char *caminho) {
    if (biblioteca == NULL || caminho == NULL || caminho[0] == '\0') {
        return 0;
    }

    /* 1) Valida tudo antes de abrir com "w" (nao trunca o arquivo antigo
          se a biblioteca tiver algum registro invalido). */
    ctx_salvar.arquivo = NULL;
    ctx_salvar.erro = 0;
    lse_percorrer(biblioteca, cb_validar);
    if (ctx_salvar.erro) {
        return 0;
    }

    /* 2) Escreve. */
    FILE *arquivo = fopen(caminho, "w");
    if (arquivo == NULL) {
        return 0;
    }

    ctx_salvar.arquivo = arquivo;
    ctx_salvar.erro = 0;
    lse_percorrer(biblioteca, cb_escrever);

    int ok = !ctx_salvar.erro;
    if (ferror(arquivo)) ok = 0;
    if (fclose(arquivo) != 0) ok = 0;

    ctx_salvar.arquivo = NULL;   /* nao deixa ponteiro pendente */
    return ok;
}

/* ------------------------------------------------------------------ */
/* Carregar                                                            */
/* ------------------------------------------------------------------ */

/* Registro valido maximo: 11+1+79+1+79+1+10 = 182 bytes (+2 com CRLF).
   256 comporta qualquer registro valido; linhas maiores sao rejeitadas. */
#define TAM_LINHA 256

typedef enum { LINHA_OK, LINHA_FIM, LINHA_ERRO } t_status_linha;

/* Le uma linha para 'linha' (sem LF e sem um CR final). Conta bytes,
   detecta excesso e NUL embutido. LINHA_FIM so ocorre em EOF sem nenhum
   byte pendente (fim normal, inclusive arquivo de zero bytes). */
static t_status_linha ler_linha(FILE *arquivo, char *linha) {
    size_t n = 0;
    int ch;

    while ((ch = fgetc(arquivo)) != EOF && ch != '\n') {
        if (ch == '\0') return LINHA_ERRO;
        if (n + 1 >= TAM_LINHA) return LINHA_ERRO;   /* reserva o '\0' */
        linha[n++] = (char)ch;
    }

    if (ch == EOF) {
        if (ferror(arquivo)) return LINHA_ERRO;
        if (n == 0) return LINHA_FIM;                /* ultima linha sem LF tem n > 0 */
    }

    if (n > 0 && linha[n - 1] == '\r') n--;          /* CRLF */
    linha[n] = '\0';
    return LINHA_OK;
}

/* Sinal opcional + digitos decimais, sem espacos, consumo integral,
   dentro do intervalo de int. */
static int parse_int(const char *s, int *saida) {
    const char *p = s;
    if (*p == '+' || *p == '-') p++;
    if (*p < '0' || *p > '9') return 0;              /* exige ao menos um digito */

    errno = 0;
    char *fim;
    long v = strtol(s, &fim, 10);
    if (errno == ERANGE || *fim != '\0') return 0;
    if (v < INT_MIN || v > INT_MAX) return 0;

    *saida = (int)v;
    return 1;
}

/* Divide 'linha' (modificada) em exatamente 4 campos, preservando vazios. */
static int separar_campos(char *linha, char *campo[4]) {
    int n = 0;
    campo[n++] = linha;
    for (char *p = linha; *p != '\0'; p++) {
        if (*p == ';') {
            if (n == 4) return 0;                    /* campos extras */
            *p = '\0';
            campo[n++] = p + 1;
        }
    }
    return n == 4;                                   /* campos ausentes */
}

static int texto_carregado_valido(const char *s) {
    size_t n = strlen(s);
    if (n < 1 || n > 79) return 0;
    return strpbrk(s, "\r\n") == NULL;               /* ';' e '\0' ja impossiveis */
}

/* Valida a linha, cria a musica e insere no fim. 1 = sucesso. */
static int processar_linha(char *linha, t_lse *biblioteca) {
    char *campo[4];
    int id, duracao;

    if (!separar_campos(linha, campo)) return 0;
    if (!parse_int(campo[0], &id)) return 0;
    if (!texto_carregado_valido(campo[1])) return 0;
    if (!texto_carregado_valido(campo[2])) return 0;
    if (!parse_int(campo[3], &duracao) || duracao < 0) return 0;

    t_musica *m = musica_criar(id, campo[1], campo[2], duracao);
    if (m == NULL) return 0;

    if (!lse_inserir_fim(biblioteca, m)) {
        musica_destruir(m);                          /* ainda nao pertence a lista */
        return 0;
    }
    return 1;
}

t_lse *biblioteca_carregar(const char *caminho) {
    if (caminho == NULL || caminho[0] == '\0') {
        return NULL;
    }

    FILE *arquivo = fopen(caminho, "r");
    if (arquivo == NULL) {
        return NULL;                                 /* inclui arquivo inexistente */
    }

    t_lse *biblioteca = lse_criar();
    if (biblioteca == NULL) {
        fclose(arquivo);
        return NULL;
    }

    char linha[TAM_LINHA];
    int ok = 1;

    while (ok) {
        t_status_linha st = ler_linha(arquivo, linha);
        if (st == LINHA_FIM) break;
        if (st == LINHA_ERRO) { ok = 0; break; }
        ok = processar_linha(linha, biblioteca);
    }

    if (ferror(arquivo)) ok = 0;
    if (fclose(arquivo) != 0) ok = 0;

    if (!ok) {
        lse_destruir(biblioteca, musica_destruir);   /* lista parcial + suas musicas */
        return NULL;
    }
    return biblioteca;
}