/* ============================================================
 * codegen.c - Gerador de Codigo Assembly x86-64 (NASM)
 *
 * Projeto: Toy Compiler - Mini-Pascal
 *
 * Estrategia:
 *  - Cada variavel ocupa 8 bytes (inteiros e booleanos usados
 *    como 0/1 em registrador de 64 bits, simplificando o
 *    gerenciamento de pilha).
 *  - Variaveis globais ficam na secao .bss; locais/parametros
 *    ficam na pilha, em offsets negativos a partir de rbp.
 *  - Convencao de chamada System V AMD64: os primeiros 6
 *    argumentos inteiros vao em rdi, rsi, rdx, rcx, r8, r9.
 *  - write/writeln chamam printf da libc (linkado com gcc).
 *  - argc/argv do programa Mini-Pascal vem dos argc/argv reais
 *    de main(), copiados para variaveis globais no preambulo.
 *  - O codigo de .text e construido em um buffer de string em
 *    memoria primeiro, e as secoes .data/.bss sao escritas no
 *    arquivo final somente depois, na ordem correta, junto com
 *    as strings literais coletadas durante a geracao.
 *
 * AI LLM usado: Claude (Anthropic) - assistencia na escrita e
 * revisao do gerador de codigo assembly x86-64 (prologo/epilogo
 * de funcoes, geracao de expressoes, estruturas de controle).
 * Prompt: "generate x86-64 NASM assembly from an AST for
 * a Pascal-like language using the System V calling convention"
 * ============================================================ */

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdarg.h>
#include "codegen.h"

/* ---------- Buffer de texto dinamico para o corpo .text ---------- */

typedef struct {
    char *data;
    size_t len;
    size_t cap;
} StrBuf;

static void sb_init(StrBuf *sb) {
    sb->cap = 4096;
    sb->len = 0;
    sb->data = (char *) malloc(sb->cap);
    sb->data[0] = '\0';
}

static void sb_append(StrBuf *sb, const char *s) {
    size_t s_len = strlen(s);
    while (sb->len + s_len + 1 > sb->cap) {
        sb->cap *= 2;
        sb->data = (char *) realloc(sb->data, sb->cap);
    }
    memcpy(sb->data + sb->len, s, s_len + 1);
    sb->len += s_len;
}

static void sb_appendf(StrBuf *sb, const char *fmt, ...) {
    char tmp[1024];
    va_list args;
    va_start(args, fmt);
    vsnprintf(tmp, sizeof(tmp), fmt, args);
    va_end(args);
    sb_append(sb, tmp);
    sb_append(sb, "\n");
}

static StrBuf text_buf;
#define emit(...) sb_appendf(&text_buf, __VA_ARGS__)

/* ---------- Estado global do gerador ---------- */

static Scope *global_scope;
static int label_count = 0;

typedef struct StrEntry {
    char *label;
    char *value;
    struct StrEntry *next;
} StrEntry;
static StrEntry *str_list = NULL;
static int str_count = 0;

static const char *arg_regs64[] = {"rdi", "rsi", "rdx", "rcx", "r8", "r9"};

static int new_label(void) {
    return label_count++;
}

static char *intern_string(const char *s) {
    char buf[32];
    snprintf(buf, sizeof(buf), "str_%d", str_count++);
    StrEntry *e = (StrEntry *) malloc(sizeof(StrEntry));
    e->label = strdup(buf);
    e->value = strdup(s);
    e->next = str_list;
    str_list = e;
    return e->label;
}

/* ---------- Geracao de expressoes ----------
 * Toda expressao gera codigo que deixa o resultado em rax. */

static void gen_expr(Node *expr, Scope *scope);

static void gen_lvalue_load(Symbol *sym) {
    if (sym->is_global) {
        emit("    mov rax, [%s]", sym->name);
    } else {
        emit("    mov rax, [rbp%+d]", sym->offset);
    }
}

static void gen_lvalue_store_from_rax(Symbol *sym) {
    if (sym->is_global) {
        emit("    mov [%s], rax", sym->name);
    } else {
        emit("    mov [rbp%+d], rax", sym->offset);
    }
}

