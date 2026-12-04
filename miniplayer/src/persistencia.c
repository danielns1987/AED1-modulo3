#include "persistencia.h"
#include <stddef.h>

int biblioteca_salvar(const t_lse *biblioteca, const char *caminho){
    if (biblioteca == NULL || caminho == NULL)
        return 0;

    




    //percorrer biblioteca
    //a cada item da lista, escrever no arquivo
    //cada linha no arquivo


}
t_lse *biblioteca_carregar(const char *caminho){
    if (caminho == NULL)
        return NULL;


        //ler arquivo e reconstruir lista a partir de arquivo
}




//fscanf(File, "%d", &inteiro)
//fprint(File, msc, valor)
//File *f = fopen("valor", "w ou r ou a")

//formas de ler escrever em C

//strncpy()
//fendf()

