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


#line 181 "AnaliseSintatica/parser_minionese.tab.c"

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
  YYSYMBOL_struct_fields = 77,             /* struct_fields  */
  YYSYMBOL_struct_field = 78,              /* struct_field  */
  YYSYMBOL_enum_decl = 79,                 /* enum_decl  */
  YYSYMBOL_enum_fields = 80,               /* enum_fields  */
  YYSYMBOL_enum_field = 81,                /* enum_field  */
  YYSYMBOL_typedef_decl = 82,              /* typedef_decl  */
  YYSYMBOL_primitive_type = 83,            /* primitive_type  */
  YYSYMBOL_type = 84,                      /* type  */
  YYSYMBOL_func_decl = 85,                 /* func_decl  */
  YYSYMBOL_86_1 = 86,                      /* $@1  */
  YYSYMBOL_return_opt = 87,                /* return_opt  */
  YYSYMBOL_params = 88,                    /* params  */
  YYSYMBOL_param_list = 89,                /* param_list  */
  YYSYMBOL_param = 90,                     /* param  */
  YYSYMBOL_func_call_expr = 91,            /* func_call_expr  */
  YYSYMBOL_args = 92,                      /* args  */
  YYSYMBOL_arg_list = 93,                  /* arg_list  */
  YYSYMBOL_arg = 94,                       /* arg  */
  YYSYMBOL_main_decl = 95,                 /* main_decl  */
  YYSYMBOL_96_2 = 96,                      /* $@2  */
  YYSYMBOL_stmts = 97,                     /* stmts  */
  YYSYMBOL_stmt = 98,                      /* stmt  */
  YYSYMBOL_break_stmt = 99,                /* break_stmt  */
  YYSYMBOL_assign_stmt = 100,              /* assign_stmt  */
  YYSYMBOL_if_stmt = 101,                  /* if_stmt  */
  YYSYMBOL_if_body = 102,                  /* if_body  */
  YYSYMBOL_103_3 = 103,                    /* $@3  */
  YYSYMBOL_elif_list = 104,                /* elif_list  */
  YYSYMBOL_elif_block = 105,               /* elif_block  */
  YYSYMBOL_else_block = 106,               /* else_block  */
  YYSYMBOL_while_stmt = 107,               /* while_stmt  */
  YYSYMBOL_108_4 = 108,                    /* $@4  */
  YYSYMBOL_for_stmt = 109,                 /* for_stmt  */
  YYSYMBOL_110_5 = 110,                    /* $@5  */
  YYSYMBOL_range_sep = 111,                /* range_sep  */
  YYSYMBOL_foreach_stmt = 112,             /* foreach_stmt  */
  YYSYMBOL_113_6 = 113,                    /* $@6  */
  YYSYMBOL_expr = 114,                     /* expr  */
  YYSYMBOL_variable = 115,                 /* variable  */
  YYSYMBOL_literal = 116                   /* literal  */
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
typedef yytype_uint8 yy_state_t;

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
#define YYLAST   784

/* YYNTOKENS -- Number of terminals.  */
#define YYNTOKENS  66
/* YYNNTS -- Number of nonterminals.  */
#define YYNNTS  51
/* YYNRULES -- Number of rules.  */
#define YYNRULES  127
/* YYNSTATES -- Number of states.  */
#define YYNSTATES  255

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
       0,   228,   228,   232,   239,   240,   244,   245,   246,   258,
     259,   260,   261,   262,   263,   268,   281,   282,   287,   303,
     316,   332,   333,   338,   350,   351,   358,   367,   378,   379,
     383,   388,   399,   408,   425,   426,   427,   428,   429,   430,
     431,   436,   437,   438,   439,   454,   453,   476,   477,   480,
     481,   485,   486,   490,   499,   512,   524,   525,   529,   530,
     534,   543,   542,   559,   560,   565,   566,   567,   568,   569,
     570,   571,   572,   573,   582,   596,   610,   626,   630,   634,
     638,   647,   646,   660,   661,   665,   669,   675,   674,   694,
     691,   727,   728,   734,   733,   769,   770,   771,   772,   773,
     774,   775,   776,   777,   778,   779,   780,   781,   782,   783,
     784,   785,   786,   787,   788,   789,   790,   791,   792,   797,
     807,   818,   826,   827,   828,   829,   830,   831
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
  "array_decl", "elem_list", "struct_decl", "struct_fields",
  "struct_field", "enum_decl", "enum_fields", "enum_field", "typedef_decl",
  "primitive_type", "type", "func_decl", "$@1", "return_opt", "params",
  "param_list", "param", "func_call_expr", "args", "arg_list", "arg",
  "main_decl", "$@2", "stmts", "stmt", "break_stmt", "assign_stmt",
  "if_stmt", "if_body", "$@3", "elif_list", "elif_block", "else_block",
  "while_stmt", "$@4", "for_stmt", "$@5", "range_sep", "foreach_stmt",
  "$@6", "expr", "variable", "literal", YY_NULLPTR
};

static const char *
yysymbol_name (yysymbol_kind_t yysymbol)
{
  return yytname[yysymbol];
}
#endif

#define YYPACT_NINF (-156)

#define yypact_value_is_default(Yyn) \
  ((Yyn) == YYPACT_NINF)

#define YYTABLE_NINF (-1)

#define yytable_value_is_error(Yyn) \
  0

/* YYPACT[STATE-NUM] -- Index in YYTABLE of the portion describing
   STATE-NUM.  */
static const yytype_int16 yypact[] =
{
      34,   -55,    79,    79,    79,   470,    16,   -20,    33,    42,
      34,  -156,  -156,   -13,   -12,   -10,    -8,    -1,     5,  -156,
    -156,  -156,  -156,  -156,  -156,  -156,  -156,  -156,  -156,  -156,
      76,    78,  -156,    80,    82,    83,    93,    44,    96,    48,
    -156,  -156,  -156,  -156,  -156,  -156,  -156,  -156,  -156,  -156,
    -156,  -156,  -156,   101,   106,    58,  -156,    86,  -156,   102,
    -156,    99,     1,  -156,     1,   130,    79,    -6,  -156,   118,
     -30,  -156,   103,   125,    84,  -156,  -156,  -156,  -156,  -156,
    -156,   143,     1,     1,     1,     1,  -156,   687,   -35,  -156,
     687,    91,   151,   152,  -156,   153,  -156,   102,   100,   -11,
     104,     1,     1,   156,   159,  -156,  -156,  -156,  -156,  -156,
    -156,  -156,  -156,  -156,   546,    79,   109,   107,  -156,     1,
     138,  -156,  -156,   719,   522,     1,     1,     1,     1,     1,
       1,     1,     1,     1,     1,     1,     1,     1,     1,     1,
    -156,  -156,   163,   144,   115,  -156,  -156,  -156,  -156,     1,
       1,  -156,   630,   649,   128,   129,  -156,   178,  -156,   125,
     486,   122,  -156,   110,   110,   145,   145,   145,   145,   465,
     703,    77,    77,   734,   734,    77,    77,   719,  -156,   123,
    -156,   567,   504,  -156,     0,  -156,   180,   187,   170,   169,
    -156,  -156,     1,     1,  -156,   172,  -156,     1,   142,     0,
    -156,  -156,  -156,   -24,   146,     1,   463,   137,   141,   150,
    -156,   687,   -31,   687,     1,   211,   668,  -156,  -156,  -156,
     253,  -156,  -156,   204,  -156,   687,  -156,   588,  -156,  -156,
       1,     1,  -156,   609,  -156,  -156,   295,  -156,   -24,  -156,
    -156,  -156,   687,  -156,   337,  -156,   205,   379,  -156,   157,
    -156,  -156,  -156,   421,  -156
};

