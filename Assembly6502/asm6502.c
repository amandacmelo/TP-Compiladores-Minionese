/*
 * asm6502.c — Implementação do Tradutor IC → Assembly MOS6502
 */

#include "asm6502.h"

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

/* ══════════════════════════════════════════════════════════════════════
   UTILITÁRIOS INTERNOS
   ══════════════════════════════════════════════════════════════════════ */

/* Retorna 1 se a string representa um número inteiro (com ou sem sinal) */
static int eh_numero(const char *s) {
    if (!s || !*s) return 0;
    const char *p = s;
    if (*p == '-' || *p == '+') p++;
    if (!*p) return 0;
    while (*p) {
        if (!isdigit((unsigned char)*p)) return 0;
        p++;
    }
    return 1;
}

/* Converte um valor inteiro (possivelmente negativo) para a representacao
 * unsigned de 8 bits em complemento de dois (0-255), pois o simulador 6502
 * nao aceita sinal '-' em operandos imediatos #imm.
 * Ex: -1 -> 255, -2 -> 254, 10 -> 10 */
static int byte_imediato(int valor) {
    int b = valor % 256;
    if (b < 0) b += 256;
    return b;
}

/* Retorna 1 se valor é potência de 2 (positiva) */
static int eh_potencia_de_dois(int valor) {
    return valor > 0 && (valor & (valor - 1)) == 0;
}

/* Retorna log2 de uma potência de 2 (quantos shifts) */
static int log2_inteiro(int valor) {
    int shifts = 0;
    while (valor > 1) { valor >>= 1; shifts++; }
    return shifts;
}

/* Retorna 1 se nome é slot de parâmetro (__param0__, __param1__, ...) */
static int eh_param_slot(const char *nome, int *indice) {
    if (!nome || strncmp(nome, "__param", 7) != 0) return 0;
    const char *p = nome + 7;
    if (!isdigit((unsigned char)*p)) return 0;
    int idx = atoi(p);
    if (indice) *indice = idx;
    return 1;
}

/* Remove espaços no início e fim; modifica in-place */
static void trim(char *s) {
    if (!s) return;
    char *inicio = s;
    while (*inicio && isspace((unsigned char)*inicio)) inicio++;
    if (inicio != s) memmove(s, inicio, strlen(inicio) + 1);
    char *fim = s + strlen(s) - 1;
    while (fim >= s && isspace((unsigned char)*fim)) *fim-- = '\0';
}

/* Retorna 1 se nome é temporário (começa com 't' seguido de dígito) */
static int eh_temp(const char *nome) {
    if (!nome || nome[0] != 't') return 0;
    return isdigit((unsigned char)nome[1]);
}

/* ══════════════════════════════════════════════════════════════════════
   INICIALIZAÇÃO
   ══════════════════════════════════════════════════════════════════════ */

void asm_init(ContextoASM *ctx) {
    memset(ctx, 0, sizeof(*ctx));
    ctx->prox_var  = END_BASE_VAR;
    ctx->prox_temp = END_BASE_TEMP;
    ctx->param_sp  = 0;
    ctx->prox_array = 0x30;      
    ctx->num_arrays = 0; 

    /* Pré-registra a variável especial de resultado */
    strncpy(ctx->vars[0].nome, "__res__", NOME_MAX - 1);
    ctx->vars[0].endereco = END_ESPECIAL;
    ctx->vars[0].eh_temp  = 0;
    ctx->num_vars = 1;

    /* Rastreio do acumulador: começa desconhecido */
    ctx->acumulador[0] = '\0';
    ctx->acum_literal  = 0;
    ctx->acum_literal_valido = 0;
    ctx->usa_mult = 0;
}

/* ── Funções de rastreio do acumulador ──────────────────────────────── */

/* Invalida o rastreio — usado quando o conteúdo de A vira desconhecido */
static void acum_invalidar(ContextoASM *ctx) {
    ctx->acumulador[0] = '\0';
    ctx->acum_literal_valido = 0;
}

/* Registra que A agora contém o valor de uma variável/temporário */
static void acum_set_var(ContextoASM *ctx, const char *nome) {
    strncpy(ctx->acumulador, nome, NOME_MAX - 1); // Copia o valor, nome dda variável/temporário
    ctx->acumulador[NOME_MAX - 1] = '\0'; // Garante terminação nula
    ctx->acum_literal_valido = 0; // Indica que não é um literal
}

/* Registra que A agora contém um literal imediato */
static void acum_set_lit(ContextoASM *ctx, int valor) {
    ctx->acumulador[0] = '\0'; // Indica que não é uma variável/temporário
    ctx->acum_literal  = valor;
    ctx->acum_literal_valido = 1; // Literal válido, mesmo que valor seja negativo ou zero
}

/* Retorna 1 se A já contém a variável pedida */
static int acum_tem_var(const ContextoASM *ctx, const char *nome) {
    return !ctx->acum_literal_valido && // A não é um literal
           ctx->acumulador[0] != '\0' && // A contém algo
           strcmp(ctx->acumulador, nome) == 0; // A contém a variável/temporário pedida
}   

/* Retorna 1 se A já contém o literal pedido */
static int acum_tem_lit(const ContextoASM *ctx, int valor) {
    return ctx->acum_literal_valido && ctx->acum_literal == valor;
}

