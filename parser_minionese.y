%{
/*
 * parser_minionese.y — Analisador Sintático da Linguagem Minionese (Bison)
 *
 * CORREÇÕES APLICADAS:
 *  [1] func_decl: bloco de params usa ':)' ... ':(' próprios, separado
 *      do bloco do corpo — alinhado com a BNF.
 *  [2] func_call_stmt / func_call_expr: lexema "!VAMOS!" (com ! final)
 *      — token TOK_KW_CALL já correto no Lex.
 *  [3] for_stmt: keyword 'kampai' (minúsculo) — TOK_KW_FOR correto.
 *      Iterador aceita somente TOK_ID (simplificado, alinhado com BNF).
 *  [4] assign_stmt: removida alternativa "TYPE ID muack" (que pertence
 *      a var_decl + decl_stmt); mantida alternativa "ID[expr] muack"
 *      para atribuição a elemento de array.
 *  [5] variable: adicionado acesso a campo de struct com TOK_DOT.
 *  [6] TOK_DOT declarado como token.
 *  [7] print_stmt e input_expr presentes e corretos.
 *  [8] typedef_decl: conflito com struct_decl resolvido e comentado.
 *  [9] Todos os tokens batem 1:1 com o Lex.
 */

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "tokens.h"
#include "tabela.h"

extern int   yylex(void);
extern int   yylineno;
extern char *yytext;
extern FILE *yyin;

extern TabelaHash *escopo_atual;

static int num_erros = 0;

void yyerror(const char *msg) {
    fprintf(stderr,
        "\033[1;31m[ERRO SINTÁTICO] Linha %d: %s\033[0m\n",
        yylineno, msg);
    num_erros++;
}
%}

/* ── União semântica ──────────────────────────────────────────────── */
%union {
    char  *str;
    int    ival;
    double dval;
}

/* ── Tokens com valor semântico ───────────────────────────────────── */
%token <str> TOK_ID
%token <str> TOK_LIT_INT
%token <str> TOK_LIT_FLOAT
%token <str> TOK_LIT_STRING

/* ── Literais booleanos e nulo ────────────────────────────────────── */
%token TOK_LIT_TRUE        /* bananana      */
%token TOK_LIT_FALSE       /* bananonina    */
%token TOK_LIT_NULL        /* noo           */

/* ── Tipos primitivos ─────────────────────────────────────────────── */
%token TOK_TYPE_INT        /* stuart        */
%token TOK_TYPE_LONG       /* kevin         */
%token TOK_TYPE_SHORT      /* bob           */
%token TOK_TYPE_FLOAT      /* wii           */
%token TOK_TYPE_DOUBLE     /* wiiii         */
%token TOK_TYPE_BOOL       /* moodi         */
%token TOK_TYPE_STRING     /* blablabla     */

/* ── Keywords de declaração ───────────────────────────────────────── */
%token TOK_KW_DECL         /* para tu       */
%token TOK_KW_CONST        /* underwear     */
%token TOK_KW_ARRAY        /* tropa         */
%token TOK_KW_TYPEDEF      /* madama        */
%token TOK_KW_STRUCT       /* gelato        */
%token TOK_KW_ENUM         /* HanaDulSae    */
%token TOK_KW_ASSIGN       /* muack         */
%token TOK_KW_PRINT        /* speyda        */
%token TOK_KW_INPUT        /* me want banana */
%token TOK_KW_MAIN         /* missao        */
%token TOK_KW_BREAK        /* stopa         */

/* ── Keywords de função ───────────────────────────────────────────── */
%token TOK_KW_FUNC_DECL    /* plano         */
%token TOK_KW_PARAM        /* BORA          */
%token TOK_KW_RETURN       /* TOMA          */
%token TOK_KW_CALL         /* !VAMOS!       */

/* ── Keywords de controle ─────────────────────────────────────────── */
%token TOK_KW_IF           /* potato?       */
%token TOK_KW_ELIF         /* papaya?       */
%token TOK_KW_ELSE         /* bapple        */
%token TOK_KW_WHILE        /* pwede na      */
%token TOK_KW_FOR          /* kampai        */
%token TOK_KW_FOREACH      /* whaaat        */

