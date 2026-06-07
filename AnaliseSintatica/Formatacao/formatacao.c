#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include "formatacao.h"

int num_erros = 0;
static const char *arquivo_fonte = NULL;

/* Lista de palavras-chave da linguagem Minionese */
static const char *keywords[] = {
    "para", "tu", "underwear", "tropa", "madama", "gelato", "HanaDulSae",
    "muack", "speyda", "missao", "stopa", "plano", "secreto",
    "bananana", "bananonina", "noo",
    "BORA", "TOMA", "!VAMOS!",
    "potato?", "papaya?", "bapple", "pwede", "na", "kampai", "whaaat",
    "me", "want", "banana",
    ":)", ":(",
    NULL
};

/* Operadores da linguagem (palavras que ficam LARANJA) */
static const char *operators[] = {
    "mas", "minus", "moltiplicare", "paghahati", "resto", "potensering",
    "masmas", "minusminus", "muack", "margo", "edith", "vector", "agnes",
    "el macho", "fluffy", "et", "silas", "tatata", "em", NULL
};

/* Tipos da linguagem */
static const char *types[] = {
    "stuart", "kevin", "bob", "wii", "wiiii", "moodi", "blablabla",
    NULL
};

static int is_keyword(const char *word) {
    for (int i = 0; keywords[i] != NULL; i++)
        if (strcmp(word, keywords[i]) == 0) return 1;
    return 0;
}

static int is_operator(const char *word) {
    for (int i = 0; operators[i] != NULL; i++)
        if (strcmp(word, operators[i]) == 0) return 1;
    return 0;
}

static int is_type(const char *word) {
    for (int i = 0; types[i] != NULL; i++)
        if (strcmp(word, types[i]) == 0) return 1;
    return 0;
}

static char* colorize_line(const char *line) {
    static char output[8192];
    char buffer[4096];
    char word[256];
    int i = 0, in_string = 0, in_comment = 0;
    
    strcpy(buffer, line);
    output[0] = '\0';
    
    while (buffer[i] != '\0') {
        /* Strings (sem cor) */
        if (!in_comment && buffer[i] == '"') {
            in_string = !in_string;
            strncat(output, &buffer[i], 1);
            i++;
            continue;
        }
        if (in_string) {
            strncat(output, &buffer[i], 1);
            i++;
            continue;
        }
        
        /* Comentários # e // */
        if (!in_string && !in_comment && (buffer[i] == '#' || (buffer[i] == '/' && buffer[i+1] == '/'))) {
            in_comment = 1;
            strcat(output, C_COMMENT);
            strncat(output, &buffer[i], 1);
            i++;
            continue;
        }
        
        /* Comentário visual |=== ou |--- */
        if (!in_string && !in_comment && buffer[i] == '|' && (buffer[i+1] == '=' || buffer[i+1] == '-')) {
            in_comment = 1;
            strcat(output, C_COMMENT);
            strncat(output, &buffer[i], 1);
            i++;
            continue;
        }
        
        /* Detectar comentário no formato | texto | (com espaço) */
        if (!in_string && !in_comment && buffer[i] == '|') {
            int j = i + 1;
            int has_space = 0;
            while (buffer[j] != '\0' && buffer[j] != '|') {
                if (buffer[j] == '\n') break;
                if (buffer[j] == ' ') {
                    has_space = 1;
                    break;
                }
                j++;
            }
            if (has_space && buffer[j] == '|') {
                in_comment = 1;
                strcat(output, C_COMMENT);
                strncat(output, &buffer[i], 1);
                i++;
                continue;
            }
        }
        
        if (in_comment) {
            strncat(output, &buffer[i], 1);
            i++;
            continue;
        }
        
        /* Separadores: | (pipe solitário/array), , (vírgula), & (e comercial) -> ROSA */
        if (buffer[i] == '|' || buffer[i] == ',' || buffer[i] == '&') {
            strcat(output, C_BAR);
            strncat(output, &buffer[i], 1);
            strcat(output, C_RESET);
            i++;
            continue;
        }
        
        /* Delimitadores de bloco :) e :( */
        if (buffer[i] == ':' && buffer[i+1] == ')') {
            strcat(output, C_DELIMITER);
            strcat(output, ":)");
            strcat(output, C_RESET);
            i += 2;
            continue;
        }
        if (buffer[i] == ':' && buffer[i+1] == '(') {
            strcat(output, C_DELIMITER);
            strcat(output, ":(");
            strcat(output, C_RESET);
            i += 2;
            continue;
        }
        
        /* Delimitadores < > [ ] */
        if (buffer[i] == '<' || buffer[i] == '>' || buffer[i] == '[' || buffer[i] == ']') {
            strcat(output, C_DELIMITER);
            strncat(output, &buffer[i], 1);
            strcat(output, C_RESET);
            i++;
            continue;
        }
        
        /* Palavras */
        if (isalnum((unsigned char)buffer[i]) || buffer[i] == '_' || buffer[i] == '!') {
            int j = 0;
            while (isalnum((unsigned char)buffer[i+j]) || buffer[i+j] == '_' || buffer[i+j] == '!') {
                word[j] = buffer[i+j];
                j++;
            }
            word[j] = '\0';
            
            if (is_operator(word)) {
                strcat(output, C_OPERATOR); 
                strcat(output, word); 
                strcat(output, C_RESET);
            } else if (is_keyword(word)) {
                strcat(output, C_KEYWORD); 
                strcat(output, word); 
                strcat(output, C_RESET);
            } else if (is_type(word)) {
                strcat(output, C_TYPE); 
                strcat(output, word); 
                strcat(output, C_RESET);
            } else if (isdigit((unsigned char)word[0]) || (word[0] == '-' && isdigit((unsigned char)word[1]))) {
                strcat(output, C_NUMBER); 
                strcat(output, word); 
                strcat(output, C_RESET);
            } else {
                strcat(output, C_IDENT); 
                strcat(output, word); 
                strcat(output, C_RESET);
            }
            i += j;
            continue;
        }
        
        strncat(output, &buffer[i], 1);
        i++;
    }
    
    if (in_comment) strcat(output, C_RESET);
    return output;
}