/* ══════════════════════════════════════════════════════════════════════
   TABELA DE SÍMBOLOS
   ══════════════════════════════════════════════════════════════════════ */

int asm_resolver_var(ContextoASM *ctx, const char *nome) {
    // 1. Verifica se é um vetor
    for (int i = 0; i < ctx->num_arrays; i++) {
        if (strcmp(ctx->arrays[i].nome, nome) == 0) {
            return ctx->arrays[i].endereco_base;
        }
    }
    /* Busca existente */
    for (int i = 0; i < ctx->num_vars; i++) {
        if (strcmp(ctx->vars[i].nome, nome) == 0)
            return ctx->vars[i].endereco;
    }
    /* Aloca novo */
    if (ctx->num_vars >= MAX_VARS) {
        fprintf(stderr, "[ASM] Limite de variáveis atingido (%d)\n", MAX_VARS);
        return 0xFF;
    }
    EntradaVar *v = &ctx->vars[ctx->num_vars++];
    strncpy(v->nome, nome, NOME_MAX - 1);
    v->nome[NOME_MAX - 1] = '\0';

    if (eh_temp(nome)) {
        v->eh_temp  = 1;
        v->endereco = ctx->prox_temp++;
        /* Pula o endereço especial $50 se necessário */
        if (ctx->prox_temp == END_ESPECIAL) ctx->prox_temp++;
    } else {
        v->eh_temp  = 0;
        v->endereco = ctx->prox_var++;
        /* Garante que não colide com área de temps ou especial */
        if (ctx->prox_var >= END_BASE_TEMP) ctx->prox_var = END_BASE_TEMP - 1;
    }
    return v->endereco;
}

void asm_imprimir_mapa(const ContextoASM *ctx, FILE *saida) {
    fprintf(saida, "; ── Mapa de variáveis (zero page) ──────────────────\n");
    for (int i = 0; i < ctx->num_vars; i++) {
        fprintf(saida, ";   %-20s → $%02X%s\n",
                ctx->vars[i].nome,
                ctx->vars[i].endereco,
                ctx->vars[i].eh_temp ? "  (temp)" : "");
    }
    fprintf(saida, "; ───────────────────────────────────────────────────\n\n");
}

/* ══════════════════════════════════════════════════════════════════════
   LEITURA DO ARQUIVO .IC
   ══════════════════════════════════════════════════════════════════════ */

/*
 * Parser linha a linha do formato .ic produzido pelo codegen.
 * Cada linha é classificada em um OpcodeIC e seus campos extraídos.
 */
