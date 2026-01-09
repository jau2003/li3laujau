CC = gcc
CFLAGS = -Wall -Wextra -Iinclude `pkg-config --cflags glib-2.0` -g -O2
LDFLAGS = `pkg-config --libs glib-2.0` -lm

# Diretórios
BIN_DIR = bin
BLD_DIR = build
SRC_DIR = src
SAIDA = resultados

# Arquivos fonte comuns (tudo exceto o main do programa-principal)
COMMON_SRC = $(filter-out $(SRC_DIR)/main.c,$(wildcard $(SRC_DIR)/*.c))
COMMON_OBJS = $(patsubst $(SRC_DIR)/%.c,$(BLD_DIR)/%.o,$(COMMON_SRC))

# Executáveis
PROGRAM = programa-principal
TEST_PROGRAM = programa-testes

# Fonte do programa de testes
TEST_SRC = tests/programa-testes.c
TEST_OBJ = $(BLD_DIR)/programa-testes.o

# Meta padrão
.DEFAULT_GOAL = all

#==========================================================================

all: $(PROGRAM) $(TEST_PROGRAM)

$(PROGRAM): $(BLD_DIR)/main.o $(COMMON_OBJS)
	@echo "Linking $(PROGRAM)..."
	$(CC) $(CFLAGS) $^ $(LDFLAGS) -o $@
	@echo "Build complete!"

$(TEST_PROGRAM): $(TEST_OBJ) $(COMMON_OBJS)
	@echo "Linking $(TEST_PROGRAM)..."
	$(CC) $(CFLAGS) $^ $(LDFLAGS) -o $@
	@echo "Build complete!"

#==========================================================================
$(BLD_DIR)/%.o: $(SRC_DIR)/%.c
	@mkdir -p $(BLD_DIR)
	@echo "Compiling $<..."
	$(CC) $(CFLAGS) -c $< -o $@

$(TEST_OBJ): $(TEST_SRC)
	@mkdir -p $(BLD_DIR)
	@echo "Compiling $<..."
	$(CC) $(CFLAGS) -c $< -o $@

#==========================================================================
.PHONY: setup
setup:
	@mkdir -p $(BLD_DIR)
	@mkdir -p $(SAIDA)
	@echo "Directories created!"

#==========================================================================
.PHONY: clean
clean:
	@echo "Cleaning build artifacts..."
	@rm -rf $(BLD_DIR)
	@rm -rf $(SAIDA)
	@rm -f $(PROGRAM)
	@rm -f $(TEST_PROGRAM)
	@echo "Clean complete!"

#==========================================================================
.PHONY: run
run: $(PROGRAM)
	@echo "Running $(PROGRAM)..."
	./$(PROGRAM) $(ARGS)

#==========================================================================
.PHONY: help
help:
	@echo "Available targets:"
	@echo "  all        - Build the program (default)"
	@echo "  setup      - Create necessary directories"
	@echo "  clean      - Remove build artifacts"
	@echo "  run        - Run the program (use ARGS='<csv_dir> <commands>')"
	@echo "  help       - Show this help message"