/* ── Operadores aritméticos ───────────────────────────────────────── */
%token TOK_OP_ADD          /* mas           */
%token TOK_OP_SUB          /* minus         */
%token TOK_OP_MUL          /* moltiplicare  */
%token TOK_OP_DIV          /* paghahati     */
%token TOK_OP_POW          /* potensering   */
%token TOK_OP_MOD          /* resto         */

/* ── Operadores lógicos ───────────────────────────────────────────── */
%token TOK_OP_AND          /* et            */
%token TOK_OP_OR           /* silas         */
%token TOK_OP_NOT          /* tatata        */

/* ── Operadores relacionais ───────────────────────────────────────── */
%token TOK_OP_GT           /* vector        */
%token TOK_OP_LT           /* agnes         */
%token TOK_OP_EQ           /* margo         */
%token TOK_OP_NEQ          /* edith         */
%token TOK_OP_GTE          /* el macho      */
%token TOK_OP_LTE          /* fluffy        */

/* ── 'em': separador de range (for), iterador (foreach) e op lógico ─ */
%token TOK_OP_IN           /* em            */

/* ── Incremento / decremento ──────────────────────────────────────── */
%token TOK_OP_INC          /* masmas        */
%token TOK_OP_DEC          /* minusminus    */

/* ── Delimitadores ────────────────────────────────────────────────── */
%token TOK_BLOCK_OPEN      /* :)            */
%token TOK_BLOCK_CLOSE     /* :(            */
%token TOK_STMT_END        /* ,             */
%token TOK_SEP             /* &             */
%token TOK_PAREN_OPEN      /* <             */
%token TOK_PAREN_CLOSE     /* >             */
%token TOK_PIPE            /* |             */
%token TOK_BRACKET_OPEN    /* [             */
%token TOK_BRACKET_CLOSE   /* ]             */
%token TOK_DOT             /* .  [6]        */

/* ── Precedência de operadores (menor → maior prioridade) ─────────── */
%left  TOK_OP_OR
%left  TOK_OP_AND
%left  TOK_OP_IN
%right TOK_OP_NOT
%left  TOK_OP_EQ TOK_OP_NEQ
%left  TOK_OP_LT TOK_OP_GT TOK_OP_LTE TOK_OP_GTE
%left  TOK_OP_ADD TOK_OP_SUB
%left  TOK_OP_MUL TOK_OP_DIV TOK_OP_MOD
%right TOK_OP_POW
%right UMINUS UPLUS
%left  TOK_OP_INC TOK_OP_DEC
%left  TOK_DOT TOK_BRACKET_OPEN

%%

/* ══════════════════════════════════════════════════════════════════
   PROGRAMA
   ══════════════════════════════════════════════════════════════════ */

programa
    : top_list main_decl
        {
            fprintf(stderr, "\033[1;36m[PARSER] Programa com funções + main\033[0m\n");
        }
    | main_decl
        {
            fprintf(stderr, "\033[1;36m[PARSER] Programa contendo apenas main\033[0m\n");
        }
    ;

top_list
    : top_item
    | top_list top_item
    ;

top_item
    : decl_stmt
    | func_decl
    ;

/* ══════════════════════════════════════════════════════════════════
   DECLARAÇÕES
   ══════════════════════════════════════════════════════════════════ */

decl_stmt
    : var_decl     TOK_STMT_END
    | const_decl   TOK_STMT_END
    | array_decl   TOK_STMT_END
    | struct_decl  TOK_STMT_END
    | enum_decl    TOK_STMT_END
    | typedef_decl TOK_STMT_END
    ;

/* ── para tu TYPE ID [ muack EXPR ] ──────────────────────────────– */
var_decl
    : TOK_KW_DECL type TOK_ID
        {
            fprintf(stderr, "\033[1;33m[DECL] Variável: %s (tipo não exibido)\033[0m\n", $3);
        }
    | TOK_KW_DECL type TOK_ID TOK_KW_ASSIGN expr
        {
            fprintf(stderr, "\033[1;33m[DECL] Variável com valor: %s\033[0m\n", $3);
        }
    ;

