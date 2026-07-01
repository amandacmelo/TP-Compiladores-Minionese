/*
 * codegen.c — Implementação da Geração de Código de Três Endereços
 *             para o Compilador Minionese
 *
 * Compilar junto com os demais módulos:
 *   gcc -o minionese LexMinionese.c parser_minionese.tab.c codegen.c \
 *       TabelaDeSimbolos/tabela.c TabelaDeSimbolos/tipo.c \
 *       Formatacao/formatacao.c -lfl
 */

#include "codegen.h"

#include <ctype.h>
#include <errno.h>
#include <limits.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

/* ── Capacidade inicial da lista de instruções (cresce dinamicamente) ── */
#define CAP_INICIAL 256

/* ── Maximo de variaveis vivas para eliminacao de codigo morto ── */
#define MAX_VIVAS 1024

/* ── Contadores globais ──────────────────────────────────────────────── */
static int contador_temp  = 0;
static int contador_label = 0;
static int contador_instr = 0;

/* ── Lista dinâmica de instruções ───────────────────────────────────── */
static InstrIC *instrucoes     = NULL;
static int      cap_instrucoes = 0;


/* Copia segura para campos result/arg de InstrIC. */
static void copiar_lugar(char *dst, const char *src) {
    strncpy(dst, src ? src : "", LUGAR_MAX - 1);
    dst[LUGAR_MAX - 1] = '\0';
}

typedef struct {
    char nome [LUGAR_MAX];
    char valor[LUGAR_MAX];
} EntradaConstante;

static int eh_literal_inteiro(const char *s, long long *valor) {
    char *fim = NULL;

    if (!s || *s == '\0') return 0;

    errno = 0;
    long long v = strtoll(s, &fim, 10);
    if (errno == ERANGE || fim == s || *fim != '\0') return 0;

    if (valor) *valor = v;
    return 1;
}

static int eh_literal_real(const char *s) {
    const char *p = s;
    int tem_digito = 0;
    int tem_ponto = 0;

    if (!s || *s == '\0') return 0;
    if (*p == '+' || *p == '-') p++;

    while (*p) {
        if (isdigit((unsigned char)*p)) {
            tem_digito = 1;
        } else if (*p == '.' && !tem_ponto) {
            tem_ponto = 1;
        } else {
            return 0;
        }
        p++;
    }

    return tem_digito && tem_ponto;
}

static int eh_literal_textual(const char *s) {
    size_t n;

    if (!s) return 0;
    n = strlen(s);
    if (n < 2) return 0;

    return ((s[0] == '"'  && s[n - 1] == '"') ||
            (s[0] == '\'' && s[n - 1] == '\''));
}

static int eh_literal_constante(const char *s) {
    return eh_literal_inteiro(s, NULL) ||
           eh_literal_real(s) ||
           eh_literal_textual(s) ||
           (s && strcmp(s, "null") == 0);
}

static int pode_ser_destino_constante(const char *s) {
    return s && *s != '\0' && !eh_literal_constante(s);
}

static int tabela_const_buscar(EntradaConstante *tab, int n, const char *nome) {
    if (!nome || *nome == '\0') return -1;

    for (int i = 0; i < n; i++) {
        if (strcmp(tab[i].nome, nome) == 0) return i;
    }

    return -1;
}

static const char *tabela_const_obter(EntradaConstante *tab,
                                      int n,
                                      const char *nome) {
    int idx = tabela_const_buscar(tab, n, nome);
    return idx >= 0 ? tab[idx].valor : NULL;
}

static void tabela_const_remover(EntradaConstante *tab, int *n, const char *nome) {
    int idx;

    if (!pode_ser_destino_constante(nome)) return;

    idx = tabela_const_buscar(tab, *n, nome);
    if (idx < 0) return;

    if (idx != *n - 1) tab[idx] = tab[*n - 1];
    (*n)--;
}

static void tabela_const_definir(EntradaConstante *tab,
                                 int *n,
                                 int cap,
                                 const char *nome,
                                 const char *valor) {
    int idx;

    if (!pode_ser_destino_constante(nome)) return;

    if (!eh_literal_constante(valor)) {
        tabela_const_remover(tab, n, nome);
        return;
    }

    idx = tabela_const_buscar(tab, *n, nome);
    if (idx < 0) {
        if (*n >= cap) return;
        idx = (*n)++;
        copiar_lugar(tab[idx].nome, nome);
    }

    copiar_lugar(tab[idx].valor, valor);
}

