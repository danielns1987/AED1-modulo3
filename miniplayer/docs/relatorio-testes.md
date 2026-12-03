# Relatório de testes
| ID | Missão | Função/contrato | Entrada/cenário | Resultado esperado | Resultado obtido | Status |
|---|---|---|---|---|---|---|
| T01 | M01 | musica_criar | dados válidos | ponteiro não nulo e campos corretos | preencher | pendente |

| T01 | M01 | musica_criar | dados válidos: 1, "Teste", "Artista", 180 | ponteiro não nulo e campos corretos: t_musica | tests/test_musica.c:7: main: Assertion `m != NULL' failed | pendente |

| T02 | M01 | musica_criar | dados válidos: 1, "Teste", "Artista", 180 | ponteiro não nulo e campos corretos: t_musica | test_musica: OK | concluído |

| T03 | M02 | lse_criar | Não recebe entrada | Ponteiro não nulo | Ponteiro nulo: teste_lista_vazia: Assertion `l != NULL && "lse_criar deve retornar uma lista valida"' failed. | pendente |

| T04 | M02 | lse_criar | Não recebe entrada | Ponteiro não nulo | Ponteiro não nulo: M02: teste de contrato passou. | Concluído |

| T05 | M03 | lse_inserir_inicio | Ponteiro para lista e ponteiro para carga | Inteiro com resultado da operação | Erro no teste: Error 1 | pendente |

| T06 | M03 | lse_inserir_inicio | Ponteiro para lista e ponteiro para carga | Inteiro com resultado da operação | M03: todos os testes passaram. | Concluído |

#


## Casos-limite
- Estrutura vazia:
- Estrutura com um elemento:
- Chave inexistente:
- Falha de alocação (discutir estratégia de simulação):


## Memória
Registrar comandos de compilação, ferramentas utilizadas e problemas corrigidos.

> M01:

make
gcc -std=c11 -Wall -Wextra -Wpedantic -g -Iinclude src/main.c src/miniplayer.c -o build/miniplayer

./build/miniplayer
MiniPlayer — projeto progressivo ICC002
M01: implemente musica_criar e musica_destruir.

make build/test_musica
gcc -std=c11 -Wall -Wextra -Wpedantic -g -Iinclude tests/test_musica.c src/musica.c -o build/test_musica

./build/test_musica
test_musica: tests/test_musica.c:7: main: Assertion `m != NULL' failed.

make test
gcc -std=c11 -Wall -Wextra -Wpedantic -g -Iinclude tests/test_lse.c src/lse.c -o build/test_lse
gcc -std=c11 -Wall -Wextra -Wpedantic -g -Iinclude tests/test_pilha.c src/pilha.c src/lse.c -o build/test_pilha
gcc -std=c11 -Wall -Wextra -Wpedantic -g -Iinclude tests/test_fila.c src/fila.c src/lse.c -o build/test_fila
== build/test_musica ==
test_musica: tests/test_musica.c:7: main: Assertion `m != NULL' failed.
Aborted (core dumped)
make: *** [Makefile:20: test] Error 134

make build/test_musica && ./build/test_musica
gcc -std=c11 -Wall -Wextra -Wpedantic -g -Iinclude tests/test_musica.c src/musica.c -o build/test_musica
test_musica: OK


> M02:

make -f missoes/M02/MakeFile.incremental test_m02
cc -std=c11 -Wall -Wextra -Wpedantic -g -Iinclude missoes/M02/TESTE_INCREMENTAL_M02.c src/lse.c -o build/m02_incremental
./build/m02_incremental
m02_incremental: missoes/M02/TESTE_INCREMENTAL_M02.c:8: teste_lista_vazia: Assertion `l != NULL && "lse_criar deve retornar uma lista valida"' failed.
make: *** [missoes/M02/MakeFile.incremental:9: test_m02] Aborted (core dumped)

 make -f missoes/M02/MakeFile.incremental test_m02
cc -std=c11 -Wall -Wextra -Wpedantic -g -Iinclude missoes/M02/TESTE_INCREMENTAL_M02.c src/lse.c -o build/m02_incremental
./build/m02_incremental
M02: teste de contrato passou.


> M03:
make -f missoes/M03/Makefile.incremental test_m03
./build/test_m03_incremental
M03: todos os testes passaram.


> M04
make -f missoes/M04/Makefile.incremental test_m04
gcc -std=c11 -Wall -Wextra -Wpedantic -g -Iinclude missoes/M04/test_m04.c src/lse.c -o build/test_m04_incremental
M04: todos os testes passaram.

> M05
make -f missoes/M05/Makefile.incremental test_m05
gcc -std=c11 -Wall -Wextra -Wpedantic -g -Iinclude missoes/M05/test_m05.c src/lse.c -o build/test_m05_incremental
./build/test_m05_incremental
M05: todos os testes passaram.

> M06
make -f missoes/M06/Makefile.incremental test_m06
cc -std=c11 -Wall -Wextra -Wpedantic -g -Iinclude missoes/M06/test_m06.c src/pilha.c src/lse.c -o build/test_m06_incremental
./build/test_m06_incremental
M06: todos os testes passaram.

> M07
make -f missoes/M07/Makefile.incremental test_m07
cc -std=c11 -Wall -Wextra -Wpedantic -g -Iinclude  missoes/M07/test_m07.c src/player.c src/pilha.c src/lse.c  -o build/test_m07_incremental
./build/test_m07_incremental
M07: todos os testes passaram.

> M08
make -f missoes/M08/Makefile.incremental test_m08
./build/test_m08_incremental
M08: testes aprovados


> M09
make -f missoes/M09/Makefile.incremental test_m09
make: ** Aviso: O arquivo 'missoes/M09/Makefile.incremental' está com a hora 4550 s adiantada
cc -std=c11 -Wall -Wextra -Wpedantic -g -Iinclude  missoes/M09/test_m09.c src/player.c src/pilha.c src/fila.c src/lse.c  -o build/test_m09_incremental
src/player.c: In function ‘player_proximo’:
src/player.c:79:24: warning: the comparison will always evaluate as ‘false’ for the address of ‘player_proxima’ will never be NULL [-Waddress]
   79 |     if (player_proxima == NULL){
      |                        ^~
./build/test_m09_incremental
M09: testes aprovados.
make: aviso: O relógio está errado. Sua compilação pode ficar incompleta.

make -f missoes/M09/Makefile.incremental test_m09
make: ** Aviso: O arquivo 'missoes/M09/Makefile.incremental' está com a hora 3845 s adiantada
cc -std=c11 -Wall -Wextra -Wpedantic -g -Iinclude  missoes/M09/test_m09.c src/player.c src/pilha.c src/fila.c src/lse.c  -o build/test_m09_incremental
./build/test_m09_incremental
M09: testes aprovados.
make: aviso: O relógio está errado. Sua compilação pode ficar incompleta.








