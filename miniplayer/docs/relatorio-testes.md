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

| T07 | M04 | inserção fim/busca/remoção/duplicatas | ordem e tamanho corretos | M04: todos os testes passaram. | concluído |

| T08 | M05 | ordenada + empates estáveis | ordem e estabilidade | M05: todos os testes passaram. | concluído |

| T09 | M06 | LIFO, propriedade, NULL | contratos | M06: todos os testes passaram. | concluído |

| T10 | M07 | navegação/ramificação/repetição | contratos | M07: todos os testes passaram. | concluído |

| T11 | M08 | FIFO + lista mista (fim) | contratos e invariantes | M08: testes aprovados | concluído |

| T12 | M09 | player+fila, limites | contratos | M09: testes aprovados. | concluído |

| T13 | M10 | salvar/carregar, inválidos, CRLF, NUL | contratos | M10: testes passaram | concluído |

| T14 | M11 | cenário integrado + round-trip | fluxo dos slides 5/6 | M11: integracao aprovada | concluído |


## Casos-limite
- Estrutura vazia: listar/localizar/consumir/anterior/avançar avisam sem alterar estado.
- Um elemento: remover início zera inicio e fim; inserções reconstroem invariantes.
- Chave inexistente: buscar/remover retornam NULL sem alterar lista.
- Falha de alocação: retornos 0/NULL com estado intacto e liberações parciais (criar pilha/fila/player).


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

Obs: Na primeira execução do teste da M04, o compilador dá o seguinte alerta:
missoes/M04/test_m04.c: In function ‘teste_generico_musicas’:
missoes/M04/test_m04.c:194:5: warning: missing initializer for field ‘artista’ of ‘t_musica’ {aka ‘struct musica’} [-Wmissing-field-initializers]
  194 |     t_musica a={11,"A"}, b={22,"B"};
      |     ^~~~~~~~
In file included from missoes/M04/test_m04.c:5:
include/musica.h:7:10: note: ‘artista’ declared here
    7 |     char artista[80];
      |          ^~~~~~~
missoes/M04/test_m04.c:194:5: warning: missing initializer for field ‘artista’ of ‘t_musica’ {aka ‘struct musica’} [-Wmissing-field-initializers]
  194 |     t_musica a={11,"A"}, b={22,"B"};
      |     ^~~~~~~~
include/musica.h:7:10: note: ‘artista’ declared here
    7 |     char artista[80];
      |          ^~~~~~~

Causa: na linha 194 do test_m04.c, o teste cria as músicas com t_musica a={11,"A"}, b={22,"B"};. Isso preenche só id e titulo, mas o t_musica do seu musica.h tem quatro campos: id, titulo, artista e duracao. A flag -Wextra, que o Makefile usa, liga o -Wmissing-field-initializers, que avisa quando um inicializador posicional deixa campos de fora. O C preenche os campos que faltam com zero, então o resultado é correto. Por isso o GCC reclama duas vezes, uma para a e outra para b.

Apesar desse "Warning", os testes passam normalmente.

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

> M10
daniel@LAPTOP-HALO0GS1:/mnt/c/Users/dream/OneDrive/Área de Trabalho/AED1-modulo3/miniplayer$ make test_m10
./build/test_m10_incremental
M10: testes passaram

> M11
icomp@lab03-20:~/Documentos/aed1/modulo3/AED1-modulo3/miniplayer$ make test
mkdir -p build
gcc -std=c11 -Wall -Wextra -Wpedantic -g -Iinclude tests/test_musica.c src/musica.c -o build/test_musica
gcc -std=c11 -Wall -Wextra -Wpedantic -g -Iinclude tests/test_lse.c src/lse.c -o build/test_lse
gcc -std=c11 -Wall -Wextra -Wpedantic -g -Iinclude tests/test_pilha.c src/pilha.c src/lse.c -o build/test_pilha
gcc -std=c11 -Wall -Wextra -Wpedantic -g -Iinclude tests/test_fila.c src/fila.c src/lse.c -o build/test_fila
== build/test_musica ==
test_musica: OK
== build/test_lse ==
test_lse: OK
== build/test_pilha ==
test_pilha: OK
== build/test_fila ==
test_fila: OK

icomp@lab03-20:~/Documentos/aed1/modulo3/AED1-modulo3/miniplayer$ make test_missoes
gcc -std=c11 -Wall -Wextra -Wpedantic -g -Iinclude -Iinclude missoes/M02/TESTE_INCREMENTAL_M02.c src/lse.c -o build/m02_incremental
./build/m02_incremental
M02: teste de contrato passou.
gcc -std=c11 -Wall -Wextra -Wpedantic -g -Iinclude missoes/M03/test_m03.c src/lse.c src/musica.c -o build/test_m03_incremental
./build/test_m03_incremental
M03: todos os testes passaram.
gcc -std=c11 -Wall -Wextra -Wpedantic -g -Iinclude missoes/M04/test_m04.c src/lse.c -o build/test_m04_incremental
missoes/M04/test_m04.c: In function ‘teste_generico_musicas’:
missoes/M04/test_m04.c:194:5: warning: missing initializer for field ‘artista’ of ‘t_musica’ {aka ‘struct musica’} [-Wmissing-field-initializers]
  194 |     t_musica a={11,"A"}, b={22,"B"};
      |     ^~~~~~~~
