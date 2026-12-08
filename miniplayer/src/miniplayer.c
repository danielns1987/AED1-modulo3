#include "miniplayer.h"
#include "lse.h"
#include "musica.h"
#include "player.h"
#include "persistencia.h"

#include <errno.h>
#include <limits.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define TAM_ENTRADA 256
#define ARQUIVO_PADRAO "biblioteca.txt"

void miniplayer_exibir_apresentacao(void) {
    puts("MiniPlayer — projeto progressivo ICC002");
}

/* ------------------------------------------------------------------ */
/* Sessao: a biblioteca POSSUI as musicas; o player so EMPRESTA        */
/* referencias. Por isso o player e sempre destruido antes.            */
/* ------------------------------------------------------------------ */
typedef struct {
    t_lse *biblioteca;
    t_player *player;
} t_sessao;

/* ------------------------------------------------------------------ */
/* Entrada de dados                                                    */
/* ------------------------------------------------------------------ */

/* Mostra o prompt e le uma linha (sem o '\n'). Retorna 0 em EOF.
   Linha maior que o buffer e descartada por inteiro e devolvida vazia
   (os validadores a rejeitam), sem deixar restos para o proximo comando. */
static int perguntar(const char *msg, char *buf, size_t cap) {
    fputs(msg, stdout);
    fflush(stdout);

    if (fgets(buf, (int)cap, stdin) == NULL) {
        buf[0] = '\0';
        return 0;
    }

    size_t n = strlen(buf);
    if (n > 0 && buf[n - 1] == '\n') {
        buf[--n] = '\0';
        if (n > 0 && buf[n - 1] == '\r') buf[--n] = '\0';
        return 1;
    }

    /* sem '\n': ou a linha excede o buffer, ou o EOF veio no meio dela */
    int ch;
    int excedeu = 0;
    while ((ch = fgetc(stdin)) != EOF && ch != '\n') excedeu = 1;
    if (excedeu) {
        puts("Entrada longa demais; ignorada.");
        buf[0] = '\0';
    }
    return 1;
}

/* Inteiro decimal com sinal opcional, sem lixo, dentro do intervalo de int. */
static int ler_int(const char *s, int *saida) {
    while (*s == ' ' || *s == '\t') s++;
    if (*s == '\0') return 0;

    errno = 0;
    char *fim;
    long v = strtol(s, &fim, 10);
    if (fim == s || errno == ERANGE) return 0;
    while (*fim == ' ' || *fim == '\t') fim++;
    if (*fim != '\0') return 0;
    if (v < INT_MIN || v > INT_MAX) return 0;

    *saida = (int)v;
    return 1;
}

/* Mesmas regras que biblioteca_salvar exige: 1..79 bytes, sem ';' CR LF.
   Assim, tudo que o usuario cadastra consegue ser salvo depois. */
static int texto_aceito(const char *s) {
    size_t n = strlen(s);
    if (n < 1 || n > 79) return 0;
    return strpbrk(s, ";\r\n") == NULL;
}

/* ------------------------------------------------------------------ */
/* Percursos (lse_percorrer so entrega a carga: contexto estatico)     */
/* ------------------------------------------------------------------ */
typedef struct {
    int posicao;        /* contador 1-based */
    int alvo;           /* posicao procurada (musica_na_posicao) */
    t_musica *achada;
    int filtrar;        /* 1 = listar so o id abaixo */
    int id;
    int exibidas;
} t_ctx;

static t_ctx ctx;

static void cb_posicao(void *carga) {
    ctx.posicao++;
    if (ctx.posicao == ctx.alvo) ctx.achada = carga;
}

static void cb_listar(void *carga) {
    const t_musica *m = carga;
    ctx.posicao++;
    if (ctx.filtrar && m->id != ctx.id) return;
    printf("%3d | id=%d | %s | %s | %d:%02d\n", ctx.posicao, m->id, m->titulo,
           m->artista, m->duracao / 60, m->duracao % 60);
    ctx.exibidas++;
}

static t_musica *musica_na_posicao(const t_lse *biblioteca, int pos) {
    if (pos < 1) return NULL;
    memset(&ctx, 0, sizeof ctx);
    ctx.alvo = pos;
    lse_percorrer(biblioteca, cb_posicao);
    return ctx.achada;
}

static int cmp_id(const void *carga, const void *chave) {
    const t_musica *m = carga;
    int id = *(const int *)chave;
    return (m->id > id) - (m->id < id);
}

