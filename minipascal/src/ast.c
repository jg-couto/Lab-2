/* ============================================================
 * ast.c - Implementacao dos construtores de nos da AST
 * ============================================================ */

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "ast.h"

Node *ast_root = NULL;

static Node *alloc_node(NodeKind kind, int line) {
    Node *n = (Node *) malloc(sizeof(Node));
    if (!n) {
        fprintf(stderr, "Erro fatal: falha de alocacao de memoria\n");
        exit(1);
    }
    n->kind = kind;
    n->line = line;
    return n;
}

Node *new_int_lit(int value, int line) {
    Node *n = alloc_node(NODE_INT_LIT, line);
    n->as.int_lit.value = value;
    return n;
}

Node *new_bool_lit(int value, int line) {
    Node *n = alloc_node(NODE_BOOL_LIT, line);
    n->as.bool_lit.value = value;
    return n;
}

Node *new_str_lit(char *value, int line) {
    Node *n = alloc_node(NODE_STR_LIT, line);
    n->as.str_lit.value = value;
    return n;
}

Node *new_var_ref(char *name, int line) {
    Node *n = alloc_node(NODE_VAR_REF, line);
    n->as.var_ref.name = name;
    return n;
}

Node *new_argc_ref(int line) {
    Node *n = alloc_node(NODE_ARGC_REF, line);
    return n;
}

Node *new_argv_ref(Node *index, int line) {
    Node *n = alloc_node(NODE_ARGV_REF, line);
    n->as.binop.left = index;
    n->as.binop.right = NULL;
    return n;
}

Node *new_binop(OpKind op, Node *left, Node *right, int line) {
    Node *n = alloc_node(NODE_BINOP, line);
    n->as.binop.op = op;
    n->as.binop.left = left;
    n->as.binop.right = right;
    return n;
}

Node *new_unop(OpKind op, Node *operand, int line) {
    Node *n = alloc_node(NODE_UNOP, line);
    n->as.unop.op = op;
    n->as.unop.operand = operand;
    return n;
}

Node *new_call(char *name, NodeList *args, int line) {
    Node *n = alloc_node(NODE_CALL, line);
    n->as.call.name = name;
    n->as.call.args = args;
    return n;
}

Node *new_call_stmt(char *name, NodeList *args, int line) {
    Node *n = alloc_node(NODE_CALL_STMT, line);
    n->as.call.name = name;
    n->as.call.args = args;
    return n;
}

Node *new_assign(char *name, Node *value, int line) {
    Node *n = alloc_node(NODE_ASSIGN, line);
    n->as.assign.name = name;
    n->as.assign.value = value;
    return n;
}

Node *new_if(Node *cond, Node *then_branch, Node *else_branch, int line) {
    Node *n = alloc_node(NODE_IF, line);
    n->as.if_stmt.cond = cond;
    n->as.if_stmt.then_branch = then_branch;
    n->as.if_stmt.else_branch = else_branch;
    return n;
}

Node *new_while(Node *cond, Node *body, int line) {
    Node *n = alloc_node(NODE_WHILE, line);
    n->as.while_stmt.cond = cond;
    n->as.while_stmt.body = body;
    return n;
}

Node *new_for(char *var, Node *from, Node *to, int is_downto, Node *body, int line) {
    Node *n = alloc_node(NODE_FOR, line);
    n->as.for_stmt.var = var;
    n->as.for_stmt.from = from;
    n->as.for_stmt.to = to;
    n->as.for_stmt.is_downto = is_downto;
    n->as.for_stmt.body = body;
    return n;
}

Node *new_write(NodeList *args, int line) {
    Node *n = alloc_node(NODE_WRITE, line);
    n->as.write_stmt.args = args;
    return n;
}

Node *new_writeln(NodeList *args, int line) {
    Node *n = alloc_node(NODE_WRITELN, line);
    n->as.write_stmt.args = args;
    return n;
}

Node *new_block(NodeList *stmts, int line) {
    Node *n = alloc_node(NODE_BLOCK, line);
    n->as.block.stmts = stmts;
    return n;
}

Node *new_var_decl(NodeList *names, VarType type, int line) {
    Node *n = alloc_node(NODE_VAR_DECL, line);
    n->as.var_decl.names = names;
    n->as.var_decl.var_type = type;
    return n;
}

Node *new_param(char *name, VarType type, int line) {
    Node *n = alloc_node(NODE_PARAM, line);
    n->as.param.name = name;
    n->as.param.param_type = type;
    return n;
}

Node *new_func_decl(char *name, NodeList *params, VarType ret_type,
                     NodeList *local_decls, Node *body, int line) {
    Node *n = alloc_node(NODE_FUNC_DECL, line);
    n->as.func_decl.name = name;
    n->as.func_decl.params = params;
    n->as.func_decl.return_type = ret_type;
    n->as.func_decl.local_decls = local_decls;
    n->as.func_decl.body = body;
    return n;
}

Node *new_proc_decl(char *name, NodeList *params,
                     NodeList *local_decls, Node *body, int line) {
    Node *n = alloc_node(NODE_PROC_DECL, line);
    n->as.func_decl.name = name;
    n->as.func_decl.params = params;
    n->as.func_decl.return_type = TYPE_VOID;
    n->as.func_decl.local_decls = local_decls;
    n->as.func_decl.body = body;
    return n;
}

Node *new_program(char *name, NodeList *decls, Node *body, int line) {
    Node *n = alloc_node(NODE_PROGRAM, line);
    n->as.program.name = name;
    n->as.program.decls = decls;
    n->as.program.body = body;
    return n;
}

NodeList *list_append(NodeList *list, Node *node) {
    NodeList *new_item = (NodeList *) malloc(sizeof(NodeList));
    new_item->node = node;
    new_item->next = NULL;

    if (!list) return new_item;

    NodeList *cur = list;
    while (cur->next) cur = cur->next;
    cur->next = new_item;
    return list;
}

NodeList *list_prepend(Node *node, NodeList *list) {
    NodeList *new_item = (NodeList *) malloc(sizeof(NodeList));
    new_item->node = node;
    new_item->next = list;
    return new_item;
}
