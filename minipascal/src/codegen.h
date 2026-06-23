/* ============================================================
 * codegen.h - Gerador de Codigo Assembly x86-64 (NASM)
 *
 * Projeto: Toy Compiler - Mini-Pascal
 * ============================================================ */

#ifndef CODEGEN_H
#define CODEGEN_H

#include "ast.h"
#include "symtab.h"

/* Gera codigo assembly x86-64 (sintaxe NASM) a partir da AST
 * ja validada semanticamente, escrevendo no arquivo de saida. */
void codegen_generate(Node *program, Scope *global_scope, const char *output_path);

#endif /* CODEGEN_H */
