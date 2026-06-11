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

/* ── Registro de erros / avisos para o resumo final ─────────────────── */
#define MAX_ERROS 64
typedef struct { int linha; char msg[256]; } EntradaErro;
static EntradaErro lista_erros [MAX_ERROS];

typedef struct { int linha; char msg[256]; } EntradaAviso;
static EntradaAviso lista_avisos[MAX_ERROS];

/* ── Funções de relatório ────────────────────────────────────────────── */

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

static void registrar_erro(int linha, const char *fmt, ...) {
    va_list ap;
    va_start(ap, fmt);
    if (num_erros < MAX_ERROS) {
        lista_erros[num_erros].linha = linha;
        vsnprintf(lista_erros[num_erros].msg, 256, fmt, ap);
    }
    va_end(ap);
    va_start(ap, fmt);
    fprintf(stderr, "\033[1;31m[ERRO SEMÂNTICO] Linha %d: ", linha);
    vfprintf(stderr, fmt, ap);
    fprintf(stderr, "\033[0m\n");
    va_end(ap);
    num_erros++;
}

void registrar_aviso(int linha, const char *fmt, ...) {
    va_list ap;
    va_start(ap, fmt);
    if (num_avisos < MAX_ERROS) {
        lista_avisos[num_avisos].linha = linha;
        vsnprintf(lista_avisos[num_avisos].msg, 256, fmt, ap);
    }
    va_end(ap);
    va_start(ap, fmt);
    fprintf(stderr, "\033[1;33m[AVISO] Linha %d: ", linha);
    vfprintf(stderr, fmt, ap);
    fprintf(stderr, "\033[0m\n");
    va_end(ap);
    num_avisos++;
}

/* ── Controle de blocos e loops ─────────────────────────────────────── */

static int loop_depth = 0;
static CategoriaSimbolo tipo_cond_atual = TIPO_INVALIDO;
static int block_stmt_count[64];
static int block_stmt_depth = -1;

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

#define MAX_CAMPOS_STRUCT 64
typedef struct {
    char             nome[128];
    CategoriaSimbolo tipo;
    int              linha;
} CampoTemp;
static CampoTemp campos_temp[MAX_CAMPOS_STRUCT];
static int       n_campos_temp = 0;

static int num_args_atual = 0;

/*
 * ValSem / struct ValSem_s agora definidos em valsem.h (incluído acima).
 * O typedef "ValSem" fica disponível aqui via esse header.
 */

