%{
/*
 * parser_minionese.y — Analisador Sintático (YACC/Bison) da Linguagem Minionese
 *
 * Integração com tabela de símbolos: pendente (ver documento de integração).
 * Por ora, todas as ações semânticas estão marcadas com TODO.
 */

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "tokens.h"
/* #include "tabela.h" */  /* TODO: descomentar ao integrar tabela de símbolos */

extern int  yylex(void);
extern int  yylineno;
void        yyerror(const char *msg);

%}

/* ─── Tipos de valor semântico ────────────────────────────────────── */
%union {
    char   *sval;   /* identificadores, strings, lexemas */
    int     ival;   /* inteiros literais                  */
    double  fval;   /* floats literais                    */
}

/* ─── Tokens (terminais) ─────────────────────────────────────────── */

/* Tipos primitivos */
%token <sval> TYPE_INT       /* stuart    */
%token <sval> TYPE_LONG      /* kevin     */
%token <sval> TYPE_SHORT     /* bob       */
%token <sval> TYPE_FLOAT     /* wii       */
%token <sval> TYPE_DOUBLE    /* wiiii     */
%token <sval> TYPE_BOOL      /* moodi     */
%token <sval> TYPE_STRING    /* blablabla */

/* Palavras-chave */
%token KW_DECL               /* para tu   */
%token KW_ASSIGN             /* muack     */
%token KW_PRINT              /* speyda    */
%token KW_INPUT              /* me want banana */
%token KW_ARRAY              /* tropa     */
%token KW_TYPEDEF            /* madama    */
%token KW_STRUCT             /* gelato    */
%token KW_ENUM               /* HanaDulSae */
%token KW_CONST              /* underwear */
%token KW_MAIN               /* missao    */
%token KW_BREAK              /* stopa     */
%token KW_FUNC_DECL          /* plano     */
%token KW_PARAM              /* BORA      */
%token KW_RETURN             /* TOMA      */
%token KW_CALL               /* !VAMOS!   */
%token KW_IF                 /* potato?   */
%token KW_ELIF               /* papaya?   */
%token KW_ELSE               /* bapple    */
%token KW_FOR                /* kampai    */
%token KW_FOREACH            /* whaaat    */
%token KW_WHILE              /* pwede na  */

/* Literais */
%token <sval> ID
%token <ival> LIT_INT
%token <fval> LIT_FLOAT
%token <sval> LIT_STRING
%token        LIT_TRUE       /* bananana   */
%token        LIT_FALSE      /* bananonina */
%token        LIT_NULL       /* noo        */

/* Operadores aritméticos */
%token OP_ADD   /* mas           */
%token OP_SUB   /* minus         */
%token OP_MUL   /* moltiplicare  */
%token OP_DIV   /* paghahati     */
%token OP_POW   /* potensering   */
%token OP_MOD   /* resto         */

/* Operadores relacionais */
%token OP_GT    /* vector   */
%token OP_LT    /* agnes    */
%token OP_EQ    /* margo    */
%token OP_NEQ   /* edith    */
%token OP_GTE   /* el macho */
%token OP_LTE   /* fluffy   */

/* Operadores lógicos */
%token OP_AND   /* et     */
%token OP_OR    /* silas  */
%token OP_NOT   /* tatata */
%token OP_IN    /* em     */

/* Operadores unários */
%token OP_INC   /* masmas      */
%token OP_DEC   /* minusminus  */

/* Delimitadores */
%token BLOCK_OPEN    /* :)  */
%token BLOCK_CLOSE   /* :(  */
%token STMT_END      /* ,   */
%token SEP           /* &   */
%token PAREN_OPEN    /* <   */
%token PAREN_CLOSE   /* >   */
%token PIPE          /* |   */
%token BRACKET_OPEN  /* [   */
%token BRACKET_CLOSE /* ]   */

/* ─── Tipos de não-terminais ─────────────────────────────────────── */
%type <sval> type id_expr
%type <sval> literal

/* ─── Precedência (menor = menor prioridade) ─────────────────────── */
%left  OP_OR
%left  OP_AND
%left  OP_EQ OP_NEQ
%left  OP_LT OP_GT OP_LTE OP_GTE
%left  OP_ADD OP_SUB
%left  OP_MUL OP_DIV OP_MOD
%right OP_POW
%right OP_NOT
%left  OP_INC OP_DEC

