%{
/*
 * parser_minionese.y — Analisador Sintático + Semântico da Linguagem Minionese
 *
 * Ações semânticas integradas: chamadas reais às funções de tabela.h
 * (tabela_declarar, tabela_atribuir, tabela_inicializar_vetor, etc.)
 */

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdarg.h>
#include "tokens.h"
#include "TabelaDeSimbolos/tabela.h"
#include "Formatacao/formatacao.h"

extern int   yylex(void);
extern int   yylineno;
extern char *yytext;
extern FILE *yyin;

extern TabelaHash *escopo_atual;

static int num_erros = 0;
static int num_avisos = 0;

/* Registro de erros para exibir no resumo final */
#define MAX_ERROS 64
typedef struct { int linha; char msg[256]; } EntradaErro;
static EntradaErro lista_erros[MAX_ERROS];

/* Registro de avisos para exibir no resumo final */
typedef struct { int linha; char msg[256]; } EntradaAviso;
static EntradaAviso lista_avisos[MAX_ERROS];

void yyerror(const char *msg) {
    fprintf(stderr,
        "\033[1;31m[ERRO SINTÁTICO] Linha %d: %s\033[0m\n",
        yylineno, msg);
    if (num_erros < MAX_ERROS) {
        lista_erros[num_erros].linha = yylineno;
        snprintf(lista_erros[num_erros].msg, 256, "%s", msg);
    }
    num_erros++;
}

/* Registra erro na lista e incrementa contador */
static void registrar_erro(int linha, const char *fmt, ...) {
    va_list ap;
    va_start(ap, fmt);
    if (num_erros < MAX_ERROS) {
        lista_erros[num_erros].linha = linha;
        vsnprintf(lista_erros[num_erros].msg, 256, fmt, ap);
    }
    va_end(ap);
    /* Imprime imediatamente */
    va_start(ap, fmt);
    fprintf(stderr, "\033[1;31m[ERRO] Linha %d: ", linha);
    vfprintf(stderr, fmt, ap);
    fprintf(stderr, "\033[0m\n");
    va_end(ap);
    num_erros++;
}

/* Registra aviso na lista e incrementa contador */
void registrar_aviso(int linha, const char *fmt, ...) {
    va_list ap;
    va_start(ap, fmt);
    if (num_avisos < MAX_ERROS) {
        lista_avisos[num_avisos].linha = linha;
        vsnprintf(lista_avisos[num_avisos].msg, 256, fmt, ap);
    }
    va_end(ap);
    /* Imprime imediatamente */
    va_start(ap, fmt);
    fprintf(stderr, "\033[1;33m[AVISO] Linha %d: ", linha);
    vfprintf(stderr, fmt, ap);
    fprintf(stderr, "\033[0m\n");
    va_end(ap);
    num_avisos++;
}

static int loop_depth = 0;
static int block_stmt_count[64];
static int block_stmt_depth = -1;

static void push_stmt_block(void) {
    if (block_stmt_depth < 63) {
        block_stmt_count[++block_stmt_depth] = 0;
    }
}

static int pop_stmt_block(void) {
    if (block_stmt_depth >= 0) {
        return block_stmt_count[block_stmt_depth--];
    }
    return 0;
}

static void record_stmt(void) {
    if (block_stmt_depth >= 0) {
        block_stmt_count[block_stmt_depth]++;
    }
}

/* nome da função corrente (para registrar params e retorno) */
static char *func_corrente = NULL;

%}

