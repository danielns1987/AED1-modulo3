CC = gcc
CFLAGS = -std=c11 -Wall -Wextra -Wpedantic -g -Iinclude
BUILD = build
APP = $(BUILD)/miniplayer

.PHONY: all test clean

all: $(APP)

$(BUILD):
	mkdir -p $(BUILD)

LIB_SRC = src/lse.c src/musica.c src/pilha.c src/fila.c src/player.c src/persistencia.c

$(APP): src/main.c src/miniplayer.c $(LIB_SRC) $(wildcard include/*.h) | $(BUILD)
	$(CC) $(CFLAGS) src/main.c src/miniplayer.c $(LIB_SRC) -o $@

$(BUILD)/test_musica: tests/test_musica.c src/musica.c | $(BUILD)
	$(CC) $(CFLAGS) $^ -o $@

$(BUILD)/test_lse: tests/test_lse.c src/lse.c | $(BUILD)
	$(CC) $(CFLAGS) $^ -o $@

$(BUILD)/test_pilha: tests/test_pilha.c src/pilha.c src/lse.c | $(BUILD)
	$(CC) $(CFLAGS) $^ -o $@

$(BUILD)/test_fila: tests/test_fila.c src/fila.c src/lse.c | $(BUILD)
	$(CC) $(CFLAGS) $^ -o $@

test: $(BUILD)/test_musica $(BUILD)/test_lse $(BUILD)/test_pilha $(BUILD)/test_fila
	@set -e; for t in $(BUILD)/test_musica $(BUILD)/test_lse $(BUILD)/test_pilha $(BUILD)/test_fila; do echo "== $$t =="; ./$$t; done

clean:
	rm -rf $(BUILD)

# -----------------------------------------------------------
# MiniPlayer: testes incrementais das missões
# -----------------------------------------------------------

# Descobre automaticamente as missões instaladas.
ARQUIVOS_MISSOES := $(wildcard missoes/M*/Makefile.incremental)

# Define os nomes dos testes, inclusive o da M02.
TESTES_MISSOES := $(patsubst missoes/M%/Makefile.incremental,test_m%,$(ARQUIVOS_MISSOES))

# Incorpora as regras de cada missão, sem alterar seus arquivos.
-include $(ARQUIVOS_MISSOES)

.PHONY: test_missoes

# Executa todos os testes das missões instaladas.
test_missoes: $(TESTES_MISSOES)


# -----------------------------------------------------------
# M11: teste próprio e teste de sistema
# -----------------------------------------------------------
.PHONY: test_m11_proprio test_sistema test_sistema_san

$(BUILD)/test_m11_proprio: tests/test_m11_proprio.c $(LIB_SRC) | $(BUILD)
	$(CC) $(CFLAGS) -fsanitize=address,undefined $^ -o $@

test_m11_proprio: $(BUILD)/test_m11_proprio
	./$(BUILD)/test_m11_proprio

# Duas execuções + arquivo inválido + EOF, com o executável normal.
test_sistema: $(APP)
	sh tests/sistema_m11.sh $(APP)

# O mesmo com ASan/UBSan: é a verificação de memória da aplicação.
$(BUILD)/miniplayer_san: src/main.c src/miniplayer.c $(LIB_SRC) $(wildcard include/*.h) | $(BUILD)
	$(CC) $(CFLAGS) -fsanitize=address,undefined src/main.c src/miniplayer.c $(LIB_SRC) -o $@

test_sistema_san: $(BUILD)/miniplayer_san
	sh tests/sistema_m11.sh $(BUILD)/miniplayer_san