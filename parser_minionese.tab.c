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
#line 1 "parser_minionese.y"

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
#include "tabela.h"

extern int   yylex(void);
extern int   yylineno;
extern char *yytext;
extern FILE *yyin;

extern TabelaHash *escopo_atual;

static int num_erros = 0;

/* Registro de erros para exibir no resumo final */
#define MAX_ERROS 64
typedef struct { int linha; char msg[256]; } EntradaErro;
static EntradaErro lista_erros[MAX_ERROS];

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

/* nome da função corrente (para registrar params e retorno) */
static char *func_corrente = NULL;


#line 134 "parser_minionese.tab.c"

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


/* Debug traces.  */
#ifndef YYDEBUG
# define YYDEBUG 0
#endif
#if YYDEBUG
extern int yydebug;
#endif

/* Token kinds.  */
#ifndef YYTOKENTYPE
# define YYTOKENTYPE
  enum yytokentype
  {
    YYEMPTY = -2,
    YYEOF = 0,                     /* "end of file"  */
    YYerror = 256,                 /* error  */
    YYUNDEF = 257,                 /* "invalid token"  */
    TOK_ID = 258,                  /* TOK_ID  */
    TOK_LIT_INT = 259,             /* TOK_LIT_INT  */
    TOK_LIT_FLOAT = 260,           /* TOK_LIT_FLOAT  */
    TOK_LIT_STRING = 261,          /* TOK_LIT_STRING  */
    TOK_LIT_TRUE = 262,            /* TOK_LIT_TRUE  */
    TOK_LIT_FALSE = 263,           /* TOK_LIT_FALSE  */
    TOK_LIT_NULL = 264,            /* TOK_LIT_NULL  */
    TOK_TYPE_INT = 265,            /* TOK_TYPE_INT  */
    TOK_TYPE_LONG = 266,           /* TOK_TYPE_LONG  */
    TOK_TYPE_SHORT = 267,          /* TOK_TYPE_SHORT  */
    TOK_TYPE_FLOAT = 268,          /* TOK_TYPE_FLOAT  */
    TOK_TYPE_DOUBLE = 269,         /* TOK_TYPE_DOUBLE  */
    TOK_TYPE_BOOL = 270,           /* TOK_TYPE_BOOL  */
    TOK_TYPE_STRING = 271,         /* TOK_TYPE_STRING  */
    TOK_KW_DECL = 272,             /* TOK_KW_DECL  */
    TOK_KW_CONST = 273,            /* TOK_KW_CONST  */
    TOK_KW_ARRAY = 274,            /* TOK_KW_ARRAY  */
    TOK_KW_TYPEDEF = 275,          /* TOK_KW_TYPEDEF  */
    TOK_KW_STRUCT = 276,           /* TOK_KW_STRUCT  */
    TOK_KW_ENUM = 277,             /* TOK_KW_ENUM  */
    TOK_KW_ASSIGN = 278,           /* TOK_KW_ASSIGN  */
    TOK_KW_PRINT = 279,            /* TOK_KW_PRINT  */
    TOK_KW_INPUT = 280,            /* TOK_KW_INPUT  */
    TOK_KW_MAIN = 281,             /* TOK_KW_MAIN  */
    TOK_KW_BREAK = 282,            /* TOK_KW_BREAK  */
    TOK_KW_FUNC_DECL = 283,        /* TOK_KW_FUNC_DECL  */
    TOK_KW_PARAM = 284,            /* TOK_KW_PARAM  */
    TOK_KW_RETURN = 285,           /* TOK_KW_RETURN  */
    TOK_KW_CALL = 286,             /* TOK_KW_CALL  */
    TOK_KW_IF = 287,               /* TOK_KW_IF  */
    TOK_KW_ELIF = 288,             /* TOK_KW_ELIF  */
    TOK_KW_ELSE = 289,             /* TOK_KW_ELSE  */
    TOK_KW_WHILE = 290,            /* TOK_KW_WHILE  */
    TOK_KW_FOR = 291,              /* TOK_KW_FOR  */
    TOK_KW_FOREACH = 292,          /* TOK_KW_FOREACH  */
    TOK_OP_ADD = 293,              /* TOK_OP_ADD  */
    TOK_OP_SUB = 294,              /* TOK_OP_SUB  */
    TOK_OP_MUL = 295,              /* TOK_OP_MUL  */
    TOK_OP_DIV = 296,              /* TOK_OP_DIV  */
    TOK_OP_POW = 297,              /* TOK_OP_POW  */
    TOK_OP_MOD = 298,              /* TOK_OP_MOD  */
    TOK_OP_AND = 299,              /* TOK_OP_AND  */
    TOK_OP_OR = 300,               /* TOK_OP_OR  */
    TOK_OP_NOT = 301,              /* TOK_OP_NOT  */
    TOK_OP_GT = 302,               /* TOK_OP_GT  */
    TOK_OP_LT = 303,               /* TOK_OP_LT  */
    TOK_OP_EQ = 304,               /* TOK_OP_EQ  */
    TOK_OP_NEQ = 305,              /* TOK_OP_NEQ  */
    TOK_OP_GTE = 306,              /* TOK_OP_GTE  */
    TOK_OP_LTE = 307,              /* TOK_OP_LTE  */
    TOK_OP_IN = 308,               /* TOK_OP_IN  */
    TOK_OP_INC = 309,              /* TOK_OP_INC  */
    TOK_OP_DEC = 310,              /* TOK_OP_DEC  */
    TOK_BLOCK_OPEN = 311,          /* TOK_BLOCK_OPEN  */
    TOK_BLOCK_CLOSE = 312,         /* TOK_BLOCK_CLOSE  */
    TOK_STMT_END = 313,            /* TOK_STMT_END  */
    TOK_SEP = 314,                 /* TOK_SEP  */
    TOK_PAREN_OPEN = 315,          /* TOK_PAREN_OPEN  */
    TOK_PAREN_CLOSE = 316,         /* TOK_PAREN_CLOSE  */
    TOK_PIPE = 317,                /* TOK_PIPE  */
    TOK_BRACKET_OPEN = 318,        /* TOK_BRACKET_OPEN  */
    TOK_BRACKET_CLOSE = 319,       /* TOK_BRACKET_CLOSE  */
    TOK_DOT = 320,                 /* TOK_DOT  */
    UMINUS = 321,                  /* UMINUS  */
    UPLUS = 322                    /* UPLUS  */
  };
  typedef enum yytokentype yytoken_kind_t;
#endif

/* Value type.  */
#if ! defined YYSTYPE && ! defined YYSTYPE_IS_DECLARED
union YYSTYPE
{
#line 65 "parser_minionese.y"

    char            *str;
    int              ival;
    double           dval;
    CategoriaSimbolo cat;   

#line 255 "parser_minionese.tab.c"

};
typedef union YYSTYPE YYSTYPE;
# define YYSTYPE_IS_TRIVIAL 1
# define YYSTYPE_IS_DECLARED 1
#endif


extern YYSTYPE yylval;


