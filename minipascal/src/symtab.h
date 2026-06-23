/* ============================================================
 * symtab.h - Tabela de Simbolos
 *
 * Projeto: Toy Compiler - Mini-Pascal
 *
 * Usada tanto na analise semantica (verificacao de tipos,
 * variaveis declaradas) quanto na geracao de codigo
 * (calculo de offsets na pilha para variaveis locais).
 * ============================================================ */

#ifndef SYMTAB_H
#define SYMTAB_H

#include "ast.h"

typedef enum {
    SYM_VAR,
    SYM_PARAM,
    SYM_FUNC,
    SYM_PROC,
    SYM_RETVAR   /* variavel de retorno implicita (mesmo nome da funcao), visivel so dentro do corpo */
} SymKind;

typedef struct Symbol {
    char *name;
    SymKind kind;
    VarType type;       /* tipo da variavel ou retorno (p/ funcoes) */
    int offset;          /* offset em bytes a partir de rbp (variaveis locais/params) */
    int is_global;        /* 1 se variavel global, 0 se local */
    int n_params;          /* numero de parametros, se for funcao/procedimento */
    VarType *param_types;  /* tipos dos parametros, se for funcao/procedimento */
    struct Symbol *next;
} Symbol;

typedef struct Scope {
    Symbol *symbols;
    struct Scope *parent;
} Scope;

Scope *scope_new(Scope *parent);
Symbol *scope_define(Scope *scope, const char *name, SymKind kind, VarType type, int is_global);
Symbol *scope_lookup(Scope *scope, const char *name);
Symbol *scope_lookup_local(Scope *scope, const char *name);
/* Busca um simbolo chamavel (funcao/procedimento), ignorando uma
   variavel de retorno implicita (SYM_RETVAR) que possa sombrear o
   nome no escopo local, e continuando a busca no escopo pai. */
Symbol *scope_lookup_callable(Scope *scope, const char *name);

#endif /* SYMTAB_H */
