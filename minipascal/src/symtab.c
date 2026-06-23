/* ============================================================
 * symtab.c - Implementacao da Tabela de Simbolos
 * ============================================================ */

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "symtab.h"

Scope *scope_new(Scope *parent) {
    Scope *s = (Scope *) malloc(sizeof(Scope));
    s->symbols = NULL;
    s->parent = parent;
    return s;
}

Symbol *scope_define(Scope *scope, const char *name, SymKind kind, VarType type, int is_global) {
    Symbol *sym = (Symbol *) malloc(sizeof(Symbol));
    sym->name = strdup(name);
    sym->kind = kind;
    sym->type = type;
    sym->offset = 0;
    sym->is_global = is_global;
    sym->n_params = 0;
    sym->param_types = NULL;
    sym->next = scope->symbols;
    scope->symbols = sym;
    return sym;
}

Symbol *scope_lookup_local(Scope *scope, const char *name) {
    for (Symbol *s = scope->symbols; s; s = s->next) {
        if (strcmp(s->name, name) == 0) return s;
    }
    return NULL;
}

Symbol *scope_lookup(Scope *scope, const char *name) {
    for (Scope *sc = scope; sc; sc = sc->parent) {
        Symbol *s = scope_lookup_local(sc, name);
        if (s) return s;
    }
    return NULL;
}

Symbol *scope_lookup_callable(Scope *scope, const char *name) {
    for (Scope *sc = scope; sc; sc = sc->parent) {
        Symbol *s = scope_lookup_local(sc, name);
        if (s && s->kind == SYM_RETVAR) continue; /* pula a variavel de retorno, continua subindo */
        if (s) return s;
    }
    return NULL;
}