%%

/* ═══════════════════════════════════════════════════════════════════
   Ponto de entrada
   ═══════════════════════════════════════════════════════════════════ */

start
    : top_level_list
    ;

top_level_list
    : /* vazio */
    | top_level_list top_level_item
    ;

top_level_item
    : decl_stmt
    | func_decl
    | main_decl
    ;

/* ═══════════════════════════════════════════════════════════════════
   Declaração principal (missao)
   ═══════════════════════════════════════════════════════════════════ */

main_decl
    : KW_MAIN stmt_block
        { /* TODO: registrar escopo de missao */ }
    ;

/* ═══════════════════════════════════════════════════════════════════
   Declaração de função (plano)
   ═══════════════════════════════════════════════════════════════════ */

func_decl
    : KW_FUNC_DECL ID KW_PARAM BLOCK_OPEN params BLOCK_CLOSE stmt_block
        {
            /* TODO: tabela_declarar(escopo_atual, $2, TIPO_FUNCAO)  */
            /* TODO: tabela_adicionar_param(...)                      */
            /* TODO: criar_novo_escopo()                              */
            /* TODO: finalizar_escopo()                               */
            free($2);
        }
    ;

/* Assinatura de função sem corpo (declaração forward) */
func_signature
    : KW_FUNC_DECL ID KW_PARAM BLOCK_OPEN params BLOCK_CLOSE STMT_END
        {
            /* TODO: tabela_declarar(escopo_atual, $2, TIPO_FUNCAO) */
            free($2);
        }
    ;

params
    : /* vazio */
    | param_list
    ;

param_list
    : param
    | param_list SEP param
    ;

param
    : type ID
        {
            /* TODO: tabela_adicionar_param(funcao_atual, $2, tipo_de($1)) */
            free($2);
        }
    ;

/* ═══════════════════════════════════════════════════════════════════
   Bloco de comandos
   ═══════════════════════════════════════════════════════════════════ */

stmt_block
    : BLOCK_OPEN stmts BLOCK_CLOSE
        {
            /* TODO: criar_novo_escopo() antes, finalizar_escopo() depois */
        }
    ;

stmts
    : /* vazio */
    | stmts stmt
    ;

/* ═══════════════════════════════════════════════════════════════════
   Comandos (statements)
   ═══════════════════════════════════════════════════════════════════ */

stmt
    : null_stmt
    | return_stmt
    | break_stmt
    | if_stmt
    | while_stmt
    | for_stmt
    | foreach_stmt
    | decl_stmt
    | print_stmt
    | expr_stmt
    ;

null_stmt
    : STMT_END
    ;

return_stmt
    : KW_RETURN expr STMT_END
        { /* TODO: verificar tipo de retorno contra assinatura da função */ }
    ;

break_stmt
    : KW_BREAK STMT_END
    ;

print_stmt
    : KW_PRINT PAREN_OPEN expr PAREN_CLOSE STMT_END
    ;

expr_stmt
    : expr STMT_END
    ;

/* ═══════════════════════════════════════════════════════════════════
   Condicionais
   ═══════════════════════════════════════════════════════════════════ */

if_stmt
    : KW_IF expr stmt_block elif_chain else_opt
    ;

elif_chain
    : /* vazio */
    | elif_chain KW_ELIF expr stmt_block
    ;

else_opt
    : /* vazio */
    | KW_ELSE stmt_block
    ;

/* ═══════════════════════════════════════════════════════════════════
   Laços
   ═══════════════════════════════════════════════════════════════════ */

while_stmt
    : KW_WHILE expr stmt_block
    ;

for_stmt
    : KW_FOR ID OP_IN LIT_INT OP_SUB LIT_INT OP_SUB LIT_INT stmt_block
        {
            /* TODO: tabela_declarar(escopo_atual, $2, TIPO_STUART) — variável de iteração */
            free($2);
        }
    ;

foreach_stmt
    : KW_FOREACH ID OP_IN variable stmt_block
        {
            /* TODO: inferir tipo da variável iterada e declarar $2 */
            free($2);
        }
    ;

