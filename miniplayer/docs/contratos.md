# Contratos dos TADs
Para **cada função**, preencher:
- Nome e assinatura:
- Pré-condições:
- Pós-condições:
- Valor de retorno em sucesso/falha:
- Quem aloca/libera a memória:
- Invariantes preservadas:
- Testes associados:

## M01 - Contratos iniciais de Música
> musica_criar
- Nome e assinatura: `t_musica *musica_criar(int id, const char *titulo, const char *artista, int duracao)`
- Pré-condições: `titulo` e `artista` devem ser ponteiros válidos para strings terminadas em `'\0'` (não nulos); `id` e `duracao` válidos conforme o domínio da aplicação.
- Pós-condições: se bem-sucedida, aloca uma `t_musica`, atribui `id` e `duracao` e copia `titulo` e `artista` com `snprintf` respeitando o tamanho dos respectivos buffers e garantindo terminação nula; em falha de alocação, nenhum recurso fica pendente.
- Valor de retorno em sucesso/falha: retorna ponteiro não nulo para `t_musica` em sucesso; retorna `NULL` se `malloc` falhar.
- Quem aloca/libera a memória: `musica_criar` aloca a estrutura `t_musica` via `malloc`; a liberação deve ser feita por `musica_destruir` quando a música não estiver mais em uso/referenciada.
- Invariantes preservadas: `titulo` e `artista` contidos nos buffers fixos com terminação `'\0'`; campos `id`, `titulo`, `artista` e `duracao` consistentes com os parâmetros fornecidos.
- Testes associados: `test_musica`

> musica_destruir
- Nome e assinatura: `void musica_destruir(void *carga)`
- Pré-condições: `carga` pode ser `NULL` ou ponteiro válido para `t_musica` alocado dinamicamente (sem referências ativas que exijam preservação, como em estruturas que apenas emprestam a referência).
- Pós-condições: se `carga == NULL`, retorna sem efeito; se `carga != NULL`, libera a memória da `t_musica` apontada por `carga`.
- Valor de retorno em sucesso/falha: `void`.
- Quem aloca/libera a memória: não aloca memória; libera `carga` via `free(carga)` quando `carga != NULL`.
- Invariantes preservadas: ponteiro liberado não deve ser reutilizado após a chamada; estruturas que apenas referenciam a música não devem invocar a destruição enquanto a carga pertencer à biblioteca/chamador.
- Testes associados: `test_musica`

## M02 — Contratos iniciais da LSE
> lse_criar
- Nome e assinatura: `t_lse *lse_criar(void)`
- Pré-condições: nenhuma.
- Pós-condições: retorna lista vazia alocada (`tamanho == 0`, `inicio == NULL`) ou `NULL` em falha de memória.
- Valor de retorno em sucesso/falha: ponteiro não nulo para lista vazia em sucesso; `NULL` em falha de alocação.
- Quem aloca/libera a memória: aloca `t_lse` via `malloc`; liberação feita por `lse_destruir`.
- Invariantes preservadas: `tamanho == 0` e `inicio == NULL`.
- Testes associados: `test_m02` / `m02_incremental`

## M03 — Contratos de LSE
> lse_tamanho
- Nome e assinatura: `int lse_tamanho(const t_lse *lista)`
- Pré-condições: `lista` pode ser `NULL` ou ponteiro válido para `t_lse`.
- Pós-condições: lista não é modificada; invariantes preservadas.
- Valor de retorno em sucesso/falha: retorna o número de nós em lista válida; retorna `-1` se `lista == NULL`.
- Quem aloca/libera a memória: não aloca nem libera memória.
- Invariantes preservadas: `tamanho >= 0` (em lista válida); `tamanho == 0` sse `inicio == NULL`; contagem de nós e ausência de ciclos preservadas.
- Testes associados: `test_m03`

> lse_primeiro
- Nome e assinatura: `void *lse_primeiro(const t_lse *lista)`
- Pré-condições: `lista` pode ser `NULL` ou ponteiro válido para `t_lse`.
- Pós-condições: lista não é modificada.
- Valor de retorno em sucesso/falha: retorna a `carga` do primeiro nó ou `NULL` se `lista == NULL` ou se a lista estiver vazia.
- Quem aloca/libera a memória: não aloca nem libera memória; devolve apenas o ponteiro da carga armazenada.
- Invariantes preservadas: todas as invariantes da LSE preservadas.
- Testes associados: `test_m03`

> lse_inserir_inicio
- Nome e assinatura: `int lse_inserir_inicio(t_lse *lista, void *carga)`
- Pré-condições: `lista` não deve ser `NULL`; `carga` pode ser `NULL` ou ponteiro válido para dado genérico.
- Pós-condições: se bem-sucedida, novo nó aponta para o antigo `inicio`, `inicio` passa a ser o novo nó e `tamanho` aumenta em 1 (se a lista estava vazia, `fim` também aponta para o novo nó).
- Valor de retorno em sucesso/falha: retorna `1` em sucesso; retorna `0` se `lista == NULL` ou se falhar a alocação do nó.
- Quem aloca/libera a memória: `lse_inserir_inicio` aloca o nó (`t_elem`) via `malloc`; a liberação do nó ocorre em `lse_destruir` (ou remoção), e a carga segue sob responsabilidade do chamador/destrutor.
- Invariantes preservadas: `inicio == NULL` sse `tamanho == 0`; `inicio != NULL` e `tamanho > 0` após inserção; último nó com `prox == NULL`; `tamanho` igual ao número de nós alcançáveis; sem ciclos.
- Testes associados: `test_m03`

