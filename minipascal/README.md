# Mini-Pascal Toy Compiler

**Disciplina:** Compiladores — PUC-SP
**Equipe:**

* João Guilherme Costa Couto — 00332850
* Carlos Gabriel Gouveia — 00330936

Compilador completo para um subconjunto de Pascal (Mini-Pascal), construído com **Flex** + **Bison** + gerador próprio de **Assembly x86-64 (NASM)**.

> Documentação completa: \[docs/TUTORIAL.md](docs/TUTORIAL.md)

## Quickstart

```bash
# 1. Instalar dependencias (Ubuntu/Debian)
sudo apt install flex bison nasm gcc

# 2. Compilar o compilador (gera bin/mpc)
make all

# 3. Compilar os 4 programas de teste obrigatorios
make tests

# 4. Compilar e executar tudo, com validacao automatica de saida
bash scripts/run\_tests.sh
```

## Estrutura

```
src/        - codigo-fonte do compilador (lexer.l, parser.y, ast, semantic, codegen)
tests/      - programas de teste em Mini-Pascal (.pas)
scripts/    - script de build + teste automatizado
docs/       - tutorial completo + evidencias (saida do lexer/parser/asm)
build/      - artefatos intermediarios (gerado pelo make)
bin/        - executavel final do compilador mpc (gerado pelo make)
```

## Programas de teste

|Programa|Descrição|Exemplo|
|-|-|-|
|`factor.pas`|Fatoração em primos|`tests/factor 84` → `2 2 3 7`|
|`isprime.pas`|Teste de primalidade|`tests/isprime 17` → `true`|
|`fibonacci.pas`|N-ésimo Fibonacci|`tests/fibonacci 10` → `55`|
|`pidigits.pas`|Dígitos de π|`tests/pidigits 10` → `3.1415926535`|

Teste adicional: `tests/recursion\_test.pas` (fatorial recursivo) — valida chamadas de função recursivas, incluindo um bug real de sombreamento de escopo encontrado e corrigido durante o desenvolvimento (documentado na seção 10 do tutorial).

## Backend de geração de código

Este projeto usa **Assembly x86-64 (NASM)** como backend de geração de código nativo, em vez de LLVM IR. Veja a justificativa detalhada no início do [tutorial](docs/TUTORIAL.md).

## IA utilizada

Claude (Anthropic), Sonnet 4.6 — assistência na escrita e revisão do lexer, parser, gerador de código e documentação. Todo o código foi efetivamente compilado e testado durante o desenvolvimento. Detalhes na seção 11 do [tutorial](docs/TUTORIAL.md).

