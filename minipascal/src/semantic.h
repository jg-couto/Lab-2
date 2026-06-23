/* ============================================================
 * semantic.h - Analise Semantica (verificacao de tipos e
 *              declaracoes) para Mini-Pascal
 * ============================================================ */

#ifndef SEMANTIC_H
#define SEMANTIC_H

#include "ast.h"
#include "symtab.h"

/* Executa a analise semantica sobre a AST.
 * Aborta o programa (exit 1) com mensagem de erro caso encontre
 * problemas (variavel nao declarada, tipos incompativeis,
 * numero de argumentos incorreto, etc).
 * Retorna o escopo global preenchido, para ser reaproveitado
 * pelo gerador de codigo. */
Scope *semantic_analyze(Node *program);

#endif /* SEMANTIC_H */