/* ------------------------------------------------------------------ */
/* Comandos                                                            */
/* ------------------------------------------------------------------ */

static void mostrar_musica(const char *rotulo, const t_musica *m) {
    if (m == NULL) {
        printf("%s: (nenhuma)\n", rotulo);
        return;
    }
    printf("%s: id=%d | %s | %s | %d:%02d\n", rotulo, m->id, m->titulo,
           m->artista, m->duracao / 60, m->duracao % 60);
}

static void cmd_cadastrar(t_sessao *s) {
    char buf[TAM_ENTRADA], titulo[TAM_ENTRADA], artista[TAM_ENTRADA];
    int id, duracao;

    if (!perguntar("ID: ", buf, sizeof buf) || !ler_int(buf, &id)) {
        puts("ID invalido.");
        return;
    }
    if (lse_buscar(s->biblioteca, &id, cmp_id) != NULL) {
        puts("Ja existe musica com esse ID. Cadastro recusado.");
        return;
    }
    if (!perguntar("Titulo: ", titulo, sizeof titulo) || !texto_aceito(titulo)) {
        puts("Titulo invalido (1 a 79 caracteres, sem ';').");
        return;
    }
    if (!perguntar("Artista: ", artista, sizeof artista) || !texto_aceito(artista)) {
        puts("Artista invalido (1 a 79 caracteres, sem ';').");
        return;
    }
    if (!perguntar("Duracao (segundos): ", buf, sizeof buf) ||
        !ler_int(buf, &duracao) || duracao < 0) {
        puts("Duracao invalida.");
        return;
    }

    t_musica *m = musica_criar(id, titulo, artista, duracao);
    if (m == NULL) {
        puts("Falha de memoria ao criar a musica.");
        return;
    }
    if (!lse_inserir_fim(s->biblioteca, m)) {
        musica_destruir(m);   /* ainda nao pertence a lista */
        puts("Falha ao inserir na biblioteca.");
        return;
    }
    puts("Musica cadastrada.");
}

static void cmd_listar(const t_sessao *s) {
    if (lse_tamanho(s->biblioteca) <= 0) {
        puts("Biblioteca vazia.");
        return;
    }
    memset(&ctx, 0, sizeof ctx);
    lse_percorrer(s->biblioteca, cb_listar);
}

/* Localiza por ID. Se houver IDs duplicados (possivel em arquivo carregado)
   todas as ocorrencias sao exibidas com a POSICAO; a posicao distingue. */
static void cmd_localizar(const t_sessao *s) {
    char buf[TAM_ENTRADA];
    int id;

    if (!perguntar("ID a localizar: ", buf, sizeof buf) || !ler_int(buf, &id)) {
        puts("ID invalido.");
        return;
    }
    memset(&ctx, 0, sizeof ctx);
    ctx.filtrar = 1;
    ctx.id = id;
    lse_percorrer(s->biblioteca, cb_listar);
    if (ctx.exibidas == 0) puts("Nenhuma musica com esse ID.");
    else if (ctx.exibidas > 1) puts("Atencao: ID duplicado; use a posicao para selecionar.");
}

static t_musica *pedir_musica(const t_sessao *s) {
    char buf[TAM_ENTRADA];
    int pos;

    if (!perguntar("Posicao na biblioteca (veja 'Listar'): ", buf, sizeof buf) ||
        !ler_int(buf, &pos)) {
        puts("Posicao invalida.");
        return NULL;
    }
    t_musica *m = musica_na_posicao(s->biblioteca, pos);
    if (m == NULL) puts("Nao existe musica nessa posicao.");
    return m;
}

static void cmd_selecionar(t_sessao *s) {
    t_musica *m = pedir_musica(s);
    if (m == NULL) return;
    if (player_reproduzir(s->player, m)) mostrar_musica("Tocando", m);
    else puts("Falha ao selecionar a musica.");
}

static void cmd_enfileirar(t_sessao *s) {
    t_musica *m = pedir_musica(s);
    if (m == NULL) return;
    if (player_enfileirar(s->player, m)) mostrar_musica("Enfileirada", m);
    else puts("Falha ao enfileirar.");
}

static void cmd_consumir(t_sessao *s) {
    if (player_proxima(s->player) == NULL) {
        puts("Fila vazia.");
        return;
    }
    if (player_proximo(s->player)) mostrar_musica("Tocando", player_atual(s->player));
    else puts("Falha ao avancar na fila; estado preservado.");
}

