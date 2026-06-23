/* ============================================================
 * semantic.c - Implementacao da Analise Semantica
 *
 * Projeto: Toy Compiler - Mini-Pascal
 *
 * Responsavel por:
 *  - Verificar se todas as variaveis/funcoes usadas foram
 *    declaradas (e nao redeclaradas no mesmo escopo)
 *  - Verificar compatibilidade de tipos em expressoes,
 *    atribuicoes e condicoes
 *  - Verificar numero e tipos de argumentos em chamadas de
 *    funcao/procedimento
 *
 * AI LLM usado: Claude (Anthropic) - assistencia na escrita e
 * revisao das regras de verificacao de tipos.
 * ============================================================ */

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "semantic.h"

static const char *type_name(VarType t) {
    switch (t) {
        case TYPE_INTEGER: return "integer";
        case TYPE_BOOLEAN: return "boolean";
        case TYPE_VOID:    return "void";
    }
    return "?";
}

static void sem_error(int line, const char *msg) {
    fprintf(stderr, "Erro semantico na linha %d: %s\n", line, msg);
    exit(1);
}

static Scope *global_scope = NULL;
static Symbol *current_function = NULL; /* funcao/procedimento sendo analisado, NULL se no nivel global */

static VarType check_expr(Node *expr, Scope *scope);
static void check_stmt(Node *stmt, Scope *scope);
static void check_decls(NodeList *decls, Scope *scope, int is_global);

static int list_length(NodeList *list) {
    int n = 0;
    for (NodeList *it = list; it; it = it->next) n++;
    return n;
}

static VarType check_expr(Node *expr, Scope *scope) {
    if (!expr) return TYPE_VOID;

    switch (expr->kind) {
        case NODE_INT_LIT:
            return TYPE_INTEGER;

        case NODE_BOOL_LIT:
            return TYPE_BOOLEAN;

        case NODE_STR_LIT:
            return TYPE_VOID; /* strings só são válidas como argumento de write/writeln */

        case NODE_ARGC_REF:
            return TYPE_INTEGER;

        case NODE_ARGV_REF: {
            VarType idx_t = check_expr(expr->as.binop.left, scope);
            if (idx_t != TYPE_INTEGER) {
                sem_error(expr->line, "indice de argv deve ser do tipo integer");
            }
            return TYPE_INTEGER;
        }

        case NODE_VAR_REF: {
            Symbol *sym = scope_lookup(scope, expr->as.var_ref.name);
            if (!sym) {
                char buf[256];
                snprintf(buf, sizeof(buf), "variavel '%s' nao declarada", expr->as.var_ref.name);
                sem_error(expr->line, buf);
            }
            if (sym->kind == SYM_FUNC || sym->kind == SYM_PROC) {
                char buf[256];
                snprintf(buf, sizeof(buf), "'%s' e uma funcao/procedimento, use parenteses para chamar", sym->name);
                sem_error(expr->line, buf);
            }
            return sym->type;
        }

        case NODE_BINOP: {
            VarType lt = check_expr(expr->as.binop.left, scope);
            VarType rt = check_expr(expr->as.binop.right, scope);
            OpKind op = expr->as.binop.op;

            if (op == OP_AND || op == OP_OR) {
                if (lt != TYPE_BOOLEAN || rt != TYPE_BOOLEAN) {
                    sem_error(expr->line, "operadores 'and'/'or' exigem operandos booleanos");
                }
                return TYPE_BOOLEAN;
            }
            if (op == OP_EQ || op == OP_NEQ || op == OP_LT || op == OP_LE || op == OP_GT || op == OP_GE) {
                if (lt != rt) {
                    sem_error(expr->line, "comparacao entre tipos incompativeis");
                }
                return TYPE_BOOLEAN;
            }
            /* aritmeticos: + - * div mod */
            if (lt != TYPE_INTEGER || rt != TYPE_INTEGER) {
                sem_error(expr->line, "operadores aritmeticos exigem operandos do tipo integer");
            }
            return TYPE_INTEGER;
        }

        case NODE_UNOP: {
            VarType t = check_expr(expr->as.unop.operand, scope);
            if (expr->as.unop.op == OP_NOT) {
                if (t != TYPE_BOOLEAN) sem_error(expr->line, "operador 'not' exige operando booleano");
                return TYPE_BOOLEAN;
            }
            /* OP_NEG */
            if (t != TYPE_INTEGER) sem_error(expr->line, "operador unario '-' exige operando integer");
            return TYPE_INTEGER;
        }

        case NODE_CALL: {
            Symbol *sym = scope_lookup_callable(scope, expr->as.call.name);
            if (!sym) {
                char buf[256];
                snprintf(buf, sizeof(buf), "funcao '%s' nao declarada", expr->as.call.name);
                sem_error(expr->line, buf);
            }
            if (sym->kind != SYM_FUNC) {
                char buf[256];
                snprintf(buf, sizeof(buf), "'%s' nao e uma funcao", sym->name);
                sem_error(expr->line, buf);
            }
            int n_args = list_length(expr->as.call.args);
            if (n_args != sym->n_params) {
                char buf[256];
                snprintf(buf, sizeof(buf), "funcao '%s' espera %d argumento(s), recebeu %d",
                         sym->name, sym->n_params, n_args);
                sem_error(expr->line, buf);
            }
            int i = 0;
            for (NodeList *a = expr->as.call.args; a; a = a->next, i++) {
                VarType at = check_expr(a->node, scope);
                if (at != sym->param_types[i]) {
                    char buf[256];
                    snprintf(buf, sizeof(buf),
                             "argumento %d de '%s' deveria ser %s",
                             i + 1, sym->name, type_name(sym->param_types[i]));
                    sem_error(expr->line, buf);
                }
            }
            return sym->type;
        }

        default:
            sem_error(expr->line, "expressao invalida");
    }
    return TYPE_VOID;
}

