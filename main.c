#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "tokens.h"
#include "tabela.h"

Token *scanner_tokenizar(const char *caminho, int *n_out);
void   scanner_liberar  (Token *tokens, int n);

extern TabelaHash *escopo_atual;

/* ── Cores ANSI ─────────────────────────────────────────────────── */
#define R  "\033[0m"
#define N  "\033[1m"
#define GR "\033[1;32m"
#define YL "\033[1;33m"
#define BL "\033[1;34m"
#define RD "\033[1;31m"
#define GY "\033[0;37m"

/* ═══════════════════════════════════════════════════════════════
   PROCESSAMENTO DE TOKENS (arquivo .min real)
   ═══════════════════════════════════════════════════════════════ */

void processar_tokens(Token *tokens, int num_tokens) {
    int i = 0;
    printf("\n" GY "--- Processando tokens ---\n" R);

    while (i < num_tokens && tokens[i].tipo != TOKEN_EOF) {
        Token atual = tokens[i];

        /* ── Declaração de VETOR (tropa) ─────────────────────── */
        if (strcmp(atual.lexema, "tropa") == 0 && i + 4 < num_tokens) {
            Token tipo_tok  = tokens[i + 1];  // tipo dos elementos
            Token nome_tok  = tokens[i + 2];  // nome do vetor
            Token lbracket  = tokens[i + 3];  // [
            Token tamanho_tok = tokens[i + 4]; // tamanho

            CategoriaSimbolo tipo_elem = (tipo_tok.categoria != TIPO_INVALIDO)
                                         ? tipo_tok.categoria
                                         : palavra_para_tipo(tipo_tok.lexema);

            if (tipo_elem != TIPO_INVALIDO && strcmp(lbracket.lexema, "[") == 0) {
                int tam = atoi(tamanho_tok.lexema);
                
                // Declara o vetor
                if (tabela_declarar(escopo_atual, nome_tok.lexema, TIPO_TROPA, atual.linha) == 0) {
                    tabela_inicializar_vetor(escopo_atual, nome_tok.lexema, tam, tipo_elem, atual.linha);
                    printf(GR "  + Vetor declarado: " N "%s" R GR "[%d] de %s\n" R,
                           nome_tok.lexema, tam, enum_para_tipo(tipo_elem));
                    
                    // Processa elementos: muack | elem1 & elem2 & ... ,
                    int j = i + 5; // Pula para ']'
                    if (j < num_tokens && strcmp(tokens[j].lexema, "]") == 0) j++;
                    if (j < num_tokens && strcmp(tokens[j].lexema, "muack") == 0) j++;
                    if (j < num_tokens && strcmp(tokens[j].lexema, "|") == 0) j++;
                    
                    int elem_idx = 0;
                    while (j < num_tokens && elem_idx < tam) {
                        Token elem_tok = tokens[j];
                        
                        if (strcmp(elem_tok.lexema, ",") == 0) break;
                        if (strcmp(elem_tok.lexema, "&") == 0) { j++; continue; }
                        
                        void *valor = NULL;
                        if (elem_tok.tipo == TOKEN_NUMERO) {
                            if (strchr(elem_tok.lexema, '.') != NULL) {
                                // É um número com ponto: aloca conforme o tipo do vetor
                                if (tipo_elem == TIPO_WII) {
                                    float *v = malloc(sizeof(float)); 
                                    *v = (float)atof(elem_tok.lexema); 
                                    valor = v;
                                } else if (tipo_elem == TIPO_WIIII) {
                                    double *v = malloc(sizeof(double)); 
                                    *v = atof(elem_tok.lexema); 
                                    valor = v;
                                } else {
                                    // Se o tipo não é float/double mas tem ponto, tenta converter para int
                                    int *v = malloc(sizeof(int)); 
                                    *v = (int)atof(elem_tok.lexema); 
                                    valor = v;
                                }
                            } else {
                                int *v = malloc(sizeof(int)); 
                                *v = atoi(elem_tok.lexema); 
                                valor = v;
                            }
                        } else if (elem_tok.tipo == TOKEN_STRING) {
                            char *v = malloc(strlen(elem_tok.lexema) + 1);
                            strcpy(v, elem_tok.lexema);
                            valor = v;
                        }
                        
                        if (valor) {
                            tabela_atribuir_elemento_vetor(escopo_atual, nome_tok.lexema, elem_idx, valor, atual.linha);
                            printf(GR "    - Elemento[%d]: %s\n" R, elem_idx, elem_tok.lexema);
                            free(valor);
                        }
                        
                        elem_idx++;
                        j++;
                    }
                    
                    // Pula até a vírgula final
                    while (i < num_tokens && strcmp(tokens[i].lexema, ",") != 0) i++;
                    i++;
                } else {
                    printf(RD "  x Erro declarar vetor: %s\n" R, nome_tok.lexema);
                    i++;
                }
            } else {
                printf(RD "  x Sintaxe inválida para vetor\n" R);
                i++;
            }

        } else if (strcmp(atual.lexema, "para tu") == 0 && i + 2 < num_tokens) {
            Token tipo_tok = tokens[i + 1];
            Token nome_tok = tokens[i + 2];
            CategoriaSimbolo tipo = (tipo_tok.categoria != TIPO_INVALIDO)
                                    ? tipo_tok.categoria
                                    : palavra_para_tipo(tipo_tok.lexema);
            if (tipo != TIPO_INVALIDO &&
                tabela_declarar(escopo_atual, nome_tok.lexema, tipo, atual.linha) == 0)
                printf(GR "  + Declarado: " N "%s" R GR " (%s)\n" R,
                       nome_tok.lexema, enum_para_tipo(tipo));
            else
                printf(RD "  x Erro declarar: %s\n" R, nome_tok.lexema);
            i += 3;

        } else if (atual.tipo == TOKEN_IDENTIFICADOR &&
                   i + 2 < num_tokens &&
                   strcmp(tokens[i + 1].lexema, "muack") == 0) {

            Token nome_tok  = tokens[i];
            Token valor_tok = tokens[i + 2];
            
            // Busca a variável para descobrir seu tipo
            Simbolo *var_atual = tabela_buscar_hierarquica(escopo_atual, nome_tok.lexema);
            if (!var_atual) {
               
                printf(RD "  x Variável '%s' não declarada\n" R, nome_tok.lexema);
                i += 3;
                continue;
            }
          

            void *valor = NULL;

            // Tenta interpretar conforme o tipo da variável
            if (var_atual->categoria == TIPO_WII || var_atual->categoria == TIPO_WIIII) {
                // Tipo float/double
                if (var_atual->categoria == TIPO_WII) {
                    float *vf = malloc(sizeof(float));
                    *vf = (float)atof(valor_tok.lexema);
                    valor = vf;
                } else {
                    double *vd = malloc(sizeof(double));
                    *vd = atof(valor_tok.lexema);
                    valor = vd;
                }
            } else if (var_atual->categoria == TIPO_STUART) {
                int *vi = malloc(sizeof(int));
                *vi = atoi(valor_tok.lexema);
                valor = vi;
            } else if (var_atual->categoria == TIPO_KEVIN) {
                long long *vl = malloc(sizeof(long long));
                *vl = atoll(valor_tok.lexema);
                valor = vl;
            } else if (var_atual->categoria == TIPO_BOB) {
                short *vs = malloc(sizeof(short));
                *vs = (short)atoi(valor_tok.lexema);
                valor = vs;
            } else if (var_atual->categoria == TIPO_MOODI) {
                char *vb = malloc(sizeof(char));
                if (strcmp(valor_tok.lexema, "bananana") == 0) *vb = 1;
                else if (strcmp(valor_tok.lexema, "bananonina") == 0) *vb = 0;
                else *vb = atoi(valor_tok.lexema);
                valor = vb;
            } else if (var_atual->categoria == TIPO_BLABLABLA) {
                valor = valor_tok.lexema;
            }

            int r = tabela_atribuir(escopo_atual, nome_tok.lexema, valor);
            if (r == 0)
                printf(GR "  + Atribuido: " N "%s" R GR " = %s\n" R,
                       nome_tok.lexema, valor_tok.lexema);
            else
                printf(RD "  x Erro atribuir: %s (cod %d)\n" R, nome_tok.lexema, r);

            i += 3;

        /* ── Declaração de ENUM (HanaDulSae) ────────────────── */
        } else if (strcmp(atual.lexema, "HanaDulSae") == 0 && i + 2 < num_tokens &&
                   strcmp(tokens[i + 2].lexema, ":)") == 0) {
            Token nome_enum = tokens[i + 1];
            
            if (tabela_declarar(escopo_atual, nome_enum.lexema, TIPO_ENUM, atual.linha) == 0) {
                printf(GR "  + Enum declarado: " N "%s" R "\n" R, nome_enum.lexema);
                
                int j = i + 3; // Pula 'HanaDulSae Nome :)'
                
                while (j < num_tokens) {
                    if (strcmp(tokens[j].lexema, ":(") == 0) {
                        // Fim do enum
                        j++;
                        if (j < num_tokens && strcmp(tokens[j].lexema, ",") == 0) {
                            i = j; // Pula até a vírgula
                        }
                        break;
                    }
                    
                    if (strcmp(tokens[j].lexema, "&") == 0) {
                        j++;
                        continue;
                    }
                    
                    if (strcmp(tokens[j].lexema, ",") == 0) {
                        j++;
                        continue;
                    }
                    
                    // Processa 'FIELD muack valor'
                    if (j + 2 < num_tokens && strcmp(tokens[j + 1].lexema, "muack") == 0) {
                        const char *field_name = tokens[j].lexema;
                        int field_value = atoi(tokens[j + 2].lexema);
                        
                        if (tabela_adicionar_valor_enum(escopo_atual, nome_enum.lexema, 
                                                         field_name, field_value, atual.linha) == 0) {
                            printf(GR "    - Campo enum: %s = %d\n" R, field_name, field_value);
                        }
                        j += 3;
                    } else {
                        j++;
                    }
                }
                i++;
            } else {
                printf(RD "  x Erro declarar enum: %s\n" R, nome_enum.lexema);
                i++;
            }

        /* ── Declaração de STRUCT (madama gelato) ────────────── */
        } else if (strcmp(atual.lexema, "madama") == 0 && i + 2 < num_tokens &&
                   strcmp(tokens[i + 1].lexema, "gelato") == 0 &&
                   strcmp(tokens[i + 2].lexema, ":)") == 0) {
            int j = i + 3;
            int campos_count = 0;
            
            // Encontra o nome do struct (no final, antes de :()
            const char *nome_struct = NULL;
            int struct_end = j;
            while (struct_end < num_tokens && strcmp(tokens[struct_end].lexema, ":(") != 0) {
                struct_end++;
            }
            
            if (struct_end + 1 < num_tokens) {
                nome_struct = tokens[struct_end + 1].lexema;
                
                if (tabela_declarar(escopo_atual, nome_struct, TIPO_GELATO, atual.linha) == 0) {
                    printf(GR "  + Struct declarado: " N "%s" R "\n" R, nome_struct);
                    
                    // Processa os campos: 'para tu TYPE campo,'
                    while (j < struct_end) {
                        if (strcmp(tokens[j].lexema, "para tu") == 0 && j + 2 < struct_end) {
                            Token tipo_tok = tokens[j + 1];
                            Token campo_tok = tokens[j + 2];
                            
                            CategoriaSimbolo tipo = (tipo_tok.categoria != TIPO_INVALIDO)
                                                    ? tipo_tok.categoria
                                                    : palavra_para_tipo(tipo_tok.lexema);
                            
                            if (tipo != TIPO_INVALIDO &&
                                tabela_adicionar_campo_gelato(escopo_atual, nome_struct, 
                                                              campo_tok.lexema, tipo, atual.linha) == 0) {
                                printf(GR "    - Campo: %s (%s)\n" R, campo_tok.lexema, enum_para_tipo(tipo));
                                campos_count++;
                            }
                            j += 3;
                        } else {
                            j++;
                        }
                    }
                    i = struct_end + 2; // Pula até depois do nome do struct
                    if (i < num_tokens && strcmp(tokens[i].lexema, ",") == 0) {
                        i++;
                    }
                } else {
                    printf(RD "  x Erro declarar struct: %s\n" R, nome_struct);
                    i++;
                }
            } else {
                printf(RD "  x Sintaxe inválida para struct\n" R);
                i++;
            }

        /* ── Declaração de TYPEDEF (madama) ──────────────────── */
        } else if (strcmp(atual.lexema, "madama") == 0 && i + 2 < num_tokens) {
            Token tipo_alvo_tok = tokens[i + 1];
            Token novo_tipo_tok = tokens[i + 2];
            
            CategoriaSimbolo tipo_alvo = (tipo_alvo_tok.categoria != TIPO_INVALIDO)
                                         ? tipo_alvo_tok.categoria
                                         : palavra_para_tipo(tipo_alvo_tok.lexema);
            
            Simbolo *simbolo_alvo = NULL;
            if (tipo_alvo == TIPO_INVALIDO) {
                // Pode ser um typedef de struct
                simbolo_alvo = tabela_resolver_gelato(escopo_atual, tipo_alvo_tok.lexema);
                if (simbolo_alvo) {
                    tipo_alvo = TIPO_GELATO;
                }
            }
            
            if ((tipo_alvo != TIPO_INVALIDO || simbolo_alvo) &&
                tabela_declarar_typedef(escopo_atual, novo_tipo_tok.lexema, tipo_alvo, simbolo_alvo, atual.linha) == 0) {
                printf(GR "  + Typedef declarado: " N "%s" R GR " -> %s\n" R,
                       novo_tipo_tok.lexema, tipo_alvo_tok.lexema);
                i += 3;
                
                // Pula até a vírgula
                while (i < num_tokens && strcmp(tokens[i].lexema, ",") != 0) {
                    i++;
                }
                if (i < num_tokens && strcmp(tokens[i].lexema, ",") == 0) {
                    i++;
                }
            } else {
                printf(RD "  x Erro declarar typedef: %s\n" R, novo_tipo_tok.lexema);
                i++;
            }

        } else if (strcmp(atual.lexema, ":(") == 0) {
            criar_novo_escopo();
            printf(BL "  { abre escopo\n" R);
            i++;
        } else if (strcmp(atual.lexema, ":)") == 0) {
            finalizar_escopo();
            printf(BL "  } fecha escopo\n" R);
            i++;
        } else {
            i++;
        }
    }
}


