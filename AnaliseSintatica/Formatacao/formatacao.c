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
static const char *operadores[] = {
    "mas", "minus", "moltiplicare", "paghahati", "resto", "potensering",
    "masmas", "minusminus", "muack", "margo", "edith", "vector", "agnes",
    "el macho", "fluffy", "et", "silas", "tatata", "em", NULL
};

/* Tipos da linguagem */
static const char *tipos[] = {
    "stuart", "kevin", "bob", "wii", "wiiii", "moodi", "blablabla",
    NULL
};

static int eh_keyword(const char *word) {
    for (int i = 0; keywords[i] != NULL; i++)
        if (strcmp(word, keywords[i]) == 0) return 1;
    return 0;
}

static int eh_operador(const char *word) {
    for (int i = 0; operadores[i] != NULL; i++)
        if (strcmp(word, operadores[i]) == 0) return 1;
    return 0;
}

static int eh_tipo(const char *word) {
    for (int i = 0; tipos[i] != NULL; i++)
        if (strcmp(word, tipos[i]) == 0) return 1;
    return 0;
}

static char* colorir_linha(const char *line) {
    static char output[8192];
    char buffer[4096];
    char word[256];
    int i = 0, em_string = 0, em_comentario = 0;
    
    strcpy(buffer, line);
    output[0] = '\0';
    
    while (buffer[i] != '\0') {
        /* Strings (sem cor) */
        if (!em_comentario && buffer[i] == '"') {
            em_string = !em_string;
            strncat(output, &buffer[i], 1);
            i++;
            continue;
        }
        if (em_string) {
            strncat(output, &buffer[i], 1);
            i++;
            continue;
        }
        
        /* Comentário visual |=== ou |--- */
        if (!em_string && !em_comentario && buffer[i] == '|' && (buffer[i+1] == '=' || buffer[i+1] == '-')) {
            em_comentario = 1;
            strcat(output, C_COMENTARIOS);
            strncat(output, &buffer[i], 1);
            i++;
            continue;
        }
        
        /* Detectar comentário no formato | texto | (com espaço) */
       /* Comentário no formato | texto | (com espaços colados nos pipes) */
        if (!em_string && !em_comentario && buffer[i] == '|') {
            // Verifica se o próximo caractere é espaço (comentário exige espaço após o pipe)
            if (buffer[i+1] == ' ') {
                int j = i + 2; // pula o espaço
                // Avança até encontrar outro '|' ou fim da linha
                while (buffer[j] != '\0' && buffer[j] != '|' && buffer[j] != '\n') {
                    j++;
                }
                // Se encontrou um '|' de fechamento e o caractere anterior a ele é espaço
                if (buffer[j] == '|' && j > i + 2 && buffer[j-1] == ' ') {
                    em_comentario = 1;
                    strcat(output, C_COMENTARIOS);
                    strncat(output, &buffer[i], 1);
                    i++;
                    continue;
                }
            }
            // Se não for comentário, cai fora e será tratado como separador adiante
        }
                
        if (em_comentario) {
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
            strcat(output, C_DELIMITADOR);
            strcat(output, ":)");
            strcat(output, C_RESET);
            i += 2;
            continue;
        }
        if (buffer[i] == ':' && buffer[i+1] == '(') {
            strcat(output, C_DELIMITADOR);
            strcat(output, ":(");
            strcat(output, C_RESET);
            i += 2;
            continue;
        }
        
        /* Delimitadores < > [ ] */
        if (buffer[i] == '<' || buffer[i] == '>' || buffer[i] == '[' || buffer[i] == ']') {
            strcat(output, C_DELIMITADOR);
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
            
            if (eh_operador(word)) {
                strcat(output, C_OPERADORES); 
                strcat(output, word); 
                strcat(output, C_RESET);
            } else if (eh_keyword(word)) {
                strcat(output, C_KEYWORD); 
                strcat(output, word); 
                strcat(output, C_RESET);
            } else if (eh_tipo(word)) {
                strcat(output, C_TIPO); 
                strcat(output, word); 
                strcat(output, C_RESET);
            } else if (isdigit((unsigned char)word[0]) || (word[0] == '-' && isdigit((unsigned char)word[1]))) {
                strcat(output, C_NUMEROS); 
                strcat(output, word); 
                strcat(output, C_RESET);
            } else {
                strcat(output, C_IDENTIFICADORES); 
                strcat(output, word); 
                strcat(output, C_RESET);
            }
            i += j;
            continue;
        }
        
        strncat(output, &buffer[i], 1);
        i++;
    }
    
    if (em_comentario) strcat(output, C_RESET);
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
        char *colored = colorir_linha(buffer);
        fprintf(stdout, C_NUM "%4d │ " C_RESET "%s\n", linha++, colored);
        
    }
    fprintf(stdout, "\n" C_NUM "╔═══════════════════════════════════════════════════════════════════════════════╗\n" C_RESET);
    fprintf(stdout, C_NUM "║                              LEGENDA DE CORES                                 ║\n" C_RESET);
    fprintf(stdout, C_NUM "╠═══════════════════════════════════════════════════════════════════════════════╣\n" C_RESET);
    fprintf(stdout, C_NUM "║  " C_RESET);
    fprintf(stdout, C_KEYWORD   "● Palavras-chave  " C_RESET);
    fprintf(stdout, C_TIPO      "● Tipos           " C_RESET);
    fprintf(stdout, C_NUMEROS    "● Números         " C_RESET);
    fprintf(stdout, C_IDENTIFICADORES     "● Identificadores " C_RESET);
    fprintf(stdout, C_NUM "     ║\n" C_RESET);
    fprintf(stdout, C_NUM "║  " C_RESET);
    fprintf(stdout, C_OPERADORES  "● Operadores      " C_RESET);
    fprintf(stdout, C_COMENTARIOS   "● Comentários     " C_RESET);
    fprintf(stdout, C_BAR       "● Separadores     " C_RESET);
    fprintf(stdout, C_DELIMITADOR "● Delimitadores   " C_RESET);
    fprintf(stdout, C_NUM "     ║\n" C_RESET);
    fprintf(stdout, C_NUM "╚═══════════════════════════════════════════════════════════════════════════════╝\n\n" C_RESET);
    fclose(f);
}
