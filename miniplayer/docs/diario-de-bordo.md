# Diário de bordo
## Missão M01 — 11/11
- Integrantes e papéis:
    Daniel Nunes Santos: implementação
    José Eduardo Araujo Costa Melo: documentação

- Objetivo:
    Implementar `musica_criar` e `musica_destruir`
    Substituir stubs por alocacao, copia segura de strings e free

- O que implementamos:
    Funções `musica_criar` e `musica_destruir` em musica.c, cumprindo as tarefas de alocação (função malloc), cópia segura (função snprinf) e liberação de memória (função free).

- Decisão técnica e justificativa:
    A "cópia segura de strings" foi realizada com uso da função `snprintf`, que garante a limitação do tamanho e a terminação nula.

- Problema encontrado e solução:

- Evidências de testes:
    Saída do terminal:
    daniel@LAPTOP-HALO0GS1:/mnt/c/Users/dream/OneDrive/Área de Trabalho/AED1-modulo3/miniplayer$ make build/test_musica && ./build/test_musica
gcc -std=c11 -Wall -Wextra -Wpedantic -g -Iinclude tests/test_musica.c src/musica.c -o build/test_musica
test_musica: OK

- Próxima ação:
    M02


## Missão M02 — 13/11
- Integrantes e papéis:
    Daniel Nunes Santos: documentação
    José Eduardo Araujo Costa Melo: implementação

- Objetivo:
    Implementar `lse_criar` (lista vazia), `lse_tamanho`, `lse_primeiro`, `lse_destruir` (para lista vazia).

- O que implementamos:
    Todas as funções do objetivo, sendo que `lse_destruir` foi uma implementação apenas parcial e inicial, considerando que estamos ainda listando com listas vazias.

- Decisão técnica e justificativa:

- Problema encontrado e solução:

- Evidências de testes:
    Saída do terminal:
   daniel@LAPTOP-HALO0GS1:/mnt/c/Users/dream/OneDrive/Área de Trabalho/AED1-modulo3/miniplayer$ make -f missoes/M02/MakeFile.incremental test_m02
cc -std=c11 -Wall -Wextra -Wpedantic -g -Iinclude missoes/M02/TESTE_INCREMENTAL_M02.c src/lse.c -o build/m02_incremental
./build/m02_incremental
M02: teste de contrato passou.

- Próxima ação:
    M03

### Missão M03 — 16/11
- Integrantes e papéis:
    Daniel Nunes Santos: implementação
    José Eduardo Araujo Costa Melo: documentação

- Objetivo:
    Implementar/revisar construção e percurso da LSE (`lse_tamanho`, `lse_primeiro`, `lse_inserir_inicio`, `lse_percorrer`, `lse_destruir`) mantendo `t_elem` oculto e `t_lse` opaco.

- O que implementamos:
    `lse_tamanho`, `lse_primeiro`, `lse_inserir_inicio`, `lse_percorrer`, `lse_destruir`

- Decisão técnica e justificativa:
    Encadeamento no início com `novo->prox = lista->inicio` e atualização de `inicio`/`tamanho`, permissão de `carga == NULL` no nó e liberação condicional da carga em `lse_destruir` via `destruir_carga`.

- Problema encontrado e solução:
    #

- Evidências de testes:
    make -f missoes/M03/Makefile.incremental test_m03
./build/test_m03_incremental
M03: todos os testes passaram.
    
- Próxima ação:
    M04

## Missão M04 — 18/11
- Integrantes e papéis:
    Daniel Nunes Santos: documentação
    José Eduardo Araujo Costa Melo: implementação

- Objetivo:
    Implementar/revisar inserção no fim, busca por chave e remoção (`lse_inserir_fim`, `lse_buscar`, `lse_remover`, `lse_remover_inicio`) usando callback de comparação e mantendo `t_elem` oculto.

- O que implementamos:
    `lse_inserir_fim`, `lse_buscar`, `lse_remover`, `lse_remover_inicio`

- Decisão técnica e justificativa:
    Uso de callback de comparação genérico sem acoplamento a `t_musica`, separação entre liberar o nó (`free`) e devolver a carga ao chamador, e não utilização de carga `NULL` em testes de busca/remoção para evitar ambiguidade de retorno `NULL`. (Registrar também a presença de `fim` em `src/lse.c` frente à diretriz da M04.)

- Problema encontrado e solução:
    #