> lse_percorrer
- Nome e assinatura: `void lse_percorrer(const t_lse *lista, t_lse_visitar cb_visitar)`
- Pré-condições: `lista` e `cb_visitar` podem ser `NULL`; se válidos, a lista deve respeitar suas invariantes.
- Pós-condições: percorre os nós do início ao fim invocando `cb_visitar(cam->carga)` em cada nó; nada faz se `lista == NULL`, `cb_visitar == NULL` ou lista vazia.
- Valor de retorno em sucesso/falha: `void`.
- Quem aloca/libera a memória: não aloca nem libera memória diretamente (eventuais efeitos colaterais ficam a cargo de `cb_visitar`).
- Invariantes preservadas: todas as invariantes da LSE preservadas.
- Testes associados: `test_m03`

> lse_destruir
- Nome e assinatura: `void lse_destruir(t_lse *lista, t_lse_destruir_carga destruir_carga)`
- Pré-condições: `lista` pode ser `NULL`; `destruir_carga` pode ser `NULL` ou função válida para liberar a carga.
- Pós-condições: se `lista != NULL`, todos os nós e a própria `t_lse` são liberados; se `destruir_carga != NULL`, é chamada uma vez por nó antes de liberar o respectivo nó.
- Valor de retorno em sucesso/falha: `void`.
- Quem aloca/libera a memória: `lse_destruir` libera todos os `t_elem` e a estrutura `t_lse` via `free`; libera a carga apenas se `destruir_carga != NULL` for fornecido.
- Invariantes preservadas: estrutura destruída ao final (não reutilizável após `lse_destruir`).
- Testes associados: `test_m03`

## M04 — Contratos de LSE
> lse_inserir_fim
- Nome e assinatura: `int lse_inserir_fim(t_lse *lista, void *carga)`
- Pré-condições: `lista` não deve ser `NULL`; `carga` pode ser `NULL` (evitar `NULL` nos cenários de busca/remoção da M04).
- Pós-condições: novo nó anexado ao final da lista e `tamanho` incrementado em 1.
- Valor de retorno em sucesso/falha: retorna `1` em sucesso; `0` se `lista == NULL` ou falha de alocação.
- Quem aloca/libera a memória: aloca `t_elem` via `malloc`; liberação do nó em remoção/`lse_destruir`, carga sob responsabilidade do chamador.
- Invariantes preservadas: `inicio == NULL` sse `tamanho == 0`; último nó com `prox == NULL`; `tamanho` atualizado; sem ciclos.
- Testes associados: `test_m04`

> lse_buscar
- Nome e assinatura: `void *lse_buscar(const t_lse *lista, const void *chave, t_comparador comparar)`
- Pré-condições: `lista` e `comparar` podem ser `NULL`; `comparar` não deve alterar cargas nem `chave`.
- Pós-condições: lista e seus nós não são alterados.
- Valor de retorno em sucesso/falha: retorna a primeira `carga` com `comparar(carga, chave) == 0`; retorna `NULL` se não encontrado ou se `lista == NULL` ou `comparar == NULL`.
- Quem aloca/libera a memória: não aloca nem libera memória.
- Invariantes preservadas: todas as invariantes da LSE preservadas.
- Testes associados: `test_m04`

> lse_remover
- Nome e assinatura: `void *lse_remover(t_lse *lista, const void *chave, t_comparador comparar)`
- Pré-condições: `lista` e `comparar` podem ser `NULL`; `comparar` não deve alterar cargas nem `chave`.
- Pós-condições: se encontrado, remove apenas o primeiro nó correspondente, religa os ponteiros adjacentes e decrementa `tamanho` em 1; se não encontrado ou inválido, lista permanece inalterada.
- Valor de retorno em sucesso/falha: retorna a `carga` do nó removido ou `NULL` se não encontrado ou se `lista`/`comparar` for `NULL`.
- Quem aloca/libera a memória: `lse_remover` libera apenas o `t_elem` removido via `free`; a carga devolvida fica sob responsabilidade do chamador.
- Invariantes preservadas: `inicio == NULL` sse `tamanho == 0`; último nó com `prox == NULL`; `tamanho` atualizado; sem ciclos.
- Testes associados: `test_m04`

> lse_remover_inicio
- Nome e assinatura: `void *lse_remover_inicio(t_lse *lista)`
- Pré-condições: `lista` pode ser `NULL` ou ponteiro válido para `t_lse`.
- Pós-condições: se não vazia, remove o primeiro nó, atualiza `inicio` para o próximo nó (ou `NULL` se ficar vazia) e decrementa `tamanho` em 1.
- Valor de retorno em sucesso/falha: retorna a `carga` do primeiro nó removido ou `NULL` se `lista == NULL` ou lista vazia.
- Quem aloca/libera a memória: `lse_remover_inicio` libera apenas o primeiro `t_elem` via `free`; a carga devolvida fica sob responsabilidade do chamador.
- Invariantes preservadas: `inicio == NULL` sse `tamanho == 0`; último nó com `prox == NULL`; `tamanho` atualizado; sem ciclos.
- Testes associados: `test_m04`

## M05 — Contratos de LSE
> lse_inserir_ordenado
- Nome e assinatura: `int lse_inserir_ordenado(t_lse *lista, void *carga, t_comparador comparar)`
- Pré-condições: `lista != NULL` e `comparar != NULL`; lista previamente ordenada pelo mesmo critério de comparação; `comparar(carga_existente, carga_nova)` retorna `< 0`, `0` ou `> 0`.
- Pós-condições: se bem-sucedida, novo nó inserido na posição ordenada mantendo estabilidade (`<= 0` avança após iguais) e `tamanho` incrementado em 1; em falha, lista permanece inalterada.
- Valor de retorno em sucesso/falha: retorna `1` no sucesso; retorna `0` se `lista == NULL`, `comparar == NULL` ou falha de alocação do nó.
- Quem aloca/libera a memória: aloca apenas o nó `t_elem` via `malloc` (não duplica a carga); liberação do nó em remoção/`lse_destruir`, carga sob responsabilidade do chamador.
- Invariantes preservadas: `tamanho` acrescido em 1 no sucesso; `inicio` aponta ao primeiro nó ou `NULL` se vazia; último nó com `prox == NULL`; sem ciclos; ordem relativa de chaves iguais preservada.
- Testes associados: `test_m05` (e regressão de `test_m03`, `test_m04`)

