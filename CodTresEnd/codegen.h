/*
 * codegen.h — Geração de Código de Três Endereços para o Compilador Minionese
 *
 * Interface pública do módulo de geração de código intermediário.
 * Cada instrução tem a forma:
 *
 *   result = arg1 op arg2     (binária)
 *   result = op arg1          (unária)
 *   result = arg1             (cópia)
 *   goto label                (salto incondicional)
 *   ifFalse arg1 goto label   (salto condicional)
 *   label:                    (rótulo)
 *   param arg1                (passagem de argumento)
 *   result = call f, n        (chamada de função com retorno)
 *   call f, n                 (chamada de função sem retorno)
 *   return arg1               (retorno com valor)
 *   return                    (retorno sem valor)
 *   result = arg1[arg2]       (leitura de vetor)
 *   result[arg1] = arg2       (escrita em vetor)
 *   begin_func f              (início de função)
 *   end_func f                (fim de função)
 *
 * USO TÍPICO NO PARSER:
 *
 *   // Expressão aritmética:  t1 = a + b
 *   char *t = novo_temp();
 *   emitir(IC_BINOP, t, $1.lugar, "+", $3.lugar);
 *   strncpy($$.lugar, t, LUGAR_MAX - 1);
 *   free(t);
 *
 *   // Atribuição:  x = t1
 *   emitir(IC_ASSIGN, $1, $3.lugar, "", "");
 *
 *   // Condicional:
 *   char *Lf = novo_label();
 *   emitir(IC_IF_GOTO, Lf, $2.lugar, "", "");
 *   // ... corpo do then ...
 *   emitir(IC_LABEL, Lf, "", "", "");
 *   free(Lf);
 *
 *   // Função:
 *   emitir(IC_BEGIN_FUNC, "minhaFuncao", "", "", "");
 *   // ... corpo ...
 *   emitir(IC_END_FUNC, "minhaFuncao", "", "", "");
 */

#ifndef CODEGEN_H
#define CODEGEN_H

#include <stdio.h>

/* ── Tamanho máximo de um "lugar" (nome de temp, variável ou literal) ─── */
#define LUGAR_MAX 128

/* ── Opcodes das instruções intermediárias ───────────────────────────── */
typedef enum {
    IC_ASSIGN,      /* result = arg1                       (cópia simples)  */
    IC_BINOP,       /* result = arg1 op arg2               (binária)        */
    IC_UNOP,        /* result = op arg1                    (unária)         */
    IC_GOTO,        /* goto result                         (salto incond.)  */
    IC_IF_GOTO,     /* ifFalse arg1 goto result            (salto cond.)    */
    IC_LABEL,       /* result:                             (rótulo)         */
    IC_PARAM,       /* param arg1                          (arg de chamada) */
    IC_CALL,        /* result = call arg1, arg2            (chamada)        */
    IC_RETURN,      /* return arg1                         (retorno)        */
    IC_INDEX_R,     /* result = arg1[arg2]                 (lê vetor)       */
    IC_INDEX_W,     /* result[arg1] = arg2                 (escreve vetor)  */
    IC_BEGIN_FUNC,  /* begin_func result                   (início de func) */
    IC_END_FUNC,    /* end_func result                     (fim de func)    */
    IC_ARRAY_DECL,
    IC_DESCONHECIDO /* linha vazia, comentário ou formato inválido */
} OpcodeIC;

/* ── Uma instrução de três endereços ─────────────────────────────────── */
typedef struct InstrIC_s {
    OpcodeIC op;
    int      numero;            /* número de sequência (para listagem)     */
    char     result[LUGAR_MAX]; /* destino, rótulo de salto ou nome de func*/
    char     arg1  [LUGAR_MAX]; /* primeiro operando                       */
    char     arg2  [LUGAR_MAX]; /* segundo operando ou nº de args (IC_CALL)*/
    char     op_str[16];        /* operador textual para IC_BINOP/IC_UNOP  */
    /*
     * Semântica dos campos por opcode:
     *
     *   IC_ASSIGN    result = arg1
     *   IC_BINOP     result = arg1 op_str arg2
     *   IC_UNOP      result = op_str arg1
     *   IC_GOTO      goto result
     *   IC_IF_GOTO   ifFalse arg1 goto result
     *   IC_LABEL     result:
     *   IC_PARAM     param arg1
     *   IC_CALL      result = call arg1, arg2   (result vazio → sem retorno)
     *   IC_RETURN    return arg1                (arg1 vazio → sem valor)
     *   IC_INDEX_R   result = arg1[arg2]
     *   IC_INDEX_W   result[arg1] = arg2
     *   IC_BEGIN_FUNC  begin_func result
     *   IC_END_FUNC    end_func result
     */
} InstrIC;

