#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "tokens.h"
#include "tabela.h"

/* Declaradas no bloco %{ %} do LexMinionese.l (gerado pelo Flex como lex.yy.c) */
Token *scanner_tokenizar(const char *caminho, int *n_out);
void   scanner_liberar  (Token *tokens, int n);

/* Variável global da tabela (definida em tabela.c) */
extern TabelaHash *escopo_atual;


// ======================================= PROCESSAMENTO DE TOKENS =======================================

void processar_tokens(Token *tokens, int num_tokens) {
    int i = 0;
    printf("\n--- Processando Tokens ---\n");

    while (i < num_tokens && tokens[i].tipo != TOKEN_EOF) {
        Token atual = tokens[i];

        /* ── "para tu TIPO IDENTIFICADOR" ───────────────────────────── */
        if (strcmp(atual.lexema, "para tu") == 0 && i + 2 < num_tokens) {
            Token tipo_tok = tokens[i + 1];
            Token nome_tok = tokens[i + 2];

            /* categoria já vem preenchida pelo scanner para tipos primitivos */
            CategoriaSimbolo tipo = (tipo_tok.categoria != TIPO_INVALIDO)
                                    ? tipo_tok.categoria
                                    : palavra_para_tipo(tipo_tok.lexema);

            if (tipo != TIPO_INVALIDO &&
                tabela_declarar(escopo_atual, nome_tok.lexema, tipo, atual.linha) == 0) {
                printf("✓ Declarado: %s (%s)\n", nome_tok.lexema, enum_para_tipo(tipo));
            } else {
                printf("✗ Erro ao declarar: %s\n", nome_tok.lexema);
            }
            i += 3;

        /* ── "IDENTIFICADOR muack VALOR" ─────────────────────────────── */
        } else if (atual.tipo == TOKEN_IDENTIFICADOR &&
                   i + 2 < num_tokens &&
                   strcmp(tokens[i + 1].lexema, "muack") == 0) {

            Token nome_tok  = tokens[i];
            Token valor_tok = tokens[i + 2];
            void *valor = NULL;

            if (valor_tok.tipo == TOKEN_NUMERO) {
                if (strchr(valor_tok.lexema, '.') != NULL) {
                    double *v = malloc(sizeof(double)); *v = atof(valor_tok.lexema); valor = v;
                } else {
                    int    *v = malloc(sizeof(int));    *v = atoi(valor_tok.lexema); valor = v;
                }
            } else if (valor_tok.tipo == TOKEN_STRING) {
                valor = valor_tok.lexema;   /* ponteiro direto; tabela faz cópia */
            } else if (valor_tok.tipo == TOKEN_PALAVRA) {
                if      (strcmp(valor_tok.lexema, "bananana")  == 0) { char *v = malloc(1); *v = 1; valor = v; }
                else if (strcmp(valor_tok.lexema, "bananonina") == 0) { char *v = malloc(1); *v = 0; valor = v; }
                /* "noo" → valor permanece NULL (tabela_atribuir trata como nulo explícito) */
            }

            int r = tabela_atribuir(escopo_atual, nome_tok.lexema, valor);
            if (r == 0) printf("✓ Atribuido: %s = %s\n", nome_tok.lexema, valor_tok.lexema);
            else        printf("✗ Erro ao atribuir: %s (código %d)\n", nome_tok.lexema, r);

            /* libera temporário numérico (string pertence ao buffer do scanner) */
            if (valor_tok.tipo == TOKEN_NUMERO) free(valor);
            if (valor_tok.tipo == TOKEN_PALAVRA &&
                (strcmp(valor_tok.lexema, "bananana") == 0 ||
                 strcmp(valor_tok.lexema, "bananonina") == 0)) free(valor);

            i += 3;

        /* ── Abre bloco ":(" ─────────────────────────────────────────── */
        } else if (strcmp(atual.lexema, ":(") == 0) {
            criar_novo_escopo();
            printf("✓ Abre novo escopo\n");
            i++;

        /* ── Fecha bloco ":)" ────────────────────────────────────────── */
        } else if (strcmp(atual.lexema, ":)") == 0) {
            finalizar_escopo();
            printf("✓ Fecha escopo\n");
            i++;

        } else {
            i++;
        }
    }
}


// ======================================= MAIN =======================================

int main(int argc, char **argv) {
    printf("╔════════════════════════════════════════════════════════════════╗\n");
    printf("║        COMPILADOR MINIONESE - Analisador Semântico            ║\n");
    printf("╚════════════════════════════════════════════════════════════════╝\n");

    if (argc < 2) {
        fprintf(stderr, "Uso: %s <arquivo.min>\n", argv[0]);
        return 1;
    }

    /* 1. Escopo global */
    iniciar_escopo_global();
    printf("✓ Escopo global inicializado\n");

    /* 2. Tokeniza via Flex */
    int num_tokens = 0;
    Token *tokens = scanner_tokenizar(argv[1], &num_tokens);
    if (!tokens) return 1;
    printf("✓ Tokenizados %d tokens de '%s'\n", num_tokens - 1, argv[1]);

    /* 3. Processa → popula tabela de símbolos */
    processar_tokens(tokens, num_tokens);

    /* 4. Exibe tabela */
    tabela_imprimir(escopo_atual);

    /* 5. Libera tudo */
    printf("\n✓ Liberando memória...\n");
    scanner_liberar(tokens, num_tokens);
    tabela_liberar(escopo_atual);
    free(escopo_atual);

    printf("\n╔════════════════════════════════════════════════════════════════╗\n");
    printf("║              ✓ Compilação concluída com sucesso               ║\n");
    printf("╚════════════════════════════════════════════════════════════════╝\n");
    return 0;
}