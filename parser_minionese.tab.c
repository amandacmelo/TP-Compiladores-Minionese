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

#line 115 "parser_minionese.tab.c"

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
  YYSYMBOL_func_decl = 85,                 /* func_decl  */
  YYSYMBOL_params = 86,                    /* params  */
  YYSYMBOL_param_list = 87,                /* param_list  */
  YYSYMBOL_param = 88,                     /* param  */
  YYSYMBOL_func_call_stmt = 89,            /* func_call_stmt  */
  YYSYMBOL_func_call_expr = 90,            /* func_call_expr  */
  YYSYMBOL_args = 91,                      /* args  */
  YYSYMBOL_arg_list = 92,                  /* arg_list  */
  YYSYMBOL_arg = 93,                       /* arg  */
  YYSYMBOL_main_decl = 94,                 /* main_decl  */
  YYSYMBOL_stmts = 95,                     /* stmts  */
  YYSYMBOL_stmt = 96,                      /* stmt  */
  YYSYMBOL_break_stmt = 97,                /* break_stmt  */
  YYSYMBOL_print_stmt = 98,                /* print_stmt  */
  YYSYMBOL_assign_stmt = 99,               /* assign_stmt  */
  YYSYMBOL_if_stmt = 100,                  /* if_stmt  */
  YYSYMBOL_elif_list = 101,                /* elif_list  */
  YYSYMBOL_elif_block = 102,               /* elif_block  */
  YYSYMBOL_else_block = 103,               /* else_block  */
  YYSYMBOL_while_stmt = 104,               /* while_stmt  */
  YYSYMBOL_for_stmt = 105,                 /* for_stmt  */
  YYSYMBOL_foreach_stmt = 106,             /* foreach_stmt  */
  YYSYMBOL_expr = 107,                     /* expr  */
  YYSYMBOL_input_expr = 108,               /* input_expr  */
  YYSYMBOL_variable = 109,                 /* variable  */
  YYSYMBOL_literal = 110,                  /* literal  */
  YYSYMBOL_type = 111                      /* type  */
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
#define YYFINAL  40
/* YYLAST -- Last index in YYTABLE.  */
#define YYLAST   832

/* YYNTOKENS -- Number of terminals.  */
#define YYNTOKENS  68
/* YYNNTS -- Number of nonterminals.  */
#define YYNNTS  44
/* YYNRULES -- Number of rules.  */
#define YYNRULES  122
/* YYNSTATES -- Number of states.  */
#define YYNSTATES  254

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
       0,   160,   160,   164,   171,   172,   176,   177,   185,   186,
     187,   188,   189,   190,   195,   199,   207,   215,   219,   227,
     228,   236,   243,   244,   248,   253,   260,   261,   265,   266,
     272,   276,   284,   285,   286,   287,   288,   289,   290,   301,
     306,   314,   315,   319,   320,   324,   325,   326,   327,   333,
     341,   348,   349,   353,   354,   358,   367,   378,   379,   383,
     384,   385,   386,   387,   388,   389,   390,   391,   392,   397,
     406,   416,   420,   428,   432,   436,   440,   447,   448,   452,
     456,   461,   473,   483,   494,   498,   502,   506,   510,   514,
     518,   522,   526,   530,   534,   538,   542,   546,   550,   554,
     558,   562,   566,   570,   574,   578,   579,   580,   581,   587,
     597,   601,   605,   612,   616,   620,   624,   628,   632,   640,
     641,   642,   643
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
  "enum_fields", "enum_field", "typedef_decl", "primitive_type",
  "func_decl", "params", "param_list", "param", "func_call_stmt",
  "func_call_expr", "args", "arg_list", "arg", "main_decl", "stmts",
  "stmt", "break_stmt", "print_stmt", "assign_stmt", "if_stmt",
  "elif_list", "elif_block", "else_block", "while_stmt", "for_stmt",
  "foreach_stmt", "expr", "input_expr", "variable", "literal", "type", YY_NULLPTR
};

static const char *
yysymbol_name (yysymbol_kind_t yysymbol)
{
  return yytname[yysymbol];
}
#endif

#define YYPACT_NINF (-148)

#define yypact_value_is_default(Yyn) \
  ((Yyn) == YYPACT_NINF)

#define YYTABLE_NINF (-1)

#define yytable_value_is_error(Yyn) \
  0

/* YYPACT[STATE-NUM] -- Index in YYTABLE of the portion describing
   STATE-NUM.  */
static const yytype_int16 yypact[] =
{
      22,   468,   468,   468,   732,    14,   -25,    31,    43,    22,
    -148,  -148,     2,    15,    32,    34,    35,    37,  -148,  -148,
    -148,  -148,  -148,  -148,  -148,  -148,  -148,  -148,    62,    71,
    -148,    93,    99,   104,   106,    54,   115,    63,  -148,    91,
    -148,  -148,  -148,  -148,  -148,  -148,  -148,  -148,  -148,  -148,
    -148,    98,   100,    59,  -148,   107,  -148,   126,   108,    87,
     461,   461,   127,   468,   -10,  -148,   113,   -22,  -148,   -14,
    -148,  -148,  -148,  -148,  -148,  -148,    77,    78,    83,   139,
     461,   461,   146,   147,   461,   461,   461,  -148,   461,  -148,
    -148,  -148,  -148,  -148,  -148,  -148,  -148,  -148,  -148,  -148,
     559,  -148,   -36,  -148,   130,  -148,  -148,   111,   105,  -148,
     116,   160,   716,   716,   112,   166,   178,  -148,   182,  -148,
     126,   461,   461,   461,   121,  -148,   158,   643,   662,   140,
     141,  -148,  -148,   765,   511,   461,   461,   461,   461,   461,
     461,   461,   461,   461,   461,   461,   461,   461,   461,   461,
    -148,  -148,  -148,   192,   461,  -148,    87,   461,   167,   174,
     149,  -148,  -148,  -148,   580,   475,   535,  -148,   461,  -148,
    -148,   194,   205,  -148,    28,    28,   168,   168,   168,   168,
     749,   733,    16,    16,   780,   780,    16,    16,   765,  -148,
     716,   153,  -148,   493,   461,   150,  -148,  -148,   186,   162,
     165,   152,  -148,   716,   197,   241,   179,   169,     7,  -148,
    -148,   461,   461,  -148,  -148,   461,    18,  -148,   222,  -148,
    -148,   601,   -29,   716,   622,  -148,   461,   171,    18,  -148,
    -148,   191,   285,   180,   461,  -148,  -148,   681,  -148,  -148,
    -148,   227,  -148,  -148,   716,  -148,   329,   183,   373,  -148,
    -148,  -148,   417,  -148
};