static void propagar_operando(char *operando, EntradaConstante *tab, int n) {
    const char *valor = tabela_const_obter(tab, n, operando);

    if (valor) copiar_lugar(operando, valor);
}

static int avaliar_binop_inteiro(const char *op,
                                 long long a,
                                 long long b,
                                 long long *r) {
    if (strcmp(op, "+") == 0) {
        *r = a + b;
    } else if (strcmp(op, "-") == 0) {
        *r = a - b;
    } else if (strcmp(op, "*") == 0) {
        *r = a * b;
    } else if (strcmp(op, "/") == 0) {
        if (b == 0) return 0;
        *r = a / b;
    } else if (strcmp(op, "%") == 0) {
        if (b == 0) return 0;
        *r = a % b;
    } else if (strcmp(op, "**") == 0) {
        long long acc = 1;
        if (b < 0) return 0;
        for (long long i = 0; i < b; i++) acc *= a;
        *r = acc;
    } else if (strcmp(op, "&&") == 0) {
        *r = (a != 0 && b != 0) ? 1 : 0;
    } else if (strcmp(op, "||") == 0) {
        *r = (a != 0 || b != 0) ? 1 : 0;
    } else if (strcmp(op, "==") == 0) {
        *r = (a == b) ? 1 : 0;
    } else if (strcmp(op, "!=") == 0) {
        *r = (a != b) ? 1 : 0;
    } else if (strcmp(op, ">") == 0) {
        *r = (a > b) ? 1 : 0;
    } else if (strcmp(op, "<") == 0) {
        *r = (a < b) ? 1 : 0;
    } else if (strcmp(op, ">=") == 0) {
        *r = (a >= b) ? 1 : 0;
    } else if (strcmp(op, "<=") == 0) {
        *r = (a <= b) ? 1 : 0;
    } else {
        return 0;
    }

    return 1;
}

static int avaliar_unop_inteiro(const char *op, long long a, long long *r) {
    if (strcmp(op, "-") == 0) {
        *r = -a;
    } else if (strcmp(op, "+") == 0) {
        *r = a;
    } else if (strcmp(op, "!") == 0) {
        *r = (a == 0) ? 1 : 0;
    } else {
        return 0;
    }

    return 1;
}

static int dobrar_binop(InstrIC *ins) {
    long long a, b, r;
    char buf[LUGAR_MAX];

    if (!eh_literal_inteiro(ins->arg1, &a) ||
        !eh_literal_inteiro(ins->arg2, &b) ||
        //strcmp(ins->op_str, "*") == 0 ||
        !avaliar_binop_inteiro(ins->op_str, a, b, &r)) {
        return 0;
    }

    snprintf(buf, sizeof(buf), "%lld", r);
    ins->op = IC_ASSIGN;
    copiar_lugar(ins->arg1, buf);
    ins->arg2[0] = '\0';
    ins->op_str[0] = '\0';
    return 1;
}

static int dobrar_unop(InstrIC *ins) {
    long long a, r;
    char buf[LUGAR_MAX];

    if (!eh_literal_inteiro(ins->arg1, &a) ||
        !avaliar_unop_inteiro(ins->op_str, a, &r)) {
        return 0;
    }

    snprintf(buf, sizeof(buf), "%lld", r);
    ins->op = IC_ASSIGN;
    copiar_lugar(ins->arg1, buf);
    ins->arg2[0] = '\0';
    ins->op_str[0] = '\0';
    return 1;
}

static int eh_definicao_temporaria(const InstrIC *ins) {
    return ins &&
           (ins->op == IC_ASSIGN || ins->op == IC_BINOP || ins->op == IC_UNOP) &&
           ins->result[0] == 't' &&
           isdigit((unsigned char)ins->result[1]);
}

static int foi_modificada(const char *var, int inicio, int fim) {

    for (int i = inicio + 1; i < fim; i++) {

        if (instrucoes[i].result[0] != '\0' &&
            strcmp(instrucoes[i].result, var) == 0)
            return 1;
    }

    return 0;
}

static void renumerar_instrucoes(void) {
    for (int i = 0; i < contador_instr; i++) {
        instrucoes[i].numero = i + 1;
    }
}