In file included from missoes/M04/test_m04.c:5:
include/musica.h:7:10: note: ‘artista’ declared here
    7 |     char artista[80];
      |          ^~~~~~~
missoes/M04/test_m04.c:194:5: warning: missing initializer for field ‘artista’ of ‘t_musica’ {aka ‘struct musica’} [-Wmissing-field-initializers]
  194 |     t_musica a={11,"A"}, b={22,"B"};
      |     ^~~~~~~~
In file included from missoes/M04/test_m04.c:5:
include/musica.h:7:10: note: ‘artista’ declared here
    7 |     char artista[80];
      |          ^~~~~~~
./build/test_m04_incremental
M04: todos os testes passaram.
gcc -std=c11 -Wall -Wextra -Wpedantic -g -Iinclude missoes/M05/test_m05.c src/lse.c -o build/test_m05_incremental
./build/test_m05_incremental
M05: todos os testes passaram.
gcc -std=c11 -Wall -Wextra -Wpedantic -g -Iinclude missoes/M06/test_m06.c src/pilha.c src/lse.c -o build/test_m06_incremental
./build/test_m06_incremental
M06: todos os testes passaram.
gcc -std=c11 -Wall -Wextra -Wpedantic -g -Iinclude -std=c11 -Wall -Wextra -Wpedantic -g -Iinclude missoes/M07/test_m07.c src/player.c src/pilha.c src/fila.c src/lse.c  -o build/test_m07_incremental
./build/test_m07_incremental
M07: todos os testes passaram.
gcc -std=c11 -Wall -Wextra -Wpedantic -g -Iinclude missoes/M08/test_m08.c src/fila.c src/lse.c -o build/test_m08_incremental
./build/test_m08_incremental
M08: testes aprovados
gcc -std=c11 -Wall -Wextra -Wpedantic -g -Iinclude -std=c11 -Wall -Wextra -Wpedantic -g -Iinclude missoes/M09/test_m09.c src/player.c src/pilha.c src/fila.c src/lse.c  -o build/test_m09_incremental
./build/test_m09_incremental
M09: testes aprovados.
gcc -std=c11 -Wall -Wextra -Wpedantic -g -Iinclude -std=c11 -Wall -Wextra -Wpedantic -g -Iinclude missoes/M10/test_m10.c src/persistencia.c src/lse.c src/musica.c  -o build/test_m10_incremental
./build/test_m10_incremental
M10: testes passaram
gcc -std=c11 -Wall -Wextra -Wpedantic -g -Iinclude -std=c11 -Wall -Wextra -Wpedantic -g -Iinclude missoes/M11/test_m11.c src/player.c src/pilha.c src/fila.c src/lse.c src/musica.c src/persistencia.c  -o build/test_m11_incremental
./build/test_m11_incremental
M11: integracao aprovada

icomp@lab03-20:~/Documentos/aed1/modulo3/AED1-modulo3/miniplayer$ make test_m11
./build/test_m11_incremental
M11: integracao aprovada

icomp@lab03-20:~/Documentos/aed1/modulo3/AED1-modulo3/miniplayer$ make test_m11_san
gcc -std=c11 -Wall -Wextra -Wpedantic -g -Iinclude -std=c11 -Wall -Wextra -Wpedantic -g -Iinclude -fsanitize=address,undefined -fno-omit-frame-pointer missoes/M11/test_m11.c src/player.c src/pilha.c src/fila.c src/lse.c src/musica.c src/persistencia.c  -o build/test_m11_san
ASAN_OPTIONS=detect_leaks=1 ./build/test_m11_san
M11: integracao aprovada



## Evidências de sistema — menu final
Comandos: ver README (pipes com seleção por posição e Enter vazio no caminho).
| Caso | Esperado | Obtido | Status |
|---|---|---|---|
| Próximo (consumir fila) | B | Tocando: id=2 \| B \| ArtistaB \| 2:00 | OK |
| Próxima após anterior | C | Proxima: id=3 \| C \| ArtistaC \| 2:20 | OK |
| Avançar após reproduzir C | falha | Nao ha musica para avancar. | OK |
| Fila após consumir C | vazia | Proxima: (nenhuma) | OK |
| Duas execuções | campos/ordem; player novo | Biblioteca carregada de biblioteca.txt (2 musica(s)); player reiniciado. + 4:00/3:00 | OK |
| Arquivo inválido | sessão intacta | Falha ao carregar (arquivo ausente ou invalido). Sessao preservada. | OK |
| Sessão com música + load falho | música preservada | 1 \| id=9 \| X \| Y \| 0:10 listada | OK |


## Memória e sanitizers (slide 9)
- san_m09, san_m10, aplicação instrumentada e test_m11_san: nenhum ERROR: AddressSanitizer,
  runtime error ou leak. Ausência de diagnóstico não prova correção; regressão mantida.





