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

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

/* ── Capacidade inicial da lista de instruções (cresce dinamicamente) ── */
#define CAP_INICIAL 256

/* ── Contadores globais ──────────────────────────────────────────────── */
static int contador_temp  = 0;
static int contador_label = 0;
static int contador_instr = 0;

/* ── Lista dinâmica de instruções ───────────────────────────────────── */
static InstrIC *instrucoes     = NULL;
static int      cap_instrucoes = 0;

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
