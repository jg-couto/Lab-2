/* ============================================================
 * parser.y - Gramatica Bison (CFG) para Mini-Pascal
 *
 * Projeto: Toy Compiler - Mini-Pascal
 *
 * Constroi a AST a partir dos tokens fornecidos pelo lexer
 * (lexer.l). A gramatica segue a estrutura classica de Pascal:
 * program -> declaracoes -> bloco principal.
 *
 * AI LLM usado: Claude (Anthropic) - assistencia na escrita e
 * revisao da gramatica e das acoes semanticas.
 * Prompt: "write a Bison grammar for a Mini-Pascal subset
 * with if/while/for, functions/procedures, write/writeln and
 * proper operator precedence, building an AST"
 * ============================================================ */

%{
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "ast.h"

extern int line_num;
extern int yylex(void);
extern FILE *yyin;

void yyerror(const char *msg);
%}

%union {
    int ival;
    int bval;
    char *sval;
    Node *node;
    NodeList *list;
    VarType vtype;
    OpKind opkind;
}

/* ---------- Tokens ---------- */
%token PROGRAM VAR BEGIN_TOK END
%token INTEGER_TYPE BOOLEAN_TYPE
%token IF THEN ELSE WHILE DO FOR TO DOWNTO
%token FUNCTION PROCEDURE
%token WRITE WRITELN
%token AND OR NOT MOD DIV
%token ARGC ARGV
%token ASSIGN LE GE NEQ EQ LT GT
%token PLUS MINUS TIMES SLASH
%token LPAREN RPAREN LBRACKET RBRACKET
%token SEMI COMMA COLON DOT

%token <ival> INT_LIT
%token <bval> TRUE_LIT FALSE_LIT
%token <sval> ID STR_LIT

%type <node> program
%type <list> decl_list decl_list_opt
%type <list> decl var_decl_block var_decl_group_list
%type <node> var_decl_group func_decl proc_decl
%type <list> id_list param_list param_list_opt
%type <node> param
%type <vtype> type
%type <node> block stmt_list_block
%type <list> stmt_list
%type <node> stmt
%type <node> expr simple_expr term factor
%type <list> arg_list arg_list_opt

%nonassoc IFX
%nonassoc ELSE

%left OR
%left AND
%nonassoc EQ NEQ LT LE GT GE
%left PLUS MINUS
%left TIMES SLASH DIV MOD
%right NOT
%right UMINUS

%%

program:
      PROGRAM ID SEMI decl_list_opt block DOT
        {
            Node *prog = new_program($2, $4, $5, @1.first_line);
            ast_root = prog;
            $$ = prog;
        }
    ;

decl_list_opt:
      /* vazio */            { $$ = NULL; }
    | decl_list               { $$ = $1; }
    ;

decl_list:
      decl                    { $$ = $1; }
    | decl_list decl          { 
            NodeList *tail = $1;
            if (!tail) { $$ = $2; }
            else {
                NodeList *cur = tail;
                while (cur->next) cur = cur->next;
                cur->next = $2;
                $$ = tail;
            }
        }
    ;

decl:
      var_decl_block          { $$ = $1; }
    | func_decl                { $$ = list_append(NULL, $1); }
    | proc_decl                { $$ = list_append(NULL, $1); }
    ;

var_decl_block:
      VAR var_decl_group_list
        { $$ = $2; }
    ;

var_decl_group_list:
      var_decl_group                     { $$ = list_append(NULL, $1); }
    | var_decl_group_list var_decl_group { $$ = list_append($1, $2); }
    ;

var_decl_group:
      id_list COLON type SEMI
        { $$ = new_var_decl($1, $3, line_num); }
    ;

id_list:
      ID                      { $$ = list_append(NULL, new_var_ref($1, line_num)); }
    | id_list COMMA ID        { $$ = list_append($1, new_var_ref($3, line_num)); }
    ;

type:
      INTEGER_TYPE            { $$ = TYPE_INTEGER; }
    | BOOLEAN_TYPE            { $$ = TYPE_BOOLEAN; }
    ;

func_decl:
      FUNCTION ID LPAREN param_list_opt RPAREN COLON type SEMI
      decl_list_opt block SEMI
        { $$ = new_func_decl($2, $4, $7, $9, $10, line_num); }
    ;

proc_decl:
      PROCEDURE ID LPAREN param_list_opt RPAREN SEMI
      decl_list_opt block SEMI
        { $$ = new_proc_decl($2, $4, $7, $8, line_num); }
    ;

param_list_opt:
      /* vazio */             { $$ = NULL; }
    | param_list               { $$ = $1; }
    ;