static void reposicionar_condicoes_de_loop(void) {
    for (int i = 1; i + 1 < contador_instr; i++) {
        InstrIC *antes = &instrucoes[i - 1];
        InstrIC *label = &instrucoes[i];
        InstrIC *salto = &instrucoes[i + 1];

        if (label->op != IC_LABEL ||
            salto->op != IC_IF_GOTO ||
            !eh_definicao_temporaria(antes) ||
            strcmp(antes->result, salto->arg1) != 0) {
            continue;
        }

        int tem_volta = 0;
        for (int j = i + 2; j < contador_instr; j++) {
            if (instrucoes[j].op == IC_GOTO &&
                strcmp(instrucoes[j].result, label->result) == 0) {
                tem_volta = 1;
                break;
            }
            if (instrucoes[j].op == IC_LABEL &&
                strcmp(instrucoes[j].result, salto->result) == 0) {
                break;
            }
        }

        if (tem_volta) {
            InstrIC tmp = *antes;
            *antes = *label;
            *label = tmp;
            i++;
        }
    }

    renumerar_instrucoes();
}
void inserir_goto_inicial_para_main(void) {
    int idx_missao = -1;

    /* Localiza o rótulo "missao" */
    for (int i = 0; i < contador_instr; i++) {
        if (instrucoes[i].op == IC_LABEL &&
            strcmp(instrucoes[i].result, "missao") == 0) {
            idx_missao = i;
            break;
        }
    }

    if (idx_missao < 0) {
        fprintf(stderr,
            "[CODEGEN] Aviso: rótulo 'missao' não encontrado; "
            "goto inicial não inserido\n");
        return;
    }

    /* Já está no início? Nada a fazer. */
    if (idx_missao == 0) return;

    /* Garante capacidade pra mais uma instrução */
    if (contador_instr >= cap_instrucoes) {
        int nova_cap = cap_instrucoes == 0 ? CAP_INICIAL : cap_instrucoes * 2;
        InstrIC *novo = (InstrIC *)realloc(instrucoes,
                                           sizeof(InstrIC) * nova_cap);
        if (!novo) {
            fprintf(stderr,
                "[CODEGEN] Falha ao alocar memória para goto inicial\n");
            return;
        }
        instrucoes     = novo;
        cap_instrucoes = nova_cap;
    }

    /* Abre espaço na posição 0, deslocando tudo uma posição pra frente */
    memmove(&instrucoes[1], &instrucoes[0],
            sizeof(InstrIC) * contador_instr);

    /* Insere o goto na posição 0 */
    instrucoes[0].op = IC_GOTO;
    copiar_lugar(instrucoes[0].result, "missao");
    instrucoes[0].arg1[0]   = '\0';
    instrucoes[0].arg2[0]   = '\0';
    instrucoes[0].op_str[0] = '\0';

    contador_instr++;
    renumerar_instrucoes();
}

void codegen_otimizar_constantes(void) {
    int n_const = 0;
    int cap_const = contador_instr > 0 ? contador_instr : 1;
    EntradaConstante *tab = NULL;

    if (!instrucoes || contador_instr <= 0) return;

    reposicionar_condicoes_de_loop();

    tab = (EntradaConstante *)calloc((size_t)cap_const, sizeof(EntradaConstante));
    if (!tab) {
        fprintf(stderr,
            "[CODEGEN] Falha ao alocar tabela de constant propagation\n");
        return;
    }

    for (int i = 0; i < contador_instr; i++) {
        InstrIC *ins = &instrucoes[i];

        switch (ins->op) {
            case IC_ASSIGN:
                propagar_operando(ins->arg1, tab, n_const);
                tabela_const_definir(tab, &n_const, cap_const,
                                ins->result, ins->arg1);
                break;

            case IC_BINOP:
                propagar_operando(ins->arg1, tab, n_const);
                propagar_operando(ins->arg2, tab, n_const);

                if (dobrar_binop(ins)) {
                    tabela_const_definir(tab, &n_const, cap_const,
                                        ins->result, ins->arg1);
                } else {
                    tabela_const_remover(tab, &n_const, ins->result);
                }
                break;
            case IC_UNOP:
                propagar_operando(ins->arg1, tab, n_const);

                if (dobrar_unop(ins)) {
                    tabela_const_definir(tab, &n_const, cap_const,
                                         ins->result, ins->arg1);
                } else {
                    tabela_const_remover(tab, &n_const, ins->result);
                }
                break;

            case IC_IF_GOTO:
            case IC_PARAM:
            case IC_RETURN:
                propagar_operando(ins->arg1, tab, n_const);
                break;

            case IC_INDEX_R:
                propagar_operando(ins->arg2, tab, n_const);
                tabela_const_remover(tab, &n_const, ins->result);
                break;

            case IC_INDEX_W:
                propagar_operando(ins->arg1, tab, n_const);
                propagar_operando(ins->arg2, tab, n_const);
                tabela_const_remover(tab, &n_const, ins->result);
                break;

            case IC_CALL:
                tabela_const_remover(tab, &n_const, ins->result);
                break;

            case IC_LABEL:
            case IC_BEGIN_FUNC:
            case IC_END_FUNC:
                n_const = 0;
                break;

            case IC_GOTO:
                n_const = 0;
                break;

            case IC_DESCONHECIDO:
            default:
                break;
        }
    }

    free(tab);
}