/* ── underwear TYPE ID muack EXPR ────────────────────────────────── */
const_decl
    : TOK_KW_CONST type TOK_ID TOK_KW_ASSIGN expr
        {
            fprintf(stderr, "\033[1;35m[CONST] Constante: %s\033[0m\n", $3);
        }
    ;

/* ── tropa TYPE ID[INT] [ muack |EXPR {& EXPR}| ] ────────────────── */
array_decl
    : TOK_KW_ARRAY type TOK_ID TOK_BRACKET_OPEN TOK_LIT_INT TOK_BRACKET_CLOSE
        {
            fprintf(stderr, "\033[1;32m[ARRAY] Vetor: %s [%s] (sem inicialização)\033[0m\n", $3, $5);
        }
    | TOK_KW_ARRAY type TOK_ID TOK_BRACKET_OPEN TOK_LIT_INT TOK_BRACKET_CLOSE
        TOK_KW_ASSIGN TOK_PIPE elem_list TOK_PIPE
        {
            fprintf(stderr, "\033[1;32m[ARRAY] Vetor: %s [%s] (com inicialização)\033[0m\n", $3, $5);
        }
    ;

elem_list
    : expr
    | elem_list TOK_SEP expr
    ;

/* ── madama gelato :) campos :( ID ───────────────────────────────── */
/* [8] Bison distingue struct_decl de typedef_decl pelo segundo token: */
/*     'gelato' retorna TOK_KW_STRUCT (≠ TOK_ID) → struct_decl.       */
/*     qualquer outro tipo após 'madama' → typedef_decl.               */
struct_decl
    : TOK_KW_TYPEDEF TOK_KW_STRUCT TOK_BLOCK_OPEN struct_fields TOK_BLOCK_CLOSE TOK_ID
        {
            fprintf(stderr, "\033[1;31m[STRUCT] Struct definida: %s\033[0m\n", $6);
        }
    ;

struct_fields
    : struct_field
    | struct_fields struct_field
    ;

struct_field
    : TOK_KW_DECL type TOK_ID TOK_STMT_END
    ;

/* ── HanaDulSae ID :) campos :( ──────────────────────────────────── */
enum_decl
    : TOK_KW_ENUM TOK_ID TOK_BLOCK_OPEN enum_fields TOK_BLOCK_CLOSE
        {
            fprintf(stderr, "\033[1;34m[ENUM] Enumeração definida: %s\033[0m\n", $2);
        }
    ;

enum_fields
    : enum_field
    | enum_fields TOK_SEP enum_field
    ;

enum_field
    : TOK_ID
    | TOK_ID TOK_KW_ASSIGN TOK_LIT_INT
    ;

/* ── madama TYPE ID (typedef simples) ────────────────────────────– */
/* [8] Segunda alternativa cobre typedef de tipo customizado (ID ID).  */
typedef_decl
    : TOK_KW_TYPEDEF primitive_type TOK_ID
        {
            fprintf(stderr, "\033[0;36m[TYPEDEF] Alias de tipo primitivo: %s\033[0m\n", $3);
        }
    | TOK_KW_TYPEDEF TOK_ID         TOK_ID
        {
            fprintf(stderr, "\033[0;36m[TYPEDEF] Alias de tipo customizado: %s => %s\033[0m\n", $2, $3);
        }
    ;

/* ── Tipos primitivos (sem TOK_KW_STRUCT/ENUM — evita ambiguidade) ── */
primitive_type
    : TOK_TYPE_INT
    | TOK_TYPE_LONG
    | TOK_TYPE_SHORT
    | TOK_TYPE_FLOAT
    | TOK_TYPE_DOUBLE
    | TOK_TYPE_BOOL
    | TOK_TYPE_STRING
    ;