param_list:
      param                   { $$ = list_append(NULL, $1); }
    | param_list SEMI param   { $$ = list_append($1, $3); }
    ;

param:
      ID COLON type
        { $$ = new_param($1, $3, line_num); }
    ;

block:
      BEGIN_TOK stmt_list END
        { $$ = new_block($2, line_num); }
    ;

stmt_list_block: block { $$ = $1; }
    ;

stmt_list:
      stmt                    { $$ = list_append(NULL, $1); }
    | stmt_list SEMI stmt     { $$ = list_append($1, $3); }
    ;

stmt:
      ID ASSIGN expr
        { $$ = new_assign($1, $3, line_num); }
    | IF expr THEN stmt %prec IFX
        { $$ = new_if($2, $4, NULL, line_num); }
    | IF expr THEN stmt ELSE stmt
        { $$ = new_if($2, $4, $6, line_num); }
    | WHILE expr DO stmt
        { $$ = new_while($2, $4, line_num); }
    | FOR ID ASSIGN expr TO expr DO stmt
        { $$ = new_for($2, $4, $6, 0, $8, line_num); }
    | FOR ID ASSIGN expr DOWNTO expr DO stmt
        { $$ = new_for($2, $4, $6, 1, $8, line_num); }
    | WRITE LPAREN arg_list_opt RPAREN
        { $$ = new_write($3, line_num); }
    | WRITELN LPAREN arg_list_opt RPAREN
        { $$ = new_writeln($3, line_num); }
    | ID LPAREN arg_list_opt RPAREN
        { $$ = new_call_stmt($1, $3, line_num); }
    | stmt_list_block
        { $$ = $1; }
    ;

arg_list_opt:
      /* vazio */             { $$ = NULL; }
    | arg_list                 { $$ = $1; }
    ;

arg_list:
      expr                    { $$ = list_append(NULL, $1); }
    | arg_list COMMA expr     { $$ = list_append($1, $3); }
    ;

expr:
      simple_expr
    | expr EQ simple_expr     { $$ = new_binop(OP_EQ, $1, $3, line_num); }
    | expr NEQ simple_expr    { $$ = new_binop(OP_NEQ, $1, $3, line_num); }
    | expr LT simple_expr     { $$ = new_binop(OP_LT, $1, $3, line_num); }
    | expr LE simple_expr     { $$ = new_binop(OP_LE, $1, $3, line_num); }
    | expr GT simple_expr     { $$ = new_binop(OP_GT, $1, $3, line_num); }
    | expr GE simple_expr     { $$ = new_binop(OP_GE, $1, $3, line_num); }
    | expr AND simple_expr    { $$ = new_binop(OP_AND, $1, $3, line_num); }
    | expr OR simple_expr     { $$ = new_binop(OP_OR, $1, $3, line_num); }
    ;

simple_expr:
      term
    | simple_expr PLUS term   { $$ = new_binop(OP_ADD, $1, $3, line_num); }
    | simple_expr MINUS term  { $$ = new_binop(OP_SUB, $1, $3, line_num); }
    ;

term:
      factor
    | term TIMES factor       { $$ = new_binop(OP_MUL, $1, $3, line_num); }
    | term SLASH factor       { $$ = new_binop(OP_DIV, $1, $3, line_num); }
    | term DIV factor         { $$ = new_binop(OP_DIV, $1, $3, line_num); }
    | term MOD factor         { $$ = new_binop(OP_MOD, $1, $3, line_num); }
    ;

factor:
      INT_LIT                 { $$ = new_int_lit($1, line_num); }
    | TRUE_LIT                { $$ = new_bool_lit(1, line_num); }
    | FALSE_LIT               { $$ = new_bool_lit(0, line_num); }
    | STR_LIT                 { $$ = new_str_lit($1, line_num); }
    | ID                      { $$ = new_var_ref($1, line_num); }
    | ARGC                    { $$ = new_argc_ref(line_num); }
    | ARGV LBRACKET expr RBRACKET
                               { $$ = new_argv_ref($3, line_num); }
    | ID LPAREN arg_list_opt RPAREN
                               { $$ = new_call($1, $3, line_num); }
    | LPAREN expr RPAREN      { $$ = $2; }
    | MINUS factor %prec UMINUS
                               { $$ = new_unop(OP_NEG, $2, line_num); }
    | NOT factor              { $$ = new_unop(OP_NOT, $2, line_num); }
    ;

%%

void yyerror(const char *msg) {
    fprintf(stderr, "Erro de sintaxe na linha %d: %s\n", line_num, msg);
    exit(1);
}