static OpcodeIC parsear_linha(const char *linha, InstrIC *out, int numero) {
    char buf[LINHA_MAX];
    strncpy(buf, linha, LINHA_MAX - 1);
    buf[LINHA_MAX - 1] = '\0';
    trim(buf);

    memset(out, 0, sizeof(*out));
    out->numero = numero;
    out->op     = IC_DESCONHECIDO;

    if (buf[0] == '\0' || buf[0] == ';') return IC_DESCONHECIDO;

    /* Remove comentário inline */
    char *cmt = strchr(buf, ';');
    if (cmt) *cmt = '\0';
    trim(buf);

    /* ── label: ─────────────────────────────────────────────────────── */
    int len = (int)strlen(buf);
    if (len > 1 && buf[len - 1] == ':') {
        strncpy(out->result, buf, len - 1);
        out->result[len - 1] = '\0';
        out->op = IC_LABEL;
        return IC_LABEL;
    }

    /* ── goto LABEL ─────────────────────────────────────────────────── */
    if (strncmp(buf, "goto ", 5) == 0) {
        strncpy(out->result, buf + 5, NOME_MAX - 1);
        trim(out->result);
        out->op = IC_GOTO;
        return IC_GOTO;
    }

    /* ── ifFalse COND goto LABEL ─────────────────────────────────────── */
    if (strncmp(buf, "ifFalse ", 8) == 0) {
        char cond[NOME_MAX], lbl[NOME_MAX];
        if (sscanf(buf + 8, "%63s goto %63s", cond, lbl) == 2) {
            strncpy(out->arg1,   cond, NOME_MAX - 1);
            strncpy(out->result, lbl,  NOME_MAX - 1);
            out->op = IC_IF_GOTO;
            return IC_IF_GOTO;
        }
    }

    /* ── param ARG ───────────────────────────────────────────────────── */
    if (strncmp(buf, "param ", 6) == 0) {
        strncpy(out->arg1, buf + 6, NOME_MAX - 1);
        trim(out->arg1);
        out->op = IC_PARAM;
        return IC_PARAM;
    }

    /* ── return [ARG] ────────────────────────────────────────────────── */
    if (strncmp(buf, "return", 6) == 0) {
        const char *resto = buf + 6;
        while (*resto && isspace((unsigned char)*resto)) resto++;
        strncpy(out->arg1, resto, NOME_MAX - 1);
        trim(out->arg1);
        out->op = IC_RETURN;
        return IC_RETURN;
    }

    /* ── begin_func NOME ─────────────────────────────────────────────── */
    if (strncmp(buf, "begin_func ", 11) == 0) {
        strncpy(out->result, buf + 11, NOME_MAX - 1);
        trim(out->result);
        out->op = IC_BEGIN_FUNC;
        return IC_BEGIN_FUNC;
    }

    /* ── end_func NOME ───────────────────────────────────────────────── */
    if (strncmp(buf, "end_func ", 9) == 0) {
        strncpy(out->result, buf + 9, NOME_MAX - 1);
        trim(out->result);
        out->op = IC_END_FUNC;
        return IC_END_FUNC;
    }

    /* ── call func, nargs (sem retorno) ──────────────────────────────── */
    if (strncmp(buf, "call ", 5) == 0) {
        char func[NOME_MAX];
        int  nargs = 0;
        if (sscanf(buf + 5, "%63[^,], %d", func, &nargs) >= 1) {
            strncpy(out->arg1, func, NOME_MAX - 1);
            snprintf(out->arg2, NOME_MAX, "%d", nargs);
            out->op = IC_CALL;
            return IC_CALL;
        }
    }

    /* ── RESULT[IDX] = ARG (IC_INDEX_W) ─────────────────────────────── */
    {
        char lhs[NOME_MAX], idx[NOME_MAX], rhs[NOME_MAX];
        if (sscanf(buf, "%63[^[][%63[^]]] = %63s", lhs, idx, rhs) == 3) {
            strncpy(out->result, lhs, NOME_MAX - 1);
            strncpy(out->arg1,   idx, NOME_MAX - 1);
            strncpy(out->arg2,   rhs, NOME_MAX - 1);
            out->op = IC_INDEX_W;
            return IC_INDEX_W;
        }
    }

    /* ── RESULT = … ──────────────────────────────────────────────────── */
    char *eq = strstr(buf, " = ");
    if (!eq) return IC_DESCONHECIDO;

    /* Extrai lado esquerdo */
    int llen = (int)(eq - buf);
    strncpy(out->result, buf, llen < NOME_MAX ? llen : NOME_MAX - 1);
    out->result[llen] = '\0';
    trim(out->result);

    const char *rhs = eq + 3;

    /* ── RESULT = call func, nargs ───────────────────────────────────── */
    if (strncmp(rhs, "call ", 5) == 0) {
        char func[NOME_MAX];
        int  nargs = 0;
        if (sscanf(rhs + 5, "%63[^,], %d", func, &nargs) >= 1) {
            strncpy(out->arg1, func, NOME_MAX - 1);
            snprintf(out->arg2, NOME_MAX, "%d", nargs);
            out->op = IC_CALL;
            return IC_CALL;
        }
    }

    /* ── RESULT = ARG1[ARG2] (IC_INDEX_R) ───────────────────────────── */
    {
        char base[NOME_MAX], idx[NOME_MAX];
        if (sscanf(rhs, "%63[^[][%63[^]]", base, idx) == 2) {
            strncpy(out->arg1, base, NOME_MAX - 1);
            strncpy(out->arg2, idx,  NOME_MAX - 1);
            out->op = IC_INDEX_R;
            return IC_INDEX_R;
        }
    }

    /* ── RESULT = OP ARG1 (unário: ! ou -) ──────────────────────────── */
    if (rhs[0] == '!' || (rhs[0] == '-' && !isdigit((unsigned char)rhs[1]))) {
        out->op_str[0] = rhs[0];
        out->op_str[1] = '\0';
        strncpy(out->arg1, rhs + 1, NOME_MAX - 1);
        trim(out->arg1);
        out->op = IC_UNOP;
        return IC_UNOP;
    }

    /* ── RESULT = ARG1 OP ARG2 (binário) ────────────────────────────── */
    {
        char a1[NOME_MAX], op[16], a2[NOME_MAX];
        /* Tenta formato: ARG1 OP ARG2 */
        if (sscanf(rhs, "%63s %15s %63s", a1, op, a2) == 3) {
            strncpy(out->arg1,   a1, NOME_MAX - 1);
            strncpy(out->op_str, op, 15);
            strncpy(out->arg2,   a2, NOME_MAX - 1);
            out->op = IC_BINOP;
            return IC_BINOP;
        }
    }

    /* ── RESULT = ARG1 (assign simples) ─────────────────────────────── */
    strncpy(out->arg1, rhs, NOME_MAX - 1);
    trim(out->arg1);
    out->op = IC_ASSIGN;
    return IC_ASSIGN;
}

int asm_ler_ic(const char *caminho, InstrIC *instrs, int capacidade) {
    FILE *f = fopen(caminho, "r");
    if (!f) {
        fprintf(stderr, "[ASM] Não foi possível abrir '%s'\n", caminho);
        return -1;
    }

    char linha[LINHA_MAX];
    int  n      = 0;
    int  numero = 1;

    while (fgets(linha, LINHA_MAX, f)) {
        /* Remove número de instrução prefixado: "  (N)\t" */
        char *p = linha;
        while (*p && isspace((unsigned char)*p)) p++;
        if (*p == '(') {
            while (*p && *p != ')') p++;
            if (*p == ')') p++;
            while (*p && isspace((unsigned char)*p)) p++;
        }

        if (n >= capacidade) {
            fprintf(stderr, "[ASM] Capacidade de instruções excedida (%d)\n", capacidade);
            break;
        }

        OpcodeIC op = parsear_linha(p, &instrs[n], numero++);
        if (op != IC_DESCONHECIDO) n++;
    }

    fclose(f);
    return n;
}