## M06 — Contratos de Pilha (LIFO por composição)
> pilha_criar
- Nome e assinatura: `t_pilha *pilha_criar(void)`
- Pré-condições: nenhuma.
- Pós-condições: retorna pilha vazia alocada com lista interna inicializada; em falha parcial (falha ao criar `t_lse` após alocar `t_pilha`), libera `t_pilha` e não deixa vazamento.
- Valor de retorno em sucesso/falha: ponteiro válido para `t_pilha` em sucesso; `NULL` em falha de alocação.
- Quem aloca/libera a memória: aloca `t_pilha` e delega a alocação da `t_lse` a `lse_criar`; em falha parcial, libera `t_pilha` via `free`.
- Invariantes preservadas: pilha vazia com lista subjacente vazia ($O(1)$).
- Testes associados: `test_m06` e teste próprio de intercalação

> pilha_empilhar
- Nome e assinatura: `int pilha_empilhar(t_pilha *pilha, void *carga)`
- Pré-condições: `pilha` pode ser `NULL` ou válida; `carga` não nula recomendada (evitar `NULL` pela ambiguidade com pilha vazia); pilha não copia a carga.
- Pós-condições: em sucesso, `carga` passa a ser o topo da pilha (início da LSE); em falha, pilha permanece inalterada.
- Valor de retorno em sucesso/falha: retorna `1` em sucesso; `0` se `pilha == NULL` ou se `lse_inserir_inicio` falhar.
- Quem aloca/libera a memória: delega alocação do nó a `lse_inserir_inicio`; não aloca cópia da carga.
- Invariantes preservadas: ordem LIFO e invariantes da LSE preservadas ($O(1)$).
- Testes associados: `test_m06` e teste próprio de intercalação

> pilha_desempilhar
- Nome e assinatura: `void *pilha_desempilhar(t_pilha *pilha)`
- Pré-condições: `pilha` pode ser `NULL` ou válida.
- Pós-condições: se não vazia, remove o topo atual e o próximo item assume o topo; se vazia ou `NULL`, não altera a pilha.
- Valor de retorno em sucesso/falha: retorna a `carga` do topo removido sem liberá-la; retorna `NULL` se `pilha == NULL` ou pilha vazia.
- Quem aloca/libera a memória: delega remoção do nó a `lse_remover_inicio`; não libera a carga devolvida.
- Invariantes preservadas: ordem LIFO e invariantes da LSE preservadas ($O(1)$).
- Testes associados: `test_m06` e teste próprio de intercalação

> pilha_topo
- Nome e assinatura: `void *pilha_topo(const t_pilha *pilha)`
- Pré-condições: `pilha` pode ser `NULL` ou válida.
- Pós-condições: pilha não é modificada e nenhum item é removido.
- Valor de retorno em sucesso/falha: retorna a `carga` no topo ou `NULL` se `pilha == NULL` ou pilha vazia.
- Quem aloca/libera a memória: não aloca nem libera memória.
- Invariantes preservadas: pilha e invariantes da LSE preservadas ($O(1)$).
- Testes associados: `test_m06` e teste próprio de intercalação

> pilha_destruir
- Nome e assinatura: `void pilha_destruir(t_pilha *pilha, void (*destruir_carga)(void *))`
- Pré-condições: `pilha` pode ser `NULL`; `destruir_carga` pode ser `NULL` (referências emprestadas) ou função válida (propriedade exclusiva da carga).
- Pós-condições: se `pilha != NULL`, destrói a lista interna (chamando `destruir_carga` por carga se não nulo) e libera `t_pilha`; se `pilha == NULL`, não faz nada.
- Valor de retorno em sucesso/falha: `void`.
- Quem aloca/libera a memória: delega liberação de nós e lista a `lse_destruir` e libera `t_pilha` via `free`; libera cargas apenas se `destruir_carga != NULL`.
- Invariantes preservadas: estrutura destruída ao final ($O(n)$ sem o custo do callback).
- Testes associados: `test_m06` e teste próprio de intercalação

## M07 — Contratos de Player (Histórico e navegação)
> player_criar
- Nome e assinatura: `t_player *player_criar(void)`
- Pré-condições: nenhuma.
- Pós-condições: inicializa controlador com `atual == NULL` e duas pilhas vazias (`historico` e `avanco`); se falhar parcialmente na alocação, libera recursos já criados e retorna `NULL`. *(Na M09 passou a criar também a fila `proximos`; ver "player_criar (atualizado na M09)".)*
- Valor de retorno em sucesso/falha: ponteiro válido para `t_player` em sucesso; `NULL` em falha de alocação.
- Quem aloca/libera a memória: aloca `t_player` e suas duas `t_pilha`s; libera recursos parciais via `player_destruir` em caso de falha.
- Invariantes preservadas: sem `NULL` armazenado nas pilhas; `historico` e `avanco` válidos e vazios após criação.
- Testes associados: `test_m07`, `test_missoes` e teste próprio

> player_reproduzir
- Nome e assinatura: `int player_reproduzir(t_player *p, t_musica *m)`
- Pré-condições: `p` e `m` devem ser não nulos (não armazenar `NULL` nas pilhas).
- Pós-condições: se `p->atual == m`, mantém estado e `avanco` intactos; se `p->atual != m`, empilha `p->atual` no `historico` (quando não `NULL`), esvazia `p->avanco` e define `p->atual = m`. Em falha ao empilhar, estado permanece inalterado.
- Valor de retorno em sucesso/falha: retorna `1` em sucesso; `0` se `p == NULL`, `m == NULL` ou falha ao empilhar.
- Quem aloca/libera a memória: aloca nó apenas ao empilhar `p->atual` em `historico` e libera nós ao esvaziar `avanco`; não aloca nem libera `t_musica`.
- Invariantes preservadas: sem `NULL` nas pilhas; consistência entre `historico`, `atual` e `avanco` ($O(k)$ ao esvaziar `avanco` de tamanho $k$).
- Testes associados: `test_m07`, `test_missoes` e teste próprio

