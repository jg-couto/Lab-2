# ============================================================
# Makefile - Mini-Pascal Toy Compiler
#
# Targets principais:
#   make            - compila o compilador (bin/mpc)
#   make tests      - compila os 4 programas de teste (.pas -> executavel nativo)
#   make run-tests  - executa os 4 programas de teste com argumentos de exemplo
#   make clean      - remove artefatos gerados
#
# Pipeline para cada programa .pas:
#   mpc programa.pas -o programa.asm   (Flex + Bison + analise semantica + codegen)
#   nasm -f elf64 programa.asm -o programa.o
#   gcc programa.o -o programa -no-pie  (link com libc para printf/atoll/exit)
# ============================================================

CC      = gcc
CFLAGS  = -Wall -Wno-unused-function -g -Isrc
LEX     = flex
YACC    = bison
NASM    = nasm
NASMFLAGS = -f elf64

SRC_DIR   = src
BUILD_DIR = build
BIN_DIR   = bin
TEST_DIR  = tests

COMPILER  = $(BIN_DIR)/mpc

# Fontes C "estaticos" (nao gerados)
C_SOURCES = $(SRC_DIR)/ast.c $(SRC_DIR)/symtab.c $(SRC_DIR)/semantic.c \
            $(SRC_DIR)/codegen.c $(SRC_DIR)/main.c

OBJECTS = $(BUILD_DIR)/ast.o $(BUILD_DIR)/symtab.o $(BUILD_DIR)/semantic.o \
          $(BUILD_DIR)/codegen.o $(BUILD_DIR)/main.o \
          $(BUILD_DIR)/lex.o $(BUILD_DIR)/parser.o

TEST_PROGRAMS = factor isprime fibonacci pidigits
EXTRA_TESTS = smoke_test recursion_test

.PHONY: all clean tests run-tests dirs env-check

all: dirs $(COMPILER)

dirs:
	@mkdir -p $(BUILD_DIR) $(BIN_DIR)

# ---------- Geracao do parser (Bison) ----------
# parser.tab.c e parser.tab.h sao gerados juntos por uma unica invocacao do bison.
$(BUILD_DIR)/parser.tab.c: $(SRC_DIR)/parser.y | dirs
	$(YACC) -d -v -o $(BUILD_DIR)/parser.tab.c $(SRC_DIR)/parser.y

$(BUILD_DIR)/parser.tab.h: $(BUILD_DIR)/parser.tab.c
	@true

# ---------- Geracao do lexer (Flex) ----------
$(BUILD_DIR)/lex.yy.c: $(SRC_DIR)/lexer.l $(BUILD_DIR)/parser.tab.h | dirs
	$(LEX) -o $(BUILD_DIR)/lex.yy.c $(SRC_DIR)/lexer.l

# ---------- Objetos ----------
$(BUILD_DIR)/lex.o: $(BUILD_DIR)/lex.yy.c
	$(CC) $(CFLAGS) -I$(BUILD_DIR) -c $(BUILD_DIR)/lex.yy.c -o $@

$(BUILD_DIR)/parser.o: $(BUILD_DIR)/parser.tab.c
	$(CC) $(CFLAGS) -I$(BUILD_DIR) -c $(BUILD_DIR)/parser.tab.c -o $@

$(BUILD_DIR)/ast.o: $(SRC_DIR)/ast.c $(SRC_DIR)/ast.h
	$(CC) $(CFLAGS) -c $(SRC_DIR)/ast.c -o $@

$(BUILD_DIR)/symtab.o: $(SRC_DIR)/symtab.c $(SRC_DIR)/symtab.h
	$(CC) $(CFLAGS) -c $(SRC_DIR)/symtab.c -o $@

$(BUILD_DIR)/semantic.o: $(SRC_DIR)/semantic.c $(SRC_DIR)/semantic.h
	$(CC) $(CFLAGS) -c $(SRC_DIR)/semantic.c -o $@