int yyparse (void);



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
  YYSYMBOL_TOK_KW_PRINT = 24,              /* TOK_KW_PRINT  */
  YYSYMBOL_TOK_KW_INPUT = 25,              /* TOK_KW_INPUT  */
  YYSYMBOL_TOK_KW_MAIN = 26,               /* TOK_KW_MAIN  */
  YYSYMBOL_TOK_KW_BREAK = 27,              /* TOK_KW_BREAK  */
  YYSYMBOL_TOK_KW_FUNC_DECL = 28,          /* TOK_KW_FUNC_DECL  */
  YYSYMBOL_TOK_KW_PARAM = 29,              /* TOK_KW_PARAM  */
  YYSYMBOL_TOK_KW_RETURN = 30,             /* TOK_KW_RETURN  */
  YYSYMBOL_TOK_KW_CALL = 31,               /* TOK_KW_CALL  */
  YYSYMBOL_TOK_KW_IF = 32,                 /* TOK_KW_IF  */
  YYSYMBOL_TOK_KW_ELIF = 33,               /* TOK_KW_ELIF  */
  YYSYMBOL_TOK_KW_ELSE = 34,               /* TOK_KW_ELSE  */
  YYSYMBOL_TOK_KW_WHILE = 35,              /* TOK_KW_WHILE  */
  YYSYMBOL_TOK_KW_FOR = 36,                /* TOK_KW_FOR  */
  YYSYMBOL_TOK_KW_FOREACH = 37,            /* TOK_KW_FOREACH  */
  YYSYMBOL_TOK_OP_ADD = 38,                /* TOK_OP_ADD  */
  YYSYMBOL_TOK_OP_SUB = 39,                /* TOK_OP_SUB  */
  YYSYMBOL_TOK_OP_MUL = 40,                /* TOK_OP_MUL  */
  YYSYMBOL_TOK_OP_DIV = 41,                /* TOK_OP_DIV  */
  YYSYMBOL_TOK_OP_POW = 42,                /* TOK_OP_POW  */
  YYSYMBOL_TOK_OP_MOD = 43,                /* TOK_OP_MOD  */
  YYSYMBOL_TOK_OP_AND = 44,                /* TOK_OP_AND  */
  YYSYMBOL_TOK_OP_OR = 45,                 /* TOK_OP_OR  */
  YYSYMBOL_TOK_OP_NOT = 46,                /* TOK_OP_NOT  */
  YYSYMBOL_TOK_OP_GT = 47,                 /* TOK_OP_GT  */
  YYSYMBOL_TOK_OP_LT = 48,                 /* TOK_OP_LT  */
  YYSYMBOL_TOK_OP_EQ = 49,                 /* TOK_OP_EQ  */
  YYSYMBOL_TOK_OP_NEQ = 50,                /* TOK_OP_NEQ  */
  YYSYMBOL_TOK_OP_GTE = 51,                /* TOK_OP_GTE  */
  YYSYMBOL_TOK_OP_LTE = 52,                /* TOK_OP_LTE  */
  YYSYMBOL_TOK_OP_IN = 53,                 /* TOK_OP_IN  */
  YYSYMBOL_TOK_OP_INC = 54,                /* TOK_OP_INC  */
  YYSYMBOL_TOK_OP_DEC = 55,                /* TOK_OP_DEC  */
  YYSYMBOL_TOK_BLOCK_OPEN = 56,            /* TOK_BLOCK_OPEN  */
  YYSYMBOL_TOK_BLOCK_CLOSE = 57,           /* TOK_BLOCK_CLOSE  */
  YYSYMBOL_TOK_STMT_END = 58,              /* TOK_STMT_END  */
  YYSYMBOL_TOK_SEP = 59,                   /* TOK_SEP  */
  YYSYMBOL_TOK_PAREN_OPEN = 60,            /* TOK_PAREN_OPEN  */
  YYSYMBOL_TOK_PAREN_CLOSE = 61,           /* TOK_PAREN_CLOSE  */
  YYSYMBOL_TOK_PIPE = 62,                  /* TOK_PIPE  */
  YYSYMBOL_TOK_BRACKET_OPEN = 63,          /* TOK_BRACKET_OPEN  */
  YYSYMBOL_TOK_BRACKET_CLOSE = 64,         /* TOK_BRACKET_CLOSE  */
  YYSYMBOL_TOK_DOT = 65,                   /* TOK_DOT  */
  YYSYMBOL_UMINUS = 66,                    /* UMINUS  */
  YYSYMBOL_UPLUS = 67,                     /* UPLUS  */
  YYSYMBOL_YYACCEPT = 68,                  /* $accept  */
  YYSYMBOL_programa = 69,                  /* programa  */
  YYSYMBOL_top_list = 70,                  /* top_list  */
  YYSYMBOL_top_item = 71,                  /* top_item  */
  YYSYMBOL_decl_stmt = 72,                 /* decl_stmt  */
  YYSYMBOL_var_decl = 73,                  /* var_decl  */
  YYSYMBOL_const_decl = 74,                /* const_decl  */
  YYSYMBOL_array_decl = 75,                /* array_decl  */
  YYSYMBOL_elem_list = 76,                 /* elem_list  */
  YYSYMBOL_struct_decl = 77,               /* struct_decl  */
  YYSYMBOL_struct_fields = 78,             /* struct_fields  */
  YYSYMBOL_struct_field = 79,              /* struct_field  */
  YYSYMBOL_enum_decl = 80,                 /* enum_decl  */
  YYSYMBOL_enum_fields = 81,               /* enum_fields  */
  YYSYMBOL_enum_field = 82,                /* enum_field  */
  YYSYMBOL_typedef_decl = 83,              /* typedef_decl  */
  YYSYMBOL_primitive_type = 84,            /* primitive_type  */
  YYSYMBOL_type = 85,                      /* type  */
  YYSYMBOL_func_decl = 86,                 /* func_decl  */
  YYSYMBOL_87_1 = 87,                      /* $@1  */
  YYSYMBOL_return_opt = 88,                /* return_opt  */
  YYSYMBOL_params = 89,                    /* params  */
  YYSYMBOL_param_list = 90,                /* param_list  */
  YYSYMBOL_param = 91,                     /* param  */
  YYSYMBOL_func_call_stmt = 92,            /* func_call_stmt  */
  YYSYMBOL_func_call_expr = 93,            /* func_call_expr  */
  YYSYMBOL_args = 94,                      /* args  */
  YYSYMBOL_arg_list = 95,                  /* arg_list  */
  YYSYMBOL_arg = 96,                       /* arg  */
  YYSYMBOL_main_decl = 97,                 /* main_decl  */
  YYSYMBOL_98_2 = 98,                      /* $@2  */
  YYSYMBOL_stmts = 99,                     /* stmts  */
  YYSYMBOL_stmt = 100,                     /* stmt  */
  YYSYMBOL_break_stmt = 101,               /* break_stmt  */
  YYSYMBOL_print_stmt = 102,               /* print_stmt  */
  YYSYMBOL_assign_stmt = 103,              /* assign_stmt  */
  YYSYMBOL_if_stmt = 104,                  /* if_stmt  */
  YYSYMBOL_if_body = 105,                  /* if_body  */
  YYSYMBOL_elif_list = 106,                /* elif_list  */
  YYSYMBOL_elif_block = 107,               /* elif_block  */
  YYSYMBOL_else_block = 108,               /* else_block  */
  YYSYMBOL_while_stmt = 109,               /* while_stmt  */
  YYSYMBOL_110_3 = 110,                    /* $@3  */
  YYSYMBOL_for_stmt = 111,                 /* for_stmt  */
  YYSYMBOL_112_4 = 112,                    /* $@4  */
  YYSYMBOL_range_sep = 113,                /* range_sep  */
  YYSYMBOL_foreach_stmt = 114,             /* foreach_stmt  */
  YYSYMBOL_115_5 = 115,                    /* $@5  */
  YYSYMBOL_expr = 116,                     /* expr  */
  YYSYMBOL_input_expr = 117,               /* input_expr  */
  YYSYMBOL_variable = 118,                 /* variable  */
  YYSYMBOL_literal = 119                   /* literal  */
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
#define YYFINAL  40
/* YYLAST -- Last index in YYTABLE.  */
#define YYLAST   826

/* YYNTOKENS -- Number of terminals.  */
#define YYNTOKENS  68
/* YYNNTS -- Number of nonterminals.  */
#define YYNNTS  52
/* YYNRULES -- Number of rules.  */
#define YYNRULES  131
/* YYNSTATES -- Number of states.  */
#define YYNSTATES  263

/* YYMAXUTOK -- Last valid token kind.  */
#define YYMAXUTOK   322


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
      65,    66,    67
};

#if YYDEBUG
/* YYRLINE[YYN] -- Source line where rule number YYN was defined.  */
static const yytype_int16 yyrline[] =
{
       0,   183,   183,   187,   194,   195,   199,   200,   208,   209,
     210,   211,   212,   213,   218,   228,   242,   258,   271,   287,
     288,   293,   305,   306,   313,   322,   333,   334,   338,   343,
     354,   363,   380,   381,   382,   383,   384,   385,   386,   391,
     392,   393,   394,   409,   408,   431,   432,   435,   436,   440,
     441,   445,   446,   447,   448,   453,   469,   481,   482,   486,
     487,   491,   500,   499,   516,   517,   521,   522,   523,   524,
     525,   526,   527,   528,   529,   530,   535,   543,   551,   565,
     581,   585,   589,   593,   601,   609,   610,   614,   618,   624,
     623,   638,   635,   657,   658,   664,   663,   693,   694,   695,
     696,   697,   698,   699,   700,   701,   702,   703,   704,   705,
     706,   707,   708,   709,   710,   711,   712,   713,   714,   715,
     716,   717,   722,   730,   738,   747,   755,   756,   757,   758,
     759,   760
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
  "TOK_KW_PRINT", "TOK_KW_INPUT", "TOK_KW_MAIN", "TOK_KW_BREAK",
  "TOK_KW_FUNC_DECL", "TOK_KW_PARAM", "TOK_KW_RETURN", "TOK_KW_CALL",
  "TOK_KW_IF", "TOK_KW_ELIF", "TOK_KW_ELSE", "TOK_KW_WHILE", "TOK_KW_FOR",
  "TOK_KW_FOREACH", "TOK_OP_ADD", "TOK_OP_SUB", "TOK_OP_MUL", "TOK_OP_DIV",
  "TOK_OP_POW", "TOK_OP_MOD", "TOK_OP_AND", "TOK_OP_OR", "TOK_OP_NOT",
  "TOK_OP_GT", "TOK_OP_LT", "TOK_OP_EQ", "TOK_OP_NEQ", "TOK_OP_GTE",
  "TOK_OP_LTE", "TOK_OP_IN", "TOK_OP_INC", "TOK_OP_DEC", "TOK_BLOCK_OPEN",
  "TOK_BLOCK_CLOSE", "TOK_STMT_END", "TOK_SEP", "TOK_PAREN_OPEN",
  "TOK_PAREN_CLOSE", "TOK_PIPE", "TOK_BRACKET_OPEN", "TOK_BRACKET_CLOSE",
  "TOK_DOT", "UMINUS", "UPLUS", "$accept", "programa", "top_list",
  "top_item", "decl_stmt", "var_decl", "const_decl", "array_decl",
  "elem_list", "struct_decl", "struct_fields", "struct_field", "enum_decl",
  "enum_fields", "enum_field", "typedef_decl", "primitive_type", "type",
  "func_decl", "$@1", "return_opt", "params", "param_list", "param",
  "func_call_stmt", "func_call_expr", "args", "arg_list", "arg",
  "main_decl", "$@2", "stmts", "stmt", "break_stmt", "print_stmt",
  "assign_stmt", "if_stmt", "if_body", "elif_list", "elif_block",
  "else_block", "while_stmt", "$@3", "for_stmt", "$@4", "range_sep",
  "foreach_stmt", "$@5", "expr", "input_expr", "variable", "literal", YY_NULLPTR
};