void codegen_otimizar_subexpressoes(void){
    for (int i = 0; i < contador_instr; i++) {

        if (instrucoes[i].op != IC_BINOP)
            continue;

        for (int j = 0; j < i; j++) {

            if (instrucoes[j].op != IC_BINOP)
                continue;

            if (strcmp(instrucoes[i].op_str,
                    instrucoes[j].op_str) != 0)
                continue;

            if (strcmp(instrucoes[i].arg1,
                    instrucoes[j].arg1) != 0)
                continue;

            if (strcmp(instrucoes[i].arg2,
                    instrucoes[j].arg2) != 0)
                continue;

            if (foi_modificada(instrucoes[i].arg1, j, i))
                continue;

            if (foi_modificada(instrucoes[i].arg2, j, i))
                continue;
          
            if (strcmp(instrucoes[i].result, instrucoes[j].result) == 0)
                continue;

            /* Substitui pela expressão já calculada */

            instrucoes[i].op = IC_ASSIGN;

            copiar_lugar(instrucoes[i].arg1,
                        instrucoes[j].result);

            instrucoes[i].arg2[0] = '\0';
            instrucoes[i].op_str[0] = '\0';

            break;
        }
    }
}

void codegen_remover_copias_inuteis(void) {
    for (int i = 0; i < contador_instr; i++) {
        if (instrucoes[i].op == IC_ASSIGN &&
            strcmp(instrucoes[i].result, instrucoes[i].arg1) == 0) {
            instrucoes[i].op = IC_DESCONHECIDO;
        }
    }
    /* Compacta o array */
    int novo_contador = 0;
    for (int i = 0; i < contador_instr; i++) {
        if (instrucoes[i].op != IC_DESCONHECIDO) {
            if (novo_contador != i)
                instrucoes[novo_contador] = instrucoes[i];
            novo_contador++;
        }
    }
    contador_instr = novo_contador;
    renumerar_instrucoes();
}

/* Verifica se uma variável está no conjunto de vivas */
static int esta_viva(char vivas[MAX_VIVAS][LUGAR_MAX], int n_vivas, const char *var) {
    if (!var || var[0] == '\0') return 0;
    for (int i = 0; i < n_vivas; i++) {
        if (strcmp(vivas[i], var) == 0) return 1;
    }
    return 0;
}

/* Adiciona uma variável ao conjunto de vivas */
static void adicionar_viva(char vivas[MAX_VIVAS][LUGAR_MAX], int *n_vivas, const char *var) {
    if (!var || var[0] == '\0' || eh_literal_constante(var)) return;
    if (!esta_viva(vivas, *n_vivas, var)) {
        if (*n_vivas < MAX_VIVAS) {
            copiar_lugar(vivas[*n_vivas], var);
            (*n_vivas)++;
        }
    }
}

/* Remove uma variável do conjunto de vivas */
static void remover_viva(char vivas[MAX_VIVAS][LUGAR_MAX], int *n_vivas, const char *var) {
    if (!var || var[0] == '\0') return;
    for (int i = 0; i < *n_vivas; i++) {
        if (strcmp(vivas[i], var) == 0) {
            if (i != *n_vivas - 1) {
                strcpy(vivas[i], vivas[*n_vivas - 1]);
            }
            (*n_vivas)--;
            return;
        }
    }
}

