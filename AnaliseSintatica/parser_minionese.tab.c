/* A Bison parser, made by GNU Bison 3.8.2.  */

/* Bison implementation for Yacc-like parsers in C

   Copyright (C) 1984, 1989-1990, 2000-2015, 2018-2021 Free Software Foundation,
   Inc.

   This program is free software: you can redistribute it and/or modify
   it under the terms of the GNU General Public License as published by
   the Free Software Foundation, either version 3 of the License, or
   (at your option) any later version.

   This program is distributed in the hope that it will be useful,
   but WITHOUT ANY WARRANTY; without even the implied warranty of
   MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the
   GNU General Public License for more details.

   You should have received a copy of the GNU General Public License
   along with this program.  If not, see <https://www.gnu.org/licenses/>.  */

/* As a special exception, you may create a larger work that contains
   part or all of the Bison parser skeleton and distribute that work
   under terms of your choice, so long as that work isn't itself a
   parser generator using the skeleton or a modified version thereof
   as a parser skeleton.  Alternatively, if you modify or redistribute
   the parser skeleton itself, you may (at your option) remove this
   special exception, which will cause the skeleton and the resulting
   Bison output files to be licensed under the GNU General Public
   License without this special exception.

   This special exception was added by the Free Software Foundation in
   version 2.2 of Bison.  */

/* C LALR(1) parser skeleton written by Richard Stallman, by
   simplifying the original so-called "semantic" parser.  */

/* DO NOT RELY ON FEATURES THAT ARE NOT DOCUMENTED in the manual,
   especially those whose name start with YY_ or yy_.  They are
   private implementation details that can be changed or removed.  */

/* All symbols defined below should begin with yy or YY, to avoid
   infringing on user name space.  This should be done even for local
   variables, as they might otherwise be expanded by user macros.
   There are some unavoidable exceptions within include files to
   define necessary library symbols; they are noted "INFRINGES ON
   USER NAME SPACE" below.  */

/* Identify Bison output, and Bison version.  */
#define YYBISON 30802

/* Bison version string.  */
#define YYBISON_VERSION "3.8.2"

/* Skeleton name.  */
#define YYSKELETON_NAME "yacc.c"

/* Pure parsers.  */
#define YYPURE 0

/* Push parsers.  */
#define YYPUSH 0

/* Pull parsers.  */
#define YYPULL 1




/* First part of user prologue.  */
#line 1 "AnaliseSintatica/parser_minionese.y"

/*
 * parser_minionese.y — Analisador Sintático + Semântico da Linguagem Minionese
 *
 * Análise semântica implementada:
 *  - Propagação de tipo E VALOR em todas as expressões
 *  - tabela_atribuir chamado para literais concretos em var_decl e const_decl
 *  - Verificação de compatibilidade de tipos em atribuições e inicializações
 *  - Verificação de tipo da condição em if/elif/while (deve ser moodi)
 *  - Registro de campos de struct (gelato) na tabela de símbolos
 *  - Registro de valores de enum (HanaDulSae) na tabela de símbolos
 *  - Registro de parâmetros vinculados à entrada da função no escopo pai
 *  - Verificação de aridade em chamadas de função
 *  - Verificação de tipo de retorno contra o tipo declarado da função
 *  - Aviso de variável declarada mas nunca usada (ao fechar cada escopo)
 *  - Aviso de variável usada sem ter sido inicializada
 *  - Verificação de tipo em atribuição a elemento de vetor
 *
 * ALTERADO — Constant folding e propagação de valor da tabela:
 *  - Regras aritméticas (expr OP expr) agora calculam o valor em tempo de
 *    compilação quando ambos os operandos têm tem_valor=1, preenchendo
 *    $$.v.ival / $$.v.dval e setando $$.tem_valor=1. Isso permite que
 *    atribuir o resultado na tabela de símbolos.
 *  - Regra unária (- e + expr) também faz folding quando o operando tem valor.
 *  - Regra variable : TOK_ID agora lê o valor atual da tabela de símbolos
 *    quando o símbolo está inicializado, propagando tem_valor=1. Isso estende
 *    o folding para expressões que envolvem variáveis já conhecidas (ex: x+1
 *    quando x foi declarado com literal).
 *
 * CORREÇÕES APLICADAS:
 *  - Bug 1: elem_list acumula ValSem → tabela_atribuir_elemento_vetor por índice
 *  - Bug 2: TOK_LIT_NULL seta tem_valor=1; var_decl usa $4.tem_valor como guarda
 *           (cobre "muack noo" sem falso "nao inicializado")
 *  - Bug 3: stmt TOK_ID masmas/minusminus lê e atualiza valor numérico na tabela
 *  - Bug 4: tipo_dominante com TIPO_INVALIDO retorna o tipo válido (não INVALIDO)
 *           para expressões como "pontos vector MAX" → resultado tipado corretamente
 *  - Bug 5: var_decl marcava inicializado=0 quando "muack <expr-não-literal>"
 *           (ex: "muack pontos vector MAX") porque tem_valor=0 para expressões
 *           compostas. Corrigido com o campo tem_assign em ValSem_s:
 *             · tem_assign=1  → houve cláusula "muack", independente do valor
 *             · tem_valor=1   → valor literal disponível para gravar na tabela
 *           var_init_opt seta tem_assign=1 sempre que há "muack EXPR".
 *           var_decl usa tem_assign para marcar inicializado=1 e
 *           tem_valor para decidir se chama atribuir_se_concreto.
 *
 *           ATENÇÃO: o campo tem_assign deve ser adicionado em valsem.h:
 *             typedef struct ValSem_s {
 *                 CategoriaSimbolo tipo;
 *                 int tem_valor;   // valor literal disponível
 *                 int tem_assign;  // houve cláusula "muack" (mesmo sem literal)
 *                 union { long long ival; double dval; char *sval; } v;
 *             } ValSem;
 *
 * CORREÇÃO DE COMPILAÇÃO:
 *  - struct ValSem_s movida para valsem.h (incluído antes do .tab.h)
 *    para que o campo "val" do %union não seja tipo incompleto quando
 *    o lexer incluir parser_minionese.tab.h.
 */

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdarg.h>

/*
 * ORDEM DE INCLUSÃO IMPORTANTE:
 *   1. tipo.h    — define CategoriaSimbolo (base de tudo)
 *   2. valsem.h  — define struct ValSem_s usando CategoriaSimbolo
 *   3. tabela.h  — define TabelaHash, Simbolo etc. (inclui tipo.h internamente)
 *   4. tokens.h  — pode incluir parser_minionese.tab.h (que usa struct ValSem_s)
 *
 * valsem.h DEVE vir antes de qualquer header que inclua .tab.h,
 * caso contrário o campo "val" do %union terá tipo incompleto.
 */
#include "TabelaDeSimbolos/tipo.h"
#include "codegen.h"
#include "valsem.h"
#include "TabelaDeSimbolos/tabela.h"
#include "tokens.h"
#include "Formatacao/formatacao.h"

extern int   yylex(void);
extern int   yylineno;
extern char *yytext;
extern FILE *yyin;

extern TabelaHash *escopo_atual;

static int num_erros  = 0;
static int num_avisos = 0;
static int num_erros_lexicos    = 0;
static int num_erros_sintaticos = 0;
static int num_erros_semanticos = 0;

/* ── Registro de erros / avisos para o resumo final ─────────────────── */
#define MAX_ERROS 64
typedef struct { int linha; char tipo[16]; char msg[256]; } EntradaErro;
static EntradaErro lista_erros [MAX_ERROS];

typedef struct { int linha; char msg[256]; } EntradaAviso;
static EntradaAviso lista_avisos[MAX_ERROS];

/* ── Funções de relatório ────────────────────────────────────────────── */

void yyerror(const char *msg) {
    if (num_erros < MAX_ERROS) {
        lista_erros[num_erros].linha = yylineno;
        snprintf(lista_erros[num_erros].tipo, 16, "[Sintatico]");
        snprintf(lista_erros[num_erros].msg, 256, "%s", msg);
    }
    num_erros++;
    num_erros_sintaticos++;
}

void registrar_erro_lexico(int linha, const char *msg) {
    if (num_erros < MAX_ERROS) {
        snprintf(lista_erros[num_erros].tipo, 16, "[Lexico]");
        snprintf(lista_erros[num_erros].msg, 256, "%s", msg);
        lista_erros[num_erros].linha = linha;
    }
    num_erros++;
    num_erros_lexicos++;
}
static void registrar_erro(int linha, const char *fmt, ...) {
    va_list ap;
    va_start(ap, fmt);
    if (num_erros < MAX_ERROS) {
        lista_erros[num_erros].linha = linha;
        snprintf(lista_erros[num_erros].tipo, 16, "[Semantico]");
        vsnprintf(lista_erros[num_erros].msg, 256, fmt, ap);
    }
    va_end(ap);
    num_erros++;
    num_erros_semanticos++;
}

void registrar_aviso(int linha, const char *fmt, ...) {
    va_list ap;
    va_start(ap, fmt);
    if (num_avisos < MAX_ERROS) {
        lista_avisos[num_avisos].linha = linha;
        vsnprintf(lista_avisos[num_avisos].msg, 256, fmt, ap);
    }
    va_end(ap);
    num_avisos++;
}

/* ── Controle de blocos e loops ─────────────────────────────────────── */

static int loop_depth = 0;
static CategoriaSimbolo tipo_cond_atual = TIPO_INVALIDO;
static int block_stmt_count[64];
static int block_stmt_depth = -1;
static char label_else_atual[LUGAR_MAX] = "";
static char label_fim_if_atual[LUGAR_MAX] = "";
static char label_while_inicio[LUGAR_MAX] = "";
static char label_while_fim[LUGAR_MAX] = "";
static char label_for_inicio[LUGAR_MAX] = "";
static char label_for_fim[LUGAR_MAX] = "";

static void push_stmt_block(void) {
    if (block_stmt_depth < 63)
        block_stmt_count[++block_stmt_depth] = 0;
}

static int pop_stmt_block(void) {
    if (block_stmt_depth >= 0)
        return block_stmt_count[block_stmt_depth--];
    return 0;
}

static void record_stmt(void) {
    if (block_stmt_depth >= 0)
        block_stmt_count[block_stmt_depth]++;
}

/* ── Estado de contexto de declarações ──────────────────────────────── */

static char *func_corrente   = NULL;
static char *enum_corrente   = NULL;
static int   enum_idx        = 0;
static char *struct_corrente = NULL;  /* rastreia o nome da struct sendo usada */

/* Mapa que associa variáveis a structs: var_name -> struct_name */
#define MAX_VAR_STRUCT_MAP 256
typedef struct {
    char var_name[128];
    char struct_name[128];
} VarStructMap;
static VarStructMap var_struct_map[MAX_VAR_STRUCT_MAP];
static int var_struct_count = 0;

/* Helper: registra que uma variável é de uma determinada struct */
static void registrar_var_struct(const char *var_name, const char *struct_name) {
    if (var_struct_count < MAX_VAR_STRUCT_MAP && struct_name) {
        strncpy(var_struct_map[var_struct_count].var_name, var_name, 127);
        var_struct_map[var_struct_count].var_name[127] = '\0';
        strncpy(var_struct_map[var_struct_count].struct_name, struct_name, 127);
        var_struct_map[var_struct_count].struct_name[127] = '\0';
        var_struct_count++;
    }
}

/* Helper: obtém o nome da struct para uma variável */
static const char *obter_struct_de_var(const char *var_name) {
    for (int i = 0; i < var_struct_count; i++) {
        if (strcmp(var_struct_map[i].var_name, var_name) == 0) {
            return var_struct_map[i].struct_name;
        }
    }
    return NULL;
}

#define MAX_CAMPOS_STRUCT 64
typedef struct {
    char             nome[128];
    CategoriaSimbolo tipo;
    int              linha;
} CampoTemp;
static CampoTemp campos_temp[MAX_CAMPOS_STRUCT];
static int       n_campos_temp = 0;

static int num_args_atual = 0;
static char *func_chamada_atual = NULL;
/*
 * Bug 1 — buffer para inicialização de vetores (elem_list).
 * Acumula os ValSem dos elementos entre | e | e aplica via
 * tabela_atribuir_elemento_vetor ao fechar a regra array_decl.
 */
#define MAX_ELEM_INIT 256
static ValSem elems_init[MAX_ELEM_INIT];
static int    n_elems_init = 0;

/*
 * ValSem / struct ValSem_s agora definidos em valsem.h (incluído acima).
 * O typedef "ValSem" fica disponível aqui via esse header.
 */

/* ── Helper: chama tabela_atribuir apenas quando o valor é concreto ─── */
static void atribuir_se_concreto(const char *nome,
                                  CategoriaSimbolo tipo_decl,
                                  ValSem vs) {
    if (!vs.tem_valor) return;
    /* noo (tipo INVALIDO, nulo=1): sem valor concreto a armazenar */
    if (tipo_decl == TIPO_INVALIDO) return;

    switch (tipo_decl) {
        case TIPO_STUART: {
            int v = (int)vs.v.ival;
            tabela_atribuir(escopo_atual, nome, &v);
            break;
        }
        case TIPO_KEVIN: {
            long long v = vs.v.ival;
            tabela_atribuir(escopo_atual, nome, &v);
            break;
        }
        case TIPO_BOB: {
            short v = (short)vs.v.ival;
            tabela_atribuir(escopo_atual, nome, &v);
            break;
        }
        case TIPO_WII: {
            float v = (float)vs.v.dval;
            tabela_atribuir(escopo_atual, nome, &v);
            break;
        }
        case TIPO_WIIII: {
            double v = vs.v.dval;
            tabela_atribuir(escopo_atual, nome, &v);
            break;
        }
        case TIPO_MOODI: {
            char v = (char)vs.v.ival;
            tabela_atribuir(escopo_atual, nome, &v);
            break;
        }
        case TIPO_BLABLABLA:
            tabela_atribuir(escopo_atual, nome, vs.v.sval);
            break;
        default:
            break;
    }
}

/*
 * Bug 3 — helper para incrementar/decrementar variável numérica na tabela.
 * Lê o ponteiro de valor do símbolo e ajusta in-place.
 * delta = +1 para masmas, -1 para minusminus.
 */
static void aplicar_inc_dec(const char *nome, int delta, int linha) {
    Simbolo *v = tabela_buscar_hierarquica(escopo_atual, nome);
    if (!v) {
        return; /* erro já reportado pelo caller */
    }
    if (!v->inicializado || !v->dados.valor) {
        registrar_aviso(linha,
            "'%s' %s antes de ser inicializada",
            nome, delta > 0 ? "incrementada" : "decrementada");
        return;
    }
    switch (v->categoria) {
        case TIPO_STUART: { int       *p = (int*)v->dados.valor;       if (p) *p += delta; break; }
        case TIPO_KEVIN:  { long long *p = (long long*)v->dados.valor; if (p) *p += delta; break; }
        case TIPO_BOB:    { short     *p = (short*)v->dados.valor;     if (p) *p += delta; break; }
        case TIPO_WII:    { float     *p = (float*)v->dados.valor;     if (p) *p += (float)delta; break; }
        case TIPO_WIIII:  { double    *p = (double*)v->dados.valor;    if (p) *p += (double)delta; break; }
        default:
            registrar_aviso(linha,
                "%s em variável não numérica ('%s')",
                delta > 0 ? "incremento (masmas)" : "decremento (minusminus)",
                enum_para_tipo(v->categoria));
            break;
    }
    v->usado = 1;
}

/* ── Helpers semânticos ──────────────────────────────────────────────── */

/* Retorna a "altura" do tipo na hierarquia de promoção numérica.
 * Tipos maiores aceitam tipos menores (promoção implícita),
 * mas tipos menores NÃO aceitam tipos maiores (sem truncamento implícito).
 * Hierarquia: bob(0) < stuart(1) < kevin(2) < wii(3) < wiiii(4)
 * Tipos não-numéricos retornam -1.
 */
static int nivel_numerico(CategoriaSimbolo t) {
    switch (t) {
        case TIPO_BOB:    return 0;
        case TIPO_STUART: return 1;
        case TIPO_KEVIN:  return 2;
        case TIPO_WII:    return 3;
        case TIPO_WIIII:  return 4;
        default:          return -1;
    }
}

static int tipos_compativeis(CategoriaSimbolo dest, CategoriaSimbolo src) {
    if (src == TIPO_INVALIDO) return 1;  /* src desconhecido: não gera erro */
    if (dest == src)          return 1;  /* mesmo tipo: sempre ok */

    int nd = nivel_numerico(dest);
    int ns = nivel_numerico(src);

    /* Ambos numéricos: só aceita se src cabe em dest (promoção, não truncamento) */
    if (nd >= 0 && ns >= 0) return ns <= nd;

    return 0;  /* tipos de categorias diferentes: incompatível */
}

/*
 * Bug 4 — tipo_dominante corrigido:
 * Quando um dos operandos é TIPO_INVALIDO (variável de tipo não resolvido
 * ou expressão de runtime), retorna o tipo do outro operando em vez de
 * propagar TIPO_INVALIDO pela cadeia toda.
 * Isso permite que "pontos vector MAX" resulte em TIPO_MOODI (correto)
 * em vez de TIPO_INVALIDO.
 */
static CategoriaSimbolo tipo_dominante(CategoriaSimbolo a, CategoriaSimbolo b) {
    /* Bug 4: propaga o tipo válido se apenas um lado é inválido */
    if (a == TIPO_INVALIDO) return b;
    if (b == TIPO_INVALIDO) return a;

    if (a == TIPO_WIIII || b == TIPO_WIIII) return TIPO_WIIII;
    if (a == TIPO_WII   || b == TIPO_WII)   return TIPO_WII;
    if (a == TIPO_KEVIN || b == TIPO_KEVIN)  return TIPO_KEVIN;
    if (a == TIPO_STUART|| b == TIPO_STUART) return TIPO_STUART;
    if (a == TIPO_BOB   || b == TIPO_BOB)    return TIPO_BOB;
    return a;
}

static void verificar_condicao(CategoriaSimbolo t, int linha) {
    if (t == TIPO_INVALIDO) return;
    if (t != TIPO_MOODI) {
        registrar_erro(linha,
            "condição é do tipo '%s'; esperado 'moodi' (booleano)",
            enum_para_tipo(t));
    }
}

static void verificar_nao_usadas(TabelaHash *t) {
    for (int i = 0; i < TAM_HASH; i++) {
        for (Simbolo *s = t->entradas[i]; s; s = s->proximo) {
            if (s->usado == 0
                && s->categoria != TIPO_FUNCAO
                && s->categoria != TIPO_ENUM
                && s->categoria != TIPO_GELATO
                && s->categoria != TIPO_TYPEDEF) {
                registrar_aviso(s->linha,
                    "'%s' declarada mas nunca usada", s->nome);
            }
        }
    }
}

static void fechar_escopo(void) {
    verificar_nao_usadas(escopo_atual);
    finalizar_escopo();
}


#line 472 "AnaliseSintatica/parser_minionese.tab.c"

# ifndef YY_CAST
#  ifdef __cplusplus
#   define YY_CAST(Type, Val) static_cast<Type> (Val)
#   define YY_REINTERPRET_CAST(Type, Val) reinterpret_cast<Type> (Val)
#  else
#   define YY_CAST(Type, Val) ((Type) (Val))
#   define YY_REINTERPRET_CAST(Type, Val) ((Type) (Val))
#  endif
# endif
# ifndef YY_NULLPTR
#  if defined __cplusplus
#   if 201103L <= __cplusplus
#    define YY_NULLPTR nullptr
#   else
#    define YY_NULLPTR 0
#   endif
#  else
#   define YY_NULLPTR ((void*)0)
#  endif
# endif

