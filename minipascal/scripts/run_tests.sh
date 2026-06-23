#!/bin/bash
# ============================================================
# run_tests.sh - Script de compilacao e teste automatizado
#
# Projeto: Toy Compiler - Mini-Pascal
#
# Compila o compilador (mpc), compila os 4 programas de teste
# obrigatorios e executa cada um com valores de exemplo,
# validando a saida esperada.
# ============================================================

set -e

PROJECT_ROOT="$(cd "$(dirname "${BASH_SOURCE[0]}")/.." && pwd)"
cd "$PROJECT_ROOT"

GREEN='\033[0;32m'
RED='\033[0;31m'
NC='\033[0m'

echo "============================================================"
echo " Mini-Pascal Compiler - Build & Test"
echo "============================================================"

echo ""
echo "--- 1. Verificando ambiente ---"
make env-check

echo ""
echo "--- 2. Compilando o compilador (bin/mpc) ---"
make all

echo ""
echo "--- 3. Compilando os programas de teste ---"
make tests
make extra-tests

echo ""
echo "--- 4. Executando os programas de teste ---"
echo ""

check() {
    local desc="$1"
    local actual="$2"
    local expected="$3"
    if [ "$actual" == "$expected" ]; then
        echo -e "${GREEN}[OK]${NC} $desc -> '$actual'"
    else
        echo -e "${RED}[FALHOU]${NC} $desc -> obteve '$actual', esperava '$expected'"
    fi
}

echo "== factor =="
out=$(tests/factor 84 | xargs)
check "factor 84" "$out" "2 2 3 7"

out=$(tests/factor 100 | xargs)
check "factor 100" "$out" "2 2 5 5"

out=$(tests/factor 17 | xargs)
check "factor 17 (primo)" "$out" "17"

echo ""
echo "== isprime =="
out=$(tests/isprime 17); check "isprime 17" "$out" "true"
out=$(tests/isprime 18); check "isprime 18" "$out" "false"
out=$(tests/isprime 97); check "isprime 97" "$out" "true"
out=$(tests/isprime 1);  check "isprime 1"  "$out" "false"

echo ""
echo "== fibonacci =="
out=$(tests/fibonacci 0);  check "fibonacci 0"  "$out" "0"
out=$(tests/fibonacci 1);  check "fibonacci 1"  "$out" "1"
out=$(tests/fibonacci 10); check "fibonacci 10" "$out" "55"
out=$(tests/fibonacci 20); check "fibonacci 20" "$out" "6765"

echo ""
echo "== pidigits =="
out=$(tests/pidigits 5);  check "pidigits 5"  "$out" "3.14159"
out=$(tests/pidigits 10); check "pidigits 10" "$out" "3.1415926535"

echo ""
echo "== recursion_test (funcao recursiva: fatorial) =="
out=$(tests/recursion_test 5); check "fat(5)" "$out" "120"
out=$(tests/recursion_test 6); check "fat(6)" "$out" "720"

echo ""
echo "============================================================"
echo " Testes concluidos."
echo "============================================================"