> player_anterior
- Nome e assinatura: `int player_anterior(t_player *p)`
- Pré-condições: `p != NULL` e `p->atual != NULL`; `historico` não vazio.
- Pós-condições: empilha `p->atual` em `avanco`, desempilha topo de `historico` e define como novo `p->atual`; se falhar ao empilhar, estado permanece inalterado.
- Valor de retorno em sucesso/falha: retorna `1` em sucesso; `0` se `p == NULL`, `p->atual == NULL`, `historico` vazio ou falha ao empilhar.
- Quem aloca/libera a memória: aloca nó em `avanco` e libera nó removido de `historico`; não libera `t_musica`.
- Invariantes preservadas: transferência atômica/segura entre pilhas em $O(1)$; sem `NULL` nas pilhas.
- Testes associados: `test_m07`, `test_missoes` e teste próprio

> player_avancar
- Nome e assinatura: `int player_avancar(t_player *p)`
- Pré-condições: `p != NULL` e `p->atual != NULL`; `avanco` não vazio.
- Pós-condições: empilha `p->atual` em `historico`, desempilha topo de `avanco` e define como novo `p->atual`; se falhar ao empilhar, estado permanece inalterado.
- Valor de retorno em sucesso/falha: retorna `1` em sucesso; `0` se `p == NULL`, `p->atual == NULL`, `avanco` vazio ou falha ao empilhar.
- Quem aloca/libera a memória: aloca nó em `historico` e libera nó removido de `avanco`; não libera `t_musica`.
- Invariantes preservadas: transferência atômica/segura entre pilhas em $O(1)$; sem `NULL` nas pilhas.
- Testes associados: `test_m07`, `test_missoes` e teste próprio

> player_atual
- Nome e assinatura: `t_musica *player_atual(const t_player *p)`
- Pré-condições: `p` pode ser `NULL` ou válido.
- Pós-condições: controlador e pilhas não são modificados.
- Valor de retorno em sucesso/falha: retorna `p->atual` ou `NULL` se `p == NULL` ou se não houver música atual.
- Quem aloca/libera a memória: não aloca nem libera memória.
- Invariantes preservadas: estado de navegação preservado em $O(1)$.
- Testes associados: `test_m07`, `test_missoes` e teste próprio

> player_destruir
- Nome e assinatura: `void player_destruir(t_player *p)`
- Pré-condições: `p` pode ser `NULL` ou válido.
- Pós-condições: se `p != NULL`, destrói `historico` e `avanco` com callback `NULL` e libera `t_player`; se `p == NULL`, nada faz. *(Na M09 passou a destruir também a fila `proximos`; ver "player_destruir (atualizado na M09)".)*
- Valor de retorno em sucesso/falha: `void`.
- Quem aloca/libera a memória: libera `historico`, `avanco` e `t_player`; nunca libera as músicas (`t_musica`).
- Invariantes preservadas: controlador e pilhas liberados sem tocar nas cargas musicais.
- Testes associados: `test_m07`, `test_missoes` e teste próprio

## M08 — Contratos de Fila (FIFO) e invariantes de `fim` na LSE
> fila_criar
- Nome e assinatura: `t_fila *fila_criar(void)`
- Pré-condições: nenhuma.
- Pós-condições: cria fila vazia com lista subjacente inicializada; em falha parcial, libera `t_fila` e retorna `NULL`.
- Valor de retorno em sucesso/falha: ponteiro válido para `t_fila` em sucesso; `NULL` em falha de alocação.
- Quem aloca/libera a memória: aloca `t_fila` e delega criação da lista a `lse_criar`; libera `t_fila` via `free` se `lse_criar` falhar.
- Invariantes preservadas: fila vazia com lista vazia ($O(1)$).
- Testes associados: `test_m08`, `test_missoes`

> fila_enfileirar
- Nome e assinatura: `int fila_enfileirar(t_fila *fila, void *carga)`
- Pré-condições: `fila != NULL`; em `src/fila.c`, `carga != NULL` também é exigida (evitar `carga == NULL` nos testes pela ambiguidade com fila vazia).
- Pós-condições: em sucesso, anexa `carga` ao fim da fila via `lse_inserir_fim` em $O(1)$; em falha, estado permanece inalterado.
- Valor de retorno em sucesso/falha: retorna `1` em sucesso; `0` em falha ou argumento inválido.
- Quem aloca/libera a memória: delega alocação do nó a `lse_inserir_fim`; não copia nem libera a carga.
- Invariantes preservadas: ordem FIFO e invariantes da LSE (incluindo `fim`) preservadas em $O(1)$.
- Testes associados: `test_m08`, `test_missoes`

> fila_desenfileirar
- Nome e assinatura: `void *fila_desenfileirar(t_fila *fila)`
- Pré-condições: `fila` pode ser `NULL` ou válida.
- Pós-condições: se não vazia, remove o primeiro elemento via `lse_remover_inicio` e atualiza início/fim/tamanho; se vazia ou `NULL`, não altera a fila.
- Valor de retorno em sucesso/falha: retorna a `carga` removida sem liberá-la; retorna `NULL` se `fila == NULL` ou fila vazia.
- Quem aloca/libera a memória: delega remoção do nó a `lse_remover_inicio`; não libera a carga devolvida.
- Invariantes preservadas: ordem FIFO e invariantes de `inicio`/`fim`/`tamanho` preservadas em $O(1)$.
- Testes associados: `test_m08`, `test_missoes`