/* ═══════════════════════════════════════════════════════════════════
   Declarações (decl_stmt)
   ═══════════════════════════════════════════════════════════════════ */

decl_stmt
    : var_decl      STMT_END
    | const_decl    STMT_END
    | array_decl    STMT_END
    | struct_decl   STMT_END
    | enum_decl     STMT_END
    | typedef_decl  STMT_END
    | func_signature             /* já tem STMT_END interno */
    ;

/* ── Variável simples ──────────────────────────────────────────────── */

var_decl
    : KW_DECL type ID
        {
            /* TODO: tabela_declarar(escopo_atual, $3, tipo_de($2)) */
            free($3);
        }
    | KW_DECL type ID KW_ASSIGN expr
        {
            /* TODO: tabela_declarar(...)  */
            /* TODO: tabela_atribuir(..., valor_de(expr)) */
            free($3);
        }
    ;

/* ── Constante ────────────────────────────────────────────────────── */

const_decl
    : KW_CONST type ID KW_ASSIGN expr
        {
            /* TODO: tabela_declarar(escopo_atual, $3, TIPO_CONSTANTE) */
            /* TODO: tabela_atribuir(...)                               */
            free($3);
        }
    ;

/* ── Vetor (tropa) ────────────────────────────────────────────────── */

array_decl
    : KW_ARRAY type ID BRACKET_OPEN LIT_INT BRACKET_CLOSE
        {
            /* TODO: tabela_inicializar_vetor(escopo_atual, $3, tipo_de($2), $5) */
            free($3);
        }
    | KW_ARRAY type ID BRACKET_OPEN LIT_INT BRACKET_CLOSE KW_ASSIGN PIPE array_init_list PIPE
        {
            /* TODO: tabela_inicializar_vetor(...)                          */
            /* TODO: iterar array_init_list e tabela_atribuir_elemento_vetor */
            free($3);
        }
    ;

array_init_list
    : expr
    | array_init_list SEP expr
    ;

/* ── Struct (gelato) ──────────────────────────────────────────────── */

struct_decl
    : KW_TYPEDEF KW_STRUCT BLOCK_OPEN struct_fields BLOCK_CLOSE ID
        {
            /* TODO: tabela_declarar(escopo_atual, $6, TIPO_GELATO)       */
            /* TODO: para cada campo: tabela_adicionar_campo_gelato(...)   */
            free($6);
        }
    ;

struct_fields
    : struct_field
    | struct_fields struct_field
    ;

struct_field
    : KW_DECL type ID STMT_END
        {
            /* TODO: acumular campo para o struct em construção */
            free($3);
        }
    ;

/* ── Enum (HanaDulSae) ────────────────────────────────────────────── */

enum_decl
    : KW_ENUM ID BLOCK_OPEN enum_fields BLOCK_CLOSE
        {
            /* TODO: tabela_declarar(escopo_atual, $2, TIPO_ENUM)    */
            /* TODO: para cada valor: tabela_adicionar_valor_enum(...) */
            free($2);
        }
    ;

enum_fields
    : enum_field
    | enum_fields SEP enum_field
    ;

enum_field
    : ID
        {
            /* TODO: tabela_adicionar_valor_enum(enum_atual, $1, indice_auto) */
            free($1);
        }
    | ID KW_ASSIGN LIT_INT
        {
            /* TODO: tabela_adicionar_valor_enum(enum_atual, $1, $3) */
            free($1);
        }
    ;

/* ── Typedef (madama tipo) ────────────────────────────────────────── */

typedef_decl
    : KW_TYPEDEF type ID
        {
            /* TODO: tabela_declarar_typedef(escopo_atual, $3, tipo_de($2)) */
            free($3);
        }
    ;

/* ═══════════════════════════════════════════════════════════════════
   Tipos
   ═══════════════════════════════════════════════════════════════════ */

type
    : TYPE_INT      { $$ = strdup("stuart");    }
    | TYPE_LONG     { $$ = strdup("kevin");     }
    | TYPE_SHORT    { $$ = strdup("bob");       }
    | TYPE_FLOAT    { $$ = strdup("wii");       }
    | TYPE_DOUBLE   { $$ = strdup("wiiii");     }
    | TYPE_BOOL     { $$ = strdup("moodi");     }
    | TYPE_STRING   { $$ = strdup("blablabla"); }
    | KW_STRUCT ID  { $$ = $2; /* gelato ID */  }
    | KW_ENUM   ID  { $$ = $2; /* HanaDulSae ID */ }
    | ID            { $$ = $1; /* typedef ou identificador de tipo */ }
    ;