/* Adiciona TODAS as variáveis e temporários gerados no programa ao conjunto de vivas.*/
static void tornar_todas_vivas(char vivas[MAX_VIVAS][LUGAR_MAX], int *n_vivas) {
    for (int i = 0; i < contador_instr; i++) {
        InstrIC *ins = &instrucoes[i];
        
        if (ins->op == IC_INDEX_W && ins->result[0] != '\0') {
            adicionar_viva(vivas, n_vivas, ins->result);
        }
        if (ins->arg1[0] != '\0' && !eh_literal_constante(ins->arg1)) {
            adicionar_viva(vivas, n_vivas, ins->arg1);
        }
        if (ins->arg2[0] != '\0' && !eh_literal_constante(ins->arg2)) {
            adicionar_viva(vivas, n_vivas, ins->arg2);
        }
    }
}

/* Verifica se uma variável é modificada ou usada especificamente dentro de um bloco de loop.
   Procura a partir do LABEL corrente até encontrar o fechamento do bloco ou o fim do código. */
static void reviver_variaveis_do_loop(char vivas[MAX_VIVAS][LUGAR_MAX], int *n_vivas, int idx_label) {
    char *nome_label = instrucoes[idx_label].result;
    int fim_do_loop = contador_instr;

    // 1. Tenta achar o GOTO lá embaixo que aponta de volta para este LABEL
    for (int j = idx_label + 1; j < contador_instr; j++) {
        if (instrucoes[j].op == IC_GOTO && strcmp(instrucoes[j].result, nome_label) == 0) {
            fim_do_loop = j;
            break;
        }
    }

    // 2. Só coloca como "vivas" as variáveis que realmente participam desse intervalo (o corpo do loop)
    for (int j = idx_label; j <= fim_do_loop && j < contador_instr; j++) {
        InstrIC *ins = &instrucoes[j];
        if (ins->op == IC_DESCONHECIDO) continue;

        if (ins->result[0] != '\0' && !eh_literal_constante(ins->result)) {
            adicionar_viva(vivas, n_vivas, ins->result);
        }
        if (ins->arg1[0] != '\0' && !eh_literal_constante(ins->arg1)) {
            adicionar_viva(vivas, n_vivas, ins->arg1);
        }
        if (ins->arg2[0] != '\0' && !eh_literal_constante(ins->arg2)) {
            adicionar_viva(vivas, n_vivas, ins->arg2);
        }
    }
}