/* ══════════════════════════════════════════════════════════════════════
   EMISSÃO DE ASSEMBLY
   ══════════════════════════════════════════════════════════════════════ */

/* Emite load do operando no acumulador A (pula se A já tem o valor) */
static void emit_lda(ContextoASM *ctx, const char *operando, FILE *out) {
    int idx_param;
    if (eh_numero(operando)) {
        int val = atoi(operando); // Converte o operando para um inteiro
        if (acum_tem_lit(ctx, val)) { // Se A já contém o literal, não emite LDA
            fprintf(out, ";  LDA #%d omitido — A já contém %d\n", byte_imediato(val), byte_imediato(val));
            return;
        }
        fprintf(out, "LDA #%d\n", byte_imediato(val));
        acum_set_lit(ctx, val);
    } else if (eh_param_slot(operando, &idx_param)) { 
        int end = END_PARAM_BUF + idx_param;
        fprintf(out, "LDA $%02X\t\t; param[%d]\n", end, idx_param);
        acum_invalidar(ctx);   /* não rastreamos o slot como "variável" comum */
    } else {
        if (acum_tem_var(ctx, operando)) { // Se A já contém a variável, não emite LDA
            fprintf(out, ";  LDA $%02X omitido — A já contém %s\n",
                    asm_resolver_var(ctx, operando), operando);
            return;
        }
        int end = asm_resolver_var(ctx, operando);
        fprintf(out, "LDA $%02X\t\t; %s\n", end, operando);
        acum_set_var(ctx, operando);
    }
}

/* Emite store do acumulador A no destino e atualiza rastreio */
static void emit_sta(ContextoASM *ctx, const char *dest, FILE *out) {
    int end = asm_resolver_var(ctx, dest);
    fprintf(out, "STA $%02X\t\t; %s\n", end, dest);
    /*
     * Após STA dest, A ainda contém o valor que acabou de ser guardado.
     * Registrar dest como conteúdo do acumulador permite que um
     * LDA dest imediatamente posterior seja eliminado.
     *
     * Se A continha um literal, o rastreio de literal permanece válido
     * (STA não muda A), mas também registramos dest para
     * capturar "LDA dest" subsequente.
     */
    if (ctx->acum_literal_valido) {
        /* A tem um literal conhecido: manter rastreio do literal E */
        strncpy(ctx->acumulador, dest, NOME_MAX - 1);  // Atualiza o nome da variável/temporário em A
        ctx->acumulador[NOME_MAX - 1] = '\0'; // Garante terminação nula
    } else {
        acum_set_var(ctx, dest); // A contém o valor de dest agora
    } 
}

/* Contador global de labels auxiliares para evitar colisão */
static int label_aux = 0;

/*
 * Traduz IC_BINOP.
 * Operadores relacionais geram um padrão compare + branch + load 0/1.
 * Operadores aritméticos usam ADC/SBC diretamente.
 * && e || são expandidos via short-circuit simplificado.
 */
