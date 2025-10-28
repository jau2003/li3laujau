CC = gcc
CFLAGS = -Wall -Iinclude `pkg-config --cflags glib-2.0` -g
LDFLAGS = `pkg-config --libs glib-2.0` -lm

# Diretórios
BIN_DIR = bin
BLD_DIR = build
SRC_DIR = src
SAIDA = resultados

# Arquivos fonte e objetos
SRC = $(wildcard $(SRC_DIR)/*.c)
OBJS = $(patsubst $(SRC_DIR)/%.c,$(BLD_DIR)/%.o,$(SRC))

# Executáveis
PROGRAM = programa-principal

# Meta padrão
.DEFAULT_GOAL = all

#==========================================================================

all: $(PROGRAM)

$(PROGRAM): $(OBJS)
	$(CC) $(CFLAGS) $^ $(LDFLAGS) -o $@

#==========================================================================
$(BLD_DIR)/%.o: $(SRC_DIR)/%.c
	@mkdir -p $(BLD_DIR)
	$(CC) $(CFLAGS) -c $< -o $@

#==========================================================================
.PHONY: setup
setup:
	@mkdir -p $(BLD_DIR)
	@mkdir -p $(SAIDA)

#==========================================================================
.PHONY: clean
clean:
	@rm -rf $(BLD_DIR)
	@rm -rf $(SAIDA)
	@rm -f $(PROGRAM)
