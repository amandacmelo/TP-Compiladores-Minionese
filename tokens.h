#ifndef TOKENS_H
#define TOKENS_H

/* tokens.h — Definição de tokens para o analisador léxico (Flex)
 * Linguagem: Minionese
 *
 * Os nomes de token (KW_DECL, TYPE_INT, …) são os que o .l original já emite.
 * O campo `categoria` só é preenchido quando o token representa um tipo da
 * linguagem (stuart, kevin, gelato, …).
 */

#include "tipo.h"
#include <string.h>

/* ── Classificação genérica do token ─────────────────────────────────── */
typedef enum {
    TOKEN_PALAVRA,        /* palavras-chave, operadores, delimitadores    */
    TOKEN_IDENTIFICADOR,  /* [a-zA-Z_][a-zA-Z0-9_]*  (emitido como "ID") */
    TOKEN_NUMERO,         /* LIT_INT ou LIT_FLOAT                         */
    TOKEN_STRING,         /* LIT_STRING                                   */
    TOKEN_EOF,
    TOKEN_INVALIDO
} TipoToken;

/* ── Estrutura de token preenchida pelo scanner ───────────────────────── */
typedef struct {
    TipoToken        tipo;      /* classificação genérica acima           */
    char            *lexema;    /* texto original (cópia, sempre liberável)*/
    CategoriaSimbolo categoria; /* preenchido p/ tipos primitivos e struct */
    int              linha;
    int              coluna;
} Token;

/* ── Helpers ─────────────────────────────────────────────────────────── */

/* Recebe o LEXEMA (palavra da linguagem) e retorna a CategoriaSimbolo.
 * Usado em processar_tokens() para interpretar o token de tipo. */
static inline CategoriaSimbolo palavra_para_tipo(const char *lexema) {
    if (!lexema) return TIPO_INVALIDO;
    if (strcmp(lexema, "stuart")    == 0) return TIPO_STUART;
    if (strcmp(lexema, "kevin")     == 0) return TIPO_KEVIN;
    if (strcmp(lexema, "bob")       == 0) return TIPO_BOB;
    if (strcmp(lexema, "wii")       == 0) return TIPO_WII;
    if (strcmp(lexema, "wiiii")     == 0) return TIPO_WIIII;
    if (strcmp(lexema, "moodi")     == 0) return TIPO_MOODI;
    if (strcmp(lexema, "blablabla") == 0) return TIPO_BLABLABLA;
    return TIPO_INVALIDO;
}

#endif /* TOKENS_H */