/* YYDEFACT[STATE-NUM] -- Default reduction number in state STATE-NUM.
   Performed when YYTABLE does not specify something else to do.  Zero
   means the default is an error.  */
static const yytype_int8 yydefact[] =
{
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       4,     6,     0,     0,     0,     0,     0,     0,     7,     3,
     122,    32,    33,    34,    35,    36,    37,    38,     0,     0,
     119,     0,     0,     0,     0,     0,     0,     0,    57,     0,
       1,     5,     2,     8,     9,    10,    11,    12,    13,   120,
     121,    14,     0,     0,    31,     0,    30,     0,     0,    41,
       0,     0,     0,     0,     0,    22,    28,     0,    26,   110,
     113,   114,   115,   116,   117,   118,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,    56,     0,    59,
      67,   108,    58,    62,    61,    60,    63,    64,    65,    66,
       0,   107,   106,   105,    45,    47,    48,     0,    42,    43,
     110,     0,    15,    16,     0,     0,     0,    23,     0,    25,
       0,     0,     0,     0,     0,    69,     0,     0,     0,     0,
       0,   101,   100,    87,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
      68,   102,   103,     0,     0,    57,     0,     0,     0,    17,
       0,    21,    29,    27,     0,     0,     0,   109,    51,    57,
      57,     0,     0,   104,    94,    95,    96,    97,    99,    98,
      85,    84,    90,    91,    88,    89,    92,    93,    86,   112,
      46,     0,    44,     0,    51,     0,    24,    71,   111,     0,
      50,    52,    53,    55,     0,     0,     0,     0,     0,   111,
      50,     0,     0,    70,    49,     0,    73,    81,     0,    57,
      40,     0,     0,    19,     0,    54,     0,     0,    74,    77,
      75,     0,     0,     0,     0,    18,    72,     0,    57,    78,
      76,     0,    83,    39,    20,    57,     0,     0,     0,    80,
      57,    79,     0,    82
};

/* YYPGOTO[NTERM-NUM].  */
static const yytype_int16 yypgoto[] =
{
    -148,  -148,  -148,   229,    27,   -57,   -56,   -55,  -148,  -148,
    -148,   176,  -148,  -148,   122,  -148,   237,  -148,  -148,  -148,
      95,  -148,  -148,    58,  -148,    38,   246,  -147,  -148,  -148,
    -148,  -148,  -148,  -148,    36,    39,  -148,  -148,  -148,   -60,
    -148,  -148,  -148,     3
};

/* YYDEFGOTO[NTERM-NUM].  */
static const yytype_uint8 yydefgoto[] =
{
       0,     8,     9,    10,    89,    12,    13,    14,   222,    15,
      64,    65,    16,    67,    68,    17,    30,    18,   107,   108,
     109,    90,    91,   200,   201,   202,    19,    58,    92,    93,
      94,    95,    96,   228,   229,   230,    97,    98,    99,   100,
     101,   102,   103,    31
};

/* YYTABLE[YYPACT[STATE-NUM]] -- What to do in state STATE-NUM.  If
   positive, shift that token.  If negative, reduce the rule whose
   number is the opposite.  If YYTABLE_NINF, syntax error.  */