> fila_frente
- Nome e assinatura: `void *fila_frente(const t_fila *fila)`
- Pré-condições: `fila` pode ser `NULL` ou válida.
- Pós-condições: fila não é modificada e nenhum item é removido.
- Valor de retorno em sucesso/falha: retorna a `carga` da frente via `lse_primeiro` ou `NULL` se `fila == NULL` ou fila vazia.
- Quem aloca/libera a memória: não aloca nem libera memória.
- Invariantes preservadas: fila e invariantes da LSE preservadas em $O(1)$.
- Testes associados: `test_m08`, `test_missoes`

> fila_destruir
- Nome e assinatura: `void fila_destruir(t_fila *fila, void (*destruir_carga)(void *))`
- Pré-condições: `fila` pode ser `NULL`; `destruir_carga` pode ser `NULL` ou callback válido para cargas remanescentes.
- Pós-condições: se `fila != NULL`, destrói a lista interna repassando `destruir_carga` a `lse_destruir` e libera `t_fila`; se `fila == NULL`, não faz nada.
- Valor de retorno em sucesso/falha: `void`.
- Quem aloca/libera a memória: delega destruição de nós/lista a `lse_destruir` e libera `t_fila` via `free`; libera cargas remanescentes apenas se `destruir_carga != NULL`.
- Invariantes preservadas: estrutura destruída ao final ($O(n)$ sem custo do callback).
- Testes associados: `test_m08`, `test_missoes`

> Invariantes de `fim` na LSE (Etapa B — M08)
- Vazia: `inicio == NULL`, `fim == NULL` e `tamanho == 0`.
- Não vazia: `inicio != NULL`, `fim != NULL`, `fim` alcançável a partir de `inicio`, `fim->prox == NULL` e número de nós igual a `tamanho`.
- Um único nó: `inicio == fim`.
- Operações que alteram estrutura (`lse_criar`, `lse_inserir_inicio`, `lse_inserir_fim`, `lse_inserir_ordenado`, `lse_remover_inicio`, `lse_remover`, `lse_destruir`) mantêm essas invariantes e não alteram a lista em caso de falha.

## M09 — Contratos de Player (fila de reprodução)
O controlador passou a ter `t_fila *proximos` (frente → fim) além de `historico` e `avanco` (base → topo). A fila e as pilhas guardam **referências emprestadas** a `t_musica` da biblioteca e nunca armazenam `NULL`. `player_reproduzir`, `player_anterior`, `player_avancar` e `player_atual` mantêm os contratos da M07, com uma regra nova: **nenhuma delas consome a fila** (a seleção direta por `player_reproduzir` e a navegação pelas pilhas não retiram entradas de `proximos`).

> player_criar (atualizado na M09)
- Nome e assinatura: `t_player *player_criar(void)`
- Pré-condições: nenhuma.
- Pós-condições: inicializa o controlador com `atual == NULL`, `historico` e `avanco` vazios e `proximos` vazia; se qualquer criação falhar, `player_destruir` libera o que já foi criado (os campos ainda não criados valem `NULL` e são aceitos por `pilha_destruir` e `fila_destruir`) e a função retorna `NULL`.
- Valor de retorno em sucesso/falha: ponteiro válido para `t_player` em sucesso; `NULL` em falha de alocação.
- Quem aloca/libera a memória: aloca `t_player`, duas `t_pilha`s e uma `t_fila`; em falha parcial libera tudo via `player_destruir`.
- Invariantes preservadas: após a criação, `atual == NULL` e as três estruturas existem e estão vazias; sem `NULL` armazenado nas pilhas nem na fila.
- Testes associados: `test_m09`, `test_missoes` e teste próprio

> player_enfileirar
- Nome e assinatura: `int player_enfileirar(t_player *p, t_musica *m)`
- Pré-condições: `p` e `m` não nulos; `m` é uma referência válida obtida pela aplicação na biblioteca (o player não cria nem copia músicas).
- Pós-condições: em sucesso, `m` é anexada ao fim de `proximos` (via `fila_enfileirar`); não altera `atual`, `historico` nem `avanco`; duplicatas são permitidas (a mesma música pode estar várias vezes na fila); em falha, o estado permanece inalterado.
- Valor de retorno em sucesso/falha: retorna `1` em sucesso; `0` se `p == NULL`, `m == NULL` ou se a alocação do nó falhar.
- Quem aloca/libera a memória: aloca apenas o nó da fila (delegado a `fila_enfileirar` e `lse_inserir_fim`); não aloca nem libera `t_musica`.
- Invariantes preservadas: ordem FIFO; sem `NULL` na fila; invariantes da LSE (incluindo `fim`) preservadas; complexidade $O(1)$.
- Testes associados: `test_m09`, `test_missoes` e teste próprio

> player_proxima
- Nome e assinatura: `t_musica *player_proxima(const t_player *p)`
- Pré-condições: `p` pode ser `NULL` ou válido.
- Pós-condições: consulta a frente da fila sem retirá-la; nenhuma estrutura é modificada.
- Valor de retorno em sucesso/falha: retorna a referência da frente da fila, ou `NULL` se `p == NULL` ou a fila estiver vazia.
- Quem aloca/libera a memória: não aloca nem libera memória.
- Invariantes preservadas: fila, pilhas e `atual` inalterados; complexidade $O(1)$.
- Testes associados: `test_m09`, `test_missoes` e teste próprio