static void traduzir_binop(ContextoASM *ctx, const InstrIC *ins, FILE *out) {
    const char *op  = ins->op_str;
    const char *a1  = ins->arg1;
    const char *a2  = ins->arg2;
    const char *res = ins->result;
    int id = ++label_aux;
    

    /* ── Adição ──────────────────────────────────────────────────────── */
    if (strcmp(op, "+") == 0) {
        emit_lda(ctx, a1, out);
        fprintf(out, "CLC\n");
        if (eh_numero(a2)) fprintf(out, "ADC #%d\n", byte_imediato(atoi(a2)));
        else fprintf(out, "ADC $%02X\t\t; %s\n", asm_resolver_var(ctx, a2), a2);
        acum_invalidar(ctx);   /* ADC modifica A com resultado desconhecido pois o operando é uma variável */
        emit_sta(ctx, res, out);
        return;
    }

    /* ── Subtração ───────────────────────────────────────────────────── */
    if (strcmp(op, "-") == 0) {
        emit_lda(ctx, a1, out);
        fprintf(out, "SEC\n");
        if (eh_numero(a2)) fprintf(out, "SBC #%d\n", byte_imediato(atoi(a2)));
        else fprintf(out, "SBC $%02X\t\t; %s\n", asm_resolver_var(ctx, a2), a2);
        acum_invalidar(ctx);   /* SBC modifica A mas não sabemos o valor exato */
        emit_sta(ctx, res, out);
        return;
    }

    /* ── Multiplicação com otimização de substituir multiplicação por shifts ────────────────────────────────────────────────── */
    
        if (strcmp(op, "*") == 0) {
        int valor;
        const char *var_operand;

        if (eh_numero(a1) && eh_potencia_de_dois(atoi(a1))) {
            valor = atoi(a1);
            var_operand = a2;
        } else if (eh_numero(a2) && eh_potencia_de_dois(atoi(a2))) {
            valor = atoi(a2);
            var_operand = a1;
        } else {
            /* Carrega operandos nos slots de parâmetro antes de chamar MULT */
            ctx->usa_mult = 1;
            emit_lda(ctx, a1, out);
            fprintf(out, "STA $%02X\t\t; param_mult[0] = %s\n", END_PARAM_BUF, a1);
            emit_lda(ctx, a2, out);
            fprintf(out, "STA $%02X\t\t; param_mult[1] = %s\n", END_PARAM_BUF + 1, a2);
            fprintf(out, "JSR MULT\n");
            fprintf(out, "LDA $%02X\t\t; retval MULT\n", END_RETVAL);
            emit_sta(ctx, res, out);
            return;
        }

        /* Potência de 2: usa ASL */
        int shifts = log2_inteiro(valor);
        emit_lda(ctx, var_operand, out);
        for (int s = 0; s < shifts; s++) {
            fprintf(out, "ASL A\n");
        }
        emit_sta(ctx, res, out);
        return;
    }
    /* ── AND lógico (&&) ─────────────────────────────────────────────── */
    if (strcmp(op, "&&") == 0) {
        /*
         * t = a && b
         * if a == 0 → t = 0, pula
         * if b == 0 → t = 0, pula
         * t = 1
         */
        char lfalse[32], ldone[32];
        snprintf(lfalse, 32, "_and_f_%d", id);
        snprintf(ldone,  32, "_and_d_%d", id);
        emit_lda(ctx, a1, out);
        fprintf(out, "CMP #0\nBEQ %s\n", lfalse);
        emit_lda(ctx, a2, out);
        fprintf(out, "CMP #0\nBEQ %s\n", lfalse);
        fprintf(out, "LDA #1\n");
        fprintf(out, "JMP %s\n", ldone);
        fprintf(out, "%s:\n", lfalse);  acum_set_lit(ctx, 1);  
        fprintf(out, "LDA #0\n");       acum_set_lit(ctx, 0);
        fprintf(out, "%s:\n", ldone);   acum_invalidar(ctx); 
        emit_sta(ctx, res, out);
        return;
    }

    /* ── OR lógico (||) ──────────────────────────────────────────────── */
    if (strcmp(op, "||") == 0) {
        char ltrue[32], ldone[32];
        snprintf(ltrue, 32, "_or_t_%d", id);
        snprintf(ldone, 32, "_or_d_%d", id);
        emit_lda(ctx, a1, out);
        fprintf(out, "CMP #0\nBNE %s\n", ltrue);
        emit_lda(ctx, a2, out);
        fprintf(out, "CMP #0\nBNE %s\n", ltrue);
        fprintf(out, "LDA #0\nJMP %s\n", ldone);
        fprintf(out, "%s:\n", ltrue);   acum_invalidar(ctx);   
        fprintf(out, "LDA #1\n");       acum_set_lit(ctx, 1);
        fprintf(out, "%s:\n", ldone);   acum_invalidar(ctx);   
        emit_sta(ctx, res, out);
        return;
    }

    /*
     * ── Operadores relacionais ────────────────────────────────────────
     *
     * Padrão geral:
     *   LDA a1
     *   CMP a2        ; seta N, Z, C
     *   LDA #1        ; assume verdadeiro
     *   Bxx _true_N   ; branch se condição verdadeira
     *   LDA #0
     * _true_N:
     *   STA res
     *
     * Flags após CMP a1, a2  (sem sinal, unsigned):
     *   C=0, Z=0  → a1 < a2
     *   C=1, Z=0  → a1 > a2
     *   C=1, Z=1  → a1 == a2
     *
     * BCC = branch if C clear = a1 < a2
     * BCS = branch if C set   = a1 >= a2
     * BEQ = branch if Z set   = a1 == a2
     * BNE = branch if Z clear = a1 != a2
     * BCS+BNE combinados para a1 > a2 (C=1 e Z=0)
     */

    char ltrue[32], lfalse[32], ldone[32];
    snprintf(ltrue, 32, "_cmp_t_%d", id);
    snprintf(lfalse, 32, "_cmp_f_%d", id);
    snprintf(ldone, 32, "_cmp_d_%d", id);

    emit_lda(ctx, a1, out);
    if (eh_numero(a2)) fprintf(out, "CMP #%d\n", byte_imediato(atoi(a2)));
    else fprintf(out, "CMP $%02X\t\t; %s\n", asm_resolver_var(ctx, a2), a2);

    if (strcmp(op, "<") == 0) {
        fprintf(out, "BCC %s\n", ltrue);
    } else if (strcmp(op, "<=") == 0) {
        fprintf(out, "BCC %s\nBEQ %s\n", ltrue, ltrue);
    } else if (strcmp(op, "==") == 0) {
        fprintf(out, "BEQ %s\n", ltrue);
    } else if (strcmp(op, "!=") == 0) {
        fprintf(out, "BNE %s\n", ltrue);
    } else if (strcmp(op, ">") == 0) {
        fprintf(out, "BEQ %s\nBCS %s\n", lfalse, ltrue);
    } else if (strcmp(op, ">=") == 0) {
        fprintf(out, "BCS %s\n", ltrue);
    } else {
        fprintf(stderr, "[ASM] Operador binário desconhecido: '%s'\n", op);
        fprintf(out, "; [ERRO] operador '%s' não suportado\n", op);
        return;
    }

    fprintf(out, "%s:\n", lfalse);
    fprintf(out, "LDA #0\n");
    fprintf(out, "JMP %s\n", ldone);
    fprintf(out, "%s:\n", ltrue);
    fprintf(out, "LDA #1\n");
    acum_invalidar(ctx);
    fprintf(out, "%s:\n", ldone);
    emit_sta(ctx, res, out);
}

