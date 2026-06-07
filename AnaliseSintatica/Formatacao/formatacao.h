#ifndef FORMATACAO_H
#define FORMATACAO_H

/* Definições de cores ANSI */
#define C_KEYWORD   "\033[0;32m"         /* palavras-chave (VERDE) */
#define C_RESET     "\033[0m"
#define C_NUM       "\033[1;36m"         /* número da linha (ciano negrito) */
#define C_BAR       "\033[0;38;5;213m"   /* separador | (ROSA) */
#define C_LINE      "\033[0;37m"         /* conteúdo normal (branco/cinza) */
#define C_ERR       "\033[1;31m"         /* erro (vermelho) */
#define C_TYPE      "\033[1;33m"         /* tipos (AMARELO) */
#define C_STRING    "\033[0m"            /* strings (sem cor) */
#define C_NUMBER    "\033[0;36m"         /* números (ciano) */
#define C_COMMENT   "\033[0;90m"         /* comentários (cinza escuro) */
#define C_OPERATOR  "\033[0;38;5;214m"   /* operadores (LARANJA) */
#define C_IDENT     "\033[0;38;5;55m"    /* identificadores (ROXO) */
#define C_DELIMITER  "\033[1;31m"          /* delimitadores < > [ ] (VERMELHO) */

/* Funções públicas */
void set_arquivo_fonte(const char *caminho);
void imprimir_fonte_numerado(const char *caminho);
void imprimir_linha_fonte(int linha);

#endif