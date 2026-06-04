%{
/*
 *
 * Compilar:
 *   flex minionese.l
 *   cc lex.yy.c -o minionese -lfl
 *
 * Usar:
 *   ./minionese < programa.gru
 */

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

int linha = 1;
int coluna = 1;

void imprime_token(const char *token, const char *lexema) {
    static int proxima_cor = 0;
    const char *cores[] = {"\x1b[33m", "\x1b[34m"};

    (void)token;
    printf("%s%s\x1b[0m", cores[proxima_cor], lexema);
    proxima_cor = 1 - proxima_cor;
}

void erro_lexico(const char *lexema) {
    fprintf(stderr, "[ERRO LÉXICO] Linha %d, Coluna %d: símbolo não reconhecido '%s'\n",
            linha, coluna, lexema);
}
%}

%option noyywrap
%option yylineno


/* Definições (macros) */

DIGIT       [0-9]
INT         [+-]?{DIGIT}+
FLOAT       [+-]?{DIGIT}+"."{DIGIT}+
ID          [a-zA-Z_][a-zA-Z0-9_]*
STR         \"[^\"]*\"
WS          [ \t\r]+
NEWLINE     \n
PIPE        \|

%%

    /* Espaços e quebras de linha */

\n              { printf("\n"); linha++; coluna = 1; }
{WS}            { fwrite(yytext, 1, yyleng, stdout); coluna += yyleng; }

    /* Comentários */

"plano secreto "{PIPE} {
    coluna += yyleng;
    {
        int c;
        while ((c = input()) != 0 && c != EOF && c != '|') {
            if (c == '\n') {
                linha++;
                coluna = 1;
            } else {
                coluna++;
            }
        }

        if (c == '|') {
            coluna++;
        } else {
            fprintf(stderr, "[ERRO LÉXICO] Linha %d, Coluna %d: comentário não fechado\n", linha, coluna);
        }
    }
}



    /* Devem vir ANTES das regras de identificador */
"para tu"           { coluna += yyleng; imprime_token("KW_DECL",    yytext); }
"me want banana"    { coluna += yyleng; imprime_token("KW_INPUT",   yytext); }
"pwede na"          { coluna += yyleng; imprime_token("KW_WHILE",   yytext); }
"el macho"          { coluna += yyleng; imprime_token("OP_GTE",     yytext); }

    /* Tipos primitivos */

"stuart"            { coluna += yyleng; imprime_token("TYPE_INT",    yytext); }
"kevin"             { coluna += yyleng; imprime_token("TYPE_LONG",   yytext); }
"bob"               { coluna += yyleng; imprime_token("TYPE_SHORT",  yytext); }
"wii"               { coluna += yyleng; imprime_token("TYPE_FLOAT",  yytext); }
"wiiii"             { coluna += yyleng; imprime_token("TYPE_DOUBLE", yytext); }
"moodi"             { coluna += yyleng; imprime_token("TYPE_BOOL",   yytext); }
"blablabla"         { coluna += yyleng; imprime_token("TYPE_STRING", yytext); }


    /* Literais booleanos e nulo */

"bananana"          { coluna += yyleng; imprime_token("LIT_TRUE",  yytext); }
"bananonina"        { coluna += yyleng; imprime_token("LIT_FALSE", yytext); }
"noo"               { coluna += yyleng; imprime_token("LIT_NULL",  yytext); }


    /* Palavras-chave de estrutura e controle */

"muack"             { coluna += yyleng; imprime_token("KW_ASSIGN",    yytext); }
"speyda"            { coluna += yyleng; imprime_token("KW_PRINT",     yytext); }
"tropa"             { coluna += yyleng; imprime_token("KW_ARRAY",     yytext); }
"madama"            { coluna += yyleng; imprime_token("KW_TYPEDEF",   yytext); }
"gelato"            { coluna += yyleng; imprime_token("KW_STRUCT",    yytext); }
"HanaDulSae"        { coluna += yyleng; imprime_token("KW_ENUM",      yytext); }
"underwear"         { coluna += yyleng; imprime_token("KW_CONST",     yytext); }
"missao"            { coluna += yyleng; imprime_token("KW_MAIN",      yytext); }
"stopa"             { coluna += yyleng; imprime_token("KW_BREAK",     yytext); }


    /* Funções */