void codegen_eliminar_codigo_morto(void) {
    if (!instrucoes || contador_instr <= 0) return;

    char vivas[MAX_VIVAS][LUGAR_MAX];
    int n_vivas = 0;
    int mudou = 0;

    do {
        mudou = 0;
        n_vivas = 0; // Reseta no início de cada passada

        // Varredura reversa
        for (int i = contador_instr - 1; i >= 0; i--) {
            InstrIC *ins = &instrucoes[i];

            if (ins->op == IC_DESCONHECIDO) continue;

            switch (ins->op) {
                case IC_ASSIGN:
                case IC_BINOP:
                case IC_UNOP:
                    if (ins->result[0] != '\0') {
                        // Se NÃO está viva na linha seguinte (atrás), é código morto
                        if (!esta_viva(vivas, n_vivas, ins->result)) {
                            ins->op = IC_DESCONHECIDO; 
                            mudou = 1;
                            continue; 
                        }
                        // Se estava viva, agora que foi definida, remove da lista temporariamente
                        remover_viva(vivas, &n_vivas, ins->result);
                    }
                    // Ativa os operandos usados nesta instrução
                    adicionar_viva(vivas, &n_vivas, ins->arg1);
                    adicionar_viva(vivas, &n_vivas, ins->arg2);
                    break;

                case IC_INDEX_R: // result = arg1[arg2]  (Destino = Vetor[Indice])
                    if (ins->result[0] != '\0') {
                        // Se o destino do dado lido do vetor não for usado depois, a leitura é inútil
                        if (!esta_viva(vivas, n_vivas, ins->result)) {
                            ins->op = IC_DESCONHECIDO;
                            mudou = 1;
                            continue;
                        }
                        remover_viva(vivas, &n_vivas, ins->result);
                    }
                    // O vetor base (arg1) e o índice (arg2) passam a estar vivos
                    adicionar_viva(vivas, &n_vivas, ins->arg1); 
                    adicionar_viva(vivas, &n_vivas, ins->arg2); 
                    break;

                case IC_INDEX_W: // result[arg1] = arg2  (Vetor[Indice] = Valor)
                    // Nota: Modificar o elemento de um vetor altera o vetor (result).
                    // Para ser conservador e correto: se o vetor em si está vivo no futuro,
                    // esta escrita é necessária.
                    if (ins->result[0] != '\0') {
                        if (!esta_viva(vivas, n_vivas, ins->result)) {
                            // Se o vetor inteiro morreu e não é mais lido, a escrita é morta
                            ins->op = IC_DESCONHECIDO;
                            mudou = 1;
                            continue;
                        }
                        // IMPORTANTE: Não removemos o vetor de 'vivas' aqui porque 
                        // uma escrita em um índice não mata as outras posições do vetor!
                    }
                    // O índice (arg1) e o valor atribuído (arg2) agora são necessários (estão vivos)
                    adicionar_viva(vivas, &n_vivas, ins->arg1); 
                    adicionar_viva(vivas, &n_vivas, ins->arg2); 
                    break;

                case IC_CALL:
                    if (ins->result[0] != '\0') {
                        remover_viva(vivas, &n_vivas, ins->result);
                    }
                    adicionar_viva(vivas, &n_vivas, ins->arg1);
                    adicionar_viva(vivas, &n_vivas, ins->arg2);
                    break;

                case IC_IF_GOTO:
                    adicionar_viva(vivas, &n_vivas, ins->arg1);
                    adicionar_viva(vivas, &n_vivas, ins->arg2);
                    tornar_todas_vivas(vivas, &n_vivas);
                    break;

                case IC_GOTO:
                    tornar_todas_vivas(vivas, &n_vivas);
                    break;

                case IC_LABEL:
                    reviver_variaveis_do_loop(vivas, &n_vivas, i);
                    break;

                case IC_PARAM:
                case IC_RETURN:
                    adicionar_viva(vivas, &n_vivas, ins->arg1);
                    adicionar_viva(vivas, &n_vivas, ins->arg2);
                    break;

                case IC_BEGIN_FUNC:
                case IC_END_FUNC:
                    n_vivas = 0; // Limpa as vivas nas bordas da função
                    break;

                default:
                    break;
            }
        }

        // Compactação do array físico
        if (mudou) {
            int novo_contador = 0;
            for (int i = 0; i < contador_instr; i++) {
                if (instrucoes[i].op != IC_DESCONHECIDO) {
                    if (novo_contador != i) {
                        instrucoes[novo_contador] = instrucoes[i];
                    }
                    novo_contador++;
                }
            }
            contador_instr = novo_contador;
            renumerar_instrucoes();
        }

    } while (mudou);
}

/* ══════════════════════════════════════════════════════════════════════
   INICIALIZAÇÃO E LIBERAÇÃO
   ══════════════════════════════════════════════════════════════════════ */

void codegen_init(void) {
    contador_temp  = 0;
    contador_label = 0;
    contador_instr = 0;

    if (instrucoes) {
        free(instrucoes);
        instrucoes = NULL;
    }

    instrucoes     = (InstrIC *)malloc(sizeof(InstrIC) * CAP_INICIAL);
    cap_instrucoes = instrucoes ? CAP_INICIAL : 0;
}

void codegen_liberar(void) {
    if (instrucoes) {
        free(instrucoes);
        instrucoes = NULL;
    }
    cap_instrucoes = 0;
    contador_instr = 0;
}

int codegen_num_instrucoes(void) {
    return contador_instr;
}

/* ══════════════════════════════════════════════════════════════════════
   GERAÇÃO DE TEMPORÁRIOS E RÓTULOS
   ══════════════════════════════════════════════════════════════════════
 *
 * ATENÇÃO: novo_temp() e novo_label() retornam ponteiros para buffers
 * alocados com malloc. O chamador é responsável por liberar com free()
 * quando não precisar mais, ou copiar com strncpy() para armazenamento
 * permanente (ex: campos ValorExpr.lugar no parser).
 * ══════════════════════════════════════════════════════════════════════ */

char *novo_temp(void) {
    char *buf = (char *)malloc(LUGAR_MAX);
    if (!buf) return NULL;
    snprintf(buf, LUGAR_MAX, "t%d", ++contador_temp);
    return buf;
}

char *novo_label(void) {
    char *buf = (char *)malloc(LUGAR_MAX);
    if (!buf) return NULL;
    snprintf(buf, LUGAR_MAX, "L%d", ++contador_label);
    return buf;
}

