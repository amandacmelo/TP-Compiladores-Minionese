/* A Bison parser, made by GNU Bison 3.8.2.  */

/* Bison interface for Yacc-like parsers in C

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

/* DO NOT RELY ON FEATURES THAT ARE NOT DOCUMENTED in the manual,
   especially those whose name start with YY_ or yy_.  They are
   private implementation details that can be changed or removed.  */

#ifndef YY_YY_ANALISESINTATICA_PARSER_MINIONESE_TAB_H_INCLUDED
# define YY_YY_ANALISESINTATICA_PARSER_MINIONESE_TAB_H_INCLUDED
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
    TOK_KW_MAIN = 279,             /* TOK_KW_MAIN  */
    TOK_KW_BREAK = 280,            /* TOK_KW_BREAK  */
    TOK_KW_FUNC_DECL = 281,        /* TOK_KW_FUNC_DECL  */
    TOK_KW_PARAM = 282,            /* TOK_KW_PARAM  */
    TOK_KW_RETURN = 283,           /* TOK_KW_RETURN  */
    TOK_KW_CALL = 284,             /* TOK_KW_CALL  */
    TOK_KW_IF = 285,               /* TOK_KW_IF  */
    TOK_KW_ELIF = 286,             /* TOK_KW_ELIF  */
    TOK_KW_ELSE = 287,             /* TOK_KW_ELSE  */
    TOK_KW_WHILE = 288,            /* TOK_KW_WHILE  */
    TOK_KW_FOR = 289,              /* TOK_KW_FOR  */
    TOK_KW_FOREACH = 290,          /* TOK_KW_FOREACH  */
    TOK_OP_ADD = 291,              /* TOK_OP_ADD  */
    TOK_OP_SUB = 292,              /* TOK_OP_SUB  */
    TOK_OP_MUL = 293,              /* TOK_OP_MUL  */
    TOK_OP_DIV = 294,              /* TOK_OP_DIV  */
    TOK_OP_POW = 295,              /* TOK_OP_POW  */
    TOK_OP_MOD = 296,              /* TOK_OP_MOD  */
    TOK_OP_AND = 297,              /* TOK_OP_AND  */
    TOK_OP_OR = 298,               /* TOK_OP_OR  */
    TOK_OP_NOT = 299,              /* TOK_OP_NOT  */
    TOK_OP_GT = 300,               /* TOK_OP_GT  */
    TOK_OP_LT = 301,               /* TOK_OP_LT  */
    TOK_OP_EQ = 302,               /* TOK_OP_EQ  */
    TOK_OP_NEQ = 303,              /* TOK_OP_NEQ  */
    TOK_OP_GTE = 304,              /* TOK_OP_GTE  */
    TOK_OP_LTE = 305,              /* TOK_OP_LTE  */
    TOK_OP_IN = 306,               /* TOK_OP_IN  */
    TOK_OP_INC = 307,              /* TOK_OP_INC  */
    TOK_OP_DEC = 308,              /* TOK_OP_DEC  */
    TOK_BLOCK_OPEN = 309,          /* TOK_BLOCK_OPEN  */
    TOK_BLOCK_CLOSE = 310,         /* TOK_BLOCK_CLOSE  */
    TOK_STMT_END = 311,            /* TOK_STMT_END  */
    TOK_SEP = 312,                 /* TOK_SEP  */
    TOK_PAREN_OPEN = 313,          /* TOK_PAREN_OPEN  */
    TOK_PAREN_CLOSE = 314,         /* TOK_PAREN_CLOSE  */
    TOK_PIPE = 315,                /* TOK_PIPE  */
    TOK_BRACKET_OPEN = 316,        /* TOK_BRACKET_OPEN  */
    TOK_BRACKET_CLOSE = 317,       /* TOK_BRACKET_CLOSE  */
    TOK_DOT = 318,                 /* TOK_DOT  */
    UMINUS = 319,                  /* UMINUS  */
    UPLUS = 320                    /* UPLUS  */
  };
  typedef enum yytokentype yytoken_kind_t;
#endif

/* Value type.  */
#if ! defined YYSTYPE && ! defined YYSTYPE_IS_DECLARED
union YYSTYPE
{
#line 475 "AnaliseSintatica/parser_minionese.y"

    char lugar[LUGAR_MAX];
    struct {
        char lbl_inicio[LUGAR_MAX];
        char lbl_fim[LUGAR_MAX];
        char idx_temp[LUGAR_MAX];
    } loop_ctx;
    char             *str;
    int               ival;
    double            dval;
    CategoriaSimbolo  cat;
    struct ValSem_s   val;

#line 143 "AnaliseSintatica/parser_minionese.tab.h"

};
typedef union YYSTYPE YYSTYPE;
# define YYSTYPE_IS_TRIVIAL 1
# define YYSTYPE_IS_DECLARED 1
#endif


extern YYSTYPE yylval;


int yyparse (void);


#endif /* !YY_YY_ANALISESINTATICA_PARSER_MINIONESE_TAB_H_INCLUDED  */