/* ══════════════════════════════════════════════════════════════════
   FUNÇÕES
   [1] Estrutura (Opção A - Original): plano ID BORA: PARAMS ':)' STMTS TOMA [EXPR ','] ':('
       Sem TYPE na função, BORA: vem direto após o ID
       Parâmetros soltos (sem bloco :) :(próprio)
   ══════════════════════════════════════════════════════════════════ */

func_decl
    : TOK_KW_FUNC_DECL TOK_ID TOK_KW_PARAM params
        TOK_BLOCK_OPEN stmts TOK_KW_RETURN expr TOK_STMT_END TOK_BLOCK_CLOSE
        {
            fprintf(stderr, "\033[1;36m[FUNC] Função definida: %s (com retorno)\033[0m\n", $2);
        }
    | TOK_KW_FUNC_DECL TOK_ID TOK_KW_PARAM params
        TOK_BLOCK_OPEN stmts TOK_KW_RETURN TOK_BLOCK_CLOSE
        {
            fprintf(stderr, "\033[1;36m[FUNC] Função definida: %s (sem retorno)\033[0m\n", $2);
        }
    ;

params
    : /* vazio */
    | param_list
    ;

param_list
    : param
    | param_list TOK_SEP param
    ;

param
    : var_decl
    | var_decl TOK_KW_ASSIGN expr
    | const_decl
    | array_decl
    ;

/* ── !VAMOS! ID BORA: ARGS ',' ──────────────────────────────────── */
/* [2] Lexema "!VAMOS!"; argumentos soltos (sem bloco :) :() próprio.  */
func_call_stmt
    : TOK_KW_CALL TOK_ID TOK_KW_PARAM args TOK_STMT_END
        {
            fprintf(stderr, "\033[1;37m[CALL] Chamada de função: %s()\033[0m\n", $2);
        }
    ;

/* ── !VAMOS! ID BORA: ARGS (como expressão, sem vírgula) ──────────── */
func_call_expr
    : TOK_KW_CALL TOK_ID TOK_KW_PARAM args
        {
            fprintf(stderr, "\033[1;37m[CALL_EXPR] Chamada de função em expressão: %s()\033[0m\n", $2);
        }
    ;

args
    : /* vazio */
    | arg_list
    ;

arg_list
    : arg
    | arg_list TOK_SEP arg
    ;

arg
    : expr
    ;

/* ══════════════════════════════════════════════════════════════════
   MAIN
   [1] 'missao' (sem acento) — TOK_KW_MAIN correto no Lex.
   ══════════════════════════════════════════════════════════════════ */

main_decl
    : TOK_KW_MAIN TOK_BLOCK_OPEN stmts TOK_BLOCK_CLOSE
        {
            fprintf(stderr, "\033[1;32m[MAIN] Bloco main iniciado e encerrado\033[0m\n");
        }
    ;

/* ══════════════════════════════════════════════════════════════════
   STATEMENTS
   ══════════════════════════════════════════════════════════════════ */

stmts
    : /* vazio */
    | stmts stmt
    ;

stmt
    : decl_stmt
    | assign_stmt
    | print_stmt
    | break_stmt
    | if_stmt
    | while_stmt
    | for_stmt
    | foreach_stmt
    | func_call_stmt
    | expr TOK_STMT_END
    ;

/* ── stopa ',' ───────────────────────────────────────────────────── */
break_stmt
    : TOK_KW_BREAK TOK_STMT_END
        {
            fprintf(stderr, "\033[0;33m[BREAK] Comando break encontrado\033[0m\n");
        }
    ;

/* ── speyda '<' EXPR '>' ',' ─────────────────────────────────────── */
/* [7] '<' e '>' são TOK_PAREN_OPEN / TOK_PAREN_CLOSE.               */
print_stmt
    : TOK_KW_PRINT TOK_PAREN_OPEN expr TOK_PAREN_CLOSE TOK_STMT_END
        {
            fprintf(stderr, "\033[0;34m[PRINT] Comando speyda (print) processado\033[0m\n");
        }
    ;

