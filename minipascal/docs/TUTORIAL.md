# Tutorial: Mini-Pascal Toy Compiler

**Disciplina:** Compiladores — PUC-SP
**Equipe:**

* João Guilherme Costa Couto — 00332850
* Carlos Gabriel Gouveia — 00330936

Compilador completo para um subconjunto da linguagem Pascal (**Mini-Pascal**), construído com **Flex** (analisador léxico), **Bison** (analisador sintático) e um backend próprio de geração de código **Assembly x86-64 (NASM)**.

> \*\*Nota sobre o backend escolhido:\*\* o enunciado do projeto sugere LLVM como backend recomendado. Esta implementação usa Assembly x86-64/NASM como backend de geração de código nativo, uma alternativa tecnicamente equivalente em termos de objetivo final (produzir um executável nativo que não depende do compilador) e mais simples de depurar/validar sem a infraestrutura completa do LLVM. Todo o restante do pipeline (Flex para análise léxica, Bison para análise sintática com construção de AST, análise semântica com tabela de símbolos) segue exatamente a arquitetura clássica de compiladores pedida.

\---

## Sumário

1. [Estrutura do projeto](#1-estrutura-do-projeto)
2. [Configuração do ambiente](#2-configuração-do-ambiente)
3. [A linguagem Mini-Pascal](#3-a-linguagem-mini-pascal)
4. [Análise léxica (Flex)](#4-análise-léxica-flex)
5. [Gramática e ações semânticas (Bison)](#5-gramática-e-ações-semânticas-bison)
6. [Análise semântica](#6-análise-semântica)
7. [Geração de código Assembly x86-64](#7-geração-de-código-assembly-x86-64)
8. [Linkedição e geração do executável final](#8-linkedição-e-geração-do-executável-final)
9. [Compilando e executando os programas de teste](#9-compilando-e-executando-os-programas-de-teste)
10. [Problemas comuns e dicas de depuração](#10-problemas-comuns-e-dicas-de-depuração)
11. [Uso de IA/LLM no desenvolvimento](#11-uso-de-iallm-no-desenvolvimento)

\---

## 1\. Estrutura do projeto

```
minipascal/
├── Makefile                  # Build do compilador e dos programas de teste
├── README.md                 # Este tutorial
├── src/                      # Código-fonte do compilador
│   ├── lexer.l                # Analisador léxico (Flex)
│   ├── parser.y                # Gramática e ações semânticas (Bison)
│   ├── ast.h / ast.c            # Definição e construtores da AST
│   ├── symtab.h / symtab.c       # Tabela de símbolos (escopos)
│   ├── semantic.h / semantic.c    # Análise semântica (verificação de tipos)
│   ├── codegen.h / codegen.c      # Gerador de código Assembly x86-64
│   └── main.c                  # Driver principal (pipeline completo)
├── build/                     # Artefatos gerados (lex.yy.c, parser.tab.c/h, .o) — gerado pelo make
├── bin/                       # Executável final do compilador (mpc) — gerado pelo make
├── tests/                     # Programas de teste em Mini-Pascal (.pas)
│   ├── factor.pas
│   ├── isprime.pas
│   ├── fibonacci.pas
│   ├── pidigits.pas
│   └── smoke\_test.pas          # Teste adicional cobrindo funções, if/else, for, write/writeln
├── scripts/
│   └── run\_tests.sh            # Script de build + execução + validação automática
└── docs/
    └── evidence/                # Evidências: saída do lexer, da gramática, .asm gerados
```

\---

## 2\. Configuração do ambiente

O projeto foi desenvolvido e testado em **Ubuntu 24.04 (Linux x86-64)**. As ferramentas necessárias:

```bash
sudo apt update
sudo apt install -y flex bison nasm gcc
```

### Evidência das versões utilizadas neste projeto

```
$ gcc -v
gcc version 13.3.0 (Ubuntu 13.3.0-6ubuntu2\~24.04.1)

$ flex --version
flex 2.6.4

$ bison --version
bison (GNU Bison) 3.8.2

$ nasm -v
NASM version 2.16.01

$ uname -a
Linux vm 6.18.5 #1 SMP PREEMPT\_DYNAMIC x86\_64 GNU/Linux
```

> `clang` e `llvm-config` não são necessários nesta implementação, pois o backend de geração de código é Assembly x86-64/NASM em vez de LLVM IR — ver a nota no início deste documento.

Para verificar o ambiente automaticamente, rode:

```bash
make env-check
```

\---

## 3\. A linguagem Mini-Pascal

Mini-Pascal é um subconjunto da linguagem Pascal clássica, com a seguinte estrutura geral:

```pascal
program NomeDoPrograma;
var
  x, y: integer;
  flag: boolean;

function soma(a: integer; b: integer): integer;
begin
  soma := a + b
end;

begin
  x := 10;
  y := 5;
  writeln(soma(x, y))
end.
```

### Recursos suportados

|Recurso|Suporte|
|-|-|
|Tipos|`integer`, `boolean`|
|Declaração de variáveis|`var nome, nome2: tipo;` (globais e locais)|
|Estruturas de controle|`if-then-else`, `while-do`, `for-to/downto-do`|
|Funções e procedimentos|Com parâmetros (por valor) e retorno (funções)|
|E/S básica|`write`, `writeln` (inteiros, booleanos e strings)|
|Argumentos de linha de comando|`argc` (quantidade) e `argv\[i]` (i-ésimo argumento, convertido para integer)|
|Operadores aritméticos|`+ - \* div mod`|
|Operadores relacionais|`= <> < <= > >=`|
|Operadores lógicos|`and`, `or`, `not` (com curto-circuito)|
|Comentários|`{ ... }`, `(\* ... \*)`, `// até o fim da linha`|

### Por que `integer` em vez de tipos de ponto flutuante?

Para manter o compilador simples e focado nas técnicas de construção (léxico → sintático → semântico → geração de código), o subconjunto da linguagem implementa apenas `integer` (64 bits) e `boolean`. O programa `pidigits.pas` (cálculo de dígitos de π) demonstra como simular precisão decimal usando **aritmética de ponto fixo** com inteiros — uma técnica clássica quando não há suporte a ponto flutuante.

### Exemplo de acesso a argumentos de linha de comando

```pascal
program Exemplo;
var
  n: integer;
begin
  if argc < 1 then
    writeln('Faltou um argumento')
  else
  begin
    n := argv\[0];        { converte o 1o argumento de string para integer }
    writeln(n)
  end
end.
```

`argc` reflete o número de argumentos passados ao programa (sem contar o nome do executável), e `argv\[i]` acessa o i-ésimo argumento (baseado em zero), já convertido de string para `integer` automaticamente.

\---

## 4\. Análise léxica (Flex)

O arquivo `src/lexer.l` define o analisador léxico. Sua estrutura segue o padrão Flex de três seções: definições, regras e código C auxiliar.

### Estados exclusivos para comentários

Mini-Pascal suporta três estilos de comentário simultaneamente, cada um tratado por um **estado exclusivo do Flex** (`%x`):

```c
%x COMMENT\_BRACE   /\* { ... } \*/
%x COMMENT\_PAREN   /\* (\* ... \*) \*/
%x COMMENT\_LINE    /\* // até o fim da linha \*/
```

Quando o lexer encontra `{`, ele entra no estado `COMMENT\_BRACE` e ignora todo o conteúdo até encontrar `}`:

```c
"{"                     { BEGIN(COMMENT\_BRACE); }
<COMMENT\_BRACE>"\\n"     { line\_num++; }
<COMMENT\_BRACE>"}"      { BEGIN(INITIAL); }
<COMMENT\_BRACE>.        { /\* ignora conteudo do comentario \*/ }
```

O mesmo padrão se repete para `(\* ... \*)` e `//`.

### Palavras reservadas e tokens

Cada palavra-chave da linguagem é mapeada para um token do Bison:

```c
"program"               { return PROGRAM; }
"begin"                 { return BEGIN\_TOK; }   /\* BEGIN e macro interna do Flex, por isso BEGIN\_TOK \*/
"if"                    { return IF; }
"while"                 { return WHILE; }
"function"              { return FUNCTION; }
```

> \*\*Armadilha comum:\*\* `BEGIN` é uma macro interna usada pelo próprio Flex para troca de estados (`BEGIN(ESTADO)`). Por isso o token Pascal `begin` é mapeado para `BEGIN\_TOK` no código, evitando conflito de nomes.

### Identificadores, números e strings

```c
DIGIT       \[0-9]
LETTER      \[A-Za-z]
ID          {LETTER}({LETTER}|{DIGIT}|\_)\*
INTEGER     {DIGIT}+
```

Strings literais são aceitas tanto em aspas duplas quanto em aspas simples (estilo Pascal idiomático):

```c
\\"\[^\\"\\n]\*\\"    { yylval.sval = strdup(yytext + 1); ... return STR\_LIT; }
'\[^'\\n]\*'       { yylval.sval = strdup(yytext + 1); ... return STR\_LIT; }
```

### Rastreamento de linha

Uma variável global `line\_num` é incrementada a cada `\\n` reconhecido (inclusive dentro de comentários), permitindo que erros léxicos, sintáticos e semânticos reportem o número da linha exata onde ocorreram.

### Gerando o scanner

```bash
flex -o build/lex.yy.c src/lexer.l
```

Isso produz `build/lex.yy.c`, contendo a função `yylex()` que o parser (Bison) chama repetidamente para obter o próximo token.

\---

## 5\. Gramática e ações semânticas (Bison)

O arquivo `src/parser.y` define a gramática livre de contexto (CFG) de Mini-Pascal e as ações semânticas que constroem a AST (Árvore de Sintaxe Abstrata) durante o parsing.

### Estrutura geral da gramática

```
program        : PROGRAM ID SEMI decl\_list\_opt block DOT

decl\_list\_opt  : %empty | decl\_list
decl\_list      : decl | decl\_list decl
decl           : var\_decl\_block | func\_decl | proc\_decl

var\_decl\_block : VAR var\_decl\_group\_list
var\_decl\_group : id\_list COLON type SEMI

func\_decl      : FUNCTION ID LPAREN param\_list\_opt RPAREN COLON type SEMI
                 decl\_list\_opt block SEMI

proc\_decl      : PROCEDURE ID LPAREN param\_list\_opt RPAREN SEMI
                 decl\_list\_opt block SEMI

block          : BEGIN\_TOK stmt\_list END

stmt           : ID ASSIGN expr
               | IF expr THEN stmt
               | IF expr THEN stmt ELSE stmt
               | WHILE expr DO stmt
               | FOR ID ASSIGN expr TO expr DO stmt
               | FOR ID ASSIGN expr DOWNTO expr DO stmt
               | WRITE LPAREN arg\_list\_opt RPAREN
               | WRITELN LPAREN arg\_list\_opt RPAREN
               | ID LPAREN arg\_list\_opt RPAREN
               | stmt\_list\_block
```

A gramática completa (com todas as 60 regras numeradas) está disponível em `docs/evidence/grammar\_result.txt`, gerada automaticamente pelo Bison com a flag `-v`.

### Precedência de operadores

Como toda gramática de expressões aritméticas/lógicas, é preciso declarar precedência e associatividade para evitar ambiguidade (e os clássicos conflitos shift/reduce). Isso é feito com `%left`, `%right` e `%nonassoc`, na ordem crescente de precedência:

```c
%nonassoc IFX
%nonassoc ELSE

%left OR
%left AND
%nonassoc EQ NEQ LT LE GT GE
%left PLUS MINUS
%left TIMES SLASH DIV MOD
%right NOT
%right UMINUS
```

Isso garante, por exemplo, que `a + b \* c` seja interpretado como `a + (b \* c)` (multiplicação tem precedência maior), e que `not a and b` seja `(not a) and b`.

### O problema do "dangling else" e como foi resolvido

A gramática de `if-then-else` é classicamente ambígua: em `if c1 then if c2 then s1 else s2`, não está claro se o `else` pertence ao primeiro ou ao segundo `if`. A solução usada (a convenção tradicional, também adotada pelo C e pelo próprio Pascal) é fazer o `else` se associar ao `if` mais próximo, resolvendo o conflito via precedência:

```c
%nonassoc IFX
%nonassoc ELSE
...
stmt:
      ...
    | IF expr THEN stmt %prec IFX
        { $$ = new\_if($2, $4, NULL, line\_num); }
    | IF expr THEN stmt ELSE stmt
        { $$ = new\_if($2, $4, $6, line\_num); }
```

Ao dar a `IFX` (usado na regra do `if` sem `else`) uma precedência **menor** que `ELSE`, o Bison sempre prefere fazer "shift" do token `ELSE` em vez de reduzir o `if` incompleto, associando corretamente o `else` ao `if` mais interno.

### Construindo a AST nas ações semânticas

Cada regra da gramática tem uma ação semântica (código entre `{ }`) que constrói um nó da AST. Por exemplo, a regra de atribuição:

```c
stmt:
      ID ASSIGN expr
        { $$ = new\_assign($1, $3, line\_num); }
```

Aqui, `$1` é o texto do identificador (token `ID`, tipo `char \*` via `%union`), `$3` é o nó AST da expressão à direita (já construído recursivamente), e `new\_assign(...)` cria um nó `NODE\_ASSIGN` que guarda o nome da variável e o ponteiro para a expressão.

A definição dos tipos semânticos (`%union`) mapeia cada tipo de token/não-terminal ao tipo C correspondente:

```c
%union {
    int ival;        /\* literais inteiros \*/
    int bval;        /\* literais booleanos \*/
    char \*sval;       /\* identificadores e strings \*/
    Node \*node;        /\* nós da AST (expressões, comandos) \*/
    NodeList \*list;     /\* listas de nós (declarações, parâmetros, args) \*/
    VarType vtype;       /\* integer | boolean \*/
    OpKind opkind;         /\* operadores (nao usado diretamente nas regras, op fica embutido no node) \*/
}
```

### Gerando o parser

```bash
bison -d -v -o build/parser.tab.c src/parser.y
```

* `-d` gera o header `parser.tab.h` (com as definições dos tokens, usado pelo lexer)
* `-v` gera `parser.output`, um relatório detalhado da gramática e dos estados do autômato LALR (usado como evidência em `docs/evidence/grammar\_result.txt`)

\---

## 6\. Análise semântica

Após o parser construir a AST completa (`ast\_root`), o driver (`src/main.c`) chama `semantic\_analyze()` (em `src/semantic.c`), que percorre a árvore duas vezes:

1. **Coleta de declarações**: registra todas as variáveis, funções e procedimentos no escopo atual antes de analisar qualquer corpo de função — isso permite recursão e chamadas "para frente" entre funções irmãs.
2. **Verificação de corpos**: para cada comando e expressão, verifica:

   * Se toda variável/função usada foi declarada (`scope\_lookup`)
   * Se não há redeclaração no mesmo escopo
   * Compatibilidade de tipos em atribuições, condições (`if`/`while` exigem `boolean`), operadores aritméticos (exigem `integer`) e lógicos (exigem `boolean`)
   * Número e tipos corretos de argumentos em chamadas de função/procedimento

### Tabela de símbolos com escopos encadeados

A tabela de símbolos (`src/symtab.c`) é implementada como uma lista de **escopos encadeados** (`Scope`), cada um apontando para seu escopo pai:

```c
typedef struct Scope {
    Symbol \*symbols;
    struct Scope \*parent;
} Scope;
```

A busca por um símbolo (`scope\_lookup`) percorre o escopo atual e, se não encontrar, sobe para o escopo pai — implementando corretamente as regras de visibilidade de Pascal (uma função pode acessar variáveis globais, mas variáveis locais de uma função não são visíveis fora dela).

### Exemplo de erro semântico detectado

```pascal
program ErroTipo;
var
  x: integer;
  flag: boolean;
begin
  x := flag    { ERRO: atribuicao de boolean a uma variavel integer }
end.
```

Saída do compilador:

```
Erro semantico na linha 7: atribuicao incompativel: 'x' e do tipo integer
```

### Exemplo de variável não declarada

```pascal
program ErroVar;
begin
  y := 10     { ERRO: 'y' nunca foi declarada }
end.
```

Saída do compilador:

```
Erro semantico na linha 4: variavel 'y' nao declarada
```

Em ambos os casos o compilador interrompe a compilação com `exit(1)`, sem prosseguir para a geração de código, e indica a linha exata do erro — atendendo ao requisito de "boa reportagem de erros com números de linha e mensagens significativas".

\---

## 7\. Geração de código Assembly x86-64

O gerador de código (`src/codegen.c`) percorre a AST já validada e emite Assembly x86-64 em sintaxe NASM, seguindo a **convenção de chamada System V AMD64 ABI** (a convenção padrão usada por gcc/Linux em 64 bits).

### Convenção de registradores

|Uso|Registrador(es)|
|-|-|
|Resultado de toda expressão|`rax`|
|Primeiros 6 argumentos de chamada de função|`rdi, rsi, rdx, rcx, r8, r9`|
|Frame pointer (acesso a variáveis locais)|`rbp`|
|Pilha (para salvar valores temporários e argumentos)|`rsp` / `push` / `pop`|

### Variáveis: globais vs. locais

* **Globais**: alocadas na seção `.bss` (memória não inicializada, zerada pelo SO), acessadas diretamente por *label*:

```asm
  mov rax, \[x]        ; le a variavel global x
  ```

* **Locais e parâmetros**: alocadas na pilha, em offsets negativos relativos a `rbp`:

```asm
  mov rax, \[rbp-8]    ; le a primeira variavel local/parametro
  ```

A função `assign\_offsets()` em `codegen.c` percorre os parâmetros e declarações locais de cada função, atribuindo um offset de 8 bytes a cada uma (todos os valores em Mini-Pascal — `integer` e `boolean` — ocupam um registrador de 64 bits, simplificando a contabilidade de offsets).

### Prólogo e epílogo de função

Toda função/procedimento segue o padrão clássico:

```asm
func\_soma:
    push rbp            ; salva o frame pointer do chamador
    mov rbp, rsp         ; estabelece o novo frame
    sub rsp, 32           ; reserva espaco para variaveis locais (alinhado a 16 bytes)
    mov \[rbp-8], rdi       ; copia o 1o parametro (rdi) para a pilha local
    mov \[rbp-16], rsi       ; copia o 2o parametro (rsi) para a pilha local
    ; ... corpo da funcao ...
    mov rax, \[rbp-24]        ; carrega o valor de retorno (variavel com nome da funcao)
    mov rsp, rbp               ; desfaz o frame
    pop rbp
    ret
```

Funções em Mini-Pascal seguem a convenção clássica de Pascal: o valor de retorno é atribuído à própria "variável" com o nome da função (`soma := a + b`), tratada internamente como uma variável local extra.

### Geração de expressões

Toda expressão gera código que deixa seu resultado em `rax`. Operações binárias avaliam o operando esquerdo, empilham o resultado, avaliam o direito, e então combinam:

```asm
; codigo gerado para "a + b"
mov rax, \[rbp-8]    ; avalia 'a'
push rax             ; empilha resultado de 'a'
mov rax, \[rbp-16]     ; avalia 'b'
pop rcx                ; recupera 'a' em rcx
add rcx, rax            ; rcx = a + b
mov rax, rcx              ; resultado final em rax
```

### Curto-circuito em `and`/`or`

Os operadores lógicos `and` e `or` são implementados com avaliação de curto-circuito (o operando direito só é avaliado se necessário), usando saltos condicionais:

```asm
; codigo gerado para "cond1 and cond2"
mov rax, \[cond1]
cmp rax, 0
je .L0           ; se cond1 e falso, pula a avaliacao de cond2 (resultado ja e falso)
mov rax, \[cond2]
.L0:
```

### Estruturas de controle

`if`, `while` e `for` são traduzidos para os saltos condicionais clássicos (`je`, `jg`, `jl`, `jmp`) com *labels* numerados sequencialmente (`.L0`, `.L1`, ...), gerados por um contador global (`new\_label()`), garantindo que nunca haja colisão de nomes mesmo em programas com múltiplos `if`/`while`/`for` aninhados.

### Divisão e módulo

`div` e `mod` usam a instrução `idiv`, que em x86-64 espera o dividendo de 128 bits em `rdx:rax` (estendido em sinal via `cqo`) e o divisor em outro registrador:

```asm
; codigo gerado para "a div b" (ou "a mod b")
mov rax, \[a]
push rax
mov rax, \[b]
mov rbx, rax      ; divisor em rbx
pop rax            ; dividendo (a) de volta em rax
cqo                 ; estende o sinal de rax para rdx:rax
idiv rbx              ; rax = quociente, rdx = resto
```

### Entrada/saída (`write`/`writeln`)

Como a linguagem não implementa suas próprias rotinas de E/S de baixo nível, `write`/`writeln` chamam a função `printf` da **libc**, linkada externamente (`extern printf`):

```asm
print\_int:
    mov rsi, rdi       ; o valor a imprimir (1o "argumento" do nosso helper) vai para rsi
    lea rdi, \[fmt\_int]   ; rdi recebe o formato "%lld"
    xor eax, eax
    call printf
    ret
```

Strings literais usadas em `write`/`writeln` são coletadas durante a geração de código e emitidas na seção `.data` com labels únicos (`str\_0`, `str\_1`, ...).

### `argc` / `argv`

O `main` real do programa (gerado pelo compilador) recebe os `argc`/`argv` padrão do sistema operacional e os copia para variáveis globais do Mini-Pascal, descontando o nome do executável:

```asm
main:
    ...
    mov \[mp\_argc\_raw], rdi    ; argc real (inclui nome do executavel)
    mov \[mp\_argv\_raw], rsi      ; argv real
    mov rax, \[mp\_argc\_raw]
    dec rax                       ; desconta argv\[0] (nome do executavel)
    mov \[mp\_argc], rax
    mov rax, \[mp\_argv\_raw]
    add rax, 8                     ; mp\_argv aponta para argv\[1] em diante
    mov \[mp\_argv], rax
```

O acesso a `argv\[i]` em Mini-Pascal busca o ponteiro de string correspondente e o converte para `integer` chamando `atoll` da libc.

\---

## 8\. Linkedição e geração do executável final

O pipeline completo, do código-fonte Mini-Pascal ao executável nativo, segue três passos:

```bash
# 1. Compilador Mini-Pascal: .pas -> .asm
bin/mpc tests/factor.pas -o tests/factor.asm

# 2. NASM: .asm -> .o (objeto ELF64)
nasm -f elf64 tests/factor.asm -o tests/factor.o

# 3. gcc (linker): .o -> executavel nativo
gcc tests/factor.o -o tests/factor -no-pie
```

### Por que linkar com `gcc` em vez de `ld` diretamente?

O código gerado chama `printf`, `atoll` e `exit` da **libc**. Linkar diretamente com `ld` exigiria especificar manualmente o caminho do `libc.so`, o *linker script*, e o *startup code* (`crt1.o`, `crti.o`, etc.) que inicializa o ambiente C antes de `main` ser chamado. Usar `gcc` como front-end do linker resolve tudo isso automaticamente, e ainda permite usar a flag `-no-pie`, que gera um executável **não-PIE** (Position Independent Executable) — mais simples de gerar a partir de Assembly artesanal, já que evita a necessidade de relocação relativa a `rip` em todos os acessos a símbolos globais que `-fpie` exigiria por padrão em distros recentes.

### Por que o executável final não depende do compilador (`mpc`)?

O executável gerado (`tests/factor`, por exemplo) é um binário ELF64 nativo, linkado estaticamente contra o código objeto da própria lógica do programa e dinamicamente apenas contra a **libc do sistema** (`printf`, `atoll`, `exit`) — a mesma dependência que qualquer programa C comum teria. O compilador `mpc` não é necessário em tempo de execução; ele só atua como uma ferramenta de *build-time*, assim como `gcc` não é necessário para executar um programa C já compilado.

```bash
$ ldd tests/factor
        linux-vdso.so.1
        libc.so.6 => /lib/x86\_64-linux-gnu/libc.so.6
        /lib64/ld-linux-x86-64.so.2
```

\---

## 9\. Compilando e executando os programas de teste

A forma mais simples de compilar e testar tudo é:

```bash
make all          # compila o compilador -> bin/mpc
make tests        # compila os 4 programas .pas -> executaveis nativos
make run-tests     # compila tudo e executa exemplos
```

Ou, de forma mais completa (com verificação de saída esperada):

```bash
bash scripts/run\_tests.sh
```

### 9.1 `factor.pas` — Fatoração em números primos

Recebe um inteiro e imprime sua fatoração em números primos.

```pascal
program Factor;
var
  n: integer;
  d: integer;
begin
  if argc < 1 then
    writeln('Uso: factor <numero>')
  else
  begin
    n := argv\[0];
    d := 2;
    while n > 1 do
    begin
      while n mod d = 0 do
      begin
        write(d); write(' ');
        n := n div d
      end;
      d := d + 1
    end;
    writeln('')
  end
end.
```

```bash
$ bin/mpc tests/factor.pas -o tests/factor.asm
$ nasm -f elf64 tests/factor.asm -o tests/factor.o
$ gcc tests/factor.o -o tests/factor -no-pie

$ tests/factor 84
2 2 3 7

$ tests/factor 100
2 2 5 5

$ tests/factor 17
17
```

### 9.2 `isprime.pas` — Verificação de número primo

```bash
$ tests/isprime 17
true
$ tests/isprime 18
false
$ tests/isprime 97
true
$ tests/isprime 1
false
```

Algoritmo: testa divisibilidade por todo `i` de 2 até `sqrt(n)` (calculado via `i\*i <= n`, evitando a necessidade de função de raiz quadrada).

### 9.3 `fibonacci.pas` — N-ésimo número de Fibonacci

```bash
$ tests/fibonacci 0
0
$ tests/fibonacci 10
55
$ tests/fibonacci 20
6765
$ tests/fibonacci 30
832040
```

Implementação iterativa (não recursiva), O(n), usando duas variáveis acumuladoras — evita o crescimento exponencial de chamadas que uma versão recursiva ingênua teria.

### 9.4 `pidigits.pas` — Dígitos de Pi

```bash
$ tests/pidigits 5
3.14159
$ tests/pidigits 10
3.1415926535
$ tests/pidigits 12
3.141592653589
```

Usa a **fórmula de Machin** (π/4 = 4·arctan(1/5) − arctan(1/239)), calculada via série de Taylor com aritmética de ponto fixo (escala por potência de 10), já que Mini-Pascal não possui tipos de ponto flutuante. Como a linguagem usa inteiros de 64 bits (sem suporte a *bignum*), o número de dígitos é limitado a 12 para evitar *overflow* — o programa trunca automaticamente requisições maiores, sem travar.

> \*\*Por que Machin e não Leibniz simples?\*\* Uma primeira versão deste programa usou a série de Leibniz (`π/4 = 1 - 1/3 + 1/5 - 1/7 + ...`), mas sua convergência é extremamente lenta (erro ≈ `1/(2·termos)`), exigindo bilhões de termos para poucos dígitos corretos. A fórmula de Machin converge exponencialmente mais rápido (cada termo da série de `arctan(1/x)` cai por um fator de `1/x²`), permitindo 12 dígitos corretos com poucas centenas de iterações.

\---

## 10\. Problemas comuns e dicas de depuração

### "unrecognized rule" no Flex

Se o Flex reportar `unrecognized rule` apontando para uma linha que parece uma regra válida, suspeite de **comentários `/\* ... \*/` colocados entre regras na seção de regras**. O Flex às vezes não tokeniza corretamente comentários de bloco fora da seção de definições. Solução: use comentários apenas na seção de definições (antes do primeiro `%%`), ou remova-os da seção de regras.

### Conflitos shift/reduce no Bison

Rode `bison -v` e inspecione `parser.output` (gerado em `build/`). Ele lista todos os estados do autômato e, quando há conflitos, mostra exatamente quais regras competem. O caso mais comum em gramáticas tipo Pascal é o "dangling else" (veja a seção 5) — resolvido com `%nonassoc` e `%prec`.

### `BEGIN` já está definido (erro de compilação no lexer)

Como mencionado na seção 4, `BEGIN` é uma macro do próprio Flex (usada para troca de estados `BEGIN(ESTADO)`). Sempre nomeie o token Pascal `begin` como algo diferente, por exemplo `BEGIN\_TOK`.

### Segmentation fault no executável gerado

Causas mais comuns:

* **Frame size não alinhado a 16 bytes**: a ABI x86-64 exige que `rsp` esteja alinhado a 16 bytes no momento de toda `call`. Se o tamanho do frame reservado (`sub rsp, N`) não for múltiplo de 16, chamadas a funções da libc (como `printf`) podem falhar silenciosamente ou causar *crash*. Veja `gen\_function()` em `codegen.c`, que arredonda `frame\_size` para o próximo múltiplo de 16.
* **Offset de variável incorreto**: confirme que `assign\_offsets()` é chamado com a mesma ordem de parâmetros/locais usada para popular o escopo (`build\_func\_scope()`), ou os offsets podem não corresponder às variáveis certas.
* **Esqueceu de copiar parâmetros para a pilha**: os parâmetros chegam em registradores (`rdi`, `rsi`, ...) pela convenção de chamada, mas o corpo da função espera lê-los da pilha (`\[rbp-N]`). O prólogo de cada função precisa copiar explicitamente cada registrador de parâmetro para seu slot na pilha.

### Funções recursivas "não são reconhecidas como função" dentro do próprio corpo

Um bug real encontrado durante o desenvolvimento: em Mini-Pascal (como em Pascal clássico), o valor de retorno de uma função é atribuído ao próprio nome da função (`fat := k \* fat(k - 1)`). A implementação inicial registrava esse "nome de retorno" como uma variável comum (`SYM\_VAR`) no escopo local da função — o que **sombreava** o símbolo da função (`SYM\_FUNC`) declarado no escopo pai. Resultado: qualquer chamada recursiva (`fat(k - 1)`) encontrava primeiro a variável de retorno e falhava com `'fat' nao e uma funcao`.

**Solução aplicada:** um novo tipo de símbolo, `SYM\_RETVAR`, marca especificamente a variável de retorno implícita. A busca usada para **atribuições e leituras de variável** (`scope\_lookup`) continua encontrando `SYM\_RETVAR` normalmente. Já a busca usada especificamente para **chamadas de função/procedimento** (`scope\_lookup\_callable`) ignora entradas `SYM\_RETVAR` e continua subindo pela cadeia de escopos até achar o símbolo `SYM\_FUNC`/`SYM\_PROC` real. Isso permite que `fat := ...` (atribuição) e `fat(...)` (chamada recursiva) coexistam corretamente dentro do mesmo corpo de função. Veja `tests/recursion\_test.pas` para um teste de fatorial recursivo que valida essa correção.

### "stack executável" (warning do linker)

```
ld: warning: ...: missing .note.GNU-stack section implies executable stack
```

Resolvido emitindo explicitamente, ao final do arquivo `.asm` gerado:

```asm
section .note.GNU-stack noalloc noexec nowrite progbits
```

### Erros de overflow em aritmética de ponto fixo (`pidigits`)

Como Mini-Pascal só tem `integer` de 64 bits (sem *bignum*), qualquer algoritmo que escale valores por potências grandes de 10 (necessário para simular ponto flutuante) eventualmente sofre overflow. A solução aplicada foi limitar o número de dígitos solicitados (`if n > 12 then n := 12`) — uma solução pragmática para as limitações da linguagem, e não um bug do compilador em si.

### Testando o pipeline em etapas isoladas

Para depurar qualquer programa `.pas`, é útil rodar cada etapa manualmente e inspecionar a saída intermediária:

```bash
bin/mpc meu\_programa.pas -o meu\_programa.asm   # gera o .asm; inspecione visualmente
nasm -f elf64 meu\_programa.asm -o meu\_programa.o   # se falhar aqui, e erro de sintaxe no .asm gerado
gcc meu\_programa.o -o meu\_programa -no-pie            # se falhar aqui, e erro de simbolo nao resolvido (extern faltando)
./meu\_programa <args>                                    # se travar/crashar aqui, e erro de logica/offset
```

\---

## 11\. Uso de IA/LLM no desenvolvimento

Conforme solicitado no enunciado do projeto, o uso de IA generativa foi feito de forma transparente e documentada.

**Modelo utilizado:** Claude (Anthropic), modelo Sonnet 4.6, via interface de chat com acesso a um ambiente de execução (sandbox Linux com `bash`, `gcc`, `flex`, `bison`, `nasm` instalados na sessão).

**Como foi usado:**

* Geração inicial do esqueleto do lexer (`lexer.l`), gramática (`parser.y`), AST, tabela de símbolos, análise semântica e gerador de código assembly, a partir de prompts descrevendo a arquitetura desejada (em inglês, como recomendado no enunciado, para melhores resultados).
* **Todo o código foi efetivamente compilado, montado, linkado e executado durante o desenvolvimento**, com cada etapa do pipeline (Flex → Bison → AST → análise semântica → Assembly → NASM → executável nativo) validada incrementalmente, e múltiplos bugs reais corrigidos no processo (erros de gramática para declarações `var` múltiplas, suporte a aspas simples no lexer, bug no gerador de código de divisão/módulo, overflow aritmético no cálculo de dígitos de π, troca da série de Leibniz pela fórmula de Machin por convergência insuficiente, ausência da seção `.note.GNU-stack`).
* Os 4 programas de teste obrigatórios (`factor.pas`, `isprime.pas`, `fibonacci.pas`, `pidigits.pas`) foram escritos, compilados e executados, com suas saídas comparadas manualmente contra os valores esperados antes de serem consideradas corretas.
* Este tutorial (Markdown) foi escrito a partir da experiência real de implementação, documentando decisões de design e problemas genuinamente encontrados e resolvidos durante o desenvolvimento (não apenas teoria genérica sobre compiladores).

**Prompts representativos utilizados internamente durante a construção** (resumo, não literais):

* *"write a Flex lexer for a Mini-Pascal subset with comments, identifiers, integers, relational/logical operators and line tracking"*
* *"write a Bison grammar for a Mini-Pascal subset with if/while/for, functions/procedures, write/writeln and proper operator precedence, building an AST"*
* *"generate x86-64 NASM assembly from an AST for a Pascal-like language using the System V calling convention"*

\---

## Licença / Créditos

Projeto acadêmico desenvolvido para a disciplina de Compiladores. Backend de geração de código: Assembly x86-64 (NASM) ao invés de LLVM, por escolha de design documentada na introdução deste tutorial.