static void check_write_args(NodeList *args, Scope *scope) {
    for (NodeList *a = args; a; a = a->next) {
        if (a->node->kind == NODE_STR_LIT) continue; /* strings sempre ok em write/writeln */
        VarType t = check_expr(a->node, scope);
        if (t != TYPE_INTEGER && t != TYPE_BOOLEAN) {
            sem_error(a->node->line, "write/writeln so aceita integer, boolean ou string");
        }
    }
}

static void check_stmt(Node *stmt, Scope *scope) {
    if (!stmt) return;

    switch (stmt->kind) {
        case NODE_ASSIGN: {
            Symbol *sym = scope_lookup(scope, stmt->as.assign.name);
            if (!sym) {
                char buf[256];
                snprintf(buf, sizeof(buf), "variavel '%s' nao declarada", stmt->as.assign.name);
                sem_error(stmt->line, buf);
            }
            if (sym->kind == SYM_FUNC || sym->kind == SYM_PROC) {
                sem_error(stmt->line, "nao e possivel atribuir valor a uma funcao/procedimento");
            }
            VarType vt = check_expr(stmt->as.assign.value, scope);
            if (vt != sym->type) {
                char buf[256];
                snprintf(buf, sizeof(buf), "atribuicao incompativel: '%s' e do tipo %s",
                         sym->name, type_name(sym->type));
                sem_error(stmt->line, buf);
            }
            break;
        }

        case NODE_IF: {
            VarType ct = check_expr(stmt->as.if_stmt.cond, scope);
            if (ct != TYPE_BOOLEAN) sem_error(stmt->line, "condicao do 'if' deve ser booleana");
            check_stmt(stmt->as.if_stmt.then_branch, scope);
            check_stmt(stmt->as.if_stmt.else_branch, scope);
            break;
        }

        case NODE_WHILE: {
            VarType ct = check_expr(stmt->as.while_stmt.cond, scope);
            if (ct != TYPE_BOOLEAN) sem_error(stmt->line, "condicao do 'while' deve ser booleana");
            check_stmt(stmt->as.while_stmt.body, scope);
            break;
        }

        case NODE_FOR: {
            Symbol *sym = scope_lookup(scope, stmt->as.for_stmt.var);
            if (!sym) {
                char buf[256];
                snprintf(buf, sizeof(buf), "variavel '%s' nao declarada", stmt->as.for_stmt.var);
                sem_error(stmt->line, buf);
            }
            if (sym->type != TYPE_INTEGER) sem_error(stmt->line, "variavel de controle do 'for' deve ser integer");
            VarType ft = check_expr(stmt->as.for_stmt.from, scope);
            VarType tt = check_expr(stmt->as.for_stmt.to, scope);
            if (ft != TYPE_INTEGER || tt != TYPE_INTEGER) {
                sem_error(stmt->line, "limites do 'for' devem ser integer");
            }
            check_stmt(stmt->as.for_stmt.body, scope);
            break;
        }

        case NODE_WRITE:
        case NODE_WRITELN:
            check_write_args(stmt->as.write_stmt.args, scope);
            break;

        case NODE_CALL_STMT: {
            Symbol *sym = scope_lookup_callable(scope, stmt->as.call.name);
            if (!sym) {
                char buf[256];
                snprintf(buf, sizeof(buf), "procedimento/funcao '%s' nao declarado", stmt->as.call.name);
                sem_error(stmt->line, buf);
            }
            if (sym->kind != SYM_PROC && sym->kind != SYM_FUNC) {
                sem_error(stmt->line, "identificador chamado nao e procedimento/funcao");
            }
            int n_args = list_length(stmt->as.call.args);
            if (n_args != sym->n_params) {
                char buf[256];
                snprintf(buf, sizeof(buf), "'%s' espera %d argumento(s), recebeu %d",
                         sym->name, sym->n_params, n_args);
                sem_error(stmt->line, buf);
            }
            int i = 0;
            for (NodeList *a = stmt->as.call.args; a; a = a->next, i++) {
                VarType at = check_expr(a->node, scope);
                if (at != sym->param_types[i]) {
                    sem_error(stmt->line, "tipo de argumento incompativel na chamada");
                }
            }
            break;
        }

        case NODE_BLOCK:
            for (NodeList *s = stmt->as.block.stmts; s; s = s->next) {
                check_stmt(s->node, scope);
            }
            break;

        default:
            sem_error(stmt->line, "comando invalido");
    }
}