/* Avalia left, empilha; avalia right, recupera left em rcx.
 * Ao final: rcx = valor da esquerda, rax = valor da direita. */
static void gen_eval_both(Node *left, Node *right, Scope *scope) {
    gen_expr(left, scope);
    emit("    push rax");
    gen_expr(right, scope);
    emit("    pop rcx");
}

static void gen_divmod(Node *expr, Scope *scope, int want_mod) {
    gen_expr(expr->as.binop.left, scope);
    emit("    push rax");
    gen_expr(expr->as.binop.right, scope);
    emit("    mov rbx, rax");   /* divisor */
    emit("    pop rax");        /* dividendo */
    emit("    cqo");
    emit("    idiv rbx");
    if (want_mod) {
        emit("    mov rax, rdx");
    }
}

static void gen_binop(Node *expr, Scope *scope) {
    OpKind op = expr->as.binop.op;

    /* curto-circuito para and/or */
    if (op == OP_AND || op == OP_OR) {
        int l_end = new_label();
        gen_expr(expr->as.binop.left, scope);
        emit("    cmp rax, 0");
        if (op == OP_AND) {
            emit("    je .L%d", l_end);
        } else {
            emit("    jne .L%d", l_end);
        }
        gen_expr(expr->as.binop.right, scope);
        emit(".L%d:", l_end);
        return;
    }

    if (op == OP_DIV) { gen_divmod(expr, scope, 0); return; }
    if (op == OP_MOD) { gen_divmod(expr, scope, 1); return; }

    gen_eval_both(expr->as.binop.left, expr->as.binop.right, scope);
    /* rcx = left, rax = right */

    switch (op) {
        case OP_ADD: emit("    add rcx, rax"); emit("    mov rax, rcx"); return;
        case OP_SUB: emit("    sub rcx, rax"); emit("    mov rax, rcx"); return;
        case OP_MUL: emit("    imul rcx, rax"); emit("    mov rax, rcx"); return;
        default: break;
    }

    /* comparacoes: rcx OP rax */
    const char *set_ins;
    switch (op) {
        case OP_EQ:  set_ins = "sete"; break;
        case OP_NEQ: set_ins = "setne"; break;
        case OP_LT:  set_ins = "setl"; break;
        case OP_LE:  set_ins = "setle"; break;
        case OP_GT:  set_ins = "setg"; break;
        case OP_GE:  set_ins = "setge"; break;
        default:
            fprintf(stderr, "codegen: operador binario desconhecido\n");
            exit(1);
    }
    emit("    cmp rcx, rax");
    emit("    %s al", set_ins);
    emit("    movzx rax, al");
}

static void gen_expr(Node *expr, Scope *scope) {
    switch (expr->kind) {
        case NODE_INT_LIT:
            emit("    mov rax, %d", expr->as.int_lit.value);
            break;

        case NODE_BOOL_LIT:
            emit("    mov rax, %d", expr->as.bool_lit.value);
            break;

        case NODE_VAR_REF: {
            Symbol *sym = scope_lookup(scope, expr->as.var_ref.name);
            gen_lvalue_load(sym);
            break;
        }

        case NODE_ARGC_REF:
            emit("    mov rax, [mp_argc]");
            break;

        case NODE_ARGV_REF: {
            gen_expr(expr->as.binop.left, scope); /* indice em rax */
            emit("    mov rcx, rax");
            emit("    mov rax, [mp_argv]");
            emit("    mov rax, [rax + rcx*8]");
            emit("    mov rdi, rax");
            emit("    call atoll");
            break;
        }

        case NODE_BINOP:
            gen_binop(expr, scope);
            break;

        case NODE_UNOP: {
            gen_expr(expr->as.unop.operand, scope);
            if (expr->as.unop.op == OP_NEG) {
                emit("    neg rax");
            } else { /* OP_NOT */
                emit("    cmp rax, 0");
                emit("    sete al");
                emit("    movzx rax, al");
            }
            break;
        }

        case NODE_CALL: {
            int n = 0;
            NodeList *items[6];
            for (NodeList *a = expr->as.call.args; a && n < 6; a = a->next) items[n++] = a;

            for (int i = n - 1; i >= 0; i--) {
                gen_expr(items[i]->node, scope);
                emit("    push rax");
            }
            for (int i = 0; i < n; i++) {
                emit("    pop %s", arg_regs64[i]);
            }
            emit("    call func_%s", expr->as.call.name);
            break;
        }

        default:
            fprintf(stderr, "codegen: expressao nao suportada (kind=%d)\n", expr->kind);
            exit(1);
    }
}