> player_proximo
- Nome e assinatura: `int player_proximo(t_player *p)`
- Pré-condições: `p` pode ser `NULL` ou válido.
- Pós-condições: consulta a frente `m` da fila **antes** de retirá-la; se a fila estiver vazia ou `p == NULL`, nada é alterado. Caso contrário, chama `player_reproduzir(p, m)` e, somente se ela tiver sucesso, retira exatamente uma entrada da fila. Segue o contrato de `player_reproduzir`: se `m` já é a música atual, apenas consome a entrada da fila (histórico e avanço inalterados); se `m` é outra, empilha a atual no `historico` (quando não `NULL`), esvazia `avanco` e define `atual = m`. A primeira reprodução não empilha `NULL`. Se a reprodução falhar, a fila e o estado anterior são preservados.
- Valor de retorno em sucesso/falha: retorna `1` em sucesso; `0` se `p == NULL`, fila vazia ou falha ao empilhar no `historico`.
- Quem aloca/libera a memória: pode alocar um nó em `historico` (via `player_reproduzir`), libera os nós de `avanco` ao esvaziá-lo e libera o nó retirado da fila; não aloca nem libera `t_musica`.
- Invariantes preservadas: sem `NULL` nas estruturas; exatamente uma entrada consumida por chamada bem-sucedida; consumir a fila é diferente de navegar no histórico (`player_avancar` não consome a fila); complexidade $O(k+1)$, com $k$ entradas de `avanco` a limpar quando a música muda.
- Testes associados: `test_m09`, `test_missoes` e teste próprio

> player_destruir (atualizado na M09)
- Nome e assinatura: `void player_destruir(t_player *p)`
- Pré-condições: `p` pode ser `NULL` ou válido (inclusive parcialmente construído por `player_criar`).
- Pós-condições: se `p != NULL`, destrói `historico`, `avanco` e `proximos` com callback `NULL` e libera `t_player`; se `p == NULL`, nada faz.
- Valor de retorno em sucesso/falha: `void`.
- Quem aloca/libera a memória: libera as duas pilhas, a fila e o `t_player`; nunca libera as músicas (`t_musica`), que pertencem à biblioteca.
- Invariantes preservadas: controlador, pilhas e fila liberados sem tocar nas cargas musicais; complexidade $O(h+a+q)$ (histórico, avanço e fila).
- Testes associados: `test_m09`, `test_missoes` e teste próprio

> Preservação de estado em falha (M09)
Os testes não simulam falha de alocação; a preservação do estado decorre da ordem das operações:
- `player_proximo`: consulta a frente com `fila_frente` (não altera nada); depois executa `player_reproduzir`, único passo que pode falhar (`pilha_empilhar`); somente após o sucesso chama `fila_desenfileirar`, que não aloca e não falha.
- `player_reproduzir`: empilha a música atual no `historico` **antes** de esvaziar `avanco` e de trocar `atual`; se o empilhamento falhar, nada foi alterado.
- `player_anterior` e `player_avancar`: consultam o destino com `pilha_topo`, empilham a atual na outra pilha (passo que pode falhar) e só então desempilham a origem e trocam `atual`.

## M10 — Contratos de Persistência da biblioteca
Formato textual M10 (um registro por linha, na ordem da lista): `id;titulo;artista;duracao`, por exemplo `1;Aquarela;Toquinho;240`.
- `id` e `duracao`: inteiros decimais no intervalo de `int`, com sinal opcional e sem espaços; `id` pode ser negativo; `duracao >= 0`.
- `titulo` e `artista`: de 1 a 79 **bytes** (não caracteres: acentos em UTF-8 ocupam mais de um byte), sem `;`, CR, LF ou NUL.
- Sem cabeçalho, sem escape de `;` e sem versão do formato. A ordem e as duplicatas (inclusive de `id`) são preservadas.
- Na leitura são aceitos LF, CRLF e última linha sem quebra; um arquivo de zero bytes é uma biblioteca vazia válida. A escrita usa sempre LF.
- Linhas vazias, campos extras ou ausentes, números inválidos ou fora do intervalo e linhas com mais de 255 bytes são rejeitados.
- Não são persistidos: fila, histórico, avanço e música atual. Nunca são gravados ponteiros, nós nem imagens binárias de structs.

> biblioteca_salvar
- Nome e assinatura: `int biblioteca_salvar(const t_lse *biblioteca, const char *caminho)`
- Pré-condições: `biblioteca` e `caminho` não nulos e `caminho` não vazio; as cargas são ponteiros válidos para `t_musica`, sem `NULL`.
- Pós-condições: primeiro percorre a lista **validando** todos os registros (texto terminado em `'\0'` dentro do vetor, 1 a 79 bytes, sem `;`, CR ou LF, `duracao >= 0`, carga não nula); se algum for inválido, retorna sem abrir o arquivo, de modo que um arquivo antigo não é truncado. Em seguida abre com `"w"`, escreve cada registro como `id;titulo;artista;duracao\n` na ordem da lista, verifica cada `fprintf`, `ferror` e `fclose`. Não modifica a lista nem as músicas. Erro de E/S durante a escrita pode deixar um arquivo parcial (substituição atômica não implementada).
- Valor de retorno em sucesso/falha: retorna `1` se todas as escritas e o fechamento tiverem sucesso; `0` em argumento inválido, registro inválido, falha ao abrir, escrever ou fechar.
- Quem aloca/libera a memória: não aloca memória dinâmica; o `FILE *` aberto por `fopen` é fechado por `fclose` antes do retorno. Usa um contexto estático privado (`FILE *` e indicador de erro), reinicializado a cada chamada e com o ponteiro zerado ao final: solução sequencial, não reentrante e não thread-safe, porque `lse_percorrer` entrega somente a carga ao callback.
- Invariantes preservadas: lista e músicas inalteradas; ordem e duplicatas gravadas como estão; complexidade $O(n)$ (duas passagens) com memória auxiliar $O(1)$.
- Testes associados: `test_m10`, `test_missoes` e teste próprio; `test_m11_proprio` (salvar com registro inválido não trunca o arquivo antigo)