- Evidências de testes:
make -f missoes/M04/Makefile.incremental test_m04
gcc -std=c11 -Wall -Wextra -Wpedantic -g -Iinclude missoes/M04/test_m04.c src/lse.c -o build/test_m04_incremental
M04: todos os testes passaram.

- Próxima ação:
    M05

## Missão M05 — 23/11
- Integrantes e papéis:
    Daniel Nunes Santos: implementação
    José Eduardo Araujo Costa Melo: documentação

- Objetivo:
    Implementar `lse_inserir_ordenado` com comparador genérico, tratando lista vazia, início, meio, fim e empates com estabilidade, e rodar testes da M05 e regressão das anteriores.

- O que implementamos:
    `lse_inserir_ordenado`

- Decisão técnica e justificativa:
    Comparação `comparar(carga_existente, carga_nova)` com avanço enquanto `<= 0` para manter empates na ordem de chegada (estabilidade) e evitar duplicação da carga; complexidade $O(n)$ na inserção ordenada vs. $O(1)$ na inserção no início.

- Problema encontrado e solução:
    #

- Evidências de testes:
    make -f missoes/M05/Makefile.incremental test_m05
gcc -std=c11 -Wall -Wextra -Wpedantic -g -Iinclude missoes/M05/test_m05.c src/lse.c -o build/test_m05_incremental
./build/test_m05_incremental
M05: todos os testes passaram.

- Próxima ação:
    M06

## Missão M06 — 25/11
- Integrantes e papéis:
    Daniel Nunes Santos: documentação
    José Eduardo Araujo Costa Melo: implementação

- Objetivo:
    Implementar o TAD Pilha genérico (LIFO) por composição sobre `t_lse` em `src/pilha.c`, tratando falhas parciais, uso não destrutivo de topo, posse de cargas e teste próprio de intercalação.

- O que implementamos:
    `pilha_criar` (com tratamento de falha parcial caso `lse_criar` falhe), `pilha_empilhar`, `pilha_desempilhar`, `pilha_topo` e `pilha_destruir` em `src/pilha.c`, delegando à interface pública de `lse` e adicionando teste próprio de intercalação.

- Decisão técnica e justificativa:
    Composição com `t_lse *lista` e operação no início da lista para manter `pilha_empilhar`, `pilha_desempilhar` e `pilha_topo` em O(1) e `pilha_destruir` em O(n) (sem custo do callback), sem duplicar encadeamento; uso de cargas não nulas e callback `NULL` para referências emprestadas da biblioteca.

- Problema encontrado e solução:
    #

- Evidências de testes:
    make -f missoes/M06/Makefile.incremental test_m06
cc -std=c11 -Wall -Wextra -Wpedantic -g -Iinclude missoes/M06/test_m06.c src/pilha.c src/lse.c -o build/test_m06_incremental
./build/test_m06_incremental
M06: todos os testes passaram.

- Próxima ação:
    M07

## Missão M07 — 27/11
- Integrantes e papéis:
    Daniel Nunes Santos: implementação
    José Eduardo Araujo Costa Melo: documentação

- Objetivo:
    Implementar histórico e navegação (`player_criar`, `player_reproduzir`, `player_anterior`, `player_avancar`, `player_atual`, `player_destruir`) em `src/player.c` por composição de duas pilhas (`historico` e `avanco`), tratando limites, repetição, ramificação, falhas parciais e teste próprio.

- O que implementamos:
    Implementação de `src/player.c` (e interface em `include/player.h`) com `atual`, `historico` e `avanco`, delegando à API pública de `pilha.h` e adicionando teste próprio de integração/navegação.

- Decisão técnica e justificativa:
    `player_anterior` e `player_avancar` em O(1) com consulta de topo antes de remover e transferência após sucesso de `pilha_empilhar` (estado íntegro em falha); `player_reproduzir` em $O(k)$ ao esvaziar `avanco` de tamanho $k$ apenas quando troca de música (repetição da mesma referência mantém estado e `avanco` sem alteração); músicas permanecem sob propriedade da biblioteca/chamador (`pilha_destruir(..., NULL)`).

- Problema encontrado e solução:
    #

- Evidências de testes:
    make -f missoes/M07/Makefile.incremental test_m07
cc -std=c11 -Wall -Wextra -Wpedantic -g -Iinclude  missoes/M07/test_m07.c src/player.c src/pilha.c src/lse.c  -o build/test_m07_incremental
./build/test_m07_incremental
M07: todos os testes passaram.