#include "parser_minionese.tab.h"
/* Symbol kind.  */
enum yysymbol_kind_t
{
  YYSYMBOL_YYEMPTY = -2,
  YYSYMBOL_YYEOF = 0,                      /* "end of file"  */
  YYSYMBOL_YYerror = 1,                    /* error  */
  YYSYMBOL_YYUNDEF = 2,                    /* "invalid token"  */
  YYSYMBOL_TOK_ID = 3,                     /* TOK_ID  */
  YYSYMBOL_TOK_LIT_INT = 4,                /* TOK_LIT_INT  */
  YYSYMBOL_TOK_LIT_FLOAT = 5,              /* TOK_LIT_FLOAT  */
  YYSYMBOL_TOK_LIT_STRING = 6,             /* TOK_LIT_STRING  */
  YYSYMBOL_TOK_LIT_TRUE = 7,               /* TOK_LIT_TRUE  */
  YYSYMBOL_TOK_LIT_FALSE = 8,              /* TOK_LIT_FALSE  */
  YYSYMBOL_TOK_LIT_NULL = 9,               /* TOK_LIT_NULL  */
  YYSYMBOL_TOK_TYPE_INT = 10,              /* TOK_TYPE_INT  */
  YYSYMBOL_TOK_TYPE_LONG = 11,             /* TOK_TYPE_LONG  */
  YYSYMBOL_TOK_TYPE_SHORT = 12,            /* TOK_TYPE_SHORT  */
  YYSYMBOL_TOK_TYPE_FLOAT = 13,            /* TOK_TYPE_FLOAT  */
  YYSYMBOL_TOK_TYPE_DOUBLE = 14,           /* TOK_TYPE_DOUBLE  */
  YYSYMBOL_TOK_TYPE_BOOL = 15,             /* TOK_TYPE_BOOL  */
  YYSYMBOL_TOK_TYPE_STRING = 16,           /* TOK_TYPE_STRING  */
  YYSYMBOL_TOK_KW_DECL = 17,               /* TOK_KW_DECL  */
  YYSYMBOL_TOK_KW_CONST = 18,              /* TOK_KW_CONST  */
  YYSYMBOL_TOK_KW_ARRAY = 19,              /* TOK_KW_ARRAY  */
  YYSYMBOL_TOK_KW_TYPEDEF = 20,            /* TOK_KW_TYPEDEF  */
  YYSYMBOL_TOK_KW_STRUCT = 21,             /* TOK_KW_STRUCT  */
  YYSYMBOL_TOK_KW_ENUM = 22,               /* TOK_KW_ENUM  */
  YYSYMBOL_TOK_KW_ASSIGN = 23,             /* TOK_KW_ASSIGN  */
  YYSYMBOL_TOK_KW_MAIN = 24,               /* TOK_KW_MAIN  */
  YYSYMBOL_TOK_KW_BREAK = 25,              /* TOK_KW_BREAK  */
  YYSYMBOL_TOK_KW_FUNC_DECL = 26,          /* TOK_KW_FUNC_DECL  */
  YYSYMBOL_TOK_KW_PARAM = 27,              /* TOK_KW_PARAM  */
  YYSYMBOL_TOK_KW_RETURN = 28,             /* TOK_KW_RETURN  */
  YYSYMBOL_TOK_KW_CALL = 29,               /* TOK_KW_CALL  */
  YYSYMBOL_TOK_KW_IF = 30,                 /* TOK_KW_IF  */
  YYSYMBOL_TOK_KW_ELIF = 31,               /* TOK_KW_ELIF  */
  YYSYMBOL_TOK_KW_ELSE = 32,               /* TOK_KW_ELSE  */
  YYSYMBOL_TOK_KW_WHILE = 33,              /* TOK_KW_WHILE  */
  YYSYMBOL_TOK_KW_FOR = 34,                /* TOK_KW_FOR  */
  YYSYMBOL_TOK_KW_FOREACH = 35,            /* TOK_KW_FOREACH  */
  YYSYMBOL_TOK_OP_ADD = 36,                /* TOK_OP_ADD  */
  YYSYMBOL_TOK_OP_SUB = 37,                /* TOK_OP_SUB  */
  YYSYMBOL_TOK_OP_MUL = 38,                /* TOK_OP_MUL  */
  YYSYMBOL_TOK_OP_DIV = 39,                /* TOK_OP_DIV  */
  YYSYMBOL_TOK_OP_POW = 40,                /* TOK_OP_POW  */
  YYSYMBOL_TOK_OP_MOD = 41,                /* TOK_OP_MOD  */
  YYSYMBOL_TOK_OP_AND = 42,                /* TOK_OP_AND  */
  YYSYMBOL_TOK_OP_OR = 43,                 /* TOK_OP_OR  */
  YYSYMBOL_TOK_OP_NOT = 44,                /* TOK_OP_NOT  */
  YYSYMBOL_TOK_OP_GT = 45,                 /* TOK_OP_GT  */
  YYSYMBOL_TOK_OP_LT = 46,                 /* TOK_OP_LT  */
  YYSYMBOL_TOK_OP_EQ = 47,                 /* TOK_OP_EQ  */
  YYSYMBOL_TOK_OP_NEQ = 48,                /* TOK_OP_NEQ  */
  YYSYMBOL_TOK_OP_GTE = 49,                /* TOK_OP_GTE  */
  YYSYMBOL_TOK_OP_LTE = 50,                /* TOK_OP_LTE  */
  YYSYMBOL_TOK_OP_IN = 51,                 /* TOK_OP_IN  */
  YYSYMBOL_TOK_OP_INC = 52,                /* TOK_OP_INC  */
  YYSYMBOL_TOK_OP_DEC = 53,                /* TOK_OP_DEC  */
  YYSYMBOL_TOK_BLOCK_OPEN = 54,            /* TOK_BLOCK_OPEN  */
  YYSYMBOL_TOK_BLOCK_CLOSE = 55,           /* TOK_BLOCK_CLOSE  */
  YYSYMBOL_TOK_STMT_END = 56,              /* TOK_STMT_END  */
  YYSYMBOL_TOK_SEP = 57,                   /* TOK_SEP  */
  YYSYMBOL_TOK_PAREN_OPEN = 58,            /* TOK_PAREN_OPEN  */
  YYSYMBOL_TOK_PAREN_CLOSE = 59,           /* TOK_PAREN_CLOSE  */
  YYSYMBOL_TOK_PIPE = 60,                  /* TOK_PIPE  */
  YYSYMBOL_TOK_BRACKET_OPEN = 61,          /* TOK_BRACKET_OPEN  */
  YYSYMBOL_TOK_BRACKET_CLOSE = 62,         /* TOK_BRACKET_CLOSE  */
  YYSYMBOL_TOK_DOT = 63,                   /* TOK_DOT  */
  YYSYMBOL_UMINUS = 64,                    /* UMINUS  */
  YYSYMBOL_UPLUS = 65,                     /* UPLUS  */
  YYSYMBOL_YYACCEPT = 66,                  /* $accept  */
  YYSYMBOL_programa = 67,                  /* programa  */
  YYSYMBOL_top_list = 68,                  /* top_list  */
  YYSYMBOL_top_item = 69,                  /* top_item  */
  YYSYMBOL_decl_stmt = 70,                 /* decl_stmt  */
  YYSYMBOL_var_decl = 71,                  /* var_decl  */
  YYSYMBOL_var_init_opt = 72,              /* var_init_opt  */
  YYSYMBOL_const_decl = 73,                /* const_decl  */
  YYSYMBOL_array_decl = 74,                /* array_decl  */
  YYSYMBOL_75_1 = 75,                      /* $@1  */
  YYSYMBOL_elem_list = 76,                 /* elem_list  */
  YYSYMBOL_struct_decl = 77,               /* struct_decl  */
  YYSYMBOL_78_2 = 78,                      /* $@2  */
  YYSYMBOL_struct_fields = 79,             /* struct_fields  */
  YYSYMBOL_struct_field = 80,              /* struct_field  */
  YYSYMBOL_enum_decl = 81,                 /* enum_decl  */
  YYSYMBOL_82_3 = 82,                      /* $@3  */
  YYSYMBOL_enum_fields = 83,               /* enum_fields  */
  YYSYMBOL_enum_field = 84,                /* enum_field  */
  YYSYMBOL_typedef_decl = 85,              /* typedef_decl  */
  YYSYMBOL_primitive_type = 86,            /* primitive_type  */
  YYSYMBOL_type = 87,                      /* type  */
  YYSYMBOL_func_decl = 88,                 /* func_decl  */
  YYSYMBOL_89_4 = 89,                      /* $@4  */
  YYSYMBOL_return_opt = 90,                /* return_opt  */
  YYSYMBOL_params = 91,                    /* params  */
  YYSYMBOL_param_list = 92,                /* param_list  */
  YYSYMBOL_param = 93,                     /* param  */
  YYSYMBOL_func_call_expr = 94,            /* func_call_expr  */
  YYSYMBOL_95_5 = 95,                      /* $@5  */
  YYSYMBOL_args = 96,                      /* args  */
  YYSYMBOL_arg_list = 97,                  /* arg_list  */
  YYSYMBOL_arg = 98,                       /* arg  */
  YYSYMBOL_main_decl = 99,                 /* main_decl  */
  YYSYMBOL_100_6 = 100,                    /* $@6  */
  YYSYMBOL_stmts = 101,                    /* stmts  */
  YYSYMBOL_stmt = 102,                     /* stmt  */
  YYSYMBOL_break_stmt = 103,               /* break_stmt  */
  YYSYMBOL_assign_stmt = 104,              /* assign_stmt  */
  YYSYMBOL_if_head = 105,                  /* if_head  */
  YYSYMBOL_if_stmt = 106,                  /* if_stmt  */
  YYSYMBOL_if_body = 107,                  /* if_body  */
  YYSYMBOL_108_7 = 108,                    /* $@7  */
  YYSYMBOL_elif_list = 109,                /* elif_list  */
  YYSYMBOL_elif_block = 110,               /* elif_block  */
  YYSYMBOL_111_8 = 111,                    /* $@8  */
  YYSYMBOL_else_block = 112,               /* else_block  */
  YYSYMBOL_113_9 = 113,                    /* $@9  */
  YYSYMBOL_while_stmt = 114,               /* while_stmt  */
  YYSYMBOL_115_10 = 115,                   /* $@10  */
  YYSYMBOL_116_11 = 116,                   /* $@11  */
  YYSYMBOL_for_stmt = 117,                 /* for_stmt  */
  YYSYMBOL_118_12 = 118,                   /* $@12  */
  YYSYMBOL_range_sep = 119,                /* range_sep  */
  YYSYMBOL_foreach_stmt = 120,             /* foreach_stmt  */
  YYSYMBOL_121_13 = 121,                   /* $@13  */
  YYSYMBOL_expr = 122,                     /* expr  */
  YYSYMBOL_variable = 123,                 /* variable  */
  YYSYMBOL_literal = 124                   /* literal  */
};
typedef enum yysymbol_kind_t yysymbol_kind_t;




#ifdef short
# undef short
#endif

/* On compilers that do not define __PTRDIFF_MAX__ etc., make sure
   <limits.h> and (if available) <stdint.h> are included
   so that the code can choose integer types of a good width.  */

#ifndef __PTRDIFF_MAX__
# include <limits.h> /* INFRINGES ON USER NAME SPACE */
# if defined __STDC_VERSION__ && 199901 <= __STDC_VERSION__
#  include <stdint.h> /* INFRINGES ON USER NAME SPACE */
#  define YY_STDINT_H
# endif
#endif

/* Narrow types that promote to a signed type and that can represent a
   signed or unsigned integer of at least N bits.  In tables they can
   save space and decrease cache pressure.  Promoting to a signed type
   helps avoid bugs in integer arithmetic.  */

#ifdef __INT_LEAST8_MAX__
typedef __INT_LEAST8_TYPE__ yytype_int8;
#elif defined YY_STDINT_H
typedef int_least8_t yytype_int8;
#else
typedef signed char yytype_int8;
#endif

#ifdef __INT_LEAST16_MAX__
typedef __INT_LEAST16_TYPE__ yytype_int16;
#elif defined YY_STDINT_H
typedef int_least16_t yytype_int16;
#else
typedef short yytype_int16;
#endif

/* Work around bug in HP-UX 11.23, which defines these macros
   incorrectly for preprocessor constants.  This workaround can likely
   be removed in 2023, as HPE has promised support for HP-UX 11.23
   (aka HP-UX 11i v2) only through the end of 2022; see Table 2 of
   <https://h20195.www2.hpe.com/V2/getpdf.aspx/4AA4-7673ENW.pdf>.  */
#ifdef __hpux
# undef UINT_LEAST8_MAX
# undef UINT_LEAST16_MAX
# define UINT_LEAST8_MAX 255
# define UINT_LEAST16_MAX 65535
#endif

#if defined __UINT_LEAST8_MAX__ && __UINT_LEAST8_MAX__ <= __INT_MAX__
typedef __UINT_LEAST8_TYPE__ yytype_uint8;
#elif (!defined __UINT_LEAST8_MAX__ && defined YY_STDINT_H \
       && UINT_LEAST8_MAX <= INT_MAX)
typedef uint_least8_t yytype_uint8;
#elif !defined __UINT_LEAST8_MAX__ && UCHAR_MAX <= INT_MAX
typedef unsigned char yytype_uint8;
#else
typedef short yytype_uint8;
#endif

#if defined __UINT_LEAST16_MAX__ && __UINT_LEAST16_MAX__ <= __INT_MAX__
typedef __UINT_LEAST16_TYPE__ yytype_uint16;
#elif (!defined __UINT_LEAST16_MAX__ && defined YY_STDINT_H \
       && UINT_LEAST16_MAX <= INT_MAX)
typedef uint_least16_t yytype_uint16;
#elif !defined __UINT_LEAST16_MAX__ && USHRT_MAX <= INT_MAX
typedef unsigned short yytype_uint16;
#else
typedef int yytype_uint16;
#endif

#ifndef YYPTRDIFF_T
# if defined __PTRDIFF_TYPE__ && defined __PTRDIFF_MAX__
#  define YYPTRDIFF_T __PTRDIFF_TYPE__
#  define YYPTRDIFF_MAXIMUM __PTRDIFF_MAX__
# elif defined PTRDIFF_MAX
#  ifndef ptrdiff_t
#   include <stddef.h> /* INFRINGES ON USER NAME SPACE */
#  endif
#  define YYPTRDIFF_T ptrdiff_t
#  define YYPTRDIFF_MAXIMUM PTRDIFF_MAX
# else
#  define YYPTRDIFF_T long
#  define YYPTRDIFF_MAXIMUM LONG_MAX
# endif
#endif

#ifndef YYSIZE_T
# ifdef __SIZE_TYPE__
#  define YYSIZE_T __SIZE_TYPE__
# elif defined size_t
#  define YYSIZE_T size_t
# elif defined __STDC_VERSION__ && 199901 <= __STDC_VERSION__
#  include <stddef.h> /* INFRINGES ON USER NAME SPACE */
#  define YYSIZE_T size_t
# else
#  define YYSIZE_T unsigned
# endif
#endif

#define YYSIZE_MAXIMUM                                  \
  YY_CAST (YYPTRDIFF_T,                                 \
           (YYPTRDIFF_MAXIMUM < YY_CAST (YYSIZE_T, -1)  \
            ? YYPTRDIFF_MAXIMUM                         \
            : YY_CAST (YYSIZE_T, -1)))

#define YYSIZEOF(X) YY_CAST (YYPTRDIFF_T, sizeof (X))


/* Stored state numbers (used for stacks). */
typedef yytype_int16 yy_state_t;

/* State numbers in computations.  */
typedef int yy_state_fast_t;

#ifndef YY_
# if defined YYENABLE_NLS && YYENABLE_NLS
#  if ENABLE_NLS
#   include <libintl.h> /* INFRINGES ON USER NAME SPACE */
#   define YY_(Msgid) dgettext ("bison-runtime", Msgid)
#  endif
# endif
# ifndef YY_
#  define YY_(Msgid) Msgid
# endif
#endif


#ifndef YY_ATTRIBUTE_PURE
# if defined __GNUC__ && 2 < __GNUC__ + (96 <= __GNUC_MINOR__)
#  define YY_ATTRIBUTE_PURE __attribute__ ((__pure__))
# else
#  define YY_ATTRIBUTE_PURE
# endif
#endif

#ifndef YY_ATTRIBUTE_UNUSED
# if defined __GNUC__ && 2 < __GNUC__ + (7 <= __GNUC_MINOR__)
#  define YY_ATTRIBUTE_UNUSED __attribute__ ((__unused__))
# else
#  define YY_ATTRIBUTE_UNUSED
# endif
#endif

/* Suppress unused-variable warnings by "using" E.  */
#if ! defined lint || defined __GNUC__
# define YY_USE(E) ((void) (E))
#else
# define YY_USE(E) /* empty */
#endif

/* Suppress an incorrect diagnostic about yylval being uninitialized.  */
#if defined __GNUC__ && ! defined __ICC && 406 <= __GNUC__ * 100 + __GNUC_MINOR__
# if __GNUC__ * 100 + __GNUC_MINOR__ < 407
#  define YY_IGNORE_MAYBE_UNINITIALIZED_BEGIN                           \
    _Pragma ("GCC diagnostic push")                                     \
    _Pragma ("GCC diagnostic ignored \"-Wuninitialized\"")
# else
#  define YY_IGNORE_MAYBE_UNINITIALIZED_BEGIN                           \
    _Pragma ("GCC diagnostic push")                                     \
    _Pragma ("GCC diagnostic ignored \"-Wuninitialized\"")              \
    _Pragma ("GCC diagnostic ignored \"-Wmaybe-uninitialized\"")
# endif
# define YY_IGNORE_MAYBE_UNINITIALIZED_END      \
    _Pragma ("GCC diagnostic pop")
#else
# define YY_INITIAL_VALUE(Value) Value
#endif
#ifndef YY_IGNORE_MAYBE_UNINITIALIZED_BEGIN
# define YY_IGNORE_MAYBE_UNINITIALIZED_BEGIN
# define YY_IGNORE_MAYBE_UNINITIALIZED_END
#endif
#ifndef YY_INITIAL_VALUE
# define YY_INITIAL_VALUE(Value) /* Nothing. */
#endif

#if defined __cplusplus && defined __GNUC__ && ! defined __ICC && 6 <= __GNUC__
# define YY_IGNORE_USELESS_CAST_BEGIN                          \
    _Pragma ("GCC diagnostic push")                            \
    _Pragma ("GCC diagnostic ignored \"-Wuseless-cast\"")
# define YY_IGNORE_USELESS_CAST_END            \
    _Pragma ("GCC diagnostic pop")
#endif
#ifndef YY_IGNORE_USELESS_CAST_BEGIN
# define YY_IGNORE_USELESS_CAST_BEGIN
# define YY_IGNORE_USELESS_CAST_END
#endif


#define YY_ASSERT(E) ((void) (0 && (E)))

#if !defined yyoverflow

/* The parser invokes alloca or malloc; define the necessary symbols.  */

# ifdef YYSTACK_USE_ALLOCA
#  if YYSTACK_USE_ALLOCA
#   ifdef __GNUC__
#    define YYSTACK_ALLOC __builtin_alloca
#   elif defined __BUILTIN_VA_ARG_INCR
#    include <alloca.h> /* INFRINGES ON USER NAME SPACE */
#   elif defined _AIX
#    define YYSTACK_ALLOC __alloca
#   elif defined _MSC_VER
#    include <malloc.h> /* INFRINGES ON USER NAME SPACE */
#    define alloca _alloca
#   else
#    define YYSTACK_ALLOC alloca
#    if ! defined _ALLOCA_H && ! defined EXIT_SUCCESS
#     include <stdlib.h> /* INFRINGES ON USER NAME SPACE */
      /* Use EXIT_SUCCESS as a witness for stdlib.h.  */
#     ifndef EXIT_SUCCESS
#      define EXIT_SUCCESS 0
#     endif
#    endif
#   endif
#  endif
# endif

# ifdef YYSTACK_ALLOC
   /* Pacify GCC's 'empty if-body' warning.  */
#  define YYSTACK_FREE(Ptr) do { /* empty */; } while (0)
#  ifndef YYSTACK_ALLOC_MAXIMUM
    /* The OS might guarantee only one guard page at the bottom of the stack,
       and a page size can be as small as 4096 bytes.  So we cannot safely
       invoke alloca (N) if N exceeds 4096.  Use a slightly smaller number
       to allow for a few compiler-allocated temporary stack slots.  */
#   define YYSTACK_ALLOC_MAXIMUM 4032 /* reasonable circa 2006 */
#  endif
# else
#  define YYSTACK_ALLOC YYMALLOC
#  define YYSTACK_FREE YYFREE
#  ifndef YYSTACK_ALLOC_MAXIMUM
#   define YYSTACK_ALLOC_MAXIMUM YYSIZE_MAXIMUM
#  endif
#  if (defined __cplusplus && ! defined EXIT_SUCCESS \
       && ! ((defined YYMALLOC || defined malloc) \
             && (defined YYFREE || defined free)))
#   include <stdlib.h> /* INFRINGES ON USER NAME SPACE */
#   ifndef EXIT_SUCCESS
#    define EXIT_SUCCESS 0
#   endif
#  endif
#  ifndef YYMALLOC
#   define YYMALLOC malloc
#   if ! defined malloc && ! defined EXIT_SUCCESS
void *malloc (YYSIZE_T); /* INFRINGES ON USER NAME SPACE */
#   endif
#  endif
#  ifndef YYFREE
#   define YYFREE free
#   if ! defined free && ! defined EXIT_SUCCESS
void free (void *); /* INFRINGES ON USER NAME SPACE */
#   endif
#  endif
# endif
#endif /* !defined yyoverflow */

#if (! defined yyoverflow \
     && (! defined __cplusplus \
         || (defined YYSTYPE_IS_TRIVIAL && YYSTYPE_IS_TRIVIAL)))

/* A type that is properly aligned for any stack member.  */
union yyalloc
{
  yy_state_t yyss_alloc;
  YYSTYPE yyvs_alloc;
};

/* The size of the maximum gap between one aligned stack and the next.  */
# define YYSTACK_GAP_MAXIMUM (YYSIZEOF (union yyalloc) - 1)

/* The size of an array large to enough to hold all stacks, each with
   N elements.  */
# define YYSTACK_BYTES(N) \
     ((N) * (YYSIZEOF (yy_state_t) + YYSIZEOF (YYSTYPE)) \
      + YYSTACK_GAP_MAXIMUM)

# define YYCOPY_NEEDED 1

/* Relocate STACK from its old location to the new one.  The
   local variables YYSIZE and YYSTACKSIZE give the old and new number of
   elements in the stack, and YYPTR gives the new location of the
   stack.  Advance YYPTR to a properly aligned location for the next
   stack.  */
# define YYSTACK_RELOCATE(Stack_alloc, Stack)                           \
    do                                                                  \
      {                                                                 \
        YYPTRDIFF_T yynewbytes;                                         \
        YYCOPY (&yyptr->Stack_alloc, Stack, yysize);                    \
        Stack = &yyptr->Stack_alloc;                                    \
        yynewbytes = yystacksize * YYSIZEOF (*Stack) + YYSTACK_GAP_MAXIMUM; \
        yyptr += yynewbytes / YYSIZEOF (*yyptr);                        \
      }                                                                 \
    while (0)

#endif

#if defined YYCOPY_NEEDED && YYCOPY_NEEDED
/* Copy COUNT objects from SRC to DST.  The source and destination do
   not overlap.  */
# ifndef YYCOPY
#  if defined __GNUC__ && 1 < __GNUC__
#   define YYCOPY(Dst, Src, Count) \
      __builtin_memcpy (Dst, Src, YY_CAST (YYSIZE_T, (Count)) * sizeof (*(Src)))
#  else
#   define YYCOPY(Dst, Src, Count)              \
      do                                        \
        {                                       \
          YYPTRDIFF_T yyi;                      \
          for (yyi = 0; yyi < (Count); yyi++)   \
            (Dst)[yyi] = (Src)[yyi];            \
        }                                       \
      while (0)
#  endif
# endif
#endif /* !YYCOPY_NEEDED */

/* YYFINAL -- State number of the termination state.  */
#define YYFINAL  42
/* YYLAST -- Last index in YYTABLE.  */
#define YYLAST   764

/* YYNTOKENS -- Number of terminals.  */
#define YYNTOKENS  66
/* YYNNTS -- Number of nonterminals.  */
#define YYNNTS  59
/* YYNRULES -- Number of rules.  */
#define YYNRULES  138
/* YYNSTATES -- Number of states.  */
#define YYNSTATES  267

/* YYMAXUTOK -- Last valid token kind.  */
#define YYMAXUTOK   320


/* YYTRANSLATE(TOKEN-NUM) -- Symbol number corresponding to TOKEN-NUM
   as returned by yylex, with out-of-bounds checking.  */
#define YYTRANSLATE(YYX)                                \
  (0 <= (YYX) && (YYX) <= YYMAXUTOK                     \
   ? YY_CAST (yysymbol_kind_t, yytranslate[YYX])        \
   : YYSYMBOL_YYUNDEF)

/* YYTRANSLATE[TOKEN-NUM] -- Symbol number corresponding to TOKEN-NUM
   as returned by yylex.  */
static const yytype_int8 yytranslate[] =
{
       0,     2,     2,     2,     2,     2,     2,     2,     2,     2,
       2,     2,     2,     2,     2,     2,     2,     2,     2,     2,
       2,     2,     2,     2,     2,     2,     2,     2,     2,     2,
       2,     2,     2,     2,     2,     2,     2,     2,     2,     2,
       2,     2,     2,     2,     2,     2,     2,     2,     2,     2,
       2,     2,     2,     2,     2,     2,     2,     2,     2,     2,
       2,     2,     2,     2,     2,     2,     2,     2,     2,     2,
       2,     2,     2,     2,     2,     2,     2,     2,     2,     2,
       2,     2,     2,     2,     2,     2,     2,     2,     2,     2,
       2,     2,     2,     2,     2,     2,     2,     2,     2,     2,
       2,     2,     2,     2,     2,     2,     2,     2,     2,     2,
       2,     2,     2,     2,     2,     2,     2,     2,     2,     2,
       2,     2,     2,     2,     2,     2,     2,     2,     2,     2,
       2,     2,     2,     2,     2,     2,     2,     2,     2,     2,
       2,     2,     2,     2,     2,     2,     2,     2,     2,     2,
       2,     2,     2,     2,     2,     2,     2,     2,     2,     2,
       2,     2,     2,     2,     2,     2,     2,     2,     2,     2,
       2,     2,     2,     2,     2,     2,     2,     2,     2,     2,
       2,     2,     2,     2,     2,     2,     2,     2,     2,     2,
       2,     2,     2,     2,     2,     2,     2,     2,     2,     2,
       2,     2,     2,     2,     2,     2,     2,     2,     2,     2,
       2,     2,     2,     2,     2,     2,     2,     2,     2,     2,
       2,     2,     2,     2,     2,     2,     2,     2,     2,     2,
       2,     2,     2,     2,     2,     2,     2,     2,     2,     2,
       2,     2,     2,     2,     2,     2,     2,     2,     2,     2,
       2,     2,     2,     2,     2,     2,     1,     2,     3,     4,
       5,     6,     7,     8,     9,    10,    11,    12,    13,    14,
      15,    16,    17,    18,    19,    20,    21,    22,    23,    24,
      25,    26,    27,    28,    29,    30,    31,    32,    33,    34,
      35,    36,    37,    38,    39,    40,    41,    42,    43,    44,
      45,    46,    47,    48,    49,    50,    51,    52,    53,    54,
      55,    56,    57,    58,    59,    60,    61,    62,    63,    64,
      65
};

#if YYDEBUG
/* YYRLINE[YYN] -- Source line where rule number YYN was defined.  */
static const yytype_int16 yyrline[] =
{
       0,   531,   531,   533,   538,   539,   543,   544,   545,   554,
     555,   556,   557,   558,   559,   579,   639,   645,   654,   686,
     702,   700,   771,   776,   786,   785,   812,   813,   817,   838,
     837,   858,   859,   863,   876,   895,   904,   931,   932,   933,
     934,   935,   936,   937,   942,   947,   959,   970,   996,   995,
    1018,  1041,  1046,  1047,  1051,  1052,  1061,  1080,  1112,  1111,
    1154,  1155,  1159,  1160,  1164,  1195,  1194,  1208,  1209,  1214,
    1215,  1216,  1217,  1218,  1219,  1220,  1221,  1228,  1242,  1256,
    1257,  1263,  1274,  1295,  1339,  1350,  1355,  1360,  1365,  1374,
    1373,  1394,  1395,  1400,  1399,  1421,  1420,  1433,  1443,  1432,
    1466,  1463,  1517,  1518,  1524,  1523,  1583,  1596,  1609,  1617,
    1633,  1648,  1663,  1678,  1693,  1708,  1727,  1748,  1769,  1790,
    1823,  1846,  1879,  1896,  1917,  1931,  1947,  1950,  1951,  1952,
    1957,  2011,  2049,  2116,  2124,  2132,  2140,  2148,  2163
};
#endif