static const char *
yysymbol_name (yysymbol_kind_t yysymbol)
{
  return yytname[yysymbol];
}
#endif

#define YYPACT_NINF (-132)

#define yypact_value_is_default(Yyn) \
  ((Yyn) == YYPACT_NINF)

#define YYTABLE_NINF (-1)

#define yytable_value_is_error(Yyn) \
  0

/* YYPACT[STATE-NUM] -- Index in YYTABLE of the portion describing
   STATE-NUM.  */
static const yytype_int16 yypact[] =
{
     510,   157,   157,   157,    14,    15,   -37,    37,    51,   510,
    -132,  -132,     2,     7,    10,    11,    34,    38,  -132,  -132,
    -132,  -132,  -132,  -132,  -132,  -132,  -132,  -132,    59,    98,
    -132,    99,   104,   106,   107,    55,   109,    58,  -132,  -132,
    -132,  -132,  -132,  -132,  -132,  -132,  -132,  -132,  -132,  -132,
    -132,    92,    93,    56,  -132,   101,  -132,   124,  -132,   103,
     487,   487,   126,   157,   -14,  -132,   105,   -25,  -132,   117,
      87,    70,  -132,  -132,  -132,  -132,  -132,  -132,    78,   137,
     487,   487,   487,   487,  -132,   726,  -132,   -16,  -132,   726,
      79,   143,   144,  -132,   146,  -132,   124,   -15,    97,   100,
     159,   487,   487,   162,   163,  -132,  -132,  -132,  -132,  -132,
    -132,  -132,  -132,  -132,  -132,  -132,   585,   152,  -132,  -132,
     120,   121,  -132,   487,   128,   161,  -132,  -132,   774,   537,
     487,   487,   487,   487,   487,   487,   487,   487,   487,   487,
     487,   487,   487,   487,   487,  -132,  -132,   188,   169,   135,
    -132,  -132,  -132,   487,   487,   487,  -132,   165,   669,   688,
     142,   147,  -132,   487,  -132,    87,   501,  -132,   487,  -132,
      16,    16,   160,   160,   160,   160,   758,   742,    48,    48,
     468,   468,    48,    48,   774,  -132,   145,  -132,   606,   519,
     561,   487,  -132,    20,  -132,   201,   205,   726,   179,  -132,
    -132,  -132,   153,  -132,   726,   487,  -132,   190,   164,   166,
     223,   487,   167,    20,  -132,  -132,  -132,   -23,   177,     6,
     178,   487,   -12,   726,   487,  -132,  -132,  -132,   707,  -132,
    -132,  -132,   267,  -132,  -132,   215,  -132,  -132,   627,  -132,
    -132,   487,  -132,   648,  -132,   311,  -132,   -23,  -132,  -132,
     726,  -132,   355,  -132,   216,   399,  -132,   180,  -132,  -132,
    -132,   443,  -132
};

/* YYDEFACT[STATE-NUM] -- Default reduction number in state STATE-NUM.
   Performed when YYTABLE does not specify something else to do.  Zero
   means the default is an error.  */
static const yytype_uint8 yydefact[] =
{
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       4,     6,     0,     0,     0,     0,     0,     0,     7,     3,
      42,    32,    33,    34,    35,    36,    37,    38,     0,     0,
      39,     0,     0,     0,     0,     0,     0,     0,    62,    43,
       1,     5,     2,     8,     9,    10,    11,    12,    13,    40,
      41,    14,     0,     0,    31,     0,    30,     0,    64,     0,
       0,     0,     0,     0,     0,    22,    28,     0,    26,     0,
      47,   123,   126,   127,   128,   129,   130,   131,     0,     0,
       0,     0,     0,     0,   121,    15,   120,   119,   118,    16,
       0,     0,     0,    23,     0,    25,     0,   123,     0,     0,
       0,     0,     0,     0,     0,    63,    66,    74,    65,    69,
      68,    67,    70,    71,    72,    73,     0,    51,    53,    54,
       0,    48,    49,     0,     0,     0,   114,   113,   100,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,   115,   116,     0,    17,     0,
      21,    29,    27,     0,     0,     0,    76,     0,     0,     0,
       0,     0,    75,     0,    64,     0,     0,   122,    57,   117,
     107,   108,   109,   110,   112,   111,    98,    97,   103,   104,
     101,   102,   105,   106,    99,   125,     0,    24,     0,     0,
       0,    57,    64,    80,    89,     0,     0,    52,     0,    50,
     124,    56,    58,    59,    61,     0,    78,   124,     0,    56,
       0,     0,     0,    81,    85,    82,    64,     0,     0,     0,
       0,     0,     0,    19,     0,    77,    55,    84,     0,    64,
      86,    83,     0,    94,    93,     0,    95,    46,     0,    44,
      60,     0,    18,     0,    64,     0,    90,     0,    64,    45,
      20,    79,     0,    88,     0,     0,    87,     0,    96,    91,
      64,     0,    92
};

/* YYPGOTO[NTERM-NUM].  */
static const yytype_int16 yypgoto[] =
{
    -132,  -132,  -132,   212,    46,   -68,   -66,   -65,  -132,  -132,
    -132,   170,  -132,  -132,   141,  -132,   234,     4,  -132,  -132,
    -132,  -132,  -132,    81,  -132,  -132,    53,  -132,    28,   242,
    -132,  -131,  -132,  -132,  -132,  -132,  -132,  -132,  -132,    39,
      40,  -132,  -132,  -132,  -132,     9,  -132,  -132,   -60,  -132,
    -132,  -132
};

/* YYDEFGOTO[NTERM-NUM].  */
static const yytype_int16 yydefgoto[] =
{
       0,     8,     9,    10,   106,    12,    13,    14,   222,    15,
      64,    65,    16,    67,    68,    17,    30,    31,    18,    59,
     220,   120,   121,   122,   107,    84,   201,   202,   203,    19,
      58,    69,   108,   109,   110,   111,   112,   193,   213,   214,
     215,   113,   216,   114,   260,   235,   115,   248,   116,    86,
      87,    88
};

/* YYTABLE[YYPACT[STATE-NUM]] -- What to do in state STATE-NUM.  If
   positive, shift that token.  If negative, reduce the rule whose
   number is the opposite.  If YYTABLE_NINF, syntax error.  */