static void cmd_anterior(t_sessao *s) {
    if (player_anterior(s->player)) mostrar_musica("Tocando", player_atual(s->player));
    else puts("Nao ha musica anterior.");
}

static void cmd_avancar(t_sessao *s) {
    if (player_avancar(s->player)) mostrar_musica("Tocando", player_atual(s->player));
    else puts("Nao ha musica para avancar.");
}

static void pedir_caminho(char *caminho, size_t cap) {
    char buf[TAM_ENTRADA];
    perguntar("Arquivo [" ARQUIVO_PADRAO "]: ", buf, sizeof buf);
    snprintf(caminho, cap, "%s", buf[0] == '\0' ? ARQUIVO_PADRAO : buf);
}

static void cmd_salvar(const t_sessao *s) {
    char caminho[TAM_ENTRADA];
    pedir_caminho(caminho, sizeof caminho);
    if (biblioteca_salvar(s->biblioteca, caminho)) printf("Biblioteca salva em %s.\n", caminho);
    else puts("Falha ao salvar (registro invalido ou erro de arquivo). Sessao mantida.");
}

/* Prepara TUDO antes de trocar: se qualquer passo falhar, a sessao antiga
   continua intacta. Na troca, o player antigo morre antes da biblioteca. */
static void cmd_carregar(t_sessao *s) {
    char caminho[TAM_ENTRADA];
    pedir_caminho(caminho, sizeof caminho);

    t_lse *nova = biblioteca_carregar(caminho);
    if (nova == NULL) {
        puts("Falha ao carregar (arquivo ausente ou invalido). Sessao preservada.");
        return;
    }
    t_player *novo_player = player_criar();
    if (novo_player == NULL) {
        lse_destruir(nova, musica_destruir);
        puts("Falha de memoria ao criar o player. Sessao preservada.");
        return;
    }

    player_destruir(s->player);
    lse_destruir(s->biblioteca, musica_destruir);
    s->player = novo_player;
    s->biblioteca = nova;
    printf("Biblioteca carregada de %s (%d musica(s)); player reiniciado.\n",
           caminho, lse_tamanho(nova));
}

static void exibir_menu(void) {
    puts("\n=== MiniPlayer ===");
    puts(" 1) Cadastrar musica      2) Listar biblioteca   3) Localizar por ID");
    puts(" 4) Selecionar (tocar)    5) Musica atual        6) Enfileirar");
    puts(" 7) Proxima da fila       8) Consumir fila       9) Anterior");
    puts("10) Avancar              11) Salvar             12) Carregar");
    puts(" 0) Sair");
}

int miniplayer_executar(void) {
    t_sessao s;
    s.biblioteca = lse_criar();
    s.player = player_criar();
    if (s.biblioteca == NULL || s.player == NULL) {
        puts("Erro: sem memoria para iniciar a sessao.");
        player_destruir(s.player);
        lse_destruir(s.biblioteca, musica_destruir);
        return 1;
    }

    miniplayer_exibir_apresentacao();

    char buf[TAM_ENTRADA];
    for (;;) {
        exibir_menu();
        if (!perguntar("> ", buf, sizeof buf)) break;   /* EOF encerra com limpeza */

        int op;
        if (!ler_int(buf, &op)) {
            puts("Opcao invalida.");
            continue;
        }
        if (op == 0) break;

        switch (op) {
            case 1:  cmd_cadastrar(&s); break;
            case 2:  cmd_listar(&s); break;
            case 3:  cmd_localizar(&s); break;
            case 4:  cmd_selecionar(&s); break;
            case 5:  mostrar_musica("Atual", player_atual(s.player)); break;
            case 6:  cmd_enfileirar(&s); break;
            case 7:  mostrar_musica("Proxima", player_proxima(s.player)); break;
            case 8:  cmd_consumir(&s); break;
            case 9:  cmd_anterior(&s); break;
            case 10: cmd_avancar(&s); break;
            case 11: cmd_salvar(&s); break;
            case 12: cmd_carregar(&s); break;
            default: puts("Opcao invalida."); break;
        }
    }

    /* Player primeiro (so empresta), biblioteca depois (dona das musicas). */
    player_destruir(s.player);
    lse_destruir(s.biblioteca, musica_destruir);
    puts("Ate logo.");
    return 0;
}