/** Accessing symbol of state STATE.  */
#define YY_ACCESSING_SYMBOL(State) YY_CAST (yysymbol_kind_t, yystos[State])

#if YYDEBUG || 0
/* The user-facing name of the symbol whose (internal) number is
   YYSYMBOL.  No bounds checking.  */
static const char *yysymbol_name (yysymbol_kind_t yysymbol) YY_ATTRIBUTE_UNUSED;

/* YYTNAME[SYMBOL-NUM] -- String name of the symbol SYMBOL-NUM.
   First, the terminals, then, starting at YYNTOKENS, nonterminals.  */
static const char *const yytname[] =
{
  "\"end of file\"", "error", "\"invalid token\"", "TOK_ID",
  "TOK_LIT_INT", "TOK_LIT_FLOAT", "TOK_LIT_STRING", "TOK_LIT_TRUE",
  "TOK_LIT_FALSE", "TOK_LIT_NULL", "TOK_TYPE_INT", "TOK_TYPE_LONG",
  "TOK_TYPE_SHORT", "TOK_TYPE_FLOAT", "TOK_TYPE_DOUBLE", "TOK_TYPE_BOOL",
  "TOK_TYPE_STRING", "TOK_KW_DECL", "TOK_KW_CONST", "TOK_KW_ARRAY",
  "TOK_KW_TYPEDEF", "TOK_KW_STRUCT", "TOK_KW_ENUM", "TOK_KW_ASSIGN",
  "TOK_KW_MAIN", "TOK_KW_BREAK", "TOK_KW_FUNC_DECL", "TOK_KW_PARAM",
  "TOK_KW_RETURN", "TOK_KW_CALL", "TOK_KW_IF", "TOK_KW_ELIF",
  "TOK_KW_ELSE", "TOK_KW_WHILE", "TOK_KW_FOR", "TOK_KW_FOREACH",
  "TOK_OP_ADD", "TOK_OP_SUB", "TOK_OP_MUL", "TOK_OP_DIV", "TOK_OP_POW",
  "TOK_OP_MOD", "TOK_OP_AND", "TOK_OP_OR", "TOK_OP_NOT", "TOK_OP_GT",
  "TOK_OP_LT", "TOK_OP_EQ", "TOK_OP_NEQ", "TOK_OP_GTE", "TOK_OP_LTE",
  "TOK_OP_IN", "TOK_OP_INC", "TOK_OP_DEC", "TOK_BLOCK_OPEN",
  "TOK_BLOCK_CLOSE", "TOK_STMT_END", "TOK_SEP", "TOK_PAREN_OPEN",
  "TOK_PAREN_CLOSE", "TOK_PIPE", "TOK_BRACKET_OPEN", "TOK_BRACKET_CLOSE",
  "TOK_DOT", "UMINUS", "UPLUS", "$accept", "programa", "top_list",
  "top_item", "decl_stmt", "var_decl", "var_init_opt", "const_decl",
  "array_decl", "$@1", "elem_list", "struct_decl", "$@2", "struct_fields",
  "struct_field", "enum_decl", "$@3", "enum_fields", "enum_field",
  "typedef_decl", "primitive_type", "type", "func_decl", "$@4",
  "return_opt", "params", "param_list", "param", "func_call_expr", "$@5",
  "args", "arg_list", "arg", "main_decl", "$@6", "stmts", "stmt",
  "break_stmt", "assign_stmt", "if_head", "if_stmt", "if_body", "$@7",
  "elif_list", "elif_block", "$@8", "else_block", "$@9", "while_stmt",
  "$@10", "$@11", "for_stmt", "$@12", "range_sep", "foreach_stmt", "$@13",
  "expr", "variable", "literal", YY_NULLPTR
};

static const char *
yysymbol_name (yysymbol_kind_t yysymbol)
{
  return yytname[yysymbol];
}
#endif

#define YYPACT_NINF (-151)

#define yypact_value_is_default(Yyn) \
  ((Yyn) == YYPACT_NINF)

#define YYTABLE_NINF (-1)

#define yytable_value_is_error(Yyn) \
  0

/* YYPACT[STATE-NUM] -- Index in YYTABLE of the portion describing
   STATE-NUM.  */
static const yytype_int16 yypact[] =
{
     122,   -18,   467,   467,   467,   665,    17,    -4,    49,    53,
     122,  -151,  -151,    -2,    -1,     2,     4,    26,    27,  -151,
    -151,  -151,  -151,  -151,  -151,  -151,  -151,  -151,  -151,  -151,
      54,    82,  -151,    83,    84,    87,    89,    39,    91,  -151,
    -151,  -151,  -151,  -151,  -151,  -151,  -151,  -151,  -151,  -151,
    -151,  -151,  -151,    74,    75,    38,  -151,  -151,  -151,    47,
    -151,    85,   458,  -151,   458,   105,    93,   108,    99,    96,
      59,  -151,  -151,  -151,  -151,  -151,  -151,   119,   458,   458,
     458,   458,  -151,   651,   -30,  -151,   651,    63,   467,   -14,
    -151,   103,    -9,  -151,    81,   -10,    94,     3,   458,   458,
     127,   128,  -151,  -151,  -151,  -151,  -151,  -151,    95,  -151,
    -151,  -151,  -151,   532,   467,    97,    88,  -151,   458,   120,
    -151,  -151,   699,   508,   458,   458,   458,   458,   458,   458,
     458,   458,   458,   458,   458,   458,   458,   458,   458,  -151,
    -151,   149,   130,   152,   153,  -151,   154,  -151,   108,  -151,
     458,   110,   118,   458,  -151,  -151,   553,   651,   651,   124,
     125,  -151,    13,  -151,   156,  -151,    96,   472,   101,  -151,
      40,    40,   137,   137,   137,   137,   683,   667,   -11,   -11,
     714,   714,   -11,   -11,   699,  -151,  -151,   123,  -151,  -151,
    -151,   574,  -151,  -151,   490,  -151,   126,   174,   182,  -151,
     458,   136,    13,  -151,  -151,   168,   164,  -151,  -151,  -151,
     135,  -151,  -151,   173,  -151,   -36,   148,   206,   616,  -151,
    -151,  -151,   458,  -151,   458,   458,   458,  -151,  -151,  -151,
     199,  -151,  -151,  -151,  -151,   651,   144,   159,  -151,   651,
     -26,   651,   595,   248,   -36,  -151,  -151,   290,  -151,   458,
     458,  -151,  -151,  -151,   201,   332,   374,  -151,  -151,   651,
     163,  -151,  -151,  -151,  -151,   416,  -151
};

/* YYDEFACT[STATE-NUM] -- Default reduction number in state STATE-NUM.
   Performed when YYTABLE does not specify something else to do.  Zero
   means the default is an error.  */
static const yytype_uint8 yydefact[] =
{
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     4,     6,     0,     0,     0,     0,     0,     0,     7,
       3,     8,    47,    37,    38,    39,    40,    41,    42,    43,
       0,     0,    44,     0,     0,     0,     0,     0,     0,    29,
      65,    48,     1,     5,     2,     9,    10,    11,    12,    13,
      14,    45,    46,    16,     0,     0,    36,    24,    35,     0,
      67,     0,     0,    15,     0,     0,     0,     0,     0,    52,
     130,   133,   134,   135,   136,   137,   138,     0,     0,     0,
       0,     0,   129,    17,   128,   127,    18,     0,     0,     0,
      26,    33,     0,    31,     0,   130,     0,     0,     0,     0,
       0,     0,    66,    69,    76,    68,    71,    70,     0,    72,
      73,    74,    75,     0,     0,     0,    53,    54,     0,     0,
     123,   122,   109,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,   124,
     125,     0,    19,     0,     0,    27,     0,    30,     0,    80,
       0,     0,     0,     0,    81,    51,     0,    84,    97,     0,
       0,    89,    85,    79,     0,    67,     0,     0,     0,   126,
     116,   117,   118,   119,   121,   120,   107,   106,   112,   113,
     110,   111,   114,   115,   108,   132,    20,     0,    25,    34,
      32,     0,    77,    78,     0,    50,     0,     0,     0,    67,
       0,     0,    86,    91,    87,    56,     0,    55,   131,    58,
       0,    28,    82,   131,    98,     0,     0,     0,     0,    95,
      92,    88,     0,    49,    60,     0,     0,    67,   103,   102,
       0,   104,    90,    93,    67,    57,     0,    61,    62,    64,
       0,    22,     0,     0,     0,    67,    67,     0,    59,     0,
       0,    21,    83,    99,     0,     0,     0,    96,    63,    23,
       0,   105,    94,   100,    67,     0,   101
};

/* YYPGOTO[NTERM-NUM].  */
static const yytype_int16 yypgoto[] =
{
    -151,  -151,  -151,   196,    14,  -151,  -151,  -151,  -151,  -151,
    -151,  -151,  -151,  -151,   129,  -151,  -151,  -151,    72,  -151,
     216,     1,  -151,  -151,  -151,  -151,  -151,    61,  -151,  -151,
    -151,  -151,   -20,   220,  -151,  -150,  -151,  -151,  -151,  -151,
    -151,  -151,  -151,  -151,    30,  -151,    31,  -151,  -151,  -151,
    -151,  -151,  -151,    -7,  -151,  -151,   -62,  -151,  -151
};

/* YYDEFGOTO[NTERM-NUM].  */
static const yytype_int16 yydefgoto[] =
{
       0,     9,    10,    11,   103,    13,    63,    14,    15,   210,
     240,    16,    66,    89,    90,    17,    59,    92,    93,    18,
      32,    33,    19,    61,   104,   115,   116,   117,    82,   224,
     236,   237,   238,    20,    60,    68,   105,   106,   107,   108,
     109,   162,   199,   202,   203,   246,   204,   234,   110,   196,
     227,   111,   264,   230,   112,   245,   113,    84,    85
};

/* YYTABLE[YYPACT[STATE-NUM]] -- What to do in state STATE-NUM.  If
   positive, shift that token.  If negative, reduce the rule whose
   number is the opposite.  If YYTABLE_NINF, syntax error.  */
static const yytype_int16 yytable[] =
{
      83,   228,    86,    88,    34,    35,    70,    71,    72,    73,
      74,    75,    76,   150,    12,   206,   120,   121,   122,   123,
      39,   229,   139,   140,    12,   124,   125,   126,   127,   128,
     129,   250,    77,   141,   251,   156,   157,   158,    21,    78,
      79,   144,   151,   152,   200,   201,   147,    80,   148,   217,
      40,   153,    41,    42,    45,    46,   167,    51,    47,   155,
      48,    81,   170,   171,   172,   173,   174,   175,   176,   177,
     178,   179,   180,   181,   182,   183,   184,   243,   126,   127,
     128,   129,    49,    50,   247,    52,    53,    54,   191,   143,
      55,   194,    56,    57,    58,   255,   256,    62,    64,    65,
      94,    67,    95,    71,    72,    73,    74,    75,    76,    87,
      88,    91,    69,   114,   265,   164,     2,     3,     4,     5,
     118,     6,   119,     1,    96,   142,   146,    97,    77,    98,
     159,   160,    99,   100,   101,    78,    79,   149,   218,     2,
       3,     4,     5,    80,     6,   166,     7,   168,     8,   161,
     154,   165,   185,   186,   102,   187,   188,    81,   189,   205,
     235,   209,   239,   241,   242,    94,   192,    95,    71,    72,
      73,    74,    75,    76,   193,   197,   198,   128,   215,   211,
     214,     2,     3,     4,     5,   216,     6,   239,   259,    96,
     219,   222,    97,    77,    98,   225,   226,    99,   100,   101,
      78,    79,   231,   244,   248,   260,    43,    94,    80,    95,
      71,    72,    73,    74,    75,    76,   249,   263,   145,   223,
     190,    38,    81,     2,     3,     4,     5,   207,     6,   258,
      44,    96,   220,   221,    97,    77,    98,   254,     0,    99,
     100,   101,    78,    79,     0,     0,     0,     0,     0,    94,
      80,    95,    71,    72,    73,    74,    75,    76,     0,     0,
       0,   232,     0,     0,    81,     2,     3,     4,     5,     0,
       6,     0,     0,    96,     0,     0,    97,    77,    98,     0,
       0,    99,   100,   101,    78,    79,     0,     0,     0,     0,
       0,    94,    80,    95,    71,    72,    73,    74,    75,    76,
       0,     0,     0,   253,     0,     0,    81,     2,     3,     4,
       5,     0,     6,     0,     0,    96,     0,     0,    97,    77,
      98,     0,     0,    99,   100,   101,    78,    79,     0,     0,
       0,     0,     0,    94,    80,    95,    71,    72,    73,    74,
      75,    76,     0,     0,     0,   257,     0,     0,    81,     2,
       3,     4,     5,     0,     6,     0,     0,    96,     0,     0,
      97,    77,    98,     0,     0,    99,   100,   101,    78,    79,
       0,     0,     0,     0,     0,    94,    80,    95,    71,    72,
      73,    74,    75,    76,     0,     0,     0,   261,     0,     0,
      81,     2,     3,     4,     5,     0,     6,     0,     0,    96,
       0,     0,    97,    77,    98,     0,     0,    99,   100,   101,
      78,    79,     0,     0,     0,     0,     0,    94,    80,    95,
      71,    72,    73,    74,    75,    76,     0,     0,     0,   262,
       0,     0,    81,     2,     3,     4,     5,     0,     6,     0,
       0,    96,     0,     0,    97,    77,    98,     0,     0,    99,
     100,   101,    78,    79,     0,     0,     0,     0,     0,     0,
      80,    70,    71,    72,    73,    74,    75,    76,     0,     0,
      22,   266,     0,     0,    81,     0,     0,    23,    24,    25,
      26,    27,    28,    29,     0,     0,     0,    77,    30,    31,
       0,     0,     0,     0,    78,    79,     0,     0,     0,     0,
       0,     0,    80,     0,     0,     0,     0,     0,   124,   125,
     126,   127,   128,   129,   130,   131,    81,   132,   133,   134,
     135,   136,   137,   138,     0,     0,   124,   125,   126,   127,
     128,   129,   130,   131,   208,   132,   133,   134,   135,   136,
     137,   138,     0,     0,   124,   125,   126,   127,   128,   129,
     130,   131,   213,   132,   133,   134,   135,   136,   137,   138,
       0,     0,     0,     0,     0,     0,     0,   169,   124,   125,
     126,   127,   128,   129,   130,   131,     0,   132,   133,   134,
     135,   136,   137,   138,     0,     0,     0,     0,   163,   124,
     125,   126,   127,   128,   129,   130,   131,     0,   132,   133,
     134,   135,   136,   137,   138,     0,     0,     0,     0,   195,
     124,   125,   126,   127,   128,   129,   130,   131,     0,   132,
     133,   134,   135,   136,   137,   138,     0,     0,     0,     0,
     212,   124,   125,   126,   127,   128,   129,   130,   131,     0,
     132,   133,   134,   135,   136,   137,   138,     0,     0,     0,
       0,   252,   124,   125,   126,   127,   128,   129,   130,   131,
       0,   132,   133,   134,   135,   136,   137,   138,    36,     0,
     233,     0,     0,     0,     0,    23,    24,    25,    26,    27,
      28,    29,     0,     0,     0,     0,    37,   124,   125,   126,
     127,   128,   129,   130,   131,     0,   132,   133,   134,   135,
     136,   137,   138,   124,   125,   126,   127,   128,   129,   130,
       0,     0,   132,   133,   134,   135,   136,   137,   138,   124,
     125,   126,   127,   128,   129,     0,     0,     0,   132,   133,
     134,   135,   136,   137,   138,   124,   125,   126,   127,   128,
     129,     0,     0,     0,   132,   133,   134,   135,   136,   137,
     124,   125,   126,   127,   128,   129,     0,     0,     0,   132,
     133,     0,     0,   136,   137
};

static const yytype_int16 yycheck[] =
{
      62,    37,    64,    17,     3,     4,     3,     4,     5,     6,
       7,     8,     9,    23,     0,   165,    78,    79,    80,    81,
       3,    57,    52,    53,    10,    36,    37,    38,    39,    40,
      41,    57,    29,    63,    60,    97,    98,    99,    56,    36,
      37,    55,    52,    53,    31,    32,    55,    44,    57,   199,
      54,    61,     3,     0,    56,    56,   118,     3,    56,    56,
      56,    58,   124,   125,   126,   127,   128,   129,   130,   131,
     132,   133,   134,   135,   136,   137,   138,   227,    38,    39,
      40,    41,    56,    56,   234,     3,     3,     3,   150,    88,
       3,   153,     3,    54,     3,   245,   246,    23,    23,    61,
       1,    54,     3,     4,     5,     6,     7,     8,     9,     4,
      17,     3,    27,    17,   264,   114,    17,    18,    19,    20,
      61,    22,     3,     1,    25,    62,    23,    28,    29,    30,
       3,     3,    33,    34,    35,    36,    37,    56,   200,    17,
      18,    19,    20,    44,    22,    57,    24,    27,    26,    54,
      56,    54,     3,    23,    55,     3,     3,    58,     4,     3,
     222,    60,   224,   225,   226,     1,    56,     3,     4,     5,
       6,     7,     8,     9,    56,    51,    51,    40,     4,    56,
      54,    17,    18,    19,    20,     3,    22,   249,   250,    25,
      54,    23,    28,    29,    30,    60,    23,    33,    34,    35,
      36,    37,    54,     4,    60,     4,    10,     1,    44,     3,
       4,     5,     6,     7,     8,     9,    57,    54,    89,    55,
     148,     5,    58,    17,    18,    19,    20,   166,    22,   249,
      10,    25,   202,   202,    28,    29,    30,   244,    -1,    33,
      34,    35,    36,    37,    -1,    -1,    -1,    -1,    -1,     1,
      44,     3,     4,     5,     6,     7,     8,     9,    -1,    -1,
      -1,    55,    -1,    -1,    58,    17,    18,    19,    20,    -1,
      22,    -1,    -1,    25,    -1,    -1,    28,    29,    30,    -1,
      -1,    33,    34,    35,    36,    37,    -1,    -1,    -1,    -1,
      -1,     1,    44,     3,     4,     5,     6,     7,     8,     9,
      -1,    -1,    -1,    55,    -1,    -1,    58,    17,    18,    19,
      20,    -1,    22,    -1,    -1,    25,    -1,    -1,    28,    29,
      30,    -1,    -1,    33,    34,    35,    36,    37,    -1,    -1,
      -1,    -1,    -1,     1,    44,     3,     4,     5,     6,     7,
       8,     9,    -1,    -1,    -1,    55,    -1,    -1,    58,    17,
      18,    19,    20,    -1,    22,    -1,    -1,    25,    -1,    -1,
      28,    29,    30,    -1,    -1,    33,    34,    35,    36,    37,
      -1,    -1,    -1,    -1,    -1,     1,    44,     3,     4,     5,
       6,     7,     8,     9,    -1,    -1,    -1,    55,    -1,    -1,
      58,    17,    18,    19,    20,    -1,    22,    -1,    -1,    25,
      -1,    -1,    28,    29,    30,    -1,    -1,    33,    34,    35,
      36,    37,    -1,    -1,    -1,    -1,    -1,     1,    44,     3,
       4,     5,     6,     7,     8,     9,    -1,    -1,    -1,    55,
      -1,    -1,    58,    17,    18,    19,    20,    -1,    22,    -1,
      -1,    25,    -1,    -1,    28,    29,    30,    -1,    -1,    33,
      34,    35,    36,    37,    -1,    -1,    -1,    -1,    -1,    -1,
      44,     3,     4,     5,     6,     7,     8,     9,    -1,    -1,
       3,    55,    -1,    -1,    58,    -1,    -1,    10,    11,    12,
      13,    14,    15,    16,    -1,    -1,    -1,    29,    21,    22,
      -1,    -1,    -1,    -1,    36,    37,    -1,    -1,    -1,    -1,
      -1,    -1,    44,    -1,    -1,    -1,    -1,    -1,    36,    37,
      38,    39,    40,    41,    42,    43,    58,    45,    46,    47,
      48,    49,    50,    51,    -1,    -1,    36,    37,    38,    39,
      40,    41,    42,    43,    62,    45,    46,    47,    48,    49,
      50,    51,    -1,    -1,    36,    37,    38,    39,    40,    41,
      42,    43,    62,    45,    46,    47,    48,    49,    50,    51,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    59,    36,    37,
      38,    39,    40,    41,    42,    43,    -1,    45,    46,    47,
      48,    49,    50,    51,    -1,    -1,    -1,    -1,    56,    36,
      37,    38,    39,    40,    41,    42,    43,    -1,    45,    46,
      47,    48,    49,    50,    51,    -1,    -1,    -1,    -1,    56,
      36,    37,    38,    39,    40,    41,    42,    43,    -1,    45,
      46,    47,    48,    49,    50,    51,    -1,    -1,    -1,    -1,
      56,    36,    37,    38,    39,    40,    41,    42,    43,    -1,
      45,    46,    47,    48,    49,    50,    51,    -1,    -1,    -1,
      -1,    56,    36,    37,    38,    39,    40,    41,    42,    43,
      -1,    45,    46,    47,    48,    49,    50,    51,     3,    -1,
      54,    -1,    -1,    -1,    -1,    10,    11,    12,    13,    14,
      15,    16,    -1,    -1,    -1,    -1,    21,    36,    37,    38,
      39,    40,    41,    42,    43,    -1,    45,    46,    47,    48,
      49,    50,    51,    36,    37,    38,    39,    40,    41,    42,
      -1,    -1,    45,    46,    47,    48,    49,    50,    51,    36,
      37,    38,    39,    40,    41,    -1,    -1,    -1,    45,    46,
      47,    48,    49,    50,    51,    36,    37,    38,    39,    40,
      41,    -1,    -1,    -1,    45,    46,    47,    48,    49,    50,
      36,    37,    38,    39,    40,    41,    -1,    -1,    -1,    45,
      46,    -1,    -1,    49,    50
};

/* YYSTOS[STATE-NUM] -- The symbol kind of the accessing symbol of
   state STATE-NUM.  */
static const yytype_int8 yystos[] =
{
       0,     1,    17,    18,    19,    20,    22,    24,    26,    67,
      68,    69,    70,    71,    73,    74,    77,    81,    85,    88,
      99,    56,     3,    10,    11,    12,    13,    14,    15,    16,
      21,    22,    86,    87,    87,    87,     3,    21,    86,     3,
      54,     3,     0,    69,    99,    56,    56,    56,    56,    56,
      56,     3,     3,     3,     3,     3,     3,    54,     3,    82,
     100,    89,    23,    72,    23,    61,    78,    54,   101,    27,
       3,     4,     5,     6,     7,     8,     9,    29,    36,    37,
      44,    58,    94,   122,   123,   124,   122,     4,    17,    79,
      80,     3,    83,    84,     1,     3,    25,    28,    30,    33,
      34,    35,    55,    70,    90,   102,   103,   104,   105,   106,
     114,   117,   120,   122,    17,    91,    92,    93,    61,     3,
     122,   122,   122,   122,    36,    37,    38,    39,    40,    41,
      42,    43,    45,    46,    47,    48,    49,    50,    51,    52,
      53,    63,    62,    87,    55,    80,    23,    55,    57,    56,
      23,    52,    53,    61,    56,    56,   122,   122,   122,     3,
       3,    54,   107,    56,    87,    54,    57,   122,    27,    59,
     122,   122,   122,   122,   122,   122,   122,   122,   122,   122,
     122,   122,   122,   122,   122,     3,    23,     3,     3,     4,
      84,   122,    56,    56,   122,    56,   115,    51,    51,   108,
      31,    32,   109,   110,   112,     3,   101,    93,    62,    60,
      75,    56,    56,    62,    54,     4,     3,   101,   122,    54,
     110,   112,    23,    55,    95,    60,    23,   116,    37,    57,
     119,    54,    55,    54,   113,   122,    96,    97,    98,   122,
      76,   122,   122,   101,     4,   121,   111,   101,    60,    57,
      57,    60,    56,    55,   119,   101,   101,    55,    98,   122,
       4,    55,    55,    54,   118,   101,    55
};