static const yytype_uint8 yytable[] =
{
     112,   113,   104,   105,   106,    32,    33,    63,   191,   121,
     110,    70,    71,    72,    73,    74,    75,    37,   151,   152,
     127,   128,   204,   205,   131,   132,   133,    11,   134,   153,
     234,    38,    77,   235,    39,   119,    11,   120,   111,     1,
       2,     3,     4,    40,     5,    84,    85,   116,     6,   122,
       7,   226,   227,    86,   135,   136,   137,   138,   139,   140,
      43,   164,   165,   166,   220,    49,   115,    88,   137,   138,
     139,   140,   232,    44,    50,   174,   175,   176,   177,   178,
     179,   180,   181,   182,   183,   184,   185,   186,   187,   188,
      45,   246,    46,    47,   190,    48,    51,   193,   248,   104,
     105,   106,    52,   252,     1,     2,     3,    53,   203,    54,
      55,    69,    70,    71,    72,    73,    74,    75,    56,    57,
      59,    60,    62,    61,    63,     1,     2,     3,     4,    66,
       5,   114,    76,    77,   203,    78,   118,   123,   124,    79,
      80,   125,   126,    81,    82,    83,    84,    85,   221,   129,
     130,   223,   224,   154,    86,   203,    69,    70,    71,    72,
      73,    74,    75,   158,   156,    87,   237,   155,    88,   160,
       1,     2,     3,     4,   244,     5,   159,    76,    77,   157,
      78,   161,   167,   208,    79,    80,   162,   168,    81,    82,
      83,    84,    85,   171,   172,   189,   194,   195,   206,    86,
      69,    70,    71,    72,    73,    74,    75,   196,   207,   212,
     139,   215,   211,    88,     1,     2,     3,     4,   218,     5,
     213,    76,    77,   214,    78,   219,   231,   238,    79,    80,
     241,   247,    81,    82,    83,    84,    85,   243,    41,   250,
     117,    36,   163,    86,    69,    70,    71,    72,    73,    74,
      75,   192,   210,   225,   216,    42,     0,    88,     1,     2,
       3,     4,     0,     5,   239,    76,    77,   240,    78,     0,
       0,     0,    79,    80,     0,     0,    81,    82,    83,    84,
      85,     0,     0,     0,     0,     0,     0,    86,    69,    70,
      71,    72,    73,    74,    75,     0,     0,     0,   217,     0,
       0,    88,     1,     2,     3,     4,     0,     5,     0,    76,
      77,     0,    78,     0,     0,     0,    79,    80,     0,     0,
      81,    82,    83,    84,    85,     0,     0,     0,     0,     0,
       0,    86,    69,    70,    71,    72,    73,    74,    75,     0,
       0,     0,   242,     0,     0,    88,     1,     2,     3,     4,
       0,     5,     0,    76,    77,     0,    78,     0,     0,     0,
      79,    80,     0,     0,    81,    82,    83,    84,    85,     0,
       0,     0,     0,     0,     0,    86,    69,    70,    71,    72,
      73,    74,    75,     0,     0,     0,   249,     0,     0,    88,
       1,     2,     3,     4,     0,     5,     0,    76,    77,     0,
      78,     0,     0,     0,    79,    80,     0,     0,    81,    82,
      83,    84,    85,     0,     0,     0,     0,     0,     0,    86,
      69,    70,    71,    72,    73,    74,    75,     0,     0,     0,
     251,     0,     0,    88,     1,     2,     3,     4,     0,     5,
       0,    76,    77,     0,    78,     0,     0,     0,    79,    80,
       0,     0,    81,    82,    83,    84,    85,     0,     0,     0,
       0,     0,     0,    86,   110,    70,    71,    72,    73,    74,
      75,    20,     0,     0,   253,     0,     0,    88,    21,    22,
      23,    24,    25,    26,    27,     0,    77,     0,     0,    28,
      29,     0,   111,     0,     0,     0,     0,     0,     0,    84,
      85,     0,     0,     0,     0,     0,     0,    86,     0,     0,
       0,     0,     0,   135,   136,   137,   138,   139,   140,   141,
     142,    88,   143,   144,   145,   146,   147,   148,   149,     0,
       0,   135,   136,   137,   138,   139,   140,   141,   142,   198,
     143,   144,   145,   146,   147,   148,   149,     0,     0,   135,
     136,   137,   138,   139,   140,   141,   142,   209,   143,   144,
     145,   146,   147,   148,   149,     0,     0,     0,     0,     0,
       0,     0,   173,   135,   136,   137,   138,   139,   140,   141,
     142,     0,   143,   144,   145,   146,   147,   148,   149,     0,
       0,     0,     0,     0,     0,     0,   199,   135,   136,   137,
     138,   139,   140,   141,   142,     0,   143,   144,   145,   146,
     147,   148,   149,     0,     0,     0,     0,   150,   135,   136,
     137,   138,   139,   140,   141,   142,     0,   143,   144,   145,
     146,   147,   148,   149,     0,     0,     0,     0,   197,   135,
     136,   137,   138,   139,   140,   141,   142,     0,   143,   144,
     145,   146,   147,   148,   149,     0,     0,     0,     0,   233,
     135,   136,   137,   138,   139,   140,   141,   142,     0,   143,
     144,   145,   146,   147,   148,   149,     0,     0,     0,     0,
     236,   135,   136,   137,   138,   139,   140,   141,   142,     0,
     143,   144,   145,   146,   147,   148,   149,     0,     0,   169,
     135,   136,   137,   138,   139,   140,   141,   142,     0,   143,
     144,   145,   146,   147,   148,   149,     0,     0,   170,   135,
     136,   137,   138,   139,   140,   141,   142,     0,   143,   144,
     145,   146,   147,   148,   149,    34,     0,   245,     0,     0,
       0,     0,    21,    22,    23,    24,    25,    26,    27,     0,
       0,     0,     0,    35,   135,   136,   137,   138,   139,   140,
     141,   142,     0,   143,   144,   145,   146,   147,   148,   149,
       0,   135,   136,   137,   138,   139,   140,   141,     0,     0,
     143,   144,   145,   146,   147,   148,   149,   135,   136,   137,
     138,   139,   140,     0,     0,     0,   143,   144,   145,   146,
     147,   148,   149,   135,   136,   137,   138,   139,   140,     0,
       0,     0,   143,   144,   145,   146,   147,   148,   135,   136,
     137,   138,   139,   140,     0,     0,     0,   143,   144,     0,
       0,   147,   148
};