/* ---------- Geracao de comandos ---------- */

static void gen_stmt(Node *stmt, Scope *scope);

static void gen_write_args(NodeList *args, Scope *scope, int newline) {
    for (NodeList *a = args; a; a = a->next) {
        Node *arg = a->node;
        if (arg->kind == NODE_STR_LIT) {
            char *lbl = intern_string(arg->as.str_lit.value);
            emit("    lea rdi, [%s]", lbl);
            emit("    call print_str");
        } else {
            gen_expr(arg, scope);
            emit("    mov rdi, rax");
            emit("    call print_int");
        }
    }
    if (newline) {
        emit("    call print_newline");
    }
}

static void gen_stmt(Node *stmt, Scope *scope) {
    switch (stmt->kind) {
        case NODE_ASSIGN: {
            Symbol *sym = scope_lookup(scope, stmt->as.assign.name);
            gen_expr(stmt->as.assign.value, scope);
            gen_lvalue_store_from_rax(sym);
            break;
        }

        case NODE_IF: {
            int l_else = new_label();
            int l_end = new_label();
            gen_expr(stmt->as.if_stmt.cond, scope);
            emit("    cmp rax, 0");
            emit("    je .L%d", l_else);
            gen_stmt(stmt->as.if_stmt.then_branch, scope);
            emit("    jmp .L%d", l_end);
            emit(".L%d:", l_else);
            if (stmt->as.if_stmt.else_branch) {
                gen_stmt(stmt->as.if_stmt.else_branch, scope);
            }
            emit(".L%d:", l_end);
            break;
        }

        case NODE_WHILE: {
            int l_start = new_label();
            int l_end = new_label();
            emit(".L%d:", l_start);
            gen_expr(stmt->as.while_stmt.cond, scope);
            emit("    cmp rax, 0");
            emit("    je .L%d", l_end);
            gen_stmt(stmt->as.while_stmt.body, scope);
            emit("    jmp .L%d", l_start);
            emit(".L%d:", l_end);
            break;
        }

        case NODE_FOR: {
            Symbol *sym = scope_lookup(scope, stmt->as.for_stmt.var);
            int l_start = new_label();
            int l_end = new_label();

            gen_expr(stmt->as.for_stmt.from, scope);
            gen_lvalue_store_from_rax(sym);

            emit(".L%d:", l_start);
            gen_lvalue_load(sym);
            emit("    push rax");
            gen_expr(stmt->as.for_stmt.to, scope);
            emit("    pop rcx");
            if (stmt->as.for_stmt.is_downto) {
                emit("    cmp rcx, rax");
                emit("    jl .L%d", l_end);
            } else {
                emit("    cmp rcx, rax");
                emit("    jg .L%d", l_end);
            }
            gen_stmt(stmt->as.for_stmt.body, scope);

            gen_lvalue_load(sym);
            if (stmt->as.for_stmt.is_downto) {
                emit("    dec rax");
            } else {
                emit("    inc rax");
            }
            gen_lvalue_store_from_rax(sym);
            emit("    jmp .L%d", l_start);
            emit(".L%d:", l_end);
            break;
        }

        case NODE_WRITE:
            gen_write_args(stmt->as.write_stmt.args, scope, 0);
            break;

        case NODE_WRITELN:
            gen_write_args(stmt->as.write_stmt.args, scope, 1);
            break;

        case NODE_CALL_STMT: {
            int n = 0;
            NodeList *items[6];
            for (NodeList *a = stmt->as.call.args; a && n < 6; a = a->next) items[n++] = a;
            for (int i = n - 1; i >= 0; i--) {
                gen_expr(items[i]->node, scope);
                emit("    push rax");
            }
            for (int i = 0; i < n; i++) {
                emit("    pop %s", arg_regs64[i]);
            }
            emit("    call func_%s", stmt->as.call.name);
            break;
        }

        case NODE_BLOCK:
            for (NodeList *s = stmt->as.block.stmts; s; s = s->next) {
                gen_stmt(s->node, scope);
            }
            break;

        default:
            fprintf(stderr, "codegen: comando nao suportado (kind=%d)\n", stmt->kind);
            exit(1);
    }
}

