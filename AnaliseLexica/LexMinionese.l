%{
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "tokens.h"
#include "AnaliseSintatica/valsem.h"
#include "AnaliseSintatica/parser_minionese.tab.h"

int coluna = 1;
int num_tokens = 0;

static int emitir_token(int tok) { num_tokens++; return tok; }

static char *dup_lex(void) {
    char *s = malloc(yyleng + 1);
    if (!s) { fprintf(stderr, "[FATAL] sem memoria\n"); exit(1); }
    memcpy(s, yytext, yyleng);
    s[yyleng] = '\0';
    return s;
}

void erro_lexico(const char *lexema) {
    char msg[256];
    snprintf(msg, sizeof(msg), "simbolo nao reconhecido '%s'", lexema);
    fprintf(stderr,
        "\033[1;31m[ERRO LEXICO] Linha %d, Coluna %d: %s\033[0m\n",
        yylineno, coluna, msg);
    registrar_erro_lexico(yylineno, msg);
}
%}

%option noyywrap
%option yylineno
%option nounput

DIGIT   [0-9]
INT     {DIGIT}+
FLOAT   {DIGIT}+"."{DIGIT}+
ID      [a-zA-Z_][a-zA-Z0-9_]*
STR     \"[^\"]*\"
WS      [ \t\r]+

%%

\n                  { coluna = 1; }
{WS}                { coluna += yyleng; }

"plano secreto |"   {
    coluna += yyleng;
    int c;
    while ((c = input()) != 0 && c != EOF && c != '|') {
        if (c == '\n') coluna = 1;
        else           coluna++;
    }
    if (c == '|') coluna++;
    else {
        fprintf(stderr,
            "\033[1;31m[ERRO LEXICO] Linha %d: comentario nao fechado\033[0m\n", yylineno);
        registrar_erro_lexico(yylineno, "comentario nao fechado");
    }
}

"para tu"           { coluna += yyleng; return emitir_token(TOK_KW_DECL);     }
"pwede na"          { coluna += yyleng; return emitir_token(TOK_KW_WHILE);    }
"el macho"          { coluna += yyleng; return emitir_token(TOK_OP_GTE);      }

"stuart"            { coluna += yyleng; return emitir_token(TOK_TYPE_INT);    }
"kevin"             { coluna += yyleng; return emitir_token(TOK_TYPE_LONG);   }
"bob"               { coluna += yyleng; return emitir_token(TOK_TYPE_SHORT);  }
"wii"               { coluna += yyleng; return emitir_token(TOK_TYPE_FLOAT);  }
"wiiii"             { coluna += yyleng; return emitir_token(TOK_TYPE_DOUBLE); }
"moodi"             { coluna += yyleng; return emitir_token(TOK_TYPE_BOOL);   }
"blablabla"         { coluna += yyleng; return emitir_token(TOK_TYPE_STRING); }

"bananana"          { coluna += yyleng; return emitir_token(TOK_LIT_TRUE);    }
"bananonina"        { coluna += yyleng; return emitir_token(TOK_LIT_FALSE);   }
"noo"               { coluna += yyleng; return emitir_token(TOK_LIT_NULL);    }

"muack"             { coluna += yyleng; return emitir_token(TOK_KW_ASSIGN);   }
"tropa"             { coluna += yyleng; return emitir_token(TOK_KW_ARRAY);    }
"madama"            { coluna += yyleng; return emitir_token(TOK_KW_TYPEDEF);  }
"gelato"            { coluna += yyleng; return emitir_token(TOK_KW_STRUCT);   }
"HanaDulSae"        { coluna += yyleng; return emitir_token(TOK_KW_ENUM);     }
"underwear"         { coluna += yyleng; return emitir_token(TOK_KW_CONST);    }
"missao"            { coluna += yyleng; return emitir_token(TOK_KW_MAIN);     }
"stopa"             { coluna += yyleng; return emitir_token(TOK_KW_BREAK);    }