static const yytype_int16 yytable[] =
{
      85,    89,   117,    63,   118,   119,    32,    33,   153,    71,
      72,    73,    74,    75,    76,    77,   233,    34,    37,    38,
     126,   127,   128,   129,    21,    22,    23,    24,    25,    26,
      27,    78,    95,   198,    96,    35,   234,    79,   145,   146,
      39,   158,   159,    92,    80,    81,    11,   241,   154,   147,
     242,    40,    82,   211,   212,    11,   132,   133,   134,   135,
      43,   210,    49,   166,   237,    44,    83,    91,    45,    46,
     170,   171,   172,   173,   174,   175,   176,   177,   178,   179,
     180,   181,   182,   183,   184,   232,   130,   131,   132,   133,
     134,   135,    47,   188,   189,   190,    48,   117,   245,   118,
     119,    50,    51,   197,     1,     2,     3,    52,   204,    53,
      54,    55,    56,   252,    57,    60,    61,   255,    63,    62,
      97,    72,    73,    74,    75,    76,    77,    66,    94,   261,
      90,   204,    70,   123,     1,     2,     3,     4,   124,     5,
     125,    98,    78,   148,    99,   223,   149,   150,   100,   101,
     151,   228,   102,   103,   104,    80,    81,   155,   156,   238,
      20,   204,   157,    82,   243,   160,   161,    21,    22,    23,
      24,    25,    26,    27,   105,   163,   164,    83,    28,    29,
     165,   250,    97,    72,    73,    74,    75,    76,    77,   167,
     168,   185,   186,   187,   191,   195,     1,     2,     3,     4,
     196,     5,   134,    98,    78,   217,    99,   205,   218,   219,
     100,   101,   221,   224,   102,   103,   104,    80,    81,   247,
     257,    41,   225,   229,   226,    82,    97,    72,    73,    74,
      75,    76,    77,   236,    93,   239,   259,   152,    36,    83,
       1,     2,     3,     4,   209,     5,   199,    98,    78,   240,
      99,    42,   230,   231,   100,   101,   254,     0,   102,   103,
     104,    80,    81,     0,     0,     0,     0,     0,     0,    82,
      97,    72,    73,    74,    75,    76,    77,     0,     0,     0,
     227,     0,     0,    83,     1,     2,     3,     4,     0,     5,
       0,    98,    78,     0,    99,     0,     0,     0,   100,   101,
       0,     0,   102,   103,   104,    80,    81,     0,     0,     0,
       0,     0,     0,    82,    97,    72,    73,    74,    75,    76,
      77,     0,     0,     0,   246,     0,     0,    83,     1,     2,
       3,     4,     0,     5,     0,    98,    78,     0,    99,     0,
       0,     0,   100,   101,     0,     0,   102,   103,   104,    80,
      81,     0,     0,     0,     0,     0,     0,    82,    97,    72,
      73,    74,    75,    76,    77,     0,     0,     0,   253,     0,
       0,    83,     1,     2,     3,     4,     0,     5,     0,    98,
      78,     0,    99,     0,     0,     0,   100,   101,     0,     0,
     102,   103,   104,    80,    81,     0,     0,     0,     0,     0,
       0,    82,    97,    72,    73,    74,    75,    76,    77,     0,
       0,     0,   256,     0,     0,    83,     1,     2,     3,     4,
       0,     5,     0,    98,    78,     0,    99,     0,     0,     0,
     100,   101,     0,     0,   102,   103,   104,    80,    81,     0,
       0,     0,     0,     0,     0,    82,    97,    72,    73,    74,
      75,    76,    77,     0,     0,     0,   258,     0,     0,    83,
       1,     2,     3,     4,     0,     5,     0,    98,    78,     0,
      99,     0,     0,     0,   100,   101,     0,     0,   102,   103,
     104,    80,    81,     0,     0,     0,     0,     0,     0,    82,
      71,    72,    73,    74,    75,    76,    77,     0,     0,     0,
     262,     0,     0,    83,     0,     0,   130,   131,   132,   133,
     134,   135,    78,     0,     0,   138,   139,     0,    79,   142,
     143,     0,     0,     0,     0,    80,    81,     1,     2,     3,
       4,     0,     5,    82,     0,     0,     6,     0,     7,   130,
     131,   132,   133,   134,   135,   136,   137,    83,   138,   139,
     140,   141,   142,   143,   144,     0,     0,   130,   131,   132,
     133,   134,   135,   136,   137,   200,   138,   139,   140,   141,
     142,   143,   144,     0,     0,   130,   131,   132,   133,   134,
     135,   136,   137,   207,   138,   139,   140,   141,   142,   143,
     144,     0,     0,     0,     0,     0,     0,     0,   169,   130,
     131,   132,   133,   134,   135,   136,   137,     0,   138,   139,
     140,   141,   142,   143,   144,     0,     0,     0,     0,     0,
       0,     0,   208,   130,   131,   132,   133,   134,   135,   136,
     137,     0,   138,   139,   140,   141,   142,   143,   144,     0,
       0,     0,     0,   162,   130,   131,   132,   133,   134,   135,
     136,   137,     0,   138,   139,   140,   141,   142,   143,   144,
       0,     0,     0,     0,   206,   130,   131,   132,   133,   134,
     135,   136,   137,     0,   138,   139,   140,   141,   142,   143,
     144,     0,     0,     0,     0,   249,   130,   131,   132,   133,
     134,   135,   136,   137,     0,   138,   139,   140,   141,   142,
     143,   144,     0,     0,     0,     0,   251,   130,   131,   132,
     133,   134,   135,   136,   137,     0,   138,   139,   140,   141,
     142,   143,   144,     0,     0,   192,   130,   131,   132,   133,
     134,   135,   136,   137,     0,   138,   139,   140,   141,   142,
     143,   144,     0,     0,   194,   130,   131,   132,   133,   134,
     135,   136,   137,     0,   138,   139,   140,   141,   142,   143,
     144,     0,     0,   244,   130,   131,   132,   133,   134,   135,
     136,   137,     0,   138,   139,   140,   141,   142,   143,   144,
     130,   131,   132,   133,   134,   135,   136,     0,     0,   138,
     139,   140,   141,   142,   143,   144,   130,   131,   132,   133,
     134,   135,     0,     0,     0,   138,   139,   140,   141,   142,
     143,   144,   130,   131,   132,   133,   134,   135,     0,     0,
       0,   138,   139,   140,   141,   142,   143
};

static const yytype_int16 yycheck[] =
{
      60,    61,    70,    17,    70,    70,     2,     3,    23,     3,
       4,     5,     6,     7,     8,     9,    39,     3,     3,    56,
      80,    81,    82,    83,    10,    11,    12,    13,    14,    15,
      16,    25,    57,   164,    59,    21,    59,    31,    54,    55,
       3,   101,   102,    57,    38,    39,     0,    59,    63,    65,
      62,     0,    46,    33,    34,     9,    40,    41,    42,    43,
      58,   192,     3,   123,    58,    58,    60,    63,    58,    58,
     130,   131,   132,   133,   134,   135,   136,   137,   138,   139,
     140,   141,   142,   143,   144,   216,    38,    39,    40,    41,
      42,    43,    58,   153,   154,   155,    58,   165,   229,   165,
     165,     3,     3,   163,    17,    18,    19,     3,   168,     3,
       3,    56,     3,   244,    56,    23,    23,   248,    17,    63,
       3,     4,     5,     6,     7,     8,     9,     3,    23,   260,
       4,   191,    29,    63,    17,    18,    19,    20,    60,    22,
       3,    24,    25,    64,    27,   205,     3,     3,    31,    32,
       4,   211,    35,    36,    37,    38,    39,    60,    58,   219,
       3,   221,     3,    46,   224,     3,     3,    10,    11,    12,
      13,    14,    15,    16,    57,    23,    56,    60,    21,    22,
      59,   241,     3,     4,     5,     6,     7,     8,     9,    61,
      29,     3,    23,    58,    29,    53,    17,    18,    19,    20,
      53,    22,    42,    24,    25,     4,    27,    62,     3,    30,
      31,    32,    59,    23,    35,    36,    37,    38,    39,     4,
       4,     9,    58,    56,    58,    46,     3,     4,     5,     6,
       7,     8,     9,    56,    64,    57,    56,    96,     4,    60,
      17,    18,    19,    20,   191,    22,   165,    24,    25,   221,
      27,     9,   213,   213,    31,    32,   247,    -1,    35,    36,
      37,    38,    39,    -1,    -1,    -1,    -1,    -1,    -1,    46,
       3,     4,     5,     6,     7,     8,     9,    -1,    -1,    -1,
      57,    -1,    -1,    60,    17,    18,    19,    20,    -1,    22,
      -1,    24,    25,    -1,    27,    -1,    -1,    -1,    31,    32,
      -1,    -1,    35,    36,    37,    38,    39,    -1,    -1,    -1,
      -1,    -1,    -1,    46,     3,     4,     5,     6,     7,     8,
       9,    -1,    -1,    -1,    57,    -1,    -1,    60,    17,    18,
      19,    20,    -1,    22,    -1,    24,    25,    -1,    27,    -1,
      -1,    -1,    31,    32,    -1,    -1,    35,    36,    37,    38,
      39,    -1,    -1,    -1,    -1,    -1,    -1,    46,     3,     4,
       5,     6,     7,     8,     9,    -1,    -1,    -1,    57,    -1,
      -1,    60,    17,    18,    19,    20,    -1,    22,    -1,    24,
      25,    -1,    27,    -1,    -1,    -1,    31,    32,    -1,    -1,
      35,    36,    37,    38,    39,    -1,    -1,    -1,    -1,    -1,
      -1,    46,     3,     4,     5,     6,     7,     8,     9,    -1,
      -1,    -1,    57,    -1,    -1,    60,    17,    18,    19,    20,
      -1,    22,    -1,    24,    25,    -1,    27,    -1,    -1,    -1,
      31,    32,    -1,    -1,    35,    36,    37,    38,    39,    -1,
      -1,    -1,    -1,    -1,    -1,    46,     3,     4,     5,     6,
       7,     8,     9,    -1,    -1,    -1,    57,    -1,    -1,    60,
      17,    18,    19,    20,    -1,    22,    -1,    24,    25,    -1,
      27,    -1,    -1,    -1,    31,    32,    -1,    -1,    35,    36,
      37,    38,    39,    -1,    -1,    -1,    -1,    -1,    -1,    46,
       3,     4,     5,     6,     7,     8,     9,    -1,    -1,    -1,
      57,    -1,    -1,    60,    -1,    -1,    38,    39,    40,    41,
      42,    43,    25,    -1,    -1,    47,    48,    -1,    31,    51,
      52,    -1,    -1,    -1,    -1,    38,    39,    17,    18,    19,
      20,    -1,    22,    46,    -1,    -1,    26,    -1,    28,    38,
      39,    40,    41,    42,    43,    44,    45,    60,    47,    48,
      49,    50,    51,    52,    53,    -1,    -1,    38,    39,    40,
      41,    42,    43,    44,    45,    64,    47,    48,    49,    50,
      51,    52,    53,    -1,    -1,    38,    39,    40,    41,    42,
      43,    44,    45,    64,    47,    48,    49,    50,    51,    52,
      53,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    61,    38,
      39,    40,    41,    42,    43,    44,    45,    -1,    47,    48,
      49,    50,    51,    52,    53,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    61,    38,    39,    40,    41,    42,    43,    44,
      45,    -1,    47,    48,    49,    50,    51,    52,    53,    -1,
      -1,    -1,    -1,    58,    38,    39,    40,    41,    42,    43,
      44,    45,    -1,    47,    48,    49,    50,    51,    52,    53,
      -1,    -1,    -1,    -1,    58,    38,    39,    40,    41,    42,
      43,    44,    45,    -1,    47,    48,    49,    50,    51,    52,
      53,    -1,    -1,    -1,    -1,    58,    38,    39,    40,    41,
      42,    43,    44,    45,    -1,    47,    48,    49,    50,    51,
      52,    53,    -1,    -1,    -1,    -1,    58,    38,    39,    40,
      41,    42,    43,    44,    45,    -1,    47,    48,    49,    50,
      51,    52,    53,    -1,    -1,    56,    38,    39,    40,    41,
      42,    43,    44,    45,    -1,    47,    48,    49,    50,    51,
      52,    53,    -1,    -1,    56,    38,    39,    40,    41,    42,
      43,    44,    45,    -1,    47,    48,    49,    50,    51,    52,
      53,    -1,    -1,    56,    38,    39,    40,    41,    42,    43,
      44,    45,    -1,    47,    48,    49,    50,    51,    52,    53,
      38,    39,    40,    41,    42,    43,    44,    -1,    -1,    47,
      48,    49,    50,    51,    52,    53,    38,    39,    40,    41,
      42,    43,    -1,    -1,    -1,    47,    48,    49,    50,    51,
      52,    53,    38,    39,    40,    41,    42,    43,    -1,    -1,
      -1,    47,    48,    49,    50,    51,    52
};

