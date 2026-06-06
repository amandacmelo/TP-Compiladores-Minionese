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
#include "cores.h"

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
    fprintf(stderr, "\033[1;31m[ERRO SINTÁTICO] Linha %d: %s", yylineno, msg);

    /* Mostra o token que causou o problema */
    if (yytext && yytext[0] != '\0')
        fprintf(stderr, " (encontrado: '%s')", yytext);

    fprintf(stderr, "\033[0m\n");

    if (num_erros < MAX_ERROS) {
        lista_erros[num_erros].linha = yylineno;
        snprintf(lista_erros[num_erros].msg, 256,
            "syntax error perto de '%s'",
            (yytext && yytext[0]) ? yytext : "?");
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


#line 135 "parser_minionese.tab.c"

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
  YYSYMBOL_var_init_opt = 74,              /* var_init_opt  */
  YYSYMBOL_const_decl = 75,                /* const_decl  */
  YYSYMBOL_array_decl = 76,                /* array_decl  */
  YYSYMBOL_elem_list = 77,                 /* elem_list  */
  YYSYMBOL_struct_decl = 78,               /* struct_decl  */
  YYSYMBOL_struct_fields = 79,             /* struct_fields  */
  YYSYMBOL_struct_field = 80,              /* struct_field  */
  YYSYMBOL_enum_decl = 81,                 /* enum_decl  */
  YYSYMBOL_enum_fields = 82,               /* enum_fields  */
  YYSYMBOL_enum_field = 83,                /* enum_field  */
  YYSYMBOL_typedef_decl = 84,              /* typedef_decl  */
  YYSYMBOL_primitive_type = 85,            /* primitive_type  */
  YYSYMBOL_type = 86,                      /* type  */
  YYSYMBOL_func_decl = 87,                 /* func_decl  */
  YYSYMBOL_88_1 = 88,                      /* $@1  */
  YYSYMBOL_return_opt = 89,                /* return_opt  */
  YYSYMBOL_params = 90,                    /* params  */
  YYSYMBOL_param_list = 91,                /* param_list  */
  YYSYMBOL_param = 92,                     /* param  */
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
#define YYFINAL  42
/* YYLAST -- Last index in YYTABLE.  */
#define YYLAST   818

/* YYNTOKENS -- Number of terminals.  */
#define YYNTOKENS  68
/* YYNNTS -- Number of nonterminals.  */
#define YYNNTS  52
/* YYNRULES -- Number of rules.  */
#define YYNRULES  130
/* YYNSTATES -- Number of states.  */
#define YYNSTATES  264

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
       0,   184,   184,   188,   195,   196,   200,   201,   202,   214,
     215,   216,   217,   218,   219,   224,   237,   238,   243,   259,
     272,   288,   289,   294,   306,   307,   314,   323,   334,   335,
     339,   344,   355,   364,   381,   382,   383,   384,   385,   386,
     387,   392,   393,   394,   395,   410,   409,   432,   433,   436,
     437,   441,   442,   446,   455,   468,   480,   481,   485,   486,
     490,   499,   498,   515,   516,   520,   521,   522,   523,   524,
     525,   526,   527,   528,   529,   538,   546,   554,   568,   584,
     588,   592,   596,   604,   612,   613,   617,   621,   627,   626,
     641,   638,   660,   661,   667,   666,   696,   697,   698,   699,
     700,   701,   702,   703,   704,   705,   706,   707,   708,   709,
     710,   711,   712,   713,   714,   715,   716,   717,   718,   719,
     720,   725,   733,   741,   750,   758,   759,   760,   761,   762,
     763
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
  "top_item", "decl_stmt", "var_decl", "var_init_opt", "const_decl",
  "array_decl", "elem_list", "struct_decl", "struct_fields",
  "struct_field", "enum_decl", "enum_fields", "enum_field", "typedef_decl",
  "primitive_type", "type", "func_decl", "$@1", "return_opt", "params",
  "param_list", "param", "func_call_expr", "args", "arg_list", "arg",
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

#define YYPACT_NINF (-145)

#define yypact_value_is_default(Yyn) \
  ((Yyn) == YYPACT_NINF)

#define YYTABLE_NINF (-1)

#define yytable_value_is_error(Yyn) \
  0

/* YYPACT[STATE-NUM] -- Index in YYTABLE of the portion describing
   STATE-NUM.  */
static const yytype_int16 yypact[] =
{
      37,   -57,   119,   119,   119,   144,    22,   -21,    34,    46,
      37,  -145,  -145,    -9,    -8,    -7,     6,    26,    38,  -145,
    -145,  -145,  -145,  -145,  -145,  -145,  -145,  -145,  -145,  -145,
      55,    92,  -145,    94,    95,    96,    98,    47,    99,    49,
    -145,  -145,  -145,  -145,  -145,  -145,  -145,  -145,  -145,  -145,
    -145,  -145,  -145,    83,    85,    48,  -145,    93,  -145,   106,
    -145,    86,    82,  -145,    82,   108,   119,    -5,  -145,    91,
     -40,  -145,   163,   101,    53,  -145,  -145,  -145,  -145,  -145,
    -145,    63,   121,    82,    82,    82,    82,  -145,   719,  -145,
     -39,  -145,   719,    61,   123,   124,  -145,   132,  -145,   106,
      79,   -10,    88,    87,    82,    82,   140,   143,  -145,  -145,
    -145,  -145,  -145,  -145,  -145,  -145,  -145,  -145,   578,   119,
     107,    90,  -145,    82,    89,   122,  -145,  -145,   751,   530,
      82,    82,    82,    82,    82,    82,    82,    82,    82,    82,
      82,    82,    82,    82,    82,  -145,  -145,   159,   150,   116,
    -145,  -145,  -145,  -145,    82,    82,    82,  -145,   662,   681,
     131,   133,  -145,   172,  -145,   101,   494,  -145,   114,  -145,
     -11,   -11,   135,   135,   135,   135,   473,   735,   223,   223,
     766,   766,   223,   223,   751,  -145,   127,  -145,   599,   512,
     554,  -145,    11,  -145,   187,   189,   170,   207,  -145,  -145,
      82,    82,  -145,   173,   139,   251,    82,   147,    11,  -145,
    -145,  -145,   -25,   148,    82,     2,   149,   145,   146,  -145,
     719,   -23,   719,    82,  -145,  -145,   700,  -145,  -145,  -145,
     295,  -145,  -145,   213,  -145,   719,  -145,   620,  -145,  -145,
      82,    82,  -145,   641,  -145,   339,  -145,   -25,  -145,  -145,
    -145,   719,  -145,   383,  -145,   214,   427,  -145,   165,  -145,
    -145,  -145,   471,  -145
};

/* YYDEFACT[STATE-NUM] -- Default reduction number in state STATE-NUM.
   Performed when YYTABLE does not specify something else to do.  Zero
   means the default is an error.  */
static const yytype_uint8 yydefact[] =
{
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     4,     6,     0,     0,     0,     0,     0,     0,     7,
       3,     8,    44,    34,    35,    36,    37,    38,    39,    40,
       0,     0,    41,     0,     0,     0,     0,     0,     0,     0,
      61,    45,     1,     5,     2,     9,    10,    11,    12,    13,
      14,    42,    43,    16,     0,     0,    33,     0,    32,     0,
      63,     0,     0,    15,     0,     0,     0,     0,    24,    30,
       0,    28,     0,    49,   122,   125,   126,   127,   128,   129,
     130,     0,     0,     0,     0,     0,     0,   120,    17,   119,
     118,   117,    18,     0,     0,     0,    25,     0,    27,     0,
       0,   122,     0,     0,     0,     0,     0,     0,    62,    65,
      64,    68,    67,    66,    69,    70,    71,    72,     0,     0,
       0,    50,    51,     0,     0,     0,   113,   112,    99,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,   114,   115,     0,    19,     0,
      23,    31,    29,    74,     0,     0,     0,    75,     0,     0,
       0,     0,    73,     0,    63,     0,     0,   121,     0,   116,
     106,   107,   108,   109,   111,   110,    97,    96,   102,   103,
     100,   101,   104,   105,    98,   124,     0,    26,     0,     0,
       0,    63,    79,    88,     0,     0,    53,     0,    52,   123,
      56,     0,    77,   123,     0,     0,     0,     0,    80,    84,
      81,    63,     0,     0,     0,     0,     0,     0,    57,    58,
      60,     0,    21,     0,    76,    83,     0,    63,    85,    82,
       0,    93,    92,     0,    94,    54,    48,     0,    46,    55,
       0,     0,    20,     0,    63,     0,    89,     0,    63,    47,
      59,    22,    78,     0,    87,     0,     0,    86,     0,    95,
      90,    63,     0,    91
};

/* YYPGOTO[NTERM-NUM].  */
static const yytype_int16 yypgoto[] =
{
    -145,  -145,  -145,   209,    18,  -145,  -145,  -145,  -145,  -145,
    -145,  -145,   155,  -145,  -145,   129,  -145,   225,     0,  -145,
    -145,  -145,  -145,  -145,    68,  -145,  -145,  -145,    -4,   230,
    -145,  -144,  -145,  -145,  -145,  -145,  -145,  -145,  -145,    27,
      33,  -145,  -145,  -145,  -145,     1,  -145,  -145,   -62,  -145,
    -145,  -145
};

/* YYDEFGOTO[NTERM-NUM].  */
static const yytype_int16 yydefgoto[] =
{
       0,     9,    10,    11,   109,    13,    63,    14,    15,   221,
      16,    67,    68,    17,    70,    71,    18,    32,    33,    19,
      61,   216,   120,   121,   122,    87,   217,   218,   219,    20,
      60,    72,   110,   111,   112,   113,   114,   192,   208,   209,
     210,   115,   211,   116,   261,   233,   117,   248,   118,    89,
      90,    91
};

/* YYTABLE[YYPACT[STATE-NUM]] -- What to do in state STATE-NUM.  If
   positive, shift that token.  If negative, reduce the rule whose
   number is the opposite.  If YYTABLE_NINF, syntax error.  */
static const yytype_int16 yytable[] =
{
      88,    21,    92,    34,    35,    74,    75,    76,    77,    78,
      79,    80,    66,   154,   231,   145,   146,    98,    12,    99,
     197,   126,   127,   128,   129,    39,   147,    81,    12,   132,
     133,   134,   135,    82,   232,    40,   241,    41,     1,   242,
      83,    84,   158,   159,   206,   207,    42,   205,    85,    45,
      46,    47,    95,   155,     2,     3,     4,     5,    51,     6,
     236,   166,    86,     7,    48,     8,    94,   230,   170,   171,
     172,   173,   174,   175,   176,   177,   178,   179,   180,   181,
     182,   183,   184,   245,    49,    74,    75,    76,    77,    78,
      79,    80,   188,   189,   190,    52,    50,    53,    54,    55,
     253,    56,    58,    57,   256,    59,    62,    81,    64,    69,
      66,    65,    93,    82,    97,    73,   123,   262,   119,   163,
      83,    84,    22,   124,   125,   148,   149,   150,    85,    23,
      24,    25,    26,    27,    28,    29,   151,   153,   220,   222,
      30,    31,    86,   160,   226,   157,   161,    36,   156,   165,
     167,   168,   235,   237,    23,    24,    25,    26,    27,    28,
      29,   243,   185,   164,   100,    37,   101,    75,    76,    77,
      78,    79,    80,   186,   187,   196,   200,   134,   220,   251,
       2,     3,     4,     5,   194,     6,   195,   102,    81,   201,
     103,   212,   213,   214,    82,   104,   223,   224,   105,   106,
     107,    83,    84,   227,   234,   240,   238,   239,   100,    85,
     101,    75,    76,    77,    78,    79,    80,   247,   258,    43,
     108,   260,    96,    86,     2,     3,     4,     5,   152,     6,
      38,   102,    81,   198,   103,   228,   250,   215,    82,   104,
      44,   229,   105,   106,   107,    83,    84,     0,   255,     0,
       0,     0,   100,    85,   101,    75,    76,    77,    78,    79,
      80,   130,   131,   132,   133,   134,   135,    86,     2,     3,
       4,     5,     0,     6,     0,   102,    81,     0,   103,     0,
       0,     0,    82,   104,     0,     0,   105,   106,   107,    83,
      84,     0,     0,     0,     0,     0,   100,    85,   101,    75,
      76,    77,    78,    79,    80,     0,     0,     0,   225,     0,
       0,    86,     2,     3,     4,     5,     0,     6,     0,   102,
      81,     0,   103,     0,     0,     0,    82,   104,     0,     0,
     105,   106,   107,    83,    84,     0,     0,     0,     0,     0,
     100,    85,   101,    75,    76,    77,    78,    79,    80,     0,
       0,     0,   246,     0,     0,    86,     2,     3,     4,     5,
       0,     6,     0,   102,    81,     0,   103,     0,     0,     0,
      82,   104,     0,     0,   105,   106,   107,    83,    84,     0,
       0,     0,     0,     0,   100,    85,   101,    75,    76,    77,
      78,    79,    80,     0,     0,     0,   254,     0,     0,    86,
       2,     3,     4,     5,     0,     6,     0,   102,    81,     0,
     103,     0,     0,     0,    82,   104,     0,     0,   105,   106,
     107,    83,    84,     0,     0,     0,     0,     0,   100,    85,
     101,    75,    76,    77,    78,    79,    80,     0,     0,     0,
     257,     0,     0,    86,     2,     3,     4,     5,     0,     6,
       0,   102,    81,     0,   103,     0,     0,     0,    82,   104,
       0,     0,   105,   106,   107,    83,    84,     0,     0,     0,
       0,     0,   100,    85,   101,    75,    76,    77,    78,    79,
      80,     0,     0,     0,   259,     0,     0,    86,     2,     3,
       4,     5,     0,     6,     0,   102,    81,     0,   103,     0,
       0,     0,    82,   104,     0,     0,   105,   106,   107,    83,
      84,   130,   131,   132,   133,   134,   135,    85,     0,     0,
     138,   139,   140,   141,   142,   143,   144,     0,   263,     0,
       0,    86,   130,   131,   132,   133,   134,   135,   136,   137,
       0,   138,   139,   140,   141,   142,   143,   144,     0,     0,
     130,   131,   132,   133,   134,   135,   136,   137,   199,   138,
     139,   140,   141,   142,   143,   144,     0,     0,   130,   131,
     132,   133,   134,   135,   136,   137,   203,   138,   139,   140,
     141,   142,   143,   144,     0,     0,     0,     0,     0,     0,
       0,   169,   130,   131,   132,   133,   134,   135,   136,   137,
       0,   138,   139,   140,   141,   142,   143,   144,     0,     0,
       0,     0,     0,     0,     0,   204,   130,   131,   132,   133,
     134,   135,   136,   137,     0,   138,   139,   140,   141,   142,
     143,   144,     0,     0,     0,     0,   162,   130,   131,   132,
     133,   134,   135,   136,   137,     0,   138,   139,   140,   141,
     142,   143,   144,     0,     0,     0,     0,   202,   130,   131,
     132,   133,   134,   135,   136,   137,     0,   138,   139,   140,
     141,   142,   143,   144,     0,     0,     0,     0,   249,   130,
     131,   132,   133,   134,   135,   136,   137,     0,   138,   139,
     140,   141,   142,   143,   144,     0,     0,     0,     0,   252,
     130,   131,   132,   133,   134,   135,   136,   137,     0,   138,
     139,   140,   141,   142,   143,   144,     0,     0,   191,   130,
     131,   132,   133,   134,   135,   136,   137,     0,   138,   139,
     140,   141,   142,   143,   144,     0,     0,   193,   130,   131,
     132,   133,   134,   135,   136,   137,     0,   138,   139,   140,
     141,   142,   143,   144,     0,     0,   244,   130,   131,   132,
     133,   134,   135,   136,   137,     0,   138,   139,   140,   141,
     142,   143,   144,   130,   131,   132,   133,   134,   135,   136,
       0,     0,   138,   139,   140,   141,   142,   143,   144,   130,
     131,   132,   133,   134,   135,     0,     0,     0,   138,   139,
     140,   141,   142,   143,   130,   131,   132,   133,   134,   135,
       0,     0,     0,   138,   139,     0,     0,   142,   143
};

static const yytype_int16 yycheck[] =
{
      62,    58,    64,     3,     4,     3,     4,     5,     6,     7,
       8,     9,    17,    23,    39,    54,    55,    57,     0,    59,
     164,    83,    84,    85,    86,     3,    65,    25,    10,    40,
      41,    42,    43,    31,    59,    56,    59,     3,     1,    62,
      38,    39,   104,   105,    33,    34,     0,   191,    46,    58,
      58,    58,    57,    63,    17,    18,    19,    20,     3,    22,
      58,   123,    60,    26,    58,    28,    66,   211,   130,   131,
     132,   133,   134,   135,   136,   137,   138,   139,   140,   141,
     142,   143,   144,   227,    58,     3,     4,     5,     6,     7,
       8,     9,   154,   155,   156,     3,    58,     3,     3,     3,
     244,     3,     3,    56,   248,    56,    23,    25,    23,     3,
      17,    63,     4,    31,    23,    29,    63,   261,    17,   119,
      38,    39,     3,    60,     3,    64,     3,     3,    46,    10,
      11,    12,    13,    14,    15,    16,     4,    58,   200,   201,
      21,    22,    60,     3,   206,    58,     3,     3,    60,    59,
      61,    29,   214,   215,    10,    11,    12,    13,    14,    15,
      16,   223,     3,    56,     1,    21,     3,     4,     5,     6,
       7,     8,     9,    23,    58,     3,    62,    42,   240,   241,
      17,    18,    19,    20,    53,    22,    53,    24,    25,    62,
      27,     4,     3,    23,    31,    32,    23,    58,    35,    36,
      37,    38,    39,    56,    56,    59,    57,    62,     1,    46,
       3,     4,     5,     6,     7,     8,     9,     4,     4,    10,
      57,    56,    67,    60,    17,    18,    19,    20,    99,    22,
       5,    24,    25,   165,    27,   208,   240,    30,    31,    32,
      10,   208,    35,    36,    37,    38,    39,    -1,   247,    -1,
      -1,    -1,     1,    46,     3,     4,     5,     6,     7,     8,
       9,    38,    39,    40,    41,    42,    43,    60,    17,    18,
      19,    20,    -1,    22,    -1,    24,    25,    -1,    27,    -1,
      -1,    -1,    31,    32,    -1,    -1,    35,    36,    37,    38,
      39,    -1,    -1,    -1,    -1,    -1,     1,    46,     3,     4,
       5,     6,     7,     8,     9,    -1,    -1,    -1,    57,    -1,
      -1,    60,    17,    18,    19,    20,    -1,    22,    -1,    24,
      25,    -1,    27,    -1,    -1,    -1,    31,    32,    -1,    -1,
      35,    36,    37,    38,    39,    -1,    -1,    -1,    -1,    -1,
       1,    46,     3,     4,     5,     6,     7,     8,     9,    -1,
      -1,    -1,    57,    -1,    -1,    60,    17,    18,    19,    20,
      -1,    22,    -1,    24,    25,    -1,    27,    -1,    -1,    -1,
      31,    32,    -1,    -1,    35,    36,    37,    38,    39,    -1,
      -1,    -1,    -1,    -1,     1,    46,     3,     4,     5,     6,
       7,     8,     9,    -1,    -1,    -1,    57,    -1,    -1,    60,
      17,    18,    19,    20,    -1,    22,    -1,    24,    25,    -1,
      27,    -1,    -1,    -1,    31,    32,    -1,    -1,    35,    36,
      37,    38,    39,    -1,    -1,    -1,    -1,    -1,     1,    46,
       3,     4,     5,     6,     7,     8,     9,    -1,    -1,    -1,
      57,    -1,    -1,    60,    17,    18,    19,    20,    -1,    22,
      -1,    24,    25,    -1,    27,    -1,    -1,    -1,    31,    32,
      -1,    -1,    35,    36,    37,    38,    39,    -1,    -1,    -1,
      -1,    -1,     1,    46,     3,     4,     5,     6,     7,     8,
       9,    -1,    -1,    -1,    57,    -1,    -1,    60,    17,    18,
      19,    20,    -1,    22,    -1,    24,    25,    -1,    27,    -1,
      -1,    -1,    31,    32,    -1,    -1,    35,    36,    37,    38,
      39,    38,    39,    40,    41,    42,    43,    46,    -1,    -1,
      47,    48,    49,    50,    51,    52,    53,    -1,    57,    -1,
      -1,    60,    38,    39,    40,    41,    42,    43,    44,    45,
      -1,    47,    48,    49,    50,    51,    52,    53,    -1,    -1,
      38,    39,    40,    41,    42,    43,    44,    45,    64,    47,
      48,    49,    50,    51,    52,    53,    -1,    -1,    38,    39,
      40,    41,    42,    43,    44,    45,    64,    47,    48,    49,
      50,    51,    52,    53,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    61,    38,    39,    40,    41,    42,    43,    44,    45,
      -1,    47,    48,    49,    50,    51,    52,    53,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    61,    38,    39,    40,    41,
      42,    43,    44,    45,    -1,    47,    48,    49,    50,    51,
      52,    53,    -1,    -1,    -1,    -1,    58,    38,    39,    40,
      41,    42,    43,    44,    45,    -1,    47,    48,    49,    50,
      51,    52,    53,    -1,    -1,    -1,    -1,    58,    38,    39,
      40,    41,    42,    43,    44,    45,    -1,    47,    48,    49,
      50,    51,    52,    53,    -1,    -1,    -1,    -1,    58,    38,
      39,    40,    41,    42,    43,    44,    45,    -1,    47,    48,
      49,    50,    51,    52,    53,    -1,    -1,    -1,    -1,    58,
      38,    39,    40,    41,    42,    43,    44,    45,    -1,    47,
      48,    49,    50,    51,    52,    53,    -1,    -1,    56,    38,
      39,    40,    41,    42,    43,    44,    45,    -1,    47,    48,
      49,    50,    51,    52,    53,    -1,    -1,    56,    38,    39,
      40,    41,    42,    43,    44,    45,    -1,    47,    48,    49,
      50,    51,    52,    53,    -1,    -1,    56,    38,    39,    40,
      41,    42,    43,    44,    45,    -1,    47,    48,    49,    50,
      51,    52,    53,    38,    39,    40,    41,    42,    43,    44,
      -1,    -1,    47,    48,    49,    50,    51,    52,    53,    38,
      39,    40,    41,    42,    43,    -1,    -1,    -1,    47,    48,
      49,    50,    51,    52,    38,    39,    40,    41,    42,    43,
      -1,    -1,    -1,    47,    48,    -1,    -1,    51,    52
};

/* YYSTOS[STATE-NUM] -- The symbol kind of the accessing symbol of
   state STATE-NUM.  */
static const yytype_int8 yystos[] =
{
       0,     1,    17,    18,    19,    20,    22,    26,    28,    69,
      70,    71,    72,    73,    75,    76,    78,    81,    84,    87,
      97,    58,     3,    10,    11,    12,    13,    14,    15,    16,
      21,    22,    85,    86,    86,    86,     3,    21,    85,     3,
      56,     3,     0,    71,    97,    58,    58,    58,    58,    58,
      58,     3,     3,     3,     3,     3,     3,    56,     3,    56,
      98,    88,    23,    74,    23,    63,    17,    79,    80,     3,
      82,    83,    99,    29,     3,     4,     5,     6,     7,     8,
       9,    25,    31,    38,    39,    46,    60,    93,   116,   117,
     118,   119,   116,     4,    86,    57,    80,    23,    57,    59,
       1,     3,    24,    27,    32,    35,    36,    37,    57,    72,
     100,   101,   102,   103,   104,   109,   111,   114,   116,    17,
      90,    91,    92,    63,    60,     3,   116,   116,   116,   116,
      38,    39,    40,    41,    42,    43,    44,    45,    47,    48,
      49,    50,    51,    52,    53,    54,    55,    65,    64,     3,
       3,     4,    83,    58,    23,    63,    60,    58,   116,   116,
       3,     3,    58,    86,    56,    59,   116,    61,    29,    61,
     116,   116,   116,   116,   116,   116,   116,   116,   116,   116,
     116,   116,   116,   116,   116,     3,    23,    58,   116,   116,
     116,    56,   105,    56,    53,    53,     3,    99,    92,    64,
      62,    62,    58,    64,    61,    99,    33,    34,   106,   107,
     108,   110,     4,     3,    23,    30,    89,    94,    95,    96,
     116,    77,   116,    23,    58,    57,   116,    56,   107,   108,
      99,    39,    59,   113,    56,   116,    58,   116,    57,    62,
      59,    59,    62,   116,    56,    99,    57,     4,   115,    58,
      96,   116,    58,    99,    57,   113,    99,    57,     4,    57,
      56,   112,    99,    57
};

/* YYR1[RULE-NUM] -- Symbol kind of the left-hand side of rule RULE-NUM.  */
static const yytype_int8 yyr1[] =
{
       0,    68,    69,    69,    70,    70,    71,    71,    71,    72,
      72,    72,    72,    72,    72,    73,    74,    74,    75,    76,
      76,    77,    77,    78,    79,    79,    80,    81,    82,    82,
      83,    83,    84,    84,    85,    85,    85,    85,    85,    85,
      85,    86,    86,    86,    86,    88,    87,    89,    89,    90,
      90,    91,    91,    92,    92,    93,    94,    94,    95,    95,
      96,    98,    97,    99,    99,   100,   100,   100,   100,   100,
     100,   100,   100,   100,   100,   101,   102,   103,   103,   104,
     104,   104,   104,   105,   106,   106,   107,   108,   110,   109,
     112,   111,   113,   113,   115,   114,   116,   116,   116,   116,
     116,   116,   116,   116,   116,   116,   116,   116,   116,   116,
     116,   116,   116,   116,   116,   116,   116,   116,   116,   116,
     116,   117,   118,   118,   118,   119,   119,   119,   119,   119,
     119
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
       1,     1,     1,     2,     2,     2,     5,     4,     7,     3,
       4,     4,     5,     3,     1,     2,     5,     4,     0,     6,
       0,    12,     1,     1,     0,     8,     3,     3,     3,     2,
       3,     3,     3,     3,     3,     3,     3,     3,     3,     3,
       3,     3,     2,     2,     2,     2,     3,     1,     1,     1,
       1,     3,     1,     4,     3,     1,     1,     1,     1,     1,
       1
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
#line 185 "parser_minionese.y"
        {
            fprintf(stderr, "\033[1;36m[PARSER] Programa com funções + main\033[0m\n");
        }
#line 1548 "parser_minionese.tab.c"
    break;

  case 3: /* programa: main_decl  */
#line 189 "parser_minionese.y"
        {
            fprintf(stderr, "\033[1;36m[PARSER] Programa contendo apenas main\033[0m\n");
        }
#line 1556 "parser_minionese.tab.c"
    break;

  case 8: /* top_item: error TOK_STMT_END  */
#line 203 "parser_minionese.y"
    {
        yyerrok;
        yyclearin;
    }
#line 1565 "parser_minionese.tab.c"
    break;

  case 15: /* var_decl: TOK_KW_DECL type TOK_ID var_init_opt  */
#line 225 "parser_minionese.y"
        {
            /* Declara a variável na tabela de símbolos sem valor inicial */
            if (tabela_declarar(escopo_atual, (yyvsp[-1].str), (yyvsp[-2].cat), yylineno) == 0) {
                fprintf(stderr, "\033[1;32m Variável declarada: %s (%s)\033[0m\n",
                        (yyvsp[-1].str), enum_para_tipo((yyvsp[-2].cat)));
            } else {
                registrar_erro(yylineno, "variável '%s' já declarada neste escopo", (yyvsp[-1].str));
            }
        }
#line 1579 "parser_minionese.tab.c"
    break;

  case 18: /* const_decl: TOK_KW_CONST type TOK_ID TOK_KW_ASSIGN expr  */
#line 244 "parser_minionese.y"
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
#line 1595 "parser_minionese.tab.c"
    break;

  case 19: /* array_decl: TOK_KW_ARRAY type TOK_ID TOK_BRACKET_OPEN TOK_LIT_INT TOK_BRACKET_CLOSE  */
#line 260 "parser_minionese.y"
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
#line 1612 "parser_minionese.tab.c"
    break;

  case 20: /* array_decl: TOK_KW_ARRAY type TOK_ID TOK_BRACKET_OPEN TOK_LIT_INT TOK_BRACKET_CLOSE TOK_KW_ASSIGN TOK_PIPE elem_list TOK_PIPE  */
#line 274 "parser_minionese.y"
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
#line 1628 "parser_minionese.tab.c"
    break;

  case 23: /* struct_decl: TOK_KW_TYPEDEF TOK_KW_STRUCT TOK_BLOCK_OPEN struct_fields TOK_BLOCK_CLOSE TOK_ID  */
#line 295 "parser_minionese.y"
        {
            /* Registra o struct na tabela de símbolos do escopo atual */
            if (tabela_declarar(escopo_atual, (yyvsp[0].str), TIPO_GELATO, yylineno) == 0) {
                fprintf(stderr, "\033[1;34m Struct definida: %s\033[0m\n", (yyvsp[0].str));
            } else {
                registrar_erro(yylineno, "struct '%s' já declarada", (yyvsp[0].str));
            }
        }
#line 1641 "parser_minionese.tab.c"
    break;

  case 26: /* struct_field: TOK_KW_DECL type TOK_ID TOK_STMT_END  */
#line 315 "parser_minionese.y"
        {
            fprintf(stderr, "\033[1;34m   Campo de struct: %s (%s)\033[0m\n",
                    (yyvsp[-1].str), enum_para_tipo((yyvsp[-2].cat)));
        }
#line 1650 "parser_minionese.tab.c"
    break;

  case 27: /* enum_decl: TOK_KW_ENUM TOK_ID TOK_BLOCK_OPEN enum_fields TOK_BLOCK_CLOSE  */
#line 324 "parser_minionese.y"
        {
            if (tabela_declarar(escopo_atual, (yyvsp[-3].str), TIPO_ENUM, yylineno) == 0) {
                fprintf(stderr, "\033[1;33m Enum definido: %s\033[0m\n", (yyvsp[-3].str));
            } else {
                registrar_erro(yylineno, "enum '%s' já declarado", (yyvsp[-3].str));
            }
        }
#line 1662 "parser_minionese.tab.c"
    break;

  case 30: /* enum_field: TOK_ID  */
#line 340 "parser_minionese.y"
        {
            /* Valor automático (índice 0, 1, 2… — simplificado) */
            fprintf(stderr, "\033[1;33m   Campo enum: %s (valor automático)\033[0m\n", (yyvsp[0].str));
        }
#line 1671 "parser_minionese.tab.c"
    break;

  case 31: /* enum_field: TOK_ID TOK_KW_ASSIGN TOK_LIT_INT  */
#line 345 "parser_minionese.y"
        {
            int val = atoi((yyvsp[0].str));
            fprintf(stderr, "\033[1;33m  Campo enum: %s = %d\033[0m\n", (yyvsp[-2].str), val);
            /* tabela_adicionar_valor_enum é chamado em enum_decl com o nome do enum;
               aqui guardamos numa lista temporária se necessário. */
        }
#line 1682 "parser_minionese.tab.c"
    break;

  case 32: /* typedef_decl: TOK_KW_TYPEDEF primitive_type TOK_ID  */
#line 356 "parser_minionese.y"
        {
            if (tabela_declarar_typedef(escopo_atual, (yyvsp[0].str), (yyvsp[-1].cat), NULL, yylineno) == 0) {
                fprintf(stderr, "\033[0;37m Typedef: %s -> %s\033[0m\n",
                        (yyvsp[0].str), enum_para_tipo((yyvsp[-1].cat)));
            } else {
                registrar_erro(yylineno, "typedef '%s' já declarado", (yyvsp[0].str));
            }
        }
#line 1695 "parser_minionese.tab.c"
    break;

  case 33: /* typedef_decl: TOK_KW_TYPEDEF TOK_ID TOK_ID  */
#line 365 "parser_minionese.y"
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
#line 1712 "parser_minionese.tab.c"
    break;

  case 34: /* primitive_type: TOK_TYPE_INT  */
#line 381 "parser_minionese.y"
                      { (yyval.cat) = TIPO_STUART;    }
#line 1718 "parser_minionese.tab.c"
    break;

  case 35: /* primitive_type: TOK_TYPE_LONG  */
#line 382 "parser_minionese.y"
                      { (yyval.cat) = TIPO_KEVIN;     }
#line 1724 "parser_minionese.tab.c"
    break;

  case 36: /* primitive_type: TOK_TYPE_SHORT  */
#line 383 "parser_minionese.y"
                      { (yyval.cat) = TIPO_BOB;       }
#line 1730 "parser_minionese.tab.c"
    break;

  case 37: /* primitive_type: TOK_TYPE_FLOAT  */
#line 384 "parser_minionese.y"
                      { (yyval.cat) = TIPO_WII;       }
#line 1736 "parser_minionese.tab.c"
    break;

  case 38: /* primitive_type: TOK_TYPE_DOUBLE  */
#line 385 "parser_minionese.y"
                      { (yyval.cat) = TIPO_WIIII;     }
#line 1742 "parser_minionese.tab.c"
    break;

  case 39: /* primitive_type: TOK_TYPE_BOOL  */
#line 386 "parser_minionese.y"
                      { (yyval.cat) = TIPO_MOODI;     }
#line 1748 "parser_minionese.tab.c"
    break;

  case 40: /* primitive_type: TOK_TYPE_STRING  */
#line 387 "parser_minionese.y"
                      { (yyval.cat) = TIPO_BLABLABLA; }
#line 1754 "parser_minionese.tab.c"
    break;

  case 41: /* type: primitive_type  */
#line 392 "parser_minionese.y"
                           { (yyval.cat) = (yyvsp[0].cat); }
#line 1760 "parser_minionese.tab.c"
    break;

  case 42: /* type: TOK_KW_STRUCT TOK_ID  */
#line 393 "parser_minionese.y"
                           { (yyval.cat) = TIPO_GELATO; }
#line 1766 "parser_minionese.tab.c"
    break;

  case 43: /* type: TOK_KW_ENUM TOK_ID  */
#line 394 "parser_minionese.y"
                           { (yyval.cat) = TIPO_ENUM;   }
#line 1772 "parser_minionese.tab.c"
    break;

  case 44: /* type: TOK_ID  */
#line 396 "parser_minionese.y"
        {
            /* Resolve typedef ou struct por nome */
            (yyval.cat) = tabela_resolver_tipo(escopo_atual, TIPO_INVALIDO, (yyvsp[0].str));
            if ((yyval.cat) == TIPO_INVALIDO) {
                registrar_erro(yylineno, "tipo '%s' não reconhecido", (yyvsp[0].str));
            }
        }
#line 1784 "parser_minionese.tab.c"
    break;

  case 45: /* $@1: %empty  */
#line 410 "parser_minionese.y"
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
#line 1799 "parser_minionese.tab.c"
    break;

  case 46: /* func_decl: TOK_KW_FUNC_DECL TOK_ID $@1 TOK_KW_PARAM params TOK_BLOCK_OPEN stmts return_opt TOK_BLOCK_CLOSE  */
#line 422 "parser_minionese.y"
        {
            fprintf(stderr,
                "\033[1;36m Função '%s' processada\033[0m\n",
                func_corrente ? func_corrente : "?");
            finalizar_escopo();
            func_corrente = NULL;
        }
#line 1811 "parser_minionese.tab.c"
    break;

  case 53: /* param: TOK_KW_DECL type TOK_ID  */
#line 447 "parser_minionese.y"
    {
        if (tabela_declarar(escopo_atual, (yyvsp[0].str), (yyvsp[-1].cat), yylineno) == 0) {
            fprintf(stderr, "\033[1;32m Variável declarada: %s (%s)\033[0m\n",
                    (yyvsp[0].str), enum_para_tipo((yyvsp[-1].cat)));
        } else {
            registrar_erro(yylineno, "variável '%s' já declarada neste escopo", (yyvsp[0].str));
        }
    }
#line 1824 "parser_minionese.tab.c"
    break;

  case 54: /* param: TOK_KW_DECL type TOK_ID TOK_KW_ASSIGN expr  */
#line 456 "parser_minionese.y"
    {
        if (tabela_declarar(escopo_atual, (yyvsp[-2].str), (yyvsp[-3].cat), yylineno) == 0) {
            fprintf(stderr, "\033[1;32m Variável declarada: %s (%s)\033[0m\n",
                    (yyvsp[-2].str), enum_para_tipo((yyvsp[-3].cat)));
        } else {
            registrar_erro(yylineno, "variável '%s' já declarada neste escopo", (yyvsp[-2].str));
        }
    }
#line 1837 "parser_minionese.tab.c"
    break;

  case 55: /* func_call_expr: TOK_KW_CALL TOK_ID TOK_KW_PARAM TOK_PIPE args TOK_PIPE  */
#line 469 "parser_minionese.y"
        {
            Simbolo *f = tabela_buscar_hierarquica(escopo_atual, (yyvsp[-4].str));
            if (!f) {
                registrar_erro(yylineno, "função '%s' não declarada", (yyvsp[-4].str));
            } else {
                fprintf(stderr, "\033[0;37m Chamada de função em expressão: %s()\033[0m\n", (yyvsp[-4].str));
            }
        }
#line 1850 "parser_minionese.tab.c"
    break;

  case 61: /* $@2: %empty  */
#line 499 "parser_minionese.y"
        {
            /* Abre escopo do main */
            criar_novo_escopo();
        }
#line 1859 "parser_minionese.tab.c"
    break;

  case 62: /* main_decl: TOK_KW_MAIN TOK_BLOCK_OPEN $@2 stmts TOK_BLOCK_CLOSE  */
#line 504 "parser_minionese.y"
        {
            fprintf(stderr, "\033[1;32m Bloco main encerrado\033[0m\n");
            finalizar_escopo();
        }
#line 1868 "parser_minionese.tab.c"
    break;

  case 74: /* stmt: error TOK_STMT_END  */
#line 530 "parser_minionese.y"
        {
            yyerrok;          
            yyclearin;        
        }
#line 1877 "parser_minionese.tab.c"
    break;

  case 75: /* break_stmt: TOK_KW_BREAK TOK_STMT_END  */
#line 539 "parser_minionese.y"
        {
            fprintf(stderr, "\033[0;33m break (stopa)\033[0m\n");
        }
#line 1885 "parser_minionese.tab.c"
    break;

  case 76: /* print_stmt: TOK_KW_PRINT TOK_PAREN_OPEN expr TOK_PAREN_CLOSE TOK_STMT_END  */
#line 547 "parser_minionese.y"
        {
            fprintf(stderr, "\033[0;34m speyda (print) processado\033[0m\n");
        }
#line 1893 "parser_minionese.tab.c"
    break;

  case 77: /* assign_stmt: TOK_ID TOK_KW_ASSIGN expr TOK_STMT_END  */
#line 555 "parser_minionese.y"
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
#line 1911 "parser_minionese.tab.c"
    break;

  case 78: /* assign_stmt: TOK_ID TOK_BRACKET_OPEN expr TOK_BRACKET_CLOSE TOK_KW_ASSIGN expr TOK_STMT_END  */
#line 569 "parser_minionese.y"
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
#line 1927 "parser_minionese.tab.c"
    break;

  case 79: /* if_stmt: TOK_KW_IF expr if_body  */
#line 585 "parser_minionese.y"
        {
            fprintf(stderr, "\033[0;36m if simples processado\033[0m\n");
        }
#line 1935 "parser_minionese.tab.c"
    break;

  case 80: /* if_stmt: TOK_KW_IF expr if_body elif_list  */
#line 589 "parser_minionese.y"
        {
            fprintf(stderr, "\033[0;36m if com elif(s) processado\033[0m\n");
        }
#line 1943 "parser_minionese.tab.c"
    break;

  case 81: /* if_stmt: TOK_KW_IF expr if_body else_block  */
#line 593 "parser_minionese.y"
        {
            fprintf(stderr, "\033[0;36m if com else processado\033[0m\n");
        }
#line 1951 "parser_minionese.tab.c"
    break;

  case 82: /* if_stmt: TOK_KW_IF expr if_body elif_list else_block  */
#line 597 "parser_minionese.y"
        {
            fprintf(stderr, "\033[0;36m if com elif(s) e else processado\033[0m\n");
        }
#line 1959 "parser_minionese.tab.c"
    break;

  case 83: /* if_body: TOK_BLOCK_OPEN stmts TOK_BLOCK_CLOSE  */
#line 605 "parser_minionese.y"
        {
            /* escopo aberto/fechado pelos tokens :) e :( via criar_novo_escopo
               nas ações de stmts */
        }
#line 1968 "parser_minionese.tab.c"
    break;

  case 88: /* $@3: %empty  */
#line 627 "parser_minionese.y"
        { criar_novo_escopo(); }
#line 1974 "parser_minionese.tab.c"
    break;

  case 89: /* while_stmt: TOK_KW_WHILE expr TOK_BLOCK_OPEN $@3 stmts TOK_BLOCK_CLOSE  */
#line 629 "parser_minionese.y"
        {
            finalizar_escopo();
            fprintf(stderr, "\033[1;30m while processado\033[0m\n");
        }
#line 1983 "parser_minionese.tab.c"
    break;

  case 90: /* $@4: %empty  */
#line 641 "parser_minionese.y"
        {
            criar_novo_escopo();
            /* Declara a variável de iteração no escopo do for */
            if (tabela_declarar(escopo_atual, (yyvsp[-7].str), TIPO_STUART, yylineno) == 0) {
                int inicio = atoi((yyvsp[-5].str));
                tabela_atribuir(escopo_atual, (yyvsp[-7].str), &inicio);
            }
        }
#line 1996 "parser_minionese.tab.c"
    break;

  case 91: /* for_stmt: TOK_KW_FOR TOK_ID TOK_OP_IN TOK_LIT_INT range_sep TOK_LIT_INT range_sep TOK_LIT_INT TOK_BLOCK_OPEN $@4 stmts TOK_BLOCK_CLOSE  */
#line 650 "parser_minionese.y"
        {
            fprintf(stderr, "\033[1;30m for: %s em %s..%s (step %s)\033[0m\n",
                    (yyvsp[-10].str), (yyvsp[-8].str), (yyvsp[-6].str), (yyvsp[-4].str));
            finalizar_escopo();
        }
#line 2006 "parser_minionese.tab.c"
    break;

  case 94: /* $@5: %empty  */
#line 667 "parser_minionese.y"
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
#line 2028 "parser_minionese.tab.c"
    break;

  case 95: /* foreach_stmt: TOK_KW_FOREACH TOK_ID TOK_OP_IN TOK_ID TOK_BLOCK_OPEN $@5 stmts TOK_BLOCK_CLOSE  */
#line 685 "parser_minionese.y"
        {
            fprintf(stderr, "\033[1;30m foreach: %s em %s\033[0m\n", (yyvsp[-6].str), (yyvsp[-4].str));
            finalizar_escopo();
        }
#line 2037 "parser_minionese.tab.c"
    break;

  case 96: /* expr: expr TOK_OP_OR expr  */
#line 696 "parser_minionese.y"
                              { /* OR  */ }
#line 2043 "parser_minionese.tab.c"
    break;

  case 97: /* expr: expr TOK_OP_AND expr  */
#line 697 "parser_minionese.y"
                              { /* AND */ }
#line 2049 "parser_minionese.tab.c"
    break;

  case 98: /* expr: expr TOK_OP_IN expr  */
#line 698 "parser_minionese.y"
                              { /* IN  */ }
#line 2055 "parser_minionese.tab.c"
    break;

  case 99: /* expr: TOK_OP_NOT expr  */
#line 699 "parser_minionese.y"
                              { /* NOT */ }
#line 2061 "parser_minionese.tab.c"
    break;

  case 100: /* expr: expr TOK_OP_EQ expr  */
#line 700 "parser_minionese.y"
                              { /* EQ  */ }
#line 2067 "parser_minionese.tab.c"
    break;

  case 101: /* expr: expr TOK_OP_NEQ expr  */
#line 701 "parser_minionese.y"
                              { /* NEQ */ }
#line 2073 "parser_minionese.tab.c"
    break;

  case 102: /* expr: expr TOK_OP_GT expr  */
#line 702 "parser_minionese.y"
                              { /* GT  */ }
#line 2079 "parser_minionese.tab.c"
    break;

  case 103: /* expr: expr TOK_OP_LT expr  */
#line 703 "parser_minionese.y"
                              { /* LT  */ }
#line 2085 "parser_minionese.tab.c"
    break;

  case 104: /* expr: expr TOK_OP_GTE expr  */
#line 704 "parser_minionese.y"
                              { /* GTE */ }
#line 2091 "parser_minionese.tab.c"
    break;

  case 105: /* expr: expr TOK_OP_LTE expr  */
#line 705 "parser_minionese.y"
                              { /* LTE */ }
#line 2097 "parser_minionese.tab.c"
    break;

  case 106: /* expr: expr TOK_OP_ADD expr  */
#line 706 "parser_minionese.y"
                              { /* ADD */ }
#line 2103 "parser_minionese.tab.c"
    break;

  case 107: /* expr: expr TOK_OP_SUB expr  */
#line 707 "parser_minionese.y"
                              { /* SUB */ }
#line 2109 "parser_minionese.tab.c"
    break;

  case 108: /* expr: expr TOK_OP_MUL expr  */
#line 708 "parser_minionese.y"
                              { /* MUL */ }
#line 2115 "parser_minionese.tab.c"
    break;

  case 109: /* expr: expr TOK_OP_DIV expr  */
#line 709 "parser_minionese.y"
                              { /* DIV */ }
#line 2121 "parser_minionese.tab.c"
    break;

  case 110: /* expr: expr TOK_OP_MOD expr  */
#line 710 "parser_minionese.y"
                              { /* MOD */ }
#line 2127 "parser_minionese.tab.c"
    break;

  case 111: /* expr: expr TOK_OP_POW expr  */
#line 711 "parser_minionese.y"
                              { /* POW */ }
#line 2133 "parser_minionese.tab.c"
    break;

  case 112: /* expr: TOK_OP_SUB expr  */
#line 712 "parser_minionese.y"
                                   { /* unário - */ }
#line 2139 "parser_minionese.tab.c"
    break;

  case 113: /* expr: TOK_OP_ADD expr  */
#line 713 "parser_minionese.y"
                                   { /* unário + */ }
#line 2145 "parser_minionese.tab.c"
    break;

  case 114: /* expr: variable TOK_OP_INC  */
#line 714 "parser_minionese.y"
                              { /* INC */ }
#line 2151 "parser_minionese.tab.c"
    break;

  case 115: /* expr: variable TOK_OP_DEC  */
#line 715 "parser_minionese.y"
                              { /* DEC */ }
#line 2157 "parser_minionese.tab.c"
    break;

  case 121: /* input_expr: TOK_KW_INPUT TOK_PAREN_OPEN TOK_PAREN_CLOSE  */
#line 726 "parser_minionese.y"
        {
            fprintf(stderr, "\033[0;37m Entrada de dados (me want banana)\033[0m\n");
        }
#line 2165 "parser_minionese.tab.c"
    break;

  case 122: /* variable: TOK_ID  */
#line 734 "parser_minionese.y"
        {
            /* Verifica se a variável foi declarada */
            Simbolo *v = tabela_buscar_hierarquica(escopo_atual, (yyvsp[0].str));
            if (!v) {
                registrar_erro(yylineno, "variável '%s' usada sem declaração", (yyvsp[0].str));
            }
        }
#line 2177 "parser_minionese.tab.c"
    break;

  case 123: /* variable: TOK_ID TOK_BRACKET_OPEN expr TOK_BRACKET_CLOSE  */
#line 742 "parser_minionese.y"
        {
            Simbolo *v = tabela_buscar_hierarquica(escopo_atual, (yyvsp[-3].str));
            if (!v) {
                registrar_erro(yylineno, "vetor '%s' não declarado", (yyvsp[-3].str));
            } else if (v->categoria != TIPO_TROPA) {
                registrar_erro(yylineno, "'%s' não é vetor", (yyvsp[-3].str));
            }
        }
#line 2190 "parser_minionese.tab.c"
    break;

  case 124: /* variable: variable TOK_DOT TOK_ID  */
#line 751 "parser_minionese.y"
        {
            /* Acesso a campo de struct — validação simplificada */
            fprintf(stderr, "\033[0;33m Acesso a campo de struct: .%s\033[0m\n", (yyvsp[0].str));
        }
#line 2199 "parser_minionese.tab.c"
    break;

  case 125: /* literal: TOK_LIT_INT  */
#line 758 "parser_minionese.y"
                     { /* int literal  */ }
#line 2205 "parser_minionese.tab.c"
    break;

  case 126: /* literal: TOK_LIT_FLOAT  */
#line 759 "parser_minionese.y"
                     { /* float literal */ }
#line 2211 "parser_minionese.tab.c"
    break;

  case 127: /* literal: TOK_LIT_STRING  */
#line 760 "parser_minionese.y"
                     { /* string literal */ }
#line 2217 "parser_minionese.tab.c"
    break;

  case 128: /* literal: TOK_LIT_TRUE  */
#line 761 "parser_minionese.y"
                     { /* bananana */ }
#line 2223 "parser_minionese.tab.c"
    break;

  case 129: /* literal: TOK_LIT_FALSE  */
#line 762 "parser_minionese.y"
                     { /* bananonina */ }
#line 2229 "parser_minionese.tab.c"
    break;

  case 130: /* literal: TOK_LIT_NULL  */
#line 763 "parser_minionese.y"
                     { /* noo */ }
#line 2235 "parser_minionese.tab.c"
    break;


#line 2239 "parser_minionese.tab.c"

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

#line 766 "parser_minionese.y"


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