/* YYR1[RULE-NUM] -- Symbol kind of the left-hand side of rule RULE-NUM.  */
static const yytype_int8 yyr1[] =
{
       0,    66,    67,    67,    68,    68,    69,    69,    69,    70,
      70,    70,    70,    70,    70,    71,    72,    72,    73,    74,
      75,    74,    76,    76,    78,    77,    79,    79,    80,    82,
      81,    83,    83,    84,    84,    85,    85,    86,    86,    86,
      86,    86,    86,    86,    87,    87,    87,    87,    89,    88,
      90,    90,    91,    91,    92,    92,    93,    93,    95,    94,
      96,    96,    97,    97,    98,   100,    99,   101,   101,   102,
     102,   102,   102,   102,   102,   102,   102,   102,   102,   102,
     102,   103,   104,   104,   105,   106,   106,   106,   106,   108,
     107,   109,   109,   111,   110,   113,   112,   115,   116,   114,
     118,   117,   119,   119,   121,   120,   122,   122,   122,   122,
     122,   122,   122,   122,   122,   122,   122,   122,   122,   122,
     122,   122,   122,   122,   122,   122,   122,   122,   122,   122,
     123,   123,   123,   124,   124,   124,   124,   124,   124
};

/* YYR2[RULE-NUM] -- Number of symbols on the right-hand side of rule RULE-NUM.  */
static const yytype_int8 yyr2[] =
{
       0,     2,     2,     1,     1,     2,     1,     1,     2,     2,
       2,     2,     2,     2,     2,     4,     0,     2,     5,     6,
       0,    11,     1,     3,     0,     7,     1,     2,     4,     0,
       6,     1,     3,     1,     3,     3,     3,     1,     1,     1,
       1,     1,     1,     1,     1,     2,     2,     1,     0,     8,
       3,     2,     0,     1,     1,     3,     3,     5,     0,     7,
       0,     1,     1,     3,     1,     0,     5,     0,     2,     1,
       1,     1,     1,     1,     1,     1,     1,     3,     3,     2,
       2,     2,     4,     7,     2,     2,     3,     3,     4,     0,
       4,     1,     2,     0,     6,     0,     5,     0,     0,     7,
       0,    12,     1,     1,     0,     8,     3,     3,     3,     2,
       3,     3,     3,     3,     3,     3,     3,     3,     3,     3,
       3,     3,     2,     2,     2,     2,     3,     1,     1,     1,
       1,     4,     3,     1,     1,     1,     1,     1,     1
};


enum { YYENOMEM = -2 };

#define yyerrok         (yyerrstatus = 0)
#define yyclearin       (yychar = YYEMPTY)

#define YYACCEPT        goto yyacceptlab
#define YYABORT         goto yyabortlab
#define YYERROR         goto yyerrorlab
#define YYNOMEM         goto yyexhaustedlab


#define YYRECOVERING()  (!!yyerrstatus)

#define YYBACKUP(Token, Value)                                    \
  do                                                              \
    if (yychar == YYEMPTY)                                        \
      {                                                           \
        yychar = (Token);                                         \
        yylval = (Value);                                         \
        YYPOPSTACK (yylen);                                       \
        yystate = *yyssp;                                         \
        goto yybackup;                                            \
      }                                                           \
    else                                                          \
      {                                                           \
        yyerror (YY_("syntax error: cannot back up")); \
        YYERROR;                                                  \
      }                                                           \
  while (0)

/* Backward compatibility with an undocumented macro.
   Use YYerror or YYUNDEF. */
#define YYERRCODE YYUNDEF


/* Enable debugging if requested.  */
#if YYDEBUG

# ifndef YYFPRINTF
#  include <stdio.h> /* INFRINGES ON USER NAME SPACE */
#  define YYFPRINTF fprintf
# endif

# define YYDPRINTF(Args)                        \
do {                                            \
  if (yydebug)                                  \
    YYFPRINTF Args;                             \
} while (0)




# define YY_SYMBOL_PRINT(Title, Kind, Value, Location)                    \
do {                                                                      \
  if (yydebug)                                                            \
    {                                                                     \
      YYFPRINTF (stderr, "%s ", Title);                                   \
      yy_symbol_print (stderr,                                            \
                  Kind, Value); \
      YYFPRINTF (stderr, "\n");                                           \
    }                                                                     \
} while (0)


/*-----------------------------------.
| Print this symbol's value on YYO.  |
`-----------------------------------*/

static void
yy_symbol_value_print (FILE *yyo,
                       yysymbol_kind_t yykind, YYSTYPE const * const yyvaluep)
{
  FILE *yyoutput = yyo;
  YY_USE (yyoutput);
  if (!yyvaluep)
    return;
  YY_IGNORE_MAYBE_UNINITIALIZED_BEGIN
  YY_USE (yykind);
  YY_IGNORE_MAYBE_UNINITIALIZED_END
}


/*---------------------------.
| Print this symbol on YYO.  |
`---------------------------*/

static void
yy_symbol_print (FILE *yyo,
                 yysymbol_kind_t yykind, YYSTYPE const * const yyvaluep)
{
  YYFPRINTF (yyo, "%s %s (",
             yykind < YYNTOKENS ? "token" : "nterm", yysymbol_name (yykind));

  yy_symbol_value_print (yyo, yykind, yyvaluep);
  YYFPRINTF (yyo, ")");
}

/*------------------------------------------------------------------.
| yy_stack_print -- Print the state stack from its BOTTOM up to its |
| TOP (included).                                                   |
`------------------------------------------------------------------*/

static void
yy_stack_print (yy_state_t *yybottom, yy_state_t *yytop)
{
  YYFPRINTF (stderr, "Stack now");
  for (; yybottom <= yytop; yybottom++)
    {
      int yybot = *yybottom;
      YYFPRINTF (stderr, " %d", yybot);
    }
  YYFPRINTF (stderr, "\n");
}

# define YY_STACK_PRINT(Bottom, Top)                            \
do {                                                            \
  if (yydebug)                                                  \
    yy_stack_print ((Bottom), (Top));                           \
} while (0)


/*------------------------------------------------.
| Report that the YYRULE is going to be reduced.  |
`------------------------------------------------*/

static void
yy_reduce_print (yy_state_t *yyssp, YYSTYPE *yyvsp,
                 int yyrule)
{
  int yylno = yyrline[yyrule];
  int yynrhs = yyr2[yyrule];
  int yyi;
  YYFPRINTF (stderr, "Reducing stack by rule %d (line %d):\n",
             yyrule - 1, yylno);
  /* The symbols being reduced.  */
  for (yyi = 0; yyi < yynrhs; yyi++)
    {
      YYFPRINTF (stderr, "   $%d = ", yyi + 1);
      yy_symbol_print (stderr,
                       YY_ACCESSING_SYMBOL (+yyssp[yyi + 1 - yynrhs]),
                       &yyvsp[(yyi + 1) - (yynrhs)]);
      YYFPRINTF (stderr, "\n");
    }
}

# define YY_REDUCE_PRINT(Rule)          \
do {                                    \
  if (yydebug)                          \
    yy_reduce_print (yyssp, yyvsp, Rule); \
} while (0)

/* Nonzero means print parse trace.  It is left uninitialized so that
   multiple parsers can coexist.  */
int yydebug;
#else /* !YYDEBUG */
# define YYDPRINTF(Args) ((void) 0)
# define YY_SYMBOL_PRINT(Title, Kind, Value, Location)
# define YY_STACK_PRINT(Bottom, Top)
# define YY_REDUCE_PRINT(Rule)
#endif /* !YYDEBUG */


/* YYINITDEPTH -- initial size of the parser's stacks.  */
#ifndef YYINITDEPTH
# define YYINITDEPTH 200
#endif

/* YYMAXDEPTH -- maximum size the stacks can grow to (effective only
   if the built-in stack extension method is used).

   Do not make this value too large; the results are undefined if
   YYSTACK_ALLOC_MAXIMUM < YYSTACK_BYTES (YYMAXDEPTH)
   evaluated with infinite-precision integer arithmetic.  */

#ifndef YYMAXDEPTH
# define YYMAXDEPTH 10000
#endif






/*-----------------------------------------------.
| Release the memory associated to this symbol.  |
`-----------------------------------------------*/

static void
yydestruct (const char *yymsg,
            yysymbol_kind_t yykind, YYSTYPE *yyvaluep)
{
  YY_USE (yyvaluep);
  if (!yymsg)
    yymsg = "Deleting";
  YY_SYMBOL_PRINT (yymsg, yykind, yyvaluep, yylocationp);

  YY_IGNORE_MAYBE_UNINITIALIZED_BEGIN
  YY_USE (yykind);
  YY_IGNORE_MAYBE_UNINITIALIZED_END
}


/* Lookahead token kind.  */
int yychar;

/* The semantic value of the lookahead symbol.  */
YYSTYPE yylval;
/* Number of syntax errors so far.  */
int yynerrs;




/*----------.
| yyparse.  |
`----------*/

