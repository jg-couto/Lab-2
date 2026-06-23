/* ============================================================
 * ast.h - Definicao da AST (Arvore de Sintaxe Abstrata)
 *
 * Projeto: Toy Compiler - Mini-Pascal
 *
 * Cada construcao da linguagem (expressoes, comandos,
 * declaracoes) e representada por um no da AST construido
 * pelas acoes semanticas em parser.y
 * ============================================================ */

#ifndef AST_H
#define AST_H

typedef enum {
    /* Expressoes */
    NODE_INT_LIT,
    NODE_BOOL_LIT,
    NODE_STR_LIT,
    NODE_VAR_REF,
    NODE_ARGC_REF,
    NODE_ARGV_REF,
    NODE_BINOP,
    NODE_UNOP,
    NODE_CALL,

    /* Comandos */
    NODE_ASSIGN,
    NODE_IF,
    NODE_WHILE,
    NODE_FOR,
    NODE_WRITE,
    NODE_WRITELN,
    NODE_BLOCK,
    NODE_CALL_STMT,

    /* Declaracoes / Programa */
    NODE_VAR_DECL,
    NODE_PARAM,
    NODE_FUNC_DECL,
    NODE_PROC_DECL,
    NODE_PROGRAM
} NodeKind;

typedef enum {
    OP_ADD, OP_SUB, OP_MUL, OP_DIV, OP_MOD,
    OP_EQ, OP_NEQ, OP_LT, OP_LE, OP_GT, OP_GE,
    OP_AND, OP_OR, OP_NOT, OP_NEG
} OpKind;

typedef enum {
    TYPE_INTEGER,
    TYPE_BOOLEAN,
    TYPE_VOID
} VarType;

typedef struct Node Node;

/* Lista encadeada generica de nos (usada para statements, params, args, decls) */
typedef struct NodeList {
    Node *node;
    struct NodeList *next;
} NodeList;

struct Node {
    NodeKind kind;
    int line;

    union {
        /* NODE_INT_LIT */
        struct { int value; } int_lit;

        /* NODE_BOOL_LIT */
        struct { int value; } bool_lit;

        /* NODE_STR_LIT */
        struct { char *value; } str_lit;

        /* NODE_VAR_REF */
        struct { char *name; } var_ref;

        /* NODE_BINOP */
        struct { OpKind op; Node *left; Node *right; } binop;

        /* NODE_UNOP */
        struct { OpKind op; Node *operand; } unop;

        /* NODE_CALL / NODE_CALL_STMT */
        struct { char *name; NodeList *args; } call;

        /* NODE_ASSIGN */
        struct { char *name; Node *value; } assign;

        /* NODE_IF */
        struct { Node *cond; Node *then_branch; Node *else_branch; } if_stmt;

        /* NODE_WHILE */
        struct { Node *cond; Node *body; } while_stmt;

        /* NODE_FOR */
        struct { char *var; Node *from; Node *to; int is_downto; Node *body; } for_stmt;

        /* NODE_WRITE / NODE_WRITELN */
        struct { NodeList *args; } write_stmt;

        /* NODE_BLOCK */
        struct { NodeList *stmts; } block;

        /* NODE_VAR_DECL */
        struct { NodeList *names; VarType var_type; } var_decl;

        /* NODE_PARAM */
        struct { char *name; VarType param_type; } param;

        /* NODE_FUNC_DECL / NODE_PROC_DECL */
        struct {
            char *name;
            NodeList *params;
            VarType return_type;   /* TYPE_VOID para procedure */
            NodeList *local_decls;
            Node *body;
        } func_decl;

        /* NODE_PROGRAM */
        struct {
            char *name;
            NodeList *decls;       /* var decls globais e func/proc decls */
            Node *body;
        } program;
    } as;
};

/* ---- Construtores ---- */
Node *new_int_lit(int value, int line);
Node *new_bool_lit(int value, int line);
Node *new_str_lit(char *value, int line);
Node *new_var_ref(char *name, int line);
Node *new_argc_ref(int line);
Node *new_argv_ref(Node *index, int line);
Node *new_binop(OpKind op, Node *left, Node *right, int line);
Node *new_unop(OpKind op, Node *operand, int line);
Node *new_call(char *name, NodeList *args, int line);
Node *new_call_stmt(char *name, NodeList *args, int line);

Node *new_assign(char *name, Node *value, int line);
Node *new_if(Node *cond, Node *then_branch, Node *else_branch, int line);
Node *new_while(Node *cond, Node *body, int line);
Node *new_for(char *var, Node *from, Node *to, int is_downto, Node *body, int line);
Node *new_write(NodeList *args, int line);
Node *new_writeln(NodeList *args, int line);
Node *new_block(NodeList *stmts, int line);

Node *new_var_decl(NodeList *names, VarType type, int line);
Node *new_param(char *name, VarType type, int line);
Node *new_func_decl(char *name, NodeList *params, VarType ret_type,
                     NodeList *local_decls, Node *body, int line);
Node *new_proc_decl(char *name, NodeList *params,
                     NodeList *local_decls, Node *body, int line);
Node *new_program(char *name, NodeList *decls, Node *body, int line);

NodeList *list_append(NodeList *list, Node *node);
NodeList *list_prepend(Node *node, NodeList *list);

extern Node *ast_root;

#endif /* AST_H */