/* ═══════════════════════════════════════════════════════════════
   MAIN
   ═══════════════════════════════════════════════════════════════ */

int main(int argc, char **argv) {
    printf(BL
        "╔════════════════════════════════════════════════════════════════╗\n"
        "║        COMPILADOR MINIONESE - Analisador Semantico             ║\n"
        "╚════════════════════════════════════════════════════════════════╝\n"
        R);

    iniciar_escopo_global();

    if (argc >= 2) {
        printf(GR "  Escopo global inicializado\n" R);

        int num_tokens = 0;
        Token *tokens = scanner_tokenizar(argv[1], &num_tokens);
        if (!tokens) return 1;
        printf(GR "  Tokenizados %d tokens de '" N "%s" R GR "'\n" R,
               num_tokens - 1, argv[1]);

        processar_tokens(tokens, num_tokens);
        tabela_imprimir(escopo_atual);
        scanner_liberar(tokens, num_tokens);

    } 

    printf(GR "\n  Liberando memoria...\n" R);
    tabela_liberar(escopo_atual);
    free(escopo_atual);

    printf(BL
        "\n╔════════════════════════════════════════════════════════════════╗\n"
        "║              Compilacao concluida com sucesso                  ║\n"
        "╚════════════════════════════════════════════════════════════════╝\n"
        R);
    return 0;
}