int
yyparse (void)
{
    yy_state_fast_t yystate = 0;
    /* Number of tokens to shift before error messages enabled.  */
    int yyerrstatus = 0;

    /* Refer to the stacks through separate pointers, to allow yyoverflow
       to reallocate them elsewhere.  */

    /* Their size.  */
    YYPTRDIFF_T yystacksize = YYINITDEPTH;

    /* The state stack: array, bottom, top.  */
    yy_state_t yyssa[YYINITDEPTH];
    yy_state_t *yyss = yyssa;
    yy_state_t *yyssp = yyss;

    /* The semantic value stack: array, bottom, top.  */
    YYSTYPE yyvsa[YYINITDEPTH];
    YYSTYPE *yyvs = yyvsa;
    YYSTYPE *yyvsp = yyvs;

  int yyn;
  /* The return value of yyparse.  */
  int yyresult;
  /* Lookahead symbol kind.  */
  yysymbol_kind_t yytoken = YYSYMBOL_YYEMPTY;
  /* The variables used to return semantic value and location from the
     action routines.  */
  YYSTYPE yyval;



#define YYPOPSTACK(N)   (yyvsp -= (N), yyssp -= (N))

  /* The number of symbols on the RHS of the reduced rule.
     Keep to zero when no symbol should be popped.  */
  int yylen = 0;

  YYDPRINTF ((stderr, "Starting parse\n"));

  yychar = YYEMPTY; /* Cause a token to be read.  */

  goto yysetstate;


/*------------------------------------------------------------.
| yynewstate -- push a new state, which is found in yystate.  |
`------------------------------------------------------------*/
yynewstate:
  /* In all cases, when you get here, the value and location stacks
     have just been pushed.  So pushing a state here evens the stacks.  */
  yyssp++;


/*--------------------------------------------------------------------.
| yysetstate -- set current state (the top of the stack) to yystate.  |
`--------------------------------------------------------------------*/
yysetstate:
  YYDPRINTF ((stderr, "Entering state %d\n", yystate));
  YY_ASSERT (0 <= yystate && yystate < YYNSTATES);
  YY_IGNORE_USELESS_CAST_BEGIN
  *yyssp = YY_CAST (yy_state_t, yystate);
  YY_IGNORE_USELESS_CAST_END
  YY_STACK_PRINT (yyss, yyssp);

  if (yyss + yystacksize - 1 <= yyssp)
#if !defined yyoverflow && !defined YYSTACK_RELOCATE
    YYNOMEM;
#else
    {
      /* Get the current used size of the three stacks, in elements.  */
      YYPTRDIFF_T yysize = yyssp - yyss + 1;

# if defined yyoverflow
      {
        /* Give user a chance to reallocate the stack.  Use copies of
           these so that the &'s don't force the real ones into
           memory.  */
        yy_state_t *yyss1 = yyss;
        YYSTYPE *yyvs1 = yyvs;

        /* Each stack pointer address is followed by the size of the
           data in use in that stack, in bytes.  This used to be a
           conditional around just the two extra args, but that might
           be undefined if yyoverflow is a macro.  */
        yyoverflow (YY_("memory exhausted"),
                    &yyss1, yysize * YYSIZEOF (*yyssp),
                    &yyvs1, yysize * YYSIZEOF (*yyvsp),
                    &yystacksize);
        yyss = yyss1;
        yyvs = yyvs1;
      }
# else /* defined YYSTACK_RELOCATE */
      /* Extend the stack our own way.  */
      if (YYMAXDEPTH <= yystacksize)
        YYNOMEM;
      yystacksize *= 2;
      if (YYMAXDEPTH < yystacksize)
        yystacksize = YYMAXDEPTH;

      {
        yy_state_t *yyss1 = yyss;
        union yyalloc *yyptr =
          YY_CAST (union yyalloc *,
                   YYSTACK_ALLOC (YY_CAST (YYSIZE_T, YYSTACK_BYTES (yystacksize))));
        if (! yyptr)
          YYNOMEM;
        YYSTACK_RELOCATE (yyss_alloc, yyss);
        YYSTACK_RELOCATE (yyvs_alloc, yyvs);
#  undef YYSTACK_RELOCATE
        if (yyss1 != yyssa)
          YYSTACK_FREE (yyss1);
      }
# endif

      yyssp = yyss + yysize - 1;
      yyvsp = yyvs + yysize - 1;

      YY_IGNORE_USELESS_CAST_BEGIN
      YYDPRINTF ((stderr, "Stack size increased to %ld\n",
                  YY_CAST (long, yystacksize)));
      YY_IGNORE_USELESS_CAST_END

      if (yyss + yystacksize - 1 <= yyssp)
        YYABORT;
    }
#endif /* !defined yyoverflow && !defined YYSTACK_RELOCATE */


  if (yystate == YYFINAL)
    YYACCEPT;

  goto yybackup;


/*-----------.
| yybackup.  |
`-----------*/
yybackup:
  /* Do appropriate processing given the current state.  Read a
     lookahead token if we need one and don't already have one.  */

  /* First try to decide what to do without reference to lookahead token.  */
  yyn = yypact[yystate];
  if (yypact_value_is_default (yyn))
    goto yydefault;

  /* Not known => get a lookahead token if don't already have one.  */

  /* YYCHAR is either empty, or end-of-input, or a valid lookahead.  */
  if (yychar == YYEMPTY)
    {
      YYDPRINTF ((stderr, "Reading a token\n"));
      yychar = yylex ();
    }

  if (yychar <= YYEOF)
    {
      yychar = YYEOF;
      yytoken = YYSYMBOL_YYEOF;
      YYDPRINTF ((stderr, "Now at end of input.\n"));
    }
  else if (yychar == YYerror)
    {
      /* The scanner already issued an error message, process directly
         to error recovery.  But do not keep the error token as
         lookahead, it is too special and may lead us to an endless
         loop in error recovery. */
      yychar = YYUNDEF;
      yytoken = YYSYMBOL_YYerror;
      goto yyerrlab1;
    }
  else
    {
      yytoken = YYTRANSLATE (yychar);
      YY_SYMBOL_PRINT ("Next token is", yytoken, &yylval, &yylloc);
    }

  /* If the proper action on seeing token YYTOKEN is to reduce or to
     detect an error, take that action.  */
  yyn += yytoken;
  if (yyn < 0 || YYLAST < yyn || yycheck[yyn] != yytoken)
    goto yydefault;
  yyn = yytable[yyn];
  if (yyn <= 0)
    {
      if (yytable_value_is_error (yyn))
        goto yyerrlab;
      yyn = -yyn;
      goto yyreduce;
    }

  /* Count tokens shifted since error; after three, turn off error
     status.  */
  if (yyerrstatus)
    yyerrstatus--;

  /* Shift the lookahead token.  */
  YY_SYMBOL_PRINT ("Shifting", yytoken, &yylval, &yylloc);
  yystate = yyn;
  YY_IGNORE_MAYBE_UNINITIALIZED_BEGIN
  *++yyvsp = yylval;
  YY_IGNORE_MAYBE_UNINITIALIZED_END

  /* Discard the shifted token.  */
  yychar = YYEMPTY;
  goto yynewstate;


/*-----------------------------------------------------------.
| yydefault -- do the default action for the current state.  |
`-----------------------------------------------------------*/
yydefault:
  yyn = yydefact[yystate];
  if (yyn == 0)
    goto yyerrlab;
  goto yyreduce;


/*-----------------------------.
| yyreduce -- do a reduction.  |
`-----------------------------*/
yyreduce:
  /* yyn is the number of a rule to reduce with.  */
  yylen = yyr2[yyn];

  /* If YYLEN is nonzero, implement the default value of the action:
     '$$ = $1'.

     Otherwise, the following line sets YYVAL to garbage.
     This behavior is undocumented and Bison
     users should not rely upon it.  Assigning to YYVAL
     unconditionally makes the parser a bit smaller, and it avoids a
     GCC warning that YYVAL may be used uninitialized.  */
  yyval = yyvsp[1-yylen];


  YY_REDUCE_PRINT (yyn);
  switch (yyn)
    {
  case 2: /* programa: top_list main_decl  */
#line 532 "AnaliseSintatica/parser_minionese.y"
        { fprintf(stderr, "\033[1;36m[PARSER] Programa com funções + main\033[0m\n"); }
#line 1879 "AnaliseSintatica/parser_minionese.tab.c"
    break;

  case 3: /* programa: main_decl  */
#line 534 "AnaliseSintatica/parser_minionese.y"
        { fprintf(stderr, "\033[1;36m[PARSER] Programa contendo apenas main\033[0m\n"); }
#line 1885 "AnaliseSintatica/parser_minionese.tab.c"
    break;

  case 8: /* top_item: error TOK_STMT_END  */
#line 546 "AnaliseSintatica/parser_minionese.y"
        { yyerrok; yyclearin; }
#line 1891 "AnaliseSintatica/parser_minionese.tab.c"
    break;

  case 15: /* var_decl: TOK_KW_DECL type TOK_ID var_init_opt  */
#line 580 "AnaliseSintatica/parser_minionese.y"
        {
            if (tabela_declarar(escopo_atual, (yyvsp[-1].str), (yyvsp[-2].cat), yylineno) != 0) {
                registrar_erro(yylineno, "variável '%s' já declarada neste escopo", (yyvsp[-1].str));
            } else {
                /* Rastreia qual struct é usada por essa variável */
                if ((yyvsp[-2].cat) == TIPO_GELATO) {
                    /* Se struct_corrente foi rastreado pela regra type, use-o */
                    if (struct_corrente) {
                        registrar_var_struct((yyvsp[-1].str), struct_corrente);
                    } else {
                        /* Caso contrário, busca qual é a struct para essa variável */
                        /* (pode ser typedef de struct em type : TOK_ID) */
                        Simbolo *s = tabela_buscar(escopo_atual, (yyvsp[-1].str));
                        if (s && s->categoria == TIPO_GELATO) {
                            /* Procura no escopo por uma struct direta com esse tipo */
                            for (int i = 0; i < TAM_HASH; i++) {
                                for (Simbolo *sim = escopo_atual->entradas[i]; sim; sim = sim->proximo) {
                                    if (sim->categoria == TIPO_GELATO && sim->dados.campos != NULL) {
                                        registrar_var_struct((yyvsp[-1].str), sim->nome);
                                        break;
                                    }
                                }
                            }
                        }
                    }
                }
                
                if ((yyvsp[0].val).tem_assign) {
                    /* Verifica tipo apenas quando a expressão tem tipo concreto */
                    int tipo_ok = ((yyvsp[0].val).tipo == TIPO_INVALIDO || tipos_compativeis((yyvsp[-2].cat), (yyvsp[0].val).tipo));
                    if (!tipo_ok) {
                        registrar_erro(yylineno,
                            "variável '%s': tipo incompatível — declarada como '%s', "
                            "mas inicializada com '%s'",
                            (yyvsp[-1].str), enum_para_tipo((yyvsp[-2].cat)), enum_para_tipo((yyvsp[0].val).tipo));
                    }
                    /* Armazena valor literal se disponível (noo e exprs não armazenam) */
                    /* Pula atribuição e TAC se tipos incompatíveis — evita segfault */
                    if (tipo_ok) {
                        if ((yyvsp[0].val).tem_valor)
                            atribuir_se_concreto((yyvsp[-1].str), (yyvsp[-2].cat), (yyvsp[0].val));
                        emitir(IC_ASSIGN, (yyvsp[-1].str), (yyvsp[0].val).lugar, "", "");
                    }
                    Simbolo *s = tabela_buscar(escopo_atual, (yyvsp[-1].str));
                    if (s) {
                        s->inicializado = 1;
                        /* Marca nulo explicitamente quando "muack noo" */
                        if ((yyvsp[0].val).tipo == TIPO_INVALIDO && !(yyvsp[0].val).tem_valor) s->nulo = 1;
                        else if ((yyvsp[0].val).tipo == TIPO_INVALIDO)              s->nulo = 1;
                    }
                }
                fprintf(stderr, "\033[1;32m Variável declarada: %s (%s)\033[0m\n",
                        (yyvsp[-1].str), enum_para_tipo((yyvsp[-2].cat)));
            }
        }
#line 1951 "AnaliseSintatica/parser_minionese.tab.c"
    break;

  case 16: /* var_init_opt: %empty  */
#line 639 "AnaliseSintatica/parser_minionese.y"
        {
            (yyval.val).tipo       = TIPO_INVALIDO;
            (yyval.val).tem_valor  = 0;
            (yyval.val).tem_assign = 0;   /* Bug 5: sem "muack" → não há atribuição */
            (yyval.val).v.ival     = 0;
        }
#line 1962 "AnaliseSintatica/parser_minionese.tab.c"
    break;

  case 17: /* var_init_opt: TOK_KW_ASSIGN expr  */
#line 646 "AnaliseSintatica/parser_minionese.y"
        {
            (yyval.val) = (yyvsp[0].val);
            (yyval.val).tem_assign = 1;   /* Bug 5: houve "muack EXPR", mesmo sem literal */
        }
#line 1971 "AnaliseSintatica/parser_minionese.tab.c"
    break;

  case 18: /* const_decl: TOK_KW_CONST type TOK_ID TOK_KW_ASSIGN expr  */
#line 655 "AnaliseSintatica/parser_minionese.y"
        {
            if ((yyvsp[0].val).tipo != TIPO_INVALIDO && !tipos_compativeis((yyvsp[-3].cat), (yyvsp[0].val).tipo)) {
                registrar_erro(yylineno,
                    "constante '%s': tipo incompatível — declarada como '%s', "
                    "mas inicializada com '%s'",
                    (yyvsp[-2].str), enum_para_tipo((yyvsp[-3].cat)), enum_para_tipo((yyvsp[0].val).tipo));
            }
            if (tabela_declarar(escopo_atual, (yyvsp[-2].str), (yyvsp[-3].cat), yylineno) == 0) {
                Simbolo *s = tabela_buscar(escopo_atual, (yyvsp[-2].str));
                if (s) {
                    s->inicializado = 1;
                    atribuir_se_concreto((yyvsp[-2].str), (yyvsp[-3].cat), (yyvsp[0].val));
                    emitir(IC_ASSIGN, (yyvsp[-2].str), (yyvsp[0].val).lugar, "", "");
                    s->constante    = 1;
                }
                fprintf(stderr, "\033[1;35m Constante declarada: %s (%s)\033[0m\n",
                        (yyvsp[-2].str), enum_para_tipo((yyvsp[-3].cat)));
            } else {
                registrar_erro(yylineno, "constante '%s' já declarada", (yyvsp[-2].str));
            }
        }
#line 1997 "AnaliseSintatica/parser_minionese.tab.c"
    break;

  case 19: /* array_decl: TOK_KW_ARRAY type TOK_ID TOK_BRACKET_OPEN TOK_LIT_INT TOK_BRACKET_CLOSE  */
#line 687 "AnaliseSintatica/parser_minionese.y"
        {
            int tam = atoi((yyvsp[-1].str));
            if (tam <= 0) {
                registrar_aviso(yylineno, "vetor '%s' declarado com tamanho %d", (yyvsp[-3].str), tam);
            }
            if (tabela_declarar(escopo_atual, (yyvsp[-3].str), TIPO_TROPA, yylineno) == 0) {
                tabela_inicializar_vetor(escopo_atual, (yyvsp[-3].str), tam, (yyvsp[-4].cat), yylineno);
                fprintf(stderr, "\033[1;32m Vetor declarado: %s[%d] de %s\033[0m\n",
                        (yyvsp[-3].str), tam, enum_para_tipo((yyvsp[-4].cat)));
            } else {
                registrar_erro(yylineno, "vetor '%s' já declarado", (yyvsp[-3].str));
            }
        }
#line 2015 "AnaliseSintatica/parser_minionese.tab.c"
    break;

  case 20: /* $@1: %empty  */
#line 702 "AnaliseSintatica/parser_minionese.y"
        { n_elems_init = 0; }
#line 2021 "AnaliseSintatica/parser_minionese.tab.c"
    break;

  case 21: /* array_decl: TOK_KW_ARRAY type TOK_ID TOK_BRACKET_OPEN TOK_LIT_INT TOK_BRACKET_CLOSE TOK_KW_ASSIGN $@1 TOK_PIPE elem_list TOK_PIPE  */
#line 704 "AnaliseSintatica/parser_minionese.y"
        {
            int tam = atoi((yyvsp[-6].str));
            if (tabela_declarar(escopo_atual, (yyvsp[-8].str), TIPO_TROPA, yylineno) == 0) {
                tabela_inicializar_vetor(escopo_atual, (yyvsp[-8].str), tam, (yyvsp[-9].cat), yylineno);

                /* Bug 1: atribui cada elemento coletado pelo tipo correto */
                for (int i = 0; i < n_elems_init && i < tam; i++) {
                    ValSem vs = elems_init[i];
                    if (!vs.tem_valor) continue;
                    if (vs.tipo != TIPO_INVALIDO && !tipos_compativeis((yyvsp[-9].cat), vs.tipo)) {
                        registrar_erro(yylineno,
                            "vetor '%s': elemento %d tem tipo incompatível — "
                            "esperado '%s', encontrado '%s'",
                            (yyvsp[-8].str), i, enum_para_tipo((yyvsp[-9].cat)), enum_para_tipo(vs.tipo));
                        continue; /* pula a atribuição para não corromper memória */
                    }

                    void      *ptr = NULL;
                    int        vi;
                    long long  vl;
                    short      vs2;
                    float      vf;
                    double     vd;
                    char       vc;

                    switch ((yyvsp[-9].cat)) {
                        case TIPO_STUART:
                            vi  = (int)vs.v.ival; ptr = &vi;  break;
                        case TIPO_KEVIN:
                            vl  = vs.v.ival;      ptr = &vl;  break;
                        case TIPO_BOB:
                            vs2 = (short)vs.v.ival; ptr = &vs2; break;
                        case TIPO_WII:
                            vf  = (float)vs.v.dval; ptr = &vf; break;
                        case TIPO_WIIII:
                            vd  = vs.v.dval;      ptr = &vd;  break;
                        case TIPO_MOODI:
                            vc  = (char)vs.v.ival; ptr = &vc;  break;
                        case TIPO_BLABLABLA:
                            ptr = vs.v.sval;                   break;
                        default:
                            break;
                    }

                    if (ptr)
                        tabela_atribuir_elemento_vetor(escopo_atual, (yyvsp[-8].str), i, ptr, yylineno);
                }

                Simbolo *sv = tabela_buscar(escopo_atual, (yyvsp[-8].str));
                if (sv) sv->inicializado = 1;

                fprintf(stderr,
                    "\033[1;32m Vetor declarado com inicialização: %s[%d] de %s\033[0m\n",
                    (yyvsp[-8].str), tam, enum_para_tipo((yyvsp[-9].cat)));
            } else {
                registrar_erro(yylineno, "vetor '%s' já declarado", (yyvsp[-8].str));
            }
            n_elems_init = 0;   /* limpa para próximo uso */
        }
#line 2085 "AnaliseSintatica/parser_minionese.tab.c"
    break;

  case 22: /* elem_list: expr  */
#line 772 "AnaliseSintatica/parser_minionese.y"
        {
            if (n_elems_init < MAX_ELEM_INIT)
                elems_init[n_elems_init++] = (yyvsp[0].val);
        }
#line 2094 "AnaliseSintatica/parser_minionese.tab.c"
    break;

  case 23: /* elem_list: elem_list TOK_SEP expr  */
#line 777 "AnaliseSintatica/parser_minionese.y"
        {
            if (n_elems_init < MAX_ELEM_INIT)
                elems_init[n_elems_init++] = (yyvsp[0].val);
        }
#line 2103 "AnaliseSintatica/parser_minionese.tab.c"
    break;

  case 24: /* $@2: %empty  */
#line 786 "AnaliseSintatica/parser_minionese.y"
        { n_campos_temp = 0; }
#line 2109 "AnaliseSintatica/parser_minionese.tab.c"
    break;

  case 25: /* struct_decl: TOK_KW_TYPEDEF TOK_KW_STRUCT TOK_BLOCK_OPEN $@2 struct_fields TOK_BLOCK_CLOSE TOK_ID  */
#line 788 "AnaliseSintatica/parser_minionese.y"
        {
            if (tabela_declarar(escopo_atual, (yyvsp[0].str), TIPO_GELATO, yylineno) == 0) {
                for (int i = 0; i < n_campos_temp; i++) {
                    int r = tabela_adicionar_campo_gelato(
                                escopo_atual, (yyvsp[0].str),
                                campos_temp[i].nome,
                                campos_temp[i].tipo,
                                campos_temp[i].linha);
                    if (r != 0) {
                        registrar_erro(campos_temp[i].linha,
                            "campo '%s' duplicado na struct '%s'",
                            campos_temp[i].nome, (yyvsp[0].str));
                    }
                }
                fprintf(stderr, "\033[1;34m Struct definida: %s (%d campo(s))\033[0m\n",
                        (yyvsp[0].str), n_campos_temp);
            } else {
                registrar_erro(yylineno, "struct '%s' já declarada", (yyvsp[0].str));
            }
            n_campos_temp = 0;
        }
#line 2135 "AnaliseSintatica/parser_minionese.tab.c"
    break;

  case 28: /* struct_field: TOK_KW_DECL type TOK_ID TOK_STMT_END  */
#line 818 "AnaliseSintatica/parser_minionese.y"
        {
            if (n_campos_temp < MAX_CAMPOS_STRUCT) {
                strncpy(campos_temp[n_campos_temp].nome, (yyvsp[-1].str),
                        sizeof(campos_temp[0].nome) - 1);
                campos_temp[n_campos_temp].nome[sizeof(campos_temp[0].nome)-1] = '\0';
                campos_temp[n_campos_temp].tipo  = (yyvsp[-2].cat);
                campos_temp[n_campos_temp].linha = yylineno;
                n_campos_temp++;
            } else {
                registrar_aviso(yylineno, "struct com mais de %d campos — ignorando '%s'",
                                MAX_CAMPOS_STRUCT, (yyvsp[-1].str));
            }
            fprintf(stderr, "\033[1;34m   Campo de struct: %s (%s)\033[0m\n",
                    (yyvsp[-1].str), enum_para_tipo((yyvsp[-2].cat)));
        }
#line 2155 "AnaliseSintatica/parser_minionese.tab.c"
    break;

  case 29: /* $@3: %empty  */
#line 838 "AnaliseSintatica/parser_minionese.y"
        {
            if (tabela_declarar(escopo_atual, (yyvsp[0].str), TIPO_ENUM, yylineno) == 0) {
                enum_corrente = (yyvsp[0].str);
                enum_idx      = 0;
                fprintf(stderr, "\033[1;33m Enum declarado: %s\033[0m\n", (yyvsp[0].str));
            } else {
                registrar_erro(yylineno, "enum '%s' já declarado", (yyvsp[0].str));
                enum_corrente = NULL;
            }
        }
#line 2170 "AnaliseSintatica/parser_minionese.tab.c"
    break;

  case 30: /* enum_decl: TOK_KW_ENUM TOK_ID $@3 TOK_BLOCK_OPEN enum_fields TOK_BLOCK_CLOSE  */
#line 849 "AnaliseSintatica/parser_minionese.y"
        {
            fprintf(stderr, "\033[1;33m Enum '%s' finalizado\033[0m\n",
                    enum_corrente ? enum_corrente : "?");
            enum_corrente = NULL;
            enum_idx      = 0;
        }
#line 2181 "AnaliseSintatica/parser_minionese.tab.c"
    break;

  case 33: /* enum_field: TOK_ID  */
#line 864 "AnaliseSintatica/parser_minionese.y"
        {
            if (enum_corrente) {
                if (tabela_adicionar_valor_enum(
                        escopo_atual, enum_corrente, (yyvsp[0].str), enum_idx, yylineno) != 0) {
                    registrar_erro(yylineno,
                        "valor '%s' duplicado no enum '%s'", (yyvsp[0].str), enum_corrente);
                }
                fprintf(stderr, "\033[1;33m   Valor enum: %s = %d\033[0m\n",
                        (yyvsp[0].str), enum_idx);
                enum_idx++;
            }
        }
#line 2198 "AnaliseSintatica/parser_minionese.tab.c"
    break;

  case 34: /* enum_field: TOK_ID TOK_KW_ASSIGN TOK_LIT_INT  */
#line 877 "AnaliseSintatica/parser_minionese.y"
        {
            int val = atoi((yyvsp[0].str));
            if (enum_corrente) {
                enum_idx = val;
                if (tabela_adicionar_valor_enum(
                        escopo_atual, enum_corrente, (yyvsp[-2].str), enum_idx, yylineno) != 0) {
                    registrar_erro(yylineno,
                        "valor '%s' duplicado no enum '%s'", (yyvsp[-2].str), enum_corrente);
                }
                fprintf(stderr, "\033[1;33m   Valor enum: %s = %d (explícito)\033[0m\n",
                        (yyvsp[-2].str), enum_idx);
                enum_idx++;
            }
        }
#line 2217 "AnaliseSintatica/parser_minionese.tab.c"
    break;

  case 35: /* typedef_decl: TOK_KW_TYPEDEF primitive_type TOK_ID  */
#line 896 "AnaliseSintatica/parser_minionese.y"
        {
            if (tabela_declarar_typedef(escopo_atual, (yyvsp[0].str), (yyvsp[-1].cat), NULL, yylineno) == 0) {
                fprintf(stderr, "\033[0;37m Typedef: %s -> %s\033[0m\n",
                        (yyvsp[0].str), enum_para_tipo((yyvsp[-1].cat)));
            } else {
                registrar_erro(yylineno, "typedef '%s' já declarado", (yyvsp[0].str));
            }
        }
#line 2230 "AnaliseSintatica/parser_minionese.tab.c"
    break;

  case 36: /* typedef_decl: TOK_KW_TYPEDEF TOK_ID TOK_ID  */
#line 905 "AnaliseSintatica/parser_minionese.y"
        {
            /* Procura por typedef de struct ou struct direta */
            Simbolo *alvo = tabela_resolver_gelato(escopo_atual, (yyvsp[-1].str));  /* procura por typedef primeiro */
            if (!alvo) {
                /* Se não for typedef, procura por struct direta */
                alvo = tabela_buscar_hierarquica(escopo_atual, (yyvsp[-1].str));
                if (alvo && alvo->categoria != TIPO_GELATO) {
                    alvo = NULL;  /* encontrou símbolo mas não é struct */
                }
            }
            
            CategoriaSimbolo cat = alvo ? TIPO_GELATO : TIPO_INVALIDO;
            if (cat == TIPO_INVALIDO) {
                registrar_erro(yylineno,
                    "tipo '%s' não encontrado para typedef", (yyvsp[-1].str));
            } else if (tabela_declarar_typedef(escopo_atual, (yyvsp[0].str), cat, alvo, yylineno) == 0) {
                fprintf(stderr, "\033[0;37m Typedef customizado: %s -> %s\033[0m\n",
                        (yyvsp[0].str), (yyvsp[-1].str));
            } else {
                registrar_erro(yylineno, "typedef '%s' já declarado", (yyvsp[0].str));
            }
        }
#line 2257 "AnaliseSintatica/parser_minionese.tab.c"
    break;

  case 37: /* primitive_type: TOK_TYPE_INT  */
#line 931 "AnaliseSintatica/parser_minionese.y"
                      { (yyval.cat) = TIPO_STUART;    }
#line 2263 "AnaliseSintatica/parser_minionese.tab.c"
    break;

  case 38: /* primitive_type: TOK_TYPE_LONG  */
#line 932 "AnaliseSintatica/parser_minionese.y"
                      { (yyval.cat) = TIPO_KEVIN;     }
#line 2269 "AnaliseSintatica/parser_minionese.tab.c"
    break;

  case 39: /* primitive_type: TOK_TYPE_SHORT  */
#line 933 "AnaliseSintatica/parser_minionese.y"
                      { (yyval.cat) = TIPO_BOB;       }
#line 2275 "AnaliseSintatica/parser_minionese.tab.c"
    break;

  case 40: /* primitive_type: TOK_TYPE_FLOAT  */
#line 934 "AnaliseSintatica/parser_minionese.y"
                      { (yyval.cat) = TIPO_WII;       }
#line 2281 "AnaliseSintatica/parser_minionese.tab.c"
    break;

  case 41: /* primitive_type: TOK_TYPE_DOUBLE  */
#line 935 "AnaliseSintatica/parser_minionese.y"
                      { (yyval.cat) = TIPO_WIIII;     }
#line 2287 "AnaliseSintatica/parser_minionese.tab.c"
    break;

  case 42: /* primitive_type: TOK_TYPE_BOOL  */
#line 936 "AnaliseSintatica/parser_minionese.y"
                      { (yyval.cat) = TIPO_MOODI;     }
#line 2293 "AnaliseSintatica/parser_minionese.tab.c"
    break;

  case 43: /* primitive_type: TOK_TYPE_STRING  */
#line 937 "AnaliseSintatica/parser_minionese.y"
                      { (yyval.cat) = TIPO_BLABLABLA; }
#line 2299 "AnaliseSintatica/parser_minionese.tab.c"
    break;

  case 44: /* type: primitive_type  */
#line 943 "AnaliseSintatica/parser_minionese.y"
        {
            (yyval.cat) = (yyvsp[0].cat);
            struct_corrente = NULL;
        }
#line 2308 "AnaliseSintatica/parser_minionese.tab.c"
    break;

  case 45: /* type: TOK_KW_STRUCT TOK_ID  */
#line 948 "AnaliseSintatica/parser_minionese.y"
        {
            Simbolo *s = tabela_buscar_hierarquica(escopo_atual, (yyvsp[0].str));
            if (s && s->categoria == TIPO_GELATO) {
                (yyval.cat) = TIPO_GELATO;
                struct_corrente = (yyvsp[0].str);
            } else {
                (yyval.cat) = TIPO_INVALIDO;
                struct_corrente = NULL;
                registrar_erro(yylineno, "struct '%s' não declarada", (yyvsp[0].str));
            }
        }
#line 2324 "AnaliseSintatica/parser_minionese.tab.c"
    break;

  case 46: /* type: TOK_KW_ENUM TOK_ID  */
#line 960 "AnaliseSintatica/parser_minionese.y"
        {
            Simbolo *s = tabela_buscar_hierarquica(escopo_atual, (yyvsp[0].str));
            if (s && s->categoria == TIPO_ENUM) {
                (yyval.cat) = TIPO_ENUM;
            } else {
                (yyval.cat) = TIPO_INVALIDO;
                registrar_erro(yylineno, "enum '%s' não declarado", (yyvsp[0].str));
            }
            struct_corrente = NULL;
        }
#line 2339 "AnaliseSintatica/parser_minionese.tab.c"
    break;

  case 47: /* type: TOK_ID  */
#line 971 "AnaliseSintatica/parser_minionese.y"
        {
            Simbolo *s = tabela_buscar_hierarquica(escopo_atual, (yyvsp[0].str));
            if (s && s->categoria == TIPO_TYPEDEF) {
                (yyval.cat) = s->dados.td.tipo_alvo;
                if ((yyval.cat) == TIPO_GELATO && s->dados.td.simbolo_alvo) {
                    struct_corrente = s->dados.td.simbolo_alvo->nome;
                } else {
                    struct_corrente = NULL;
                }
            } else if (s && s->categoria == TIPO_GELATO) {
                (yyval.cat) = TIPO_GELATO;
                struct_corrente = (yyvsp[0].str);
            } else {
                (yyval.cat) = TIPO_INVALIDO;
                struct_corrente = NULL;
                registrar_erro(yylineno, "tipo '%s' não reconhecido", (yyvsp[0].str));
            }
        }
#line 2362 "AnaliseSintatica/parser_minionese.tab.c"
    break;

  case 48: /* $@4: %empty  */
#line 996 "AnaliseSintatica/parser_minionese.y"
        {
            if (tabela_declarar(escopo_atual, (yyvsp[0].str), TIPO_FUNCAO, yylineno) == 0) {
                func_corrente = (yyvsp[0].str);
                fprintf(stderr, "\033[1;36m Função declarada: %s\033[0m\n", (yyvsp[0].str));
                emitir(IC_LABEL, (yyvsp[0].str), "", "", "");
            } else {
                registrar_erro(yylineno, "função '%s' já declarada", (yyvsp[0].str));
                func_corrente = NULL;
            }
            criar_novo_escopo();
        }
#line 2378 "AnaliseSintatica/parser_minionese.tab.c"
    break;

  case 49: /* func_decl: TOK_KW_FUNC_DECL TOK_ID $@4 TOK_KW_PARAM params TOK_BLOCK_OPEN stmts TOK_BLOCK_CLOSE  */
#line 1009 "AnaliseSintatica/parser_minionese.y"
        {
            fprintf(stderr, "\033[1;36m Função '%s' processada\033[0m\n",
                    func_corrente ? func_corrente : "?");
            fechar_escopo();
            func_corrente = NULL;
        }
#line 2389 "AnaliseSintatica/parser_minionese.tab.c"
    break;

  case 50: /* return_opt: TOK_KW_RETURN expr TOK_STMT_END  */
#line 1019 "AnaliseSintatica/parser_minionese.y"
        {
            if (func_corrente) {
                CategoriaSimbolo ret_atual =
                    tabela_obter_tipo_retorno(escopo_atual->pai
                                              ? escopo_atual->pai
                                              : escopo_atual,
                                              func_corrente);
                if (ret_atual == TIPO_INVALIDO) {
                    tabela_definir_tipo_retorno(
                        escopo_atual->pai ? escopo_atual->pai : escopo_atual,
                        func_corrente, (yyvsp[-1].val).tipo, yylineno);
                } else if (!tipos_compativeis(ret_atual, (yyvsp[-1].val).tipo)) {
                    registrar_erro(yylineno,
                        "tipo de retorno incompatível em '%s': "
                        "esperado '%s', encontrado '%s'",
                        func_corrente,
                        enum_para_tipo(ret_atual),
                        enum_para_tipo((yyvsp[-1].val).tipo));
                }
            }
            emitir(IC_RETURN, "", (yyvsp[-1].val).lugar, "", "");
        }
#line 2416 "AnaliseSintatica/parser_minionese.tab.c"
    break;

  case 51: /* return_opt: TOK_KW_RETURN TOK_STMT_END  */
#line 1042 "AnaliseSintatica/parser_minionese.y"
        { emitir(IC_RETURN, "", "", "", ""); }
#line 2422 "AnaliseSintatica/parser_minionese.tab.c"
    break;

  case 56: /* param: TOK_KW_DECL type TOK_ID  */
#line 1062 "AnaliseSintatica/parser_minionese.y"
        {
            if (tabela_declarar(escopo_atual, (yyvsp[0].str), (yyvsp[-1].cat), yylineno) == 0) {
                Simbolo *p = tabela_buscar(escopo_atual, (yyvsp[0].str));
                if (p) {
                    p->inicializado = 1;
                    p->usado        = 1;
                }
                if (func_corrente && escopo_atual->pai) {
                    tabela_adicionar_param(
                        escopo_atual->pai, func_corrente, (yyvsp[0].str), (yyvsp[-1].cat), yylineno);
                }
                fprintf(stderr, "\033[1;32m   Parâmetro: %s (%s)\033[0m\n",
                        (yyvsp[0].str), enum_para_tipo((yyvsp[-1].cat)));
            } else {
                registrar_erro(yylineno,
                    "parâmetro '%s' já declarado neste escopo", (yyvsp[0].str));
            }
        }
#line 2445 "AnaliseSintatica/parser_minionese.tab.c"
    break;

  case 57: /* param: TOK_KW_DECL type TOK_ID TOK_KW_ASSIGN expr  */
#line 1081 "AnaliseSintatica/parser_minionese.y"
        {
            if (!tipos_compativeis((yyvsp[-3].cat), (yyvsp[0].val).tipo)) {
                registrar_erro(yylineno,
                    "parâmetro '%s': valor padrão incompatível — "
                    "declarado como '%s', padrão é '%s'",
                    (yyvsp[-2].str), enum_para_tipo((yyvsp[-3].cat)), enum_para_tipo((yyvsp[0].val).tipo));
            }
            if (tabela_declarar(escopo_atual, (yyvsp[-2].str), (yyvsp[-3].cat), yylineno) == 0) {
                Simbolo *p = tabela_buscar(escopo_atual, (yyvsp[-2].str));
                if (p) {
                    p->inicializado = 1;
                    p->usado        = 1;
                    atribuir_se_concreto((yyvsp[-2].str), (yyvsp[-3].cat), (yyvsp[0].val));
                }
                if (func_corrente && escopo_atual->pai) {
                    tabela_adicionar_param(
                        escopo_atual->pai, func_corrente, (yyvsp[-2].str), (yyvsp[-3].cat), yylineno);
                }
                fprintf(stderr,
                    "\033[1;32m   Parâmetro com padrão: %s (%s)\033[0m\n",
                    (yyvsp[-2].str), enum_para_tipo((yyvsp[-3].cat)));
            } else {
                registrar_erro(yylineno,
                    "parâmetro '%s' já declarado neste escopo", (yyvsp[-2].str));
            }
        }
#line 2476 "AnaliseSintatica/parser_minionese.tab.c"
    break;

  case 58: /* $@5: %empty  */
#line 1112 "AnaliseSintatica/parser_minionese.y"
        { 
            num_args_atual = 0;
            func_chamada_atual = (yyvsp[-2].str);
        }
#line 2485 "AnaliseSintatica/parser_minionese.tab.c"
    break;

  case 59: /* func_call_expr: TOK_KW_CALL TOK_ID TOK_KW_PARAM TOK_PIPE $@5 args TOK_PIPE  */
#line 1117 "AnaliseSintatica/parser_minionese.y"
        {
            Simbolo *f = tabela_buscar_hierarquica(escopo_atual, (yyvsp[-5].str));
            if (!f) {
                registrar_erro(yylineno, "função '%s' não declarada", (yyvsp[-5].str));
                (yyval.val).tipo = TIPO_INVALIDO;
            } else if (f->categoria != TIPO_FUNCAO) {
                registrar_erro(yylineno, "'%s' não é uma função", (yyvsp[-5].str));
                (yyval.val).tipo = TIPO_INVALIDO;
            } else {
                if (num_args_atual != f->dados.func.n_params) {
                    registrar_erro(yylineno,
                        "chamada a '%s': esperado %d argumento(s), "
                        "recebido %d",
                        (yyvsp[-5].str), f->dados.func.n_params, num_args_atual);
                }
                (yyval.val).tipo = (f->dados.func.tipo_retorno != NULL)
                        ? *f->dados.func.tipo_retorno
                        : TIPO_INVALIDO;
                f->usado = 1;
                fprintf(stderr,
                    "\033[0;37m Chamada de função: %s(%d arg(s))\033[0m\n",
                    (yyvsp[-5].str), num_args_atual);
            }
            char *t = novo_temp();
            char buf_args[32];
            snprintf(buf_args, sizeof(buf_args), "%d", num_args_atual);
            emitir(IC_CALL, t, (yyvsp[-5].str), "", buf_args);
            (yyval.val).tem_valor  = 0;
            (yyval.val).tem_assign = 0;
            (yyval.val).v.ival     = 0;
            snprintf((yyval.val).lugar, LUGAR_MAX, "%s", t);
            num_args_atual    = 0;
            func_chamada_atual = NULL;
        }
#line 2524 "AnaliseSintatica/parser_minionese.tab.c"
    break;

  case 64: /* arg: expr  */
#line 1165 "AnaliseSintatica/parser_minionese.y"
        {
            if (func_chamada_atual) {
                Simbolo *f = tabela_buscar_hierarquica(escopo_atual, func_chamada_atual);
                if (f && f->categoria == TIPO_FUNCAO &&
                    num_args_atual < f->dados.func.n_params) {
                    /* percorre a lista encadeada até o índice correto */
                    Simbolo *p = f->dados.func.params;
                    for (int i = 0; i < num_args_atual && p != NULL; i++)
                        p = p->proximo;
                    if (p && (yyvsp[0].val).tipo != TIPO_INVALIDO &&
                        !tipos_compativeis(p->categoria, (yyvsp[0].val).tipo)) {
                        registrar_erro(yylineno,
                            "argumento %d de '%s': esperado '%s', recebido '%s'",
                            num_args_atual + 1,
                            func_chamada_atual,
                            enum_para_tipo(p->categoria),
                            enum_para_tipo((yyvsp[0].val).tipo));
                    }
                }
            }
            emitir(IC_PARAM, "", (yyvsp[0].val).lugar, "", "");
            num_args_atual++;
        }
#line 2552 "AnaliseSintatica/parser_minionese.tab.c"
    break;

  case 65: /* $@6: %empty  */
#line 1195 "AnaliseSintatica/parser_minionese.y"
        { criar_novo_escopo(); }
#line 2558 "AnaliseSintatica/parser_minionese.tab.c"
    break;

  case 66: /* main_decl: TOK_KW_MAIN TOK_BLOCK_OPEN $@6 stmts TOK_BLOCK_CLOSE  */
#line 1197 "AnaliseSintatica/parser_minionese.y"
        {
            fprintf(stderr, "\033[1;32m Bloco main encerrado\033[0m\n");
            fechar_escopo();
        }
#line 2567 "AnaliseSintatica/parser_minionese.tab.c"
    break;

  case 68: /* stmts: stmts stmt  */
#line 1210 "AnaliseSintatica/parser_minionese.y"
        { record_stmt(); }
#line 2573 "AnaliseSintatica/parser_minionese.tab.c"
    break;

  case 77: /* stmt: TOK_ID TOK_OP_INC TOK_STMT_END  */
#line 1229 "AnaliseSintatica/parser_minionese.y"
        {
            Simbolo *v = tabela_buscar_hierarquica(escopo_atual, (yyvsp[-2].str));
            if (!v) {
                registrar_erro(yylineno, "variável '%s' não declarada", (yyvsp[-2].str));
            } else if (v->constante) {
                registrar_erro(yylineno,
                    "'%s' é constante e não pode ser incrementada", (yyvsp[-2].str));
            } else {
                aplicar_inc_dec((yyvsp[-2].str), +1, yylineno);
                emitir(IC_BINOP, (yyvsp[-2].str), (yyvsp[-2].str), "+", "1");
                fprintf(stderr, "\033[0;35m Incremento: %s\033[0m\n", (yyvsp[-2].str));
            }
        }
#line 2591 "AnaliseSintatica/parser_minionese.tab.c"
    break;

  case 78: /* stmt: TOK_ID TOK_OP_DEC TOK_STMT_END  */
#line 1243 "AnaliseSintatica/parser_minionese.y"
        {
            Simbolo *v = tabela_buscar_hierarquica(escopo_atual, (yyvsp[-2].str));
            if (!v) {
                registrar_erro(yylineno, "variável '%s' não declarada", (yyvsp[-2].str));
            } else if (v->constante) {
                registrar_erro(yylineno,
                    "'%s' é constante e não pode ser decrementada", (yyvsp[-2].str));
            } else {
                aplicar_inc_dec((yyvsp[-2].str), -1, yylineno);
                emitir(IC_BINOP, (yyvsp[-2].str), (yyvsp[-2].str), "-", "1");
                fprintf(stderr, "\033[0;35m Decremento: %s\033[0m\n", (yyvsp[-2].str));
            }
        }
#line 2609 "AnaliseSintatica/parser_minionese.tab.c"
    break;

  case 80: /* stmt: error TOK_STMT_END  */
#line 1258 "AnaliseSintatica/parser_minionese.y"
        { yyerrok; yyclearin; }
#line 2615 "AnaliseSintatica/parser_minionese.tab.c"
    break;

  case 81: /* break_stmt: TOK_KW_BREAK TOK_STMT_END  */
#line 1264 "AnaliseSintatica/parser_minionese.y"
        {
            if (loop_depth == 0)
                registrar_erro(yylineno, "break (stopa) fora de loop");
            else
                fprintf(stderr, "\033[0;33m break (stopa)\033[0m\n");
        }
#line 2626 "AnaliseSintatica/parser_minionese.tab.c"
    break;

  case 82: /* assign_stmt: TOK_ID TOK_KW_ASSIGN expr TOK_STMT_END  */
#line 1275 "AnaliseSintatica/parser_minionese.y"
        {
            Simbolo *v = tabela_buscar_hierarquica(escopo_atual, (yyvsp[-3].str));
            if (!v) {
                registrar_erro(yylineno, "variável '%s' não declarada", (yyvsp[-3].str));
            } else if (v->constante) {
                registrar_erro(yylineno,
                    "'%s' é constante e não pode ser reatribuída", (yyvsp[-3].str));
            } else if ((yyvsp[-1].val).tipo != TIPO_INVALIDO && !tipos_compativeis(v->categoria, (yyvsp[-1].val).tipo)) {
                registrar_erro(yylineno,
                    "atribuição incompatível: '%s' é '%s', expressão é '%s'",
                    (yyvsp[-3].str), enum_para_tipo(v->categoria), enum_para_tipo((yyvsp[-1].val).tipo));
            } else {
                atribuir_se_concreto((yyvsp[-3].str), v->categoria, (yyvsp[-1].val));
                emitir(IC_ASSIGN, (yyvsp[-3].str), (yyvsp[-1].val).lugar, "", "");
                v->inicializado = 1;
                v->usado        = 1;
                if ((yyvsp[-1].val).tipo == TIPO_INVALIDO) v->nulo = 1;
                fprintf(stderr, "\033[0;35m Atribuição: %s\033[0m\n", (yyvsp[-3].str));
            }
        }
#line 2651 "AnaliseSintatica/parser_minionese.tab.c"
    break;

  case 83: /* assign_stmt: TOK_ID TOK_BRACKET_OPEN expr TOK_BRACKET_CLOSE TOK_KW_ASSIGN expr TOK_STMT_END  */
#line 1296 "AnaliseSintatica/parser_minionese.y"
        {
            Simbolo *v = tabela_buscar_hierarquica(escopo_atual, (yyvsp[-6].str));
            if (!v) {
                registrar_erro(yylineno, "vetor '%s' não declarado", (yyvsp[-6].str));
            } else if (v->categoria != TIPO_TROPA) {
                registrar_erro(yylineno, "'%s' não é um vetor", (yyvsp[-6].str));
            } else {
               if ((yyvsp[-4].val).tem_valor &&
                    ((yyvsp[-4].val).tipo == TIPO_STUART || (yyvsp[-4].val).tipo == TIPO_KEVIN || (yyvsp[-4].val).tipo == TIPO_BOB)) {
                    if ((yyvsp[-4].val).v.ival < 0) {
                        registrar_erro(yylineno,
                            "índice negativo em '%s[%lld]'",
                            (yyvsp[-6].str), (yyvsp[-4].val).v.ival);
                    } else if ((yyvsp[-4].val).v.ival >= v->dados.tropa.tamanho) {
                        registrar_erro(yylineno,
                            "índice %lld fora dos limites em '%s[%d]'",
                            (yyvsp[-4].val).v.ival, (yyvsp[-6].str), v->dados.tropa.tamanho);
                    }
                }
                if ((yyvsp[-1].val).tipo != TIPO_INVALIDO &&
                    !tipos_compativeis(v->dados.tropa.tipo_elemento, (yyvsp[-1].val).tipo)) {
                    registrar_erro(yylineno,
                        "atribuição em '%s[...]': elemento é '%s', "
                        "expressão é '%s'",
                        (yyvsp[-6].str),
                        enum_para_tipo(v->dados.tropa.tipo_elemento),
                        enum_para_tipo((yyvsp[-1].val).tipo));
                }
                if ((yyvsp[-4].val).tipo != TIPO_STUART && (yyvsp[-4].val).tipo != TIPO_KEVIN &&
                    (yyvsp[-4].val).tipo != TIPO_BOB   && (yyvsp[-4].val).tipo != TIPO_INVALIDO) {
                    registrar_erro(yylineno,
                        "índice de '%s[...]' não é inteiro (é '%s')",
                        (yyvsp[-6].str), enum_para_tipo((yyvsp[-4].val).tipo));
                }
                v->usado = 1;
                emitir(IC_INDEX_W, (yyvsp[-6].str), (yyvsp[-4].val).lugar, "", (yyvsp[-1].val).lugar);
                fprintf(stderr, "\033[0;35m Atribuição em vetor: %s[...]\033[0m\n", (yyvsp[-6].str));
            }
        }
#line 2695 "AnaliseSintatica/parser_minionese.tab.c"
    break;

  case 84: /* if_head: TOK_KW_IF expr  */
#line 1340 "AnaliseSintatica/parser_minionese.y"
        {
            tipo_cond_atual = (yyvsp[0].val).tipo;
            label_fim_if_atual[0] = '\0';
            char *Lf = novo_label();
            snprintf(label_else_atual, LUGAR_MAX, "%s", Lf);
            emitir(IC_IF_GOTO, Lf, (yyvsp[0].val).lugar, "", "");
        }
#line 2707 "AnaliseSintatica/parser_minionese.tab.c"
    break;

  case 85: /* if_stmt: if_head if_body  */
#line 1351 "AnaliseSintatica/parser_minionese.y"
        {
            emitir(IC_LABEL, label_fim_if_atual, "", "", "");
            fprintf(stderr, "\033[0;36m if simples processado\033[0m\n");
        }
#line 2716 "AnaliseSintatica/parser_minionese.tab.c"
    break;

  case 86: /* if_stmt: if_head if_body elif_list  */
#line 1356 "AnaliseSintatica/parser_minionese.y"
        {
            emitir(IC_LABEL, label_fim_if_atual, "", "", "");
            fprintf(stderr, "\033[0;36m if com elif(s) processado\033[0m\n");
        }
#line 2725 "AnaliseSintatica/parser_minionese.tab.c"
    break;

  case 87: /* if_stmt: if_head if_body else_block  */
#line 1361 "AnaliseSintatica/parser_minionese.y"
        {
            emitir(IC_LABEL, label_fim_if_atual, "", "", "");
            fprintf(stderr, "\033[0;36m if com else processado\033[0m\n");
        }
#line 2734 "AnaliseSintatica/parser_minionese.tab.c"
    break;

  case 88: /* if_stmt: if_head if_body elif_list else_block  */
#line 1366 "AnaliseSintatica/parser_minionese.y"
        {
            emitir(IC_LABEL, label_fim_if_atual, "", "", "");
            fprintf(stderr, "\033[0;36m if com elif(s) e else processado\033[0m\n");
        }
#line 2743 "AnaliseSintatica/parser_minionese.tab.c"
    break;

  case 89: /* $@7: %empty  */
#line 1374 "AnaliseSintatica/parser_minionese.y"
        {
            verificar_condicao(tipo_cond_atual, yylineno);
            criar_novo_escopo();
            push_stmt_block();
        }
#line 2753 "AnaliseSintatica/parser_minionese.tab.c"
    break;

  case 90: /* if_body: TOK_BLOCK_OPEN $@7 stmts TOK_BLOCK_CLOSE  */
#line 1380 "AnaliseSintatica/parser_minionese.y"
        {
            int n = pop_stmt_block();
            if (n == 0) registrar_aviso(yylineno, "if com corpo vazio");
            fechar_escopo();
            if (label_fim_if_atual[0] == '\0') {
                char *Lfim = novo_label();
                snprintf(label_fim_if_atual, LUGAR_MAX, "%s", Lfim);
            }
            emitir(IC_GOTO, label_fim_if_atual, "", "", "");
            emitir(IC_LABEL, label_else_atual, "", "", "");
        }
#line 2769 "AnaliseSintatica/parser_minionese.tab.c"
    break;

  case 93: /* $@8: %empty  */
#line 1400 "AnaliseSintatica/parser_minionese.y"
        {
            tipo_cond_atual = (yyvsp[-1].val).tipo;
            verificar_condicao(tipo_cond_atual, yylineno);
            char *Lf = novo_label();
            emitir(IC_IF_GOTO, Lf, (yyvsp[-1].val).lugar, "", "");
            snprintf(label_else_atual, LUGAR_MAX, "%s", Lf);
            criar_novo_escopo();
            push_stmt_block();
        }
#line 2783 "AnaliseSintatica/parser_minionese.tab.c"
    break;

  case 94: /* elif_block: TOK_KW_ELIF expr TOK_BLOCK_OPEN $@8 stmts TOK_BLOCK_CLOSE  */
#line 1410 "AnaliseSintatica/parser_minionese.y"
        {
            int n = pop_stmt_block();
            if (n == 0) registrar_aviso(yylineno, "elif com corpo vazio");
            fechar_escopo();
            emitir(IC_GOTO, label_fim_if_atual, "", "", "");
            emitir(IC_LABEL, label_else_atual, "", "", "");
        }
#line 2795 "AnaliseSintatica/parser_minionese.tab.c"
    break;

  case 95: /* $@9: %empty  */
#line 1421 "AnaliseSintatica/parser_minionese.y"
        { criar_novo_escopo(); push_stmt_block(); }
#line 2801 "AnaliseSintatica/parser_minionese.tab.c"
    break;

  case 96: /* else_block: TOK_KW_ELSE TOK_BLOCK_OPEN $@9 stmts TOK_BLOCK_CLOSE  */
#line 1423 "AnaliseSintatica/parser_minionese.y"
        {
            int n = pop_stmt_block();
            if (n == 0) registrar_aviso(yylineno, "else com corpo vazio");
            fechar_escopo();
        }
#line 2811 "AnaliseSintatica/parser_minionese.tab.c"
    break;

  case 97: /* $@10: %empty  */
#line 1433 "AnaliseSintatica/parser_minionese.y"
        {
            tipo_cond_atual = (yyvsp[0].val).tipo;
            char *Linicio = novo_label();
            snprintf(label_while_inicio, LUGAR_MAX, "%s", Linicio);
            emitir(IC_LABEL, Linicio, "", "", "");
            char *Lfim = novo_label();
            snprintf(label_while_fim, LUGAR_MAX, "%s", Lfim);
            emitir(IC_IF_GOTO, Lfim, (yyvsp[0].val).lugar, "", "");
        }
#line 2825 "AnaliseSintatica/parser_minionese.tab.c"
    break;

  case 98: /* $@11: %empty  */
#line 1443 "AnaliseSintatica/parser_minionese.y"
        {
            verificar_condicao(tipo_cond_atual, yylineno);
            criar_novo_escopo();
            push_stmt_block();
            loop_depth++;
        }
#line 2836 "AnaliseSintatica/parser_minionese.tab.c"
    break;

  case 99: /* while_stmt: TOK_KW_WHILE expr $@10 TOK_BLOCK_OPEN $@11 stmts TOK_BLOCK_CLOSE  */
#line 1450 "AnaliseSintatica/parser_minionese.y"
        {
            int n = pop_stmt_block();
            fechar_escopo();
            if (n == 0) registrar_aviso(yylineno, "while com corpo vazio");
            loop_depth--;
            emitir(IC_GOTO, label_while_inicio, "", "", "");
            emitir(IC_LABEL, label_while_fim, "", "", "");
            fprintf(stderr, "\033[1;30m while processado\033[0m\n");
        }
#line 2850 "AnaliseSintatica/parser_minionese.tab.c"
    break;

  case 100: /* $@12: %empty  */
#line 1466 "AnaliseSintatica/parser_minionese.y"
        {
            int inicio = atoi((yyvsp[-5].str));
            int fim    = atoi((yyvsp[-3].str));
            int passo  = atoi((yyvsp[-1].str));
            char buf_inicio[32];
            char buf_fim[32];
            char buf_passo[32];
            snprintf(buf_inicio, sizeof(buf_inicio), "%d", inicio);
            snprintf(buf_fim, sizeof(buf_fim), "%d", fim);
            snprintf(buf_passo, sizeof(buf_passo), "%d", passo);
            if (passo == 0)
                registrar_aviso(yylineno, "for com passo 0 (loop infinito)");
            else if (inicio == fim)
                registrar_aviso(yylineno, "for com início igual ao fim (corpo nunca executa)");
            emitir(IC_ASSIGN, (yyvsp[-7].str), buf_inicio, "", "");
            criar_novo_escopo();
            push_stmt_block();
            loop_depth++;
            if (tabela_declarar(escopo_atual, (yyvsp[-7].str), TIPO_STUART, yylineno) == 0) {
                Simbolo *it = tabela_buscar(escopo_atual, (yyvsp[-7].str));
                if (it) {
                    it->inicializado = 1;
                    it->usado        = 1;
                }
            }
            char *Linicio = novo_label();
            char *Lfim    = novo_label();
            snprintf(label_for_inicio, LUGAR_MAX, "%s", Linicio);
            snprintf(label_for_fim,    LUGAR_MAX, "%s", Lfim);
            emitir(IC_LABEL, Linicio, "", "", "");
            char *tcond = novo_temp();
            const char *op_cond = (passo >= 0) ? "<" : "vector";
            emitir(IC_BINOP, tcond, (yyvsp[-7].str), op_cond, buf_fim);
            emitir(IC_IF_GOTO, Lfim, tcond, "", "");
        }
#line 2890 "AnaliseSintatica/parser_minionese.tab.c"
    break;

  case 101: /* for_stmt: TOK_KW_FOR TOK_ID TOK_OP_IN TOK_LIT_INT range_sep TOK_LIT_INT range_sep TOK_LIT_INT TOK_BLOCK_OPEN $@12 stmts TOK_BLOCK_CLOSE  */
#line 1502 "AnaliseSintatica/parser_minionese.y"
        {
            int n = pop_stmt_block();
            if (n == 0) registrar_aviso(yylineno, "for com corpo vazio");
            emitir(IC_BINOP, (yyvsp[-10].str), (yyvsp[-10].str), "+", (yyvsp[-4].str));
            emitir(IC_GOTO, label_for_inicio, "", "", "");
            emitir(IC_LABEL, label_for_fim, "", "", "");
            fprintf(stderr, "\033[1;30m for: %s em %s..%s (step %s)\033[0m\n",
                    (yyvsp[-10].str), (yyvsp[-8].str), (yyvsp[-6].str), (yyvsp[-4].str));
            fechar_escopo();
            loop_depth--;
        }
#line 2906 "AnaliseSintatica/parser_minionese.tab.c"
    break;

  case 104: /* $@13: %empty  */
#line 1524 "AnaliseSintatica/parser_minionese.y"
        {
            Simbolo *iter = tabela_buscar_hierarquica(escopo_atual, (yyvsp[-1].str));
            if (!iter) {
                registrar_erro(yylineno,
                    "'%s' não declarado para foreach", (yyvsp[-1].str));
            } else if (iter->categoria != TIPO_TROPA) {
                registrar_erro(yylineno,
                    "'%s' não é vetor para foreach", (yyvsp[-1].str));
            } else {
                iter->usado = 1;
            }
            criar_novo_escopo();
            push_stmt_block();
            loop_depth++;
            CategoriaSimbolo tipo_elem = (iter && iter->categoria == TIPO_TROPA)
                                         ? iter->dados.tropa.tipo_elemento
                                         : TIPO_INVALIDO;
            if (tipo_elem != TIPO_INVALIDO) {
                if (tabela_declarar(escopo_atual, (yyvsp[-3].str), tipo_elem, yylineno) == 0) {
                    Simbolo *el = tabela_buscar(escopo_atual, (yyvsp[-3].str));
                    if (el) {
                        el->inicializado = 1;
                        el->usado        = 1;
                    }
                }
            }
        }
#line 2938 "AnaliseSintatica/parser_minionese.tab.c"
    break;

  case 105: /* foreach_stmt: TOK_KW_FOREACH TOK_ID TOK_OP_IN TOK_ID TOK_BLOCK_OPEN $@13 stmts TOK_BLOCK_CLOSE  */
#line 1552 "AnaliseSintatica/parser_minionese.y"
        {
            int n = pop_stmt_block();
            if (n == 0) registrar_aviso(yylineno, "foreach com corpo vazio");
            fprintf(stderr, "\033[1;30m foreach: %s em %s\033[0m\n", (yyvsp[-6].str), (yyvsp[-4].str));
            fechar_escopo();
            loop_depth--;
        }
#line 2950 "AnaliseSintatica/parser_minionese.tab.c"
    break;

  case 106: /* expr: expr TOK_OP_OR expr  */
#line 1584 "AnaliseSintatica/parser_minionese.y"
        {
            if ((yyvsp[-2].val).tipo != TIPO_MOODI || (yyvsp[0].val).tipo != TIPO_MOODI)
                registrar_erro(yylineno, "operador 'silas' (or) exige operandos moodi");
            char *t = novo_temp();
            emitir(IC_BINOP, t, (yyvsp[-2].val).lugar, "||", (yyvsp[0].val).lugar);
            (yyval.val).tipo = TIPO_MOODI; (yyval.val).tem_assign = 0;
            if ((yyvsp[-2].val).tem_valor && (yyvsp[0].val).tem_valor) { /* ALTERADO: folding || */
                (yyval.val).tem_valor = 1;
                (yyval.val).v.ival = ((yyvsp[-2].val).v.ival || (yyvsp[0].val).v.ival) ? 1 : 0;
            } else { (yyval.val).tem_valor = 0; (yyval.val).v.ival = 0; }
            snprintf((yyval.val).lugar, LUGAR_MAX, "%s", t);
        }
#line 2967 "AnaliseSintatica/parser_minionese.tab.c"
    break;

  case 107: /* expr: expr TOK_OP_AND expr  */
#line 1597 "AnaliseSintatica/parser_minionese.y"
        {
            if ((yyvsp[-2].val).tipo != TIPO_MOODI || (yyvsp[0].val).tipo != TIPO_MOODI)
                registrar_erro(yylineno, "operador 'et' (and) exige operandos moodi");
            char *t = novo_temp();
            emitir(IC_BINOP, t, (yyvsp[-2].val).lugar, "&&", (yyvsp[0].val).lugar);
            (yyval.val).tipo = TIPO_MOODI; (yyval.val).tem_assign = 0;
            if ((yyvsp[-2].val).tem_valor && (yyvsp[0].val).tem_valor) { /* ALTERADO: folding && */
                (yyval.val).tem_valor = 1;
                (yyval.val).v.ival = ((yyvsp[-2].val).v.ival && (yyvsp[0].val).v.ival) ? 1 : 0;
            } else { (yyval.val).tem_valor = 0; (yyval.val).v.ival = 0; }
            snprintf((yyval.val).lugar, LUGAR_MAX, "%s", t);
        }
#line 2984 "AnaliseSintatica/parser_minionese.tab.c"
    break;

  case 108: /* expr: expr TOK_OP_IN expr  */
#line 1610 "AnaliseSintatica/parser_minionese.y"
        {
            char *t = novo_temp();
            emitir(IC_BINOP, t, (yyvsp[-2].val).lugar, "em", (yyvsp[0].val).lugar);
            (yyval.val).tipo = TIPO_MOODI; (yyval.val).tem_assign = 0;
            (yyval.val).tem_valor = 0; (yyval.val).v.ival = 0; /* sem folding para 'em' (range) */
            snprintf((yyval.val).lugar, LUGAR_MAX, "%s", t);
        }
#line 2996 "AnaliseSintatica/parser_minionese.tab.c"
    break;

  case 109: /* expr: TOK_OP_NOT expr  */
#line 1618 "AnaliseSintatica/parser_minionese.y"
        {
            if ((yyvsp[0].val).tipo != TIPO_MOODI)
                registrar_erro(yylineno, "operador 'tatata' (not) exige operando moodi");
            char *t = novo_temp();
            emitir(IC_UNOP, t, (yyvsp[0].val).lugar, "!", "");
            (yyval.val).tipo = TIPO_MOODI; (yyval.val).tem_assign = 0;
            if ((yyvsp[0].val).tem_valor) { /* ALTERADO: folding ! */
                (yyval.val).tem_valor = 1;
                (yyval.val).v.ival = (yyvsp[0].val).v.ival ? 0 : 1;
            } else { (yyval.val).tem_valor = 0; (yyval.val).v.ival = 0; }
            snprintf((yyval.val).lugar, LUGAR_MAX, "%s", t);
        }
#line 3013 "AnaliseSintatica/parser_minionese.tab.c"
    break;

  case 110: /* expr: expr TOK_OP_EQ expr  */
#line 1634 "AnaliseSintatica/parser_minionese.y"
        {
            if (!((nivel_numerico((yyvsp[-2].val).tipo) >= 0 && nivel_numerico((yyvsp[0].val).tipo) >= 0)
                  || ((yyvsp[-2].val).tipo == (yyvsp[0].val).tipo && (yyvsp[-2].val).tipo != TIPO_INVALIDO)))
                registrar_erro(yylineno, "operador relacional entre tipos incompatíveis ('%s' e '%s')",
                    enum_para_tipo((yyvsp[-2].val).tipo), enum_para_tipo((yyvsp[0].val).tipo));
            char *t = novo_temp();
            emitir(IC_BINOP, t, (yyvsp[-2].val).lugar, "==", (yyvsp[0].val).lugar);
            (yyval.val).tipo = TIPO_MOODI; (yyval.val).tem_assign = 0;
            if ((yyvsp[-2].val).tem_valor && (yyvsp[0].val).tem_valor) { /* ALTERADO: folding == */
                (yyval.val).tem_valor = 1;
                (yyval.val).v.ival = ((yyvsp[-2].val).v.ival == (yyvsp[0].val).v.ival) ? 1 : 0;
            } else { (yyval.val).tem_valor = 0; (yyval.val).v.ival = 0; }
            snprintf((yyval.val).lugar, LUGAR_MAX, "%s", t);
        }
#line 3032 "AnaliseSintatica/parser_minionese.tab.c"
    break;

  case 111: /* expr: expr TOK_OP_NEQ expr  */
#line 1649 "AnaliseSintatica/parser_minionese.y"
        {
            if (!((nivel_numerico((yyvsp[-2].val).tipo) >= 0 && nivel_numerico((yyvsp[0].val).tipo) >= 0)
                  || ((yyvsp[-2].val).tipo == (yyvsp[0].val).tipo && (yyvsp[-2].val).tipo != TIPO_INVALIDO)))
                registrar_erro(yylineno, "operador relacional entre tipos incompatíveis ('%s' e '%s')",
                    enum_para_tipo((yyvsp[-2].val).tipo), enum_para_tipo((yyvsp[0].val).tipo));
            char *t = novo_temp();
            emitir(IC_BINOP, t, (yyvsp[-2].val).lugar, "!=", (yyvsp[0].val).lugar);
            (yyval.val).tipo = TIPO_MOODI; (yyval.val).tem_assign = 0;
            if ((yyvsp[-2].val).tem_valor && (yyvsp[0].val).tem_valor) { /* ALTERADO: folding != */
                (yyval.val).tem_valor = 1;
                (yyval.val).v.ival = ((yyvsp[-2].val).v.ival != (yyvsp[0].val).v.ival) ? 1 : 0;
            } else { (yyval.val).tem_valor = 0; (yyval.val).v.ival = 0; }
            snprintf((yyval.val).lugar, LUGAR_MAX, "%s", t);
        }
#line 3051 "AnaliseSintatica/parser_minionese.tab.c"
    break;

  case 112: /* expr: expr TOK_OP_GT expr  */
#line 1664 "AnaliseSintatica/parser_minionese.y"
        {
            if (!((nivel_numerico((yyvsp[-2].val).tipo) >= 0 && nivel_numerico((yyvsp[0].val).tipo) >= 0)
                  || ((yyvsp[-2].val).tipo == (yyvsp[0].val).tipo && (yyvsp[-2].val).tipo != TIPO_INVALIDO)))
                registrar_erro(yylineno, "operador relacional entre tipos incompatíveis ('%s' e '%s')",
                    enum_para_tipo((yyvsp[-2].val).tipo), enum_para_tipo((yyvsp[0].val).tipo));
            char *t = novo_temp();
            emitir(IC_BINOP, t, (yyvsp[-2].val).lugar, ">", (yyvsp[0].val).lugar);
            (yyval.val).tipo = TIPO_MOODI; (yyval.val).tem_assign = 0;
            if ((yyvsp[-2].val).tem_valor && (yyvsp[0].val).tem_valor) { /* ALTERADO: folding > */
                (yyval.val).tem_valor = 1;
                (yyval.val).v.ival = ((yyvsp[-2].val).v.ival > (yyvsp[0].val).v.ival) ? 1 : 0;
            } else { (yyval.val).tem_valor = 0; (yyval.val).v.ival = 0; }
            snprintf((yyval.val).lugar, LUGAR_MAX, "%s", t);
        }
#line 3070 "AnaliseSintatica/parser_minionese.tab.c"
    break;

  case 113: /* expr: expr TOK_OP_LT expr  */
#line 1679 "AnaliseSintatica/parser_minionese.y"
        {
            if (!((nivel_numerico((yyvsp[-2].val).tipo) >= 0 && nivel_numerico((yyvsp[0].val).tipo) >= 0)
                  || ((yyvsp[-2].val).tipo == (yyvsp[0].val).tipo && (yyvsp[-2].val).tipo != TIPO_INVALIDO)))
                registrar_erro(yylineno, "operador relacional entre tipos incompatíveis ('%s' e '%s')",
                    enum_para_tipo((yyvsp[-2].val).tipo), enum_para_tipo((yyvsp[0].val).tipo));
            char *t = novo_temp();
            emitir(IC_BINOP, t, (yyvsp[-2].val).lugar, "<", (yyvsp[0].val).lugar);
            (yyval.val).tipo = TIPO_MOODI; (yyval.val).tem_assign = 0;
            if ((yyvsp[-2].val).tem_valor && (yyvsp[0].val).tem_valor) { /* ALTERADO: folding < */
                (yyval.val).tem_valor = 1;
                (yyval.val).v.ival = ((yyvsp[-2].val).v.ival < (yyvsp[0].val).v.ival) ? 1 : 0;
            } else { (yyval.val).tem_valor = 0; (yyval.val).v.ival = 0; }
            snprintf((yyval.val).lugar, LUGAR_MAX, "%s", t);
        }
#line 3089 "AnaliseSintatica/parser_minionese.tab.c"
    break;

  case 114: /* expr: expr TOK_OP_GTE expr  */
#line 1694 "AnaliseSintatica/parser_minionese.y"
        {
            if (!((nivel_numerico((yyvsp[-2].val).tipo) >= 0 && nivel_numerico((yyvsp[0].val).tipo) >= 0)
                  || ((yyvsp[-2].val).tipo == (yyvsp[0].val).tipo && (yyvsp[-2].val).tipo != TIPO_INVALIDO)))
                registrar_erro(yylineno, "operador relacional entre tipos incompatíveis ('%s' e '%s')",
                    enum_para_tipo((yyvsp[-2].val).tipo), enum_para_tipo((yyvsp[0].val).tipo));
            char *t = novo_temp();
            emitir(IC_BINOP, t, (yyvsp[-2].val).lugar, ">=", (yyvsp[0].val).lugar);
            (yyval.val).tipo = TIPO_MOODI; (yyval.val).tem_assign = 0;
            if ((yyvsp[-2].val).tem_valor && (yyvsp[0].val).tem_valor) { /* ALTERADO: folding >= */
                (yyval.val).tem_valor = 1;
                (yyval.val).v.ival = ((yyvsp[-2].val).v.ival >= (yyvsp[0].val).v.ival) ? 1 : 0;
            } else { (yyval.val).tem_valor = 0; (yyval.val).v.ival = 0; }
            snprintf((yyval.val).lugar, LUGAR_MAX, "%s", t);
        }
#line 3108 "AnaliseSintatica/parser_minionese.tab.c"
    break;

  case 115: /* expr: expr TOK_OP_LTE expr  */
#line 1709 "AnaliseSintatica/parser_minionese.y"
        {
            if (!((nivel_numerico((yyvsp[-2].val).tipo) >= 0 && nivel_numerico((yyvsp[0].val).tipo) >= 0)
                  || ((yyvsp[-2].val).tipo == (yyvsp[0].val).tipo && (yyvsp[-2].val).tipo != TIPO_INVALIDO)))
                registrar_erro(yylineno, "operador relacional entre tipos incompatíveis ('%s' e '%s')",
                    enum_para_tipo((yyvsp[-2].val).tipo), enum_para_tipo((yyvsp[0].val).tipo));
            char *t = novo_temp();
            emitir(IC_BINOP, t, (yyvsp[-2].val).lugar, "<=", (yyvsp[0].val).lugar);
            (yyval.val).tipo = TIPO_MOODI; (yyval.val).tem_assign = 0;
            if ((yyvsp[-2].val).tem_valor && (yyvsp[0].val).tem_valor) { /* ALTERADO: folding <= */
                (yyval.val).tem_valor = 1;
                (yyval.val).v.ival = ((yyvsp[-2].val).v.ival <= (yyvsp[0].val).v.ival) ? 1 : 0;
            } else { (yyval.val).tem_valor = 0; (yyval.val).v.ival = 0; }
            snprintf((yyval.val).lugar, LUGAR_MAX, "%s", t);
        }
#line 3127 "AnaliseSintatica/parser_minionese.tab.c"
    break;

  case 116: /* expr: expr TOK_OP_ADD expr  */
#line 1728 "AnaliseSintatica/parser_minionese.y"
        {
            if (nivel_numerico((yyvsp[-2].val).tipo) < 0 || nivel_numerico((yyvsp[0].val).tipo) < 0)
                registrar_erro(yylineno, "operador aritmético entre tipos incompatíveis ('%s' e '%s')",
                    enum_para_tipo((yyvsp[-2].val).tipo), enum_para_tipo((yyvsp[0].val).tipo));
            char *t = novo_temp();
            emitir(IC_BINOP, t, (yyvsp[-2].val).lugar, "+", (yyvsp[0].val).lugar);
            (yyval.val).tipo = tipo_dominante((yyvsp[-2].val).tipo, (yyvsp[0].val).tipo);
            (yyval.val).tem_assign = 0;
            if ((yyvsp[-2].val).tem_valor && (yyvsp[0].val).tem_valor) { /* ALTERADO: folding + */
                (yyval.val).tem_valor = 1;
                if ((yyval.val).tipo == TIPO_WII || (yyval.val).tipo == TIPO_WIIII)
                    (yyval.val).v.dval = (yyvsp[-2].val).v.dval + (yyvsp[0].val).v.dval;
                else
                    (yyval.val).v.ival = (yyvsp[-2].val).v.ival + (yyvsp[0].val).v.ival;
                snprintf(t, LUGAR_MAX, "%lld", (yyval.val).v.ival); /* atualiza nome do temp com valor */
            } else {
                (yyval.val).tem_valor = 0; (yyval.val).v.ival = 0;
            }
            snprintf((yyval.val).lugar, LUGAR_MAX, "%s", t);
        }
#line 3152 "AnaliseSintatica/parser_minionese.tab.c"
    break;

  case 117: /* expr: expr TOK_OP_SUB expr  */
#line 1749 "AnaliseSintatica/parser_minionese.y"
        {
            if (nivel_numerico((yyvsp[-2].val).tipo) < 0 || nivel_numerico((yyvsp[0].val).tipo) < 0)
                registrar_erro(yylineno, "operador aritmético entre tipos incompatíveis ('%s' e '%s')",
                    enum_para_tipo((yyvsp[-2].val).tipo), enum_para_tipo((yyvsp[0].val).tipo));
            char *t = novo_temp();
            emitir(IC_BINOP, t, (yyvsp[-2].val).lugar, "-", (yyvsp[0].val).lugar);
            (yyval.val).tipo = tipo_dominante((yyvsp[-2].val).tipo, (yyvsp[0].val).tipo);
            (yyval.val).tem_assign = 0;
            if ((yyvsp[-2].val).tem_valor && (yyvsp[0].val).tem_valor) { /* ALTERADO: folding - */
                (yyval.val).tem_valor = 1;
                if ((yyval.val).tipo == TIPO_WII || (yyval.val).tipo == TIPO_WIIII)
                    (yyval.val).v.dval = (yyvsp[-2].val).v.dval - (yyvsp[0].val).v.dval;
                else
                    (yyval.val).v.ival = (yyvsp[-2].val).v.ival - (yyvsp[0].val).v.ival;
                snprintf(t, LUGAR_MAX, "%lld", (yyval.val).v.ival);
            } else {
                (yyval.val).tem_valor = 0; (yyval.val).v.ival = 0;
            }
            snprintf((yyval.val).lugar, LUGAR_MAX, "%s", t);
        }
#line 3177 "AnaliseSintatica/parser_minionese.tab.c"
    break;

  case 118: /* expr: expr TOK_OP_MUL expr  */
#line 1770 "AnaliseSintatica/parser_minionese.y"
        {
            if (nivel_numerico((yyvsp[-2].val).tipo) < 0 || nivel_numerico((yyvsp[0].val).tipo) < 0)
                registrar_erro(yylineno, "operador aritmético entre tipos incompatíveis ('%s' e '%s')",
                    enum_para_tipo((yyvsp[-2].val).tipo), enum_para_tipo((yyvsp[0].val).tipo));
            char *t = novo_temp();
            emitir(IC_BINOP, t, (yyvsp[-2].val).lugar, "*", (yyvsp[0].val).lugar);
            (yyval.val).tipo = tipo_dominante((yyvsp[-2].val).tipo, (yyvsp[0].val).tipo);
            (yyval.val).tem_assign = 0;
            if ((yyvsp[-2].val).tem_valor && (yyvsp[0].val).tem_valor) { /* ALTERADO: folding * */
                (yyval.val).tem_valor = 1;
                if ((yyval.val).tipo == TIPO_WII || (yyval.val).tipo == TIPO_WIIII)
                    (yyval.val).v.dval = (yyvsp[-2].val).v.dval * (yyvsp[0].val).v.dval;
                else
                    (yyval.val).v.ival = (yyvsp[-2].val).v.ival * (yyvsp[0].val).v.ival;
                snprintf(t, LUGAR_MAX, "%lld", (yyval.val).v.ival);
            } else {
                (yyval.val).tem_valor = 0; (yyval.val).v.ival = 0;
            }
            snprintf((yyval.val).lugar, LUGAR_MAX, "%s", t);
        }
#line 3202 "AnaliseSintatica/parser_minionese.tab.c"
    break;

  case 119: /* expr: expr TOK_OP_DIV expr  */
#line 1791 "AnaliseSintatica/parser_minionese.y"
        {
            if (nivel_numerico((yyvsp[-2].val).tipo) < 0 || nivel_numerico((yyvsp[0].val).tipo) < 0)
                registrar_erro(yylineno, "operador aritmético entre tipos incompatíveis ('%s' e '%s')",
                    enum_para_tipo((yyvsp[-2].val).tipo), enum_para_tipo((yyvsp[0].val).tipo));
            char *t = novo_temp();
            emitir(IC_BINOP, t, (yyvsp[-2].val).lugar, "/", (yyvsp[0].val).lugar);
            (yyval.val).tipo = tipo_dominante((yyvsp[-2].val).tipo, (yyvsp[0].val).tipo);
            (yyval.val).tem_assign = 0;
            if ((yyvsp[-2].val).tem_valor && (yyvsp[0].val).tem_valor) { /* ALTERADO: folding / */
                (yyval.val).tem_valor = 1;

                if ((yyval.val).tipo == TIPO_WII || (yyval.val).tipo == TIPO_WIIII) {
                    if ((yyvsp[0].val).v.dval == 0.0) {
                        registrar_erro(yylineno, "divisão por zero");
                        (yyval.val).v.dval = 0.0;
                    } else {
                        (yyval.val).v.dval = (yyvsp[-2].val).v.dval / (yyvsp[0].val).v.dval;
                    }
                } else {
                    if ((yyvsp[0].val).v.ival == 0) {
                        registrar_erro(yylineno, "divisão por zero");
                        (yyval.val).v.ival = 0;
                    } else {
                        (yyval.val).v.ival = (yyvsp[-2].val).v.ival / (yyvsp[0].val).v.ival;
                    }
                }
                snprintf(t, LUGAR_MAX, "%lld", (yyval.val).v.ival);
            } else {
                (yyval.val).tem_valor = 0; (yyval.val).v.ival = 0;
            }
            snprintf((yyval.val).lugar, LUGAR_MAX, "%s", t);
        }
#line 3239 "AnaliseSintatica/parser_minionese.tab.c"
    break;

  case 120: /* expr: expr TOK_OP_MOD expr  */
#line 1824 "AnaliseSintatica/parser_minionese.y"
        {
            if (nivel_numerico((yyvsp[-2].val).tipo) < 0 || nivel_numerico((yyvsp[0].val).tipo) < 0)
                registrar_erro(yylineno, "operador aritmético entre tipos incompatíveis ('%s' e '%s')",
                    enum_para_tipo((yyvsp[-2].val).tipo), enum_para_tipo((yyvsp[0].val).tipo));
            char *t = novo_temp();
            emitir(IC_BINOP, t, (yyvsp[-2].val).lugar, "%", (yyvsp[0].val).lugar);
            (yyval.val).tipo = tipo_dominante((yyvsp[-2].val).tipo, (yyvsp[0].val).tipo);
            (yyval.val).tem_assign = 0;
            if ((yyvsp[-2].val).tem_valor && (yyvsp[0].val).tem_valor) { /* ALTERADO: folding % */
                (yyval.val).tem_valor = 1;
                if ((yyvsp[0].val).v.ival == 0) {
                    registrar_erro(yylineno, "módulo por zero");
                    (yyval.val).v.ival = 0;
                } else {
                    (yyval.val).v.ival = (yyvsp[-2].val).v.ival % (yyvsp[0].val).v.ival;
                }
                snprintf(t, LUGAR_MAX, "%lld", (yyval.val).v.ival);
            } else {
                (yyval.val).tem_valor = 0; (yyval.val).v.ival = 0;
            }
            snprintf((yyval.val).lugar, LUGAR_MAX, "%s", t);
        }
#line 3266 "AnaliseSintatica/parser_minionese.tab.c"
    break;

  case 121: /* expr: expr TOK_OP_POW expr  */
#line 1847 "AnaliseSintatica/parser_minionese.y"
        {
            if (nivel_numerico((yyvsp[-2].val).tipo) < 0 || nivel_numerico((yyvsp[0].val).tipo) < 0)
                registrar_erro(yylineno, "operador aritmético entre tipos incompatíveis ('%s' e '%s')",
                    enum_para_tipo((yyvsp[-2].val).tipo), enum_para_tipo((yyvsp[0].val).tipo));
            char *t = novo_temp();
            emitir(IC_BINOP, t, (yyvsp[-2].val).lugar, "**", (yyvsp[0].val).lugar);
            (yyval.val).tipo = tipo_dominante((yyvsp[-2].val).tipo, (yyvsp[0].val).tipo);
            (yyval.val).tem_assign = 0;
            if ((yyvsp[-2].val).tem_valor && (yyvsp[0].val).tem_valor) { /* ALTERADO: folding ** */
                (yyval.val).tem_valor = 1;
                /* pow() inteiro simples por iteração para evitar #include <math.h> */
                if ((yyval.val).tipo == TIPO_WII || (yyval.val).tipo == TIPO_WIIII) {
                    double base = (yyvsp[-2].val).v.dval, exp = (yyvsp[0].val).v.dval;
                    double r = 1.0;
                    long long ei = (long long)exp;
                    for (long long i = 0; i < (ei < 0 ? -ei : ei); i++) r *= base;
                    (yyval.val).v.dval = (ei < 0 && base != 0.0) ? (1.0 / r) : r;
                } else {
                    long long base = (yyvsp[-2].val).v.ival, exp = (yyvsp[0].val).v.ival;
                    long long r = 1;
                    for (long long i = 0; i < (exp < 0 ? 0 : exp); i++) r *= base;
                    (yyval.val).v.ival = r;
                    snprintf(t, LUGAR_MAX, "%lld", (yyval.val).v.ival);
                }
            } else {
                (yyval.val).tem_valor = 0; (yyval.val).v.ival = 0;
            }
            snprintf((yyval.val).lugar, LUGAR_MAX, "%s", t);
        }
#line 3300 "AnaliseSintatica/parser_minionese.tab.c"
    break;

  case 122: /* expr: TOK_OP_SUB expr  */
#line 1880 "AnaliseSintatica/parser_minionese.y"
        {
            char *t = novo_temp();
            emitir(IC_UNOP, t, (yyvsp[0].val).lugar, "-", "");
            (yyval.val).tipo = (yyvsp[0].val).tipo; (yyval.val).tem_assign = 0;
            if ((yyvsp[0].val).tem_valor) { /* ALTERADO: folding unário - */
                (yyval.val).tem_valor = 1;
                if ((yyvsp[0].val).tipo == TIPO_WII || (yyvsp[0].val).tipo == TIPO_WIIII)
                    (yyval.val).v.dval = -(yyvsp[0].val).v.dval;
                else
                    (yyval.val).v.ival = -(yyvsp[0].val).v.ival;
                snprintf(t, LUGAR_MAX, "%lld", (yyval.val).v.ival);
            } else {
                (yyval.val).tem_valor = 0; (yyval.val).v.ival = 0;
            }
            snprintf((yyval.val).lugar, LUGAR_MAX, "%s", t);
        }
#line 3321 "AnaliseSintatica/parser_minionese.tab.c"
    break;

  case 123: /* expr: TOK_OP_ADD expr  */
#line 1897 "AnaliseSintatica/parser_minionese.y"
        {
            char *t = novo_temp();
            emitir(IC_UNOP, t, (yyvsp[0].val).lugar, "+", "");
            (yyval.val).tipo = (yyvsp[0].val).tipo; (yyval.val).tem_assign = 0;
            if ((yyvsp[0].val).tem_valor) { /* ALTERADO: folding unário + (identidade) */
                (yyval.val).tem_valor = 1;
                (yyval.val).v = (yyvsp[0].val).v;
                snprintf(t, LUGAR_MAX, "%lld", (yyval.val).v.ival);
            } else {
                (yyval.val).tem_valor = 0; (yyval.val).v.ival = 0;
            }
            snprintf((yyval.val).lugar, LUGAR_MAX, "%s", t);
        }
#line 3339 "AnaliseSintatica/parser_minionese.tab.c"
    break;

  case 124: /* expr: variable TOK_OP_INC  */
#line 1918 "AnaliseSintatica/parser_minionese.y"
        {
            if ((yyvsp[-1].val).tipo != TIPO_STUART && (yyvsp[-1].val).tipo != TIPO_KEVIN &&
                (yyvsp[-1].val).tipo != TIPO_BOB   && (yyvsp[-1].val).tipo != TIPO_WII   && (yyvsp[-1].val).tipo != TIPO_WIIII) {
                registrar_erro(yylineno,
                    "incremento (masmas) em variável não numérica ('%s')",
                    enum_para_tipo((yyvsp[-1].val).tipo));
            }
            char *t = novo_temp();
            emitir(IC_ASSIGN, t, (yyvsp[-1].val).lugar, "", "");
            emitir(IC_BINOP, (yyvsp[-1].val).lugar, (yyvsp[-1].val).lugar, "++", "1");
            (yyval.val).tipo = (yyvsp[-1].val).tipo; (yyval.val).tem_valor = 0; (yyval.val).tem_assign = 0; (yyval.val).v.ival = 0;
            snprintf((yyval.val).lugar, LUGAR_MAX, "%s", t);
        }
#line 3357 "AnaliseSintatica/parser_minionese.tab.c"
    break;

  case 125: /* expr: variable TOK_OP_DEC  */
#line 1932 "AnaliseSintatica/parser_minionese.y"
        {
            if ((yyvsp[-1].val).tipo != TIPO_STUART && (yyvsp[-1].val).tipo != TIPO_KEVIN &&
                (yyvsp[-1].val).tipo != TIPO_BOB   && (yyvsp[-1].val).tipo != TIPO_WII   && (yyvsp[-1].val).tipo != TIPO_WIIII) {
                registrar_erro(yylineno,
                    "decremento (minusminus) em variável não numérica ('%s')",
                    enum_para_tipo((yyvsp[-1].val).tipo));
            }
            char *t = novo_temp();
            emitir(IC_ASSIGN, t, (yyvsp[-1].val).lugar, "", "");
            emitir(IC_BINOP, (yyvsp[-1].val).lugar, (yyvsp[-1].val).lugar, "--", "1");
            (yyval.val).tipo = (yyvsp[-1].val).tipo; (yyval.val).tem_valor = 0; (yyval.val).tem_assign = 0; (yyval.val).v.ival = 0;
            snprintf((yyval.val).lugar, LUGAR_MAX, "%s", t);
        }
#line 3375 "AnaliseSintatica/parser_minionese.tab.c"
    break;

  case 126: /* expr: TOK_PAREN_OPEN expr TOK_PAREN_CLOSE  */
#line 1947 "AnaliseSintatica/parser_minionese.y"
                                          { (yyval.val) = (yyvsp[-1].val); }
#line 3381 "AnaliseSintatica/parser_minionese.tab.c"
    break;

  case 127: /* expr: literal  */
#line 1950 "AnaliseSintatica/parser_minionese.y"
                     { (yyval.val) = (yyvsp[0].val); }
#line 3387 "AnaliseSintatica/parser_minionese.tab.c"
    break;

  case 128: /* expr: variable  */
#line 1951 "AnaliseSintatica/parser_minionese.y"
                     { (yyval.val) = (yyvsp[0].val); }
#line 3393 "AnaliseSintatica/parser_minionese.tab.c"
    break;

  case 129: /* expr: func_call_expr  */
#line 1952 "AnaliseSintatica/parser_minionese.y"
                     { (yyval.val) = (yyvsp[0].val); }
#line 3399 "AnaliseSintatica/parser_minionese.tab.c"
    break;

  case 130: /* variable: TOK_ID  */
#line 1958 "AnaliseSintatica/parser_minionese.y"
        {
            Simbolo *v = tabela_buscar_hierarquica(escopo_atual, (yyvsp[0].str));
            if (!v) {
                registrar_erro(yylineno,
                    "variável '%s' usada sem declaração", (yyvsp[0].str));
                (yyval.val).tipo = TIPO_INVALIDO;
            } else {
                if (!v->inicializado && v->categoria != TIPO_FUNCAO) {
                    registrar_erro(yylineno,
                        "'%s' usada antes de ser inicializada", (yyvsp[0].str));
                }
                v->usado = 1;
                (yyval.val).tipo = v->categoria;
            }
            /* ALTERADO: propaga valor da tabela de símbolos quando disponível.
             * Isso permite constant folding em expressões como "x + 1" quando
             * x foi declarado e inicializado com um literal concreto.          */
            (yyval.val).tem_valor  = 0;
            (yyval.val).tem_assign = 0;
            (yyval.val).v.ival     = 0;
            if (v && v->inicializado && v->dados.valor) {
                switch (v->categoria) {
                    case TIPO_STUART:
                        (yyval.val).tem_valor = 1;
                        (yyval.val).v.ival    = (long long)(*(int*)v->dados.valor);
                        break;
                    case TIPO_KEVIN:
                        (yyval.val).tem_valor = 1;
                        (yyval.val).v.ival    = *(long long*)v->dados.valor;
                        break;
                    case TIPO_BOB:
                        (yyval.val).tem_valor = 1;
                        (yyval.val).v.ival    = (long long)(*(short*)v->dados.valor);
                        break;
                    case TIPO_WII:
                        (yyval.val).tem_valor = 1;
                        (yyval.val).v.dval    = (double)(*(float*)v->dados.valor);
                        break;
                    case TIPO_WIIII:
                        (yyval.val).tem_valor = 1;
                        (yyval.val).v.dval    = *(double*)v->dados.valor;
                        break;
                    case TIPO_MOODI:
                        (yyval.val).tem_valor = 1;
                        (yyval.val).v.ival    = (long long)(*(char*)v->dados.valor);
                        break;
                    default:
                        /* Tipos compostos (gelato, tropa, etc.) não propagam valor */
                        break;
                }
            }
            snprintf((yyval.val).lugar, LUGAR_MAX, "%s", (yyvsp[0].str));
        }
#line 3457 "AnaliseSintatica/parser_minionese.tab.c"
    break;

  case 131: /* variable: TOK_ID TOK_BRACKET_OPEN expr TOK_BRACKET_CLOSE  */
#line 2012 "AnaliseSintatica/parser_minionese.y"
        {
            Simbolo *v = tabela_buscar_hierarquica(escopo_atual, (yyvsp[-3].str));
            if (!v) {
                registrar_erro(yylineno, "vetor '%s' não declarado", (yyvsp[-3].str));
                (yyval.val).tipo = TIPO_INVALIDO;
            } else if (v->categoria != TIPO_TROPA) {
                registrar_erro(yylineno, "'%s' não é vetor", (yyvsp[-3].str));
                (yyval.val).tipo = TIPO_INVALIDO;
            } else {
                if ((yyvsp[-1].val).tipo != TIPO_STUART && (yyvsp[-1].val).tipo != TIPO_KEVIN &&
                    (yyvsp[-1].val).tipo != TIPO_BOB   && (yyvsp[-1].val).tipo != TIPO_INVALIDO) {
                    registrar_erro(yylineno,
                        "índice de '%s[...]' não é inteiro (é '%s')",
                        (yyvsp[-3].str), enum_para_tipo((yyvsp[-1].val).tipo));
                }
                if ((yyvsp[-1].val).tem_valor &&
                    ((yyvsp[-1].val).tipo == TIPO_STUART || (yyvsp[-1].val).tipo == TIPO_KEVIN || (yyvsp[-1].val).tipo == TIPO_BOB)) {
                    if ((yyvsp[-1].val).v.ival < 0) {
                        registrar_erro(yylineno,
                            "índice negativo em '%s[%lld]'",
                            (yyvsp[-3].str), (yyvsp[-1].val).v.ival);
                    } else if ((yyvsp[-1].val).v.ival >= v->dados.tropa.tamanho) {
                        registrar_erro(yylineno,
                            "índice %lld fora dos limites em '%s[%d]'",
                            (yyvsp[-1].val).v.ival, (yyvsp[-3].str), v->dados.tropa.tamanho);
                    }
                }
                v->usado = 1;
                (yyval.val).tipo = v->dados.tropa.tipo_elemento;
                char *t = novo_temp();
                emitir(IC_INDEX_R, t, (yyvsp[-3].str), "", (yyvsp[-1].val).lugar);
                snprintf((yyval.val).lugar, LUGAR_MAX, "%s", t);
            }
            (yyval.val).tem_valor  = 0;
            (yyval.val).tem_assign = 0;
            (yyval.val).v.ival     = 0;
        }
#line 3499 "AnaliseSintatica/parser_minionese.tab.c"
    break;

  case 132: /* variable: variable TOK_DOT TOK_ID  */
#line 2050 "AnaliseSintatica/parser_minionese.y"
        {
            if ((yyvsp[-2].val).tipo != TIPO_GELATO && (yyvsp[-2].val).tipo != TIPO_INVALIDO) {
                registrar_erro(yylineno,
                    "acesso a campo '.%s' em variável que não é struct", (yyvsp[0].str));
                (yyval.val).tipo = TIPO_INVALIDO;
            } else if ((yyvsp[-2].val).tipo == TIPO_GELATO) {
                /* VERIFICAÇÃO SEMÂNTICA: confirma que o campo existe na struct */
                /* Extrai nome da variável base do $1.lugar (sem índices) */
                char base_nome[LUGAR_MAX];
                strncpy(base_nome, (yyvsp[-2].val).lugar, LUGAR_MAX - 1);
                base_nome[LUGAR_MAX - 1] = '\0';
                
                /* Remove qualquer índice de vetor do nome (ex: "p[0]" -> "p") */
                char *bracket = strchr(base_nome, '[');
                if (bracket) *bracket = '\0';
                
                /* Obtém o nome da struct para essa variável */
                const char *struct_name = obter_struct_de_var(base_nome);
                if (struct_name) {
                    /* Procura o campo na struct */
                    Simbolo *campo = tabela_obter_campo_gelato(escopo_atual, struct_name, (yyvsp[0].str));
                    if (campo == NULL) {
                        registrar_erro(yylineno,
                            "campo '%s' não existe na struct '%s'", (yyvsp[0].str), struct_name);
                        (yyval.val).tipo = TIPO_INVALIDO;
                    } else {
                        /* Campo encontrado: use seu tipo */
                        (yyval.val).tipo = campo->categoria;
                        fprintf(stderr, "\033[0;33m Acesso válido a campo: %s.%s (tipo: %s)\033[0m\n",
                                struct_name, (yyvsp[0].str), enum_para_tipo((yyval.val).tipo));
                    }
                } else {
                    /* Não encontrou a struct: tipo inválido */
                    (yyval.val).tipo = TIPO_INVALIDO;
                }
            } else {
                /* TIPO_INVALIDO: propaga sem erro adicional */
                (yyval.val).tipo = TIPO_INVALIDO;
            }
            
            (yyval.val).tem_valor  = 0;
            (yyval.val).tem_assign = 0;
            (yyval.val).v.ival     = 0;
            {
                char base[LUGAR_MAX];
                size_t base_len;
                size_t campo_len;
                size_t campo_max;

                strncpy(base, (yyvsp[-2].val).lugar, LUGAR_MAX - 2);
                base[LUGAR_MAX - 2] = '\0';
                base_len  = strlen(base);
                campo_len = strlen((yyvsp[0].str));
                campo_max = LUGAR_MAX - base_len - 2;
                if (campo_max > campo_len) campo_max = campo_len;

                memcpy((yyval.val).lugar, base, base_len);
                (yyval.val).lugar[base_len] = '.';
                memcpy((yyval.val).lugar + base_len + 1, (yyvsp[0].str), campo_max);
                (yyval.val).lugar[base_len + 1 + campo_max] = '\0';
            }
        }
#line 3566 "AnaliseSintatica/parser_minionese.tab.c"
    break;

  case 133: /* literal: TOK_LIT_INT  */
#line 2117 "AnaliseSintatica/parser_minionese.y"
        {
            (yyval.val).tipo       = TIPO_STUART;
            (yyval.val).tem_valor  = 1;
            (yyval.val).tem_assign = 0;
            (yyval.val).v.ival     = atoll((yyvsp[0].str));
            snprintf((yyval.val).lugar, LUGAR_MAX, "%s", (yyvsp[0].str));
        }
#line 3578 "AnaliseSintatica/parser_minionese.tab.c"
    break;

  case 134: /* literal: TOK_LIT_FLOAT  */
#line 2125 "AnaliseSintatica/parser_minionese.y"
        {
            (yyval.val).tipo       = TIPO_WII;
            (yyval.val).tem_valor  = 1;
            (yyval.val).tem_assign = 0;
            (yyval.val).v.dval     = atof((yyvsp[0].str));
            snprintf((yyval.val).lugar, LUGAR_MAX, "%s", (yyvsp[0].str));
        }
#line 3590 "AnaliseSintatica/parser_minionese.tab.c"
    break;

  case 135: /* literal: TOK_LIT_STRING  */
#line 2133 "AnaliseSintatica/parser_minionese.y"
        {
            (yyval.val).tipo       = TIPO_BLABLABLA;
            (yyval.val).tem_valor  = 1;
            (yyval.val).tem_assign = 0;
            (yyval.val).v.sval     = (yyvsp[0].str);
            snprintf((yyval.val).lugar, LUGAR_MAX, "%s", (yyvsp[0].str));
        }
#line 3602 "AnaliseSintatica/parser_minionese.tab.c"
    break;

  case 136: /* literal: TOK_LIT_TRUE  */
#line 2141 "AnaliseSintatica/parser_minionese.y"
        {
            (yyval.val).tipo       = TIPO_MOODI;
            (yyval.val).tem_valor  = 1;
            (yyval.val).tem_assign = 0;
            (yyval.val).v.ival     = 1;
            snprintf((yyval.val).lugar, LUGAR_MAX, "%s", "1");
        }
#line 3614 "AnaliseSintatica/parser_minionese.tab.c"
    break;

  case 137: /* literal: TOK_LIT_FALSE  */
#line 2149 "AnaliseSintatica/parser_minionese.y"
        {
            (yyval.val).tipo       = TIPO_MOODI;
            (yyval.val).tem_valor  = 1;
            (yyval.val).tem_assign = 0;
            (yyval.val).v.ival     = 0;
            snprintf((yyval.val).lugar, LUGAR_MAX, "%s", "0");
        }
#line 3626 "AnaliseSintatica/parser_minionese.tab.c"
    break;

  case 138: /* literal: TOK_LIT_NULL  */
#line 2164 "AnaliseSintatica/parser_minionese.y"
        {
            (yyval.val).tipo       = TIPO_INVALIDO; /* sem tipo concreto */
            (yyval.val).tem_valor  = 1;             /* Bug 2: sinaliza que houve atribuição */
            (yyval.val).tem_assign = 0;
            (yyval.val).v.ival     = 0;
            snprintf((yyval.val).lugar, LUGAR_MAX, "%s", "noo");
        }
#line 3638 "AnaliseSintatica/parser_minionese.tab.c"
    break;


#line 3642 "AnaliseSintatica/parser_minionese.tab.c"

      default: break;
    }
  /* User semantic actions sometimes alter yychar, and that requires
     that yytoken be updated with the new translation.  We take the
     approach of translating immediately before every use of yytoken.
     One alternative is translating here after every semantic action,
     but that translation would be missed if the semantic action invokes
     YYABORT, YYACCEPT, or YYERROR immediately after altering yychar or
     if it invokes YYBACKUP.  In the case of YYABORT or YYACCEPT, an
     incorrect destructor might then be invoked immediately.  In the
     case of YYERROR or YYBACKUP, subsequent parser actions might lead
     to an incorrect destructor call or verbose syntax error message
     before the lookahead is translated.  */
  YY_SYMBOL_PRINT ("-> $$ =", YY_CAST (yysymbol_kind_t, yyr1[yyn]), &yyval, &yyloc);

  YYPOPSTACK (yylen);
  yylen = 0;

  *++yyvsp = yyval;

  /* Now 'shift' the result of the reduction.  Determine what state
     that goes to, based on the state we popped back to and the rule
     number reduced by.  */
  {
    const int yylhs = yyr1[yyn] - YYNTOKENS;
    const int yyi = yypgoto[yylhs] + *yyssp;
    yystate = (0 <= yyi && yyi <= YYLAST && yycheck[yyi] == *yyssp
               ? yytable[yyi]
               : yydefgoto[yylhs]);
  }

  goto yynewstate;


/*--------------------------------------.
| yyerrlab -- here on detecting error.  |
`--------------------------------------*/
yyerrlab:
  /* Make sure we have latest lookahead translation.  See comments at
     user semantic actions for why this is necessary.  */
  yytoken = yychar == YYEMPTY ? YYSYMBOL_YYEMPTY : YYTRANSLATE (yychar);
  /* If not already recovering from an error, report this error.  */
  if (!yyerrstatus)
    {
      ++yynerrs;
      yyerror (YY_("syntax error"));
    }

  if (yyerrstatus == 3)
    {
      /* If just tried and failed to reuse lookahead token after an
         error, discard it.  */

      if (yychar <= YYEOF)
        {
          /* Return failure if at end of input.  */
          if (yychar == YYEOF)
            YYABORT;
        }
      else
        {
          yydestruct ("Error: discarding",
                      yytoken, &yylval);
          yychar = YYEMPTY;
        }
    }

  /* Else will try to reuse lookahead token after shifting the error
     token.  */
  goto yyerrlab1;


/*---------------------------------------------------.
| yyerrorlab -- error raised explicitly by YYERROR.  |
`---------------------------------------------------*/
yyerrorlab:
  /* Pacify compilers when the user code never invokes YYERROR and the
     label yyerrorlab therefore never appears in user code.  */
  if (0)
    YYERROR;
  ++yynerrs;

  /* Do not reclaim the symbols of the rule whose action triggered
     this YYERROR.  */
  YYPOPSTACK (yylen);
  yylen = 0;
  YY_STACK_PRINT (yyss, yyssp);
  yystate = *yyssp;
  goto yyerrlab1;


/*-------------------------------------------------------------.
| yyerrlab1 -- common code for both syntax error and YYERROR.  |
`-------------------------------------------------------------*/
yyerrlab1:
  yyerrstatus = 3;      /* Each real token shifted decrements this.  */

  /* Pop stack until we find a state that shifts the error token.  */
  for (;;)
    {
      yyn = yypact[yystate];
      if (!yypact_value_is_default (yyn))
        {
          yyn += YYSYMBOL_YYerror;
          if (0 <= yyn && yyn <= YYLAST && yycheck[yyn] == YYSYMBOL_YYerror)
            {
              yyn = yytable[yyn];
              if (0 < yyn)
                break;
            }
        }

      /* Pop the current state because it cannot handle the error token.  */
      if (yyssp == yyss)
        YYABORT;


      yydestruct ("Error: popping",
                  YY_ACCESSING_SYMBOL (yystate), yyvsp);
      YYPOPSTACK (1);
      yystate = *yyssp;
      YY_STACK_PRINT (yyss, yyssp);
    }

  YY_IGNORE_MAYBE_UNINITIALIZED_BEGIN
  *++yyvsp = yylval;
  YY_IGNORE_MAYBE_UNINITIALIZED_END


  /* Shift the error token.  */
  YY_SYMBOL_PRINT ("Shifting", YY_ACCESSING_SYMBOL (yyn), yyvsp, yylsp);

  yystate = yyn;
  goto yynewstate;


/*-------------------------------------.
| yyacceptlab -- YYACCEPT comes here.  |
`-------------------------------------*/
yyacceptlab:
  yyresult = 0;
  goto yyreturnlab;


/*-----------------------------------.
| yyabortlab -- YYABORT comes here.  |
`-----------------------------------*/
yyabortlab:
  yyresult = 1;
  goto yyreturnlab;


/*-----------------------------------------------------------.
| yyexhaustedlab -- YYNOMEM (memory exhaustion) comes here.  |
`-----------------------------------------------------------*/
yyexhaustedlab:
  yyerror (YY_("memory exhausted"));
  yyresult = 2;
  goto yyreturnlab;


/*----------------------------------------------------------.
| yyreturnlab -- parsing is finished, clean up and return.  |
`----------------------------------------------------------*/
yyreturnlab:
  if (yychar != YYEMPTY)
    {
      /* Make sure we have latest lookahead translation.  See comments at
         user semantic actions for why this is necessary.  */
      yytoken = YYTRANSLATE (yychar);
      yydestruct ("Cleanup: discarding lookahead",
                  yytoken, &yylval);
    }
  /* Do not reclaim the symbols of the rule whose action triggered
     this YYABORT or YYACCEPT.  */
  YYPOPSTACK (yylen);
  YY_STACK_PRINT (yyss, yyssp);
  while (yyssp != yyss)
    {
      yydestruct ("Cleanup: popping",
                  YY_ACCESSING_SYMBOL (+*yyssp), yyvsp);
      YYPOPSTACK (1);
    }
#ifndef yyoverflow
  if (yyss != yyssa)
    YYSTACK_FREE (yyss);
#endif

  return yyresult;
}