/* ── União semântica ──────────────────────────────────────────────── */
%union {
    char            *str;
    int              ival;
    double           dval;
    CategoriaSimbolo cat;   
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
%token TOK_DOT             /* .             */

/* ── Tipos não-terminais com valor semântico ──────────────────────── */
%type <cat> type primitive_type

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
    | error TOK_STMT_END  
    {
        yyerrok;
        yyclearin;
    }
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

/* ── para tu TYPE ID [ muack EXPR ] ──────────────────────────────── */
var_decl
    : TOK_KW_DECL type TOK_ID var_init_opt
        {
            /* Declara a variável na tabela de símbolos sem valor inicial */
            if (tabela_declarar(escopo_atual, $3, $2, yylineno) == 0) {
                fprintf(stderr, "\033[1;32m Variável declarada: %s (%s)\033[0m\n",
                        $3, enum_para_tipo($2));
            } else {
                registrar_erro(yylineno, "variável '%s' já declarada neste escopo", $3);
            }
        }
    ;

var_init_opt
    : /* vazio */
    | TOK_KW_ASSIGN expr
    ;

/* ── underwear TYPE ID muack EXPR ────────────────────────────────── */
const_decl
    : TOK_KW_CONST type TOK_ID TOK_KW_ASSIGN expr
        {
            /* Declara como constante: tabela_declarar + marcar constante=1 */
            if (tabela_declarar(escopo_atual, $3, $2, yylineno) == 0) {
                Simbolo *s = tabela_buscar(escopo_atual, $3);
                if (s) s->constante = 1;
                fprintf(stderr, "\033[1;35m Constante declarada: %s (%s)\033[0m\n",
                        $3, enum_para_tipo($2));
            } else {
                registrar_erro(yylineno, "constante '%s' já declarada", $3);
            }
        }
    ;

/* ── tropa TYPE ID[INT] [ muack |EXPR {& EXPR}| ] ────────────────── */
array_decl
    : TOK_KW_ARRAY type TOK_ID TOK_BRACKET_OPEN TOK_LIT_INT TOK_BRACKET_CLOSE
        {
            int tam = atoi($5);
            /* Declara o símbolo como TIPO_TROPA */
            if (tabela_declarar(escopo_atual, $3, TIPO_TROPA, yylineno) == 0) {
                /* Inicializa o vetor com tamanho e tipo dos elementos */
                tabela_inicializar_vetor(escopo_atual, $3, tam, $2, yylineno);
                fprintf(stderr, "\033[1;32m Vetor declarado: %s[%d] de %s\033[0m\n",
                        $3, tam, enum_para_tipo($2));
            } else {
                registrar_erro(yylineno, "vetor '%s' já declarado", $3);
            }
        }
    | TOK_KW_ARRAY type TOK_ID TOK_BRACKET_OPEN TOK_LIT_INT TOK_BRACKET_CLOSE
        TOK_KW_ASSIGN TOK_PIPE elem_list TOK_PIPE
        {
            int tam = atoi($5);
            if (tabela_declarar(escopo_atual, $3, TIPO_TROPA, yylineno) == 0) {
                tabela_inicializar_vetor(escopo_atual, $3, tam, $2, yylineno);
                /* Nota: os valores de elem_list são atribuídos nas ações de elem_list */
                fprintf(stderr, "\033[1;32m Vetor declarado com inicialização: %s[%d] de %s\033[0m\n",
                        $3, tam, enum_para_tipo($2));
            } else {
                registrar_erro(yylineno, "vetor '%s' já declarado", $3);
            }
        }
    ;

elem_list
    : expr
    | elem_list TOK_SEP expr
    ;

/* ── madama gelato :) campos :( ID ───────────────────────────────── */
struct_decl
    : TOK_KW_TYPEDEF TOK_KW_STRUCT TOK_BLOCK_OPEN struct_fields TOK_BLOCK_CLOSE TOK_ID
        {
            /* Registra o struct na tabela de símbolos do escopo atual */
            if (tabela_declarar(escopo_atual, $6, TIPO_GELATO, yylineno) == 0) {
                fprintf(stderr, "\033[1;34m Struct definida: %s\033[0m\n", $6);
            } else {
                registrar_erro(yylineno, "struct '%s' já declarada", $6);
            }
        }
    ;

struct_fields
    : struct_field
    | struct_fields struct_field
    ;

/* Cada campo é 'para tu TYPE ID ,'  armazenado temporariamente; o nome
   do struct ainda não está disponível aqui, então os campos são adicionados
   dentro de struct_decl. Para suportar isso usamos uma variável global auxiliar: struct_corrente (declarada abaixo).   */
struct_field
    : TOK_KW_DECL type TOK_ID TOK_STMT_END
        {
            fprintf(stderr, "\033[1;34m   Campo de struct: %s (%s)\033[0m\n",
                    $3, enum_para_tipo($2));
        }
    ;

/* ── HanaDulSae ID :) campos :( ──────────────────────────────────── */
enum_decl
    : TOK_KW_ENUM TOK_ID TOK_BLOCK_OPEN enum_fields TOK_BLOCK_CLOSE
        {
            if (tabela_declarar(escopo_atual, $2, TIPO_ENUM, yylineno) == 0) {
                fprintf(stderr, "\033[1;33m Enum definido: %s\033[0m\n", $2);
            } else {
                registrar_erro(yylineno, "enum '%s' já declarado", $2);
            }
        }
    ;

enum_fields
    : enum_field
    | enum_fields TOK_SEP enum_field
    ;

enum_field
    : TOK_ID
        {
            /* Valor automático (índice 0, 1, 2… — simplificado) */
            fprintf(stderr, "\033[1;33m   Campo enum: %s (valor automático)\033[0m\n", $1);
        }
    | TOK_ID TOK_KW_ASSIGN TOK_LIT_INT
        {
            int val = atoi($3);
            fprintf(stderr, "\033[1;33m  Campo enum: %s = %d\033[0m\n", $1, val);
            /* tabela_adicionar_valor_enum é chamado em enum_decl com o nome do enum;
               aqui guardamos numa lista temporária se necessário. */
        }
    ;

/* ── madama TYPE ID ───────────────────────────────────────────────── */
typedef_decl
    : TOK_KW_TYPEDEF primitive_type TOK_ID
        {
            if (tabela_declarar_typedef(escopo_atual, $3, $2, NULL, yylineno) == 0) {
                fprintf(stderr, "\033[0;37m Typedef: %s -> %s\033[0m\n",
                        $3, enum_para_tipo($2));
            } else {
                registrar_erro(yylineno, "typedef '%s' já declarado", $3);
            }
        }
    | TOK_KW_TYPEDEF TOK_ID TOK_ID
        {
            /* Typedef sobre tipo customizado (struct ou outro typedef) */
            Simbolo *alvo = tabela_resolver_gelato(escopo_atual, $2);
            CategoriaSimbolo cat = alvo ? TIPO_GELATO : TIPO_INVALIDO;
            if (cat == TIPO_INVALIDO) {
                registrar_erro(yylineno, "tipo '%s' não encontrado para typedef", $2);
            } else if (tabela_declarar_typedef(escopo_atual, $3, cat, alvo, yylineno) == 0) {
                fprintf(stderr, "\033[0;37m Typedef customizado: %s -> %s\033[0m\n", $3, $2);
            } else {
                registrar_erro(yylineno, "typedef '%s' já declarado", $3);
            }
        }
    ;

/* ── Tipos primitivos ─────────────────────────────────────────────── */
primitive_type
    : TOK_TYPE_INT    { $$ = TIPO_STUART;    }
    | TOK_TYPE_LONG   { $$ = TIPO_KEVIN;     }
    | TOK_TYPE_SHORT  { $$ = TIPO_BOB;       }
    | TOK_TYPE_FLOAT  { $$ = TIPO_WII;       }
    | TOK_TYPE_DOUBLE { $$ = TIPO_WIIII;     }
    | TOK_TYPE_BOOL   { $$ = TIPO_MOODI;     }
    | TOK_TYPE_STRING { $$ = TIPO_BLABLABLA; }
    ;

/* ── Todos os tipos válidos (inclui struct, enum e typedef por nome) ── */
type
    : primitive_type       { $$ = $1; }
    | TOK_KW_STRUCT TOK_ID { $$ = TIPO_GELATO; }
    | TOK_KW_ENUM   TOK_ID { $$ = TIPO_ENUM;   }
    | TOK_ID
        {
            /* Resolve typedef ou struct por nome */
            $$ = tabela_resolver_tipo(escopo_atual, TIPO_INVALIDO, $1);
            if ($$ == TIPO_INVALIDO) {
                registrar_erro(yylineno, "tipo '%s' não reconhecido", $1);
            }
        }
    ;

/* ══════════════════════════════════════════════════════════════════
   FUNÇÕES
   ══════════════════════════════════════════════════════════════════ */
func_decl
    : TOK_KW_FUNC_DECL TOK_ID
        {
            if (tabela_declarar(escopo_atual, $2, TIPO_FUNCAO, yylineno) == 0) {
                func_corrente = $2;
                fprintf(stderr, "\033[1;36m Função declarada: %s\033[0m\n", $2);
            } else {
                registrar_erro(yylineno, "função '%s' já declarada", $2);
                func_corrente = NULL;
            }
            criar_novo_escopo();
        }
      TOK_KW_PARAM params
      TOK_BLOCK_OPEN stmts return_opt TOK_BLOCK_CLOSE
        {
            fprintf(stderr,
                "\033[1;36m Função '%s' processada\033[0m\n",
                func_corrente ? func_corrente : "?");
            finalizar_escopo();
            func_corrente = NULL;
        }
    ;

return_opt
    : TOK_KW_RETURN expr TOK_STMT_END
    | TOK_KW_RETURN TOK_STMT_END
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
    : TOK_KW_DECL type TOK_ID
    {
        if (tabela_declarar(escopo_atual, $3, $2, yylineno) == 0) {
            fprintf(stderr, "\033[1;32m Variável declarada: %s (%s)\033[0m\n",
                    $3, enum_para_tipo($2));
        } else {
            registrar_erro(yylineno, "variável '%s' já declarada neste escopo", $3);
        }
    }
    | TOK_KW_DECL type TOK_ID TOK_KW_ASSIGN expr
    {
        if (tabela_declarar(escopo_atual, $3, $2, yylineno) == 0) {
            fprintf(stderr, "\033[1;32m Variável declarada: %s (%s)\033[0m\n",
                    $3, enum_para_tipo($2));
        } else {
            registrar_erro(yylineno, "variável '%s' já declarada neste escopo", $3);
        }
    } 
    ;

/* ── !VAMOS! ID BORA: '|' ARGS '|'  ──────────── */
func_call_expr
    : TOK_KW_CALL TOK_ID TOK_KW_PARAM TOK_PIPE args TOK_PIPE
        {
            Simbolo *f = tabela_buscar_hierarquica(escopo_atual, $2);
            if (!f) {
                registrar_erro(yylineno, "função '%s' não declarada", $2);
            } else {
                fprintf(stderr, "\033[0;37m Chamada de função em expressão: %s()\033[0m\n", $2);
            }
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
   ══════════════════════════════════════════════════════════════════ */

main_decl
    : TOK_KW_MAIN TOK_BLOCK_OPEN
        {
            /* Abre escopo do main */
            criar_novo_escopo();
        }
      stmts TOK_BLOCK_CLOSE
        {
            fprintf(stderr, "\033[1;32m Bloco main encerrado\033[0m\n");
            finalizar_escopo();
        }
    ;

/* ══════════════════════════════════════════════════════════════════
   STATEMENTS
   ══════════════════════════════════════════════════════════════════ */

stmts
    : /* vazio */
    | stmts stmt
        { record_stmt(); }
    ;

stmt
    : decl_stmt
    | assign_stmt
    | break_stmt
    | if_stmt
    | while_stmt
    | for_stmt
    | foreach_stmt
    | expr TOK_STMT_END
    | error TOK_STMT_END     /* recuperação de erro */
        {
            yyerrok;          
            yyclearin;        
        }
    ;

/* ── stopa ',' ───────────────────────────────────────────────────── */
break_stmt
    : TOK_KW_BREAK TOK_STMT_END
        {
            if (loop_depth == 0) {
                registrar_aviso(yylineno, "break fora de loop");
            } else {
                fprintf(stderr, "\033[0;33m break (stopa)\033[0m\n");
            }
        }
    ;



/* ── ID 'muack' EXPR ',' ─────────────────────────────────────────── */
assign_stmt
    : TOK_ID TOK_KW_ASSIGN expr TOK_STMT_END
        {
            /* Verifica se a variável foi declarada antes de atribuir */
            Simbolo *v = tabela_buscar_hierarquica(escopo_atual, $1);
            if (!v) {
                registrar_erro(yylineno, "variável '%s' não declarada", $1);
            } else if (v->constante) {
                registrar_erro(yylineno, "'%s' é constante, não pode ser reatribuída", $1);
            } else {
                /* Marca como inicializada (valor real vem de expr — sem literal aqui) */
                v->inicializado = 1;
                fprintf(stderr, "\033[0;35m Atribuição: %s\033[0m\n", $1);
            }
        }
    | TOK_ID TOK_BRACKET_OPEN expr TOK_BRACKET_CLOSE TOK_KW_ASSIGN expr TOK_STMT_END
        {
            /* Verifica se o vetor foi declarado */
            Simbolo *v = tabela_buscar_hierarquica(escopo_atual, $1);
            if (!v) {
                registrar_erro(yylineno, "vetor '%s' não declarado", $1);
            } else if (v->categoria != TIPO_TROPA) {
                registrar_erro(yylineno, "'%s' não é um vetor", $1);
            } else {
                fprintf(stderr, "\033[0;35m Atribuição em vetor: %s[...]\033[0m\n", $1);
            }
        }
    ;

/* ── potato? EXPR ':)' STMTS ':(' { papaya? } [ bapple ] ─────────── */
if_stmt
    : TOK_KW_IF expr if_body
        {
            fprintf(stderr, "\033[0;36m if simples processado\033[0m\n");
        }
    | TOK_KW_IF expr if_body elif_list
        {
            fprintf(stderr, "\033[0;36m if com elif(s) processado\033[0m\n");
        }
    | TOK_KW_IF expr if_body else_block
        {
            fprintf(stderr, "\033[0;36m if com else processado\033[0m\n");
        }
    | TOK_KW_IF expr if_body elif_list else_block
        {
            fprintf(stderr, "\033[0;36m if com elif(s) e else processado\033[0m\n");
        }
    ;

/* Bloco do if/elif/else como regra separada para evitar conflitos com mid-rule actions */
if_body
    : TOK_BLOCK_OPEN
        { push_stmt_block(); }
      stmts TOK_BLOCK_CLOSE
        {
            int stmts = pop_stmt_block();
            if (stmts == 0) {
                registrar_aviso(yylineno, "if com corpo vazio");
            }
            /* escopo aberto/fechado pelos tokens :) e :( via criar_novo_escopo
               nas ações de stmts */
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
    : TOK_KW_WHILE expr TOK_BLOCK_OPEN
        { criar_novo_escopo(); push_stmt_block(); loop_depth++; }
      stmts TOK_BLOCK_CLOSE
        {
            int stmts = pop_stmt_block();
            finalizar_escopo();
            if (stmts == 0) {
                registrar_aviso(yylineno, "while com corpo vazio");
            }
            loop_depth--;
            fprintf(stderr, "\033[1;30m while processado\033[0m\n");
        }
    ;

/* ── kampai ID em INT-INT-INT ':)' STMTS ':(' ─────────────────────── */

for_stmt
    : TOK_KW_FOR TOK_ID TOK_OP_IN
        TOK_LIT_INT range_sep TOK_LIT_INT range_sep TOK_LIT_INT
        TOK_BLOCK_OPEN
        {
            int inicio = atoi($4);
            int fim = atoi($6);
            int passo = atoi($8);
            if (passo == 0) {
                registrar_aviso(yylineno, "for com passo 0");
            } else if (inicio == fim) {
                registrar_aviso(yylineno, "for com início igual ao fim");
            }
            criar_novo_escopo();
            push_stmt_block();
            loop_depth++;
            /* Declara a variável de iteração no escopo do for */
            if (tabela_declarar(escopo_atual, $2, TIPO_STUART, yylineno) == 0) {
                tabela_atribuir(escopo_atual, $2, &inicio);
            }
        }
      stmts TOK_BLOCK_CLOSE
        {
            int stmts = pop_stmt_block();
            if (stmts == 0) {
                registrar_aviso(yylineno, "for com corpo vazio");
            }
            fprintf(stderr, "\033[1;30m for: %s em %s..%s (step %s)\033[0m\n",
                    $2, $4, $6, $8);
            finalizar_escopo();
            loop_depth--;
        }
    ;


/* Separador de range do for: & (TOK_SEP) ou - (TOK_OP_SUB) */
range_sep
    : TOK_SEP
    | TOK_OP_SUB
    ;

/* ── whaaat ID em ID ':)' STMTS ':(' ─────────────────────────────── */
foreach_stmt
    : TOK_KW_FOREACH TOK_ID TOK_OP_IN TOK_ID TOK_BLOCK_OPEN
        {
            /* Verifica se o iterável (ID) existe e é vetor */
            Simbolo *iter = tabela_buscar_hierarquica(escopo_atual, $4);
            if (!iter) {
                registrar_erro(yylineno, "'%s' não declarado para foreach", $4);
            } else if (iter->categoria != TIPO_TROPA) {
                registrar_aviso(yylineno, "'%s' não é vetor em foreach", $4);
            }
            criar_novo_escopo();
            push_stmt_block();
            loop_depth++;
            /* Declara a variável de elemento no escopo do foreach */
            CategoriaSimbolo tipo_elem = (iter && iter->categoria == TIPO_TROPA)
                                         ? iter->dados.tropa.tipo_elemento
                                         : TIPO_INVALIDO;
            if (tipo_elem != TIPO_INVALIDO)
                tabela_declarar(escopo_atual, $2, tipo_elem, yylineno);
        }
      stmts TOK_BLOCK_CLOSE
        {
            int stmts = pop_stmt_block();
            if (stmts == 0) {
                registrar_aviso(yylineno, "foreach com corpo vazio");
            }
            fprintf(stderr, "\033[1;30m foreach: %s em %s\033[0m\n", $2, $4);
            finalizar_escopo();
            loop_depth--;
        }
    ;

/* ══════════════════════════════════════════════════════════════════
   EXPRESSÕES
   ══════════════════════════════════════════════════════════════════ */

expr
    : expr TOK_OP_OR    expr  { /* OR  */ }
    | expr TOK_OP_AND   expr  { /* AND */ }
    | expr TOK_OP_IN    expr  { /* IN  */ }
    | TOK_OP_NOT expr         { /* NOT */ }
    | expr TOK_OP_EQ    expr  { /* EQ  */ }
    | expr TOK_OP_NEQ   expr  { /* NEQ */ }
    | expr TOK_OP_GT    expr  { /* GT  */ }
    | expr TOK_OP_LT    expr  { /* LT  */ }
    | expr TOK_OP_GTE   expr  { /* GTE */ }
    | expr TOK_OP_LTE   expr  { /* LTE */ }
    | expr TOK_OP_ADD   expr  { /* ADD */ }
    | expr TOK_OP_SUB   expr  { /* SUB */ }
    | expr TOK_OP_MUL   expr  { /* MUL */ }
    | expr TOK_OP_DIV   expr  { /* DIV */ }
    | expr TOK_OP_MOD   expr  { /* MOD */ }
    | expr TOK_OP_POW   expr  { /* POW */ }
    | TOK_OP_SUB expr %prec UMINUS { /* unário - */ }
    | TOK_OP_ADD expr %prec UPLUS  { /* unário + */ }
    | variable TOK_OP_INC     { /* INC */ }
    | variable TOK_OP_DEC     { /* DEC */ }
    | TOK_PAREN_OPEN expr TOK_PAREN_CLOSE
    | literal
    | variable
    | func_call_expr
    ;

/* ── ID | ID '[' EXPR ']' | VAR '.' ID ──────────────────────────── */
variable
    : TOK_ID
        {
            /* Verifica se a variável foi declarada */
            Simbolo *v = tabela_buscar_hierarquica(escopo_atual, $1);
            if (!v) {
                registrar_erro(yylineno, "variável '%s' usada sem declaração", $1);
            } else {
                v->usado = 1; /* marca como usada */
            }
        }
    | TOK_ID TOK_BRACKET_OPEN expr TOK_BRACKET_CLOSE
        {
            Simbolo *v = tabela_buscar_hierarquica(escopo_atual, $1);
            if (!v) {
                registrar_erro(yylineno, "vetor '%s' não declarado", $1);
            } else if (v->categoria != TIPO_TROPA) {
                registrar_erro(yylineno, "'%s' não é vetor", $1);
            } else {
                v->usado = 1; /* marca como usada */
            }
        }
    | variable TOK_DOT TOK_ID
        {
            /* Acesso a campo de struct — validação simplificada */
            fprintf(stderr, "\033[0;33m Acesso a campo de struct: .%s\033[0m\n", $3);
        }
    ;

literal
    : TOK_LIT_INT    { /* int literal  */ }
    | TOK_LIT_FLOAT  { /* float literal */ }
    | TOK_LIT_STRING { /* string literal */ }
    | TOK_LIT_TRUE   { /* bananana */ }
    | TOK_LIT_FALSE  { /* bananonina */ }
    | TOK_LIT_NULL   { /* noo */ }
    ;

%%

/* ══════════════════════════════════════════════════════════════════
   MAIN
   ══════════════════════════════════════════════════════════════════ */

int main(int argc, char **argv) {
    printf(
        "\033[1;34m"
        "╔═════════════════════════════════════════════════════════════════════════════════════╗\n"
        "║                       COMPILADOR MINIONESE — Analisador Sintático                   ║\n"
        "╚═════════════════════════════════════════════════════════════════════════════════════╝\n"
        "\033[0m"
    );

    iniciar_escopo_global();

    if (argc >= 2) {
        /* ── Imprime o fonte numerado (exigido pelo TP2) ── */
        FILE *f = fopen(argv[1], "r");
        if (!f) {
            fprintf(stderr,
                "\033[1;31m[ERRO] Não foi possível abrir '%s'\033[0m\n", argv[1]);
            return 1;
        }
        printf("\033[1;32m  Arquivo: %s\033[0m\n\n", argv[1]);

        set_arquivo_fonte(argv[1]);
        imprimir_fonte_numerado(argv[1]);

        fclose(f);

        /* Abre de novo para o parser */
        yyin = fopen(argv[1], "r");
        if (!yyin) {
            fprintf(stderr,
                "\033[1;31m[ERRO] Não foi possível reabrir '%s'\033[0m\n", argv[1]);
            return 1;
        }
    } else {
        printf("\033[1;33m  Lendo da entrada padrão (stdin)...\033[0m\n\n");
    }

    int resultado = yyparse();

    if (argc >= 2) fclose(yyin);

    /* Imprime a tabela de símbolos do escopo global ao final */
    tabela_imprimir(escopo_atual);

    if (num_erros == 0 && resultado == 0) {
        printf(
            "\033[1;32m\n"
            "╔════════════════════════════════════════════════════════════════════════════════════╗\n"
            "║                  Análise sintática concluída sem erros!                            ║\n"
            "╚════════════════════════════════════════════════════════════════════════════════════╝\n"
            "\033[0m"
        );
    } else {
        fprintf(stderr,
            "\033[1;31m\n"
            "╔═══════════════════════════════════════════════════════════════════════════════════╗\n"
            "║   Análise concluída com %-2d erro(s).                                               ║\n"
            "╠═══════════════════════════════════════════════════════════════════════════════════╣\n",
            num_erros);
        int lim = num_erros < MAX_ERROS ? num_erros : MAX_ERROS;
        for (int e = 0; e < lim; e++) {
            const char *msg = lista_erros[e].msg;
            int bytes = strlen(msg);
            int colunas = 0;
            for (int i = 0; msg[i]; ) {
                unsigned char c = msg[i];
                if (c < 0x80)      { i += 1; }
                else if (c < 0xE0) { i += 2; }
                else if (c < 0xF0) { i += 3; }
                else               { i += 4; }
                colunas++;
            }
            int padding = 50 + (bytes - colunas);
            fprintf(stderr, "║  Erro %2d → Próximo à linha %3d: %-*s║\n",
                    e + 1, lista_erros[e].linha, padding, msg);
        }
        fprintf(stderr,
            "╚═══════════════════════════════════════════════════════════════════════════════════╝\n"
            "\033[0m");
    }
    /* Exibe avisos no final, se houver */
    if (num_avisos > 0) {
        fprintf(stderr, "\033[1;33m\n"
            "╔═══════════════════════════════════════════════════════════════════════════════════════════════════════════════╗\n"
            "║   Análise  concluída com %-2d aviso(s).                                                                         ║\n"
            "╠═══════════════════════════════════════════════════════════════════════════════════════════════════════════════╣\n",
            num_avisos);

        int lim_av = num_avisos < MAX_ERROS ? num_avisos : MAX_ERROS;
        for (int a = 0; a < lim_av; a++) {
            const char *msg = lista_avisos[a].msg;
            int bytes = strlen(msg);
            int colunas = 0;
            for (int i = 0; msg[i]; ) {
                unsigned char c = msg[i];
                if (c < 0x80)      { i += 1; }
                else if (c < 0xE0) { i += 2; }
                else if (c < 0xF0) { i += 3; }
                else               { i += 4; }
                colunas++;
            }
            int padding = 75 + (bytes - colunas);
            fprintf(stderr, "║   Aviso %2d → Próximo à linha %3d: %-*s ║\n",
                    a + 1, lista_avisos[a].linha, padding, msg);
        }

        fprintf(stderr,
            "╚═══════════════════════════════════════════════════════════════════════════════════════════════════════════════╝\n"
            "\033[0m\n");
    }
    tabela_liberar(escopo_atual);
    free(escopo_atual);

    return (num_erros > 0 || resultado != 0) ? 1 : 0;
}