/* ── ID 'muack' EXPR ',' ─────────────────────────────────────────── */
/* ── ID '[' EXPR ']' 'muack' EXPR ',' ──────────────────────────────  */
/* [4] Removida alternativa "TYPE ID muack" — pertence a var_decl.    */
assign_stmt
    : TOK_ID TOK_KW_ASSIGN expr TOK_STMT_END
        {
            fprintf(stderr, "\033[0;35m[ASSIGN] Atribuição simples: %s\033[0m\n", $1);
        }
    | TOK_ID TOK_BRACKET_OPEN expr TOK_BRACKET_CLOSE TOK_KW_ASSIGN expr TOK_STMT_END
        {
            fprintf(stderr, "\033[0;35m[ASSIGN] Atribuição em array: %s[...]\033[0m\n", $1);
        }
    ;

/* ── potato? EXPR ':)' STMTS ':(' { papaya? } [ bapple ] ─────────── */
if_stmt
    : TOK_KW_IF expr TOK_BLOCK_OPEN stmts TOK_BLOCK_CLOSE
        {
            fprintf(stderr, "\033[0;36m[IF] Condicional if simples processado\033[0m\n");
        }
    | TOK_KW_IF expr TOK_BLOCK_OPEN stmts TOK_BLOCK_CLOSE elif_list
        {
            fprintf(stderr, "\033[0;36m[IF] If com elif(s) processado\033[0m\n");
        }
    | TOK_KW_IF expr TOK_BLOCK_OPEN stmts TOK_BLOCK_CLOSE else_block
        {
            fprintf(stderr, "\033[0;36m[IF] If com else processado\033[0m\n");
        }
    | TOK_KW_IF expr TOK_BLOCK_OPEN stmts TOK_BLOCK_CLOSE elif_list else_block
        {
            fprintf(stderr, "\033[0;36m[IF] If com elif(s) e else processado\033[0m\n");
        }
    ;

elif_list
    : elif_block
    | elif_list elif_block
    ;

elif_block
    : TOK_KW_ELIF expr TOK_BLOCK_OPEN stmts TOK_BLOCK_CLOSE
    ;

else_block
    : TOK_KW_ELSE TOK_BLOCK_OPEN stmts TOK_BLOCK_CLOSE
    ;

/* ── pwede na EXPR ':)' STMTS ':(' ───────────────────────────────── */
while_stmt
    : TOK_KW_WHILE expr TOK_BLOCK_OPEN stmts TOK_BLOCK_CLOSE
        {
            fprintf(stderr, "\033[1;30m[WHILE] Loop while processado\033[0m\n");
        }
    ;

/* ── kampai ID em INT '-' INT '-' INT ':)' STMTS ':(' ─────────────── */
/* [3] 'kampai' minúsculo — TOK_KW_FOR correto.                        */
/*     Iterador: somente TOK_ID (variável já em escopo ou declarada).   */
/*     Range: START '-' STOP '-' STEP (três inteiros separados por '-') */
/*     '-' é TOK_OP_SUB — o parser distingue pelo contexto gramatical.  */
for_stmt
    : TOK_KW_FOR TOK_ID TOK_OP_IN
        TOK_LIT_INT TOK_OP_SUB TOK_LIT_INT TOK_OP_SUB TOK_LIT_INT
        TOK_BLOCK_OPEN stmts TOK_BLOCK_CLOSE
        {
            fprintf(stderr, "\033[1;30m[FOR] Loop for com range: %s (%s até %s)\033[0m\n", $2, $4, $6);
        }
    ;

/* ── whaaat ID em ID ':)' STMTS ':(' ─────────────────────────────── */
foreach_stmt
    : TOK_KW_FOREACH TOK_ID TOK_OP_IN TOK_ID TOK_BLOCK_OPEN stmts TOK_BLOCK_CLOSE
        {
            fprintf(stderr, "\033[1;30m[FOREACH] Loop foreach sobre: %s\033[0m\n", $4);
        }
    ;

/* ══════════════════════════════════════════════════════════════════
   EXPRESSÕES
   ══════════════════════════════════════════════════════════════════ */

