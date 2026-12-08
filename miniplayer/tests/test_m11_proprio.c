/* Teste proprio M11: casos NAO cobertos pelo teste fornecido.
   Compilar sem NDEBUG (asserts ativos). */
#include <assert.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "lse.h"
#include "musica.h"
#include "player.h"
#include "persistencia.h"

#define ARQ "m11_proprio_tmp.txt"

static void escrever_arquivo(const char *conteudo) {
    FILE *f = fopen(ARQ, "wb");
    assert(f != NULL);
    fputs(conteudo, f);
    fclose(f);
}

/* 1) IDs duplicados e ordem sobrevivem ao salvar/carregar. */
static void teste_roundtrip_com_duplicatas(void) {
    t_lse *b = lse_criar();
    assert(b != NULL);
    assert(lse_inserir_fim(b, musica_criar(1, "Alfa", "Ana", 60)));
    assert(lse_inserir_fim(b, musica_criar(2, "Beta", "Bia", 125)));
    assert(lse_inserir_fim(b, musica_criar(1, "Alfa (remix)", "Caio", 0)));

    assert(biblioteca_salvar(b, ARQ) == 1);
    lse_destruir(b, musica_destruir);

    t_lse *c = biblioteca_carregar(ARQ);
    assert(c != NULL);
    assert(lse_tamanho(c) == 3);

    t_musica *p1 = lse_primeiro(c);
    assert(p1->id == 1 && strcmp(p1->titulo, "Alfa") == 0);
    assert(strcmp(p1->artista, "Ana") == 0 && p1->duracao == 60);

    /* remove na ordem e confere as duas outras (e o duplicado por ultimo) */
    t_musica *removida = lse_remover_inicio(c);
    assert(removida == p1);
    musica_destruir(removida);
    t_musica *p2 = lse_remover_inicio(c);
    assert(p2->id == 2 && strcmp(p2->titulo, "Beta") == 0 && p2->duracao == 125);
    musica_destruir(p2);
    t_musica *p3 = lse_remover_inicio(c);
    assert(p3->id == 1 && strcmp(p3->titulo, "Alfa (remix)") == 0 && p3->duracao == 0);
    musica_destruir(p3);
    assert(lse_tamanho(c) == 0);
    lse_destruir(c, musica_destruir);
    remove(ARQ);
}

/* 2) Arquivos invalidos: carregar devolve NULL, sem travar. */
static void teste_arquivos_invalidos(void) {
    const char *ruins[] = {
        "1;Titulo;Artista\n",              /* campo ausente */
        "1;Titulo;Artista;10;extra\n",     /* campo extra */
        "abc;Titulo;Artista;10\n",         /* id nao numerico */
        "1;Titulo;Artista;-5\n",           /* duracao negativa */
        "1;;Artista;10\n",                 /* titulo vazio */
        "1;Titulo;;10\n",                  /* artista vazio */
        "1;Titulo;Artista;10x\n",          /* lixo apos numero */
        "1;T;A;10\n\n",                    /* linha em branco no meio/fim */
        "1;T;A;99999999999\n",             /* estouro de int */
    };
    for (size_t i = 0; i < sizeof ruins / sizeof ruins[0]; i++) {
        escrever_arquivo(ruins[i]);
        assert(biblioteca_carregar(ARQ) == NULL);
    }

    /* primeira linha boa + segunda ruim: tudo ou nada */
    escrever_arquivo("1;Ok;Ok;10\nruim\n");
    assert(biblioteca_carregar(ARQ) == NULL);

    /* arquivo inexistente */
    remove(ARQ);
    assert(biblioteca_carregar(ARQ) == NULL);
    assert(biblioteca_carregar(NULL) == NULL);
    assert(biblioteca_carregar("") == NULL);
}

/* 3) Arquivo de zero bytes = biblioteca vazia valida. */
static void teste_arquivo_vazio(void) {
    escrever_arquivo("");
    t_lse *b = biblioteca_carregar(ARQ);
    assert(b != NULL && lse_tamanho(b) == 0);
    lse_destruir(b, musica_destruir);
    remove(ARQ);
}

/* 4) Salvar com registro invalido falha e NAO trunca o arquivo anterior. */
static void teste_salvar_invalido_preserva_arquivo(void) {
    escrever_arquivo("7;Antigo;Artista;30\n");

    t_lse *b = lse_criar();
    assert(b != NULL);
    t_musica *m = musica_criar(9, "Tem;ponto", "Artista", 10);
    assert(m != NULL);
    assert(lse_inserir_fim(b, m));
    assert(biblioteca_salvar(b, ARQ) == 0);
    lse_destruir(b, musica_destruir);

    t_lse *c = biblioteca_carregar(ARQ);
    assert(c != NULL && lse_tamanho(c) == 1);
    t_musica *antiga = lse_primeiro(c);
    assert(antiga->id == 7 && strcmp(antiga->titulo, "Antigo") == 0);
    lse_destruir(c, musica_destruir);
    remove(ARQ);
}

/* 5) Bordas do player: vazio, NULL, mesma referencia, avanco invalidado. */
static void teste_bordas_do_player(void) {
    t_player *p = player_criar();
    assert(p != NULL);
    t_musica *a = musica_criar(1, "A", "X", 1);
    t_musica *b = musica_criar(2, "B", "X", 1);
    t_musica *c = musica_criar(3, "C", "X", 1);
    assert(a && b && c);

    assert(player_atual(p) == NULL);
    assert(player_anterior(p) == 0);
    assert(player_avancar(p) == 0);
    assert(player_proximo(p) == 0);
    assert(player_proxima(p) == NULL);
    assert(player_reproduzir(p, NULL) == 0);
    assert(player_enfileirar(p, NULL) == 0);
    assert(player_reproduzir(NULL, a) == 0);

    assert(player_reproduzir(p, a) == 1);
    assert(player_anterior(p) == 0);          /* sem historico */
    assert(player_reproduzir(p, b) == 1);
    assert(player_anterior(p) == 1 && player_atual(p) == a);

    /* mesma referencia nao apaga o avanco */
    assert(player_reproduzir(p, a) == 1);
    assert(player_avancar(p) == 1 && player_atual(p) == b);

    /* musica nova invalida o avanco */
    assert(player_anterior(p) == 1 && player_atual(p) == a);
    assert(player_reproduzir(p, c) == 1);
    assert(player_avancar(p) == 0 && player_atual(p) == c);

    /* a mesma musica pode aparecer duas vezes na fila */
    assert(player_enfileirar(p, a) == 1);
    assert(player_enfileirar(p, a) == 1);
    assert(player_proximo(p) == 1 && player_atual(p) == a);
    assert(player_proximo(p) == 1);           /* a -> a: mesma ref, sucesso */
    assert(player_proximo(p) == 0);           /* fila vazia */

    player_destruir(p);                       /* player antes das musicas */
    musica_destruir(a);
    musica_destruir(b);
    musica_destruir(c);
}

int main(void) {
    teste_roundtrip_com_duplicatas();
    teste_arquivos_invalidos();
    teste_arquivo_vazio();
    teste_salvar_invalido_preserva_arquivo();
    teste_bordas_do_player();
    puts("test_m11_proprio: OK");
    return 0;
}