"plano"             { coluna += yyleng; return emitir_token(TOK_KW_FUNC_DECL); }
"BORA:"              { coluna += yyleng; return emitir_token(TOK_KW_PARAM);     }
"TOMA"              { coluna += yyleng; return emitir_token(TOK_KW_RETURN);    }
"!VAMOS!"            { coluna += yyleng; return emitir_token(TOK_KW_CALL);      }

"potato?"           { coluna += yyleng; return emitir_token(TOK_KW_IF);       }
"papaya?"           { coluna += yyleng; return emitir_token(TOK_KW_ELIF);     }
"bapple"            { coluna += yyleng; return emitir_token(TOK_KW_ELSE);     }
"kampai"            { coluna += yyleng; return emitir_token(TOK_KW_FOR);      }
"whaaat"            { coluna += yyleng; return emitir_token(TOK_KW_FOREACH);  }

"masmas"            { coluna += yyleng; return emitir_token(TOK_OP_INC);      }
"minusminus"        { coluna += yyleng; return emitir_token(TOK_OP_DEC);      }

"mas"               { coluna += yyleng; return emitir_token(TOK_OP_ADD);      }
"minus"             { coluna += yyleng; return emitir_token(TOK_OP_SUB);      }
"moltiplicare"      { coluna += yyleng; return emitir_token(TOK_OP_MUL);      }
"paghahati"         { coluna += yyleng; return emitir_token(TOK_OP_DIV);      }
"potensering"       { coluna += yyleng; return emitir_token(TOK_OP_POW);      }
"resto"             { coluna += yyleng; return emitir_token(TOK_OP_MOD);      }

"et"                { coluna += yyleng; return emitir_token(TOK_OP_AND);      }
"silas"             { coluna += yyleng; return emitir_token(TOK_OP_OR);       }
"tatata"            { coluna += yyleng; return emitir_token(TOK_OP_NOT);      }

"vector"            { coluna += yyleng; return emitir_token(TOK_OP_GT);       }
"agnes"             { coluna += yyleng; return emitir_token(TOK_OP_LT);       }
"margo"             { coluna += yyleng; return emitir_token(TOK_OP_EQ);       }
"edith"             { coluna += yyleng; return emitir_token(TOK_OP_NEQ);      }
"fluffy"            { coluna += yyleng; return emitir_token(TOK_OP_LTE);      }
"em"                { coluna += yyleng; return emitir_token(TOK_OP_IN);       }

":)"                { coluna += yyleng; return emitir_token(TOK_BLOCK_OPEN);   }
":("                { coluna += yyleng; return emitir_token(TOK_BLOCK_CLOSE);  }
","                 { coluna += yyleng; return emitir_token(TOK_STMT_END);     }
"&"                 { coluna += yyleng; return emitir_token(TOK_SEP);          }
"<"                 { coluna += yyleng; return emitir_token(TOK_PAREN_OPEN);   }
">"                 { coluna += yyleng; return emitir_token(TOK_PAREN_CLOSE);  }
"|"                 { coluna += yyleng; return emitir_token(TOK_PIPE);         }
"["                 { coluna += yyleng; return emitir_token(TOK_BRACKET_OPEN); }
"]"                 { coluna += yyleng; return emitir_token(TOK_BRACKET_CLOSE);}
"."                 { coluna += yyleng; return emitir_token(TOK_DOT);          }

{FLOAT}             { coluna += yyleng; yylval.str = dup_lex(); return emitir_token(TOK_LIT_FLOAT);  }
{INT}               { coluna += yyleng; yylval.str = dup_lex(); return emitir_token(TOK_LIT_INT);    }
{STR}  {
    coluna += yyleng;
    /* remove as aspas: copia yytext+1 com tamanho yyleng-2 */
    char *s = malloc(yyleng - 1);
    strncpy(s, yytext + 1, yyleng - 2);
    s[yyleng - 2] = '\0';
    yylval.str = s;
    return emitir_token(TOK_LIT_STRING);
}

{ID}                { coluna += yyleng; yylval.str = dup_lex(); return emitir_token(TOK_ID);         }

.                   {
    unsigned char c = (unsigned char) yytext[0];
    if ((c & 0xC0) != 0x80) erro_lexico(yytext);
    coluna += yyleng;
}

%%




