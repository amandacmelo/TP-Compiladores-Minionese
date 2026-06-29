/*
 * asm6502.h — Tradutor de Código Intermediário de Três Endereços
 *             para Assembly MOS6502
 *
 * Uso:
 *   ./asm6502 entrada.ic saida.asm
 *
 * Formato do arquivo de entrada (.ic):
 *   Uma instrução por linha. Linhas em branco e comentários (;) são ignorados.
 *
 *   Formatos aceitos:
 *     result = arg1              (IC_ASSIGN — cópia)
 *     result = arg1 OP arg2      (IC_BINOP  — binária)
 *     result = OP arg1           (IC_UNOP   — unária: ! -)
 *     goto label                 (IC_GOTO)
 *     ifFalse cond goto label    (IC_IF_GOTO)
 *     label:                     (IC_LABEL)
 *     param arg1                 (IC_PARAM)
 *     result = call func, nargs  (IC_CALL com retorno)
 *     call func, nargs           (IC_CALL sem retorno)
 *     return arg1                (IC_RETURN com valor)
 *     return                     (IC_RETURN sem valor)
 *     result = arg1[arg2]        (IC_INDEX_R)
 *     result[arg1] = arg2        (IC_INDEX_W)
 *     begin_func nome            (IC_BEGIN_FUNC)
 *     end_func nome              (IC_END_FUNC)
 *
 *   Números nos operandos são tratados como literais (#imm).
 *   Nomes começando com letra são variáveis/temporários (zero page).
 *
 * Mapa de memória zero page gerado:
 *   $00–$0F  reservado (uso interno / param stack)
 *   $10–$3F  variáveis de usuário (até 48 variáveis nomeadas)
 *   $40–$6F  temporários (t1, t2, …)
 *   $50       variável especial "__res__" — resultado observável fixo
 *   $70–$7F  param buffer (até 8 parâmetros em voo)
 *   $80–$FF  espaço livre / uso do programador
 */

#ifndef ASM6502_H
#define ASM6502_H

#include <stdio.h>
#include "CodTresEnd/codegen.h"

/* ── Tamanhos máximos ────────────────────────────────────────────────── */
#define NOME_MAX     64
#define LINHA_MAX   256
#define MAX_VARS    128   /* variáveis + temporários mapeáveis           */
#define MAX_PARAMS    8   /* profundidade máxima do buffer de params      */

/* ── Endereços base na zero page ─────────────────────────────────────── */
#define END_BASE_VAR    0x10   /* variáveis nomeadas de usuário           */
#define END_BASE_TEMP   0x40   /* temporários (t1, t2, …)                */
#define END_ESPECIAL    0x50   /* __res__ — resultado fixo observável     */
#define END_PARAM_BUF   0x70   /* buffer de parâmetros em voo            */
#define END_RETVAL      0x0E   /* endereço de retorno de função           */
#define END_TEMP_LABEL  0x0F   /* scratch de 1 byte para labels longos   */
#define END_TEMP_A      0x0A   /* scratch para spill seguro do A         */
#define END_TEMP_X      0x0B   /* scratch para spill seguro do X         */
#define END_TEMP_Y      0x0C   /* scratch para spill seguro do Y         */

/* ── Tipos de operando ───────────────────────────────────────────────── */
typedef enum {
    OP_LITERAL,    /* número inteiro, ex: 10, 255                        */
    OP_VARIAVEL,   /* nome mapeado para zero page                        */
    OP_LABEL,      /* rótulo de salto                                    */
    OP_VAZIO,      /* campo não utilizado nesta instrução                */
} TipoOperando;

/* ── Um operando ─────────────────────────────────────────────────────── */
typedef struct {
    TipoOperando tipo;
    char         nome[NOME_MAX];  /* usado quando tipo == OP_VARIAVEL ou OP_LABEL */
    int          valor;           /* usado quando tipo == OP_LITERAL              */
} Operando;



/* ── Entrada da tabela de símbolos (variável → endereço zero page) ─── */
typedef struct {
    char nome    [NOME_MAX];
    int  endereco;
    int  eh_temp;    /* 1 se for temporário (tN), 0 se for variável nomeada */
} EntradaVar;

/* ── Estado de um registrador do ISA 6502 ─────────────────────────── */
typedef enum {
    REGISTRO_LIVRE = 0,
    REGISTRO_OCUPADO = 1
} EstadoRegistro;

typedef enum {
    REG_A = 0,
    REG_X = 1,
    REG_Y = 2
} RegId;

typedef struct {
    EstadoRegistro estado;
    int ligado_loop;        /* 1 se o registrador está preso a um contador de loop ativo */
    char dono[NOME_MAX];    /* nome/valor associado ao conteúdo do registrador */
    int literal;            /* 1 se o conteúdo atual for um literal imediato */
    int dirty;              /* 1 se o valor precisa ser salvo antes de reutilizar */
} EstadoRegistrador;

/* ── Contexto global do tradutor ─────────────────────────────────────── */
typedef struct {
    EntradaVar vars      [MAX_VARS];
    int        num_vars;
    int        prox_var;   /* próximo endereço livre para variável          */
    int        prox_temp;  /* próximo endereço livre para temporário        */
    int        param_sp;   /* stack pointer do buffer de params (0–7)       */
    char       func_atual[NOME_MAX]; /* função corrente (para labels únicos)*/

    /*
     * Rastreio do acumulador para eliminar LDA/STA redundantes
     */
    char acumulador  [NOME_MAX]; /* nome da variável/temporário atualmente em A ou "" = desconhecido                      */
    int  acum_literal;           /* >= 0: A == #imm (valor); -1: não é literal     */
    int usa_mult;
    int usa_div;

    /* Gerenciador estrutural de registradores A/X/Y */
    EstadoRegistrador regs[3];
} ContextoASM;

/* ── API pública ─────────────────────────────────────────────────────── */

/* Inicializa o contexto (zera tabela, reseta ponteiros) */
void asm_init(ContextoASM *ctx);

/* Gerenciamento estrutural de registradores A/X/Y */
void asm_reg_init(ContextoASM *ctx);
void asm_reg_reset_statement(ContextoASM *ctx);
void asm_reg_set(ContextoASM *ctx, RegId reg, const char *dono, int ligado_loop, int literal);
void asm_reg_clear(ContextoASM *ctx, RegId reg);
int  asm_reg_esta_ocupado(const ContextoASM *ctx, RegId reg);
int  asm_reg_esta_ligado_loop(const ContextoASM *ctx, RegId reg);
void asm_reg_spill(FILE *saida, ContextoASM *ctx, RegId reg);
void asm_reg_restore(FILE *saida, ContextoASM *ctx, RegId reg);
int  asm_reg_requerir(FILE *saida, ContextoASM *ctx, RegId reg, const char *dono, int ligado_loop, int literal);

/* Lê arquivo .ic e preenche array de InstrIC; retorna número de instruções lidas */
int asm_ler_ic(const char *caminho, InstrIC *instrs, int capacidade);

/* Traduz array de InstrIC para assembly 6502 e escreve em saida */
void asm_traduzir(ContextoASM *ctx, const InstrIC *instrs, int n, FILE *saida);

/* Resolve ou aloca endereço zero page para um nome; retorna o endereço */
int asm_resolver_var(ContextoASM *ctx, const char *nome);

/* Imprime a tabela de símbolos gerada (para debug) */
void asm_imprimir_mapa(const ContextoASM *ctx, FILE *saida);

void asm_traduzir_codegen(FILE *saida, int mapa);

#endif /* ASM6502_H */