/* ═══════════════════════════════════════════════════════════════════
   Expressões
   ═══════════════════════════════════════════════════════════════════ */

expr
    : ternary_expr
    | logic_expr
    ;

ternary_expr
    : logic_expr PIPE logic_expr PAREN_CLOSE logic_expr
        /* Nota: '?' e ':' não são tokens Minionese; usando PIPE/PAREN_CLOSE
           como placeholders — ajustar ao definir tokens reais para ternário */
    ;

logic_expr
    : rel_expr
    | logic_expr OP_AND  rel_expr
    | logic_expr OP_OR   rel_expr
    | logic_expr OP_IN   rel_expr
    | OP_NOT logic_expr
    ;

rel_expr
    : add_expr
    | rel_expr OP_GT  add_expr
    | rel_expr OP_LT  add_expr
    | rel_expr OP_EQ  add_expr
    | rel_expr OP_NEQ add_expr
    | rel_expr OP_GTE add_expr
    | rel_expr OP_LTE add_expr
    ;

add_expr
    : mul_expr
    | add_expr OP_ADD mul_expr
    | add_expr OP_SUB mul_expr
    ;

mul_expr
    : unary_expr
    | mul_expr OP_MUL unary_expr
    | mul_expr OP_DIV unary_expr
    | mul_expr OP_MOD unary_expr
    | mul_expr OP_POW unary_expr
    ;

unary_expr
    : factor
    | variable OP_INC      { /* TODO: verificar tipo é numérico */ }
    | variable OP_DEC      { /* TODO: verificar tipo é numérico */ }
    ;

factor
    : PAREN_OPEN expr PAREN_CLOSE
    | literal
    | variable
    | func_call
    | input_expr
    ;

input_expr
    : KW_INPUT PAREN_OPEN PAREN_CLOSE
    ;

/* ─── Chamada de função ─────────────────────────────────────────── */

func_call
    : KW_CALL ID KW_PARAM BLOCK_OPEN args BLOCK_CLOSE
        {
            /* TODO: tabela_buscar_hierarquica(escopo_atual, $2)   */
            /* TODO: verificar número e tipos de argumentos        */
            free($2);
        }
    ;

args
    : /* vazio */
    | arg_list
    ;

arg_list
    : expr
    | arg_list SEP expr
    ;

/* ─── Variável / acesso ─────────────────────────────────────────── */

variable
    : id_expr
    | id_expr BRACKET_OPEN expr BRACKET_CLOSE   /* acesso a vetor */
        { /* TODO: tabela_acessar_elemento_vetor(...) */ }
    | id_expr PAREN_OPEN ID PAREN_CLOSE         /* acesso a campo de struct */
        {
            /* TODO: tabela_obter_campo_gelato(simbolo_de($1), $3) */
            free($3);
        }
    ;

id_expr
    : ID    { $$ = $1; /* TODO: tabela_buscar_hierarquica(escopo_atual, $1) */ }
    ;

/* ─── Literais ──────────────────────────────────────────────────── */

literal
    : LIT_INT     { $$ = NULL; /* TODO: empacotar valor inteiro   */ }
    | LIT_FLOAT   { $$ = NULL; /* TODO: empacotar valor float     */ }
    | LIT_STRING  { $$ = $1;   /* TODO: empacotar string          */ }
    | LIT_TRUE    { $$ = NULL; /* bananana  → 1                   */ }
    | LIT_FALSE   { $$ = NULL; /* bananonina → 0                  */ }
    | LIT_NULL    { $$ = NULL; /* noo                             */ }
    ;

%%

/* ═══════════════════════════════════════════════════════════════════
   Tratamento de erro
   ═══════════════════════════════════════════════════════════════════ */

void yyerror(const char *msg) {
    fprintf(stderr, "[ERRO SINTÁTICO] Linha %d: %s\n", yylineno, msg);
}