"plano"             { coluna += yyleng; imprime_token("KW_FUNC_DECL", yytext); }
"BORA"              { coluna += yyleng; imprime_token("KW_PARAM",     yytext); }
"TOMA"              { coluna += yyleng; imprime_token("KW_RETURN",    yytext); }
"!VAMOS!"           { coluna += yyleng; imprime_token("KW_CALL",      yytext); }


    /* Condicionais */


"potato?"           { coluna += yyleng; imprime_token("KW_IF",    yytext); }
"papaya?"           { coluna += yyleng; imprime_token("KW_ELIF",  yytext); }
"bapple"            { coluna += yyleng; imprime_token("KW_ELSE",  yytext); }


    /* Repetição */

"kampai"            { coluna += yyleng; imprime_token("KW_FOR",     yytext); }
"whaaat"            { coluna += yyleng; imprime_token("KW_FOREACH", yytext); }

    /* Operadores unários */

"masmas"            { coluna += yyleng; imprime_token("OP_INC", yytext); }
"minusminus"        { coluna += yyleng; imprime_token("OP_DEC", yytext); }

    /* Operadores aritméticos */

"mas"               { coluna += yyleng; imprime_token("OP_ADD", yytext); }
"minus"             { coluna += yyleng; imprime_token("OP_SUB", yytext); }
"moltiplicare"      { coluna += yyleng; imprime_token("OP_MUL", yytext); }
"paghahati"         { coluna += yyleng; imprime_token("OP_DIV", yytext); }
"potensering"       { coluna += yyleng; imprime_token("OP_POW", yytext); }
"resto"             { coluna += yyleng; imprime_token("OP_MOD", yytext); }

    /* Operadores lógicos */

"et"                { coluna += yyleng; imprime_token("OP_AND", yytext); }
"silas"             { coluna += yyleng; imprime_token("OP_OR",  yytext); }
"tatata"            { coluna += yyleng; imprime_token("OP_NOT", yytext); }


    /* Operadores relacionais */


"vector"            { coluna += yyleng; imprime_token("OP_GT",  yytext); }
"agnes"             { coluna += yyleng; imprime_token("OP_LT",  yytext); }
"margo"             { coluna += yyleng; imprime_token("OP_EQ",  yytext); }
"edith"             { coluna += yyleng; imprime_token("OP_NEQ", yytext); }
"fluffy"            { coluna += yyleng; imprime_token("OP_LTE", yytext); }
"em"                { coluna += yyleng; imprime_token("OP_IN",  yytext); }

    /* Delimitadores e separadores */

":)"                { coluna += yyleng; imprime_token("BLOCK_OPEN",   yytext); }
":("                { coluna += yyleng; imprime_token("BLOCK_CLOSE",  yytext); }
","                 { coluna += yyleng; imprime_token("STMT_END",     yytext); }
"&"                 { coluna += yyleng; imprime_token("SEP",          yytext); }
"<"                 { coluna += yyleng; imprime_token("PAREN_OPEN",   yytext); }
">"                 { coluna += yyleng; imprime_token("PAREN_CLOSE",  yytext); }
"|"                 { coluna += yyleng; imprime_token("PIPE",         yytext); }
"["                 { coluna += yyleng; imprime_token("BRACKET_OPEN", yytext); }
"]"                 { coluna += yyleng; imprime_token("BRACKET_CLOSE",yytext); }


    /* Literais numéricos */


{FLOAT}             { coluna += yyleng; imprime_token("LIT_FLOAT",  yytext); }
{INT}               { coluna += yyleng; imprime_token("LIT_INT",    yytext); }



    /* Literal string (entre aspas duplas) */
{STR}               { coluna += yyleng; imprime_token("LIT_STRING", yytext); }


    /* Identificadores */

{ID}                 { coluna += yyleng; imprime_token("ID", yytext); }


    /* Qualquer outro caractere: erro léxico */

.                   {
    unsigned char c = (unsigned char) yytext[0];
    /* Se for byte de continuação UTF-8 (10xxxxxx),
       não reportar novamente: já foi reportado
       pelo byte líder que o precedeu. */
    if ((c & 0xC0) == 0x80) {
        coluna += yyleng;
    } else {
        erro_lexico(yytext);
        coluna += yyleng;
    }
}

%%

int main(int argc, char **argv) {
    if (argc > 1) {
        FILE *f = fopen(argv[1], "r");
        if (!f) {
            fprintf(stderr, "Erro: não foi possível abrir o arquivo '%s'\n", argv[1]);
            return 1;
        }
        yyin = f;
    }

    yylex();

    if (argc > 1) fclose(yyin);
    return 0;
}

