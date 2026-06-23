/* ============================================================
 * main.c - Driver principal do Mini-Pascal Compiler
 *
 * Uso: mpc <arquivo.pas> [-o saida.asm]
 *
 * Pipeline: lexer (Flex) -> parser (Bison, gera AST) ->
 *           analise semantica -> geracao de codigo (NASM x86-64)
 * ============================================================ */

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "ast.h"
#include "symtab.h"
#include "semantic.h"
#include "codegen.h"

extern FILE *yyin;
extern int yyparse(void);

int main(int argc, char **argv) {
    if (argc < 2) {
        fprintf(stderr, "Uso: %s <arquivo.pas> [-o saida.asm]\n", argv[0]);
        return 1;
    }

    const char *input_path = argv[1];
    char output_path[512];
    snprintf(output_path, sizeof(output_path), "out.asm");

    for (int i = 2; i < argc; i++) {
        if (strcmp(argv[i], "-o") == 0 && i + 1 < argc) {
            snprintf(output_path, sizeof(output_path), "%s", argv[i + 1]);
            i++;
        }
    }

    yyin = fopen(input_path, "r");
    if (!yyin) {
        fprintf(stderr, "Erro: nao foi possivel abrir o arquivo '%s'\n", input_path);
        return 1;
    }

    printf("[mpc] Analise lexica e sintatica de '%s'...\n", input_path);
    if (yyparse() != 0) {
        fprintf(stderr, "Falha na analise sintatica.\n");
        return 1;
    }
    fclose(yyin);

    if (!ast_root) {
        fprintf(stderr, "Erro: AST nao foi construida.\n");
        return 1;
    }

    printf("[mpc] Analise semantica...\n");
    Scope *global_scope = semantic_analyze(ast_root);

    printf("[mpc] Geracao de codigo assembly x86-64 -> '%s'...\n", output_path);
    codegen_generate(ast_root, global_scope, output_path);

    printf("[mpc] Compilacao concluida com sucesso.\n");
    return 0;
}