/* YYDEFACT[STATE-NUM] -- Default reduction number in state STATE-NUM.
   Performed when YYTABLE does not specify something else to do.  Zero
   means the default is an error.  */
static const yytype_int8 yydefact[] =
{
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     4,     6,     0,     0,     0,     0,     0,     0,     7,
       3,     8,    44,    34,    35,    36,    37,    38,    39,    40,
       0,     0,    41,     0,     0,     0,     0,     0,     0,     0,
      61,    45,     1,     5,     2,     9,    10,    11,    12,    13,
      14,    42,    43,    16,     0,     0,    33,     0,    32,     0,
      63,     0,     0,    15,     0,     0,     0,     0,    24,    30,
       0,    28,     0,    49,   119,   122,   123,   124,   125,   126,
     127,     0,     0,     0,     0,     0,   118,    17,   117,   116,
      18,     0,     0,     0,    25,     0,    27,     0,     0,   119,
       0,     0,     0,     0,     0,    62,    65,    64,    67,    66,
      68,    69,    70,    71,     0,     0,     0,    50,    51,     0,
       0,   112,   111,    98,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
     113,   114,     0,    19,     0,    23,    31,    29,    73,     0,
       0,    74,     0,     0,     0,     0,    72,     0,    63,     0,
       0,     0,   115,   105,   106,   107,   108,   110,   109,    96,
      95,   101,   102,    99,   100,   103,   104,    97,   121,     0,
      26,     0,     0,    81,    77,    87,     0,     0,    53,     0,
      52,   120,    56,     0,    75,   120,    63,     0,     0,    78,
      83,    79,    63,     0,     0,     0,     0,     0,     0,    57,
      58,    60,     0,    21,     0,     0,     0,    63,    84,    80,
       0,    92,    91,     0,    93,    54,    48,     0,    46,    55,
       0,     0,    20,     0,    82,    63,     0,    88,     0,    63,
      47,    59,    22,    76,     0,    86,     0,     0,    85,     0,
      94,    89,    63,     0,    90
};

/* YYPGOTO[NTERM-NUM].  */
static const yytype_int16 yypgoto[] =
{
    -156,  -156,  -156,   200,    14,  -156,  -156,  -156,  -156,  -156,
    -156,  -156,   154,  -156,  -156,   126,  -156,   217,    12,  -156,
    -156,  -156,  -156,  -156,    65,  -156,  -156,  -156,    -5,   216,
    -156,  -155,  -156,  -156,  -156,  -156,  -156,  -156,  -156,    35,
      36,  -156,  -156,  -156,  -156,     4,  -156,  -156,   -62,  -156,
    -156
};

/* YYDEFGOTO[NTERM-NUM].  */
static const yytype_uint8 yydefgoto[] =
{
       0,     9,    10,    11,   106,    13,    63,    14,    15,   212,
      16,    67,    68,    17,    70,    71,    18,    32,    33,    19,
      61,   207,   116,   117,   118,    86,   208,   209,   210,    20,
      60,    72,   107,   108,   109,   110,   184,   196,   199,   200,
     201,   111,   202,   112,   252,   223,   113,   239,   114,    88,
      89
};

/* YYTABLE[YYPACT[STATE-NUM]] -- What to do in state STATE-NUM.  If
   positive, shift that token.  If negative, reduce the rule whose
   number is the opposite.  If YYTABLE_NINF, syntax error.  */
static const yytype_uint8 yytable[] =
{
      87,    21,    90,   189,    74,    75,    76,    77,    78,    79,
      80,    66,   149,   221,    12,    34,    35,   140,   141,    39,
     121,   122,   123,   124,    12,    96,   231,    97,   142,   232,
      81,   197,   198,   222,    40,     1,    41,    82,    83,   152,
     153,   215,    42,    45,    46,    84,    47,   220,    48,    93,
     150,     2,     3,     4,     5,    49,     6,   160,     7,    85,
       8,    50,   236,   163,   164,   165,   166,   167,   168,   169,
     170,   171,   172,   173,   174,   175,   176,   177,    92,    51,
     244,    52,    22,    53,   247,    54,    55,   181,   182,    23,
      24,    25,    26,    27,    28,    29,    56,   253,    57,    58,
      30,    31,    59,    66,    98,    69,    99,    75,    76,    77,
      78,    79,    80,   125,   126,   127,   128,   129,   130,    65,
       2,     3,     4,     5,    62,     6,    73,   157,   100,    64,
     211,   213,    81,   101,    91,   216,   102,   103,   104,    82,
      83,    95,   115,   225,   227,   119,   120,    84,   127,   128,
     129,   130,   233,   143,   144,   145,   148,   146,   105,   154,
     151,    85,   155,   158,   159,   161,   178,   179,   211,   242,
      98,   180,    99,    75,    76,    77,    78,    79,    80,   186,
     187,   188,   192,   193,   203,   129,     2,     3,     4,     5,
     204,     6,   228,   205,   100,   214,   217,   206,    81,   101,
     224,   229,   102,   103,   104,    82,    83,   230,   238,   249,
      43,   251,    98,    84,    99,    75,    76,    77,    78,    79,
      80,    94,    38,   147,   190,   241,    44,    85,     2,     3,
       4,     5,     0,     6,   218,   219,   100,     0,     0,     0,
      81,   101,   246,     0,   102,   103,   104,    82,    83,     0,
       0,     0,     0,     0,    98,    84,    99,    75,    76,    77,
      78,    79,    80,     0,     0,     0,   234,     0,     0,    85,
       2,     3,     4,     5,     0,     6,     0,     0,   100,     0,
       0,     0,    81,   101,     0,     0,   102,   103,   104,    82,
      83,     0,     0,     0,     0,     0,    98,    84,    99,    75,
      76,    77,    78,    79,    80,     0,     0,     0,   237,     0,
       0,    85,     2,     3,     4,     5,     0,     6,     0,     0,
     100,     0,     0,     0,    81,   101,     0,     0,   102,   103,
     104,    82,    83,     0,     0,     0,     0,     0,    98,    84,
      99,    75,    76,    77,    78,    79,    80,     0,     0,     0,
     245,     0,     0,    85,     2,     3,     4,     5,     0,     6,
       0,     0,   100,     0,     0,     0,    81,   101,     0,     0,
     102,   103,   104,    82,    83,     0,     0,     0,     0,     0,
      98,    84,    99,    75,    76,    77,    78,    79,    80,     0,
       0,     0,   248,     0,     0,    85,     2,     3,     4,     5,
       0,     6,     0,     0,   100,     0,     0,     0,    81,   101,
       0,     0,   102,   103,   104,    82,    83,     0,     0,     0,
       0,     0,    98,    84,    99,    75,    76,    77,    78,    79,
      80,     0,     0,     0,   250,     0,     0,    85,     2,     3,
       4,     5,     0,     6,     0,     0,   100,     0,     0,     0,
      81,   101,     0,     0,   102,   103,   104,    82,    83,     0,
       0,     0,     0,     0,     0,    84,    74,    75,    76,    77,
      78,    79,    80,    36,     0,     0,   254,     0,     0,    85,
      23,    24,    25,    26,    27,    28,    29,     0,     0,     0,
       0,    37,    81,     0,     0,     0,     0,     0,     0,    82,
      83,   125,   126,   127,   128,   129,   130,    84,     0,     0,
     133,   134,   135,   136,   137,   138,   139,     0,     0,   226,
       0,    85,   125,   126,   127,   128,   129,   130,   131,   132,
       0,   133,   134,   135,   136,   137,   138,   139,     0,     0,
     125,   126,   127,   128,   129,   130,   131,   132,   191,   133,
     134,   135,   136,   137,   138,   139,     0,     0,   125,   126,
     127,   128,   129,   130,   131,   132,   195,   133,   134,   135,
     136,   137,   138,   139,     0,     0,     0,     0,     0,     0,
       0,   162,   125,   126,   127,   128,   129,   130,   131,   132,
       0,   133,   134,   135,   136,   137,   138,   139,     0,     0,
       0,     0,   156,   125,   126,   127,   128,   129,   130,   131,
     132,     0,   133,   134,   135,   136,   137,   138,   139,     0,
       0,     0,     0,   194,   125,   126,   127,   128,   129,   130,
     131,   132,     0,   133,   134,   135,   136,   137,   138,   139,
       0,     0,     0,     0,   240,   125,   126,   127,   128,   129,
     130,   131,   132,     0,   133,   134,   135,   136,   137,   138,
     139,     0,     0,     0,     0,   243,   125,   126,   127,   128,
     129,   130,   131,   132,     0,   133,   134,   135,   136,   137,
     138,   139,     0,     0,   183,   125,   126,   127,   128,   129,
     130,   131,   132,     0,   133,   134,   135,   136,   137,   138,
     139,     0,     0,   185,   125,   126,   127,   128,   129,   130,
     131,   132,     0,   133,   134,   135,   136,   137,   138,   139,
       0,     0,   235,   125,   126,   127,   128,   129,   130,   131,
     132,     0,   133,   134,   135,   136,   137,   138,   139,   125,
     126,   127,   128,   129,   130,   131,     0,     0,   133,   134,
     135,   136,   137,   138,   139,   125,   126,   127,   128,   129,
     130,     0,     0,     0,   133,   134,   135,   136,   137,   138,
     125,   126,   127,   128,   129,   130,     0,     0,     0,   133,
     134,     0,     0,   137,   138
};