/* ---------- Construcao de escopo e offsets de funcao ---------- */

static Scope *build_func_scope(Node *decl, Scope *parent) {
    Scope *fn_scope = scope_new(parent);
    int is_func = (decl->kind == NODE_FUNC_DECL);

    for (NodeList *p = decl->as.func_decl.params; p; p = p->next) {
        scope_define(fn_scope, p->node->as.param.name, SYM_PARAM, p->node->as.param.param_type, 0);
    }
    if (is_func) {
        scope_define(fn_scope, decl->as.func_decl.name, SYM_RETVAR, decl->as.func_decl.return_type, 0);
    }
    for (NodeList *d = decl->as.func_decl.local_decls; d; d = d->next) {
        Node *vd = d->node;
        if (vd->kind != NODE_VAR_DECL) continue;
        for (NodeList *n = vd->as.var_decl.names; n; n = n->next) {
            scope_define(fn_scope, n->node->as.var_ref.name, SYM_VAR, vd->as.var_decl.var_type, 0);
        }
    }
    return fn_scope;
}

static int assign_offsets(Node *decl, Scope *fn_scope) {
    int offset = 0;
    int is_func = (decl->kind == NODE_FUNC_DECL);

    for (NodeList *p = decl->as.func_decl.params; p; p = p->next) {
        offset -= 8;
        Symbol *sym = scope_lookup_local(fn_scope, p->node->as.param.name);
        sym->offset = offset;
    }
    if (is_func) {
        offset -= 8;
        Symbol *sym = scope_lookup_local(fn_scope, decl->as.func_decl.name);
        sym->offset = offset;
    }
    for (NodeList *d = decl->as.func_decl.local_decls; d; d = d->next) {
        Node *vd = d->node;
        if (vd->kind != NODE_VAR_DECL) continue;
        for (NodeList *n = vd->as.var_decl.names; n; n = n->next) {
            offset -= 8;
            Symbol *sym = scope_lookup_local(fn_scope, n->node->as.var_ref.name);
            sym->offset = offset;
        }
    }
    return -offset; /* tamanho total usado, em bytes */
}

static void gen_function(Node *decl, Scope *parent_scope) {
    int is_func = (decl->kind == NODE_FUNC_DECL);
    Scope *fn_scope = build_func_scope(decl, parent_scope);
    int used = assign_offsets(decl, fn_scope);

    int frame_size = used;
    if (frame_size % 16 != 0) frame_size += 16 - (frame_size % 16);
    if (frame_size == 0) frame_size = 16;

    emit("func_%s:", decl->as.func_decl.name);
    emit("    push rbp");
    emit("    mov rbp, rsp");
    emit("    sub rsp, %d", frame_size);

    int n_params = 0;
    for (NodeList *p = decl->as.func_decl.params; p; p = p->next, n_params++) {
        Symbol *sym = scope_lookup_local(fn_scope, p->node->as.param.name);
        emit("    mov [rbp%+d], %s", sym->offset, arg_regs64[n_params]);
    }

    gen_stmt(decl->as.func_decl.body, fn_scope);

    if (is_func) {
        Symbol *ret_sym = scope_lookup_local(fn_scope, decl->as.func_decl.name);
        emit("    mov rax, [rbp%+d]", ret_sym->offset);
    }

    emit("    mov rsp, rbp");
    emit("    pop rbp");
    emit("    ret");
    emit("");
}