- Próxima ação:
    M08


## Missão M08 — 30/11
- Integrantes e papéis:
    Daniel Nunes Santos: documentação
    José Eduardo Araujo Costa Melo: implementação

- Objetivo:
    Implementar o TAD Fila genérico (FIFO) por composição sobre `t_lse` em `src/fila.c` (Etapa A) e otimizar a inserção no fim da LSE com ponteiro `fim` em O(1) preservando invariantes em todas as operações (Etapa B).

- O que implementamos:
    `fila_criar`, `fila_enfileirar`, `fila_desenfileirar`, `fila_frente` e `fila_destruir` em `src/fila.c` delegando à LSE, e revisão/manutenção do ponteiro `fim` e das invariantes em `src/lse.c`.

- Decisão técnica e justificativa:
    Composição com `t_lse *lista` e uso do ponteiro `fim` em `struct lse` para ligar o novo nó diretamente ao último em `lse_inserir_fim` em O(1) (antes O(n)), com espaço adicional O(1) por lista; `fila_enfileirar` em `src/fila.c` rejeita `c == NULL` (registrar se foi decisão intencional da implementação). Próxima etapa de integração com o player fica para M09.

- Problema encontrado e solução:
    #

- Evidências de testes:
    make -f missoes/M08/Makefile.incremental test_m08
./build/test_m08_incremental
M08: testes aprovados

- Próxima ação:
    M09


## Missão M09 — 02/12
- Integrantes e papéis:
    Daniel Nunes Santos: implementação
    José Eduardo Araujo Costa Melo: documentação e evidências
- Objetivo: integrar a fila FIFO ao player (enfileirar, proxima, proximo).
- O que implementamos: campo t_fila *proximos no player; criação/destruição incluindo a fila.
- Decisão técnica e justificativa: player_proximo consulta a frente antes de desenfileirar e só
  retira após player_reproduzir sucesso ⇒ falha preserva fila e estado.
- Problema encontrado e solução: warning -Waddress (player_proxima == NULL comparava o endereço
  da função); corrigido para a chamada player_proxima(p).
- Evidências de testes: make -f missoes/M09/Makefile.incremental test_m09 → M09: testes aprovados.
- Próxima ação: M10.


## Missão M10 — 04/12
- Integrantes e papéis:
    Daniel Nunes Santos: implementação
    José Eduardo Araujo Costa Melo: documentação e evidências
- Objetivo: persistência textual salvar/carregar com limpeza em falha.
- O que implementamos: biblioteca_salvar (validação antes de "w") e biblioteca_carregar
  (leitura por fgetc, CRLF/NUL/linha longa, lista parcial destruída em erro).
- Decisão técnica e justificativa: nunca truncar um arquivo válido; carregar não toca na
  biblioteca em uso; em falha a sessão antiga é preservada.
- Problema encontrado e solução: nenhum bloqueante; casos inválidos cobertos pelo test_m10.
- Evidências de testes: make -f missoes/M10/Makefile.incremental test_m10 → M10: testes passaram;
  demonstração em duas execuções (salvar → carregar).
- Próxima ação: M11.

## Missão M11 — 07–09/12
- Integrantes e papéis:
    Daniel Nunes Santos: implementação (menu, sessão, Makefile)
    José Eduardo Araujo Costa Melo: documentação, evidências e relatório
- Objetivo: aplicação mínima integrada + testes finais; versão candidata à M12.
- O que implementamos: menu em miniplayer.c com t_sessao; main.c mínimo; alvo da aplicação
  no Makefile; seleção por posição; cadastro recusa ID duplicado; caminho de arquivo opcional.
- Decisão técnica e justificativa: preparar nova biblioteca e novo player antes da troca; destruir
  player antes da biblioteca; entrada robusta (EOF, overflow, linha longa, textos e duração válidos).
- Problema encontrado e solução: menu refatorado ⇒ evidências de sistema regeradas com os novos
  prompts; warning do kit M04 (-Wmissing-field-initializers) observado e NÃO alterado
  (regra: não modificar testes do kit).
- Evidências de testes: cenário integrado (avançar falha, fila vazia); duas execuções; arquivo
  inválido preserva sessão; test_m11 → "M11: integracao aprovada"; sanitizers (M09, M10,
  aplicação e test_m11_san) sem diagnósticos.
- Próxima ação: M12 (apresentação) e commit final limpo.