/* ══════════════════════════════════════════════════════════════════════
   EMISSÃO DE INSTRUÇÕES
   ══════════════════════════════════════════════════════════════════════ */

void emitir(OpcodeIC    op,
            const char *result,
            const char *arg1,
            const char *op_str,
            const char *arg2) {

    /* Garante capacidade */
    if (contador_instr >= cap_instrucoes) {
        int nova_cap = cap_instrucoes == 0 ? CAP_INICIAL : cap_instrucoes * 2;
        InstrIC *novo = (InstrIC *)realloc(instrucoes,
                                           sizeof(InstrIC) * nova_cap);
        if (!novo) {
            fprintf(stderr,
                "[CODEGEN] Falha ao alocar memória para instrução %d\n",
                contador_instr + 1);
            return;
        }
        instrucoes     = novo;
        cap_instrucoes = nova_cap;
    }

    InstrIC *ins = &instrucoes[contador_instr];
    ins->op      = op;
    ins->numero  = contador_instr + 1;

#define CP(dst, src) \
    strncpy((dst), (src) ? (src) : "", LUGAR_MAX - 1); \
    (dst)[LUGAR_MAX - 1] = '\0'

    CP(ins->result, result);
    CP(ins->arg1,   arg1);
    CP(ins->arg2,   arg2);

#undef CP

    strncpy(ins->op_str, op_str ? op_str : "", sizeof(ins->op_str) - 1);
    ins->op_str[sizeof(ins->op_str) - 1] = '\0';

    contador_instr++;
}

/* ══════════════════════════════════════════════════════════════════════
   IMPRESSÃO
   ══════════════════════════════════════════════════════════════════════
 *
 * Formato visual de cada opcode:
 *
 *   IC_ASSIGN    (N)  result = arg1
 *   IC_BINOP     (N)  result = arg1 op arg2
 *   IC_UNOP      (N)  result = op arg1
 *   IC_GOTO      (N)  goto result
 *   IC_IF_GOTO   (N)  ifFalse arg1 goto result
 *   IC_LABEL          result:                   (sem numeração)
 *   IC_PARAM     (N)  param arg1
 *   IC_CALL      (N)  result = call arg1, arg2  (ou só call se sem retorno)
 *   IC_RETURN    (N)  return arg1               (ou só return)
 *   IC_INDEX_R   (N)  result = arg1[arg2]
 *   IC_INDEX_W   (N)  result[arg1] = arg2
 *   IC_BEGIN_FUNC(N)  begin_func result
 *   IC_END_FUNC  (N)  end_func result
 * ══════════════════════════════════════════════════════════════════════ */

static void imprimir_instrucao(FILE *saida, const InstrIC *ins) {
    switch (ins->op) {

        case IC_ASSIGN:
            fprintf(saida, "  (%d)\t%s = %s\n",
                    ins->numero, ins->result, ins->arg1);
            break;

        case IC_BINOP:
            fprintf(saida, "  (%d)\t%s = %s %s %s\n",
                    ins->numero, ins->result,
                    ins->arg1, ins->op_str, ins->arg2);
            break;

        case IC_UNOP:
            fprintf(saida, "  (%d)\t%s = %s%s\n",
                    ins->numero, ins->result,
                    ins->op_str, ins->arg1);
            break;

        case IC_GOTO:
            fprintf(saida, "  (%d)\tgoto %s\n",
                    ins->numero, ins->result);
            break;

        case IC_IF_GOTO:
            fprintf(saida, "  (%d)\tifFalse %s goto %s\n",
                    ins->numero, ins->arg1, ins->result);
            break;

        case IC_LABEL:
            /* Rótulos ficam no início da linha, sem indentação nem número */
            fprintf(saida, "%s:\n", ins->result);
            break;

        case IC_PARAM:
            fprintf(saida, "  (%d)\tparam %s\n",
                    ins->numero, ins->arg1);
            break;
        
        case IC_ARRAY_DECL:
            fprintf(saida, "  (%d)\tarray %s[%s]\n",
                    ins->numero, ins->result, ins->arg1);
            break; 
            
        case IC_CALL:
            if (ins->result[0] != '\0')
                fprintf(saida, "  (%d)\t%s = call %s, %s\n",
                        ins->numero, ins->result, ins->arg1, ins->arg2);
            else
                fprintf(saida, "  (%d)\tcall %s, %s\n",
                        ins->numero, ins->arg1, ins->arg2);
            break;

        case IC_RETURN:
            if (ins->arg1[0] != '\0')
                fprintf(saida, "  (%d)\treturn %s\n",
                        ins->numero, ins->arg1);
            else
                fprintf(saida, "  (%d)\treturn\n", ins->numero);
            break;

        case IC_INDEX_R:
            fprintf(saida, "  (%d)\t%s = %s[%s]\n",
                    ins->numero, ins->result, ins->arg1, ins->arg2);
            break;

        case IC_INDEX_W:
            fprintf(saida, "  (%d)\t%s[%s] = %s\n",
                    ins->numero, ins->result, ins->arg1, ins->arg2);
            break;

        case IC_BEGIN_FUNC:
            fprintf(saida, "  (%d)\tbegin_func %s\n",
                    ins->numero, ins->result);
            break;

        case IC_END_FUNC:
            fprintf(saida, "  (%d)\tend_func %s\n",
                    ins->numero, ins->result);
            break;

        default:
            fprintf(saida, "  (%d)\t[instrução desconhecida: opcode %d]\n",
                    ins->numero, (int)ins->op);
            break;
    }
}