#line 2173 "AnaliseSintatica/parser_minionese.y"


/* ══════════════════════════════════════════════════════════════════════
   MAIN
   ══════════════════════════════════════════════════════════════════════= */

int main(int argc, char **argv) {
    printf(
        "\033[1;34m"
        "╔══════════════════════════════════════════════════════════════════════════════════════╗\n"
        "║           COMPILADOR MINIONESE — Analisador Sintático + Semântico                    ║\n"
        "╚══════════════════════════════════════════════════════════════════════════════════════╝\n"
        "\033[0m"
    );

    codegen_init();
    iniciar_escopo_global();

    if (argc >= 2) {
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
        codegen_imprimir(stdout);
    }

    /* ── Resumo de erros ── */
    if (num_erros == 0 && resultado == 0) {
        printf(
            "\033[1;32m\n"
            "╔═════════════════════════════════════════════════════════════════════════════════════╗\n"
            "║            Análise sintática e semântica concluída sem erros!                       ║\n"
            "╚═════════════════════════════════════════════════════════════════════════════════════╝\n"
            "\033[0m"
        );

    } else {
        #define LARGURA_CAIXA_ERRO 140

        fprintf(stderr, "\033[1;31m\n╔");
        for (int i = 0; i < LARGURA_CAIXA_ERRO; i++) fprintf(stderr, "═");
        fprintf(stderr, "╗\n");

        char titulo1[80], titulo2[80];
        snprintf(titulo1, sizeof(titulo1), "   Programa NÃO compilado. Total de %-2d erro(s).", num_erros);
        snprintf(titulo2, sizeof(titulo2), "     Léxicos: %-3d   Sintáticos: %-3d   Semânticos: %-3d",
                 num_erros_lexicos, num_erros_sintaticos, num_erros_semanticos);
        for (int t = 0; t < 2; t++) {
            const char *titulo = (t == 0) ? titulo1 : titulo2;
            int tbytes = (int)strlen(titulo);
            int tcols = 0;
            for (int i = 0; titulo[i]; ) {
                unsigned char c = titulo[i];
                if      (c < 0x80) { i += 1; }
                else if (c < 0xE0) { i += 2; }
                else if (c < 0xF0) { i += 3; }
                else               { i += 4; }
                tcols++;
            }
            int tpadding = LARGURA_CAIXA_ERRO + (tbytes - tcols);
            fprintf(stderr, "║%-*s║\n", tpadding, titulo);
        }

        fprintf(stderr, "╠");
        for (int i = 0; i < LARGURA_CAIXA_ERRO; i++) fprintf(stderr, "═");
        fprintf(stderr, "╣\n");

        int lim = num_erros < MAX_ERROS ? num_erros : MAX_ERROS;
        for (int e = 0; e < lim; e++) {
            const char *msg = lista_erros[e].msg;
            int len = (int)strlen(msg);
            int offset = 0;
            int primeira = 1;
            while (offset < len || primeira) {
                int MAX_COL = primeira ? (LARGURA_CAIXA_ERRO - 35) : LARGURA_CAIXA_ERRO;
                char chunk[256] = "";
                int chunk_cols = 0;
                int chunk_bytes = 0;
                int i = offset;
                int last_space_i = offset;
                int last_space_bytes = 0;
                int last_space_cols = 0;
                while (i < len && chunk_cols < MAX_COL) {
                    unsigned char c = msg[i];
                    int sz = (c < 0x80) ? 1 : (c < 0xE0) ? 2 : (c < 0xF0) ? 3 : 4;
                    if (chunk_cols + 1 > MAX_COL) break;
                    if (c == ' ') {
                        last_space_i = i + sz;
                        last_space_bytes = chunk_bytes + sz;
                        last_space_cols = chunk_cols + 1;
                    }
                    memcpy(chunk + chunk_bytes, msg + i, sz);
                    chunk_bytes += sz;
                    chunk_cols++;
                    i += sz;
                }
                if (i < len && last_space_i > offset) {
                    i = last_space_i;
                    chunk_bytes = last_space_bytes;
                    chunk_cols = last_space_cols;
                }
                chunk[chunk_bytes] = '\0';
                if (primeira) {
                    int padding = (LARGURA_CAIXA_ERRO - 35) + (chunk_bytes - chunk_cols);
                    fprintf(stderr, "║  Erro %2d %-11s → linha %3d: %-*s║\n",
                            e + 1, lista_erros[e].tipo,
                            lista_erros[e].linha, padding, chunk);
                    primeira = 0;
                } else {
                    int cbytes = (int)strlen(chunk);
                    int ccols = 0;
                    for (int ci = 0; chunk[ci]; ) {
                        unsigned char cc = chunk[ci];
                        if      (cc < 0x80) { ci += 1; }
                        else if (cc < 0xE0) { ci += 2; }
                        else if (cc < 0xF0) { ci += 3; }
                        else                { ci += 4; }
                        ccols++;
                    }
                    int cont_padding = LARGURA_CAIXA_ERRO + (cbytes - ccols);
                    fprintf(stderr, "║  %-*s║\n", cont_padding, chunk);
                }
                offset = i;
                if (offset >= len) break;
            }
        }
        fprintf(stderr, "╚");
        for (int i = 0; i < LARGURA_CAIXA_ERRO; i++) fprintf(stderr, "═");
        fprintf(stderr, "╝\n\033[0m");
        #undef LARGURA_CAIXA_ERRO
    }
    /* ── Resumo de avisos ── */
    if (num_avisos > 0) {
        fprintf(stderr, "\033[1;33m\n"
            "╔═══════════════════════════════════════════════════════════════════════════════════════════════════════════════╗\n"
            "║   Análise concluída com %-2d aviso(s).                                                                          ║\n"
            "╠═══════════════════════════════════════════════════════════════════════════════════════════════════════════════╣\n",
            num_avisos);

        int lim_av = num_avisos < MAX_ERROS ? num_avisos : MAX_ERROS;
        for (int a = 0; a < lim_av; a++) {
            const char *msg = lista_avisos[a].msg;
            int bytes = (int)strlen(msg);
            int colunas = 0;
            for (int i = 0; msg[i]; ) {
                unsigned char c = msg[i];
                if      (c < 0x80) { i += 1; }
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
    codegen_liberar();

    return (num_erros > 0 || resultado != 0) ? 1 : 0;
}