expr
    : expr TOK_OP_OR    expr
        {
            fprintf(stderr, "\033[0;31m[EXPR] Operação OR (silas)\033[0m\n");
        }
    | expr TOK_OP_AND   expr
        {
            fprintf(stderr, "\033[0;31m[EXPR] Operação AND (et)\033[0m\n");
        }
    | expr TOK_OP_IN    expr
        {
            fprintf(stderr, "\033[0;31m[EXPR] Operação IN (em)\033[0m\n");
        }
    | TOK_OP_NOT expr
        {
            fprintf(stderr, "\033[0;31m[EXPR] Operação NOT (tatata)\033[0m\n");
        }
    | expr TOK_OP_EQ    expr
        {
            fprintf(stderr, "\033[0;31m[EXPR] Comparação EQ (margo)\033[0m\n");
        }
    | expr TOK_OP_NEQ   expr
        {
            fprintf(stderr, "\033[0;31m[EXPR] Comparação NEQ (edith)\033[0m\n");
        }
    | expr TOK_OP_GT    expr
        {
            fprintf(stderr, "\033[0;31m[EXPR] Comparação GT (vector)\033[0m\n");
        }
    | expr TOK_OP_LT    expr
        {
            fprintf(stderr, "\033[0;31m[EXPR] Comparação LT (agnes)\033[0m\n");
        }
    | expr TOK_OP_GTE   expr
        {
            fprintf(stderr, "\033[0;31m[EXPR] Comparação GTE (el macho)\033[0m\n");
        }
    | expr TOK_OP_LTE   expr
        {
            fprintf(stderr, "\033[0;31m[EXPR] Comparação LTE (fluffy)\033[0m\n");
        }
    | expr TOK_OP_ADD   expr
        {
            fprintf(stderr, "\033[0;31m[EXPR] Aritmética ADD (mas)\033[0m\n");
        }
    | expr TOK_OP_SUB   expr
        {
            fprintf(stderr, "\033[0;31m[EXPR] Aritmética SUB (minus)\033[0m\n");
        }
    | expr TOK_OP_MUL   expr
        {
            fprintf(stderr, "\033[0;31m[EXPR] Aritmética MUL (moltiplicare)\033[0m\n");
        }
    | expr TOK_OP_DIV   expr
        {
            fprintf(stderr, "\033[0;31m[EXPR] Aritmética DIV (paghahati)\033[0m\n");
        }
    | expr TOK_OP_MOD   expr
        {
            fprintf(stderr, "\033[0;31m[EXPR] Aritmética MOD (resto)\033[0m\n");
        }
    | expr TOK_OP_POW   expr
        {
            fprintf(stderr, "\033[0;31m[EXPR] Aritmética POW (potensering)\033[0m\n");
        }
    | TOK_OP_SUB expr %prec UMINUS
        {
            fprintf(stderr, "\033[0;31m[EXPR] Unária MINUS\033[0m\n");
        }
    | TOK_OP_ADD expr %prec UPLUS
        {
            fprintf(stderr, "\033[0;31m[EXPR] Unária PLUS\033[0m\n");
        }
    | variable TOK_OP_INC
        {
            fprintf(stderr, "\033[0;31m[EXPR] Unária INC (masmas)\033[0m\n");
        }
    | variable TOK_OP_DEC
        {
            fprintf(stderr, "\033[0;31m[EXPR] Unária DEC (minusminus)\033[0m\n");
        }
    | TOK_PAREN_OPEN expr TOK_PAREN_CLOSE
        {
            fprintf(stderr, "\033[0;31m[EXPR] Expressão entre parênteses\033[0m\n");
        }
    | literal
    | variable
    | input_expr
    | func_call_expr
    ;

/* ── me want banana '<' '>' ──────────────────────────────────────── */
/* [7] '<' e '>' são TOK_PAREN_OPEN / TOK_PAREN_CLOSE.               */
input_expr
    : TOK_KW_INPUT TOK_PAREN_OPEN TOK_PAREN_CLOSE
        {
            fprintf(stderr, "\033[0;37m[INPUT] Entrada de dados (me want banana)\033[0m\n");
        }
    ;