void codegen_imprimir(FILE *saida) {
    if (!saida) saida = stdout;

    fprintf(saida,
        "\n"
        "╔══════════════════════════════════════════════════════════════╗\n"
        "║          CÓDIGO INTERMEDIÁRIO DE TRÊS ENDEREÇOS              ║\n"
        "╚══════════════════════════════════════════════════════════════╝\n"
        "\n");

    if (contador_instr == 0) {
        fprintf(saida, "  (nenhuma instrução gerada)\n\n");
        return;
    }

    for (int i = 0; i < contador_instr; i++) {
        imprimir_instrucao(saida, &instrucoes[i]);
    }

    fprintf(saida,
        "\n"
        "  Total: %d instrução(ões)\n\n",
        contador_instr);
}

const InstrIC *codegen_get_instrucoes(int *n) {
    *n = contador_instr;
    return instrucoes;
}

/* ══════════════════════════════════════════════════════════════════════
   MAPEAMENTO DE OPERADORES: tokens Minionese → strings padrão IC
   ══════════════════════════════════════════════════════════════════════
 *
 * Use estas strings no campo op_str ao chamar emitir(IC_BINOP/IC_UNOP):
 *
 *   Aritméticos:
 *     TOK_OP_ADD  → "+"
 *     TOK_OP_SUB  → "-"
 *     TOK_OP_MUL  → "*"
 *     TOK_OP_DIV  → "/"
 *     TOK_OP_POW  → "**"
 *     TOK_OP_MOD  → "%"
 *
 *   Lógicos:
 *     TOK_OP_AND  → "&&"
 *     TOK_OP_OR   → "||"
 *     TOK_OP_NOT  → "!"       (IC_UNOP: result = !arg1)
 *
 *   Relacionais:
 *     TOK_OP_EQ   → "=="
 *     TOK_OP_NEQ  → "!="
 *     TOK_OP_GT   → ">"
 *     TOK_OP_LT   → "<"
 *     TOK_OP_GTE  → ">="
 *     TOK_OP_LTE  → "<="
 *
 *   Incremento/Decremento (IC_UNOP pós-fixado):
 *     TOK_OP_INC  → "++"      (result = arg1 + 1  ou  result = arg1; arg1++)
 *     TOK_OP_DEC  → "--"
 *
 * Exemplos de chamadas no parser:
 *
 *   // a + b
 *   emitir(IC_BINOP, t, $1.lugar, "+", $3.lugar);
 *
 *   // !cond
 *   emitir(IC_UNOP,  t, $2.lugar, "!", "");
 *
 *   // x++  (expande para dois endereços)
 *   emitir(IC_ASSIGN, t,      $1.lugar, "",  "");   // t = x
 *   emitir(IC_BINOP,  $1.lugar, $1.lugar, "+", "1"); // x = x + 1
 *
 *   // ifFalse cond goto L1
 *   emitir(IC_IF_GOTO, Lf, cond, "", "");
 *
 *   // begin_func / end_func
 *   emitir(IC_BEGIN_FUNC, "minhaFuncao", "", "", "");
 *   emitir(IC_END_FUNC,   "minhaFuncao", "", "", "");
 *
 * ══════════════════════════════════════════════════════════════════════ */