> biblioteca_carregar
- Nome e assinatura: `t_lse *biblioteca_carregar(const char *caminho)`
- Pré-condições: `caminho` não nulo e não vazio.
- Pós-condições: abre com `"r"` e lê cada linha por caracteres (`fgetc`) em um buffer de 256 bytes; excesso de tamanho ou NUL embutido é erro. Separa exatamente quatro campos sem perder campos vazios, valida cada um (`strtol` com consumo integral e verificação de intervalo; texto de 1 a 79 bytes sem CR/LF) e só então chama `musica_criar`; insere com `lse_inserir_fim`, preservando a ordem. Se a inserção falhar, destrói a música ainda não inserida. Em **qualquer** erro (linha inválida, `ferror`, falha em `fclose`, falha de memória) fecha o arquivo, destrói a lista parcial com `lse_destruir(lista, musica_destruir)` e retorna `NULL` (tudo ou nada). Não altera a biblioteca em uso.
- Valor de retorno em sucesso/falha: ponteiro para uma **nova** `t_lse` proprietária das músicas (possivelmente vazia) em sucesso; `NULL` em argumento inválido, arquivo inexistente ou ilegível, conteúdo inválido ou falha de memória.
- Quem aloca/libera a memória: aloca a `t_lse`, os nós e cada `t_musica` (`musica_criar`); em sucesso, o chamador passa a ser dono e deve liberar com `lse_destruir(lista, musica_destruir)`; em erro, libera tudo que alocou.
- Invariantes preservadas: ordem e duplicatas do arquivo preservadas; nenhuma carga `NULL`; lista resultante respeita as invariantes da LSE (incluindo `fim`); complexidade $O(n)$ com inserção no fim em $O(1)$ e memória auxiliar $O(1)$ além da lista carregada.
- Testes associados: `test_m10`, `test_missoes` e teste próprio; `test_m11_proprio` (round-trip com ID duplicado, arquivos inválidos, arquivo vazio)

> Limites do formato e limpeza em falha (M10)
- Texto não pode conter `;` (não há escape), nem CR, LF ou NUL; o limite de 79 bytes vale por campo.
- Não há detecção de arquivo truncado por erro de E/S tardio nem controle de versão do formato.
- Limpeza em falha de leitura: a lista parcial e todas as músicas já criadas são liberadas e a função devolve `NULL`; o chamador nunca recebe uma biblioteca incompleta.
- Os testes não injetam falhas de alocação nem de escrita tardia.

## M11 — Contratos da aplicação integrada
A aplicação (`src/miniplayer.c`, `src/main.c`) não cria novos TADs: orquestra biblioteca (`t_lse` de `t_musica *`), player e persistência por meio de uma sessão privada `t_sessao { t_lse *biblioteca; t_player *player; }`. Todos os contratos M01–M10 permanecem; as assinaturas existentes não foram alteradas.

> miniplayer_exibir_apresentacao
- Nome e assinatura: `void miniplayer_exibir_apresentacao(void)`
- Pré-condições: nenhuma.
- Pós-condições: imprime o banner do projeto; comportamento preservado da missão anterior.
- Valor de retorno em sucesso/falha: `void`.
- Quem aloca/libera a memória: não aloca nem libera memória.
- Invariantes preservadas: interface preservada.
- Testes associados: `test_missoes`

> miniplayer_executar
- Nome e assinatura: `int miniplayer_executar(void)`
- Pré-condições: `stdin` legível; fim de entrada (EOF) é aceito.
- Pós-condições: cria biblioteca vazia e player vazio; processa comandos do menu até a opção `0` ou EOF; entradas inválidas (opção, número, texto, posição, linha com mais de 255 bytes) são recusadas com mensagem, sem encerrar a aplicação. Ao encerrar, destrói o **player antes** da biblioteca (`player_destruir` e depois `lse_destruir(biblioteca, musica_destruir)`). **Não salva automaticamente ao sair**: salvar é sempre explícito (opção 11).
- Valor de retorno em sucesso/falha: `0` em execução normal (inclusive EOF); `1` se a sessão inicial não puder ser criada (libera o que foi criado).
- Quem aloca/libera a memória: aloca a sessão (biblioteca e player) e libera ambas ao final; as músicas pertencem à biblioteca e são liberadas por `musica_destruir` apenas em `lse_destruir` da biblioteca.
- Invariantes preservadas: durante o laço, `biblioteca` e `player` são não nulos; toda música referenciada pelo player (`atual`, `historico`, `avanco`, `proximos`) pertence à biblioteca corrente; como a aplicação **não exclui músicas**, não há referência pendente.
- Testes associados: `sistema_m11.sh`, `test_m11_san`

> Cadastro de música (opção 1)
- Nome e assinatura: `static void cmd_cadastrar(t_sessao *s)`
- Pré-condições: sessão válida.
- Pós-condições: lê ID, título, artista e duração; recusa ID que já exista na biblioteca (`lse_buscar` por ID), ID não numérico ou fora do intervalo de `int`, título ou artista vazios, com mais de 79 bytes ou contendo `;`, e duração negativa ou inválida. As regras de texto e duração são as mesmas exigidas por `biblioteca_salvar`, logo toda música cadastrada pode ser salva. Em sucesso, cria a música com `musica_criar` e insere no fim com `lse_inserir_fim`; se a inserção falhar, destrói a música ainda não inserida.
- Valor de retorno em sucesso/falha: `void`; informa o resultado por mensagem; em qualquer recusa a biblioteca fica inalterada.
- Quem aloca/libera a memória: aloca a `t_musica` e passa a posse à biblioteca em caso de sucesso; libera-a imediatamente se a inserção falhar.
- Invariantes preservadas: IDs únicos entre as músicas cadastradas na sessão; tamanho da biblioteca cresce em 1 somente em sucesso.
- Testes associados: `sistema_m11.sh`