void set_arquivo_fonte(const char *caminho) {
    arquivo_fonte = caminho;
}

void imprimir_fonte_numerado(const char *caminho) {
    if (!caminho) return;
    FILE *f = fopen(caminho, "r");
    if (!f) return;
    char buffer[1024];
    int linha = 1;
    fprintf(stdout, "\n" C_NUM "╔════════════════════════════════════════════════════════════════════════════════╗\n" C_RESET);
    fprintf(stdout, C_NUM "║                                  CÓDIGO FONTE                                  ║\n" C_RESET);
    fprintf(stdout, C_NUM "╚════════════════════════════════════════════════════════════════════════════════╝\n\n" C_RESET);
    while (fgets(buffer, sizeof(buffer), f)) {
        size_t len = strlen(buffer);
        if (len > 0 && buffer[len-1] == '\n') buffer[len-1] = '\0';
        char *colored = colorize_line(buffer);
        fprintf(stdout, C_NUM "%4d │ " C_RESET "%s\n", linha++, colored);
        
    }
    fprintf(stdout, "\n" C_NUM "╔═══════════════════════════════════════════════════════════════════════════════╗\n" C_RESET);
    fprintf(stdout, C_NUM "║                              LEGENDA DE CORES                                 ║\n" C_RESET);
    fprintf(stdout, C_NUM "╠═══════════════════════════════════════════════════════════════════════════════╣\n" C_RESET);
    fprintf(stdout, C_NUM "║  " C_RESET);
    fprintf(stdout, C_KEYWORD   "● Palavras-chave  " C_RESET);
    fprintf(stdout, C_TYPE      "● Tipos           " C_RESET);
    fprintf(stdout, C_NUMBER    "● Números         " C_RESET);
    fprintf(stdout, C_IDENT     "● Identificadores " C_RESET);
    fprintf(stdout, C_NUM "     ║\n" C_RESET);
    fprintf(stdout, C_NUM "║  " C_RESET);
    fprintf(stdout, C_OPERATOR  "● Operadores      " C_RESET);
    fprintf(stdout, C_COMMENT   "● Comentários     " C_RESET);
    fprintf(stdout, C_BAR       "● Separadores     " C_RESET);
    fprintf(stdout, C_DELIMITER "● Delimitadores   " C_RESET);
    fprintf(stdout, C_NUM "     ║\n" C_RESET);
    fprintf(stdout, C_NUM "╚═══════════════════════════════════════════════════════════════════════════════╝\n\n" C_RESET);
    fclose(f);
}

void imprimir_linha_fonte(int linha) {
    if (!arquivo_fonte || linha <= 0) return;
    FILE *f = fopen(arquivo_fonte, "r");
    if (!f) return;
    char buffer[1024];
    int linha_atual = 1;
    while (fgets(buffer, sizeof(buffer), f)) {
        if (linha_atual == linha) {
            size_t len = strlen(buffer);
            if (len > 0 && buffer[len-1] == '\n') buffer[len-1] = '\0';
            char *colored = colorize_line(buffer);
            fprintf(stderr, C_ERR "    %4d " C_BAR " " C_RESET C_ERR "%s" C_RESET "\n",
                    linha_atual, colored);
            int col = 0;
            while (buffer[col] == ' ' || buffer[col] == '\t') col++;
            fprintf(stderr, C_ERR "         " C_BAR " " C_RESET);
            for (int i = 0; i < col; i++) fprintf(stderr, " ");
            fprintf(stderr, C_ERR "^^^\n" C_RESET);
            break;
        }
        linha_atual++;
    }
    fclose(f);
}