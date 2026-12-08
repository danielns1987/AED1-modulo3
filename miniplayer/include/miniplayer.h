#ifndef MINIPLAYER_H
#define MINIPLAYER_H

/* Exibe o banner de apresentacao do projeto (mantido da missao anterior). */
void miniplayer_exibir_apresentacao(void);

/* Executa a aplicacao interativa (menu textual lendo de stdin).
   Cria a sessao (biblioteca + player), processa os comandos ate o usuario
   sair (opcao 0) ou stdin chegar ao fim, e libera tudo: player primeiro,
   biblioteca depois. Retorna 0 em execucao normal e 1 se a sessao inicial
   nao pode ser criada. */
int miniplayer_executar(void);

#endif