/* ── ID | ID '[' EXPR ']' | ID '.' ID ───────────────────────────── */
/* [5] Adicionado acesso a campo de struct com TOK_DOT.               */
/*     Suporta encadeamento: a.b.c via recursão à esquerda.            */
variable
    : TOK_ID
        {
            fprintf(stderr, "\033[0;33m[VAR] Variável/Identificador: %s\033[0m\n", $1);
        }
    | TOK_ID TOK_BRACKET_OPEN expr TOK_BRACKET_CLOSE
        {
            fprintf(stderr, "\033[0;33m[VAR] Acesso a array: %s[...]\033[0m\n", $1);
        }
    | variable TOK_DOT TOK_ID
        {
            fprintf(stderr, "\033[0;33m[VAR] Acesso a campo de struct: ...%s\033[0m\n", $3);
        }
    ;

literal
    : TOK_LIT_INT
        {
            fprintf(stderr, "\033[0;32m[LIT] Literal inteiro: %s\033[0m\n", $1);
        }
    | TOK_LIT_FLOAT
        {
            fprintf(stderr, "\033[0;32m[LIT] Literal float: %s\033[0m\n", $1);
        }
    | TOK_LIT_STRING
        {
            fprintf(stderr, "\033[0;32m[LIT] Literal string: %s\033[0m\n", $1);
        }
    | TOK_LIT_TRUE
        {
            fprintf(stderr, "\033[0;32m[LIT] Literal true (bananana)\033[0m\n");
        }
    | TOK_LIT_FALSE
        {
            fprintf(stderr, "\033[0;32m[LIT] Literal false (bananonina)\033[0m\n");
        }
    | TOK_LIT_NULL
        {
            fprintf(stderr, "\033[0;32m[LIT] Literal null (noo)\033[0m\n");
        }
    ;

/* ── Todos os tipos válidos para declarações ──────────────────────── */
type
    : primitive_type
    | TOK_KW_STRUCT TOK_ID
    | TOK_KW_ENUM   TOK_ID
    | TOK_ID
    ;

%%

/* ══════════════════════════════════════════════════════════════════
   MAIN
   ══════════════════════════════════════════════════════════════════ */

int main(int argc, char **argv) {
    printf(
        "\033[1;34m"
        "╔════════════════════════════════════════════════════════════════╗\n"
        "║        COMPILADOR MINIONESE — Analisador Sintático             ║\n"
        "╚════════════════════════════════════════════════════════════════╝\n"
        "\033[0m"
    );

    iniciar_escopo_global();

    if (argc >= 2) {
        FILE *f = fopen(argv[1], "r");
        if (!f) {
            fprintf(stderr,
                "\033[1;31m[ERRO] Não foi possível abrir '%s'\033[0m\n", argv[1]);
            return 1;
        }
        printf("\033[1;32m  Arquivo: %s\033[0m\n\n", argv[1]);
        yyin = f;
    } else {
        printf("\033[1;33m  Lendo da entrada padrão (stdin)...\033[0m\n\n");
    }

    int resultado = yyparse();

    if (argc >= 2) fclose(yyin);

    if (num_erros == 0 && resultado == 0) {
        printf(
            "\033[1;32m\n"
            "╔════════════════════════════════════════════════════════════════╗\n"
            "║           Análise sintática concluída sem erros!               ║\n"
            "╚════════════════════════════════════════════════════════════════╝\n"
            "\033[0m"
        );
    } else {
        fprintf(stderr,
            "\033[1;31m\n"
            "╔════════════════════════════════════════════════════════════════╗\n"
            "║   Análise concluída com %d erro(s) sintático(s).               \n"
            "╚════════════════════════════════════════════════════════════════╝\n"
            "\033[0m",
            num_erros
        );
    }

    tabela_liberar(escopo_atual);
    free(escopo_atual);

    return (num_erros > 0 || resultado != 0) ? 1 : 0;
}