/* YYSTOS[STATE-NUM] -- The symbol kind of the accessing symbol of
   state STATE-NUM.  */
static const yytype_int8 yystos[] =
{
       0,    17,    18,    19,    20,    22,    26,    28,    69,    70,
      71,    72,    73,    74,    75,    77,    80,    83,    86,    97,
       3,    10,    11,    12,    13,    14,    15,    16,    21,    22,
      84,    85,    85,    85,     3,    21,    84,     3,    56,     3,
       0,    71,    97,    58,    58,    58,    58,    58,    58,     3,
       3,     3,     3,     3,     3,    56,     3,    56,    98,    87,
      23,    23,    63,    17,    78,    79,     3,    81,    82,    99,
      29,     3,     4,     5,     6,     7,     8,     9,    25,    31,
      38,    39,    46,    60,    93,   116,   117,   118,   119,   116,
       4,    85,    57,    79,    23,    57,    59,     3,    24,    27,
      31,    32,    35,    36,    37,    57,    72,    92,   100,   101,
     102,   103,   104,   109,   111,   114,   116,    73,    74,    75,
      89,    90,    91,    63,    60,     3,   116,   116,   116,   116,
      38,    39,    40,    41,    42,    43,    44,    45,    47,    48,
      49,    50,    51,    52,    53,    54,    55,    65,    64,     3,
       3,     4,    82,    23,    63,    60,    58,     3,   116,   116,
       3,     3,    58,    23,    56,    59,   116,    61,    29,    61,
     116,   116,   116,   116,   116,   116,   116,   116,   116,   116,
     116,   116,   116,   116,   116,     3,    23,    58,   116,   116,
     116,    29,    56,   105,    56,    53,    53,   116,    99,    91,
      64,    94,    95,    96,   116,    62,    58,    64,    61,    94,
      99,    33,    34,   106,   107,   108,   110,     4,     3,    30,
      88,    59,    76,   116,    23,    58,    58,    57,   116,    56,
     107,   108,    99,    39,    59,   113,    56,    58,   116,    57,
      96,    59,    62,   116,    56,    99,    57,     4,   115,    58,
     116,    58,    99,    57,   113,    99,    57,     4,    57,    56,
     112,    99,    57
};

/* YYR1[RULE-NUM] -- Symbol kind of the left-hand side of rule RULE-NUM.  */
static const yytype_int8 yyr1[] =
{
       0,    68,    69,    69,    70,    70,    71,    71,    72,    72,
      72,    72,    72,    72,    73,    73,    74,    75,    75,    76,
      76,    77,    78,    78,    79,    80,    81,    81,    82,    82,
      83,    83,    84,    84,    84,    84,    84,    84,    84,    85,
      85,    85,    85,    87,    86,    88,    88,    89,    89,    90,
      90,    91,    91,    91,    91,    92,    93,    94,    94,    95,
      95,    96,    98,    97,    99,    99,   100,   100,   100,   100,
     100,   100,   100,   100,   100,   100,   101,   102,   103,   103,
     104,   104,   104,   104,   105,   106,   106,   107,   108,   110,
     109,   112,   111,   113,   113,   115,   114,   116,   116,   116,
     116,   116,   116,   116,   116,   116,   116,   116,   116,   116,
     116,   116,   116,   116,   116,   116,   116,   116,   116,   116,
     116,   116,   117,   118,   118,   118,   119,   119,   119,   119,
     119,   119
};