/* ══════════════════════════════════════════════════════════════════════
   API PÚBLICA
   ══════════════════════════════════════════════════════════════════════ */

/*
 * Inicializa o módulo (zera contadores e lista de instruções).
 * Deve ser chamado uma vez antes de yyparse().
 */
void codegen_init(void);

/*
 * Gera um novo temporário único: t1, t2, t3, …
 * Retorna ponteiro alocado com malloc — o chamador deve liberar com free()
 * após copiar o nome para o campo ValorExpr.lugar.
 */
char *novo_temp(void);

/*
 * Gera um novo rótulo único: L1, L2, L3, …
 * Mesmo contrato de ownership do novo_temp().
 */
char *novo_label(void);

/*
 * Emite uma instrução intermediária e a adiciona à lista interna.
 *
 * Parâmetros (use "" para campos não aplicáveis ao opcode):
 *   op     — opcode da instrução
 *   result — campo result (destino, label de salto ou nome de função)
 *   arg1   — primeiro operando
 *   op_str — operador textual (IC_BINOP / IC_UNOP); "" nos demais
 *   arg2   — segundo operando ou número de argumentos (IC_CALL)
 *
 * Exemplos:
 *   emitir(IC_BINOP,    "t3", "t1", "+",  "t2");
 *   emitir(IC_ASSIGN,   "x",  "t3", "",   "");
 *   emitir(IC_IF_GOTO,  "L2", "t4", "",   "");
 *   emitir(IC_LABEL,    "L2", "",   "",   "");
 *   emitir(IC_PARAM,    "",   "a",  "",   "");
 *   emitir(IC_CALL,     "t5", "f",  "",   "2");
 *   emitir(IC_RETURN,   "",   "t5", "",   "");
 *   emitir(IC_BEGIN_FUNC, "f", "", "",   "");
 *   emitir(IC_END_FUNC,   "f", "", "",   "");
 * 
 */

void emitir(OpcodeIC    op,
            const char *result,
            const char *arg1,
            const char *op_str,
            const char *arg2);

/*
 * Executa constant propagation na lista interna de InstrIC.
 * Usos de variaveis com valor constante conhecido sao substituidos pelo
 * literal, e IC_BINOP/IC_UNOP com operandos inteiros constantes sao
 * reduzidas para IC_ASSIGN. A tabela interna e limpa em labels e inicio
 * de funcao para evitar propagar valores atraves de juncoes de controle.
 */
void codegen_otimizar_constantes(void);
void codegen_otimizar_subexpressoes(void);
void inserir_goto_inicial_para_main(void); 
void codegen_remover_copias_inuteis(void);

/*
 * Imprime todas as instruções emitidas em formato legível para stdout
 * (ou para o FILE* fornecido). Deve ser chamado após yyparse().
 *
 * Exemplo de saída:
 *   begin_func soma:
 *     (1)  t1 = a + b
 *     (2)  return t1
 *   end_func soma
 *   (3)  begin_func main
 *   ...
 */
void codegen_imprimir(FILE *saida);

/*
 * Libera toda a memória alocada pelo módulo.
 * Chamar após codegen_imprimir() no final do main().
 */
void codegen_liberar(void);

/*
 * Retorna o número total de instruções emitidas até o momento.
 */
int codegen_num_instrucoes(void);

void codegen_eliminar_codigo_morto(void);

const InstrIC *codegen_get_instrucoes(int *n);

#endif /* CODEGEN_H */
