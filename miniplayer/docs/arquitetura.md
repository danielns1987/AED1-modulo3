# Arquitetura
## Componentes
| Módulo | Responsabilidade | Dependências |
|---|---|---|
| musica | Dados da música | biblioteca padrão |
| lse | Nós genéricos e encadeamento | biblioteca padrão |
| pilha | Política LIFO | lse |
| fila | Política FIFO | lse |
| player | Navegação (2 pilhas) + fila de próximas | pilha, fila, musica |
| persistencia | Salvar/carregar | lse, musica |
| miniplayer | Simulação e integração | demais TADs |


## Diagrama de dependências
main → miniplayer(menu/sessão) → { player → (pilha, fila) ; persistencia } → LSE → t_elem interno.


## Decisões técnicas
- *Por que void *?* Genericidade: a LSE não conhece t_musica; o tipo entra por
  callbacks (visitar, comparar, destruir). Zero código de música em lse.c.
- *Quem é dono das cargas?* A biblioteca (LSE). lse_destruir(biblioteca, musica_destruir)
  libera nós e músicas; pilha/fila/player usam callback NULL (referências emprestadas).
- *Referências compartilhadas?* Empréstimo sem posse: remover da fila/pilha devolve a
  carga sem liberá-la; nunca excluir música referenciada (exclusão não oferecida no menu).
- *Quando adicionar fim?* M08: inserção no fim passou de O(n) para O(1); invariantes
  revisados em todas as mutações (vazia: inicio=fim=NULL; um nó: inicio==fim; fim->prox==NULL).
- *Consulta antes de modificar:* player_proximo/anterior/avancar consultam topo/frente
  antes de qualquer remoção; o passo que aloca (empilhar) vem primeiro ⇒ falha preserva estado.
- *Preparar antes de trocar (M10/M11):* carregar cria nova biblioteca e novo player antes de
  destruir os antigos; falha em qualquer passo preserva a sessão; player destruído antes da biblioteca.
- *Validar antes de truncar (M10):* percurso de validação antes do fopen("w").
- *IDs duplicados (M11):* cadastro recusa ID repetido; duplicatas vindas de arquivo são
  distinguidas pela POSIÇÃO na listagem; seleção/enfileiramento por posição.


## Complexidades
inserir_inicio/remover_inicio/primeiro O(1); inserir_fim O(1);
buscar/remover/ordenado/percorrer O(n); pilha e fila O(1); anterior/avancar O(1);
reproduzir O(k) (k = avanço); proximo O(k+1); salvar/carregar O(n).


## Limitações reais
Seleção por posição O(n); sem exclusão de músicas; truncamento M01; sanitizer limpo
não é prova de correção.