/* YYR2[RULE-NUM] -- Number of symbols on the right-hand side of rule RULE-NUM.  */
static const yytype_int8 yyr2[] =
{
       0,     2,     2,     1,     1,     2,     1,     1,     2,     2,
       2,     2,     2,     2,     3,     5,     5,     6,    10,     1,
       3,     6,     1,     2,     4,     5,     1,     3,     1,     3,
       3,     3,     1,     1,     1,     1,     1,     1,     1,     1,
       2,     2,     1,     0,     9,     3,     2,     0,     1,     1,
       3,     1,     3,     1,     1,     5,     4,     0,     1,     1,
       3,     1,     0,     5,     0,     2,     1,     1,     1,     1,
       1,     1,     1,     1,     1,     2,     2,     5,     4,     7,
       3,     4,     4,     5,     3,     1,     2,     5,     4,     0,
       6,     0,    12,     1,     1,     0,     8,     3,     3,     3,
       2,     3,     3,     3,     3,     3,     3,     3,     3,     3,
       3,     3,     3,     2,     2,     2,     2,     3,     1,     1,
       1,     1,     3,     1,     4,     3,     1,     1,     1,     1,
       1,     1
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
#line 184 "parser_minionese.y"
        {
            fprintf(stderr, "\033[1;36m[PARSER] Programa com funções + main\033[0m\n");
        }
#line 1662 "parser_minionese.tab.c"
    break;

  case 3: /* programa: main_decl  */
#line 188 "parser_minionese.y"
        {
            fprintf(stderr, "\033[1;36m[PARSER] Programa contendo apenas main\033[0m\n");
        }
#line 1670 "parser_minionese.tab.c"
    break;

  case 14: /* var_decl: TOK_KW_DECL type TOK_ID  */
#line 219 "parser_minionese.y"
        {
            /* Declara a variável na tabela de símbolos sem valor inicial */
            if (tabela_declarar(escopo_atual, (yyvsp[0].str), (yyvsp[-1].cat), yylineno) == 0) {
                fprintf(stderr, "\033[1;32m Variável declarada: %s (%s)\033[0m\n",
                        (yyvsp[0].str), enum_para_tipo((yyvsp[-1].cat)));
            } else {
                registrar_erro(yylineno, "variável '%s' já declarada neste escopo", (yyvsp[0].str));
            }
        }
#line 1684 "parser_minionese.tab.c"
    break;

  case 15: /* var_decl: TOK_KW_DECL type TOK_ID TOK_KW_ASSIGN expr  */
#line 229 "parser_minionese.y"
        {
            /* Declara e marca como inicializada (valor vem de expr — sem valor literal aqui) */
            if (tabela_declarar(escopo_atual, (yyvsp[-2].str), (yyvsp[-3].cat), yylineno) == 0) {
                fprintf(stderr, "\033[1;32m[SEM] Variável declarada com valor: %s (%s)\033[0m\n",
                        (yyvsp[-2].str), enum_para_tipo((yyvsp[-3].cat)));
            } else {
                registrar_erro(yylineno, "variável '%s' já declarada neste escopo", (yyvsp[-2].str));
            }
        }
#line 1698 "parser_minionese.tab.c"
    break;

  case 16: /* const_decl: TOK_KW_CONST type TOK_ID TOK_KW_ASSIGN expr  */
#line 243 "parser_minionese.y"
        {
            /* Declara como constante: tabela_declarar + marcar constante=1 */
            if (tabela_declarar(escopo_atual, (yyvsp[-2].str), (yyvsp[-3].cat), yylineno) == 0) {
                Simbolo *s = tabela_buscar(escopo_atual, (yyvsp[-2].str));
                if (s) s->constante = 1;
                fprintf(stderr, "\033[1;35m Constante declarada: %s (%s)\033[0m\n",
                        (yyvsp[-2].str), enum_para_tipo((yyvsp[-3].cat)));
            } else {
                registrar_erro(yylineno, "constante '%s' já declarada", (yyvsp[-2].str));
            }
        }
#line 1714 "parser_minionese.tab.c"
    break;

  case 17: /* array_decl: TOK_KW_ARRAY type TOK_ID TOK_BRACKET_OPEN TOK_LIT_INT TOK_BRACKET_CLOSE  */
#line 259 "parser_minionese.y"
        {
            int tam = atoi((yyvsp[-1].str));
            /* Declara o símbolo como TIPO_TROPA */
            if (tabela_declarar(escopo_atual, (yyvsp[-3].str), TIPO_TROPA, yylineno) == 0) {
                /* Inicializa o vetor com tamanho e tipo dos elementos */
                tabela_inicializar_vetor(escopo_atual, (yyvsp[-3].str), tam, (yyvsp[-4].cat), yylineno);
                fprintf(stderr, "\033[1;32m Vetor declarado: %s[%d] de %s\033[0m\n",
                        (yyvsp[-3].str), tam, enum_para_tipo((yyvsp[-4].cat)));
            } else {
                registrar_erro(yylineno, "vetor '%s' já declarado", (yyvsp[-3].str));
            }
        }
#line 1731 "parser_minionese.tab.c"
    break;

  case 18: /* array_decl: TOK_KW_ARRAY type TOK_ID TOK_BRACKET_OPEN TOK_LIT_INT TOK_BRACKET_CLOSE TOK_KW_ASSIGN TOK_PIPE elem_list TOK_PIPE  */
#line 273 "parser_minionese.y"
        {
            int tam = atoi((yyvsp[-5].str));
            if (tabela_declarar(escopo_atual, (yyvsp[-7].str), TIPO_TROPA, yylineno) == 0) {
                tabela_inicializar_vetor(escopo_atual, (yyvsp[-7].str), tam, (yyvsp[-8].cat), yylineno);
                /* Nota: os valores de elem_list são atribuídos nas ações de elem_list */
                fprintf(stderr, "\033[1;32m Vetor declarado com inicialização: %s[%d] de %s\033[0m\n",
                        (yyvsp[-7].str), tam, enum_para_tipo((yyvsp[-8].cat)));
            } else {
                registrar_erro(yylineno, "vetor '%s' já declarado", (yyvsp[-7].str));
            }
        }
#line 1747 "parser_minionese.tab.c"
    break;

  case 21: /* struct_decl: TOK_KW_TYPEDEF TOK_KW_STRUCT TOK_BLOCK_OPEN struct_fields TOK_BLOCK_CLOSE TOK_ID  */
#line 294 "parser_minionese.y"
        {
            /* Registra o struct na tabela de símbolos do escopo atual */
            if (tabela_declarar(escopo_atual, (yyvsp[0].str), TIPO_GELATO, yylineno) == 0) {
                fprintf(stderr, "\033[1;34m Struct definida: %s\033[0m\n", (yyvsp[0].str));
            } else {
                registrar_erro(yylineno, "struct '%s' já declarada", (yyvsp[0].str));
            }
        }
#line 1760 "parser_minionese.tab.c"
    break;

  case 24: /* struct_field: TOK_KW_DECL type TOK_ID TOK_STMT_END  */
#line 314 "parser_minionese.y"
        {
            fprintf(stderr, "\033[1;34m   Campo de struct: %s (%s)\033[0m\n",
                    (yyvsp[-1].str), enum_para_tipo((yyvsp[-2].cat)));
        }
#line 1769 "parser_minionese.tab.c"
    break;

  case 25: /* enum_decl: TOK_KW_ENUM TOK_ID TOK_BLOCK_OPEN enum_fields TOK_BLOCK_CLOSE  */
#line 323 "parser_minionese.y"
        {
            if (tabela_declarar(escopo_atual, (yyvsp[-3].str), TIPO_ENUM, yylineno) == 0) {
                fprintf(stderr, "\033[1;33m Enum definido: %s\033[0m\n", (yyvsp[-3].str));
            } else {
                registrar_erro(yylineno, "enum '%s' já declarado", (yyvsp[-3].str));
            }
        }
#line 1781 "parser_minionese.tab.c"
    break;

  case 28: /* enum_field: TOK_ID  */
#line 339 "parser_minionese.y"
        {
            /* Valor automático (índice 0, 1, 2… — simplificado) */
            fprintf(stderr, "\033[1;33m   Campo enum: %s (valor automático)\033[0m\n", (yyvsp[0].str));
        }
#line 1790 "parser_minionese.tab.c"
    break;

  case 29: /* enum_field: TOK_ID TOK_KW_ASSIGN TOK_LIT_INT  */
#line 344 "parser_minionese.y"
        {
            int val = atoi((yyvsp[0].str));
            fprintf(stderr, "\033[1;33m  Campo enum: %s = %d\033[0m\n", (yyvsp[-2].str), val);
            /* tabela_adicionar_valor_enum é chamado em enum_decl com o nome do enum;
               aqui guardamos numa lista temporária se necessário. */
        }
#line 1801 "parser_minionese.tab.c"
    break;

  case 30: /* typedef_decl: TOK_KW_TYPEDEF primitive_type TOK_ID  */
#line 355 "parser_minionese.y"
        {
            if (tabela_declarar_typedef(escopo_atual, (yyvsp[0].str), (yyvsp[-1].cat), NULL, yylineno) == 0) {
                fprintf(stderr, "\033[0;37m Typedef: %s -> %s\033[0m\n",
                        (yyvsp[0].str), enum_para_tipo((yyvsp[-1].cat)));
            } else {
                registrar_erro(yylineno, "typedef '%s' já declarado", (yyvsp[0].str));
            }
        }
#line 1814 "parser_minionese.tab.c"
    break;

  case 31: /* typedef_decl: TOK_KW_TYPEDEF TOK_ID TOK_ID  */
#line 364 "parser_minionese.y"
        {
            /* Typedef sobre tipo customizado (struct ou outro typedef) */
            Simbolo *alvo = tabela_resolver_gelato(escopo_atual, (yyvsp[-1].str));
            CategoriaSimbolo cat = alvo ? TIPO_GELATO : TIPO_INVALIDO;
            if (cat == TIPO_INVALIDO) {
                registrar_erro(yylineno, "tipo '%s' não encontrado para typedef", (yyvsp[-1].str));
            } else if (tabela_declarar_typedef(escopo_atual, (yyvsp[0].str), cat, alvo, yylineno) == 0) {
                fprintf(stderr, "\033[0;37m Typedef customizado: %s -> %s\033[0m\n", (yyvsp[0].str), (yyvsp[-1].str));
            } else {
                registrar_erro(yylineno, "typedef '%s' já declarado", (yyvsp[0].str));
            }
        }
#line 1831 "parser_minionese.tab.c"
    break;

  case 32: /* primitive_type: TOK_TYPE_INT  */
#line 380 "parser_minionese.y"
                      { (yyval.cat) = TIPO_STUART;    }
#line 1837 "parser_minionese.tab.c"
    break;

  case 33: /* primitive_type: TOK_TYPE_LONG  */
#line 381 "parser_minionese.y"
                      { (yyval.cat) = TIPO_KEVIN;     }
#line 1843 "parser_minionese.tab.c"
    break;

  case 34: /* primitive_type: TOK_TYPE_SHORT  */
#line 382 "parser_minionese.y"
                      { (yyval.cat) = TIPO_BOB;       }
#line 1849 "parser_minionese.tab.c"
    break;

  case 35: /* primitive_type: TOK_TYPE_FLOAT  */
#line 383 "parser_minionese.y"
                      { (yyval.cat) = TIPO_WII;       }
#line 1855 "parser_minionese.tab.c"
    break;

  case 36: /* primitive_type: TOK_TYPE_DOUBLE  */
#line 384 "parser_minionese.y"
                      { (yyval.cat) = TIPO_WIIII;     }
#line 1861 "parser_minionese.tab.c"
    break;

  case 37: /* primitive_type: TOK_TYPE_BOOL  */
#line 385 "parser_minionese.y"
                      { (yyval.cat) = TIPO_MOODI;     }
#line 1867 "parser_minionese.tab.c"
    break;

  case 38: /* primitive_type: TOK_TYPE_STRING  */
#line 386 "parser_minionese.y"
                      { (yyval.cat) = TIPO_BLABLABLA; }
#line 1873 "parser_minionese.tab.c"
    break;

  case 39: /* type: primitive_type  */
#line 391 "parser_minionese.y"
                           { (yyval.cat) = (yyvsp[0].cat); }
#line 1879 "parser_minionese.tab.c"
    break;

  case 40: /* type: TOK_KW_STRUCT TOK_ID  */
#line 392 "parser_minionese.y"
                           { (yyval.cat) = TIPO_GELATO; }
#line 1885 "parser_minionese.tab.c"
    break;

  case 41: /* type: TOK_KW_ENUM TOK_ID  */
#line 393 "parser_minionese.y"
                           { (yyval.cat) = TIPO_ENUM;   }
#line 1891 "parser_minionese.tab.c"
    break;

  case 42: /* type: TOK_ID  */
#line 395 "parser_minionese.y"
        {
            /* Resolve typedef ou struct por nome */
            (yyval.cat) = tabela_resolver_tipo(escopo_atual, TIPO_INVALIDO, (yyvsp[0].str));
            if ((yyval.cat) == TIPO_INVALIDO) {
                registrar_erro(yylineno, "tipo '%s' não reconhecido", (yyvsp[0].str));
            }
        }
#line 1903 "parser_minionese.tab.c"
    break;

  case 43: /* $@1: %empty  */
#line 409 "parser_minionese.y"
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
#line 1918 "parser_minionese.tab.c"
    break;

  case 44: /* func_decl: TOK_KW_FUNC_DECL TOK_ID $@1 TOK_KW_PARAM params TOK_BLOCK_OPEN stmts return_opt TOK_BLOCK_CLOSE  */
#line 421 "parser_minionese.y"
        {
            fprintf(stderr,
                "\033[1;36m Função '%s' processada\033[0m\n",
                func_corrente ? func_corrente : "?");
            finalizar_escopo();
            func_corrente = NULL;
        }
#line 1930 "parser_minionese.tab.c"
    break;

  case 55: /* func_call_stmt: TOK_KW_CALL TOK_ID TOK_KW_PARAM args TOK_STMT_END  */
#line 454 "parser_minionese.y"
        {
            /* Verifica se a função foi declarada */
            Simbolo *f = tabela_buscar_hierarquica(escopo_atual, (yyvsp[-3].str));
            if (!f) {
                registrar_erro(yylineno, "função '%s' não declarada", (yyvsp[-3].str));
            } else if (f->categoria != TIPO_FUNCAO) {
                registrar_erro(yylineno, "'%s' não é uma função", (yyvsp[-3].str));
            } else {
                fprintf(stderr, "\033[0;37m Chamada de função: %s()\033[0m\n", (yyvsp[-3].str));
            }
        }
#line 1946 "parser_minionese.tab.c"
    break;

  case 56: /* func_call_expr: TOK_KW_CALL TOK_ID TOK_KW_PARAM args  */
#line 470 "parser_minionese.y"
        {
            Simbolo *f = tabela_buscar_hierarquica(escopo_atual, (yyvsp[-2].str));
            if (!f) {
                registrar_erro(yylineno, "função '%s' não declarada", (yyvsp[-2].str));
            } else {
                fprintf(stderr, "\033[0;37m Chamada de função em expressão: %s()\033[0m\n", (yyvsp[-2].str));
            }
        }
#line 1959 "parser_minionese.tab.c"
    break;

  case 62: /* $@2: %empty  */
#line 500 "parser_minionese.y"
        {
            /* Abre escopo do main */
            criar_novo_escopo();
        }
#line 1968 "parser_minionese.tab.c"
    break;

  case 63: /* main_decl: TOK_KW_MAIN TOK_BLOCK_OPEN $@2 stmts TOK_BLOCK_CLOSE  */
#line 505 "parser_minionese.y"
        {
            fprintf(stderr, "\033[1;32m Bloco main encerrado\033[0m\n");
            finalizar_escopo();
        }
#line 1977 "parser_minionese.tab.c"
    break;

  case 76: /* break_stmt: TOK_KW_BREAK TOK_STMT_END  */
#line 536 "parser_minionese.y"
        {
            fprintf(stderr, "\033[0;33m break (stopa)\033[0m\n");
        }
#line 1985 "parser_minionese.tab.c"
    break;

  case 77: /* print_stmt: TOK_KW_PRINT TOK_PAREN_OPEN expr TOK_PAREN_CLOSE TOK_STMT_END  */
#line 544 "parser_minionese.y"
        {
            fprintf(stderr, "\033[0;34m speyda (print) processado\033[0m\n");
        }
#line 1993 "parser_minionese.tab.c"
    break;

  case 78: /* assign_stmt: TOK_ID TOK_KW_ASSIGN expr TOK_STMT_END  */
#line 552 "parser_minionese.y"
        {
            /* Verifica se a variável foi declarada antes de atribuir */
            Simbolo *v = tabela_buscar_hierarquica(escopo_atual, (yyvsp[-3].str));
            if (!v) {
                registrar_erro(yylineno, "variável '%s' não declarada", (yyvsp[-3].str));
            } else if (v->constante) {
                registrar_erro(yylineno, "'%s' é constante, não pode ser reatribuída", (yyvsp[-3].str));
            } else {
                /* Marca como inicializada (valor real vem de expr — sem literal aqui) */
                v->inicializado = 1;
                fprintf(stderr, "\033[0;35m Atribuição: %s\033[0m\n", (yyvsp[-3].str));
            }
        }
#line 2011 "parser_minionese.tab.c"
    break;

  case 79: /* assign_stmt: TOK_ID TOK_BRACKET_OPEN expr TOK_BRACKET_CLOSE TOK_KW_ASSIGN expr TOK_STMT_END  */
#line 566 "parser_minionese.y"
        {
            /* Verifica se o vetor foi declarado */
            Simbolo *v = tabela_buscar_hierarquica(escopo_atual, (yyvsp[-6].str));
            if (!v) {
                registrar_erro(yylineno, "vetor '%s' não declarado", (yyvsp[-6].str));
            } else if (v->categoria != TIPO_TROPA) {
                registrar_erro(yylineno, "'%s' não é um vetor", (yyvsp[-6].str));
            } else {
                fprintf(stderr, "\033[0;35m Atribuição em vetor: %s[...]\033[0m\n", (yyvsp[-6].str));
            }
        }
#line 2027 "parser_minionese.tab.c"
    break;

  case 80: /* if_stmt: TOK_KW_IF expr if_body  */
#line 582 "parser_minionese.y"
        {
            fprintf(stderr, "\033[0;36m if simples processado\033[0m\n");
        }
#line 2035 "parser_minionese.tab.c"
    break;

  case 81: /* if_stmt: TOK_KW_IF expr if_body elif_list  */
#line 586 "parser_minionese.y"
        {
            fprintf(stderr, "\033[0;36m if com elif(s) processado\033[0m\n");
        }
#line 2043 "parser_minionese.tab.c"
    break;

  case 82: /* if_stmt: TOK_KW_IF expr if_body else_block  */
#line 590 "parser_minionese.y"
        {
            fprintf(stderr, "\033[0;36m if com else processado\033[0m\n");
        }
#line 2051 "parser_minionese.tab.c"
    break;

  case 83: /* if_stmt: TOK_KW_IF expr if_body elif_list else_block  */
#line 594 "parser_minionese.y"
        {
            fprintf(stderr, "\033[0;36m if com elif(s) e else processado\033[0m\n");
        }
#line 2059 "parser_minionese.tab.c"
    break;

  case 84: /* if_body: TOK_BLOCK_OPEN stmts TOK_BLOCK_CLOSE  */
#line 602 "parser_minionese.y"
        {
            /* escopo aberto/fechado pelos tokens :) e :( via criar_novo_escopo
               nas ações de stmts */
        }
#line 2068 "parser_minionese.tab.c"
    break;

  case 89: /* $@3: %empty  */
#line 624 "parser_minionese.y"
        { criar_novo_escopo(); }
#line 2074 "parser_minionese.tab.c"
    break;

  case 90: /* while_stmt: TOK_KW_WHILE expr TOK_BLOCK_OPEN $@3 stmts TOK_BLOCK_CLOSE  */
#line 626 "parser_minionese.y"
        {
            finalizar_escopo();
            fprintf(stderr, "\033[1;30m while processado\033[0m\n");
        }
#line 2083 "parser_minionese.tab.c"
    break;

  case 91: /* $@4: %empty  */
#line 638 "parser_minionese.y"
        {
            criar_novo_escopo();
            /* Declara a variável de iteração no escopo do for */
            if (tabela_declarar(escopo_atual, (yyvsp[-7].str), TIPO_STUART, yylineno) == 0) {
                int inicio = atoi((yyvsp[-5].str));
                tabela_atribuir(escopo_atual, (yyvsp[-7].str), &inicio);
            }
        }
#line 2096 "parser_minionese.tab.c"
    break;

  case 92: /* for_stmt: TOK_KW_FOR TOK_ID TOK_OP_IN TOK_LIT_INT range_sep TOK_LIT_INT range_sep TOK_LIT_INT TOK_BLOCK_OPEN $@4 stmts TOK_BLOCK_CLOSE  */
#line 647 "parser_minionese.y"
        {
            fprintf(stderr, "\033[1;30m for: %s em %s..%s (step %s)\033[0m\n",
                    (yyvsp[-10].str), (yyvsp[-8].str), (yyvsp[-6].str), (yyvsp[-4].str));
            finalizar_escopo();
        }
#line 2106 "parser_minionese.tab.c"
    break;

  case 95: /* $@5: %empty  */
#line 664 "parser_minionese.y"
        {
            /* Verifica se o iterável (ID) existe e é vetor */
            Simbolo *iter = tabela_buscar_hierarquica(escopo_atual, (yyvsp[-1].str));
            if (!iter) {
                registrar_erro(yylineno, "'%s' não declarado para foreach", (yyvsp[-1].str));
            } else if (iter->categoria != TIPO_TROPA) {
                fprintf(stderr, "\033[1;31m AVISO: '%s' não é vetor em foreach (linha %d)\033[0m\n",
                        (yyvsp[-1].str), yylineno);
            }
            criar_novo_escopo();
            /* Declara a variável de elemento no escopo do foreach */
            CategoriaSimbolo tipo_elem = (iter && iter->categoria == TIPO_TROPA)
                                         ? iter->dados.tropa.tipo_elemento
                                         : TIPO_INVALIDO;
            if (tipo_elem != TIPO_INVALIDO)
                tabela_declarar(escopo_atual, (yyvsp[-3].str), tipo_elem, yylineno);
        }
#line 2128 "parser_minionese.tab.c"
    break;

  case 96: /* foreach_stmt: TOK_KW_FOREACH TOK_ID TOK_OP_IN TOK_ID TOK_BLOCK_OPEN $@5 stmts TOK_BLOCK_CLOSE  */
#line 682 "parser_minionese.y"
        {
            fprintf(stderr, "\033[1;30m foreach: %s em %s\033[0m\n", (yyvsp[-6].str), (yyvsp[-4].str));
            finalizar_escopo();
        }
#line 2137 "parser_minionese.tab.c"
    break;

  case 97: /* expr: expr TOK_OP_OR expr  */
#line 693 "parser_minionese.y"
                              { /* OR  */ }
#line 2143 "parser_minionese.tab.c"
    break;

  case 98: /* expr: expr TOK_OP_AND expr  */
#line 694 "parser_minionese.y"
                              { /* AND */ }
#line 2149 "parser_minionese.tab.c"
    break;

  case 99: /* expr: expr TOK_OP_IN expr  */
#line 695 "parser_minionese.y"
                              { /* IN  */ }
#line 2155 "parser_minionese.tab.c"
    break;

  case 100: /* expr: TOK_OP_NOT expr  */
#line 696 "parser_minionese.y"
                              { /* NOT */ }
#line 2161 "parser_minionese.tab.c"
    break;

  case 101: /* expr: expr TOK_OP_EQ expr  */
#line 697 "parser_minionese.y"
                              { /* EQ  */ }
#line 2167 "parser_minionese.tab.c"
    break;

  case 102: /* expr: expr TOK_OP_NEQ expr  */
#line 698 "parser_minionese.y"
                              { /* NEQ */ }
#line 2173 "parser_minionese.tab.c"
    break;

  case 103: /* expr: expr TOK_OP_GT expr  */
#line 699 "parser_minionese.y"
                              { /* GT  */ }
#line 2179 "parser_minionese.tab.c"
    break;

  case 104: /* expr: expr TOK_OP_LT expr  */
#line 700 "parser_minionese.y"
                              { /* LT  */ }
#line 2185 "parser_minionese.tab.c"
    break;

  case 105: /* expr: expr TOK_OP_GTE expr  */
#line 701 "parser_minionese.y"
                              { /* GTE */ }
#line 2191 "parser_minionese.tab.c"
    break;

  case 106: /* expr: expr TOK_OP_LTE expr  */
#line 702 "parser_minionese.y"
                              { /* LTE */ }
#line 2197 "parser_minionese.tab.c"
    break;

  case 107: /* expr: expr TOK_OP_ADD expr  */
#line 703 "parser_minionese.y"
                              { /* ADD */ }
#line 2203 "parser_minionese.tab.c"
    break;

  case 108: /* expr: expr TOK_OP_SUB expr  */
#line 704 "parser_minionese.y"
                              { /* SUB */ }
#line 2209 "parser_minionese.tab.c"
    break;

  case 109: /* expr: expr TOK_OP_MUL expr  */
#line 705 "parser_minionese.y"
                              { /* MUL */ }
#line 2215 "parser_minionese.tab.c"
    break;

  case 110: /* expr: expr TOK_OP_DIV expr  */
#line 706 "parser_minionese.y"
                              { /* DIV */ }
#line 2221 "parser_minionese.tab.c"
    break;

  case 111: /* expr: expr TOK_OP_MOD expr  */
#line 707 "parser_minionese.y"
                              { /* MOD */ }
#line 2227 "parser_minionese.tab.c"
    break;

  case 112: /* expr: expr TOK_OP_POW expr  */
#line 708 "parser_minionese.y"
                              { /* POW */ }
#line 2233 "parser_minionese.tab.c"
    break;

  case 113: /* expr: TOK_OP_SUB expr  */
#line 709 "parser_minionese.y"
                                   { /* unário - */ }
#line 2239 "parser_minionese.tab.c"
    break;

  case 114: /* expr: TOK_OP_ADD expr  */
#line 710 "parser_minionese.y"
                                   { /* unário + */ }
#line 2245 "parser_minionese.tab.c"
    break;

  case 115: /* expr: variable TOK_OP_INC  */
#line 711 "parser_minionese.y"
                              { /* INC */ }
#line 2251 "parser_minionese.tab.c"
    break;

  case 116: /* expr: variable TOK_OP_DEC  */
#line 712 "parser_minionese.y"
                              { /* DEC */ }
#line 2257 "parser_minionese.tab.c"
    break;

  case 122: /* input_expr: TOK_KW_INPUT TOK_PAREN_OPEN TOK_PAREN_CLOSE  */
#line 723 "parser_minionese.y"
        {
            fprintf(stderr, "\033[0;37m Entrada de dados (me want banana)\033[0m\n");
        }
#line 2265 "parser_minionese.tab.c"
    break;

  case 123: /* variable: TOK_ID  */
#line 731 "parser_minionese.y"
        {
            /* Verifica se a variável foi declarada */
            Simbolo *v = tabela_buscar_hierarquica(escopo_atual, (yyvsp[0].str));
            if (!v) {
                registrar_erro(yylineno, "variável '%s' usada sem declaração", (yyvsp[0].str));
            }
        }
#line 2277 "parser_minionese.tab.c"
    break;

  case 124: /* variable: TOK_ID TOK_BRACKET_OPEN expr TOK_BRACKET_CLOSE  */
#line 739 "parser_minionese.y"
        {
            Simbolo *v = tabela_buscar_hierarquica(escopo_atual, (yyvsp[-3].str));
            if (!v) {
                registrar_erro(yylineno, "vetor '%s' não declarado", (yyvsp[-3].str));
            } else if (v->categoria != TIPO_TROPA) {
                registrar_erro(yylineno, "'%s' não é vetor", (yyvsp[-3].str));
            }
        }
#line 2290 "parser_minionese.tab.c"
    break;

  case 125: /* variable: variable TOK_DOT TOK_ID  */
#line 748 "parser_minionese.y"
        {
            /* Acesso a campo de struct — validação simplificada */
            fprintf(stderr, "\033[0;33m Acesso a campo de struct: .%s\033[0m\n", (yyvsp[0].str));
        }
#line 2299 "parser_minionese.tab.c"
    break;

  case 126: /* literal: TOK_LIT_INT  */
#line 755 "parser_minionese.y"
                     { /* int literal  */ }
#line 2305 "parser_minionese.tab.c"
    break;

  case 127: /* literal: TOK_LIT_FLOAT  */
#line 756 "parser_minionese.y"
                     { /* float literal */ }
#line 2311 "parser_minionese.tab.c"
    break;

  case 128: /* literal: TOK_LIT_STRING  */
#line 757 "parser_minionese.y"
                     { /* string literal */ }
#line 2317 "parser_minionese.tab.c"
    break;

  case 129: /* literal: TOK_LIT_TRUE  */
#line 758 "parser_minionese.y"
                     { /* bananana */ }
#line 2323 "parser_minionese.tab.c"
    break;

  case 130: /* literal: TOK_LIT_FALSE  */
#line 759 "parser_minionese.y"
                     { /* bananonina */ }
#line 2329 "parser_minionese.tab.c"
    break;

  case 131: /* literal: TOK_LIT_NULL  */
#line 760 "parser_minionese.y"
                     { /* noo */ }
#line 2335 "parser_minionese.tab.c"
    break;


#line 2339 "parser_minionese.tab.c"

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

#line 763 "parser_minionese.y"


/* ══════════════════════════════════════════════════════════════════
   MAIN
   ══════════════════════════════════════════════════════════════════ */

int main(int argc, char **argv) {
    printf(
        "\033[1;34m"
        "╔════════════════════════════════════════════════════════════════╗\n"
        "║     COMPILADOR MINIONESE — Analisador Sintático                ║\n"
        "╚════════════════════════════════════════════════════════════════╝\n"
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

        printf("\033[1;33m╔════════════════════════════════════════════════════════════════╗\n"
               "║                     Código Fonte                               ║\n"
               "╚════════════════════════════════════════════════════════════════╝\033[0m\n");
        char linha_buf[1024];
        int num_linha = 1;
        while (fgets(linha_buf, sizeof(linha_buf), f))
            printf("\033[0;37m%4d | \033[0m%s", num_linha++, linha_buf);
        printf("\n");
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
            "╔════════════════════════════════════════════════════════════════╗\n"
            "║      Análise sintática concluída sem erros!                    ║\n"
            "╚════════════════════════════════════════════════════════════════╝\n"
            "\033[0m"
        );
    } else {
        fprintf(stderr,
            "\033[1;31m\n"
            "╔════════════════════════════════════════════════════════════════╗\n"
            "║   Análise concluída com %d erro(s).                            ║   \n"
            "╠════════════════════════════════════════════════════════════════╣\n",
            num_erros);
        int lim = num_erros < MAX_ERROS ? num_erros : MAX_ERROS;
        for (int e = 0; e < lim; e++)
            fprintf(stderr,
                "║  Erro %2d → Linha %3d: %-39s║\n",
                e + 1, lista_erros[e].linha, lista_erros[e].msg);
        fprintf(stderr,
            "╚════════════════════════════════════════════════════════════════╝\n"
            "\033[0m");
    }

    tabela_liberar(escopo_atual);
    free(escopo_atual);

    return (num_erros > 0 || resultado != 0) ? 1 : 0;
}
