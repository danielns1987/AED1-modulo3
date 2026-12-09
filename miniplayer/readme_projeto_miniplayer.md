# 🎵 MiniPlayer

Reprodutor de mídia em linha de comando (CLI) desenvolvido em **linguagem C**, projetado sob rigorosa modularização por Tipos Abstratos de Dados (TADs), gerenciamento dinâmico de memória e desenvolvimento orientado a contratos.

---

## 📋 Visão Geral

O **MiniPlayer** gerencia um catálogo musical em memória e em disco, permitindo organizar faixas, controlar uma fila de reprodução futura e navegar pelo histórico de músicas recém-executadas. O sistema separa claramente a interface de comandos, a lógica de controle de reprodução, as estruturas de dados lineares e a camada de persistência.

### Principais Funcionalidades
- **Gestão de Biblioteca (`lse`):** Cadastro, listagem, busca e remoção de músicas no acervo principal.
- **Fila de Reprodução (`fila`):** Enfileiramento de próximas faixas seguindo a política **FIFO** (*First-In, First-Out*).
- **Histórico de Execução (`pilha`):** Registro das músicas já tocadas seguindo a política **LIFO** (*Last-In, First-Out*), permitindo retroceder faixas.
- **Controle do Reprodutor (`player`):** Gerenciamento do estado atual de reprodução (*play*, avançar, retroceder e exibir status).
- **Persistência em Arquivo (`persistencia`):** Carregamento automático e salvamento do catálogo musical em `biblioteca.txt`.

---

## 🏗️ Arquitetura do Projeto

O código é organizado em camadas com dependências unidirecionais, separando contratos públicos (`include/`) das implementações privadas (`src/`):

```text
+---------------------------------------------------------------+
|                CAMADA 1: Interface CLI & Fachada              |
|            src/main.c  --->  src/miniplayer.c (.h)            |
+-------------------------------+-------------------------------+
                                |
                +---------------+---------------+
                v                               v
+-------------------------------+-------------------------------+
|    CAMADA 2: Controle         |    CAMADA 2: Persistência     |
|     src/player.c (.h)         |   src/persistencia.c (.h)     |
+-------+-------+-------+-------+---------------+---------------+
        |       |       |                       |
        v       v       v                       v
+---------+ +--------+ +---------+   +--------------------------+
| lse.c   | | fila.c | | pilha.c |   |      biblioteca.txt      |
| (Acervo)| | (FIFO) | | (LIFO)  |   |   (Armazenamento Texto)  |
+----+----+ +---+----+ +----+----+   +--------------------------+
     |          |           |
     +----------+-----------+
                v
+---------------------------------------------------------------+
|                 CAMADA 4: Entidade Base                       |
|                     src/musica.c (.h)                         |
+---------------------------------------------------------------+
```

---

## 📂 Estrutura de Diretórios

```text
miniplayer/
├── include/          # Cabeçalhos públicos e contratos dos TADs (.h)
├── src/              # Implementações dos módulos em C (.c)
├── tests/            # Testes unitários e script de teste de sistema (sistema_m11.sh)
├── missoes/          # Roteiros, checklists e testes incrementais (M02 a M11)
├── docs/             # Documentação técnica (arquitetura, contratos, relatórios)
├── build/            # Binários e executáveis de teste gerados na compilação
├── biblioteca.txt    # Arquivo de persistência do catálogo de músicas
└── Makefile          # Automação de compilação e execução da suíte de testes
```

---

## ⚙️ Compilação e Execução

### Pré-requisitos
- Compilador C (`gcc` ou `clang` com suporte ao padrão C99/C11)
- Utilitário `make`
- Ambiente POSIX / Linux / macOS (ou WSL no Windows)

### Compilando o Projeto
Na raiz do diretório `miniplayer/`, execute:

```bash
make
```

### Executando o MiniPlayer
Após a compilação, inicie a aplicação pelo terminal:

```bash
./build/miniplayer
```

---

## 🧪 Testes e Garantia de Qualidade

O projeto conta com verificação em múltiplos níveis:

1. **Testes Unitários por Módulo:**
   Validam isoladamente os TADs `musica`, `lse`, `fila` e `pilha` (`tests/test_*.c`).
2. **Testes Incrementais por Missão (`M02` a `M11`):**
   Cada etapa evolutiva possui seu próprio `Makefile.incremental` e casos de teste dedicados em `missoes/MXX/`.
3. **Verificação de Memória (Sanitizers):**
   O alvo instrumentado (`build/test_m11_san`) utiliza *AddressSanitizer* e *UndefinedBehaviorSanitizer* para detectar vazamentos de memória e acessos inválidos a ponteiros.
4. **Teste de Sistema Ponta a Ponta:**
   ```bash
   bash tests/sistema_m11.sh
   ```

---

## 📖 Documentação Complementar

Para detalhes aprofundados sobre pré-condições, pós-condições, propriedade de ponteiros (*ownership*) e histórico de decisões técnicas, consulte o diretório `docs/`:

- `docs/arquitetura.md` — Visão estrutural e fluxo de dados entre módulos.
- `docs/contratos.md` — Especificação formal das funções públicas de cada TAD.
- `docs/diario-de-bordo.md` — Registro das decisões tomadas ao longo das missões.
- `docs/relatorio-testes.md` — Evidências de validação e cobertura de testes.