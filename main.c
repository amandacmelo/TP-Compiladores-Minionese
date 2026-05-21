#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "tokens.h"
#include "tabela.h"

// Variável global da tabela (definida em tabela.c)
extern TabelaHash *escopo_atual;

// ======================================= PROCESSAMENTO DE TOKENS =======================================
// Recebe o array de tokens vindo do Flex e popula a tabela de símbolos

void processar_tokens(Token *tokens, int num_tokens) {
    int i = 0;

    printf("\n--- Processando Tokens ---\n");

    while (i < num_tokens && tokens[i].tipo != TOKEN_EOF) {
        Token atual = tokens[i];

        // Declaração: "para tu TIPO IDENTIFICADOR"
        if (strcmp(atual.lexema, "para tu") == 0 && i + 2 < num_tokens) {
            Token tipo_token = tokens[i + 1];
            Token nome_token = tokens[i + 2];

            CategoriaSimbolo tipo = palavra_para_tipo(tipo_token.lexema);

            if (tipo != TIPO_INVALIDO &&
                tabela_declarar(escopo_atual, nome_token.lexema, tipo, atual.linha) == 0) {
                printf("✓ Declarado: %s (%s)\n", nome_token.lexema, enum_para_tipo(tipo));
            } else {
                printf("✗ Erro ao declarar: %s\n", nome_token.lexema);
            }
            i += 3;
        }

        // Atribuição: "IDENTIFICADOR muack VALOR"
        else if (atual.tipo == TOKEN_IDENTIFICADOR &&
                 i + 2 < num_tokens &&
                 strcmp(tokens[i + 1].lexema, "muack") == 0) {

            Token nome_token  = tokens[i];
            Token valor_token = tokens[i + 2];
            void *valor = NULL;

            if (valor_token.tipo == TOKEN_NUMERO) {
                if (strchr(valor_token.lexema, '.') != NULL) {
                    double *v = malloc(sizeof(double));
                    *v = atof(valor_token.lexema);
                    valor = v;
                } else {
                    int *v = malloc(sizeof(int));
                    *v = atoi(valor_token.lexema);
                    valor = v;
                }
            } else if (valor_token.tipo == TOKEN_STRING) {
                valor = valor_token.lexema;
            } else if (valor_token.tipo == TOKEN_PALAVRA) {
                if (strcmp(valor_token.lexema, "bananana") == 0) {
                    char *v = malloc(sizeof(char)); *v = 1; valor = v;
                } else if (strcmp(valor_token.lexema, "bananonina") == 0) {
                    char *v = malloc(sizeof(char)); *v = 0; valor = v;
                } else if (strcmp(valor_token.lexema, "noo") == 0) {
                    valor = NULL;
                }
            }

            if (tabela_atribuir(escopo_atual, nome_token.lexema, valor) == 0) {
                printf("✓ Atribuido: %s = %s\n", nome_token.lexema, valor_token.lexema);
            } else {
                printf("✗ Erro ao atribuir: %s\n", nome_token.lexema);
            }
            i += 3;
        }

        // Abre bloco: ":("
        else if (strcmp(atual.lexema, ":(") == 0) {
            criar_novo_escopo();
            printf("✓ Abre novo escopo\n");
            i++;
        }

        // Fecha bloco: ":)"
        else if (strcmp(atual.lexema, ":)") == 0) {
            finalizar_escopo();
            printf("✓ Fecha escopo\n");
            i++;
        }

        else {
            i++;
        }
    }
}

// ======================================= MAIN =======================================
// Quando o Flex estiver integrado, substituir o array de tokens abaixo
// pela chamada ao scanner: Token *tokens = scanner_token(argv[1], &num_tokens);

int main(void) {
    printf("╔════════════════════════════════════════════════════════════════╗\n");
    printf("║        COMPILADOR MINIONESE - Analisador Semântico            ║\n");
    printf("╚════════════════════════════════════════════════════════════════╝\n");

    iniciar_escopo_global();
    printf("✓ Escopo global inicializado\n");

    // TODO: substituir por tokens vindos do Flex
    Token tokens[] = {
        {TOKEN_PALAVRA,       "para tu",   TIPO_INVALIDO,  1,  0},
        {TOKEN_PALAVRA,       "stuart",    TIPO_STUART,    1,  8},
        {TOKEN_IDENTIFICADOR, "x",         TIPO_INVALIDO,  1, 15},

        {TOKEN_IDENTIFICADOR, "x",         TIPO_INVALIDO,  2,  0},
        {TOKEN_PALAVRA,       "muack",     TIPO_INVALIDO,  2,  2},
        {TOKEN_NUMERO,        "42",        TIPO_INVALIDO,  2,  8},

        {TOKEN_PALAVRA,       "para tu",   TIPO_INVALIDO,  3,  0},
        {TOKEN_PALAVRA,       "kevin",     TIPO_KEVIN,     3,  8},
        {TOKEN_IDENTIFICADOR, "y",         TIPO_INVALIDO,  3, 15},

        {TOKEN_IDENTIFICADOR, "y",         TIPO_INVALIDO,  4,  0},
        {TOKEN_PALAVRA,       "muack",     TIPO_INVALIDO,  4,  2},
        {TOKEN_NUMERO,        "100",       TIPO_INVALIDO,  4,  8},

        {TOKEN_PALAVRA,       ":(",        TIPO_INVALIDO,  5,  0},

        {TOKEN_PALAVRA,       "para tu",   TIPO_INVALIDO,  6,  4},
        {TOKEN_PALAVRA,       "blablabla", TIPO_BLABLABLA, 6, 13},
        {TOKEN_IDENTIFICADOR, "nome",      TIPO_INVALIDO,  6, 24},

        {TOKEN_IDENTIFICADOR, "nome",      TIPO_INVALIDO,  7,  4},
        {TOKEN_PALAVRA,       "muack",     TIPO_INVALIDO,  7,  9},
        {TOKEN_STRING,        "Banana",    TIPO_INVALIDO,  7, 15},

        {TOKEN_PALAVRA,       ":)",        TIPO_INVALIDO,  8,  0},

        {TOKEN_EOF,           "",          TIPO_INVALIDO,  0,  0}
    };

    int num_tokens = sizeof(tokens) / sizeof(Token);
    processar_tokens(tokens, num_tokens);

    // Exibe tabela de símbolos
    tabela_imprimir(escopo_atual);

    // Libera memória
    printf("\n✓ Liberando memória...\n");
    tabela_liberar(escopo_atual);
    free(escopo_atual);

    printf("\n╔════════════════════════════════════════════════════════════════╗\n");
    printf("║              ✓ Compilação concluída com sucesso               ║\n");
    printf("╚════════════════════════════════════════════════════════════════╝\n");

    return 0;
}