static const yytype_int16 yycheck[] =
{
      62,    56,    64,   158,     3,     4,     5,     6,     7,     8,
       9,    17,    23,    37,     0,     3,     4,    52,    53,     3,
      82,    83,    84,    85,    10,    55,    57,    57,    63,    60,
      29,    31,    32,    57,    54,     1,     3,    36,    37,   101,
     102,   196,     0,    56,    56,    44,    56,   202,    56,    55,
      61,    17,    18,    19,    20,    56,    22,   119,    24,    58,
      26,    56,   217,   125,   126,   127,   128,   129,   130,   131,
     132,   133,   134,   135,   136,   137,   138,   139,    66,     3,
     235,     3,     3,     3,   239,     3,     3,   149,   150,    10,
      11,    12,    13,    14,    15,    16,     3,   252,    54,     3,
      21,    22,    54,    17,     1,     3,     3,     4,     5,     6,
       7,     8,     9,    36,    37,    38,    39,    40,    41,    61,
      17,    18,    19,    20,    23,    22,    27,   115,    25,    23,
     192,   193,    29,    30,     4,   197,    33,    34,    35,    36,
      37,    23,    17,   205,   206,    61,     3,    44,    38,    39,
      40,    41,   214,    62,     3,     3,    56,     4,    55,     3,
      56,    58,     3,    54,    57,    27,     3,    23,   230,   231,
       1,    56,     3,     4,     5,     6,     7,     8,     9,    51,
      51,     3,    60,    60,     4,    40,    17,    18,    19,    20,
       3,    22,    55,    23,    25,    23,    54,    28,    29,    30,
      54,    60,    33,    34,    35,    36,    37,    57,     4,     4,
      10,    54,     1,    44,     3,     4,     5,     6,     7,     8,
       9,    67,     5,    97,   159,   230,    10,    58,    17,    18,
      19,    20,    -1,    22,   199,   199,    25,    -1,    -1,    -1,
      29,    30,   238,    -1,    33,    34,    35,    36,    37,    -1,
      -1,    -1,    -1,    -1,     1,    44,     3,     4,     5,     6,
       7,     8,     9,    -1,    -1,    -1,    55,    -1,    -1,    58,
      17,    18,    19,    20,    -1,    22,    -1,    -1,    25,    -1,
      -1,    -1,    29,    30,    -1,    -1,    33,    34,    35,    36,
      37,    -1,    -1,    -1,    -1,    -1,     1,    44,     3,     4,
       5,     6,     7,     8,     9,    -1,    -1,    -1,    55,    -1,
      -1,    58,    17,    18,    19,    20,    -1,    22,    -1,    -1,
      25,    -1,    -1,    -1,    29,    30,    -1,    -1,    33,    34,
      35,    36,    37,    -1,    -1,    -1,    -1,    -1,     1,    44,
       3,     4,     5,     6,     7,     8,     9,    -1,    -1,    -1,
      55,    -1,    -1,    58,    17,    18,    19,    20,    -1,    22,
      -1,    -1,    25,    -1,    -1,    -1,    29,    30,    -1,    -1,
      33,    34,    35,    36,    37,    -1,    -1,    -1,    -1,    -1,
       1,    44,     3,     4,     5,     6,     7,     8,     9,    -1,
      -1,    -1,    55,    -1,    -1,    58,    17,    18,    19,    20,
      -1,    22,    -1,    -1,    25,    -1,    -1,    -1,    29,    30,
      -1,    -1,    33,    34,    35,    36,    37,    -1,    -1,    -1,
      -1,    -1,     1,    44,     3,     4,     5,     6,     7,     8,
       9,    -1,    -1,    -1,    55,    -1,    -1,    58,    17,    18,
      19,    20,    -1,    22,    -1,    -1,    25,    -1,    -1,    -1,
      29,    30,    -1,    -1,    33,    34,    35,    36,    37,    -1,
      -1,    -1,    -1,    -1,    -1,    44,     3,     4,     5,     6,
       7,     8,     9,     3,    -1,    -1,    55,    -1,    -1,    58,
      10,    11,    12,    13,    14,    15,    16,    -1,    -1,    -1,
      -1,    21,    29,    -1,    -1,    -1,    -1,    -1,    -1,    36,
      37,    36,    37,    38,    39,    40,    41,    44,    -1,    -1,
      45,    46,    47,    48,    49,    50,    51,    -1,    -1,    56,
      -1,    58,    36,    37,    38,    39,    40,    41,    42,    43,
      -1,    45,    46,    47,    48,    49,    50,    51,    -1,    -1,
      36,    37,    38,    39,    40,    41,    42,    43,    62,    45,
      46,    47,    48,    49,    50,    51,    -1,    -1,    36,    37,
      38,    39,    40,    41,    42,    43,    62,    45,    46,    47,
      48,    49,    50,    51,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    59,    36,    37,    38,    39,    40,    41,    42,    43,
      -1,    45,    46,    47,    48,    49,    50,    51,    -1,    -1,
      -1,    -1,    56,    36,    37,    38,    39,    40,    41,    42,
      43,    -1,    45,    46,    47,    48,    49,    50,    51,    -1,
      -1,    -1,    -1,    56,    36,    37,    38,    39,    40,    41,
      42,    43,    -1,    45,    46,    47,    48,    49,    50,    51,
      -1,    -1,    -1,    -1,    56,    36,    37,    38,    39,    40,
      41,    42,    43,    -1,    45,    46,    47,    48,    49,    50,
      51,    -1,    -1,    -1,    -1,    56,    36,    37,    38,    39,
      40,    41,    42,    43,    -1,    45,    46,    47,    48,    49,
      50,    51,    -1,    -1,    54,    36,    37,    38,    39,    40,
      41,    42,    43,    -1,    45,    46,    47,    48,    49,    50,
      51,    -1,    -1,    54,    36,    37,    38,    39,    40,    41,
      42,    43,    -1,    45,    46,    47,    48,    49,    50,    51,
      -1,    -1,    54,    36,    37,    38,    39,    40,    41,    42,
      43,    -1,    45,    46,    47,    48,    49,    50,    51,    36,
      37,    38,    39,    40,    41,    42,    -1,    -1,    45,    46,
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
      68,    69,    70,    71,    73,    74,    76,    79,    82,    85,
      95,    56,     3,    10,    11,    12,    13,    14,    15,    16,
      21,    22,    83,    84,    84,    84,     3,    21,    83,     3,
      54,     3,     0,    69,    95,    56,    56,    56,    56,    56,
      56,     3,     3,     3,     3,     3,     3,    54,     3,    54,
      96,    86,    23,    72,    23,    61,    17,    77,    78,     3,
      80,    81,    97,    27,     3,     4,     5,     6,     7,     8,
       9,    29,    36,    37,    44,    58,    91,   114,   115,   116,
     114,     4,    84,    55,    78,    23,    55,    57,     1,     3,
      25,    30,    33,    34,    35,    55,    70,    98,    99,   100,
     101,   107,   109,   112,   114,    17,    88,    89,    90,    61,
       3,   114,   114,   114,   114,    36,    37,    38,    39,    40,
      41,    42,    43,    45,    46,    47,    48,    49,    50,    51,
      52,    53,    63,    62,     3,     3,     4,    81,    56,    23,
      61,    56,   114,   114,     3,     3,    56,    84,    54,    57,
     114,    27,    59,   114,   114,   114,   114,   114,   114,   114,
     114,   114,   114,   114,   114,   114,   114,   114,     3,    23,
      56,   114,   114,    54,   102,    54,    51,    51,     3,    97,
      90,    62,    60,    60,    56,    62,   103,    31,    32,   104,
     105,   106,   108,     4,     3,    23,    28,    87,    92,    93,
      94,   114,    75,   114,    23,    97,   114,    54,   105,   106,
      97,    37,    57,   111,    54,   114,    56,   114,    55,    60,
      57,    57,    60,   114,    55,    54,    97,    55,     4,   113,
      56,    94,   114,    56,    97,    55,   111,    97,    55,     4,
      55,    54,   110,    97,    55
};