/* ── Tradução de IC_UNOP ─────────────────────────────────────────────── */
static void traduzir_unop(ContextoASM *ctx, const InstrIC *ins, FILE *out) {
    const char *op  = ins->op_str;
    const char *a1  = ins->arg1;
    const char *res = ins->result;
    int id = ++label_aux;

    if (strcmp(op, "-") == 0) {
        /* negação: res = 0 - a1 */
        fprintf(out, "LDA #0\nSEC\n");
        acum_set_lit(ctx, 0);
        if (eh_numero(a1)) fprintf(out, "SBC #%d\n", byte_imediato(atoi(a1)));
        else fprintf(out, "SBC $%02X\t\t; %s\n", asm_resolver_var(ctx, a1), a1);
        acum_invalidar(ctx);   /* SBC modifica A */
        emit_sta(ctx, res, out);
        return;
    }

    if (strcmp(op, "!") == 0) {
        /* NOT lógico: res = (a1 == 0) ? 1 : 0
         *   LDA a1
         *   CMP #0
         *   LDA #1
         *   BEQ _not_t_N   ; se a1==0, fica com 1
         *   LDA #0
         * _not_t_N:
         */
        char ltrue[32], ldone[32];
        snprintf(ltrue, 32, "_not_t_%d", id);
        snprintf(ldone, 32, "_not_d_%d", id);
        emit_lda(ctx, a1, out);
        fprintf(out, "CMP #0\n");
        fprintf(out, "BEQ %s\n", ltrue);
        fprintf(out, "LDA #0\n");
        fprintf(out, "JMP %s\n", ldone);
        fprintf(out, "%s:\n", ltrue);
        fprintf(out, "LDA #1\n");
        fprintf(out, "%s:\n", ldone);
        acum_invalidar(ctx);
        emit_sta(ctx, res, out);
        return;
    }

    fprintf(stderr, "[ASM] Operador unário desconhecido: '%s'\n", op);
    fprintf(out, "; [ERRO] operador unário '%s' não suportado\n", op);
}
/* ── Rotina de multiplicação (soma repetida) ───────────────────────── */
static void emitir_rotina_mult(FILE *out)
{
    fprintf(out,
        "\n; ── rotina de multiplicação ───────────────────────\n"
        "MULT:\n"
        "    LDA #0\n"
        "    STA $0E\n"              /* resultado */

        "loop_mult:\n"
        "    LDA $71\n"              /* multiplicador */
        "    BEQ fim_mult\n"

        "    DEC $71\n"

        "    CLC\n"
        "    LDA $0E\n"
        "    ADC $70\n"              /* soma o multiplicando */
        "    STA $0E\n"

        "    JMP loop_mult\n"

        "fim_mult:\n"
        "    RTS\n\n");
}

static void asm_alocar_array(ContextoASM *ctx, const char *nome, int tamanho) {
    if (ctx->num_arrays >= MAX_ARRAYS) {
        fprintf(stderr, "[ASM] Limite de vetores excedido\n");
        return;
    }
    // Verifica se já existe
    for (int i = 0; i < ctx->num_arrays; i++) {
        if (strcmp(ctx->arrays[i].nome, nome) == 0) {
            return; // Já alocado
        }
    }
    EntradaArray *arr = &ctx->arrays[ctx->num_arrays++];
    strncpy(arr->nome, nome, NOME_MAX - 1);
    arr->nome[NOME_MAX - 1] = '\0';
    arr->endereco_base = ctx->prox_array;
    arr->tamanho = tamanho;
    ctx->prox_array += tamanho;
    fprintf(stderr, "[ASM] Array %s alocado em $%02X\n", nome, arr->endereco_base);
}


/* ══════════════════════════════════════════════════════════════════════
   TRADUTOR PRINCIPAL
   ══════════════════════════════════════════════════════════════════════ */