static const yytype_int16 yycheck[] =
{
      60,    61,    59,    59,    59,     2,     3,    17,   155,    23,
       3,     4,     5,     6,     7,     8,     9,     3,    54,    55,
      80,    81,   169,   170,    84,    85,    86,     0,    88,    65,
      59,    56,    25,    62,     3,    57,     9,    59,    31,    17,
      18,    19,    20,     0,    22,    38,    39,    57,    26,    63,
      28,    33,    34,    46,    38,    39,    40,    41,    42,    43,
      58,   121,   122,   123,    57,     3,    63,    60,    40,    41,
      42,    43,   219,    58,     3,   135,   136,   137,   138,   139,
     140,   141,   142,   143,   144,   145,   146,   147,   148,   149,
      58,   238,    58,    58,   154,    58,     3,   157,   245,   156,
     156,   156,     3,   250,    17,    18,    19,     3,   168,     3,
      56,     3,     4,     5,     6,     7,     8,     9,     3,    56,
      29,    23,    63,    23,    17,    17,    18,    19,    20,     3,
      22,     4,    24,    25,   194,    27,    23,    60,    60,    31,
      32,    58,     3,    35,    36,    37,    38,    39,   208,     3,
       3,   211,   212,    23,    46,   215,     3,     4,     5,     6,
       7,     8,     9,     3,    59,    57,   226,    56,    60,     3,
      17,    18,    19,    20,   234,    22,    64,    24,    25,    63,
      27,     3,    61,    30,    31,    32,     4,    29,    35,    36,
      37,    38,    39,    53,    53,     3,    29,    23,     4,    46,
       3,     4,     5,     6,     7,     8,     9,    58,     3,    23,
      42,    59,    62,    60,    17,    18,    19,    20,    39,    22,
      58,    24,    25,    58,    27,    56,     4,    56,    31,    32,
      39,     4,    35,    36,    37,    38,    39,    57,     9,    56,
      64,     4,   120,    46,     3,     4,     5,     6,     7,     8,
       9,   156,   194,   215,    57,     9,    -1,    60,    17,    18,
      19,    20,    -1,    22,   228,    24,    25,   228,    27,    -1,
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
      57,    -1,    -1,    60,    17,    18,    19,    20,    -1,    22,
      -1,    24,    25,    -1,    27,    -1,    -1,    -1,    31,    32,
      -1,    -1,    35,    36,    37,    38,    39,    -1,    -1,    -1,
      -1,    -1,    -1,    46,     3,     4,     5,     6,     7,     8,
       9,     3,    -1,    -1,    57,    -1,    -1,    60,    10,    11,
      12,    13,    14,    15,    16,    -1,    25,    -1,    -1,    21,
      22,    -1,    31,    -1,    -1,    -1,    -1,    -1,    -1,    38,
      39,    -1,    -1,    -1,    -1,    -1,    -1,    46,    -1,    -1,
      -1,    -1,    -1,    38,    39,    40,    41,    42,    43,    44,
      45,    60,    47,    48,    49,    50,    51,    52,    53,    -1,
      -1,    38,    39,    40,    41,    42,    43,    44,    45,    64,
      47,    48,    49,    50,    51,    52,    53,    -1,    -1,    38,
      39,    40,    41,    42,    43,    44,    45,    64,    47,    48,
      49,    50,    51,    52,    53,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    61,    38,    39,    40,    41,    42,    43,    44,
      45,    -1,    47,    48,    49,    50,    51,    52,    53,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    61,    38,    39,    40,
      41,    42,    43,    44,    45,    -1,    47,    48,    49,    50,
      51,    52,    53,    -1,    -1,    -1,    -1,    58,    38,    39,
      40,    41,    42,    43,    44,    45,    -1,    47,    48,    49,
      50,    51,    52,    53,    -1,    -1,    -1,    -1,    58,    38,
      39,    40,    41,    42,    43,    44,    45,    -1,    47,    48,
      49,    50,    51,    52,    53,    -1,    -1,    -1,    -1,    58,
      38,    39,    40,    41,    42,    43,    44,    45,    -1,    47,
      48,    49,    50,    51,    52,    53,    -1,    -1,    -1,    -1,
      58,    38,    39,    40,    41,    42,    43,    44,    45,    -1,
      47,    48,    49,    50,    51,    52,    53,    -1,    -1,    56,
      38,    39,    40,    41,    42,    43,    44,    45,    -1,    47,
      48,    49,    50,    51,    52,    53,    -1,    -1,    56,    38,
      39,    40,    41,    42,    43,    44,    45,    -1,    47,    48,
      49,    50,    51,    52,    53,     3,    -1,    56,    -1,    -1,
      -1,    -1,    10,    11,    12,    13,    14,    15,    16,    -1,
      -1,    -1,    -1,    21,    38,    39,    40,    41,    42,    43,
      44,    45,    -1,    47,    48,    49,    50,    51,    52,    53,
      -1,    38,    39,    40,    41,    42,    43,    44,    -1,    -1,
      47,    48,    49,    50,    51,    52,    53,    38,    39,    40,
      41,    42,    43,    -1,    -1,    -1,    47,    48,    49,    50,
      51,    52,    53,    38,    39,    40,    41,    42,    43,    -1,
      -1,    -1,    47,    48,    49,    50,    51,    52,    38,    39,
      40,    41,    42,    43,    -1,    -1,    -1,    47,    48,    -1,
      -1,    51,    52
};

/* YYSTOS[STATE-NUM] -- The symbol kind of the accessing symbol of
   state STATE-NUM.  */
static const yytype_int8 yystos[] =
{
       0,    17,    18,    19,    20,    22,    26,    28,    69,    70,
      71,    72,    73,    74,    75,    77,    80,    83,    85,    94,
       3,    10,    11,    12,    13,    14,    15,    16,    21,    22,
      84,   111,   111,   111,     3,    21,    84,     3,    56,     3,
       0,    71,    94,    58,    58,    58,    58,    58,    58,     3,
       3,     3,     3,     3,     3,    56,     3,    56,    95,    29,
      23,    23,    63,    17,    78,    79,     3,    81,    82,     3,
       4,     5,     6,     7,     8,     9,    24,    25,    27,    31,
      32,    35,    36,    37,    38,    39,    46,    57,    60,    72,
      89,    90,    96,    97,    98,    99,   100,   104,   105,   106,
     107,   108,   109,   110,    73,    74,    75,    86,    87,    88,
       3,    31,   107,   107,     4,   111,    57,    79,    23,    57,
      59,    23,    63,    60,    60,    58,     3,   107,   107,     3,
       3,   107,   107,   107,   107,    38,    39,    40,    41,    42,
      43,    44,    45,    47,    48,    49,    50,    51,    52,    53,
      58,    54,    55,    65,    23,    56,    59,    63,     3,    64,
       3,     3,     4,    82,   107,   107,   107,    61,    29,    56,
      56,    53,    53,    61,   107,   107,   107,   107,   107,   107,
     107,   107,   107,   107,   107,   107,   107,   107,   107,     3,
     107,    95,    88,   107,    29,    23,    58,    58,    64,    61,
      91,    92,    93,   107,    95,    95,     4,     3,    30,    64,
      91,    62,    23,    58,    58,    59,    57,    57,    39,    56,
      57,   107,    76,   107,   107,    93,    33,    34,   101,   102,
     103,     4,    95,    58,    59,    62,    58,   107,    56,   102,
     103,    39,    57,    57,   107,    56,    95,     4,    95,    57,
      56,    57,    95,    57
};