/* YYR1[RULE-NUM] -- Symbol kind of the left-hand side of rule RULE-NUM.  */
static const yytype_int8 yyr1[] =
{
       0,    66,    67,    67,    68,    68,    69,    69,    69,    70,
      70,    70,    70,    70,    70,    71,    72,    72,    73,    74,
      74,    75,    75,    76,    77,    77,    78,    79,    80,    80,
      81,    81,    82,    82,    83,    83,    83,    83,    83,    83,
      83,    84,    84,    84,    84,    86,    85,    87,    87,    88,
      88,    89,    89,    90,    90,    91,    92,    92,    93,    93,
      94,    96,    95,    97,    97,    98,    98,    98,    98,    98,
      98,    98,    98,    98,    99,   100,   100,   101,   101,   101,
     101,   103,   102,   104,   104,   105,   106,   108,   107,   110,
     109,   111,   111,   113,   112,   114,   114,   114,   114,   114,
     114,   114,   114,   114,   114,   114,   114,   114,   114,   114,
     114,   114,   114,   114,   114,   114,   114,   114,   114,   115,
     115,   115,   116,   116,   116,   116,   116,   116
};

/* YYR2[RULE-NUM] -- Number of symbols on the right-hand side of rule RULE-NUM.  */
static const yytype_int8 yyr2[] =
{
       0,     2,     2,     1,     1,     2,     1,     1,     2,     2,
       2,     2,     2,     2,     2,     4,     0,     2,     5,     6,
      10,     1,     3,     6,     1,     2,     4,     5,     1,     3,
       1,     3,     3,     3,     1,     1,     1,     1,     1,     1,
       1,     1,     2,     2,     1,     0,     9,     3,     2,     0,
       1,     1,     3,     3,     5,     6,     0,     1,     1,     3,
       1,     0,     5,     0,     2,     1,     1,     1,     1,     1,
       1,     1,     2,     2,     2,     4,     7,     3,     4,     4,
       5,     0,     4,     1,     2,     5,     4,     0,     6,     0,
      12,     1,     1,     0,     8,     3,     3,     3,     2,     3,
       3,     3,     3,     3,     3,     3,     3,     3,     3,     3,
       3,     2,     2,     2,     2,     3,     1,     1,     1,     1,
       4,     3,     1,     1,     1,     1,     1,     1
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
#line 229 "AnaliseSintatica/parser_minionese.y"
        {
            fprintf(stderr, "\033[1;36m[PARSER] Programa com funções + main\033[0m\n");
        }
#line 1579 "AnaliseSintatica/parser_minionese.tab.c"
    break;

  case 3: /* programa: main_decl  */
#line 233 "AnaliseSintatica/parser_minionese.y"
        {
            fprintf(stderr, "\033[1;36m[PARSER] Programa contendo apenas main\033[0m\n");
        }
#line 1587 "AnaliseSintatica/parser_minionese.tab.c"
    break;

  case 8: /* top_item: error TOK_STMT_END  */
#line 247 "AnaliseSintatica/parser_minionese.y"
    {
        yyerrok;
        yyclearin;
    }
#line 1596 "AnaliseSintatica/parser_minionese.tab.c"
    break;

  case 15: /* var_decl: TOK_KW_DECL type TOK_ID var_init_opt  */
#line 269 "AnaliseSintatica/parser_minionese.y"
        {
            /* Declara a variável na tabela de símbolos sem valor inicial */
            if (tabela_declarar(escopo_atual, (yyvsp[-1].str), (yyvsp[-2].cat), yylineno) == 0) {
                fprintf(stderr, "\033[1;32m Variável declarada: %s (%s)\033[0m\n",
                        (yyvsp[-1].str), enum_para_tipo((yyvsp[-2].cat)));
            } else {
                registrar_erro(yylineno, "variável '%s' já declarada neste escopo", (yyvsp[-1].str));
            }
        }
#line 1610 "AnaliseSintatica/parser_minionese.tab.c"
    break;

  case 18: /* const_decl: TOK_KW_CONST type TOK_ID TOK_KW_ASSIGN expr  */
#line 288 "AnaliseSintatica/parser_minionese.y"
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
#line 1626 "AnaliseSintatica/parser_minionese.tab.c"
    break;

  case 19: /* array_decl: TOK_KW_ARRAY type TOK_ID TOK_BRACKET_OPEN TOK_LIT_INT TOK_BRACKET_CLOSE  */
#line 304 "AnaliseSintatica/parser_minionese.y"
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
#line 1643 "AnaliseSintatica/parser_minionese.tab.c"
    break;

  case 20: /* array_decl: TOK_KW_ARRAY type TOK_ID TOK_BRACKET_OPEN TOK_LIT_INT TOK_BRACKET_CLOSE TOK_KW_ASSIGN TOK_PIPE elem_list TOK_PIPE  */
#line 318 "AnaliseSintatica/parser_minionese.y"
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
#line 1659 "AnaliseSintatica/parser_minionese.tab.c"
    break;

  case 23: /* struct_decl: TOK_KW_TYPEDEF TOK_KW_STRUCT TOK_BLOCK_OPEN struct_fields TOK_BLOCK_CLOSE TOK_ID  */
#line 339 "AnaliseSintatica/parser_minionese.y"
        {
            /* Registra o struct na tabela de símbolos do escopo atual */
            if (tabela_declarar(escopo_atual, (yyvsp[0].str), TIPO_GELATO, yylineno) == 0) {
                fprintf(stderr, "\033[1;34m Struct definida: %s\033[0m\n", (yyvsp[0].str));
            } else {
                registrar_erro(yylineno, "struct '%s' já declarada", (yyvsp[0].str));
            }
        }
#line 1672 "AnaliseSintatica/parser_minionese.tab.c"
    break;

  case 26: /* struct_field: TOK_KW_DECL type TOK_ID TOK_STMT_END  */
#line 359 "AnaliseSintatica/parser_minionese.y"
        {
            fprintf(stderr, "\033[1;34m   Campo de struct: %s (%s)\033[0m\n",
                    (yyvsp[-1].str), enum_para_tipo((yyvsp[-2].cat)));
        }
#line 1681 "AnaliseSintatica/parser_minionese.tab.c"
    break;

  case 27: /* enum_decl: TOK_KW_ENUM TOK_ID TOK_BLOCK_OPEN enum_fields TOK_BLOCK_CLOSE  */
#line 368 "AnaliseSintatica/parser_minionese.y"
        {
            if (tabela_declarar(escopo_atual, (yyvsp[-3].str), TIPO_ENUM, yylineno) == 0) {
                fprintf(stderr, "\033[1;33m Enum definido: %s\033[0m\n", (yyvsp[-3].str));
            } else {
                registrar_erro(yylineno, "enum '%s' já declarado", (yyvsp[-3].str));
            }
        }
#line 1693 "AnaliseSintatica/parser_minionese.tab.c"
    break;

  case 30: /* enum_field: TOK_ID  */
#line 384 "AnaliseSintatica/parser_minionese.y"
        {
            /* Valor automático (índice 0, 1, 2… — simplificado) */
            fprintf(stderr, "\033[1;33m   Campo enum: %s (valor automático)\033[0m\n", (yyvsp[0].str));
        }
#line 1702 "AnaliseSintatica/parser_minionese.tab.c"
    break;

  case 31: /* enum_field: TOK_ID TOK_KW_ASSIGN TOK_LIT_INT  */
#line 389 "AnaliseSintatica/parser_minionese.y"
        {
            int val = atoi((yyvsp[0].str));
            fprintf(stderr, "\033[1;33m  Campo enum: %s = %d\033[0m\n", (yyvsp[-2].str), val);
            /* tabela_adicionar_valor_enum é chamado em enum_decl com o nome do enum;
               aqui guardamos numa lista temporária se necessário. */
        }
#line 1713 "AnaliseSintatica/parser_minionese.tab.c"
    break;

  case 32: /* typedef_decl: TOK_KW_TYPEDEF primitive_type TOK_ID  */
#line 400 "AnaliseSintatica/parser_minionese.y"
        {
            if (tabela_declarar_typedef(escopo_atual, (yyvsp[0].str), (yyvsp[-1].cat), NULL, yylineno) == 0) {
                fprintf(stderr, "\033[0;37m Typedef: %s -> %s\033[0m\n",
                        (yyvsp[0].str), enum_para_tipo((yyvsp[-1].cat)));
            } else {
                registrar_erro(yylineno, "typedef '%s' já declarado", (yyvsp[0].str));
            }
        }
#line 1726 "AnaliseSintatica/parser_minionese.tab.c"
    break;

  case 33: /* typedef_decl: TOK_KW_TYPEDEF TOK_ID TOK_ID  */
#line 409 "AnaliseSintatica/parser_minionese.y"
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
#line 1743 "AnaliseSintatica/parser_minionese.tab.c"
    break;

  case 34: /* primitive_type: TOK_TYPE_INT  */
#line 425 "AnaliseSintatica/parser_minionese.y"
                      { (yyval.cat) = TIPO_STUART;    }
#line 1749 "AnaliseSintatica/parser_minionese.tab.c"
    break;

  case 35: /* primitive_type: TOK_TYPE_LONG  */
#line 426 "AnaliseSintatica/parser_minionese.y"
                      { (yyval.cat) = TIPO_KEVIN;     }
#line 1755 "AnaliseSintatica/parser_minionese.tab.c"
    break;

  case 36: /* primitive_type: TOK_TYPE_SHORT  */
#line 427 "AnaliseSintatica/parser_minionese.y"
                      { (yyval.cat) = TIPO_BOB;       }
#line 1761 "AnaliseSintatica/parser_minionese.tab.c"
    break;

  case 37: /* primitive_type: TOK_TYPE_FLOAT  */
#line 428 "AnaliseSintatica/parser_minionese.y"
                      { (yyval.cat) = TIPO_WII;       }
#line 1767 "AnaliseSintatica/parser_minionese.tab.c"
    break;

  case 38: /* primitive_type: TOK_TYPE_DOUBLE  */
#line 429 "AnaliseSintatica/parser_minionese.y"
                      { (yyval.cat) = TIPO_WIIII;     }
#line 1773 "AnaliseSintatica/parser_minionese.tab.c"
    break;

  case 39: /* primitive_type: TOK_TYPE_BOOL  */
#line 430 "AnaliseSintatica/parser_minionese.y"
                      { (yyval.cat) = TIPO_MOODI;     }
#line 1779 "AnaliseSintatica/parser_minionese.tab.c"
    break;

  case 40: /* primitive_type: TOK_TYPE_STRING  */
#line 431 "AnaliseSintatica/parser_minionese.y"
                      { (yyval.cat) = TIPO_BLABLABLA; }
#line 1785 "AnaliseSintatica/parser_minionese.tab.c"
    break;

  case 41: /* type: primitive_type  */
#line 436 "AnaliseSintatica/parser_minionese.y"
                           { (yyval.cat) = (yyvsp[0].cat); }
#line 1791 "AnaliseSintatica/parser_minionese.tab.c"
    break;

  case 42: /* type: TOK_KW_STRUCT TOK_ID  */
#line 437 "AnaliseSintatica/parser_minionese.y"
                           { (yyval.cat) = TIPO_GELATO; }
#line 1797 "AnaliseSintatica/parser_minionese.tab.c"
    break;

  case 43: /* type: TOK_KW_ENUM TOK_ID  */
#line 438 "AnaliseSintatica/parser_minionese.y"
                           { (yyval.cat) = TIPO_ENUM;   }
#line 1803 "AnaliseSintatica/parser_minionese.tab.c"
    break;

  case 44: /* type: TOK_ID  */
#line 440 "AnaliseSintatica/parser_minionese.y"
        {
            /* Resolve typedef ou struct por nome */
            (yyval.cat) = tabela_resolver_tipo(escopo_atual, TIPO_INVALIDO, (yyvsp[0].str));
            if ((yyval.cat) == TIPO_INVALIDO) {
                registrar_erro(yylineno, "tipo '%s' não reconhecido", (yyvsp[0].str));
            }
        }
#line 1815 "AnaliseSintatica/parser_minionese.tab.c"
    break;

  case 45: /* $@1: %empty  */
#line 454 "AnaliseSintatica/parser_minionese.y"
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
#line 1830 "AnaliseSintatica/parser_minionese.tab.c"
    break;

  case 46: /* func_decl: TOK_KW_FUNC_DECL TOK_ID $@1 TOK_KW_PARAM params TOK_BLOCK_OPEN stmts return_opt TOK_BLOCK_CLOSE  */
#line 466 "AnaliseSintatica/parser_minionese.y"
        {
            fprintf(stderr,
                "\033[1;36m Função '%s' processada\033[0m\n",
                func_corrente ? func_corrente : "?");
            finalizar_escopo();
            func_corrente = NULL;
        }
#line 1842 "AnaliseSintatica/parser_minionese.tab.c"
    break;

  case 53: /* param: TOK_KW_DECL type TOK_ID  */
#line 491 "AnaliseSintatica/parser_minionese.y"
    {
        if (tabela_declarar(escopo_atual, (yyvsp[0].str), (yyvsp[-1].cat), yylineno) == 0) {
            fprintf(stderr, "\033[1;32m Variável declarada: %s (%s)\033[0m\n",
                    (yyvsp[0].str), enum_para_tipo((yyvsp[-1].cat)));
        } else {
            registrar_erro(yylineno, "variável '%s' já declarada neste escopo", (yyvsp[0].str));
        }
    }
#line 1855 "AnaliseSintatica/parser_minionese.tab.c"
    break;

  case 54: /* param: TOK_KW_DECL type TOK_ID TOK_KW_ASSIGN expr  */
#line 500 "AnaliseSintatica/parser_minionese.y"
    {
        if (tabela_declarar(escopo_atual, (yyvsp[-2].str), (yyvsp[-3].cat), yylineno) == 0) {
            fprintf(stderr, "\033[1;32m Variável declarada: %s (%s)\033[0m\n",
                    (yyvsp[-2].str), enum_para_tipo((yyvsp[-3].cat)));
        } else {
            registrar_erro(yylineno, "variável '%s' já declarada neste escopo", (yyvsp[-2].str));
        }
    }
#line 1868 "AnaliseSintatica/parser_minionese.tab.c"
    break;

  case 55: /* func_call_expr: TOK_KW_CALL TOK_ID TOK_KW_PARAM TOK_PIPE args TOK_PIPE  */
#line 513 "AnaliseSintatica/parser_minionese.y"
        {
            Simbolo *f = tabela_buscar_hierarquica(escopo_atual, (yyvsp[-4].str));
            if (!f) {
                registrar_erro(yylineno, "função '%s' não declarada", (yyvsp[-4].str));
            } else {
                fprintf(stderr, "\033[0;37m Chamada de função em expressão: %s()\033[0m\n", (yyvsp[-4].str));
            }
        }
#line 1881 "AnaliseSintatica/parser_minionese.tab.c"
    break;

  case 61: /* $@2: %empty  */
#line 543 "AnaliseSintatica/parser_minionese.y"
        {
            /* Abre escopo do main */
            criar_novo_escopo();
        }
#line 1890 "AnaliseSintatica/parser_minionese.tab.c"
    break;

  case 62: /* main_decl: TOK_KW_MAIN TOK_BLOCK_OPEN $@2 stmts TOK_BLOCK_CLOSE  */
#line 548 "AnaliseSintatica/parser_minionese.y"
        {
            fprintf(stderr, "\033[1;32m Bloco main encerrado\033[0m\n");
            finalizar_escopo();
        }
#line 1899 "AnaliseSintatica/parser_minionese.tab.c"
    break;

  case 64: /* stmts: stmts stmt  */
#line 561 "AnaliseSintatica/parser_minionese.y"
        { record_stmt(); }
#line 1905 "AnaliseSintatica/parser_minionese.tab.c"
    break;

  case 73: /* stmt: error TOK_STMT_END  */
#line 574 "AnaliseSintatica/parser_minionese.y"
        {
            yyerrok;          
            yyclearin;        
        }
#line 1914 "AnaliseSintatica/parser_minionese.tab.c"
    break;

  case 74: /* break_stmt: TOK_KW_BREAK TOK_STMT_END  */
#line 583 "AnaliseSintatica/parser_minionese.y"
        {
            if (loop_depth == 0) {
                registrar_aviso(yylineno, "break fora de loop");
            } else {
                fprintf(stderr, "\033[0;33m break (stopa)\033[0m\n");
            }
        }
#line 1926 "AnaliseSintatica/parser_minionese.tab.c"
    break;

  case 75: /* assign_stmt: TOK_ID TOK_KW_ASSIGN expr TOK_STMT_END  */
#line 597 "AnaliseSintatica/parser_minionese.y"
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
#line 1944 "AnaliseSintatica/parser_minionese.tab.c"
    break;

  case 76: /* assign_stmt: TOK_ID TOK_BRACKET_OPEN expr TOK_BRACKET_CLOSE TOK_KW_ASSIGN expr TOK_STMT_END  */
#line 611 "AnaliseSintatica/parser_minionese.y"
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
#line 1960 "AnaliseSintatica/parser_minionese.tab.c"
    break;

  case 77: /* if_stmt: TOK_KW_IF expr if_body  */
#line 627 "AnaliseSintatica/parser_minionese.y"
        {
            fprintf(stderr, "\033[0;36m if simples processado\033[0m\n");
        }
#line 1968 "AnaliseSintatica/parser_minionese.tab.c"
    break;

  case 78: /* if_stmt: TOK_KW_IF expr if_body elif_list  */
#line 631 "AnaliseSintatica/parser_minionese.y"
        {
            fprintf(stderr, "\033[0;36m if com elif(s) processado\033[0m\n");
        }
#line 1976 "AnaliseSintatica/parser_minionese.tab.c"
    break;

  case 79: /* if_stmt: TOK_KW_IF expr if_body else_block  */
#line 635 "AnaliseSintatica/parser_minionese.y"
        {
            fprintf(stderr, "\033[0;36m if com else processado\033[0m\n");
        }
#line 1984 "AnaliseSintatica/parser_minionese.tab.c"
    break;

  case 80: /* if_stmt: TOK_KW_IF expr if_body elif_list else_block  */
#line 639 "AnaliseSintatica/parser_minionese.y"
        {
            fprintf(stderr, "\033[0;36m if com elif(s) e else processado\033[0m\n");
        }
#line 1992 "AnaliseSintatica/parser_minionese.tab.c"
    break;

  case 81: /* $@3: %empty  */
#line 647 "AnaliseSintatica/parser_minionese.y"
        { push_stmt_block(); }
#line 1998 "AnaliseSintatica/parser_minionese.tab.c"
    break;

  case 82: /* if_body: TOK_BLOCK_OPEN $@3 stmts TOK_BLOCK_CLOSE  */
#line 649 "AnaliseSintatica/parser_minionese.y"
        {
            int stmts = pop_stmt_block();
            if (stmts == 0) {
                registrar_aviso(yylineno, "if com corpo vazio");
            }
            /* escopo aberto/fechado pelos tokens :) e :( via criar_novo_escopo
               nas ações de stmts */
        }
#line 2011 "AnaliseSintatica/parser_minionese.tab.c"
    break;

  case 87: /* $@4: %empty  */
#line 675 "AnaliseSintatica/parser_minionese.y"
        { criar_novo_escopo(); push_stmt_block(); loop_depth++; }
#line 2017 "AnaliseSintatica/parser_minionese.tab.c"
    break;

  case 88: /* while_stmt: TOK_KW_WHILE expr TOK_BLOCK_OPEN $@4 stmts TOK_BLOCK_CLOSE  */
#line 677 "AnaliseSintatica/parser_minionese.y"
        {
            int stmts = pop_stmt_block();
            finalizar_escopo();
            if (stmts == 0) {
                registrar_aviso(yylineno, "while com corpo vazio");
            }
            loop_depth--;
            fprintf(stderr, "\033[1;30m while processado\033[0m\n");
        }
#line 2031 "AnaliseSintatica/parser_minionese.tab.c"
    break;

  case 89: /* $@5: %empty  */
#line 694 "AnaliseSintatica/parser_minionese.y"
        {
            int inicio = atoi((yyvsp[-5].str));
            int fim = atoi((yyvsp[-3].str));
            int passo = atoi((yyvsp[-1].str));
            if (passo == 0) {
                registrar_aviso(yylineno, "for com passo 0");
            } else if (inicio == fim) {
                registrar_aviso(yylineno, "for com início igual ao fim");
            }
            criar_novo_escopo();
            push_stmt_block();
            loop_depth++;
            /* Declara a variável de iteração no escopo do for */
            if (tabela_declarar(escopo_atual, (yyvsp[-7].str), TIPO_STUART, yylineno) == 0) {
                tabela_atribuir(escopo_atual, (yyvsp[-7].str), &inicio);
            }
        }
#line 2053 "AnaliseSintatica/parser_minionese.tab.c"
    break;

  case 90: /* for_stmt: TOK_KW_FOR TOK_ID TOK_OP_IN TOK_LIT_INT range_sep TOK_LIT_INT range_sep TOK_LIT_INT TOK_BLOCK_OPEN $@5 stmts TOK_BLOCK_CLOSE  */
#line 712 "AnaliseSintatica/parser_minionese.y"
        {
            int stmts = pop_stmt_block();
            if (stmts == 0) {
                registrar_aviso(yylineno, "for com corpo vazio");
            }
            fprintf(stderr, "\033[1;30m for: %s em %s..%s (step %s)\033[0m\n",
                    (yyvsp[-10].str), (yyvsp[-8].str), (yyvsp[-6].str), (yyvsp[-4].str));
            finalizar_escopo();
            loop_depth--;
        }
#line 2068 "AnaliseSintatica/parser_minionese.tab.c"
    break;

  case 93: /* $@6: %empty  */
#line 734 "AnaliseSintatica/parser_minionese.y"
        {
            /* Verifica se o iterável (ID) existe e é vetor */
            Simbolo *iter = tabela_buscar_hierarquica(escopo_atual, (yyvsp[-1].str));
            if (!iter) {
                registrar_erro(yylineno, "'%s' não declarado para foreach", (yyvsp[-1].str));
            } else if (iter->categoria != TIPO_TROPA) {
                registrar_aviso(yylineno, "'%s' não é vetor em foreach", (yyvsp[-1].str));
            }
            criar_novo_escopo();
            push_stmt_block();
            loop_depth++;
            /* Declara a variável de elemento no escopo do foreach */
            CategoriaSimbolo tipo_elem = (iter && iter->categoria == TIPO_TROPA)
                                         ? iter->dados.tropa.tipo_elemento
                                         : TIPO_INVALIDO;
            if (tipo_elem != TIPO_INVALIDO)
                tabela_declarar(escopo_atual, (yyvsp[-3].str), tipo_elem, yylineno);
        }
#line 2091 "AnaliseSintatica/parser_minionese.tab.c"
    break;

  case 94: /* foreach_stmt: TOK_KW_FOREACH TOK_ID TOK_OP_IN TOK_ID TOK_BLOCK_OPEN $@6 stmts TOK_BLOCK_CLOSE  */
#line 753 "AnaliseSintatica/parser_minionese.y"
        {
            int stmts = pop_stmt_block();
            if (stmts == 0) {
                registrar_aviso(yylineno, "foreach com corpo vazio");
            }
            fprintf(stderr, "\033[1;30m foreach: %s em %s\033[0m\n", (yyvsp[-6].str), (yyvsp[-4].str));
            finalizar_escopo();
            loop_depth--;
        }
#line 2105 "AnaliseSintatica/parser_minionese.tab.c"
    break;

  case 95: /* expr: expr TOK_OP_OR expr  */
#line 769 "AnaliseSintatica/parser_minionese.y"
                              { /* OR  */ }
#line 2111 "AnaliseSintatica/parser_minionese.tab.c"
    break;

  case 96: /* expr: expr TOK_OP_AND expr  */
#line 770 "AnaliseSintatica/parser_minionese.y"
                              { /* AND */ }
#line 2117 "AnaliseSintatica/parser_minionese.tab.c"
    break;

  case 97: /* expr: expr TOK_OP_IN expr  */
#line 771 "AnaliseSintatica/parser_minionese.y"
                              { /* IN  */ }
#line 2123 "AnaliseSintatica/parser_minionese.tab.c"
    break;

  case 98: /* expr: TOK_OP_NOT expr  */
#line 772 "AnaliseSintatica/parser_minionese.y"
                              { /* NOT */ }
#line 2129 "AnaliseSintatica/parser_minionese.tab.c"
    break;

  case 99: /* expr: expr TOK_OP_EQ expr  */
#line 773 "AnaliseSintatica/parser_minionese.y"
                              { /* EQ  */ }
#line 2135 "AnaliseSintatica/parser_minionese.tab.c"
    break;

  case 100: /* expr: expr TOK_OP_NEQ expr  */
#line 774 "AnaliseSintatica/parser_minionese.y"
                              { /* NEQ */ }
#line 2141 "AnaliseSintatica/parser_minionese.tab.c"
    break;

  case 101: /* expr: expr TOK_OP_GT expr  */
#line 775 "AnaliseSintatica/parser_minionese.y"
                              { /* GT  */ }
#line 2147 "AnaliseSintatica/parser_minionese.tab.c"
    break;

  case 102: /* expr: expr TOK_OP_LT expr  */
#line 776 "AnaliseSintatica/parser_minionese.y"
                              { /* LT  */ }
#line 2153 "AnaliseSintatica/parser_minionese.tab.c"
    break;

  case 103: /* expr: expr TOK_OP_GTE expr  */
#line 777 "AnaliseSintatica/parser_minionese.y"
                              { /* GTE */ }
#line 2159 "AnaliseSintatica/parser_minionese.tab.c"
    break;

  case 104: /* expr: expr TOK_OP_LTE expr  */
#line 778 "AnaliseSintatica/parser_minionese.y"
                              { /* LTE */ }
#line 2165 "AnaliseSintatica/parser_minionese.tab.c"
    break;

  case 105: /* expr: expr TOK_OP_ADD expr  */
#line 779 "AnaliseSintatica/parser_minionese.y"
                              { /* ADD */ }
#line 2171 "AnaliseSintatica/parser_minionese.tab.c"
    break;

  case 106: /* expr: expr TOK_OP_SUB expr  */
#line 780 "AnaliseSintatica/parser_minionese.y"
                              { /* SUB */ }
#line 2177 "AnaliseSintatica/parser_minionese.tab.c"
    break;

  case 107: /* expr: expr TOK_OP_MUL expr  */
#line 781 "AnaliseSintatica/parser_minionese.y"
                              { /* MUL */ }
#line 2183 "AnaliseSintatica/parser_minionese.tab.c"
    break;

  case 108: /* expr: expr TOK_OP_DIV expr  */
#line 782 "AnaliseSintatica/parser_minionese.y"
                              { /* DIV */ }
#line 2189 "AnaliseSintatica/parser_minionese.tab.c"
    break;

  case 109: /* expr: expr TOK_OP_MOD expr  */
#line 783 "AnaliseSintatica/parser_minionese.y"
                              { /* MOD */ }
#line 2195 "AnaliseSintatica/parser_minionese.tab.c"
    break;

  case 110: /* expr: expr TOK_OP_POW expr  */
#line 784 "AnaliseSintatica/parser_minionese.y"
                              { /* POW */ }
#line 2201 "AnaliseSintatica/parser_minionese.tab.c"
    break;

  case 111: /* expr: TOK_OP_SUB expr  */
#line 785 "AnaliseSintatica/parser_minionese.y"
                                   { /* unário - */ }
#line 2207 "AnaliseSintatica/parser_minionese.tab.c"
    break;

  case 112: /* expr: TOK_OP_ADD expr  */
#line 786 "AnaliseSintatica/parser_minionese.y"
                                   { /* unário + */ }
#line 2213 "AnaliseSintatica/parser_minionese.tab.c"
    break;

  case 113: /* expr: variable TOK_OP_INC  */
#line 787 "AnaliseSintatica/parser_minionese.y"
                              { /* INC */ }
#line 2219 "AnaliseSintatica/parser_minionese.tab.c"
    break;

  case 114: /* expr: variable TOK_OP_DEC  */
#line 788 "AnaliseSintatica/parser_minionese.y"
                              { /* DEC */ }
#line 2225 "AnaliseSintatica/parser_minionese.tab.c"
    break;

  case 119: /* variable: TOK_ID  */
#line 798 "AnaliseSintatica/parser_minionese.y"
        {
            /* Verifica se a variável foi declarada */
            Simbolo *v = tabela_buscar_hierarquica(escopo_atual, (yyvsp[0].str));
            if (!v) {
                registrar_erro(yylineno, "variável '%s' usada sem declaração", (yyvsp[0].str));
            } else {
                v->usado = 1; /* marca como usada */
            }
        }
#line 2239 "AnaliseSintatica/parser_minionese.tab.c"
    break;

  case 120: /* variable: TOK_ID TOK_BRACKET_OPEN expr TOK_BRACKET_CLOSE  */
#line 808 "AnaliseSintatica/parser_minionese.y"
        {
            Simbolo *v = tabela_buscar_hierarquica(escopo_atual, (yyvsp[-3].str));
            if (!v) {
                registrar_erro(yylineno, "vetor '%s' não declarado", (yyvsp[-3].str));
            } else if (v->categoria != TIPO_TROPA) {
                registrar_erro(yylineno, "'%s' não é vetor", (yyvsp[-3].str));
            } else {
                v->usado = 1; /* marca como usada */
            }
        }
#line 2254 "AnaliseSintatica/parser_minionese.tab.c"
    break;

  case 121: /* variable: variable TOK_DOT TOK_ID  */
#line 819 "AnaliseSintatica/parser_minionese.y"
        {
            /* Acesso a campo de struct — validação simplificada */
            fprintf(stderr, "\033[0;33m Acesso a campo de struct: .%s\033[0m\n", (yyvsp[0].str));
        }
#line 2263 "AnaliseSintatica/parser_minionese.tab.c"
    break;

  case 122: /* literal: TOK_LIT_INT  */
#line 826 "AnaliseSintatica/parser_minionese.y"
                     { /* int literal  */ }
#line 2269 "AnaliseSintatica/parser_minionese.tab.c"
    break;

  case 123: /* literal: TOK_LIT_FLOAT  */
#line 827 "AnaliseSintatica/parser_minionese.y"
                     { /* float literal */ }
#line 2275 "AnaliseSintatica/parser_minionese.tab.c"
    break;

  case 124: /* literal: TOK_LIT_STRING  */
#line 828 "AnaliseSintatica/parser_minionese.y"
                     { /* string literal */ }
#line 2281 "AnaliseSintatica/parser_minionese.tab.c"
    break;

  case 125: /* literal: TOK_LIT_TRUE  */
#line 829 "AnaliseSintatica/parser_minionese.y"
                     { /* bananana */ }
#line 2287 "AnaliseSintatica/parser_minionese.tab.c"
    break;

  case 126: /* literal: TOK_LIT_FALSE  */
#line 830 "AnaliseSintatica/parser_minionese.y"
                     { /* bananonina */ }
#line 2293 "AnaliseSintatica/parser_minionese.tab.c"
    break;

  case 127: /* literal: TOK_LIT_NULL  */
#line 831 "AnaliseSintatica/parser_minionese.y"
                     { /* noo */ }
#line 2299 "AnaliseSintatica/parser_minionese.tab.c"
    break;


#line 2303 "AnaliseSintatica/parser_minionese.tab.c"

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

#line 834 "AnaliseSintatica/parser_minionese.y"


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