void asm_traduzir(ContextoASM *ctx, const InstrIC *instrs, int n, FILE *out) {


    /*
     * Primeira passagem — dois sub-passos:
     *
     * 1. Coleta todos os nomes que são rótulos (IC_LABEL e destinos de
     *    IC_GOTO / IC_IF_GOTO), para que não sejam alocados como variáveis.
     * 2. Registra variáveis e temporários reais na tabela de símbolos.
     */

    /* Sub-passo 1: coleta rótulos */
#define MAX_LABELS 256
    char labels[MAX_LABELS][NOME_MAX];
    int  num_labels = 0;

    for (int i = 0; i < n; i++) {
        const InstrIC *ins = &instrs[i];
        const char *lbl = NULL;
        if (ins->op == IC_LABEL)    lbl = ins->result;
        if (ins->op == IC_GOTO)     lbl = ins->result;
        if (ins->op == IC_IF_GOTO)  lbl = ins->result;
        if (lbl && lbl[0] && num_labels < MAX_LABELS) {
            /* verifica duplicata */
            int dup = 0;
            for (int j = 0; j < num_labels; j++)
                if (strcmp(labels[j], lbl) == 0) { dup = 1; break; }
            if (!dup) strncpy(labels[num_labels++], lbl, NOME_MAX - 1);
        }
    }

    /* Retorna 1 se o nome é um rótulo conhecido */
#define eh_label(nome) ({ \
    int _r = 0; \
    for (int _j = 0; _j < num_labels; _j++) \
        if (strcmp(labels[_j], (nome)) == 0) { _r = 1; break; } \
    _r; \
})
    for (int i = 0; i < n; i++) {
        const InstrIC *ins = &instrs[i];
        if (ins->op == IC_ARRAY_DECL) {
            int tamanho = atoi(ins->arg1);
            asm_alocar_array(ctx, ins->result, tamanho);
            continue; // pula a alocação normal
        }
    }

    /* Sub-passo 2: registra variáveis (exclui rótulos) */
    for (int i = 0; i < n; i++) {
        const InstrIC *ins = &instrs[i];

        /* result: apenas se não for label, goto, begin/end_func */
        if (ins->result[0] &&
            ins->op != IC_LABEL && ins->op != IC_GOTO &&
            ins->op != IC_IF_GOTO && ins->op != IC_BEGIN_FUNC &&
            ins->op != IC_END_FUNC && !eh_label(ins->result))
            asm_resolver_var(ctx, ins->result);

        /* arg1: exclui destinos de salto e nomes de função */
        if (ins->arg1[0] && !eh_numero(ins->arg1) &&
            ins->op != IC_GOTO && ins->op != IC_IF_GOTO &&
            ins->op != IC_CALL && ins->op != IC_BEGIN_FUNC &&
            ins->op != IC_END_FUNC && !eh_label(ins->arg1) &&
            strncmp(ins->arg1, "__param", 7) != 0)  
            asm_resolver_var(ctx, ins->arg1);

        /* arg2: exclui nomes de função (IC_CALL) e rótulos */
        if (ins->arg2[0] && !eh_numero(ins->arg2) &&
            ins->op != IC_CALL && !eh_label(ins->arg2))
            asm_resolver_var(ctx, ins->arg2);
    }

