#include "fila.h"
#include "lse.h"
#include <stddef.h>

typedef struct fila {
    t_lse *lista;
} t_fila;


/* M08: implementar apenas delegando para lse_*. */
t_fila *fila_criar(void) {
    t_fila *f = malloc(sizeof(t_fila));
    if (f == NULL)
        return NULL;

    f->lista = lse_criar();
    if (f->lista == NULL)
        return NULL;
        
    return f;
}


int fila_enfileirar(t_fila *f, void *c) {
    if (f == NULL || c == NULL)
        return 0;

    lse_inserir_fim(f, c);

    return 1;
}

void *fila_desenfileirar(t_fila *f) {
    if (f == NULL)
        return;
    
    t_elem *e = lse_remover_inicio(f->lista);
    if (e != NULL)
        return e->carga; //consertar

    return NULL;
}


void *fila_frente(const t_fila *f) {
    
    
    //(void)f; return NULL;
}


void fila_destruir(t_fila *f, void (*d)(void *)) {
    lse_destruir(f->lista, d);
    free(f);
    }
