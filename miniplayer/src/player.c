#include <stdlib.h>
#include "player.h"
#include "musica.h"
#include "pilha.h"
 
typedef struct player{
    t_musica *atual;
    t_pilha *historico;
    t_pilha *avanco;
} t_player;
 
 
t_player *player_criar(void){
    t_player *p = malloc(sizeof(t_player));
    if (p == NULL) {
        return NULL;
    }
    p->atual = NULL;
    p->historico = pilha_criar();
    p->avanco = pilha_criar();
    if (p->historico == NULL || p->avanco == NULL) {
        player_destruir(p);   /* pilha_destruir aceita NULL */
        return NULL;
    }
    return p;
}
 
 
int player_reproduzir(t_player *p, t_musica *m){
    if ((p == NULL) || (m == NULL)){
        return 0;
    }
 
    /* Mesma referencia: sucesso sem alteracao (preserva o avanco). */
    if (p->atual == m) {
        return 1;
    }
 
    /* Primeiro empilha; se falhar, nada foi alterado. */
    if (p->atual != NULL) {
        if (!pilha_empilhar(p->historico, p->atual)) {
            return 0;
        }
    }
 
    /* Esvazia o avanco por inteiro (NULL nunca e armazenado). */
    while (pilha_desempilhar(p->avanco) != NULL) {
    }
 
    p->atual = m;
    return 1;
}
 
 
int player_anterior(t_player *p){
    if (p == NULL || p->atual == NULL) {
        return 0;
    }
 
    t_musica *destino = pilha_topo(p->historico);   /* consulta antes de remover */
    if (destino == NULL) {
        return 0;                                   /* historico vazio */
    }
 
    if (!pilha_empilhar(p->avanco, p->atual)) {
        return 0;                                   /* estado intacto */
    }
 
    pilha_desempilhar(p->historico);                /* efetiva a transferencia */
    p->atual = destino;
    return 1;
}
 
 
int player_avancar(t_player *p){
    if (p == NULL || p->atual == NULL) {
        return 0;
    }
 
    t_musica *destino = pilha_topo(p->avanco);
    if (destino == NULL) {
        return 0;
    }
 
    if (!pilha_empilhar(p->historico, p->atual)) {
        return 0;
    }
 
    pilha_desempilhar(p->avanco);
    p->atual = destino;
    return 1;
}
 
 
t_musica *player_atual(const t_player *p){
    if (p == NULL) {
        return NULL;
    }
 
    return p->atual;
}
 
 
void player_destruir(t_player *p){
    if (p == NULL)
        return;
 
    pilha_destruir(p->historico, NULL);
    pilha_destruir(p->avanco, NULL);
    free(p);
}
 