#undef eh_label
#undef MAX_LABELS

    /* Imprime mapa de variáveis como comentário no topo */
    asm_imprimir_mapa(ctx, out);

    /* ── Segunda passagem: geração de código ─────────────────────────── */
    for (int i = 0; i < n; i++) {
        const InstrIC *ins = &instrs[i];

        /* Separa visualmente instruções não-estruturais */
        if (ins->op != IC_LABEL && ins->op != IC_BEGIN_FUNC &&
            ins->op != IC_END_FUNC)
            fprintf(out, "\n");

        switch (ins->op) {

            /* ── Rótulo ─────────────────────────────────────────────── */
            case IC_LABEL:
                /* Ponto de entrada de desvio: A pode vir de outro caminho */
                acum_invalidar(ctx);
                fprintf(out, "\n%s:\n", ins->result);
                break;

            /* ── Cópia simples: result = arg1 ───────────────────────── */
            case IC_ASSIGN:
                emit_lda(ctx, ins->arg1, out);
                emit_sta(ctx, ins->result, out);
                break;

            /* ── Operação binária ───────────────────────────────────── */
            case IC_BINOP:
                traduzir_binop(ctx, ins, out);
                break;

            /* ── Operação unária ────────────────────────────────────── */
            case IC_UNOP:
                traduzir_unop(ctx, ins, out);
                break;

            /* ── Salto incondicional ────────────────────────────────── */
            case IC_GOTO:
                fprintf(out, "JMP %s\n", ins->result);
                acum_invalidar(ctx);
                break;

            /*
             * ── Salto condicional: ifFalse cond goto label ───────────
             *
             * Carrega a condição, compara com 0.
             * Se igual a 0 (falso), salta.
             * Após o BEQ dois fluxos convergem na instrução seguinte.
             */
            case IC_IF_GOTO:
                emit_lda(ctx, ins->arg1, out);
                fprintf(out, "CMP #0\n");
                fprintf(out, "BEQ %s\n", ins->result);
                acum_invalidar(ctx);
                break;

            /*
             * ── Parâmetro: param arg ─────────────────────────────────
             *
             * Parâmetros são empilhados no buffer de params ($70+).
             * O índice é redefinido a cada begin_func / call.
             */
            case IC_PARAM:
                emit_lda(ctx, ins->arg1, out);
                fprintf(out, "STA $%02X\t\t; param[%d] = %s\n",
                        END_PARAM_BUF + ctx->param_sp,
                        ctx->param_sp,
                        ins->arg1);
                /* STA direto: registrar manualmente que A ainda tem arg1 */
                acum_set_var(ctx, ins->arg1);
                ctx->param_sp++;
                break;

            /*
             * ── Chamada de função ────────────────────────────────────
             *
             * JSR para o rótulo da função.
             * Se houver retorno, copia de $0E (END_RETVAL) para result.
             */
            case IC_CALL:
                /* salva variáveis "normais" (não-temp) antes da chamada,
                pois a chamada pode sobrescrevê-las recursivamente */
                for (int v = 0; v < ctx->num_vars; v++) {
                    if (!ctx->vars[v].eh_temp && ctx->vars[v].endereco != END_ESPECIAL) {
                        fprintf(out, "LDA $%02X\t\t; salva %s\n",
                                ctx->vars[v].endereco, ctx->vars[v].nome);
                        fprintf(out, "PHA\n");
                    }
                }
                fprintf(out, "JSR %s\n", ins->arg1);
                ctx->param_sp = 0;
                acum_invalidar(ctx);   
                for (int v = ctx->num_vars - 1; v >= 0; v--) {
                    if (!ctx->vars[v].eh_temp && ctx->vars[v].endereco != END_ESPECIAL) {
                        fprintf(out, "PLA\n");
                        fprintf(out, "STA $%02X\t\t; restaura %s\n",
                                ctx->vars[v].endereco, ctx->vars[v].nome);
                    }
                }
                acum_invalidar(ctx);
                if (ins->result[0]) {
                    fprintf(out, "LDA $%02X\t\t; retval\n", END_RETVAL);
                    acum_invalidar(ctx); 
                    emit_sta(ctx, ins->result, out);
                }
                break;

            /*
             * ── Retorno de função ────────────────────────────────────
             *
             * Se houver valor, armazena em $0E (END_RETVAL) antes do RTS.
             */
            case IC_RETURN:
                if (ins->arg1[0]) {
                    emit_lda(ctx, ins->arg1, out);
                    fprintf(out, "STA $%02X\t\t; retval\n", END_RETVAL);
                }
                fprintf(out, "RTS\n");
                acum_invalidar(ctx);
                break;

            /*
             * ── Leitura de vetor: result = base[idx] ─────────────────
             *
             * Usa indexação zero page,X:
             *   LDX idx
             *   LDA base,X
             *   STA result
             */
            case IC_INDEX_R: {
                int base_end = asm_resolver_var(ctx, ins->arg1);
                if (eh_numero(ins->arg2)) {
                    fprintf(out, "LDX #%d\n", byte_imediato(atoi(ins->arg2)));
                } else {
                    fprintf(out, "LDX $%02X\t\t; idx = %s\n",
                            asm_resolver_var(ctx, ins->arg2), ins->arg2);
                }
                fprintf(out, "LDA $%02X,X\t; %s[idx]\n", base_end, ins->arg1);
                acum_invalidar(ctx);   /* LDA indexado: valor depende do índice */
                emit_sta(ctx, ins->result, out);
                break;
            }

            /*
             * ── Escrita em vetor: base[idx] = src ────────────────────
             *
             *   LDX idx
             *   LDA src
             *   STA base,X
             */
            case IC_INDEX_W: {
                int base_end = asm_resolver_var(ctx, ins->result);
                if (eh_numero(ins->arg1)) {
                    fprintf(out, "LDX #%d\n", byte_imediato(atoi(ins->arg1)));
                } else {
                    fprintf(out, "LDX $%02X\t\t; idx = %s\n",
                            asm_resolver_var(ctx, ins->arg1), ins->arg1);
                }
                emit_lda(ctx, ins->arg2, out);
                fprintf(out, "STA $%02X,X\t; %s[idx] = %s\n",
                        base_end, ins->result, ins->arg2);
                acum_invalidar(ctx);   /* STA indexado: não rastreamos base[X] */
                break;
            }

            /* ── Início de função ───────────────────────────────────── */
            case IC_BEGIN_FUNC:
                strncpy(ctx->func_atual, ins->result, NOME_MAX - 1);
                ctx->param_sp = 0;
                acum_invalidar(ctx);
                fprintf(out, "\n; ── função: %s ──────────────────────────\n",
                        ins->result);
                fprintf(out, "%s:\n", ins->result);
                break;

            /* ── Fim de função ──────────────────────────────────────── */
            case IC_END_FUNC:
                fprintf(out, "RTS\n");
                fprintf(out, "; ── fim de %s ───────────────────────────\n\n",
                        ins->result);
                ctx->func_atual[0] = '\0';
                acum_invalidar(ctx);
                break;
             
            case IC_ARRAY_DECL:
                /* Já foi processado na primeira passagem (alocação). Ignorar na geração. */
                break;

            case IC_DESCONHECIDO:
            default:
                fprintf(out, "; [ignorado: instrução %d]\n", ins->numero);
                break;
        }
    }
    if (ctx->usa_mult)
        emitir_rotina_mult(out);
    /* ── Finalização ─────────────────────────────────────────────────── */
    fprintf(out, "\nBRK\t\t\t; fim do programa\n");
    
}

void asm_traduzir_codegen(FILE *saida, int mapa) {
    int n = 0;
    const InstrIC *instrs = codegen_get_instrucoes(&n);
 
    if (n == 0) {
        fprintf(stderr,
            "[ASM] Nenhuma instrução intermediária disponível para traduzir.\n");
        return;
    }
 
    ContextoASM ctx;
    asm_init(&ctx);
    (void)mapa;
 
    /*
     * asm_traduzir espera (ContextoASM*, const InstrIC*, int, FILE*).
     * Como InstrIC agora é o mesmo tipo em codegen.h e asm6502.h,
     * nenhuma conversão é necessária.
     */
    asm_traduzir(&ctx, instrs, n, saida);
}