> Localizar por ID e distinção de IDs duplicados (opção 3) e seleção por posição
- Nome e assinatura: `static void cmd_localizar(const t_sessao *s)`; `static t_musica *musica_na_posicao(const t_lse *, int pos)`; `static t_musica *pedir_musica(const t_sessao *s)`
- Pré-condições: sessão válida; posição inteira de 1 a `lse_tamanho(biblioteca)`.
- Pós-condições: localizar percorre a lista e mostra **todas** as ocorrências do ID, cada uma com sua posição (1 a n); se houver mais de uma, avisa que o ID está duplicado; se não houver nenhuma, informa. Não altera a biblioteca. IDs duplicados só podem vir de um arquivo carregado, pois o formato M10 preserva duplicatas e não exige unicidade. A **posição** na biblioteca é o que distingue músicas de mesmo ID e é a chave usada para selecionar e enfileirar. `musica_na_posicao` devolve `NULL` para posição menor que 1 ou maior que o tamanho.
- Valor de retorno em sucesso/falha: `void` (mensagens) para localizar; `pedir_musica` devolve a referência à música ou `NULL` com mensagem se a entrada for inválida.
- Quem aloca/libera a memória: não aloca nem libera memória; a referência devolvida pertence à biblioteca. Usa um contexto estático privado nos percursos (`lse_percorrer` só entrega a carga), sequencial e não reentrante.
- Invariantes preservadas: biblioteca inalterada.
- Testes associados: `sistema_m11.sh`

> Operações do player no menu (opções 4, 5, 6, 7, 8, 9 e 10)
- Selecionar (4): obtém a música por posição e chama `player_reproduzir`; enfileirar (6): obtém por posição e chama `player_enfileirar`; atual (5): `player_atual`; próxima (7): `player_proxima`; consumir fila (8): `player_proximo`; anterior (9): `player_anterior`; avançar (10): `player_avancar`.
- Pré-condições: sessão válida; as posições devem existir na biblioteca.
- Pós-condições: cada comando delega ao TAD correspondente, mantendo o contrato da M07 ou da M09, e traduz o retorno em mensagem. Estruturas vazias são tratadas sem encerrar: atual ou próxima inexistente mostram `(nenhuma)`; consumir com fila vazia informa `Fila vazia`; anterior ou avançar sem destino informam que não há música. Consumir verifica `player_proxima` antes de `player_proximo` para distinguir fila vazia de falha de alocação. Apenas selecionar e consumir a fila mudam a música atual; enfileirar não muda.
- Valor de retorno em sucesso/falha: `void`; falha de um TAD preserva o estado conforme os contratos acima.
- Quem aloca/libera a memória: o player só empresta referências; nenhuma música é criada nem liberada por esses comandos.
- Invariantes preservadas: sem `NULL` nas estruturas do player; o cenário integrado (A; enfileirar B e C; próximo → B; anterior → A; próxima continua C; avançar → B; anterior → A; próximo → C; avançar falha; fila vazia) produz exatamente a sequência da simulação da M09.
- Testes associados: `test_m11`, `test_m11_san`, `test_m11_proprio`, `sistema_m11.sh`

> Salvar (opção 11)
- Nome e assinatura: `static void cmd_salvar(const t_sessao *s)`
- Pré-condições: sessão válida; caminho informado ou Enter para o padrão `biblioteca.txt` (relativo ao diretório de execução).
- Pós-condições: chama `biblioteca_salvar`; em falha informa que a sessão foi mantida. Não altera biblioteca nem player; fila e histórico não são persistidos.
- Valor de retorno em sucesso/falha: `void`; mensagem de sucesso ou falha.
- Quem aloca/libera a memória: não aloca nem libera memória.
- Invariantes preservadas: sessão inalterada; arquivo antigo preservado se a validação falhar.
- Testes associados: `test_m11`, `test_m11_proprio`, `sistema_m11.sh`

> Carregar (opção 12)
- Nome e assinatura: `static void cmd_carregar(t_sessao *s)`
- Pré-condições: sessão válida; caminho informado ou Enter para o padrão `biblioteca.txt`.
- Pós-condições: prepara **tudo antes de trocar**: (1) `biblioteca_carregar` cria uma nova biblioteca; (2) `player_criar` cria um novo player vazio. Se (1) falhar, nada mais é feito; se (2) falhar, a nova biblioteca é destruída com `musica_destruir`; nos dois casos a sessão antiga continua intacta. Se ambos tiverem sucesso, destrói o player antigo, depois a biblioteca antiga e só então substitui os ponteiros. Após o sucesso, o player começa vazio (sem atual, histórico, avanço ou fila).
- Valor de retorno em sucesso/falha: `void`; informa sucesso com a quantidade de músicas ou falha com "Sessao preservada".
- Quem aloca/libera a memória: a nova biblioteca e o novo player são alocados antes da troca; o player e a biblioteca antigos são liberados na ordem player → biblioteca; nenhuma referência do novo player aponta para a biblioteca antiga.
- Invariantes preservadas: em qualquer falha, biblioteca e player antigos intactos; em sucesso, ordem e duplicatas do arquivo mantidas; sem referências pendentes.
- Testes associados: `test_m11` (recarga pelas APIs), `test_m11_proprio`, `sistema_m11.sh` (duas execuções e arquivo inválido)

> Invariantes da sessão (M11)
- A biblioteca possui as músicas; o player apenas empresta referências.
- Ordem de destruição: player antes da biblioteca (no encerramento e na troca por carga).
- A aplicação não oferece exclusão de músicas; se fosse oferecida, seria necessário garantir que nenhuma referência no player (atual, histórico, avanço ou fila) permanecesse apontando para a música removida.
- Fila, histórico e música atual não são persistidos.


## Invariantes da LSE
- `tamanho >= 0`.
- `tamanho == 0` se e somente se `inicio == NULL`.
- Há exatamente `tamanho` nós alcançáveis a partir de `inicio`.
- O último nó aponta para `NULL` e não há ciclos.