/* ---------- Programa principal ---------- */

void codegen_generate(Node *program, Scope *g_scope, const char *output_path) {
    global_scope = g_scope;
    sb_init(&text_buf);

    emit("section .text");
    emit("global main");
    emit("");
    emit("print_int:");
    emit("    mov rsi, rdi");
    emit("    lea rdi, [fmt_int]");
    emit("    xor eax, eax");
    emit("    call printf");
    emit("    ret");
    emit("");
    emit("print_newline:");
    emit("    lea rdi, [fmt_newline]");
    emit("    xor eax, eax");
    emit("    call printf");
    emit("    ret");
    emit("");
    emit("print_str:");
    emit("    mov rsi, rdi");
    emit("    lea rdi, [fmt_str]");
    emit("    xor eax, eax");
    emit("    call printf");
    emit("    ret");
    emit("");

    for (NodeList *d = program->as.program.decls; d; d = d->next) {
        if (d->node->kind == NODE_FUNC_DECL || d->node->kind == NODE_PROC_DECL) {
            gen_function(d->node, global_scope);
        }
    }

    emit("main:");
    emit("    push rbp");
    emit("    mov rbp, rsp");
    emit("    sub rsp, 16");
    emit("    mov [mp_argc_raw], rdi");
    emit("    mov [mp_argv_raw], rsi");
    emit("    mov rax, [mp_argc_raw]");
    emit("    dec rax");
    emit("    mov [mp_argc], rax");
    emit("    mov rax, [mp_argv_raw]");
    emit("    add rax, 8");
    emit("    mov [mp_argv], rax");

    gen_stmt(program->as.program.body, global_scope);

    emit("    xor edi, edi");
    emit("    call exit");
    emit("");

    /* Agora que toda a geracao terminou (e str_list esta completa),
       escreve o arquivo final na ordem correta: cabecalho, .data, .bss, .text */
    FILE *out = fopen(output_path, "w");
    if (!out) {
        fprintf(stderr, "Erro: nao foi possivel abrir '%s' para escrita\n", output_path);
        exit(1);
    }

    fprintf(out, "; ============================================================\n");
    fprintf(out, "; Codigo Assembly x86-64 (NASM) gerado pelo Mini-Pascal Compiler\n");
    fprintf(out, "; Programa: %s\n", program->as.program.name);
    fprintf(out, "; ============================================================\n\n");
    fprintf(out, "default rel\n\n");
    fprintf(out, "extern printf\n");
    fprintf(out, "extern exit\n");
    fprintf(out, "extern atoll\n\n");

    fprintf(out, "section .data\n");
    fprintf(out, "fmt_int: db \"%%lld\", 0\n");
    fprintf(out, "fmt_newline: db 10, 0\n");
    fprintf(out, "fmt_str: db \"%%s\", 0\n");
    for (StrEntry *e = str_list; e; e = e->next) {
        fprintf(out, "%s: db \"%s\", 0\n", e->label, e->value);
    }
    fprintf(out, "\n");

    fprintf(out, "section .bss\n");
    fprintf(out, "mp_argc_raw: resq 1\n");
    fprintf(out, "mp_argv_raw: resq 1\n");
    fprintf(out, "mp_argc: resq 1\n");
    fprintf(out, "mp_argv: resq 1\n");
    for (NodeList *d = program->as.program.decls; d; d = d->next) {
        if (d->node->kind != NODE_VAR_DECL) continue;
        for (NodeList *n = d->node->as.var_decl.names; n; n = n->next) {
            fprintf(out, "%s: resq 1\n", n->node->as.var_ref.name);
        }
    }
    fprintf(out, "\n");

    fputs(text_buf.data, out);
    fprintf(out, "\nsection .note.GNU-stack noalloc noexec nowrite progbits\n");
    fclose(out);
}
