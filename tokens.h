#ifndef TOKENS_H
#define TOKENS_H

// tokens.h — Definição de tokens para o analisador léxico (Flex)
// Linguagem: Minionese

#include "tipo.h"
#include "string.h"

// ======================================= TIPOS DE TOKEN =======================================

typedef enum {
    TOKEN_PALAVRA,        // Palavras-chave: "para tu", "muack", "underwear", ":(", ":)"
    TOKEN_IDENTIFICADOR,  // [a-zA-Z_][a-zA-Z0-9_]*
    TOKEN_NUMERO,         // [0-9]+ ou [0-9]+\.[0-9]+
    TOKEN_STRING,         // "..."
    TOKEN_EOF,
    TOKEN_INVALIDO
} TipoToken;

// ======================================= ESTRUTURA DE TOKEN =======================================
// O Flex preencherá: tipo e lexema
// categoria só é preenchida quando o lexema for um nome de tipo (stuart, kevin, etc)

typedef struct {
    TipoToken        tipo;       // Classificação do token
    char            *lexema;     // Conteúdo bruto (ex: "x", "42", "stuart", "muack")
    CategoriaSimbolo categoria;  // Preenchido pelo Flex quando for um tipo primitivo
    int              linha;      // Linha no código-fonte
    int              coluna;     // Coluna no código-fonte
} Token;

// ======================================= CONVERSÃO PALAVRA → TIPO =======================================
// Recebe o lexema de um token e retorna a CategoriaSimbolo correspondente
// Retorna TIPO_INVALIDO se o lexema não for um tipo da linguagem

static inline CategoriaSimbolo palavra_para_tipo(const char *palavra) {
    if (!palavra) return TIPO_INVALIDO;

    if (strcmp(palavra, "stuart")    == 0) return TIPO_STUART;
    if (strcmp(palavra, "kevin")     == 0) return TIPO_KEVIN;
    if (strcmp(palavra, "bob")       == 0) return TIPO_BOB;
    if (strcmp(palavra, "wii")       == 0) return TIPO_WII;
    if (strcmp(palavra, "wiiii")     == 0) return TIPO_WIIII;
    if (strcmp(palavra, "moodi")     == 0) return TIPO_MOODI;
    if (strcmp(palavra, "blablabla") == 0) return TIPO_BLABLABLA;

    return TIPO_INVALIDO;
}

#endif /* TOKENS_H */