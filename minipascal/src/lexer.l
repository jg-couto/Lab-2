/* ============================================================
 * lexer.l - Analisador Lexico (Flex) para Mini-Pascal
 *
 * Projeto: Toy Compiler - Mini-Pascal
 * Disciplina: Compiladores
 *
 * Responsavel por transformar o codigo fonte (.pas) em uma
 * sequencia de tokens para o parser (Bison) consumir.
 *
 * AI LLM usado: Claude (Anthropic) - assistencia na escrita e
 * revisao do scanner/regras lexicas. Prompt: "write a Flex
 * lexer for a Mini-Pascal subset with comments, identifiers,
 * integers, relational/logical operators and line tracking"
 * ============================================================ */

%{
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "ast.h"
#include "parser.tab.h"

int line_num = 1;

void lexer_error(const char *msg);
%}

%option noyywrap
%option nounput

DIGIT       [0-9]
LETTER      [A-Za-z]
ID          {LETTER}({LETTER}|{DIGIT}|_)*
INTEGER     {DIGIT}+

%x COMMENT_BRACE
%x COMMENT_PAREN
%x COMMENT_LINE

%%

"{"                     { BEGIN(COMMENT_BRACE); }
<COMMENT_BRACE>"\n"     { line_num++; }
<COMMENT_BRACE>"}"      { BEGIN(INITIAL); }
<COMMENT_BRACE>.        { /* ignora conteudo do comentario */ }

"(*"                    { BEGIN(COMMENT_PAREN); }
<COMMENT_PAREN>"\n"     { line_num++; }
<COMMENT_PAREN>"*)"     { BEGIN(INITIAL); }
<COMMENT_PAREN>.        { /* ignora conteudo do comentario */ }

"//"                    { BEGIN(COMMENT_LINE); }
<COMMENT_LINE>"\n"      { line_num++; BEGIN(INITIAL); }
<COMMENT_LINE>.         { /* ignora conteudo do comentario */ }

[ \t\r]+                { /* ignora espacos em branco */ }
"\n"                    { line_num++; }

"program"               { return PROGRAM; }
"var"                   { return VAR; }
"begin"                 { return BEGIN_TOK; }
"end"                   { return END; }
"integer"               { return INTEGER_TYPE; }
"boolean"               { return BOOLEAN_TYPE; }
"if"                    { return IF; }
"then"                  { return THEN; }
"else"                  { return ELSE; }
"while"                 { return WHILE; }
"do"                    { return DO; }
"for"                   { return FOR; }
"to"                    { return TO; }
"downto"                { return DOWNTO; }
"function"              { return FUNCTION; }
"procedure"             { return PROCEDURE; }
"write"                 { return WRITE; }
"writeln"               { return WRITELN; }
"true"                  { yylval.bval = 1; return TRUE_LIT; }
"false"                 { yylval.bval = 0; return FALSE_LIT; }
"and"                   { return AND; }
"or"                    { return OR; }
"not"                   { return NOT; }
"mod"                   { return MOD; }
"div"                   { return DIV; }
"argc"                  { return ARGC; }
"argv"                  { return ARGV; }

":="                    { return ASSIGN; }
"<="                    { return LE; }
">="                    { return GE; }
"<>"                    { return NEQ; }
"="                     { return EQ; }
"<"                     { return LT; }
">"                     { return GT; }
"+"                     { return PLUS; }
"-"                     { return MINUS; }
"*"                     { return TIMES; }
"/"                     { return SLASH; }
"("                     { return LPAREN; }
")"                     { return RPAREN; }
"["                     { return LBRACKET; }
"]"                     { return RBRACKET; }
";"                     { return SEMI; }
","                     { return COMMA; }
":"                     { return COLON; }
"."                     { return DOT; }

{INTEGER}               { yylval.ival = atoi(yytext); return INT_LIT; }

\"[^\"\n]*\"            {
                            /* string literal entre aspas duplas */
                            yylval.sval = strdup(yytext + 1);
                            yylval.sval[strlen(yylval.sval) - 1] = '\0';
                            return STR_LIT;
                        }

'[^'\n]*'               {
                            /* string literal entre aspas simples (estilo Pascal) */
                            yylval.sval = strdup(yytext + 1);
                            yylval.sval[strlen(yylval.sval) - 1] = '\0';
                            return STR_LIT;
                        }

{ID}                    { yylval.sval = strdup(yytext); return ID; }

.                       { lexer_error(yytext); }

%%

void lexer_error(const char *msg) {
    fprintf(stderr, "Erro lexico na linha %d: caractere inesperado '%s'\n", line_num, msg);
    exit(1);
}
