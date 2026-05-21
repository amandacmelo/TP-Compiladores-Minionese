%{
/*
 * LexMinionese.l — Analisador Léxico da Linguagem Minionese
 * Integrado com a Tabela de Símbolos.
 * Regras 100% intocadas; só este bloco %{ %} foi alterado.
 */

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "tokens.h"

/* yylex() é gerado pelo Flex no mesmo lex.yy.c */
extern int yylex(void);

int linha  = 1;
int coluna = 1;

/* ── Buffer dinâmico de tokens ───────────────────────────────────── */
static Token *_buf      = NULL;
static int    _buf_tam  = 0;
static int    _buf_used = 0;
static int    _modo_buffer = 0;  /* 0 = imprime (stand-alone), 1 = acumula */

static void push_token(TipoToken tipo, const char *lexema, CategoriaSimbolo cat) {
    if (_buf_used >= _buf_tam) {
        _buf_tam = _buf_tam ? _buf_tam * 2 : 64;
        _buf = realloc(_buf, _buf_tam * sizeof(Token));
        if (!_buf) { fprintf(stderr, "[FATAL] sem memória\n"); exit(1); }
    }
    Token *t    = &_buf[_buf_used++];
    t->tipo      = tipo;
    t->lexema    = strdup(lexema);
    t->categoria = cat;
    t->linha     = linha;
    t->coluna    = coluna;
}

/*
 * imprime_token() — chamada por todas as regras do .l.
 * Modo buffer: converte o nome do token para TipoToken/CategoriaSimbolo
 * e acumula no buffer. Modo normal: imprime como antes.
 */
void imprime_token(const char *token, const char *lexema) {
    if (!_modo_buffer) {
        printf("%-20s | %s\n", token, lexema);
        return;
    }

    TipoToken        tipo;
    CategoriaSimbolo cat = TIPO_INVALIDO;

    if      (strcmp(token, "ID")             == 0) tipo = TOKEN_IDENTIFICADOR;
    else if (strcmp(token, "LIT_INT")        == 0) tipo = TOKEN_NUMERO;
    else if (strcmp(token, "LIT_FLOAT")      == 0) tipo = TOKEN_NUMERO;
    else if (strcmp(token, "LIT_STRING")     == 0) tipo = TOKEN_STRING;
    else {
        tipo = TOKEN_PALAVRA;
        if      (strcmp(token, "TYPE_INT")     == 0) cat = TIPO_STUART;
        else if (strcmp(token, "TYPE_LONG")    == 0) cat = TIPO_KEVIN;
        else if (strcmp(token, "TYPE_SHORT")   == 0) cat = TIPO_BOB;
        else if (strcmp(token, "TYPE_FLOAT")   == 0) cat = TIPO_WII;
        else if (strcmp(token, "TYPE_DOUBLE")  == 0) cat = TIPO_WIIII;
        else if (strcmp(token, "TYPE_BOOL")    == 0) cat = TIPO_MOODI;
        else if (strcmp(token, "TYPE_STRING")  == 0) cat = TIPO_BLABLABLA;
        else if (strcmp(token, "KW_ARRAY")     == 0) cat = TIPO_TROPA;
        else if (strcmp(token, "KW_STRUCT")    == 0) cat = TIPO_GELATO;
        else if (strcmp(token, "KW_FUNC_DECL") == 0) cat = TIPO_FUNCAO;
        else if (strcmp(token, "KW_ENUM")      == 0) cat = TIPO_ENUM;
        else if (strcmp(token, "KW_TYPEDEF")   == 0) cat = TIPO_TYPEDEF;
        else if (strcmp(token, "KW_CONST")     == 0) cat = TIPO_CONSTANTE;
    }

    push_token(tipo, lexema, cat);
}

void erro_lexico(const char *lexema) {
    fprintf(stderr, "[ERRO LÉXICO] Linha %d, Coluna %d: símbolo não reconhecido '%s'\n",
            linha, coluna, lexema);
}

/* ── API pública chamada pelo main.c ──────────────────────────────── */

Token *scanner_tokenizar(const char *caminho, int *n_out) {
    _modo_buffer = 1;
    _buf_used    = 0;

    if (caminho) {
        FILE *f = fopen(caminho, "r");
        if (!f) {
            fprintf(stderr, "[ERRO] Não foi possível abrir '%s'\n", caminho);
            *n_out = 0;
            return NULL;
        }
        yyin = f;
    }

    yylex();

    push_token(TOKEN_EOF, "", TIPO_INVALIDO);

    if (caminho) fclose(yyin);

    _modo_buffer = 0;
    *n_out = _buf_used;
    return _buf;
}

void scanner_liberar(Token *tokens, int n) {
    for (int i = 0; i < n; i++) free(tokens[i].lexema);
    free(tokens);
    _buf = NULL; _buf_tam = 0; _buf_used = 0;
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

\n              { linha++; coluna = 1; }
{WS}            { coluna += yyleng; }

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