/* YYR1[RULE-NUM] -- Symbol kind of the left-hand side of rule RULE-NUM.  */
static const yytype_int8 yyr1[] =
{
       0,    68,    69,    69,    70,    70,    71,    71,    72,    72,
      72,    72,    72,    72,    73,    73,    74,    75,    75,    76,
      76,    77,    78,    78,    79,    80,    81,    81,    82,    82,
      83,    83,    84,    84,    84,    84,    84,    84,    84,    85,
      85,    86,    86,    87,    87,    88,    88,    88,    88,    89,
      90,    91,    91,    92,    92,    93,    94,    95,    95,    96,
      96,    96,    96,    96,    96,    96,    96,    96,    96,    97,
      98,    99,    99,   100,   100,   100,   100,   101,   101,   102,
     103,   104,   105,   106,   107,   107,   107,   107,   107,   107,
     107,   107,   107,   107,   107,   107,   107,   107,   107,   107,
     107,   107,   107,   107,   107,   107,   107,   107,   107,   108,
     109,   109,   109,   110,   110,   110,   110,   110,   110,   111,
     111,   111,   111
};

/* YYR2[RULE-NUM] -- Number of symbols on the right-hand side of rule RULE-NUM.  */
static const yytype_int8 yyr2[] =
{
       0,     2,     2,     1,     1,     2,     1,     1,     2,     2,
       2,     2,     2,     2,     3,     5,     5,     6,    10,     1,
       3,     6,     1,     2,     4,     5,     1,     3,     1,     3,
       3,     3,     1,     1,     1,     1,     1,     1,     1,    10,
       8,     0,     1,     1,     3,     1,     3,     1,     1,     5,
       4,     0,     1,     1,     3,     1,     4,     0,     2,     1,
       1,     1,     1,     1,     1,     1,     1,     1,     2,     2,
       5,     4,     7,     5,     6,     6,     7,     1,     2,     5,
       4,     5,    11,     7,     3,     3,     3,     2,     3,     3,
       3,     3,     3,     3,     3,     3,     3,     3,     3,     3,
       2,     2,     2,     2,     3,     1,     1,     1,     1,     3,
       1,     4,     3,     1,     1,     1,     1,     1,     1,     1,
       2,     2,     1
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
#line 161 "parser_minionese.y"
        {
            fprintf(stderr, "\033[1;36m[PARSER] Programa com funções + main\033[0m\n");
        }
#line 1515 "parser_minionese.tab.c"
    break;

  case 3: /* programa: main_decl  */
#line 165 "parser_minionese.y"
        {
            fprintf(stderr, "\033[1;36m[PARSER] Programa contendo apenas main\033[0m\n");
        }
#line 1523 "parser_minionese.tab.c"
    break;

  case 14: /* var_decl: TOK_KW_DECL type TOK_ID  */
#line 196 "parser_minionese.y"
        {
            fprintf(stderr, "\033[1;33m[DECL] Variável: %s (tipo não exibido)\033[0m\n", (yyvsp[0].str));
        }
#line 1531 "parser_minionese.tab.c"
    break;

  case 15: /* var_decl: TOK_KW_DECL type TOK_ID TOK_KW_ASSIGN expr  */
#line 200 "parser_minionese.y"
        {
            fprintf(stderr, "\033[1;33m[DECL] Variável com valor: %s\033[0m\n", (yyvsp[-2].str));
        }
#line 1539 "parser_minionese.tab.c"
    break;

  case 16: /* const_decl: TOK_KW_CONST type TOK_ID TOK_KW_ASSIGN expr  */
#line 208 "parser_minionese.y"
        {
            fprintf(stderr, "\033[1;35m[CONST] Constante: %s\033[0m\n", (yyvsp[-2].str));
        }
#line 1547 "parser_minionese.tab.c"
    break;

  case 17: /* array_decl: TOK_KW_ARRAY type TOK_ID TOK_BRACKET_OPEN TOK_LIT_INT TOK_BRACKET_CLOSE  */
#line 216 "parser_minionese.y"
        {
            fprintf(stderr, "\033[1;32m[ARRAY] Vetor: %s [%s] (sem inicialização)\033[0m\n", (yyvsp[-3].str), (yyvsp[-1].str));
        }
#line 1555 "parser_minionese.tab.c"
    break;

  case 18: /* array_decl: TOK_KW_ARRAY type TOK_ID TOK_BRACKET_OPEN TOK_LIT_INT TOK_BRACKET_CLOSE TOK_KW_ASSIGN TOK_PIPE elem_list TOK_PIPE  */
#line 221 "parser_minionese.y"
        {
            fprintf(stderr, "\033[1;32m[ARRAY] Vetor: %s [%s] (com inicialização)\033[0m\n", (yyvsp[-7].str), (yyvsp[-5].str));
        }
#line 1563 "parser_minionese.tab.c"
    break;

  case 21: /* struct_decl: TOK_KW_TYPEDEF TOK_KW_STRUCT TOK_BLOCK_OPEN struct_fields TOK_BLOCK_CLOSE TOK_ID  */
#line 237 "parser_minionese.y"
        {
            fprintf(stderr, "\033[1;31m[STRUCT] Struct definida: %s\033[0m\n", (yyvsp[0].str));
        }
#line 1571 "parser_minionese.tab.c"
    break;

  case 25: /* enum_decl: TOK_KW_ENUM TOK_ID TOK_BLOCK_OPEN enum_fields TOK_BLOCK_CLOSE  */
#line 254 "parser_minionese.y"
        {
            fprintf(stderr, "\033[1;34m[ENUM] Enumeração definida: %s\033[0m\n", (yyvsp[-3].str));
        }
#line 1579 "parser_minionese.tab.c"
    break;

  case 30: /* typedef_decl: TOK_KW_TYPEDEF primitive_type TOK_ID  */
#line 273 "parser_minionese.y"
        {
            fprintf(stderr, "\033[0;36m[TYPEDEF] Alias de tipo primitivo: %s\033[0m\n", (yyvsp[0].str));
        }
#line 1587 "parser_minionese.tab.c"
    break;

  case 31: /* typedef_decl: TOK_KW_TYPEDEF TOK_ID TOK_ID  */
#line 277 "parser_minionese.y"
        {
            fprintf(stderr, "\033[0;36m[TYPEDEF] Alias de tipo customizado: %s => %s\033[0m\n", (yyvsp[-1].str), (yyvsp[0].str));
        }
#line 1595 "parser_minionese.tab.c"
    break;

  case 39: /* func_decl: TOK_KW_FUNC_DECL TOK_ID TOK_KW_PARAM params TOK_BLOCK_OPEN stmts TOK_KW_RETURN expr TOK_STMT_END TOK_BLOCK_CLOSE  */
#line 303 "parser_minionese.y"
        {
            fprintf(stderr, "\033[1;36m[FUNC] Função definida: %s (com retorno)\033[0m\n", (yyvsp[-8].str));
        }
#line 1603 "parser_minionese.tab.c"
    break;

  case 40: /* func_decl: TOK_KW_FUNC_DECL TOK_ID TOK_KW_PARAM params TOK_BLOCK_OPEN stmts TOK_KW_RETURN TOK_BLOCK_CLOSE  */
#line 308 "parser_minionese.y"
        {
            fprintf(stderr, "\033[1;36m[FUNC] Função definida: %s (sem retorno)\033[0m\n", (yyvsp[-6].str));
        }
#line 1611 "parser_minionese.tab.c"
    break;

  case 49: /* func_call_stmt: TOK_KW_CALL TOK_ID TOK_KW_PARAM args TOK_STMT_END  */
#line 334 "parser_minionese.y"
        {
            fprintf(stderr, "\033[1;37m[CALL] Chamada de função: %s()\033[0m\n", (yyvsp[-3].str));
        }
#line 1619 "parser_minionese.tab.c"
    break;

  case 50: /* func_call_expr: TOK_KW_CALL TOK_ID TOK_KW_PARAM args  */
#line 342 "parser_minionese.y"
        {
            fprintf(stderr, "\033[1;37m[CALL_EXPR] Chamada de função em expressão: %s()\033[0m\n", (yyvsp[-2].str));
        }
#line 1627 "parser_minionese.tab.c"
    break;

  case 56: /* main_decl: TOK_KW_MAIN TOK_BLOCK_OPEN stmts TOK_BLOCK_CLOSE  */
#line 368 "parser_minionese.y"
        {
            fprintf(stderr, "\033[1;32m[MAIN] Bloco main iniciado e encerrado\033[0m\n");
        }
#line 1635 "parser_minionese.tab.c"
    break;

  case 69: /* break_stmt: TOK_KW_BREAK TOK_STMT_END  */
#line 398 "parser_minionese.y"
        {
            fprintf(stderr, "\033[0;33m[BREAK] Comando break encontrado\033[0m\n");
        }
#line 1643 "parser_minionese.tab.c"
    break;

  case 70: /* print_stmt: TOK_KW_PRINT TOK_PAREN_OPEN expr TOK_PAREN_CLOSE TOK_STMT_END  */
#line 407 "parser_minionese.y"
        {
            fprintf(stderr, "\033[0;34m[PRINT] Comando speyda (print) processado\033[0m\n");
        }
#line 1651 "parser_minionese.tab.c"
    break;

  case 71: /* assign_stmt: TOK_ID TOK_KW_ASSIGN expr TOK_STMT_END  */
#line 417 "parser_minionese.y"
        {
            fprintf(stderr, "\033[0;35m[ASSIGN] Atribuição simples: %s\033[0m\n", (yyvsp[-3].str));
        }
#line 1659 "parser_minionese.tab.c"
    break;

  case 72: /* assign_stmt: TOK_ID TOK_BRACKET_OPEN expr TOK_BRACKET_CLOSE TOK_KW_ASSIGN expr TOK_STMT_END  */
#line 421 "parser_minionese.y"
        {
            fprintf(stderr, "\033[0;35m[ASSIGN] Atribuição em array: %s[...]\033[0m\n", (yyvsp[-6].str));
        }
#line 1667 "parser_minionese.tab.c"
    break;

  case 73: /* if_stmt: TOK_KW_IF expr TOK_BLOCK_OPEN stmts TOK_BLOCK_CLOSE  */
#line 429 "parser_minionese.y"
        {
            fprintf(stderr, "\033[0;36m[IF] Condicional if simples processado\033[0m\n");
        }
#line 1675 "parser_minionese.tab.c"
    break;

  case 74: /* if_stmt: TOK_KW_IF expr TOK_BLOCK_OPEN stmts TOK_BLOCK_CLOSE elif_list  */
#line 433 "parser_minionese.y"
        {
            fprintf(stderr, "\033[0;36m[IF] If com elif(s) processado\033[0m\n");
        }
#line 1683 "parser_minionese.tab.c"
    break;

  case 75: /* if_stmt: TOK_KW_IF expr TOK_BLOCK_OPEN stmts TOK_BLOCK_CLOSE else_block  */
#line 437 "parser_minionese.y"
        {
            fprintf(stderr, "\033[0;36m[IF] If com else processado\033[0m\n");
        }
#line 1691 "parser_minionese.tab.c"
    break;

  case 76: /* if_stmt: TOK_KW_IF expr TOK_BLOCK_OPEN stmts TOK_BLOCK_CLOSE elif_list else_block  */
#line 441 "parser_minionese.y"
        {
            fprintf(stderr, "\033[0;36m[IF] If com elif(s) e else processado\033[0m\n");
        }
#line 1699 "parser_minionese.tab.c"
    break;

  case 81: /* while_stmt: TOK_KW_WHILE expr TOK_BLOCK_OPEN stmts TOK_BLOCK_CLOSE  */
#line 462 "parser_minionese.y"
        {
            fprintf(stderr, "\033[1;30m[WHILE] Loop while processado\033[0m\n");
        }
#line 1707 "parser_minionese.tab.c"
    break;

  case 82: /* for_stmt: TOK_KW_FOR TOK_ID TOK_OP_IN TOK_LIT_INT TOK_OP_SUB TOK_LIT_INT TOK_OP_SUB TOK_LIT_INT TOK_BLOCK_OPEN stmts TOK_BLOCK_CLOSE  */
#line 476 "parser_minionese.y"
        {
            fprintf(stderr, "\033[1;30m[FOR] Loop for com range: %s (%s até %s)\033[0m\n", (yyvsp[-9].str), (yyvsp[-7].str), (yyvsp[-5].str));
        }
#line 1715 "parser_minionese.tab.c"
    break;

  case 83: /* foreach_stmt: TOK_KW_FOREACH TOK_ID TOK_OP_IN TOK_ID TOK_BLOCK_OPEN stmts TOK_BLOCK_CLOSE  */
#line 484 "parser_minionese.y"
        {
            fprintf(stderr, "\033[1;30m[FOREACH] Loop foreach sobre: %s\033[0m\n", (yyvsp[-3].str));
        }
#line 1723 "parser_minionese.tab.c"
    break;

  case 84: /* expr: expr TOK_OP_OR expr  */
#line 495 "parser_minionese.y"
        {
            fprintf(stderr, "\033[0;31m[EXPR] Operação OR (silas)\033[0m\n");
        }
#line 1731 "parser_minionese.tab.c"
    break;

  case 85: /* expr: expr TOK_OP_AND expr  */
#line 499 "parser_minionese.y"
        {
            fprintf(stderr, "\033[0;31m[EXPR] Operação AND (et)\033[0m\n");
        }
#line 1739 "parser_minionese.tab.c"
    break;

  case 86: /* expr: expr TOK_OP_IN expr  */
#line 503 "parser_minionese.y"
        {
            fprintf(stderr, "\033[0;31m[EXPR] Operação IN (em)\033[0m\n");
        }
#line 1747 "parser_minionese.tab.c"
    break;

  case 87: /* expr: TOK_OP_NOT expr  */
#line 507 "parser_minionese.y"
        {
            fprintf(stderr, "\033[0;31m[EXPR] Operação NOT (tatata)\033[0m\n");
        }
#line 1755 "parser_minionese.tab.c"
    break;

  case 88: /* expr: expr TOK_OP_EQ expr  */
#line 511 "parser_minionese.y"
        {
            fprintf(stderr, "\033[0;31m[EXPR] Comparação EQ (margo)\033[0m\n");
        }
#line 1763 "parser_minionese.tab.c"
    break;

  case 89: /* expr: expr TOK_OP_NEQ expr  */
#line 515 "parser_minionese.y"
        {
            fprintf(stderr, "\033[0;31m[EXPR] Comparação NEQ (edith)\033[0m\n");
        }
#line 1771 "parser_minionese.tab.c"
    break;

  case 90: /* expr: expr TOK_OP_GT expr  */
#line 519 "parser_minionese.y"
        {
            fprintf(stderr, "\033[0;31m[EXPR] Comparação GT (vector)\033[0m\n");
        }
#line 1779 "parser_minionese.tab.c"
    break;

  case 91: /* expr: expr TOK_OP_LT expr  */
#line 523 "parser_minionese.y"
        {
            fprintf(stderr, "\033[0;31m[EXPR] Comparação LT (agnes)\033[0m\n");
        }
#line 1787 "parser_minionese.tab.c"
    break;

  case 92: /* expr: expr TOK_OP_GTE expr  */
#line 527 "parser_minionese.y"
        {
            fprintf(stderr, "\033[0;31m[EXPR] Comparação GTE (el macho)\033[0m\n");
        }
#line 1795 "parser_minionese.tab.c"
    break;

  case 93: /* expr: expr TOK_OP_LTE expr  */
#line 531 "parser_minionese.y"
        {
            fprintf(stderr, "\033[0;31m[EXPR] Comparação LTE (fluffy)\033[0m\n");
        }
#line 1803 "parser_minionese.tab.c"
    break;

  case 94: /* expr: expr TOK_OP_ADD expr  */
#line 535 "parser_minionese.y"
        {
            fprintf(stderr, "\033[0;31m[EXPR] Aritmética ADD (mas)\033[0m\n");
        }
#line 1811 "parser_minionese.tab.c"
    break;

  case 95: /* expr: expr TOK_OP_SUB expr  */
#line 539 "parser_minionese.y"
        {
            fprintf(stderr, "\033[0;31m[EXPR] Aritmética SUB (minus)\033[0m\n");
        }
#line 1819 "parser_minionese.tab.c"
    break;

  case 96: /* expr: expr TOK_OP_MUL expr  */
#line 543 "parser_minionese.y"
        {
            fprintf(stderr, "\033[0;31m[EXPR] Aritmética MUL (moltiplicare)\033[0m\n");
        }
#line 1827 "parser_minionese.tab.c"
    break;

  case 97: /* expr: expr TOK_OP_DIV expr  */
#line 547 "parser_minionese.y"
        {
            fprintf(stderr, "\033[0;31m[EXPR] Aritmética DIV (paghahati)\033[0m\n");
        }
#line 1835 "parser_minionese.tab.c"
    break;

  case 98: /* expr: expr TOK_OP_MOD expr  */
#line 551 "parser_minionese.y"
        {
            fprintf(stderr, "\033[0;31m[EXPR] Aritmética MOD (resto)\033[0m\n");
        }
#line 1843 "parser_minionese.tab.c"
    break;

  case 99: /* expr: expr TOK_OP_POW expr  */
#line 555 "parser_minionese.y"
        {
            fprintf(stderr, "\033[0;31m[EXPR] Aritmética POW (potensering)\033[0m\n");
        }
#line 1851 "parser_minionese.tab.c"
    break;

  case 100: /* expr: TOK_OP_SUB expr  */
#line 559 "parser_minionese.y"
        {
            fprintf(stderr, "\033[0;31m[EXPR] Unária MINUS\033[0m\n");
        }
#line 1859 "parser_minionese.tab.c"
    break;

  case 101: /* expr: TOK_OP_ADD expr  */
#line 563 "parser_minionese.y"
        {
            fprintf(stderr, "\033[0;31m[EXPR] Unária PLUS\033[0m\n");
        }
#line 1867 "parser_minionese.tab.c"
    break;

  case 102: /* expr: variable TOK_OP_INC  */
#line 567 "parser_minionese.y"
        {
            fprintf(stderr, "\033[0;31m[EXPR] Unária INC (masmas)\033[0m\n");
        }
#line 1875 "parser_minionese.tab.c"
    break;

  case 103: /* expr: variable TOK_OP_DEC  */
#line 571 "parser_minionese.y"
        {
            fprintf(stderr, "\033[0;31m[EXPR] Unária DEC (minusminus)\033[0m\n");
        }
#line 1883 "parser_minionese.tab.c"
    break;

  case 104: /* expr: TOK_PAREN_OPEN expr TOK_PAREN_CLOSE  */
#line 575 "parser_minionese.y"
        {
            fprintf(stderr, "\033[0;31m[EXPR] Expressão entre parênteses\033[0m\n");
        }
#line 1891 "parser_minionese.tab.c"
    break;

  case 109: /* input_expr: TOK_KW_INPUT TOK_PAREN_OPEN TOK_PAREN_CLOSE  */
#line 588 "parser_minionese.y"
        {
            fprintf(stderr, "\033[0;37m[INPUT] Entrada de dados (me want banana)\033[0m\n");
        }
#line 1899 "parser_minionese.tab.c"
    break;

  case 110: /* variable: TOK_ID  */
#line 598 "parser_minionese.y"
        {
            fprintf(stderr, "\033[0;33m[VAR] Variável/Identificador: %s\033[0m\n", (yyvsp[0].str));
        }
#line 1907 "parser_minionese.tab.c"
    break;

  case 111: /* variable: TOK_ID TOK_BRACKET_OPEN expr TOK_BRACKET_CLOSE  */
#line 602 "parser_minionese.y"
        {
            fprintf(stderr, "\033[0;33m[VAR] Acesso a array: %s[...]\033[0m\n", (yyvsp[-3].str));
        }
#line 1915 "parser_minionese.tab.c"
    break;

  case 112: /* variable: variable TOK_DOT TOK_ID  */
#line 606 "parser_minionese.y"
        {
            fprintf(stderr, "\033[0;33m[VAR] Acesso a campo de struct: ...%s\033[0m\n", (yyvsp[0].str));
        }
#line 1923 "parser_minionese.tab.c"
    break;

  case 113: /* literal: TOK_LIT_INT  */
#line 613 "parser_minionese.y"
        {
            fprintf(stderr, "\033[0;32m[LIT] Literal inteiro: %s\033[0m\n", (yyvsp[0].str));
        }
#line 1931 "parser_minionese.tab.c"
    break;

  case 114: /* literal: TOK_LIT_FLOAT  */
#line 617 "parser_minionese.y"
        {
            fprintf(stderr, "\033[0;32m[LIT] Literal float: %s\033[0m\n", (yyvsp[0].str));
        }
#line 1939 "parser_minionese.tab.c"
    break;

  case 115: /* literal: TOK_LIT_STRING  */
#line 621 "parser_minionese.y"
        {
            fprintf(stderr, "\033[0;32m[LIT] Literal string: %s\033[0m\n", (yyvsp[0].str));
        }
#line 1947 "parser_minionese.tab.c"
    break;

  case 116: /* literal: TOK_LIT_TRUE  */
#line 625 "parser_minionese.y"
        {
            fprintf(stderr, "\033[0;32m[LIT] Literal true (bananana)\033[0m\n");
        }
#line 1955 "parser_minionese.tab.c"
    break;

  case 117: /* literal: TOK_LIT_FALSE  */
#line 629 "parser_minionese.y"
        {
            fprintf(stderr, "\033[0;32m[LIT] Literal false (bananonina)\033[0m\n");
        }
#line 1963 "parser_minionese.tab.c"
    break;

  case 118: /* literal: TOK_LIT_NULL  */
#line 633 "parser_minionese.y"
        {
            fprintf(stderr, "\033[0;32m[LIT] Literal null (noo)\033[0m\n");
        }
#line 1971 "parser_minionese.tab.c"
    break;


#line 1975 "parser_minionese.tab.c"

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

#line 646 "parser_minionese.y"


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