/* ── Helper: chama tabela_atribuir apenas quando o valor é concreto ─── */
static void atribuir_se_concreto(const char *nome,
                                  CategoriaSimbolo tipo_decl,
                                  ValSem vs) {
    if (!vs.tem_valor) return;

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

/* ── Helpers semânticos ──────────────────────────────────────────────── */

static int tipos_compativeis(CategoriaSimbolo dest, CategoriaSimbolo src) {
    if (src == TIPO_INVALIDO) return 1;
    if (dest == src)          return 1;
    int num_d = (dest == TIPO_STUART || dest == TIPO_KEVIN || dest == TIPO_BOB ||
                 dest == TIPO_WII    || dest == TIPO_WIIII);
    int num_s = (src  == TIPO_STUART || src  == TIPO_KEVIN || src  == TIPO_BOB ||
                 src  == TIPO_WII    || src  == TIPO_WIIII);
    if (num_d && num_s) return 1;
    return 0;
}

static CategoriaSimbolo tipo_dominante(CategoriaSimbolo a, CategoriaSimbolo b) {
    if (a == TIPO_INVALIDO || b == TIPO_INVALIDO) return TIPO_INVALIDO;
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
        registrar_aviso(linha,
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


#line 323 "AnaliseSintatica/parser_minionese.tab.c"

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
  YYSYMBOL_elem_list = 75,                 /* elem_list  */
  YYSYMBOL_struct_decl = 76,               /* struct_decl  */
  YYSYMBOL_77_1 = 77,                      /* $@1  */
  YYSYMBOL_struct_fields = 78,             /* struct_fields  */
  YYSYMBOL_struct_field = 79,              /* struct_field  */
  YYSYMBOL_enum_decl = 80,                 /* enum_decl  */
  YYSYMBOL_81_2 = 81,                      /* $@2  */
  YYSYMBOL_enum_fields = 82,               /* enum_fields  */
  YYSYMBOL_enum_field = 83,                /* enum_field  */
  YYSYMBOL_typedef_decl = 84,              /* typedef_decl  */
  YYSYMBOL_primitive_type = 85,            /* primitive_type  */
  YYSYMBOL_type = 86,                      /* type  */
  YYSYMBOL_func_decl = 87,                 /* func_decl  */
  YYSYMBOL_88_3 = 88,                      /* $@3  */
  YYSYMBOL_return_opt = 89,                /* return_opt  */
  YYSYMBOL_params = 90,                    /* params  */
  YYSYMBOL_param_list = 91,                /* param_list  */
  YYSYMBOL_param = 92,                     /* param  */
  YYSYMBOL_func_call_expr = 93,            /* func_call_expr  */
  YYSYMBOL_94_4 = 94,                      /* $@4  */
  YYSYMBOL_args = 95,                      /* args  */
  YYSYMBOL_arg_list = 96,                  /* arg_list  */
  YYSYMBOL_arg = 97,                       /* arg  */
  YYSYMBOL_main_decl = 98,                 /* main_decl  */
  YYSYMBOL_99_5 = 99,                      /* $@5  */
  YYSYMBOL_stmts = 100,                    /* stmts  */
  YYSYMBOL_stmt = 101,                     /* stmt  */
  YYSYMBOL_break_stmt = 102,               /* break_stmt  */
  YYSYMBOL_assign_stmt = 103,              /* assign_stmt  */
  YYSYMBOL_if_head = 104,                  /* if_head  */
  YYSYMBOL_if_stmt = 105,                  /* if_stmt  */
  YYSYMBOL_if_body = 106,                  /* if_body  */
  YYSYMBOL_107_6 = 107,                    /* $@6  */
  YYSYMBOL_elif_list = 108,                /* elif_list  */
  YYSYMBOL_elif_block = 109,               /* elif_block  */
  YYSYMBOL_110_7 = 110,                    /* $@7  */
  YYSYMBOL_else_block = 111,               /* else_block  */
  YYSYMBOL_112_8 = 112,                    /* $@8  */
  YYSYMBOL_while_stmt = 113,               /* while_stmt  */
  YYSYMBOL_114_9 = 114,                    /* $@9  */
  YYSYMBOL_115_10 = 115,                   /* $@10  */
  YYSYMBOL_for_stmt = 116,                 /* for_stmt  */
  YYSYMBOL_117_11 = 117,                   /* $@11  */
  YYSYMBOL_range_sep = 118,                /* range_sep  */
  YYSYMBOL_foreach_stmt = 119,             /* foreach_stmt  */
  YYSYMBOL_120_12 = 120,                   /* $@12  */
  YYSYMBOL_expr = 121,                     /* expr  */
  YYSYMBOL_variable = 122,                 /* variable  */
  YYSYMBOL_literal = 123                   /* literal  */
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
#define YYLAST   758

/* YYNTOKENS -- Number of terminals.  */
#define YYNTOKENS  66
/* YYNNTS -- Number of nonterminals.  */
#define YYNNTS  58
/* YYNRULES -- Number of rules.  */
#define YYNRULES  134
/* YYNSTATES -- Number of states.  */
#define YYNSTATES  262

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
       0,   382,   382,   384,   389,   390,   394,   395,   396,   405,
     406,   407,   408,   409,   410,   420,   447,   452,   460,   486,
     500,   518,   519,   525,   524,   551,   552,   556,   577,   576,
     597,   598,   602,   615,   634,   643,   661,   662,   663,   664,
     665,   666,   667,   672,   673,   674,   675,   689,   688,   710,
     732,   737,   738,   742,   743,   752,   771,   803,   802,   833,
     834,   838,   839,   843,   853,   852,   866,   867,   872,   873,
     874,   875,   876,   877,   878,   879,   880,   886,   897,   915,
     950,   955,   957,   959,   961,   967,   966,   981,   982,   987,
     986,  1003,  1002,  1015,  1017,  1014,  1038,  1035,  1071,  1072,
    1078,  1077,  1128,  1129,  1130,  1131,  1134,  1135,  1136,  1137,
    1138,  1139,  1142,  1143,  1144,  1145,  1146,  1147,  1150,  1151,
    1154,  1164,  1176,  1179,  1180,  1181,  1186,  1202,  1222,  1235,
    1241,  1247,  1253,  1259,  1265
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
  "array_decl", "elem_list", "struct_decl", "$@1", "struct_fields",
  "struct_field", "enum_decl", "$@2", "enum_fields", "enum_field",
  "typedef_decl", "primitive_type", "type", "func_decl", "$@3",
  "return_opt", "params", "param_list", "param", "func_call_expr", "$@4",
  "args", "arg_list", "arg", "main_decl", "$@5", "stmts", "stmt",
  "break_stmt", "assign_stmt", "if_head", "if_stmt", "if_body", "$@6",
  "elif_list", "elif_block", "$@7", "else_block", "$@8", "while_stmt",
  "$@9", "$@10", "for_stmt", "$@11", "range_sep", "foreach_stmt", "$@12",
  "expr", "variable", "literal", YY_NULLPTR
};

static const char *
yysymbol_name (yysymbol_kind_t yysymbol)
{
  return yytname[yysymbol];
}
#endif

#define YYPACT_NINF (-146)

#define yypact_value_is_default(Yyn) \
  ((Yyn) == YYPACT_NINF)

#define YYTABLE_NINF (-1)

#define yytable_value_is_error(Yyn) \
  0

/* YYPACT[STATE-NUM] -- Index in YYTABLE of the portion describing
   STATE-NUM.  */
static const yytype_int16 yypact[] =
{
       5,   -49,    37,    37,    37,   134,    10,   -28,    34,    38,
       5,  -146,  -146,   -15,   -14,   -12,   -10,    -1,     1,  -146,
    -146,  -146,  -146,  -146,  -146,  -146,  -146,  -146,  -146,  -146,
      53,    80,  -146,    81,    82,    90,    91,    41,    95,  -146,
    -146,  -146,  -146,  -146,  -146,  -146,  -146,  -146,  -146,  -146,
    -146,  -146,  -146,    77,    85,    48,  -146,  -146,  -146,    56,
    -146,    84,   468,  -146,   468,   109,   102,   118,    98,   105,
      63,  -146,  -146,  -146,  -146,  -146,  -146,   122,   468,   468,
     468,   468,  -146,   645,   -43,  -146,   645,    64,    37,   -16,
    -146,   107,   -25,  -146,    87,   -18,   104,   468,   468,   133,
     135,  -146,  -146,  -146,  -146,  -146,    86,  -146,  -146,  -146,
    -146,   542,    37,   114,   101,  -146,   468,   142,  -146,  -146,
     693,   518,   468,   468,   468,   468,   468,   468,   468,   468,
     468,   468,   468,   468,   468,   468,   468,  -146,  -146,   138,
     147,   168,   169,  -146,   175,  -146,   118,  -146,   468,   468,
    -146,   645,   645,   130,   131,  -146,     2,  -146,   170,  -146,
     105,   482,   125,  -146,    51,    51,   149,   149,   149,   149,
     677,   661,    40,    40,   708,   708,    40,    40,   693,  -146,
     136,   141,  -146,  -146,  -146,   563,   500,   144,   186,   196,
    -146,   468,   146,     2,  -146,  -146,   187,   158,  -146,  -146,
    -146,   468,  -146,  -146,   188,  -146,   -29,   159,   200,   626,
    -146,  -146,  -146,   468,   452,   157,   468,   -45,   645,   468,
    -146,  -146,  -146,   210,  -146,  -146,  -146,  -146,   645,  -146,
     584,  -146,   155,   164,  -146,   645,   468,  -146,   605,   242,
     -29,  -146,  -146,   284,  -146,  -146,   468,   645,  -146,  -146,
     219,   326,   368,  -146,  -146,   172,  -146,  -146,  -146,  -146,
     410,  -146
};

/* YYDEFACT[STATE-NUM] -- Default reduction number in state STATE-NUM.
   Performed when YYTABLE does not specify something else to do.  Zero
   means the default is an error.  */
static const yytype_uint8 yydefact[] =
{
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     4,     6,     0,     0,     0,     0,     0,     0,     7,
       3,     8,    46,    36,    37,    38,    39,    40,    41,    42,
       0,     0,    43,     0,     0,     0,     0,     0,     0,    28,
      64,    47,     1,     5,     2,     9,    10,    11,    12,    13,
      14,    44,    45,    16,     0,     0,    35,    23,    34,     0,
      66,     0,     0,    15,     0,     0,     0,     0,     0,    51,
     126,   129,   130,   131,   132,   133,   134,     0,     0,     0,
       0,     0,   125,    17,   124,   123,    18,     0,     0,     0,
      25,    32,     0,    30,     0,   126,     0,     0,     0,     0,
       0,    65,    68,    67,    70,    69,     0,    71,    72,    73,
      74,     0,     0,     0,    52,    53,     0,     0,   119,   118,
     105,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,   120,   121,     0,
      19,     0,     0,    26,     0,    29,     0,    76,     0,     0,
      77,    80,    93,     0,     0,    85,    81,    75,     0,    66,
       0,     0,     0,   122,   112,   113,   114,   115,   117,   116,
     103,   102,   108,   109,   106,   107,   110,   111,   104,   128,
       0,     0,    24,    33,    31,     0,     0,     0,     0,     0,
      66,     0,     0,    82,    87,    83,    55,     0,    54,   127,
      57,     0,    27,    78,   127,    94,     0,     0,     0,     0,
      91,    88,    84,     0,     0,     0,    59,     0,    21,     0,
      66,    99,    98,     0,   100,    86,    89,    66,    56,    50,
       0,    48,     0,    60,    61,    63,     0,    20,     0,     0,
       0,    66,    66,     0,    49,    58,     0,    22,    79,    95,
       0,     0,     0,    92,    62,     0,   101,    90,    96,    66,
       0,    97
};

/* YYPGOTO[NTERM-NUM].  */
static const yytype_int16 yypgoto[] =
{
    -146,  -146,  -146,   214,    11,  -146,  -146,  -146,  -146,  -146,
    -146,  -146,  -146,   139,  -146,  -146,  -146,    92,  -146,   222,
       0,  -146,  -146,  -146,  -146,  -146,    71,  -146,  -146,  -146,
    -146,    -7,   230,  -146,  -145,  -146,  -146,  -146,  -146,  -146,
    -146,  -146,  -146,    39,  -146,    49,  -146,  -146,  -146,  -146,
    -146,  -146,    12,  -146,  -146,   -62,  -146,  -146
};

/* YYDEFGOTO[NTERM-NUM].  */
static const yytype_int16 yydefgoto[] =
{
       0,     9,    10,    11,   102,    13,    63,    14,    15,   217,
      16,    66,    89,    90,    17,    59,    92,    93,    18,    32,
      33,    19,    61,   215,   113,   114,   115,    82,   216,   232,
     233,   234,    20,    60,    68,   103,   104,   105,   106,   107,
     156,   190,   193,   194,   242,   195,   227,   108,   187,   220,
     109,   259,   223,   110,   241,   111,    84,    85
};

/* YYTABLE[YYPACT[STATE-NUM]] -- What to do in state STATE-NUM.  If
   positive, shift that token.  If negative, reduce the rule whose
   number is the opposite.  If YYTABLE_NINF, syntax error.  */
static const yytype_int16 yytable[] =
{
      83,    88,    86,    34,    35,   148,     1,    21,   221,   137,
     138,    12,   236,    39,   197,   237,   118,   119,   120,   121,
     139,    12,     2,     3,     4,     5,    40,     6,   222,     7,
     145,     8,   146,   191,   192,   151,   152,    41,    42,   142,
      22,    45,    46,   149,    47,   208,    48,    23,    24,    25,
      26,    27,    28,    29,   161,    49,    51,    50,    30,    31,
     164,   165,   166,   167,   168,   169,   170,   171,   172,   173,
     174,   175,   176,   177,   178,   239,   122,   123,   124,   125,
     126,   127,   243,    52,    53,    54,   185,   186,   141,   124,
     125,   126,   127,    55,    56,    57,   251,   252,    58,    94,
      62,    95,    71,    72,    73,    74,    75,    76,    64,    65,
      67,    69,   158,    87,   260,     2,     3,     4,     5,    88,
       6,    91,   112,    96,   116,   117,   140,    77,    97,   209,
     144,    98,    99,   100,    78,    79,   153,    36,   154,   218,
     155,   179,    80,   147,    23,    24,    25,    26,    27,    28,
      29,   228,   230,   101,   235,    37,    81,   238,   160,    94,
     150,    95,    71,    72,    73,    74,    75,    76,   159,   162,
     180,   181,   182,   196,   247,     2,     3,     4,     5,   183,
       6,   188,   189,    96,   235,   200,   214,    77,    97,   126,
     206,    98,    99,   100,    78,    79,   201,   202,   205,   207,
     210,    94,    80,    95,    71,    72,    73,    74,    75,    76,
     213,   219,   231,   224,   240,   245,    81,     2,     3,     4,
       5,   246,     6,   255,    43,    96,   258,    38,   143,    77,
      97,   198,   211,    98,    99,   100,    78,    79,   184,   254,
      44,     0,   212,    94,    80,    95,    71,    72,    73,    74,
      75,    76,   250,     0,     0,   225,     0,     0,    81,     2,
       3,     4,     5,     0,     6,     0,     0,    96,     0,     0,
       0,    77,    97,     0,     0,    98,    99,   100,    78,    79,
       0,     0,     0,     0,     0,    94,    80,    95,    71,    72,
      73,    74,    75,    76,     0,     0,     0,   249,     0,     0,
      81,     2,     3,     4,     5,     0,     6,     0,     0,    96,
       0,     0,     0,    77,    97,     0,     0,    98,    99,   100,
      78,    79,     0,     0,     0,     0,     0,    94,    80,    95,
      71,    72,    73,    74,    75,    76,     0,     0,     0,   253,
       0,     0,    81,     2,     3,     4,     5,     0,     6,     0,
       0,    96,     0,     0,     0,    77,    97,     0,     0,    98,
      99,   100,    78,    79,     0,     0,     0,     0,     0,    94,
      80,    95,    71,    72,    73,    74,    75,    76,     0,     0,
       0,   256,     0,     0,    81,     2,     3,     4,     5,     0,
       6,     0,     0,    96,     0,     0,     0,    77,    97,     0,
       0,    98,    99,   100,    78,    79,     0,     0,     0,     0,
       0,    94,    80,    95,    71,    72,    73,    74,    75,    76,
       0,     0,     0,   257,     0,     0,    81,     2,     3,     4,
       5,     0,     6,     0,     0,    96,     0,     0,     0,    77,
      97,     0,     0,    98,    99,   100,    78,    79,     0,     0,
       0,     0,     0,     0,    80,    70,    71,    72,    73,    74,
      75,    76,     0,     0,     0,   261,     0,     0,    81,     0,
       0,    70,    71,    72,    73,    74,    75,    76,     0,     0,
       0,    77,     0,     0,     0,     0,     0,     0,    78,    79,
       0,     0,     0,     0,     0,     0,    80,    77,     0,     0,
       0,     0,     0,     0,    78,    79,     0,     0,   229,     0,
      81,     0,    80,     0,     0,     0,     0,     0,   122,   123,
     124,   125,   126,   127,   128,   129,    81,   130,   131,   132,
     133,   134,   135,   136,     0,     0,   122,   123,   124,   125,
     126,   127,   128,   129,   199,   130,   131,   132,   133,   134,
     135,   136,     0,     0,   122,   123,   124,   125,   126,   127,
     128,   129,   204,   130,   131,   132,   133,   134,   135,   136,
       0,     0,     0,     0,     0,     0,     0,   163,   122,   123,
     124,   125,   126,   127,   128,   129,     0,   130,   131,   132,
     133,   134,   135,   136,     0,     0,     0,     0,   157,   122,
     123,   124,   125,   126,   127,   128,   129,     0,   130,   131,
     132,   133,   134,   135,   136,     0,     0,     0,     0,   203,
     122,   123,   124,   125,   126,   127,   128,   129,     0,   130,
     131,   132,   133,   134,   135,   136,     0,     0,     0,     0,
     244,   122,   123,   124,   125,   126,   127,   128,   129,     0,
     130,   131,   132,   133,   134,   135,   136,     0,     0,     0,
       0,   248,   122,   123,   124,   125,   126,   127,   128,   129,
       0,   130,   131,   132,   133,   134,   135,   136,     0,     0,
     226,   122,   123,   124,   125,   126,   127,   128,   129,     0,
     130,   131,   132,   133,   134,   135,   136,   122,   123,   124,
     125,   126,   127,   128,     0,     0,   130,   131,   132,   133,
     134,   135,   136,   122,   123,   124,   125,   126,   127,     0,
       0,     0,   130,   131,   132,   133,   134,   135,   136,   122,
     123,   124,   125,   126,   127,     0,     0,     0,   130,   131,
     132,   133,   134,   135,   122,   123,   124,   125,   126,   127,
       0,     0,     0,   130,   131,     0,     0,   134,   135
};

static const yytype_int16 yycheck[] =
{
      62,    17,    64,     3,     4,    23,     1,    56,    37,    52,
      53,     0,    57,     3,   159,    60,    78,    79,    80,    81,
      63,    10,    17,    18,    19,    20,    54,    22,    57,    24,
      55,    26,    57,    31,    32,    97,    98,     3,     0,    55,
       3,    56,    56,    61,    56,   190,    56,    10,    11,    12,
      13,    14,    15,    16,   116,    56,     3,    56,    21,    22,
     122,   123,   124,   125,   126,   127,   128,   129,   130,   131,
     132,   133,   134,   135,   136,   220,    36,    37,    38,    39,
      40,    41,   227,     3,     3,     3,   148,   149,    88,    38,
      39,    40,    41,     3,     3,    54,   241,   242,     3,     1,
      23,     3,     4,     5,     6,     7,     8,     9,    23,    61,
      54,    27,   112,     4,   259,    17,    18,    19,    20,    17,
      22,     3,    17,    25,    61,     3,    62,    29,    30,   191,
      23,    33,    34,    35,    36,    37,     3,     3,     3,   201,
      54,     3,    44,    56,    10,    11,    12,    13,    14,    15,
      16,   213,   214,    55,   216,    21,    58,   219,    57,     1,
      56,     3,     4,     5,     6,     7,     8,     9,    54,    27,
      23,     3,     3,     3,   236,    17,    18,    19,    20,     4,
      22,    51,    51,    25,   246,    60,    28,    29,    30,    40,
       4,    33,    34,    35,    36,    37,    60,    56,    54,     3,
      54,     1,    44,     3,     4,     5,     6,     7,     8,     9,
      23,    23,    55,    54,     4,    60,    58,    17,    18,    19,
      20,    57,    22,     4,    10,    25,    54,     5,    89,    29,
      30,   160,   193,    33,    34,    35,    36,    37,   146,   246,
      10,    -1,   193,     1,    44,     3,     4,     5,     6,     7,
       8,     9,   240,    -1,    -1,    55,    -1,    -1,    58,    17,
      18,    19,    20,    -1,    22,    -1,    -1,    25,    -1,    -1,
      -1,    29,    30,    -1,    -1,    33,    34,    35,    36,    37,
      -1,    -1,    -1,    -1,    -1,     1,    44,     3,     4,     5,
       6,     7,     8,     9,    -1,    -1,    -1,    55,    -1,    -1,
      58,    17,    18,    19,    20,    -1,    22,    -1,    -1,    25,
      -1,    -1,    -1,    29,    30,    -1,    -1,    33,    34,    35,
      36,    37,    -1,    -1,    -1,    -1,    -1,     1,    44,     3,
       4,     5,     6,     7,     8,     9,    -1,    -1,    -1,    55,
      -1,    -1,    58,    17,    18,    19,    20,    -1,    22,    -1,
      -1,    25,    -1,    -1,    -1,    29,    30,    -1,    -1,    33,
      34,    35,    36,    37,    -1,    -1,    -1,    -1,    -1,     1,
      44,     3,     4,     5,     6,     7,     8,     9,    -1,    -1,
      -1,    55,    -1,    -1,    58,    17,    18,    19,    20,    -1,
      22,    -1,    -1,    25,    -1,    -1,    -1,    29,    30,    -1,
      -1,    33,    34,    35,    36,    37,    -1,    -1,    -1,    -1,
      -1,     1,    44,     3,     4,     5,     6,     7,     8,     9,
      -1,    -1,    -1,    55,    -1,    -1,    58,    17,    18,    19,
      20,    -1,    22,    -1,    -1,    25,    -1,    -1,    -1,    29,
      30,    -1,    -1,    33,    34,    35,    36,    37,    -1,    -1,
      -1,    -1,    -1,    -1,    44,     3,     4,     5,     6,     7,
       8,     9,    -1,    -1,    -1,    55,    -1,    -1,    58,    -1,
      -1,     3,     4,     5,     6,     7,     8,     9,    -1,    -1,
      -1,    29,    -1,    -1,    -1,    -1,    -1,    -1,    36,    37,
      -1,    -1,    -1,    -1,    -1,    -1,    44,    29,    -1,    -1,
      -1,    -1,    -1,    -1,    36,    37,    -1,    -1,    56,    -1,
      58,    -1,    44,    -1,    -1,    -1,    -1,    -1,    36,    37,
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
      -1,    45,    46,    47,    48,    49,    50,    51,    -1,    -1,
      54,    36,    37,    38,    39,    40,    41,    42,    43,    -1,
      45,    46,    47,    48,    49,    50,    51,    36,    37,    38,
      39,    40,    41,    42,    -1,    -1,    45,    46,    47,    48,
      49,    50,    51,    36,    37,    38,    39,    40,    41,    -1,
      -1,    -1,    45,    46,    47,    48,    49,    50,    51,    36,
      37,    38,    39,    40,    41,    -1,    -1,    -1,    45,    46,
      47,    48,    49,    50,    36,    37,    38,    39,    40,    41,
      -1,    -1,    -1,    45,    46,    -1,    -1,    49,    50
};

/* YYSTOS[STATE-NUM] -- The symbol kind of the accessing symbol of
   state STATE-NUM.  */
static const yytype_int8 yystos[] =
{
       0,     1,    17,    18,    19,    20,    22,    24,    26,    67,
      68,    69,    70,    71,    73,    74,    76,    80,    84,    87,
      98,    56,     3,    10,    11,    12,    13,    14,    15,    16,
      21,    22,    85,    86,    86,    86,     3,    21,    85,     3,
      54,     3,     0,    69,    98,    56,    56,    56,    56,    56,
      56,     3,     3,     3,     3,     3,     3,    54,     3,    81,
      99,    88,    23,    72,    23,    61,    77,    54,   100,    27,
       3,     4,     5,     6,     7,     8,     9,    29,    36,    37,
      44,    58,    93,   121,   122,   123,   121,     4,    17,    78,
      79,     3,    82,    83,     1,     3,    25,    30,    33,    34,
      35,    55,    70,   101,   102,   103,   104,   105,   113,   116,
     119,   121,    17,    90,    91,    92,    61,     3,   121,   121,
     121,   121,    36,    37,    38,    39,    40,    41,    42,    43,
      45,    46,    47,    48,    49,    50,    51,    52,    53,    63,
      62,    86,    55,    79,    23,    55,    57,    56,    23,    61,
      56,   121,   121,     3,     3,    54,   106,    56,    86,    54,
      57,   121,    27,    59,   121,   121,   121,   121,   121,   121,
     121,   121,   121,   121,   121,   121,   121,   121,   121,     3,
      23,     3,     3,     4,    83,   121,   121,   114,    51,    51,
     107,    31,    32,   108,   109,   111,     3,   100,    92,    62,
      60,    60,    56,    56,    62,    54,     4,     3,   100,   121,
      54,   109,   111,    23,    28,    89,    94,    75,   121,    23,
     115,    37,    57,   118,    54,    55,    54,   112,   121,    56,
     121,    55,    95,    96,    97,   121,    57,    60,   121,   100,
       4,   120,   110,   100,    56,    60,    57,   121,    56,    55,
     118,   100,   100,    55,    97,     4,    55,    55,    54,   117,
     100,    55
};

/* YYR1[RULE-NUM] -- Symbol kind of the left-hand side of rule RULE-NUM.  */
static const yytype_int8 yyr1[] =
{
       0,    66,    67,    67,    68,    68,    69,    69,    69,    70,
      70,    70,    70,    70,    70,    71,    72,    72,    73,    74,
      74,    75,    75,    77,    76,    78,    78,    79,    81,    80,
      82,    82,    83,    83,    84,    84,    85,    85,    85,    85,
      85,    85,    85,    86,    86,    86,    86,    88,    87,    89,
      89,    90,    90,    91,    91,    92,    92,    94,    93,    95,
      95,    96,    96,    97,    99,    98,   100,   100,   101,   101,
     101,   101,   101,   101,   101,   101,   101,   102,   103,   103,
     104,   105,   105,   105,   105,   107,   106,   108,   108,   110,
     109,   112,   111,   114,   115,   113,   117,   116,   118,   118,
     120,   119,   121,   121,   121,   121,   121,   121,   121,   121,
     121,   121,   121,   121,   121,   121,   121,   121,   121,   121,
     121,   121,   121,   121,   121,   121,   122,   122,   122,   123,
     123,   123,   123,   123,   123
};

/* YYR2[RULE-NUM] -- Number of symbols on the right-hand side of rule RULE-NUM.  */
static const yytype_int8 yyr2[] =
{
       0,     2,     2,     1,     1,     2,     1,     1,     2,     2,
       2,     2,     2,     2,     2,     4,     0,     2,     5,     6,
      10,     1,     3,     0,     7,     1,     2,     4,     0,     6,
       1,     3,     1,     3,     3,     3,     1,     1,     1,     1,
       1,     1,     1,     1,     2,     2,     1,     0,     9,     3,
       2,     0,     1,     1,     3,     3,     5,     0,     7,     0,
       1,     1,     3,     1,     0,     5,     0,     2,     1,     1,
       1,     1,     1,     1,     1,     2,     2,     2,     4,     7,
       2,     2,     3,     3,     4,     0,     4,     1,     2,     0,
       6,     0,     5,     0,     0,     7,     0,    12,     1,     1,
       0,     8,     3,     3,     3,     2,     3,     3,     3,     3,
       3,     3,     3,     3,     3,     3,     3,     3,     2,     2,
       2,     2,     3,     1,     1,     1,     1,     4,     3,     1,
       1,     1,     1,     1,     1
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
#line 383 "AnaliseSintatica/parser_minionese.y"
        { fprintf(stderr, "\033[1;36m[PARSER] Programa com funções + main\033[0m\n"); }
#line 1727 "AnaliseSintatica/parser_minionese.tab.c"
    break;

  case 3: /* programa: main_decl  */
#line 385 "AnaliseSintatica/parser_minionese.y"
        { fprintf(stderr, "\033[1;36m[PARSER] Programa contendo apenas main\033[0m\n"); }
#line 1733 "AnaliseSintatica/parser_minionese.tab.c"
    break;

  case 8: /* top_item: error TOK_STMT_END  */
#line 397 "AnaliseSintatica/parser_minionese.y"
        { yyerrok; yyclearin; }
#line 1739 "AnaliseSintatica/parser_minionese.tab.c"
    break;

  case 15: /* var_decl: TOK_KW_DECL type TOK_ID var_init_opt  */
#line 421 "AnaliseSintatica/parser_minionese.y"
        {
            if (tabela_declarar(escopo_atual, (yyvsp[-1].str), (yyvsp[-2].cat), yylineno) != 0) {
                registrar_erro(yylineno, "variável '%s' já declarada neste escopo", (yyvsp[-1].str));
            } else {
                if ((yyvsp[0].val).tipo != TIPO_INVALIDO) {
                    /* Há expressão de inicialização: verifica tipo */
                    if (!tipos_compativeis((yyvsp[-2].cat), (yyvsp[0].val).tipo)) {
                        registrar_erro(yylineno,
                            "variável '%s': tipo incompatível — declarada como '%s', "
                            "mas inicializada com '%s'",
                            (yyvsp[-1].str), enum_para_tipo((yyvsp[-2].cat)), enum_para_tipo((yyvsp[0].val).tipo));
                    }
                    /* Armazena valor literal se disponível */
                    atribuir_se_concreto((yyvsp[-1].str), (yyvsp[-2].cat), (yyvsp[0].val));
                    /* Marca como inicializado mesmo que o valor seja de runtime */
                    Simbolo *s = tabela_buscar(escopo_atual, (yyvsp[-1].str));
                    if (s) s->inicializado = 1;
                }
                fprintf(stderr, "\033[1;32m Variável declarada: %s (%s)\033[0m\n",
                        (yyvsp[-1].str), enum_para_tipo((yyvsp[-2].cat)));
            }
        }
#line 1766 "AnaliseSintatica/parser_minionese.tab.c"
    break;

  case 16: /* var_init_opt: %empty  */
#line 447 "AnaliseSintatica/parser_minionese.y"
        {
            (yyval.val).tipo      = TIPO_INVALIDO;
            (yyval.val).tem_valor = 0;
            (yyval.val).v.ival    = 0;
        }
#line 1776 "AnaliseSintatica/parser_minionese.tab.c"
    break;

  case 17: /* var_init_opt: TOK_KW_ASSIGN expr  */
#line 453 "AnaliseSintatica/parser_minionese.y"
        {
            (yyval.val) = (yyvsp[0].val);
        }
#line 1784 "AnaliseSintatica/parser_minionese.tab.c"
    break;

  case 18: /* const_decl: TOK_KW_CONST type TOK_ID TOK_KW_ASSIGN expr  */
#line 461 "AnaliseSintatica/parser_minionese.y"
        {
            if (!tipos_compativeis((yyvsp[-3].cat), (yyvsp[0].val).tipo)) {
                registrar_erro(yylineno,
                    "constante '%s': tipo incompatível — declarada como '%s', "
                    "mas inicializada com '%s'",
                    (yyvsp[-2].str), enum_para_tipo((yyvsp[-3].cat)), enum_para_tipo((yyvsp[0].val).tipo));
            }
            if (tabela_declarar(escopo_atual, (yyvsp[-2].str), (yyvsp[-3].cat), yylineno) == 0) {
                Simbolo *s = tabela_buscar(escopo_atual, (yyvsp[-2].str));
                if (s) {
                    s->inicializado = 1;
                    /* Armazena valor literal na tabela */
                    atribuir_se_concreto((yyvsp[-2].str), (yyvsp[-3].cat), (yyvsp[0].val));
                    s->constante    = 1;
                }
                fprintf(stderr, "\033[1;35m Constante declarada: %s (%s)\033[0m\n",
                        (yyvsp[-2].str), enum_para_tipo((yyvsp[-3].cat)));
            } else {
                registrar_erro(yylineno, "constante '%s' já declarada", (yyvsp[-2].str));
            }
        }
#line 1810 "AnaliseSintatica/parser_minionese.tab.c"
    break;

  case 19: /* array_decl: TOK_KW_ARRAY type TOK_ID TOK_BRACKET_OPEN TOK_LIT_INT TOK_BRACKET_CLOSE  */
#line 487 "AnaliseSintatica/parser_minionese.y"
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
#line 1828 "AnaliseSintatica/parser_minionese.tab.c"
    break;

  case 20: /* array_decl: TOK_KW_ARRAY type TOK_ID TOK_BRACKET_OPEN TOK_LIT_INT TOK_BRACKET_CLOSE TOK_KW_ASSIGN TOK_PIPE elem_list TOK_PIPE  */
#line 502 "AnaliseSintatica/parser_minionese.y"
        {
            int tam = atoi((yyvsp[-5].str));
            if (tabela_declarar(escopo_atual, (yyvsp[-7].str), TIPO_TROPA, yylineno) == 0) {
                tabela_inicializar_vetor(escopo_atual, (yyvsp[-7].str), tam, (yyvsp[-8].cat), yylineno);
                Simbolo *sv = tabela_buscar(escopo_atual, (yyvsp[-7].str));
                if (sv) sv->inicializado = 1;
                fprintf(stderr,
                    "\033[1;32m Vetor declarado com inicialização: %s[%d] de %s\033[0m\n",
                    (yyvsp[-7].str), tam, enum_para_tipo((yyvsp[-8].cat)));
            } else {
                registrar_erro(yylineno, "vetor '%s' já declarado", (yyvsp[-7].str));
            }
        }
#line 1846 "AnaliseSintatica/parser_minionese.tab.c"
    break;

  case 23: /* $@1: %empty  */
#line 525 "AnaliseSintatica/parser_minionese.y"
        { n_campos_temp = 0; }
#line 1852 "AnaliseSintatica/parser_minionese.tab.c"
    break;

  case 24: /* struct_decl: TOK_KW_TYPEDEF TOK_KW_STRUCT TOK_BLOCK_OPEN $@1 struct_fields TOK_BLOCK_CLOSE TOK_ID  */
#line 527 "AnaliseSintatica/parser_minionese.y"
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
#line 1878 "AnaliseSintatica/parser_minionese.tab.c"
    break;

  case 27: /* struct_field: TOK_KW_DECL type TOK_ID TOK_STMT_END  */
#line 557 "AnaliseSintatica/parser_minionese.y"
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
#line 1898 "AnaliseSintatica/parser_minionese.tab.c"
    break;

  case 28: /* $@2: %empty  */
#line 577 "AnaliseSintatica/parser_minionese.y"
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
#line 1913 "AnaliseSintatica/parser_minionese.tab.c"
    break;

  case 29: /* enum_decl: TOK_KW_ENUM TOK_ID $@2 TOK_BLOCK_OPEN enum_fields TOK_BLOCK_CLOSE  */
#line 588 "AnaliseSintatica/parser_minionese.y"
        {
            fprintf(stderr, "\033[1;33m Enum '%s' finalizado\033[0m\n",
                    enum_corrente ? enum_corrente : "?");
            enum_corrente = NULL;
            enum_idx      = 0;
        }
#line 1924 "AnaliseSintatica/parser_minionese.tab.c"
    break;

  case 32: /* enum_field: TOK_ID  */
#line 603 "AnaliseSintatica/parser_minionese.y"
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
#line 1941 "AnaliseSintatica/parser_minionese.tab.c"
    break;

  case 33: /* enum_field: TOK_ID TOK_KW_ASSIGN TOK_LIT_INT  */
#line 616 "AnaliseSintatica/parser_minionese.y"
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
#line 1960 "AnaliseSintatica/parser_minionese.tab.c"
    break;

  case 34: /* typedef_decl: TOK_KW_TYPEDEF primitive_type TOK_ID  */
#line 635 "AnaliseSintatica/parser_minionese.y"
        {
            if (tabela_declarar_typedef(escopo_atual, (yyvsp[0].str), (yyvsp[-1].cat), NULL, yylineno) == 0) {
                fprintf(stderr, "\033[0;37m Typedef: %s -> %s\033[0m\n",
                        (yyvsp[0].str), enum_para_tipo((yyvsp[-1].cat)));
            } else {
                registrar_erro(yylineno, "typedef '%s' já declarado", (yyvsp[0].str));
            }
        }
#line 1973 "AnaliseSintatica/parser_minionese.tab.c"
    break;

  case 35: /* typedef_decl: TOK_KW_TYPEDEF TOK_ID TOK_ID  */
#line 644 "AnaliseSintatica/parser_minionese.y"
        {
            Simbolo *alvo = tabela_resolver_gelato(escopo_atual, (yyvsp[-1].str));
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
#line 1991 "AnaliseSintatica/parser_minionese.tab.c"
    break;

  case 36: /* primitive_type: TOK_TYPE_INT  */
#line 661 "AnaliseSintatica/parser_minionese.y"
                      { (yyval.cat) = TIPO_STUART;    }
#line 1997 "AnaliseSintatica/parser_minionese.tab.c"
    break;

  case 37: /* primitive_type: TOK_TYPE_LONG  */
#line 662 "AnaliseSintatica/parser_minionese.y"
                      { (yyval.cat) = TIPO_KEVIN;     }
#line 2003 "AnaliseSintatica/parser_minionese.tab.c"
    break;

  case 38: /* primitive_type: TOK_TYPE_SHORT  */
#line 663 "AnaliseSintatica/parser_minionese.y"
                      { (yyval.cat) = TIPO_BOB;       }
#line 2009 "AnaliseSintatica/parser_minionese.tab.c"
    break;

  case 39: /* primitive_type: TOK_TYPE_FLOAT  */
#line 664 "AnaliseSintatica/parser_minionese.y"
                      { (yyval.cat) = TIPO_WII;       }
#line 2015 "AnaliseSintatica/parser_minionese.tab.c"
    break;

  case 40: /* primitive_type: TOK_TYPE_DOUBLE  */
#line 665 "AnaliseSintatica/parser_minionese.y"
                      { (yyval.cat) = TIPO_WIIII;     }
#line 2021 "AnaliseSintatica/parser_minionese.tab.c"
    break;

  case 41: /* primitive_type: TOK_TYPE_BOOL  */
#line 666 "AnaliseSintatica/parser_minionese.y"
                      { (yyval.cat) = TIPO_MOODI;     }
#line 2027 "AnaliseSintatica/parser_minionese.tab.c"
    break;

  case 42: /* primitive_type: TOK_TYPE_STRING  */
#line 667 "AnaliseSintatica/parser_minionese.y"
                      { (yyval.cat) = TIPO_BLABLABLA; }
#line 2033 "AnaliseSintatica/parser_minionese.tab.c"
    break;

  case 43: /* type: primitive_type  */
#line 672 "AnaliseSintatica/parser_minionese.y"
                           { (yyval.cat) = (yyvsp[0].cat); }
#line 2039 "AnaliseSintatica/parser_minionese.tab.c"
    break;

  case 44: /* type: TOK_KW_STRUCT TOK_ID  */
#line 673 "AnaliseSintatica/parser_minionese.y"
                           { (yyval.cat) = TIPO_GELATO; }
#line 2045 "AnaliseSintatica/parser_minionese.tab.c"
    break;

  case 45: /* type: TOK_KW_ENUM TOK_ID  */
#line 674 "AnaliseSintatica/parser_minionese.y"
                           { (yyval.cat) = TIPO_ENUM;   }
#line 2051 "AnaliseSintatica/parser_minionese.tab.c"
    break;

  case 46: /* type: TOK_ID  */
#line 676 "AnaliseSintatica/parser_minionese.y"
        {
            (yyval.cat) = tabela_resolver_tipo(escopo_atual, TIPO_INVALIDO, (yyvsp[0].str));
            if ((yyval.cat) == TIPO_INVALIDO)
                registrar_erro(yylineno, "tipo '%s' não reconhecido", (yyvsp[0].str));
        }
#line 2061 "AnaliseSintatica/parser_minionese.tab.c"
    break;

  case 47: /* $@3: %empty  */
#line 689 "AnaliseSintatica/parser_minionese.y"
        {
            if (tabela_declarar(escopo_atual, (yyvsp[0].str), TIPO_FUNCAO, yylineno) == 0) {
                func_corrente = (yyvsp[0].str);
                fprintf(stderr, "\033[1;36m Função declarada: %s\033[0m\n", (yyvsp[0].str));
            } else {
                registrar_erro(yylineno, "função '%s' já declarada", (yyvsp[0].str));
                func_corrente = NULL;
            }
            criar_novo_escopo();
        }
#line 2076 "AnaliseSintatica/parser_minionese.tab.c"
    break;

  case 48: /* func_decl: TOK_KW_FUNC_DECL TOK_ID $@3 TOK_KW_PARAM params TOK_BLOCK_OPEN stmts return_opt TOK_BLOCK_CLOSE  */
#line 701 "AnaliseSintatica/parser_minionese.y"
        {
            fprintf(stderr, "\033[1;36m Função '%s' processada\033[0m\n",
                    func_corrente ? func_corrente : "?");
            fechar_escopo();
            func_corrente = NULL;
        }
#line 2087 "AnaliseSintatica/parser_minionese.tab.c"
    break;

  case 49: /* return_opt: TOK_KW_RETURN expr TOK_STMT_END  */
#line 711 "AnaliseSintatica/parser_minionese.y"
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
        }
#line 2113 "AnaliseSintatica/parser_minionese.tab.c"
    break;

  case 50: /* return_opt: TOK_KW_RETURN TOK_STMT_END  */
#line 733 "AnaliseSintatica/parser_minionese.y"
        { /* retorno void */ }
#line 2119 "AnaliseSintatica/parser_minionese.tab.c"
    break;

  case 55: /* param: TOK_KW_DECL type TOK_ID  */
#line 753 "AnaliseSintatica/parser_minionese.y"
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
#line 2142 "AnaliseSintatica/parser_minionese.tab.c"
    break;

  case 56: /* param: TOK_KW_DECL type TOK_ID TOK_KW_ASSIGN expr  */
#line 772 "AnaliseSintatica/parser_minionese.y"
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
#line 2173 "AnaliseSintatica/parser_minionese.tab.c"
    break;

  case 57: /* $@4: %empty  */
#line 803 "AnaliseSintatica/parser_minionese.y"
        { num_args_atual = 0; }
#line 2179 "AnaliseSintatica/parser_minionese.tab.c"
    break;

  case 58: /* func_call_expr: TOK_KW_CALL TOK_ID TOK_KW_PARAM TOK_PIPE $@4 args TOK_PIPE  */
#line 805 "AnaliseSintatica/parser_minionese.y"
        {
            Simbolo *f = tabela_buscar_hierarquica(escopo_atual, (yyvsp[-5].str));
            if (!f) {
                registrar_erro(yylineno, "função '%s' não declarada", (yyvsp[-5].str));
                (yyval.cat) = TIPO_INVALIDO;
            } else if (f->categoria != TIPO_FUNCAO) {
                registrar_erro(yylineno, "'%s' não é uma função", (yyvsp[-5].str));
                (yyval.cat) = TIPO_INVALIDO;
            } else {
                if (num_args_atual != f->dados.func.n_params) {
                    registrar_erro(yylineno,
                        "chamada a '%s': esperado %d argumento(s), "
                        "recebido %d",
                        (yyvsp[-5].str), f->dados.func.n_params, num_args_atual);
                }
                (yyval.cat) = (f->dados.func.tipo_retorno != NULL)
                     ? *f->dados.func.tipo_retorno
                     : TIPO_INVALIDO;
                f->usado = 1;
                fprintf(stderr,
                    "\033[0;37m Chamada de função: %s(%d arg(s))\033[0m\n",
                    (yyvsp[-5].str), num_args_atual);
            }
            num_args_atual = 0;
        }
#line 2209 "AnaliseSintatica/parser_minionese.tab.c"
    break;

  case 63: /* arg: expr  */
#line 844 "AnaliseSintatica/parser_minionese.y"
        { num_args_atual++; }
#line 2215 "AnaliseSintatica/parser_minionese.tab.c"
    break;

  case 64: /* $@5: %empty  */
#line 853 "AnaliseSintatica/parser_minionese.y"
        { criar_novo_escopo(); }
#line 2221 "AnaliseSintatica/parser_minionese.tab.c"
    break;

  case 65: /* main_decl: TOK_KW_MAIN TOK_BLOCK_OPEN $@5 stmts TOK_BLOCK_CLOSE  */
#line 855 "AnaliseSintatica/parser_minionese.y"
        {
            fprintf(stderr, "\033[1;32m Bloco main encerrado\033[0m\n");
            fechar_escopo();
        }
#line 2230 "AnaliseSintatica/parser_minionese.tab.c"
    break;

  case 67: /* stmts: stmts stmt  */
#line 868 "AnaliseSintatica/parser_minionese.y"
        { record_stmt(); }
#line 2236 "AnaliseSintatica/parser_minionese.tab.c"
    break;

  case 76: /* stmt: error TOK_STMT_END  */
#line 881 "AnaliseSintatica/parser_minionese.y"
        { yyerrok; yyclearin; }
#line 2242 "AnaliseSintatica/parser_minionese.tab.c"
    break;

  case 77: /* break_stmt: TOK_KW_BREAK TOK_STMT_END  */
#line 887 "AnaliseSintatica/parser_minionese.y"
        {
            if (loop_depth == 0)
                registrar_aviso(yylineno, "break (stopa) fora de loop");
            else
                fprintf(stderr, "\033[0;33m break (stopa)\033[0m\n");
        }
#line 2253 "AnaliseSintatica/parser_minionese.tab.c"
    break;

  case 78: /* assign_stmt: TOK_ID TOK_KW_ASSIGN expr TOK_STMT_END  */
#line 898 "AnaliseSintatica/parser_minionese.y"
        {
            Simbolo *v = tabela_buscar_hierarquica(escopo_atual, (yyvsp[-3].str));
            if (!v) {
                registrar_erro(yylineno, "variável '%s' não declarada", (yyvsp[-3].str));
            } else if (v->constante) {
                registrar_erro(yylineno,
                    "'%s' é constante e não pode ser reatribuída", (yyvsp[-3].str));
            } else if (!tipos_compativeis(v->categoria, (yyvsp[-1].val).tipo)) {
                registrar_erro(yylineno,
                    "atribuição incompatível: '%s' é '%s', expressão é '%s'",
                    (yyvsp[-3].str), enum_para_tipo(v->categoria), enum_para_tipo((yyvsp[-1].val).tipo));
            } else {
                atribuir_se_concreto((yyvsp[-3].str), v->categoria, (yyvsp[-1].val));
                v->inicializado = 1;
                fprintf(stderr, "\033[0;35m Atribuição: %s\033[0m\n", (yyvsp[-3].str));
            }
        }
#line 2275 "AnaliseSintatica/parser_minionese.tab.c"
    break;

  case 79: /* assign_stmt: TOK_ID TOK_BRACKET_OPEN expr TOK_BRACKET_CLOSE TOK_KW_ASSIGN expr TOK_STMT_END  */
#line 916 "AnaliseSintatica/parser_minionese.y"
        {
            Simbolo *v = tabela_buscar_hierarquica(escopo_atual, (yyvsp[-6].str));
            if (!v) {
                registrar_erro(yylineno, "vetor '%s' não declarado", (yyvsp[-6].str));
            } else if (v->categoria != TIPO_TROPA) {
                registrar_erro(yylineno, "'%s' não é um vetor", (yyvsp[-6].str));
            } else {
                if (!tipos_compativeis(v->dados.tropa.tipo_elemento, (yyvsp[-1].val).tipo)) {
                    registrar_erro(yylineno,
                        "atribuição em '%s[...]': elemento é '%s', "
                        "expressão é '%s'",
                        (yyvsp[-6].str),
                        enum_para_tipo(v->dados.tropa.tipo_elemento),
                        enum_para_tipo((yyvsp[-1].val).tipo));
                }
                if ((yyvsp[-4].val).tipo != TIPO_STUART && (yyvsp[-4].val).tipo != TIPO_KEVIN &&
                    (yyvsp[-4].val).tipo != TIPO_BOB   && (yyvsp[-4].val).tipo != TIPO_INVALIDO) {
                    registrar_aviso(yylineno,
                        "índice de '%s[...]' não é inteiro (é '%s')",
                        (yyvsp[-6].str), enum_para_tipo((yyvsp[-4].val).tipo));
                }
                fprintf(stderr, "\033[0;35m Atribuição em vetor: %s[...]\033[0m\n", (yyvsp[-6].str));
            }
        }
#line 2304 "AnaliseSintatica/parser_minionese.tab.c"
    break;

  case 80: /* if_head: TOK_KW_IF expr  */
#line 951 "AnaliseSintatica/parser_minionese.y"
        { tipo_cond_atual = (yyvsp[0].val).tipo; }
#line 2310 "AnaliseSintatica/parser_minionese.tab.c"
    break;

  case 81: /* if_stmt: if_head if_body  */
#line 956 "AnaliseSintatica/parser_minionese.y"
        { fprintf(stderr, "\033[0;36m if simples processado\033[0m\n"); }
#line 2316 "AnaliseSintatica/parser_minionese.tab.c"
    break;

  case 82: /* if_stmt: if_head if_body elif_list  */
#line 958 "AnaliseSintatica/parser_minionese.y"
        { fprintf(stderr, "\033[0;36m if com elif(s) processado\033[0m\n"); }
#line 2322 "AnaliseSintatica/parser_minionese.tab.c"
    break;

  case 83: /* if_stmt: if_head if_body else_block  */
#line 960 "AnaliseSintatica/parser_minionese.y"
        { fprintf(stderr, "\033[0;36m if com else processado\033[0m\n"); }
#line 2328 "AnaliseSintatica/parser_minionese.tab.c"
    break;

  case 84: /* if_stmt: if_head if_body elif_list else_block  */
#line 962 "AnaliseSintatica/parser_minionese.y"
        { fprintf(stderr, "\033[0;36m if com elif(s) e else processado\033[0m\n"); }
#line 2334 "AnaliseSintatica/parser_minionese.tab.c"
    break;

  case 85: /* $@6: %empty  */
#line 967 "AnaliseSintatica/parser_minionese.y"
        {
            verificar_condicao(tipo_cond_atual, yylineno);
            criar_novo_escopo();
            push_stmt_block();
        }
#line 2344 "AnaliseSintatica/parser_minionese.tab.c"
    break;

  case 86: /* if_body: TOK_BLOCK_OPEN $@6 stmts TOK_BLOCK_CLOSE  */
#line 973 "AnaliseSintatica/parser_minionese.y"
        {
            int n = pop_stmt_block();
            if (n == 0) registrar_aviso(yylineno, "if com corpo vazio");
            fechar_escopo();
        }
#line 2354 "AnaliseSintatica/parser_minionese.tab.c"
    break;

  case 89: /* $@7: %empty  */
#line 987 "AnaliseSintatica/parser_minionese.y"
        {
            tipo_cond_atual = (yyvsp[-1].val).tipo;
            verificar_condicao(tipo_cond_atual, yylineno);
            criar_novo_escopo();
            push_stmt_block();
        }
#line 2365 "AnaliseSintatica/parser_minionese.tab.c"
    break;

  case 90: /* elif_block: TOK_KW_ELIF expr TOK_BLOCK_OPEN $@7 stmts TOK_BLOCK_CLOSE  */
#line 994 "AnaliseSintatica/parser_minionese.y"
        {
            int n = pop_stmt_block();
            if (n == 0) registrar_aviso(yylineno, "elif com corpo vazio");
            fechar_escopo();
        }
#line 2375 "AnaliseSintatica/parser_minionese.tab.c"
    break;

  case 91: /* $@8: %empty  */
#line 1003 "AnaliseSintatica/parser_minionese.y"
        { criar_novo_escopo(); push_stmt_block(); }
#line 2381 "AnaliseSintatica/parser_minionese.tab.c"
    break;

  case 92: /* else_block: TOK_KW_ELSE TOK_BLOCK_OPEN $@8 stmts TOK_BLOCK_CLOSE  */
#line 1005 "AnaliseSintatica/parser_minionese.y"
        {
            int n = pop_stmt_block();
            if (n == 0) registrar_aviso(yylineno, "else com corpo vazio");
            fechar_escopo();
        }
#line 2391 "AnaliseSintatica/parser_minionese.tab.c"
    break;

  case 93: /* $@9: %empty  */
#line 1015 "AnaliseSintatica/parser_minionese.y"
        { tipo_cond_atual = (yyvsp[0].val).tipo; }
#line 2397 "AnaliseSintatica/parser_minionese.tab.c"
    break;

  case 94: /* $@10: %empty  */
#line 1017 "AnaliseSintatica/parser_minionese.y"
        {
            verificar_condicao(tipo_cond_atual, yylineno);
            criar_novo_escopo();
            push_stmt_block();
            loop_depth++;
        }
#line 2408 "AnaliseSintatica/parser_minionese.tab.c"
    break;

  case 95: /* while_stmt: TOK_KW_WHILE expr $@9 TOK_BLOCK_OPEN $@10 stmts TOK_BLOCK_CLOSE  */
#line 1024 "AnaliseSintatica/parser_minionese.y"
        {
            int n = pop_stmt_block();
            fechar_escopo();
            if (n == 0) registrar_aviso(yylineno, "while com corpo vazio");
            loop_depth--;
            fprintf(stderr, "\033[1;30m while processado\033[0m\n");
        }
#line 2420 "AnaliseSintatica/parser_minionese.tab.c"
    break;

  case 96: /* $@11: %empty  */
#line 1038 "AnaliseSintatica/parser_minionese.y"
        {
            int inicio = atoi((yyvsp[-5].str));
            int fim    = atoi((yyvsp[-3].str));
            int passo  = atoi((yyvsp[-1].str));
            if (passo == 0)
                registrar_aviso(yylineno, "for com passo 0 (loop infinito)");
            else if (inicio == fim)
                registrar_aviso(yylineno, "for com início igual ao fim (corpo nunca executa)");
            criar_novo_escopo();
            push_stmt_block();
            loop_depth++;
            if (tabela_declarar(escopo_atual, (yyvsp[-7].str), TIPO_STUART, yylineno) == 0) {
                Simbolo *it = tabela_buscar(escopo_atual, (yyvsp[-7].str));
                if (it) {
                    it->inicializado = 1;
                    it->usado        = 1;
                }
                tabela_atribuir(escopo_atual, (yyvsp[-7].str), &inicio);
            }
        }
#line 2445 "AnaliseSintatica/parser_minionese.tab.c"
    break;

  case 97: /* for_stmt: TOK_KW_FOR TOK_ID TOK_OP_IN TOK_LIT_INT range_sep TOK_LIT_INT range_sep TOK_LIT_INT TOK_BLOCK_OPEN $@11 stmts TOK_BLOCK_CLOSE  */
#line 1059 "AnaliseSintatica/parser_minionese.y"
        {
            int n = pop_stmt_block();
            if (n == 0) registrar_aviso(yylineno, "for com corpo vazio");
            fprintf(stderr, "\033[1;30m for: %s em %s..%s (step %s)\033[0m\n",
                    (yyvsp[-10].str), (yyvsp[-8].str), (yyvsp[-6].str), (yyvsp[-4].str));
            fechar_escopo();
            loop_depth--;
        }
#line 2458 "AnaliseSintatica/parser_minionese.tab.c"
    break;

  case 100: /* $@12: %empty  */
#line 1078 "AnaliseSintatica/parser_minionese.y"
        {
            Simbolo *iter = tabela_buscar_hierarquica(escopo_atual, (yyvsp[-1].str));
            if (!iter) {
                registrar_erro(yylineno,
                    "'%s' não declarado para foreach", (yyvsp[-1].str));
            } else if (iter->categoria != TIPO_TROPA) {
                registrar_aviso(yylineno,
                    "'%s' não é vetor — foreach pode não funcionar", (yyvsp[-1].str));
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
#line 2490 "AnaliseSintatica/parser_minionese.tab.c"
    break;

  case 101: /* foreach_stmt: TOK_KW_FOREACH TOK_ID TOK_OP_IN TOK_ID TOK_BLOCK_OPEN $@12 stmts TOK_BLOCK_CLOSE  */
#line 1106 "AnaliseSintatica/parser_minionese.y"
        {
            int n = pop_stmt_block();
            if (n == 0) registrar_aviso(yylineno, "foreach com corpo vazio");
            fprintf(stderr, "\033[1;30m foreach: %s em %s\033[0m\n", (yyvsp[-6].str), (yyvsp[-4].str));
            fechar_escopo();
            loop_depth--;
        }
#line 2502 "AnaliseSintatica/parser_minionese.tab.c"
    break;

  case 102: /* expr: expr TOK_OP_OR expr  */
#line 1128 "AnaliseSintatica/parser_minionese.y"
                            { (yyval.val).tipo = TIPO_MOODI; (yyval.val).tem_valor = 0; (yyval.val).v.ival = 0; }
#line 2508 "AnaliseSintatica/parser_minionese.tab.c"
    break;

  case 103: /* expr: expr TOK_OP_AND expr  */
#line 1129 "AnaliseSintatica/parser_minionese.y"
                            { (yyval.val).tipo = TIPO_MOODI; (yyval.val).tem_valor = 0; (yyval.val).v.ival = 0; }
#line 2514 "AnaliseSintatica/parser_minionese.tab.c"
    break;

  case 104: /* expr: expr TOK_OP_IN expr  */
#line 1130 "AnaliseSintatica/parser_minionese.y"
                            { (yyval.val).tipo = TIPO_MOODI; (yyval.val).tem_valor = 0; (yyval.val).v.ival = 0; }
#line 2520 "AnaliseSintatica/parser_minionese.tab.c"
    break;

  case 105: /* expr: TOK_OP_NOT expr  */
#line 1131 "AnaliseSintatica/parser_minionese.y"
                            { (yyval.val).tipo = TIPO_MOODI; (yyval.val).tem_valor = 0; (yyval.val).v.ival = 0; }
#line 2526 "AnaliseSintatica/parser_minionese.tab.c"
    break;

  case 106: /* expr: expr TOK_OP_EQ expr  */
#line 1134 "AnaliseSintatica/parser_minionese.y"
                            { (yyval.val).tipo = TIPO_MOODI; (yyval.val).tem_valor = 0; (yyval.val).v.ival = 0; }
#line 2532 "AnaliseSintatica/parser_minionese.tab.c"
    break;

  case 107: /* expr: expr TOK_OP_NEQ expr  */
#line 1135 "AnaliseSintatica/parser_minionese.y"
                            { (yyval.val).tipo = TIPO_MOODI; (yyval.val).tem_valor = 0; (yyval.val).v.ival = 0; }
#line 2538 "AnaliseSintatica/parser_minionese.tab.c"
    break;

  case 108: /* expr: expr TOK_OP_GT expr  */
#line 1136 "AnaliseSintatica/parser_minionese.y"
                            { (yyval.val).tipo = TIPO_MOODI; (yyval.val).tem_valor = 0; (yyval.val).v.ival = 0; }
#line 2544 "AnaliseSintatica/parser_minionese.tab.c"
    break;

  case 109: /* expr: expr TOK_OP_LT expr  */
#line 1137 "AnaliseSintatica/parser_minionese.y"
                            { (yyval.val).tipo = TIPO_MOODI; (yyval.val).tem_valor = 0; (yyval.val).v.ival = 0; }
#line 2550 "AnaliseSintatica/parser_minionese.tab.c"
    break;

  case 110: /* expr: expr TOK_OP_GTE expr  */
#line 1138 "AnaliseSintatica/parser_minionese.y"
                            { (yyval.val).tipo = TIPO_MOODI; (yyval.val).tem_valor = 0; (yyval.val).v.ival = 0; }
#line 2556 "AnaliseSintatica/parser_minionese.tab.c"
    break;

  case 111: /* expr: expr TOK_OP_LTE expr  */
#line 1139 "AnaliseSintatica/parser_minionese.y"
                            { (yyval.val).tipo = TIPO_MOODI; (yyval.val).tem_valor = 0; (yyval.val).v.ival = 0; }
#line 2562 "AnaliseSintatica/parser_minionese.tab.c"
    break;

  case 112: /* expr: expr TOK_OP_ADD expr  */
#line 1142 "AnaliseSintatica/parser_minionese.y"
                            { (yyval.val).tipo = tipo_dominante((yyvsp[-2].val).tipo,(yyvsp[0].val).tipo); (yyval.val).tem_valor=0; (yyval.val).v.ival=0; }
#line 2568 "AnaliseSintatica/parser_minionese.tab.c"
    break;

  case 113: /* expr: expr TOK_OP_SUB expr  */
#line 1143 "AnaliseSintatica/parser_minionese.y"
                            { (yyval.val).tipo = tipo_dominante((yyvsp[-2].val).tipo,(yyvsp[0].val).tipo); (yyval.val).tem_valor=0; (yyval.val).v.ival=0; }
#line 2574 "AnaliseSintatica/parser_minionese.tab.c"
    break;

  case 114: /* expr: expr TOK_OP_MUL expr  */
#line 1144 "AnaliseSintatica/parser_minionese.y"
                            { (yyval.val).tipo = tipo_dominante((yyvsp[-2].val).tipo,(yyvsp[0].val).tipo); (yyval.val).tem_valor=0; (yyval.val).v.ival=0; }
#line 2580 "AnaliseSintatica/parser_minionese.tab.c"
    break;

  case 115: /* expr: expr TOK_OP_DIV expr  */
#line 1145 "AnaliseSintatica/parser_minionese.y"
                            { (yyval.val).tipo = tipo_dominante((yyvsp[-2].val).tipo,(yyvsp[0].val).tipo); (yyval.val).tem_valor=0; (yyval.val).v.ival=0; }
#line 2586 "AnaliseSintatica/parser_minionese.tab.c"
    break;

  case 116: /* expr: expr TOK_OP_MOD expr  */
#line 1146 "AnaliseSintatica/parser_minionese.y"
                            { (yyval.val).tipo = tipo_dominante((yyvsp[-2].val).tipo,(yyvsp[0].val).tipo); (yyval.val).tem_valor=0; (yyval.val).v.ival=0; }
#line 2592 "AnaliseSintatica/parser_minionese.tab.c"
    break;

  case 117: /* expr: expr TOK_OP_POW expr  */
#line 1147 "AnaliseSintatica/parser_minionese.y"
                            { (yyval.val).tipo = tipo_dominante((yyvsp[-2].val).tipo,(yyvsp[0].val).tipo); (yyval.val).tem_valor=0; (yyval.val).v.ival=0; }
#line 2598 "AnaliseSintatica/parser_minionese.tab.c"
    break;

  case 118: /* expr: TOK_OP_SUB expr  */
#line 1150 "AnaliseSintatica/parser_minionese.y"
                                   { (yyval.val).tipo = (yyvsp[0].val).tipo; (yyval.val).tem_valor = 0; (yyval.val).v.ival = 0; }
#line 2604 "AnaliseSintatica/parser_minionese.tab.c"
    break;

  case 119: /* expr: TOK_OP_ADD expr  */
#line 1151 "AnaliseSintatica/parser_minionese.y"
                                   { (yyval.val).tipo = (yyvsp[0].val).tipo; (yyval.val).tem_valor = 0; (yyval.val).v.ival = 0; }
#line 2610 "AnaliseSintatica/parser_minionese.tab.c"
    break;

  case 120: /* expr: variable TOK_OP_INC  */
#line 1155 "AnaliseSintatica/parser_minionese.y"
        {
            if ((yyvsp[-1].cat) != TIPO_STUART && (yyvsp[-1].cat) != TIPO_KEVIN &&
                (yyvsp[-1].cat) != TIPO_BOB   && (yyvsp[-1].cat) != TIPO_WII   && (yyvsp[-1].cat) != TIPO_WIIII) {
                registrar_aviso(yylineno,
                    "incremento (masmas) em variável não numérica ('%s')",
                    enum_para_tipo((yyvsp[-1].cat)));
            }
            (yyval.val).tipo = (yyvsp[-1].cat); (yyval.val).tem_valor = 0; (yyval.val).v.ival = 0;
        }
#line 2624 "AnaliseSintatica/parser_minionese.tab.c"
    break;

  case 121: /* expr: variable TOK_OP_DEC  */
#line 1165 "AnaliseSintatica/parser_minionese.y"
        {
            if ((yyvsp[-1].cat) != TIPO_STUART && (yyvsp[-1].cat) != TIPO_KEVIN &&
                (yyvsp[-1].cat) != TIPO_BOB   && (yyvsp[-1].cat) != TIPO_WII   && (yyvsp[-1].cat) != TIPO_WIIII) {
                registrar_aviso(yylineno,
                    "decremento (minusminus) em variável não numérica ('%s')",
                    enum_para_tipo((yyvsp[-1].cat)));
            }
            (yyval.val).tipo = (yyvsp[-1].cat); (yyval.val).tem_valor = 0; (yyval.val).v.ival = 0;
        }
#line 2638 "AnaliseSintatica/parser_minionese.tab.c"
    break;

  case 122: /* expr: TOK_PAREN_OPEN expr TOK_PAREN_CLOSE  */
#line 1176 "AnaliseSintatica/parser_minionese.y"
                                          { (yyval.val) = (yyvsp[-1].val); }
#line 2644 "AnaliseSintatica/parser_minionese.tab.c"
    break;

  case 123: /* expr: literal  */
#line 1179 "AnaliseSintatica/parser_minionese.y"
                   { (yyval.val) = (yyvsp[0].val); }
#line 2650 "AnaliseSintatica/parser_minionese.tab.c"
    break;

  case 124: /* expr: variable  */
#line 1180 "AnaliseSintatica/parser_minionese.y"
                   { (yyval.val).tipo = (yyvsp[0].cat); (yyval.val).tem_valor = 0; (yyval.val).v.ival = 0; }
#line 2656 "AnaliseSintatica/parser_minionese.tab.c"
    break;

  case 125: /* expr: func_call_expr  */
#line 1181 "AnaliseSintatica/parser_minionese.y"
                     { (yyval.val).tipo = (yyvsp[0].cat); (yyval.val).tem_valor = 0; (yyval.val).v.ival = 0; }
#line 2662 "AnaliseSintatica/parser_minionese.tab.c"
    break;

  case 126: /* variable: TOK_ID  */
#line 1187 "AnaliseSintatica/parser_minionese.y"
        {
            Simbolo *v = tabela_buscar_hierarquica(escopo_atual, (yyvsp[0].str));
            if (!v) {
                registrar_erro(yylineno,
                    "variável '%s' usada sem declaração", (yyvsp[0].str));
                (yyval.cat) = TIPO_INVALIDO;
            } else {
                if (!v->inicializado && v->categoria != TIPO_FUNCAO) {
                    registrar_aviso(yylineno,
                        "'%s' usada antes de ser inicializada", (yyvsp[0].str));
                }
                v->usado = 1;
                (yyval.cat) = v->categoria;
            }
        }
#line 2682 "AnaliseSintatica/parser_minionese.tab.c"
    break;

  case 127: /* variable: TOK_ID TOK_BRACKET_OPEN expr TOK_BRACKET_CLOSE  */
#line 1203 "AnaliseSintatica/parser_minionese.y"
        {
            Simbolo *v = tabela_buscar_hierarquica(escopo_atual, (yyvsp[-3].str));
            if (!v) {
                registrar_erro(yylineno, "vetor '%s' não declarado", (yyvsp[-3].str));
                (yyval.cat) = TIPO_INVALIDO;
            } else if (v->categoria != TIPO_TROPA) {
                registrar_erro(yylineno, "'%s' não é vetor", (yyvsp[-3].str));
                (yyval.cat) = TIPO_INVALIDO;
            } else {
                if ((yyvsp[-1].val).tipo != TIPO_STUART && (yyvsp[-1].val).tipo != TIPO_KEVIN &&
                    (yyvsp[-1].val).tipo != TIPO_BOB   && (yyvsp[-1].val).tipo != TIPO_INVALIDO) {
                    registrar_aviso(yylineno,
                        "índice de '%s[...]' não é inteiro (é '%s')",
                        (yyvsp[-3].str), enum_para_tipo((yyvsp[-1].val).tipo));
                }
                v->usado = 1;
                (yyval.cat) = v->dados.tropa.tipo_elemento;
            }
        }
#line 2706 "AnaliseSintatica/parser_minionese.tab.c"
    break;

  case 128: /* variable: variable TOK_DOT TOK_ID  */
#line 1223 "AnaliseSintatica/parser_minionese.y"
        {
            if ((yyvsp[-2].cat) != TIPO_GELATO && (yyvsp[-2].cat) != TIPO_INVALIDO) {
                registrar_erro(yylineno,
                    "acesso a campo '.%s' em variável que não é struct", (yyvsp[0].str));
            }
            fprintf(stderr, "\033[0;33m Acesso a campo de struct: .%s\033[0m\n", (yyvsp[0].str));
            (yyval.cat) = TIPO_INVALIDO;
        }
#line 2719 "AnaliseSintatica/parser_minionese.tab.c"
    break;

  case 129: /* literal: TOK_LIT_INT  */
#line 1236 "AnaliseSintatica/parser_minionese.y"
        {
            (yyval.val).tipo      = TIPO_STUART;
            (yyval.val).tem_valor = 1;
            (yyval.val).v.ival    = atoll((yyvsp[0].str));
        }
#line 2729 "AnaliseSintatica/parser_minionese.tab.c"
    break;

  case 130: /* literal: TOK_LIT_FLOAT  */
#line 1242 "AnaliseSintatica/parser_minionese.y"
        {
            (yyval.val).tipo      = TIPO_WII;
            (yyval.val).tem_valor = 1;
            (yyval.val).v.dval    = atof((yyvsp[0].str));
        }
#line 2739 "AnaliseSintatica/parser_minionese.tab.c"
    break;

  case 131: /* literal: TOK_LIT_STRING  */
#line 1248 "AnaliseSintatica/parser_minionese.y"
        {
            (yyval.val).tipo      = TIPO_BLABLABLA;
            (yyval.val).tem_valor = 1;
            (yyval.val).v.sval    = (yyvsp[0].str);
        }
#line 2749 "AnaliseSintatica/parser_minionese.tab.c"
    break;

  case 132: /* literal: TOK_LIT_TRUE  */
#line 1254 "AnaliseSintatica/parser_minionese.y"
        {
            (yyval.val).tipo      = TIPO_MOODI;
            (yyval.val).tem_valor = 1;
            (yyval.val).v.ival    = 1;
        }
#line 2759 "AnaliseSintatica/parser_minionese.tab.c"
    break;

  case 133: /* literal: TOK_LIT_FALSE  */
#line 1260 "AnaliseSintatica/parser_minionese.y"
        {
            (yyval.val).tipo      = TIPO_MOODI;
            (yyval.val).tem_valor = 1;
            (yyval.val).v.ival    = 0;
        }
#line 2769 "AnaliseSintatica/parser_minionese.tab.c"
    break;

  case 134: /* literal: TOK_LIT_NULL  */
#line 1266 "AnaliseSintatica/parser_minionese.y"
        {
            (yyval.val).tipo      = TIPO_INVALIDO;
            (yyval.val).tem_valor = 0;
            (yyval.val).v.ival    = 0;
        }
#line 2779 "AnaliseSintatica/parser_minionese.tab.c"
    break;


#line 2783 "AnaliseSintatica/parser_minionese.tab.c"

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

#line 1273 "AnaliseSintatica/parser_minionese.y"


/* ══════════════════════════════════════════════════════════════════════
   MAIN
   ══════════════════════════════════════════════════════════════════════ */

int main(int argc, char **argv) {
    printf(
        "\033[1;34m"
        "╔══════════════════════════════════════════════════════════════════════════════════════╗\n"
        "║           COMPILADOR MINIONESE — Analisador Sintático + Semântico                   ║\n"
        "╚══════════════════════════════════════════════════════════════════════════════════════╝\n"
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
        fprintf(stderr,
            "\033[1;31m\n"
            "╔═══════════════════════════════════════════════════════════════════════════════════╗\n"
            "║   Análise concluída com %-2d erro(s).                                               ║\n"
            "╠═══════════════════════════════════════════════════════════════════════════════════╣\n",
            num_erros);
        int lim = num_erros < MAX_ERROS ? num_erros : MAX_ERROS;
        for (int e = 0; e < lim; e++) {
            const char *msg = lista_erros[e].msg;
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
            int padding = 50 + (bytes - colunas);
            fprintf(stderr, "║  Erro %2d → Próximo à linha %3d: %-*s║\n",
                    e + 1, lista_erros[e].linha, padding, msg);
        }
        fprintf(stderr,
            "╚═══════════════════════════════════════════════════════════════════════════════════╝\n"
            "\033[0m");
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

    return (num_erros > 0 || resultado != 0) ? 1 : 0;
}