$(BUILD_DIR)/codegen.o: $(SRC_DIR)/codegen.c $(SRC_DIR)/codegen.h
	$(CC) $(CFLAGS) -c $(SRC_DIR)/codegen.c -o $@

$(BUILD_DIR)/main.o: $(SRC_DIR)/main.c
	$(CC) $(CFLAGS) -I$(BUILD_DIR) -c $(SRC_DIR)/main.c -o $@

# ---------- Link do compilador ----------
$(COMPILER): $(OBJECTS)
	$(CC) $(OBJECTS) -o $(COMPILER) -lfl

# ---------- Compilacao dos programas de teste ----------
# Para cada programa .pas: gera .asm (via mpc), monta com nasm, linka com gcc.
tests: all
	@for prog in $(TEST_PROGRAMS); do \
		echo "=== Compilando $$prog.pas ==="; \
		$(COMPILER) $(TEST_DIR)/$$prog.pas -o $(TEST_DIR)/$$prog.asm || exit 1; \
		$(NASM) $(NASMFLAGS) $(TEST_DIR)/$$prog.asm -o $(TEST_DIR)/$$prog.o || exit 1; \
		$(CC) $(TEST_DIR)/$$prog.o -o $(TEST_DIR)/$$prog -no-pie || exit 1; \
		echo "-> $(TEST_DIR)/$$prog gerado com sucesso"; \
	done

# Compila tambem os testes extras (smoke_test, recursion_test) que demonstram
# recursos adicionais (funcoes, if/else, for, recursao) alem dos 4 obrigatorios.
extra-tests: all
	@for prog in $(EXTRA_TESTS); do \
		echo "=== Compilando $$prog.pas ==="; \
		$(COMPILER) $(TEST_DIR)/$$prog.pas -o $(TEST_DIR)/$$prog.asm || exit 1; \
		$(NASM) $(NASMFLAGS) $(TEST_DIR)/$$prog.asm -o $(TEST_DIR)/$$prog.o || exit 1; \
		$(CC) $(TEST_DIR)/$$prog.o -o $(TEST_DIR)/$$prog -no-pie || exit 1; \
		echo "-> $(TEST_DIR)/$$prog gerado com sucesso"; \
	done

# ---------- Execucao dos programas de teste com valores de exemplo ----------
run-tests: tests
	@echo ""
	@echo "=== factor 84 (esperado: 2 2 3 7) ==="
	@$(TEST_DIR)/factor 84
	@echo ""
	@echo "=== isprime 17 (esperado: true) ==="
	@$(TEST_DIR)/isprime 17
	@echo "=== isprime 18 (esperado: false) ==="
	@$(TEST_DIR)/isprime 18
	@echo ""
	@echo "=== fibonacci 10 (esperado: 55) ==="
	@$(TEST_DIR)/fibonacci 10
	@echo ""
	@echo "=== pidigits 10 (esperado: 3.1415926535) ==="
	@$(TEST_DIR)/pidigits 10

# ---------- Verificacao do ambiente (evidencia das ferramentas) ----------
env-check:
	@echo "=== gcc -v ===";        gcc -v 2>&1 | tail -1
	@echo "=== flex --version ==="; flex --version
	@echo "=== bison --version ==="; bison --version | head -1
	@echo "=== nasm -v ===";        nasm -v
	@echo "=== clang --version ==="; clang --version 2>&1 | head -1 || echo "clang nao instalado (nao utilizado neste projeto, backend e NASM)"
	@echo "=== llvm-config --version ==="; llvm-config --version 2>&1 || echo "llvm-config nao instalado (nao utilizado neste projeto, backend e NASM)"

clean:
	rm -rf $(BUILD_DIR) $(BIN_DIR)
	rm -f $(TEST_DIR)/*.o $(TEST_DIR)/*.asm
	rm -f $(TEST_DIR)/factor $(TEST_DIR)/isprime $(TEST_DIR)/fibonacci $(TEST_DIR)/pidigits
	rm -f $(TEST_DIR)/smoke_test $(TEST_DIR)/recursion_test