static void check_decls(NodeList *decls, Scope *scope, int is_global) {
    for (NodeList *d = decls; d; d = d->next) {
        Node *decl = d->node;

        if (decl->kind == NODE_VAR_DECL) {
            for (NodeList *n = decl->as.var_decl.names; n; n = n->next) {
                const char *name = n->node->as.var_ref.name;
                if (scope_lookup_local(scope, name)) {
                    char buf[256];
                    snprintf(buf, sizeof(buf), "variavel '%s' redeclarada", name);
                    sem_error(decl->line, buf);
                }
                scope_define(scope, name, SYM_VAR, decl->as.var_decl.var_type, is_global);
            }
        } else if (decl->kind == NODE_FUNC_DECL || decl->kind == NODE_PROC_DECL) {
            const char *name = decl->as.func_decl.name;
            if (scope_lookup_local(scope, name)) {
                char buf[256];
                snprintf(buf, sizeof(buf), "'%s' redeclarado", name);
                sem_error(decl->line, buf);
            }
            SymKind kind = (decl->kind == NODE_FUNC_DECL) ? SYM_FUNC : SYM_PROC;
            Symbol *sym = scope_define(scope, name, kind, decl->as.func_decl.return_type, is_global);

            int n_params = list_length(decl->as.func_decl.params);
            sym->n_params = n_params;
            sym->param_types = (VarType *) malloc(sizeof(VarType) * (n_params > 0 ? n_params : 1));
            int i = 0;
            for (NodeList *p = decl->as.func_decl.params; p; p = p->next, i++) {
                sym->param_types[i] = p->node->as.param.param_type;
            }
        }
    }

    /* segunda passada: verifica corpo das funcoes/procedimentos (precisam ver
       todas as funcoes irmas, inclusive recursao e chamadas futuras) */
    for (NodeList *d = decls; d; d = d->next) {
        Node *decl = d->node;
        if (decl->kind != NODE_FUNC_DECL && decl->kind != NODE_PROC_DECL) continue;

        Scope *fn_scope = scope_new(scope);
        Symbol *fn_sym = scope_lookup_local(scope, decl->as.func_decl.name);
        Symbol *prev_fn = current_function;
        current_function = fn_sym;

        for (NodeList *p = decl->as.func_decl.params; p; p = p->next) {
            scope_define(fn_scope, p->node->as.param.name, SYM_PARAM, p->node->as.param.param_type, 0);
        }
        /* permite usar o proprio nome de funcao como "variavel de retorno" (estilo Pascal) */
        if (decl->kind == NODE_FUNC_DECL) {
            scope_define(fn_scope, decl->as.func_decl.name, SYM_RETVAR, decl->as.func_decl.return_type, 0);
        }

        check_decls(decl->as.func_decl.local_decls, fn_scope, 0);
        check_stmt(decl->as.func_decl.body, fn_scope);

        current_function = prev_fn;
    }
}

Scope *semantic_analyze(Node *program) {
    if (program->kind != NODE_PROGRAM) {
        sem_error(0, "raiz da AST nao e um programa valido");
    }

    global_scope = scope_new(NULL);
    check_decls(program->as.program.decls, global_scope, 1);
    check_stmt(program->as.program.body, global_scope);

    return global_scope;
}
