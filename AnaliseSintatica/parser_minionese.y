%{
/*
 * parser_minionese.y — Analisador Sintático + Semântico da Linguagem Minionese
 *
 * Análise semântica implementada:
 *  - Propagação de tipo E VALOR em todas as expressões
 *  - tabela_atribuir chamado para literais concretos em var_decl e const_decl
 *  - Verificação de compatibilidade de tipos em atribuições e inicializações
 *  - Verificação de tipo da condição em if/elif/while (deve ser moodi)
 *  - Registro de campos de struct (gelato) na tabela de símbolos
 *  - Registro de valores de enum (HanaDulSae) na tabela de símbolos
 *  - Registro de parâmetros vinculados à entrada da função no escopo pai
 *  - Verificação de aridade em chamadas de função
 *  - Verificação de tipo de retorno contra o tipo declarado da função
 *  - Aviso de variável declarada mas nunca usada (ao fechar cada escopo)
 *  - Aviso de variável usada sem ter sido inicializada
 *  - Verificação de tipo em atribuição a elemento de vetor
 *
 * ALTERADO — Constant folding e propagação de valor da tabela:
 *  - Regras aritméticas (expr OP expr) agora calculam o valor em tempo de
 *    compilação quando ambos os operandos têm tem_valor=1, preenchendo
 *    $$.v.ival / $$.v.dval e setando $$.tem_valor=1. Isso permite que
 *    atribuir o resultado na tabela de símbolos.
 *  - Regra unária (- e + expr) também faz folding quando o operando tem valor.
 *  - Regra variable : TOK_ID agora lê o valor atual da tabela de símbolos
 *    quando o símbolo está inicializado, propagando tem_valor=1. Isso estende
 *    o folding para expressões que envolvem variáveis já conhecidas (ex: x+1
 *    quando x foi declarado com literal).
 *
 * CORREÇÕES APLICADAS:
 *  - Bug 1: elem_list acumula ValSem → tabela_atribuir_elemento_vetor por índice
 *  - Bug 2: TOK_LIT_NULL seta tem_valor=1; var_decl usa $4.tem_valor como guarda
 *           (cobre "muack noo" sem falso "nao inicializado")
 *  - Bug 3: stmt TOK_ID masmas/minusminus lê e atualiza valor numérico na tabela
 *  - Bug 4: tipo_dominante com TIPO_INVALIDO retorna o tipo válido (não INVALIDO)
 *           para expressões como "pontos vector MAX" → resultado tipado corretamente
 *  - Bug 5: var_decl marcava inicializado=0 quando "muack <expr-não-literal>"
 *           (ex: "muack pontos vector MAX") porque tem_valor=0 para expressões
 *           compostas. Corrigido com o campo tem_assign em ValSem_s:
 *             · tem_assign=1  → houve cláusula "muack", independente do valor
 *             · tem_valor=1   → valor literal disponível para gravar na tabela
 *           var_init_opt seta tem_assign=1 sempre que há "muack EXPR".
 *           var_decl usa tem_assign para marcar inicializado=1 e
 *           tem_valor para decidir se chama atribuir_se_concreto.
 *
 *           ATENÇÃO: o campo tem_assign deve ser adicionado em valsem.h:
 *             typedef struct ValSem_s {
 *                 CategoriaSimbolo tipo;
 *                 int tem_valor;   // valor literal disponível
 *                 int tem_assign;  // houve cláusula "muack" (mesmo sem literal)
 *                 union { long long ival; double dval; char *sval; } v;
 *             } ValSem;
 *
 * CORREÇÃO DE COMPILAÇÃO:
 *  - struct ValSem_s movida para valsem.h (incluído antes do .tab.h)
 *    para que o campo "val" do %union não seja tipo incompleto quando
 *    o lexer incluir parser_minionese.tab.h.
 */

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdarg.h>

/*
 * ORDEM DE INCLUSÃO IMPORTANTE:
 *   1. tipo.h    — define CategoriaSimbolo (base de tudo)
 *   2. valsem.h  — define struct ValSem_s usando CategoriaSimbolo
 *   3. tabela.h  — define TabelaHash, Simbolo etc. (inclui tipo.h internamente)
 *   4. tokens.h  — pode incluir parser_minionese.tab.h (que usa struct ValSem_s)
 *
 * valsem.h DEVE vir antes de qualquer header que inclua .tab.h,
 * caso contrário o campo "val" do %union terá tipo incompleto.
 */
#include "TabelaDeSimbolos/tipo.h"
#include "codegen.h"
#include "valsem.h"
#include "TabelaDeSimbolos/tabela.h"
#include "tokens.h"
#include "Formatacao/formatacao.h"

extern int   yylex(void);
extern int   yylineno;
extern char *yytext;
extern FILE *yyin;

extern TabelaHash *escopo_atual;

static int num_erros  = 0;
static int num_avisos = 0;
static int num_erros_lexicos    = 0;
static int num_erros_sintaticos = 0;
static int num_erros_semanticos = 0;

/* ── Registro de erros / avisos para o resumo final ─────────────────── */
#define MAX_ERROS 64
typedef struct { int linha; char tipo[16]; char msg[256]; } EntradaErro;
static EntradaErro lista_erros [MAX_ERROS];

typedef struct { int linha; char msg[256]; } EntradaAviso;
static EntradaAviso lista_avisos[MAX_ERROS];

/* ── Funções de relatório ────────────────────────────────────────────── */

void yyerror(const char *msg) {
    if (num_erros < MAX_ERROS) {
        lista_erros[num_erros].linha = yylineno;
        snprintf(lista_erros[num_erros].tipo, 16, "[Sintatico]");
        snprintf(lista_erros[num_erros].msg, 256, "%s", msg);
    }
    num_erros++;
    num_erros_sintaticos++;
}

void registrar_erro_lexico(int linha, const char *msg) {
    if (num_erros < MAX_ERROS) {
        snprintf(lista_erros[num_erros].tipo, 16, "[Lexico]");
        snprintf(lista_erros[num_erros].msg, 256, "%s", msg);
        lista_erros[num_erros].linha = linha;
    }
    num_erros++;
    num_erros_lexicos++;
}
static void registrar_erro(int linha, const char *fmt, ...) {
    va_list ap;
    va_start(ap, fmt);
    if (num_erros < MAX_ERROS) {
        lista_erros[num_erros].linha = linha;
        snprintf(lista_erros[num_erros].tipo, 16, "[Semantico]");
        vsnprintf(lista_erros[num_erros].msg, 256, fmt, ap);
    }
    va_end(ap);
    num_erros++;
    num_erros_semanticos++;
}

void registrar_aviso(int linha, const char *fmt, ...) {
    va_list ap;
    va_start(ap, fmt);
    if (num_avisos < MAX_ERROS) {
        lista_avisos[num_avisos].linha = linha;
        vsnprintf(lista_avisos[num_avisos].msg, 256, fmt, ap);
    }
    va_end(ap);
    num_avisos++;
}

/* ── Controle de blocos e loops ─────────────────────────────────────── */

static int loop_depth = 0;
static CategoriaSimbolo tipo_cond_atual = TIPO_INVALIDO;
static int block_stmt_count[64];
static int block_stmt_depth = -1;
static char label_else_atual[LUGAR_MAX] = "";
static char label_fim_if_atual[LUGAR_MAX] = "";
static char label_while_inicio[LUGAR_MAX] = "";
static char label_while_fim[LUGAR_MAX] = "";
static char label_for_inicio[LUGAR_MAX] = "";
static char label_for_fim[LUGAR_MAX] = "";

static void push_stmt_block(void) {
    if (block_stmt_depth < 63)
        block_stmt_count[++block_stmt_depth] = 0;
}

static int pop_stmt_block(void) {
    if (block_stmt_depth >= 0)
        return block_stmt_count[block_stmt_depth--];
    return 0;
}

static void record_stmt(void) {
    if (block_stmt_depth >= 0)
        block_stmt_count[block_stmt_depth]++;
}

/* ── Estado de contexto de declarações ──────────────────────────────── */

static char *func_corrente   = NULL;
static char *enum_corrente   = NULL;
static int   enum_idx        = 0;
static char *struct_corrente = NULL;  /* rastreia o nome da struct sendo usada */

/* Mapa que associa variáveis a structs: var_name -> struct_name */
#define MAX_VAR_STRUCT_MAP 256
typedef struct {
    char var_name[128];
    char struct_name[128];
} VarStructMap;
static VarStructMap var_struct_map[MAX_VAR_STRUCT_MAP];
static int var_struct_count = 0;

/* Helper: registra que uma variável é de uma determinada struct */
static void registrar_var_struct(const char *var_name, const char *struct_name) {
    if (var_struct_count < MAX_VAR_STRUCT_MAP && struct_name) {
        strncpy(var_struct_map[var_struct_count].var_name, var_name, 127);
        var_struct_map[var_struct_count].var_name[127] = '\0';
        strncpy(var_struct_map[var_struct_count].struct_name, struct_name, 127);
        var_struct_map[var_struct_count].struct_name[127] = '\0';
        var_struct_count++;
    }
}

/* Helper: obtém o nome da struct para uma variável */
static const char *obter_struct_de_var(const char *var_name) {
    for (int i = 0; i < var_struct_count; i++) {
        if (strcmp(var_struct_map[i].var_name, var_name) == 0) {
            return var_struct_map[i].struct_name;
        }
    }
    return NULL;
}

#define MAX_CAMPOS_STRUCT 64
typedef struct {
    char             nome[128];
    CategoriaSimbolo tipo;
    int              linha;
} CampoTemp;
static CampoTemp campos_temp[MAX_CAMPOS_STRUCT];
static int       n_campos_temp = 0;

static int num_args_atual = 0;
static char *func_chamada_atual = NULL;
/*
 * Bug 1 — buffer para inicialização de vetores (elem_list).
 * Acumula os ValSem dos elementos entre | e | e aplica via
 * tabela_atribuir_elemento_vetor ao fechar a regra array_decl.
 */
#define MAX_ELEM_INIT 256
static ValSem elems_init[MAX_ELEM_INIT];
static int    n_elems_init = 0;

/*
 * ValSem / struct ValSem_s agora definidos em valsem.h (incluído acima).
 * O typedef "ValSem" fica disponível aqui via esse header.
 */

/* ── Helper: chama tabela_atribuir apenas quando o valor é concreto ─── */
static void atribuir_se_concreto(const char *nome,
                                  CategoriaSimbolo tipo_decl,
                                  ValSem vs) {
    if (!vs.tem_valor) return;
    /* noo (tipo INVALIDO, nulo=1): sem valor concreto a armazenar */
    if (tipo_decl == TIPO_INVALIDO) return;

    switch (tipo_decl) {
        case TIPO_STUART: {
            int v = (int)vs.v.ival;
            tabela_atribuir(escopo_atual, nome, &v);
            break;
        }
        case TIPO_KEVIN: {
            long long v = vs.v.ival;
            tabela_atribuir(escopo_atual, nome, &v);
            break;
        }
        case TIPO_BOB: {
            short v = (short)vs.v.ival;
            tabela_atribuir(escopo_atual, nome, &v);
            break;
        }
        case TIPO_WII: {
            float v = (float)vs.v.dval;
            tabela_atribuir(escopo_atual, nome, &v);
            break;
        }
        case TIPO_WIIII: {
            double v = vs.v.dval;
            tabela_atribuir(escopo_atual, nome, &v);
            break;
        }
        case TIPO_MOODI: {
            char v = (char)vs.v.ival;
            tabela_atribuir(escopo_atual, nome, &v);
            break;
        }
        case TIPO_BLABLABLA:
            tabela_atribuir(escopo_atual, nome, vs.v.sval);
            break;
        default:
            break;
    }
}

/*
 * Bug 3 — helper para incrementar/decrementar variável numérica na tabela.
 * Lê o ponteiro de valor do símbolo e ajusta in-place.
 * delta = +1 para masmas, -1 para minusminus.
 */
static void aplicar_inc_dec(const char *nome, int delta, int linha) {
    Simbolo *v = tabela_buscar_hierarquica(escopo_atual, nome);
    if (!v) {
        return; /* erro já reportado pelo caller */
    }
    if (!v->inicializado || !v->dados.valor) {
        registrar_aviso(linha,
            "'%s' %s antes de ser inicializada",
            nome, delta > 0 ? "incrementada" : "decrementada");
        return;
    }
    switch (v->categoria) {
        case TIPO_STUART: { int       *p = (int*)v->dados.valor;       if (p) *p += delta; break; }
        case TIPO_KEVIN:  { long long *p = (long long*)v->dados.valor; if (p) *p += delta; break; }
        case TIPO_BOB:    { short     *p = (short*)v->dados.valor;     if (p) *p += delta; break; }
        case TIPO_WII:    { float     *p = (float*)v->dados.valor;     if (p) *p += (float)delta; break; }
        case TIPO_WIIII:  { double    *p = (double*)v->dados.valor;    if (p) *p += (double)delta; break; }
        default:
            registrar_aviso(linha,
                "%s em variável não numérica ('%s')",
                delta > 0 ? "incremento (masmas)" : "decremento (minusminus)",
                enum_para_tipo(v->categoria));
            break;
    }
    v->usado = 1;
}

/* ── Helpers semânticos ──────────────────────────────────────────────── */

/* Retorna a "altura" do tipo na hierarquia de promoção numérica.
 * Tipos maiores aceitam tipos menores (promoção implícita),
 * mas tipos menores NÃO aceitam tipos maiores (sem truncamento implícito).
 * Hierarquia: bob(0) < stuart(1) < kevin(2) < wii(3) < wiiii(4)
 * Tipos não-numéricos retornam -1.
 */
static int nivel_numerico(CategoriaSimbolo t) {
    switch (t) {
        case TIPO_BOB:    return 0;
        case TIPO_STUART: return 1;
        case TIPO_KEVIN:  return 2;
        case TIPO_WII:    return 3;
        case TIPO_WIIII:  return 4;
        default:          return -1;
    }
}

static int tipos_compativeis(CategoriaSimbolo dest, CategoriaSimbolo src) {
    if (src == TIPO_INVALIDO) return 1;  /* src desconhecido: não gera erro */
    if (dest == src)          return 1;  /* mesmo tipo: sempre ok */

    int nd = nivel_numerico(dest);
    int ns = nivel_numerico(src);

    /* Ambos numéricos: só aceita se src cabe em dest (promoção, não truncamento) */
    if (nd >= 0 && ns >= 0) return ns <= nd;

    return 0;  /* tipos de categorias diferentes: incompatível */
}

/*
 * Bug 4 — tipo_dominante corrigido:
 * Quando um dos operandos é TIPO_INVALIDO (variável de tipo não resolvido
 * ou expressão de runtime), retorna o tipo do outro operando em vez de
 * propagar TIPO_INVALIDO pela cadeia toda.
 * Isso permite que "pontos vector MAX" resulte em TIPO_MOODI (correto)
 * em vez de TIPO_INVALIDO.
 */
static CategoriaSimbolo tipo_dominante(CategoriaSimbolo a, CategoriaSimbolo b) {
    /* Bug 4: propaga o tipo válido se apenas um lado é inválido */
    if (a == TIPO_INVALIDO) return b;
    if (b == TIPO_INVALIDO) return a;

    if (a == TIPO_WIIII || b == TIPO_WIIII) return TIPO_WIIII;
    if (a == TIPO_WII   || b == TIPO_WII)   return TIPO_WII;
    if (a == TIPO_KEVIN || b == TIPO_KEVIN)  return TIPO_KEVIN;
    if (a == TIPO_STUART|| b == TIPO_STUART) return TIPO_STUART;
    if (a == TIPO_BOB   || b == TIPO_BOB)    return TIPO_BOB;
    return a;
}

static void verificar_condicao(CategoriaSimbolo t, int linha) {
    if (t == TIPO_INVALIDO) return;
    if (t != TIPO_MOODI) {
        registrar_erro(linha,
            "condição é do tipo '%s'; esperado 'moodi' (booleano)",
            enum_para_tipo(t));
    }
}

static void verificar_nao_usadas(TabelaHash *t) {
    for (int i = 0; i < TAM_HASH; i++) {
        for (Simbolo *s = t->entradas[i]; s; s = s->proximo) {
            if (s->usado == 0
                && s->categoria != TIPO_FUNCAO
                && s->categoria != TIPO_ENUM
                && s->categoria != TIPO_GELATO
                && s->categoria != TIPO_TYPEDEF) {
                registrar_aviso(s->linha,
                    "'%s' declarada mas nunca usada", s->nome);
            }
        }
    }
}

static void fechar_escopo(void) {
    verificar_nao_usadas(escopo_atual);
    finalizar_escopo();
}

%}

/* ── União semântica ──────────────────────────────────────────────────── */
/*
 * O campo "val" referencia "struct ValSem_s" definida em valsem.h.
 * O Bison grava literalmente "struct ValSem_s val;" no .tab.h gerado,
 * portanto qualquer TU que inclua o .tab.h DEVE incluir valsem.h antes.
 *
 * Regra de inclusão para o lexer (LexMinionese.l):
 *   #include "valsem.h"
 *   #include "parser_minionese.tab.h"
 */
%union {
    char             *str;
    int               ival;
    double            dval;
    CategoriaSimbolo  cat;
    struct ValSem_s   val;
}

/* ── Tokens com valor semântico ───────────────────────────────────────── */
%token <str> TOK_ID
%token <str> TOK_LIT_INT
%token <str> TOK_LIT_FLOAT
%token <str> TOK_LIT_STRING

/* ── Literais booleanos e nulo ────────────────────────────────────────── */
%token TOK_LIT_TRUE        /* bananana      */
%token TOK_LIT_FALSE       /* bananonina    */
%token TOK_LIT_NULL        /* noo           */

/* ── Tipos primitivos ─────────────────────────────────────────────────── */
%token TOK_TYPE_INT        /* stuart        */
%token TOK_TYPE_LONG       /* kevin         */
%token TOK_TYPE_SHORT      /* bob           */
%token TOK_TYPE_FLOAT      /* wii           */
%token TOK_TYPE_DOUBLE     /* wiiii         */
%token TOK_TYPE_BOOL       /* moodi         */
%token TOK_TYPE_STRING     /* blablabla     */

/* ── Keywords de declaração ───────────────────────────────────────────── */
%token TOK_KW_DECL         /* para tu       */
%token TOK_KW_CONST        /* underwear     */
%token TOK_KW_ARRAY        /* tropa         */
%token TOK_KW_TYPEDEF      /* madama        */
%token TOK_KW_STRUCT       /* gelato        */
%token TOK_KW_ENUM         /* HanaDulSae    */
%token TOK_KW_ASSIGN       /* muack         */
%token TOK_KW_MAIN         /* missao        */
%token TOK_KW_BREAK        /* stopa         */

/* ── Keywords de função ───────────────────────────────────────────────── */
%token TOK_KW_FUNC_DECL    /* plano         */
%token TOK_KW_PARAM        /* BORA          */
%token TOK_KW_RETURN       /* TOMA          */
%token TOK_KW_CALL         /* !VAMOS!       */

/* ── Keywords de controle ─────────────────────────────────────────────── */
%token TOK_KW_IF           /* potato?       */
%token TOK_KW_ELIF         /* papaya?       */
%token TOK_KW_ELSE         /* bapple        */
%token TOK_KW_WHILE        /* pwede na      */
%token TOK_KW_FOR          /* kampai        */
%token TOK_KW_FOREACH      /* whaaat        */

/* ── Operadores aritméticos ───────────────────────────────────────────── */
%token TOK_OP_ADD          /* mas           */
%token TOK_OP_SUB          /* minus         */
%token TOK_OP_MUL          /* moltiplicare  */
%token TOK_OP_DIV          /* paghahati     */
%token TOK_OP_POW          /* potensering   */
%token TOK_OP_MOD          /* resto         */

/* ── Operadores lógicos ───────────────────────────────────────────────── */
%token TOK_OP_AND          /* et            */
%token TOK_OP_OR           /* silas         */
%token TOK_OP_NOT          /* tatata        */

/* ── Operadores relacionais ───────────────────────────────────────────── */
%token TOK_OP_GT           /* vector        */
%token TOK_OP_LT           /* agnes         */
%token TOK_OP_EQ           /* margo         */
%token TOK_OP_NEQ          /* edith         */
%token TOK_OP_GTE          /* el macho      */
%token TOK_OP_LTE          /* fluffy        */

/* ── 'em': separador de range (for), iterador (foreach) e op lógico ──── */
%token TOK_OP_IN           /* em            */

/* ── Incremento / decremento ──────────────────────────────────────────── */
%token TOK_OP_INC          /* masmas        */
%token TOK_OP_DEC          /* minusminus    */

/* ── Delimitadores ────────────────────────────────────────────────────── */
%token TOK_BLOCK_OPEN      /* :)            */
%token TOK_BLOCK_CLOSE     /* :(            */
%token TOK_STMT_END        /* ,             */
%token TOK_SEP             /* &             */
%token TOK_PAREN_OPEN      /* <             */
%token TOK_PAREN_CLOSE     /* >             */
%token TOK_PIPE            /* |             */
%token TOK_BRACKET_OPEN    /* [             */
%token TOK_BRACKET_CLOSE   /* ]             */
%token TOK_DOT             /* .             */

/* ── Tipos dos não-terminais com valor semântico ─────────────────────── */
%type <cat> type primitive_type
%type <val> variable func_call_expr
%type <val> expr literal var_init_opt

/* ── Precedência de operadores (menor → maior prioridade) ────────────── */
%left  TOK_OP_OR
%left  TOK_OP_AND
%left  TOK_OP_IN
%right TOK_OP_NOT
%left  TOK_OP_EQ TOK_OP_NEQ
%left  TOK_OP_LT TOK_OP_GT TOK_OP_LTE TOK_OP_GTE
%left  TOK_OP_ADD TOK_OP_SUB
%left  TOK_OP_MUL TOK_OP_DIV TOK_OP_MOD
%right TOK_OP_POW
%right UMINUS UPLUS
%left  TOK_OP_INC TOK_OP_DEC
%left  TOK_DOT TOK_BRACKET_OPEN

%%

/* ══════════════════════════════════════════════════════════════════════
   PROGRAMA
   ══════════════════════════════════════════════════════════════════════ */

programa
    : top_list main_decl
        { fprintf(stderr, "\033[1;36m[PARSER] Programa com funções + main\033[0m\n"); }
    | main_decl
        { fprintf(stderr, "\033[1;36m[PARSER] Programa contendo apenas main\033[0m\n"); }
    ;

top_list
    : top_item
    | top_list top_item
    ;

top_item
    : decl_stmt
    | func_decl
    | error TOK_STMT_END
        { yyerrok; yyclearin; }
    ;

/* ══════════════════════════════════════════════════════════════════════
   DECLARAÇÕES
   ══════════════════════════════════════════════════════════════════════ */

decl_stmt
    : var_decl     TOK_STMT_END
    | const_decl   TOK_STMT_END
    | array_decl   TOK_STMT_END
    | struct_decl  TOK_STMT_END
    | enum_decl    TOK_STMT_END
    | typedef_decl TOK_STMT_END
    ;

/* ── para tu TYPE ID [ muack EXPR ] ─────────────────────────────────── */
/*
 * Bug 2 (corrigido):
 * A guarda mudou de "$4.tipo != TIPO_INVALIDO" para "$4.tem_valor".
 * Isso cobre tanto literais normais quanto "noo" (que tem tem_valor=1
 * mas tipo=TIPO_INVALIDO). Assim "muack noo" marca inicializado=1.
 *
 * Bug 5 (corrigido):
 * A guarda de inicializado=1 agora usa "$4.tem_assign" (houve cláusula
 * "muack"?) em vez de "$4.tem_valor" (o valor é literal?).
 * Isso garante que "muack <expr-composta>" (ex: "muack pontos vector MAX")
 * marca inicializado=1 mesmo quando tem_valor=0.
 * atribuir_se_concreto continua guardada por tem_valor — só grava o valor
 * na tabela quando há literal disponível, o que é o comportamento correto
 * (o valor de runtime será calculado na fase de geração de código).
 */
var_decl
    : TOK_KW_DECL type TOK_ID var_init_opt
        {
            if (tabela_declarar(escopo_atual, $3, $2, yylineno) != 0) {
                registrar_erro(yylineno, "variável '%s' já declarada neste escopo", $3);
            } else {
                /* Rastreia qual struct é usada por essa variável */
                if ($2 == TIPO_GELATO) {
                    /* Se struct_corrente foi rastreado pela regra type, use-o */
                    if (struct_corrente) {
                        registrar_var_struct($3, struct_corrente);
                    } else {
                        /* Caso contrário, busca qual é a struct para essa variável */
                        /* (pode ser typedef de struct em type : TOK_ID) */
                        Simbolo *s = tabela_buscar(escopo_atual, $3);
                        if (s && s->categoria == TIPO_GELATO) {
                            /* Procura no escopo por uma struct direta com esse tipo */
                            for (int i = 0; i < TAM_HASH; i++) {
                                for (Simbolo *sim = escopo_atual->entradas[i]; sim; sim = sim->proximo) {
                                    if (sim->categoria == TIPO_GELATO && sim->dados.campos != NULL) {
                                        registrar_var_struct($3, sim->nome);
                                        break;
                                    }
                                }
                            }
                        }
                    }
                }
                
                if ($4.tem_assign) {
                    /* Verifica tipo apenas quando a expressão tem tipo concreto */
                    int tipo_ok = ($4.tipo == TIPO_INVALIDO || tipos_compativeis($2, $4.tipo));
                    if (!tipo_ok) {
                        registrar_erro(yylineno,
                            "variável '%s': tipo incompatível — declarada como '%s', "
                            "mas inicializada com '%s'",
                            $3, enum_para_tipo($2), enum_para_tipo($4.tipo));
                    }
                    /* Armazena valor literal se disponível (noo e exprs não armazenam) */
                    /* Pula atribuição e TAC se tipos incompatíveis — evita segfault */
                    if (tipo_ok) {
                        if ($4.tem_valor)
                            atribuir_se_concreto($3, $2, $4);
                        emitir(IC_ASSIGN, $3, $4.lugar, "", "");
                    }
                    Simbolo *s = tabela_buscar(escopo_atual, $3);
                    if (s) {
                        s->inicializado = 1;
                        /* Marca nulo explicitamente quando "muack noo" */
                        if ($4.tipo == TIPO_INVALIDO && !$4.tem_valor) s->nulo = 1;
                        else if ($4.tipo == TIPO_INVALIDO)              s->nulo = 1;
                    }
                }
                fprintf(stderr, "\033[1;32m Variável declarada: %s (%s)\033[0m\n",
                        $3, enum_para_tipo($2));
            }
        }
    ;

var_init_opt
    : /* vazio */
        {
            $$.tipo       = TIPO_INVALIDO;
            $$.tem_valor  = 0;
            $$.tem_assign = 0;   /* Bug 5: sem "muack" → não há atribuição */
            $$.v.ival     = 0;
        }
    | TOK_KW_ASSIGN expr
        {
            $$ = $2;
            $$.tem_assign = 1;   /* Bug 5: houve "muack EXPR", mesmo sem literal */
        }
    ;

/* ── underwear TYPE ID muack EXPR ───────────────────────────────────── */
const_decl
    : TOK_KW_CONST type TOK_ID TOK_KW_ASSIGN expr
        {
            if ($5.tipo != TIPO_INVALIDO && !tipos_compativeis($2, $5.tipo)) {
                registrar_erro(yylineno,
                    "constante '%s': tipo incompatível — declarada como '%s', "
                    "mas inicializada com '%s'",
                    $3, enum_para_tipo($2), enum_para_tipo($5.tipo));
            }
            if (tabela_declarar(escopo_atual, $3, $2, yylineno) == 0) {
                Simbolo *s = tabela_buscar(escopo_atual, $3);
                if (s) {
                    s->inicializado = 1;
                    atribuir_se_concreto($3, $2, $5);
                    emitir(IC_ASSIGN, $3, $5.lugar, "", "");
                    s->constante    = 1;
                }
                fprintf(stderr, "\033[1;35m Constante declarada: %s (%s)\033[0m\n",
                        $3, enum_para_tipo($2));
            } else {
                registrar_erro(yylineno, "constante '%s' já declarada", $3);
            }
        }
    ;

/* ── tropa TYPE ID[INT] [ muack |EXPR {& EXPR}| ] ───────────────────── */
/*
 * Bug 1 (corrigido):
 * A mid-rule action "{ n_elems_init = 0; }" zera o buffer antes de
 * elem_list começar a acumular. Após fechar o |, percorre elems_init
 * e chama tabela_atribuir_elemento_vetor para cada índice com valor.
 */
array_decl
    : TOK_KW_ARRAY type TOK_ID TOK_BRACKET_OPEN TOK_LIT_INT TOK_BRACKET_CLOSE
        {
            int tam = atoi($5);
            if (tam <= 0) {
                registrar_aviso(yylineno, "vetor '%s' declarado com tamanho %d", $3, tam);
            }
            if (tabela_declarar(escopo_atual, $3, TIPO_TROPA, yylineno) == 0) {
                tabela_inicializar_vetor(escopo_atual, $3, tam, $2, yylineno);
                fprintf(stderr, "\033[1;32m Vetor declarado: %s[%d] de %s\033[0m\n",
                        $3, tam, enum_para_tipo($2));
            } else {
                registrar_erro(yylineno, "vetor '%s' já declarado", $3);
            }
        }
    | TOK_KW_ARRAY type TOK_ID TOK_BRACKET_OPEN TOK_LIT_INT TOK_BRACKET_CLOSE
        TOK_KW_ASSIGN
        { n_elems_init = 0; }   /* Bug 1: zera buffer antes de ler os elementos */
      TOK_PIPE elem_list TOK_PIPE
        {
            int tam = atoi($5);
            if (tabela_declarar(escopo_atual, $3, TIPO_TROPA, yylineno) == 0) {
                tabela_inicializar_vetor(escopo_atual, $3, tam, $2, yylineno);

                /* Bug 1: atribui cada elemento coletado pelo tipo correto */
                for (int i = 0; i < n_elems_init && i < tam; i++) {
                    ValSem vs = elems_init[i];
                    if (!vs.tem_valor) continue;
                    if (vs.tipo != TIPO_INVALIDO && !tipos_compativeis($2, vs.tipo)) {
                        registrar_erro(yylineno,
                            "vetor '%s': elemento %d tem tipo incompatível — "
                            "esperado '%s', encontrado '%s'",
                            $3, i, enum_para_tipo($2), enum_para_tipo(vs.tipo));
                        continue; /* pula a atribuição para não corromper memória */
                    }

                    void      *ptr = NULL;
                    int        vi;
                    long long  vl;
                    short      vs2;
                    float      vf;
                    double     vd;
                    char       vc;

                    switch ($2) {
                        case TIPO_STUART:
                            vi  = (int)vs.v.ival; ptr = &vi;  break;
                        case TIPO_KEVIN:
                            vl  = vs.v.ival;      ptr = &vl;  break;
                        case TIPO_BOB:
                            vs2 = (short)vs.v.ival; ptr = &vs2; break;
                        case TIPO_WII:
                            vf  = (float)vs.v.dval; ptr = &vf; break;
                        case TIPO_WIIII:
                            vd  = vs.v.dval;      ptr = &vd;  break;
                        case TIPO_MOODI:
                            vc  = (char)vs.v.ival; ptr = &vc;  break;
                        case TIPO_BLABLABLA:
                            ptr = vs.v.sval;                   break;
                        default:
                            break;
                    }

                    if (ptr)
                        tabela_atribuir_elemento_vetor(escopo_atual, $3, i, ptr, yylineno);
                }

                Simbolo *sv = tabela_buscar(escopo_atual, $3);
                if (sv) sv->inicializado = 1;

                fprintf(stderr,
                    "\033[1;32m Vetor declarado com inicialização: %s[%d] de %s\033[0m\n",
                    $3, tam, enum_para_tipo($2));
            } else {
                registrar_erro(yylineno, "vetor '%s' já declarado", $3);
            }
            n_elems_init = 0;   /* limpa para próximo uso */
        }
    ;

/*
 * Bug 1: elem_list acumula cada ValSem no buffer elems_init.
 * A mid-rule action na segunda alternativa de array_decl garante que
 * n_elems_init = 0 antes de elem_list começar a executar.
 */
elem_list
    : expr
        {
            if (n_elems_init < MAX_ELEM_INIT)
                elems_init[n_elems_init++] = $1;
        }
    | elem_list TOK_SEP expr
        {
            if (n_elems_init < MAX_ELEM_INIT)
                elems_init[n_elems_init++] = $3;
        }
    ;

/* ── madama gelato :) campos :( ID ──────────────────────────────────── */
struct_decl
    : TOK_KW_TYPEDEF TOK_KW_STRUCT TOK_BLOCK_OPEN
        { n_campos_temp = 0; }
      struct_fields TOK_BLOCK_CLOSE TOK_ID
        {
            if (tabela_declarar(escopo_atual, $7, TIPO_GELATO, yylineno) == 0) {
                for (int i = 0; i < n_campos_temp; i++) {
                    int r = tabela_adicionar_campo_gelato(
                                escopo_atual, $7,
                                campos_temp[i].nome,
                                campos_temp[i].tipo,
                                campos_temp[i].linha);
                    if (r != 0) {
                        registrar_erro(campos_temp[i].linha,
                            "campo '%s' duplicado na struct '%s'",
                            campos_temp[i].nome, $7);
                    }
                }
                fprintf(stderr, "\033[1;34m Struct definida: %s (%d campo(s))\033[0m\n",
                        $7, n_campos_temp);
            } else {
                registrar_erro(yylineno, "struct '%s' já declarada", $7);
            }
            n_campos_temp = 0;
        }
    ;

struct_fields
    : struct_field
    | struct_fields struct_field
    ;

struct_field
    : TOK_KW_DECL type TOK_ID TOK_STMT_END
        {
            if (n_campos_temp < MAX_CAMPOS_STRUCT) {
                strncpy(campos_temp[n_campos_temp].nome, $3,
                        sizeof(campos_temp[0].nome) - 1);
                campos_temp[n_campos_temp].nome[sizeof(campos_temp[0].nome)-1] = '\0';
                campos_temp[n_campos_temp].tipo  = $2;
                campos_temp[n_campos_temp].linha = yylineno;
                n_campos_temp++;
            } else {
                registrar_aviso(yylineno, "struct com mais de %d campos — ignorando '%s'",
                                MAX_CAMPOS_STRUCT, $3);
            }
            fprintf(stderr, "\033[1;34m   Campo de struct: %s (%s)\033[0m\n",
                    $3, enum_para_tipo($2));
        }
    ;

/* ── HanaDulSae ID :) valores :( ────────────────────────────────────── */
enum_decl
    : TOK_KW_ENUM TOK_ID
        {
            if (tabela_declarar(escopo_atual, $2, TIPO_ENUM, yylineno) == 0) {
                enum_corrente = $2;
                enum_idx      = 0;
                fprintf(stderr, "\033[1;33m Enum declarado: %s\033[0m\n", $2);
            } else {
                registrar_erro(yylineno, "enum '%s' já declarado", $2);
                enum_corrente = NULL;
            }
        }
      TOK_BLOCK_OPEN enum_fields TOK_BLOCK_CLOSE
        {
            fprintf(stderr, "\033[1;33m Enum '%s' finalizado\033[0m\n",
                    enum_corrente ? enum_corrente : "?");
            enum_corrente = NULL;
            enum_idx      = 0;
        }
    ;

enum_fields
    : enum_field
    | enum_fields TOK_SEP enum_field
    ;

enum_field
    : TOK_ID
        {
            if (enum_corrente) {
                if (tabela_adicionar_valor_enum(
                        escopo_atual, enum_corrente, $1, enum_idx, yylineno) != 0) {
                    registrar_erro(yylineno,
                        "valor '%s' duplicado no enum '%s'", $1, enum_corrente);
                }
                fprintf(stderr, "\033[1;33m   Valor enum: %s = %d\033[0m\n",
                        $1, enum_idx);
                enum_idx++;
            }
        }
    | TOK_ID TOK_KW_ASSIGN TOK_LIT_INT
        {
            int val = atoi($3);
            if (enum_corrente) {
                enum_idx = val;
                if (tabela_adicionar_valor_enum(
                        escopo_atual, enum_corrente, $1, enum_idx, yylineno) != 0) {
                    registrar_erro(yylineno,
                        "valor '%s' duplicado no enum '%s'", $1, enum_corrente);
                }
                fprintf(stderr, "\033[1;33m   Valor enum: %s = %d (explícito)\033[0m\n",
                        $1, enum_idx);
                enum_idx++;
            }
        }
    ;

/* ── madama TYPE ID ──────────────────────────────────────────────────── */
typedef_decl
    : TOK_KW_TYPEDEF primitive_type TOK_ID
        {
            if (tabela_declarar_typedef(escopo_atual, $3, $2, NULL, yylineno) == 0) {
                fprintf(stderr, "\033[0;37m Typedef: %s -> %s\033[0m\n",
                        $3, enum_para_tipo($2));
            } else {
                registrar_erro(yylineno, "typedef '%s' já declarado", $3);
            }
        }
    | TOK_KW_TYPEDEF TOK_ID TOK_ID
        {
            /* Procura por typedef de struct ou struct direta */
            Simbolo *alvo = tabela_resolver_gelato(escopo_atual, $2);  /* procura por typedef primeiro */
            if (!alvo) {
                /* Se não for typedef, procura por struct direta */
                alvo = tabela_buscar_hierarquica(escopo_atual, $2);
                if (alvo && alvo->categoria != TIPO_GELATO) {
                    alvo = NULL;  /* encontrou símbolo mas não é struct */
                }
            }
            
            CategoriaSimbolo cat = alvo ? TIPO_GELATO : TIPO_INVALIDO;
            if (cat == TIPO_INVALIDO) {
                registrar_erro(yylineno,
                    "tipo '%s' não encontrado para typedef", $2);
            } else if (tabela_declarar_typedef(escopo_atual, $3, cat, alvo, yylineno) == 0) {
                fprintf(stderr, "\033[0;37m Typedef customizado: %s -> %s\033[0m\n",
                        $3, $2);
            } else {
                registrar_erro(yylineno, "typedef '%s' já declarado", $3);
            }
        }
    ;

/* ── Tipos primitivos ────────────────────────────────────────────────── */
primitive_type
    : TOK_TYPE_INT    { $$ = TIPO_STUART;    }
    | TOK_TYPE_LONG   { $$ = TIPO_KEVIN;     }
    | TOK_TYPE_SHORT  { $$ = TIPO_BOB;       }
    | TOK_TYPE_FLOAT  { $$ = TIPO_WII;       }
    | TOK_TYPE_DOUBLE { $$ = TIPO_WIIII;     }
    | TOK_TYPE_BOOL   { $$ = TIPO_MOODI;     }
    | TOK_TYPE_STRING { $$ = TIPO_BLABLABLA; }
    ;

/* ── Todos os tipos válidos ──────────────────────────────────────────── */
type
    : primitive_type
        {
            $$ = $1;
            struct_corrente = NULL;
        }
    | TOK_KW_STRUCT TOK_ID
        {
            Simbolo *s = tabela_buscar_hierarquica(escopo_atual, $2);
            if (s && s->categoria == TIPO_GELATO) {
                $$ = TIPO_GELATO;
                struct_corrente = $2;
            } else {
                $$ = TIPO_INVALIDO;
                struct_corrente = NULL;
                registrar_erro(yylineno, "struct '%s' não declarada", $2);
            }
        }
    | TOK_KW_ENUM TOK_ID
        {
            Simbolo *s = tabela_buscar_hierarquica(escopo_atual, $2);
            if (s && s->categoria == TIPO_ENUM) {
                $$ = TIPO_ENUM;
            } else {
                $$ = TIPO_INVALIDO;
                registrar_erro(yylineno, "enum '%s' não declarado", $2);
            }
            struct_corrente = NULL;
        }
    | TOK_ID
        {
            Simbolo *s = tabela_buscar_hierarquica(escopo_atual, $1);
            if (s && s->categoria == TIPO_TYPEDEF) {
                $$ = s->dados.td.tipo_alvo;
                if ($$ == TIPO_GELATO && s->dados.td.simbolo_alvo) {
                    struct_corrente = s->dados.td.simbolo_alvo->nome;
                } else {
                    struct_corrente = NULL;
                }
            } else if (s && s->categoria == TIPO_GELATO) {
                $$ = TIPO_GELATO;
                struct_corrente = $1;
            } else {
                $$ = TIPO_INVALIDO;
                struct_corrente = NULL;
                registrar_erro(yylineno, "tipo '%s' não reconhecido", $1);
            }
        }
    ;
/* ══════════════════════════════════════════════════════════════════════
   FUNÇÕES
   ══════════════════════════════════════════════════════════════════════ */

func_decl
    : TOK_KW_FUNC_DECL TOK_ID
        {
            if (tabela_declarar(escopo_atual, $2, TIPO_FUNCAO, yylineno) == 0) {
                func_corrente = $2;
                fprintf(stderr, "\033[1;36m Função declarada: %s\033[0m\n", $2);
                emitir(IC_LABEL, $2, "", "", "");
            } else {
                registrar_erro(yylineno, "função '%s' já declarada", $2);
                func_corrente = NULL;
            }
            criar_novo_escopo();
        }
      TOK_KW_PARAM params
      TOK_BLOCK_OPEN stmts TOK_BLOCK_CLOSE
        {
            fprintf(stderr, "\033[1;36m Função '%s' processada\033[0m\n",
                    func_corrente ? func_corrente : "?");
            fechar_escopo();
            func_corrente = NULL;
        }
    ;

return_opt
    : TOK_KW_RETURN expr TOK_STMT_END
        {
            if (func_corrente) {
                CategoriaSimbolo ret_atual =
                    tabela_obter_tipo_retorno(escopo_atual->pai
                                              ? escopo_atual->pai
                                              : escopo_atual,
                                              func_corrente);
                if (ret_atual == TIPO_INVALIDO) {
                    tabela_definir_tipo_retorno(
                        escopo_atual->pai ? escopo_atual->pai : escopo_atual,
                        func_corrente, $2.tipo, yylineno);
                } else if (!tipos_compativeis(ret_atual, $2.tipo)) {
                    registrar_erro(yylineno,
                        "tipo de retorno incompatível em '%s': "
                        "esperado '%s', encontrado '%s'",
                        func_corrente,
                        enum_para_tipo(ret_atual),
                        enum_para_tipo($2.tipo));
                }
            }
            emitir(IC_RETURN, "", $2.lugar, "", "");
        }
    | TOK_KW_RETURN TOK_STMT_END
        { emitir(IC_RETURN, "", "", "", ""); }
    ;

params
    : /* vazio */
    | param_list
    ;

param_list
    : param
    | param_list TOK_SEP param
    ;

/*
 * Parâmetros são marcados como inicializado=1 e usado=1:
 * - inicializado=1: parâmetro chega sempre com valor do chamador
 * - usado=1: suprime o aviso "declarada mas nunca usada"
 */
param
    : TOK_KW_DECL type TOK_ID
        {
            if (tabela_declarar(escopo_atual, $3, $2, yylineno) == 0) {
                Simbolo *p = tabela_buscar(escopo_atual, $3);
                if (p) {
                    p->inicializado = 1;
                    p->usado        = 1;
                }
                if (func_corrente && escopo_atual->pai) {
                    tabela_adicionar_param(
                        escopo_atual->pai, func_corrente, $3, $2, yylineno);
                }
                fprintf(stderr, "\033[1;32m   Parâmetro: %s (%s)\033[0m\n",
                        $3, enum_para_tipo($2));
            } else {
                registrar_erro(yylineno,
                    "parâmetro '%s' já declarado neste escopo", $3);
            }
        }
    | TOK_KW_DECL type TOK_ID TOK_KW_ASSIGN expr
        {
            if (!tipos_compativeis($2, $5.tipo)) {
                registrar_erro(yylineno,
                    "parâmetro '%s': valor padrão incompatível — "
                    "declarado como '%s', padrão é '%s'",
                    $3, enum_para_tipo($2), enum_para_tipo($5.tipo));
            }
            if (tabela_declarar(escopo_atual, $3, $2, yylineno) == 0) {
                Simbolo *p = tabela_buscar(escopo_atual, $3);
                if (p) {
                    p->inicializado = 1;
                    p->usado        = 1;
                    atribuir_se_concreto($3, $2, $5);
                }
                if (func_corrente && escopo_atual->pai) {
                    tabela_adicionar_param(
                        escopo_atual->pai, func_corrente, $3, $2, yylineno);
                }
                fprintf(stderr,
                    "\033[1;32m   Parâmetro com padrão: %s (%s)\033[0m\n",
                    $3, enum_para_tipo($2));
            } else {
                registrar_erro(yylineno,
                    "parâmetro '%s' já declarado neste escopo", $3);
            }
        }
    ;

/* ── !VAMOS! ID BORA | ARGS | ───────────────────────────────────────── */
func_call_expr
    : TOK_KW_CALL TOK_ID TOK_KW_PARAM TOK_PIPE
        { 
            num_args_atual = 0;
            func_chamada_atual = $2;
        }
      args TOK_PIPE
        {
            Simbolo *f = tabela_buscar_hierarquica(escopo_atual, $2);
            if (!f) {
                registrar_erro(yylineno, "função '%s' não declarada", $2);
                $$.tipo = TIPO_INVALIDO;
            } else if (f->categoria != TIPO_FUNCAO) {
                registrar_erro(yylineno, "'%s' não é uma função", $2);
                $$.tipo = TIPO_INVALIDO;
            } else {
                if (num_args_atual != f->dados.func.n_params) {
                    registrar_erro(yylineno,
                        "chamada a '%s': esperado %d argumento(s), "
                        "recebido %d",
                        $2, f->dados.func.n_params, num_args_atual);
                }
                $$.tipo = (f->dados.func.tipo_retorno != NULL)
                        ? *f->dados.func.tipo_retorno
                        : TIPO_INVALIDO;
                f->usado = 1;
                fprintf(stderr,
                    "\033[0;37m Chamada de função: %s(%d arg(s))\033[0m\n",
                    $2, num_args_atual);
            }
            char *t = novo_temp();
            char buf_args[32];
            snprintf(buf_args, sizeof(buf_args), "%d", num_args_atual);
            emitir(IC_CALL, t, $2, "", buf_args);
            $$.tem_valor  = 0;
            $$.tem_assign = 0;
            $$.v.ival     = 0;
            snprintf($$.lugar, LUGAR_MAX, "%s", t);
            num_args_atual    = 0;
            func_chamada_atual = NULL;
        }
    ;

args
    : /* vazio */
    | arg_list
    ;

arg_list
    : arg
    | arg_list TOK_SEP arg
    ;

arg
    : expr
        {
            if (func_chamada_atual) {
                Simbolo *f = tabela_buscar_hierarquica(escopo_atual, func_chamada_atual);
                if (f && f->categoria == TIPO_FUNCAO &&
                    num_args_atual < f->dados.func.n_params) {
                    /* percorre a lista encadeada até o índice correto */
                    Simbolo *p = f->dados.func.params;
                    for (int i = 0; i < num_args_atual && p != NULL; i++)
                        p = p->proximo;
                    if (p && $1.tipo != TIPO_INVALIDO &&
                        !tipos_compativeis(p->categoria, $1.tipo)) {
                        registrar_erro(yylineno,
                            "argumento %d de '%s': esperado '%s', recebido '%s'",
                            num_args_atual + 1,
                            func_chamada_atual,
                            enum_para_tipo(p->categoria),
                            enum_para_tipo($1.tipo));
                    }
                }
            }
            emitir(IC_PARAM, "", $1.lugar, "", "");
            num_args_atual++;
        }
    ;
/* ══════════════════════════════════════════════════════════════════════
   MAIN
   ══════════════════════════════════════════════════════════════════════ */

main_decl
    : TOK_KW_MAIN TOK_BLOCK_OPEN
        { criar_novo_escopo(); }
      stmts TOK_BLOCK_CLOSE
        {
            fprintf(stderr, "\033[1;32m Bloco main encerrado\033[0m\n");
            fechar_escopo();
        }
    ;

/* ══════════════════════════════════════════════════════════════════════
   STATEMENTS
   ══════════════════════════════════════════════════════════════════════ */

stmts
    : /* vazio */
    | stmts stmt
        { record_stmt(); }
    ;

stmt
    : decl_stmt
    | assign_stmt
    | break_stmt
    | if_stmt
    | while_stmt
    | for_stmt
    | foreach_stmt
    | return_opt
    /*
     * Bug 3 (corrigido): regras dedicadas para "ID masmas ," e "ID minusminus ,"
     * como statements. Têm precedência sobre "expr TOK_STMT_END" via ordem de
     * alternativas, evitando o problema de variable retornar apenas <cat> sem nome.
     * Chamam aplicar_inc_dec() que lê e atualiza o valor numérico na tabela.
     */
    | TOK_ID TOK_OP_INC TOK_STMT_END
        {
            Simbolo *v = tabela_buscar_hierarquica(escopo_atual, $1);
            if (!v) {
                registrar_erro(yylineno, "variável '%s' não declarada", $1);
            } else if (v->constante) {
                registrar_erro(yylineno,
                    "'%s' é constante e não pode ser incrementada", $1);
            } else {
                aplicar_inc_dec($1, +1, yylineno);
                emitir(IC_BINOP, $1, $1, "+", "1");
                fprintf(stderr, "\033[0;35m Incremento: %s\033[0m\n", $1);
            }
        }
    | TOK_ID TOK_OP_DEC TOK_STMT_END
        {
            Simbolo *v = tabela_buscar_hierarquica(escopo_atual, $1);
            if (!v) {
                registrar_erro(yylineno, "variável '%s' não declarada", $1);
            } else if (v->constante) {
                registrar_erro(yylineno,
                    "'%s' é constante e não pode ser decrementada", $1);
            } else {
                aplicar_inc_dec($1, -1, yylineno);
                emitir(IC_BINOP, $1, $1, "-", "1");
                fprintf(stderr, "\033[0;35m Decremento: %s\033[0m\n", $1);
            }
        }
    | expr TOK_STMT_END
    | error TOK_STMT_END
        { yyerrok; yyclearin; }
    ;

/* ── stopa , ─────────────────────────────────────────────────────────── */
break_stmt
    : TOK_KW_BREAK TOK_STMT_END
        {
            if (loop_depth == 0)
                registrar_erro(yylineno, "break (stopa) fora de loop");
            else
                fprintf(stderr, "\033[0;33m break (stopa)\033[0m\n");
        }
    ;

/* ── ID muack EXPR , ─────────────────────────────────────────────────── */
assign_stmt
    : TOK_ID TOK_KW_ASSIGN expr TOK_STMT_END
        {
            Simbolo *v = tabela_buscar_hierarquica(escopo_atual, $1);
            if (!v) {
                registrar_erro(yylineno, "variável '%s' não declarada", $1);
            } else if (v->constante) {
                registrar_erro(yylineno,
                    "'%s' é constante e não pode ser reatribuída", $1);
            } else if ($3.tipo != TIPO_INVALIDO && !tipos_compativeis(v->categoria, $3.tipo)) {
                registrar_erro(yylineno,
                    "atribuição incompatível: '%s' é '%s', expressão é '%s'",
                    $1, enum_para_tipo(v->categoria), enum_para_tipo($3.tipo));
            } else {
                atribuir_se_concreto($1, v->categoria, $3);
                emitir(IC_ASSIGN, $1, $3.lugar, "", "");
                v->inicializado = 1;
                v->usado        = 1;
                if ($3.tipo == TIPO_INVALIDO) v->nulo = 1;
                fprintf(stderr, "\033[0;35m Atribuição: %s\033[0m\n", $1);
            }
        }
    | TOK_ID TOK_BRACKET_OPEN expr TOK_BRACKET_CLOSE TOK_KW_ASSIGN expr TOK_STMT_END
        {
            Simbolo *v = tabela_buscar_hierarquica(escopo_atual, $1);
            if (!v) {
                registrar_erro(yylineno, "vetor '%s' não declarado", $1);
            } else if (v->categoria != TIPO_TROPA) {
                registrar_erro(yylineno, "'%s' não é um vetor", $1);
            } else {
               if ($3.tem_valor &&
                    ($3.tipo == TIPO_STUART || $3.tipo == TIPO_KEVIN || $3.tipo == TIPO_BOB)) {
                    if ($3.v.ival < 0) {
                        registrar_erro(yylineno,
                            "índice negativo em '%s[%lld]'",
                            $1, $3.v.ival);
                    } else if ($3.v.ival >= v->dados.tropa.tamanho) {
                        registrar_erro(yylineno,
                            "índice %lld fora dos limites em '%s[%d]'",
                            $3.v.ival, $1, v->dados.tropa.tamanho);
                    }
                }
                if ($6.tipo != TIPO_INVALIDO &&
                    !tipos_compativeis(v->dados.tropa.tipo_elemento, $6.tipo)) {
                    registrar_erro(yylineno,
                        "atribuição em '%s[...]': elemento é '%s', "
                        "expressão é '%s'",
                        $1,
                        enum_para_tipo(v->dados.tropa.tipo_elemento),
                        enum_para_tipo($6.tipo));
                }
                if ($3.tipo != TIPO_STUART && $3.tipo != TIPO_KEVIN &&
                    $3.tipo != TIPO_BOB   && $3.tipo != TIPO_INVALIDO) {
                    registrar_erro(yylineno,
                        "índice de '%s[...]' não é inteiro (é '%s')",
                        $1, enum_para_tipo($3.tipo));
                }
                v->usado = 1;
                emitir(IC_INDEX_W, $1, $3.lugar, "", $6.lugar);
                fprintf(stderr, "\033[0;35m Atribuição em vetor: %s[...]\033[0m\n", $1);
            }
        }
    ;

/* ── potato? EXPR :) STMTS :( { papaya? } [ bapple ] ───────────────── */
if_head
    : TOK_KW_IF expr
        {
            tipo_cond_atual = $2.tipo;
            label_fim_if_atual[0] = '\0';
            char *Lf = novo_label();
            snprintf(label_else_atual, LUGAR_MAX, "%s", Lf);
            emitir(IC_IF_GOTO, Lf, $2.lugar, "", "");
        }
    ;

if_stmt
    : if_head if_body
        {
            emitir(IC_LABEL, label_fim_if_atual, "", "", "");
            fprintf(stderr, "\033[0;36m if simples processado\033[0m\n");
        }
    | if_head if_body elif_list
        {
            emitir(IC_LABEL, label_fim_if_atual, "", "", "");
            fprintf(stderr, "\033[0;36m if com elif(s) processado\033[0m\n");
        }
    | if_head if_body else_block
        {
            emitir(IC_LABEL, label_fim_if_atual, "", "", "");
            fprintf(stderr, "\033[0;36m if com else processado\033[0m\n");
        }
    | if_head if_body elif_list else_block
        {
            emitir(IC_LABEL, label_fim_if_atual, "", "", "");
            fprintf(stderr, "\033[0;36m if com elif(s) e else processado\033[0m\n");
        }
    ;

if_body
    : TOK_BLOCK_OPEN
        {
            verificar_condicao(tipo_cond_atual, yylineno);
            criar_novo_escopo();
            push_stmt_block();
        }
      stmts TOK_BLOCK_CLOSE
        {
            int n = pop_stmt_block();
            if (n == 0) registrar_aviso(yylineno, "if com corpo vazio");
            fechar_escopo();
            if (label_fim_if_atual[0] == '\0') {
                char *Lfim = novo_label();
                snprintf(label_fim_if_atual, LUGAR_MAX, "%s", Lfim);
            }
            emitir(IC_GOTO, label_fim_if_atual, "", "", "");
            emitir(IC_LABEL, label_else_atual, "", "", "");
        }
    ;

elif_list
    : elif_block
    | elif_list elif_block
    ;

elif_block
    : TOK_KW_ELIF expr TOK_BLOCK_OPEN
        {
            tipo_cond_atual = $2.tipo;
            verificar_condicao(tipo_cond_atual, yylineno);
            char *Lf = novo_label();
            emitir(IC_IF_GOTO, Lf, $2.lugar, "", "");
            snprintf(label_else_atual, LUGAR_MAX, "%s", Lf);
            criar_novo_escopo();
            push_stmt_block();
        }
      stmts TOK_BLOCK_CLOSE
        {
            int n = pop_stmt_block();
            if (n == 0) registrar_aviso(yylineno, "elif com corpo vazio");
            fechar_escopo();
            emitir(IC_GOTO, label_fim_if_atual, "", "", "");
            emitir(IC_LABEL, label_else_atual, "", "", "");
        }
    ;

else_block
    : TOK_KW_ELSE TOK_BLOCK_OPEN
        { criar_novo_escopo(); push_stmt_block(); }
      stmts TOK_BLOCK_CLOSE
        {
            int n = pop_stmt_block();
            if (n == 0) registrar_aviso(yylineno, "else com corpo vazio");
            fechar_escopo();
        }
    ;

/* ── pwede na EXPR :) STMTS :( ─────────────────────────────────────── */
while_stmt
    : TOK_KW_WHILE expr
        {
            tipo_cond_atual = $2.tipo;
            char *Linicio = novo_label();
            snprintf(label_while_inicio, LUGAR_MAX, "%s", Linicio);
            emitir(IC_LABEL, Linicio, "", "", "");
            char *Lfim = novo_label();
            snprintf(label_while_fim, LUGAR_MAX, "%s", Lfim);
            emitir(IC_IF_GOTO, Lfim, $2.lugar, "", "");
        }
      TOK_BLOCK_OPEN
        {
            verificar_condicao(tipo_cond_atual, yylineno);
            criar_novo_escopo();
            push_stmt_block();
            loop_depth++;
        }
      stmts TOK_BLOCK_CLOSE
        {
            int n = pop_stmt_block();
            fechar_escopo();
            if (n == 0) registrar_aviso(yylineno, "while com corpo vazio");
            loop_depth--;
            emitir(IC_GOTO, label_while_inicio, "", "", "");
            emitir(IC_LABEL, label_while_fim, "", "", "");
            fprintf(stderr, "\033[1;30m while processado\033[0m\n");
        }
    ;

/* ── kampai ID em INT-INT-INT :) STMTS :( ──────────────────────────── */
for_stmt
    : TOK_KW_FOR TOK_ID TOK_OP_IN
        TOK_LIT_INT range_sep TOK_LIT_INT range_sep TOK_LIT_INT
        TOK_BLOCK_OPEN
        {
            int inicio = atoi($4);
            int fim    = atoi($6);
            int passo  = atoi($8);
            char buf_inicio[32];
            char buf_fim[32];
            char buf_passo[32];
            snprintf(buf_inicio, sizeof(buf_inicio), "%d", inicio);
            snprintf(buf_fim, sizeof(buf_fim), "%d", fim);
            snprintf(buf_passo, sizeof(buf_passo), "%d", passo);
            if (passo == 0)
                registrar_aviso(yylineno, "for com passo 0 (loop infinito)");
            else if (inicio == fim)
                registrar_aviso(yylineno, "for com início igual ao fim (corpo nunca executa)");
            emitir(IC_ASSIGN, $2, buf_inicio, "", "");
            criar_novo_escopo();
            push_stmt_block();
            loop_depth++;
            if (tabela_declarar(escopo_atual, $2, TIPO_STUART, yylineno) == 0) {
                Simbolo *it = tabela_buscar(escopo_atual, $2);
                if (it) {
                    it->inicializado = 1;
                    it->usado        = 1;
                }
            }
            char *Linicio = novo_label();
            char *Lfim    = novo_label();
            snprintf(label_for_inicio, LUGAR_MAX, "%s", Linicio);
            snprintf(label_for_fim,    LUGAR_MAX, "%s", Lfim);
            emitir(IC_LABEL, Linicio, "", "", "");
            char *tcond = novo_temp();
            const char *op_cond = (passo >= 0) ? "<" : "vector";
            emitir(IC_BINOP, tcond, $2, op_cond, buf_fim);
            emitir(IC_IF_GOTO, Lfim, tcond, "", "");
        }
      stmts TOK_BLOCK_CLOSE
        {
            int n = pop_stmt_block();
            if (n == 0) registrar_aviso(yylineno, "for com corpo vazio");
            emitir(IC_BINOP, $2, $2, "+", $8);
            emitir(IC_GOTO, label_for_inicio, "", "", "");
            emitir(IC_LABEL, label_for_fim, "", "", "");
            fprintf(stderr, "\033[1;30m for: %s em %s..%s (step %s)\033[0m\n",
                    $2, $4, $6, $8);
            fechar_escopo();
            loop_depth--;
        }
    ;

/* Separador de range do for: & (TOK_SEP) ou - (TOK_OP_SUB) */
range_sep
    : TOK_SEP
    | TOK_OP_SUB
    ;

/* ── whaaat ID em ID :) STMTS :( ───────────────────────────────────── */
foreach_stmt
    : TOK_KW_FOREACH TOK_ID TOK_OP_IN TOK_ID TOK_BLOCK_OPEN
        {
            Simbolo *iter = tabela_buscar_hierarquica(escopo_atual, $4);
            if (!iter) {
                registrar_erro(yylineno,
                    "'%s' não declarado para foreach", $4);
            } else if (iter->categoria != TIPO_TROPA) {
                registrar_erro(yylineno,
                    "'%s' não é vetor para foreach", $4);
            } else {
                iter->usado = 1;
            }
            criar_novo_escopo();
            push_stmt_block();
            loop_depth++;
            CategoriaSimbolo tipo_elem = (iter && iter->categoria == TIPO_TROPA)
                                         ? iter->dados.tropa.tipo_elemento
                                         : TIPO_INVALIDO;
            if (tipo_elem != TIPO_INVALIDO) {
                if (tabela_declarar(escopo_atual, $2, tipo_elem, yylineno) == 0) {
                    Simbolo *el = tabela_buscar(escopo_atual, $2);
                    if (el) {
                        el->inicializado = 1;
                        el->usado        = 1;
                    }
                }
            }
        }
      stmts TOK_BLOCK_CLOSE
        {
            int n = pop_stmt_block();
            if (n == 0) registrar_aviso(yylineno, "foreach com corpo vazio");
            fprintf(stderr, "\033[1;30m foreach: %s em %s\033[0m\n", $2, $4);
            fechar_escopo();
            loop_depth--;
        }
    ;

/* ══════════════════════════════════════════════════════════════════════
   EXPRESSÕES — com propagação de tipo E valor
   ══════════════════════════════════════════════════════════════════════ */

/*
 * expr retorna ValSem (campo <val> do union).
 * - Literais: tem_valor=1, v preenchido com o valor concreto.
 * - Operações compostas, variáveis, chamadas: tem_valor=0.
 * - variable e func_call_expr retornam <cat>; são elevados para
 *   ValSem nas produções abaixo.
 *
 * Bug 4: operadores relacionais usam tipo_dominante corrigido, de modo
 * que "pontos vector MAX" propaga TIPO_MOODI corretamente mesmo quando
 * um dos operandos vem de variável (TIPO_STUART resolvido via tabela).
 * Operadores lógicos/relacionais sempre resultam TIPO_MOODI — correto.
 */

        /* ── Operadores lógicos → TIPO_MOODI, sem valor concreto ── */
expr
    
    /* ── Operadores lógicos → TIPO_MOODI ── */
    /* ALTERADO: folding lógico quando ambos os operandos têm tem_valor=1 */
    : expr TOK_OP_OR expr
        {
            if ($1.tipo != TIPO_MOODI || $3.tipo != TIPO_MOODI)
                registrar_erro(yylineno, "operador 'silas' (or) exige operandos moodi");
            char *t = novo_temp();
            emitir(IC_BINOP, t, $1.lugar, "||", $3.lugar);
            $$.tipo = TIPO_MOODI; $$.tem_assign = 0;
            if ($1.tem_valor && $3.tem_valor) { /* ALTERADO: folding || */
                $$.tem_valor = 1;
                $$.v.ival = ($1.v.ival || $3.v.ival) ? 1 : 0;
            } else { $$.tem_valor = 0; $$.v.ival = 0; }
            snprintf($$.lugar, LUGAR_MAX, "%s", t);
        }
    | expr TOK_OP_AND expr
        {
            if ($1.tipo != TIPO_MOODI || $3.tipo != TIPO_MOODI)
                registrar_erro(yylineno, "operador 'et' (and) exige operandos moodi");
            char *t = novo_temp();
            emitir(IC_BINOP, t, $1.lugar, "&&", $3.lugar);
            $$.tipo = TIPO_MOODI; $$.tem_assign = 0;
            if ($1.tem_valor && $3.tem_valor) { /* ALTERADO: folding && */
                $$.tem_valor = 1;
                $$.v.ival = ($1.v.ival && $3.v.ival) ? 1 : 0;
            } else { $$.tem_valor = 0; $$.v.ival = 0; }
            snprintf($$.lugar, LUGAR_MAX, "%s", t);
        }
    | expr TOK_OP_IN expr
        {
            char *t = novo_temp();
            emitir(IC_BINOP, t, $1.lugar, "em", $3.lugar);
            $$.tipo = TIPO_MOODI; $$.tem_assign = 0;
            $$.tem_valor = 0; $$.v.ival = 0; /* sem folding para 'em' (range) */
            snprintf($$.lugar, LUGAR_MAX, "%s", t);
        }
    | TOK_OP_NOT expr
        {
            if ($2.tipo != TIPO_MOODI)
                registrar_erro(yylineno, "operador 'tatata' (not) exige operando moodi");
            char *t = novo_temp();
            emitir(IC_UNOP, t, $2.lugar, "!", "");
            $$.tipo = TIPO_MOODI; $$.tem_assign = 0;
            if ($2.tem_valor) { /* ALTERADO: folding ! */
                $$.tem_valor = 1;
                $$.v.ival = $2.v.ival ? 0 : 1;
            } else { $$.tem_valor = 0; $$.v.ival = 0; }
            snprintf($$.lugar, LUGAR_MAX, "%s", t);
        }

    /* ── Operadores relacionais → TIPO_MOODI ── */
    /* ALTERADO: folding relacional quando ambos os operandos têm tem_valor=1 */
    | expr TOK_OP_EQ expr
        {
            if (!((nivel_numerico($1.tipo) >= 0 && nivel_numerico($3.tipo) >= 0)
                  || ($1.tipo == $3.tipo && $1.tipo != TIPO_INVALIDO)))
                registrar_erro(yylineno, "operador relacional entre tipos incompatíveis ('%s' e '%s')",
                    enum_para_tipo($1.tipo), enum_para_tipo($3.tipo));
            char *t = novo_temp();
            emitir(IC_BINOP, t, $1.lugar, "==", $3.lugar);
            $$.tipo = TIPO_MOODI; $$.tem_assign = 0;
            if ($1.tem_valor && $3.tem_valor) { /* ALTERADO: folding == */
                $$.tem_valor = 1;
                $$.v.ival = ($1.v.ival == $3.v.ival) ? 1 : 0;
            } else { $$.tem_valor = 0; $$.v.ival = 0; }
            snprintf($$.lugar, LUGAR_MAX, "%s", t);
        }
    | expr TOK_OP_NEQ expr
        {
            if (!((nivel_numerico($1.tipo) >= 0 && nivel_numerico($3.tipo) >= 0)
                  || ($1.tipo == $3.tipo && $1.tipo != TIPO_INVALIDO)))
                registrar_erro(yylineno, "operador relacional entre tipos incompatíveis ('%s' e '%s')",
                    enum_para_tipo($1.tipo), enum_para_tipo($3.tipo));
            char *t = novo_temp();
            emitir(IC_BINOP, t, $1.lugar, "!=", $3.lugar);
            $$.tipo = TIPO_MOODI; $$.tem_assign = 0;
            if ($1.tem_valor && $3.tem_valor) { /* ALTERADO: folding != */
                $$.tem_valor = 1;
                $$.v.ival = ($1.v.ival != $3.v.ival) ? 1 : 0;
            } else { $$.tem_valor = 0; $$.v.ival = 0; }
            snprintf($$.lugar, LUGAR_MAX, "%s", t);
        }
    | expr TOK_OP_GT expr
        {
            if (!((nivel_numerico($1.tipo) >= 0 && nivel_numerico($3.tipo) >= 0)
                  || ($1.tipo == $3.tipo && $1.tipo != TIPO_INVALIDO)))
                registrar_erro(yylineno, "operador relacional entre tipos incompatíveis ('%s' e '%s')",
                    enum_para_tipo($1.tipo), enum_para_tipo($3.tipo));
            char *t = novo_temp();
            emitir(IC_BINOP, t, $1.lugar, ">", $3.lugar);
            $$.tipo = TIPO_MOODI; $$.tem_assign = 0;
            if ($1.tem_valor && $3.tem_valor) { /* ALTERADO: folding > */
                $$.tem_valor = 1;
                $$.v.ival = ($1.v.ival > $3.v.ival) ? 1 : 0;
            } else { $$.tem_valor = 0; $$.v.ival = 0; }
            snprintf($$.lugar, LUGAR_MAX, "%s", t);
        }
    | expr TOK_OP_LT expr
        {
            if (!((nivel_numerico($1.tipo) >= 0 && nivel_numerico($3.tipo) >= 0)
                  || ($1.tipo == $3.tipo && $1.tipo != TIPO_INVALIDO)))
                registrar_erro(yylineno, "operador relacional entre tipos incompatíveis ('%s' e '%s')",
                    enum_para_tipo($1.tipo), enum_para_tipo($3.tipo));
            char *t = novo_temp();
            emitir(IC_BINOP, t, $1.lugar, "<", $3.lugar);
            $$.tipo = TIPO_MOODI; $$.tem_assign = 0;
            if ($1.tem_valor && $3.tem_valor) { /* ALTERADO: folding < */
                $$.tem_valor = 1;
                $$.v.ival = ($1.v.ival < $3.v.ival) ? 1 : 0;
            } else { $$.tem_valor = 0; $$.v.ival = 0; }
            snprintf($$.lugar, LUGAR_MAX, "%s", t);
        }
    | expr TOK_OP_GTE expr
        {
            if (!((nivel_numerico($1.tipo) >= 0 && nivel_numerico($3.tipo) >= 0)
                  || ($1.tipo == $3.tipo && $1.tipo != TIPO_INVALIDO)))
                registrar_erro(yylineno, "operador relacional entre tipos incompatíveis ('%s' e '%s')",
                    enum_para_tipo($1.tipo), enum_para_tipo($3.tipo));
            char *t = novo_temp();
            emitir(IC_BINOP, t, $1.lugar, ">=", $3.lugar);
            $$.tipo = TIPO_MOODI; $$.tem_assign = 0;
            if ($1.tem_valor && $3.tem_valor) { /* ALTERADO: folding >= */
                $$.tem_valor = 1;
                $$.v.ival = ($1.v.ival >= $3.v.ival) ? 1 : 0;
            } else { $$.tem_valor = 0; $$.v.ival = 0; }
            snprintf($$.lugar, LUGAR_MAX, "%s", t);
        }
    | expr TOK_OP_LTE expr
        {
            if (!((nivel_numerico($1.tipo) >= 0 && nivel_numerico($3.tipo) >= 0)
                  || ($1.tipo == $3.tipo && $1.tipo != TIPO_INVALIDO)))
                registrar_erro(yylineno, "operador relacional entre tipos incompatíveis ('%s' e '%s')",
                    enum_para_tipo($1.tipo), enum_para_tipo($3.tipo));
            char *t = novo_temp();
            emitir(IC_BINOP, t, $1.lugar, "<=", $3.lugar);
            $$.tipo = TIPO_MOODI; $$.tem_assign = 0;
            if ($1.tem_valor && $3.tem_valor) { /* ALTERADO: folding <= */
                $$.tem_valor = 1;
                $$.v.ival = ($1.v.ival <= $3.v.ival) ? 1 : 0;
            } else { $$.tem_valor = 0; $$.v.ival = 0; }
            snprintf($$.lugar, LUGAR_MAX, "%s", t);
        }

    /* ── Operadores aritméticos → tipo dominante ── */
    /* Bug 4: tipo_dominante agora ignora TIPO_INVALIDO em vez de propagá-lo */
    /* ALTERADO: constant folding — calcula em compile-time quando ambos têm tem_valor=1 */
    | expr TOK_OP_ADD expr
        {
            if (nivel_numerico($1.tipo) < 0 || nivel_numerico($3.tipo) < 0)
                registrar_erro(yylineno, "operador aritmético entre tipos incompatíveis ('%s' e '%s')",
                    enum_para_tipo($1.tipo), enum_para_tipo($3.tipo));
            char *t = novo_temp();
            emitir(IC_BINOP, t, $1.lugar, "+", $3.lugar);
            $$.tipo = tipo_dominante($1.tipo, $3.tipo);
            $$.tem_assign = 0;
            if ($1.tem_valor && $3.tem_valor) { /* ALTERADO: folding + */
                $$.tem_valor = 1;
                if ($$.tipo == TIPO_WII || $$.tipo == TIPO_WIIII)
                    $$.v.dval = $1.v.dval + $3.v.dval;
                else
                    $$.v.ival = $1.v.ival + $3.v.ival;
                snprintf(t, LUGAR_MAX, "%lld", $$.v.ival); /* atualiza nome do temp com valor */
            } else {
                $$.tem_valor = 0; $$.v.ival = 0;
            }
            snprintf($$.lugar, LUGAR_MAX, "%s", t);
        }
    | expr TOK_OP_SUB expr
        {
            if (nivel_numerico($1.tipo) < 0 || nivel_numerico($3.tipo) < 0)
                registrar_erro(yylineno, "operador aritmético entre tipos incompatíveis ('%s' e '%s')",
                    enum_para_tipo($1.tipo), enum_para_tipo($3.tipo));
            char *t = novo_temp();
            emitir(IC_BINOP, t, $1.lugar, "-", $3.lugar);
            $$.tipo = tipo_dominante($1.tipo, $3.tipo);
            $$.tem_assign = 0;
            if ($1.tem_valor && $3.tem_valor) { /* ALTERADO: folding - */
                $$.tem_valor = 1;
                if ($$.tipo == TIPO_WII || $$.tipo == TIPO_WIIII)
                    $$.v.dval = $1.v.dval - $3.v.dval;
                else
                    $$.v.ival = $1.v.ival - $3.v.ival;
                snprintf(t, LUGAR_MAX, "%lld", $$.v.ival);
            } else {
                $$.tem_valor = 0; $$.v.ival = 0;
            }
            snprintf($$.lugar, LUGAR_MAX, "%s", t);
        }
    | expr TOK_OP_MUL expr
        {
            if (nivel_numerico($1.tipo) < 0 || nivel_numerico($3.tipo) < 0)
                registrar_erro(yylineno, "operador aritmético entre tipos incompatíveis ('%s' e '%s')",
                    enum_para_tipo($1.tipo), enum_para_tipo($3.tipo));
            char *t = novo_temp();
            emitir(IC_BINOP, t, $1.lugar, "*", $3.lugar);
            $$.tipo = tipo_dominante($1.tipo, $3.tipo);
            $$.tem_assign = 0;
            if ($1.tem_valor && $3.tem_valor) { /* ALTERADO: folding * */
                $$.tem_valor = 1;
                if ($$.tipo == TIPO_WII || $$.tipo == TIPO_WIIII)
                    $$.v.dval = $1.v.dval * $3.v.dval;
                else
                    $$.v.ival = $1.v.ival * $3.v.ival;
                snprintf(t, LUGAR_MAX, "%lld", $$.v.ival);
            } else {
                $$.tem_valor = 0; $$.v.ival = 0;
            }
            snprintf($$.lugar, LUGAR_MAX, "%s", t);
        }
    | expr TOK_OP_DIV expr
        {
            if (nivel_numerico($1.tipo) < 0 || nivel_numerico($3.tipo) < 0)
                registrar_erro(yylineno, "operador aritmético entre tipos incompatíveis ('%s' e '%s')",
                    enum_para_tipo($1.tipo), enum_para_tipo($3.tipo));
            char *t = novo_temp();
            emitir(IC_BINOP, t, $1.lugar, "/", $3.lugar);
            $$.tipo = tipo_dominante($1.tipo, $3.tipo);
            $$.tem_assign = 0;
            if ($1.tem_valor && $3.tem_valor) { /* ALTERADO: folding / */
                $$.tem_valor = 1;

                if ($$.tipo == TIPO_WII || $$.tipo == TIPO_WIIII) {
                    if ($3.v.dval == 0.0) {
                        registrar_erro(yylineno, "divisão por zero");
                        $$.v.dval = 0.0;
                    } else {
                        $$.v.dval = $1.v.dval / $3.v.dval;
                    }
                } else {
                    if ($3.v.ival == 0) {
                        registrar_erro(yylineno, "divisão por zero");
                        $$.v.ival = 0;
                    } else {
                        $$.v.ival = $1.v.ival / $3.v.ival;
                    }
                }
                snprintf(t, LUGAR_MAX, "%lld", $$.v.ival);
            } else {
                $$.tem_valor = 0; $$.v.ival = 0;
            }
            snprintf($$.lugar, LUGAR_MAX, "%s", t);
        }
    | expr TOK_OP_MOD expr
        {
            if (nivel_numerico($1.tipo) < 0 || nivel_numerico($3.tipo) < 0)
                registrar_erro(yylineno, "operador aritmético entre tipos incompatíveis ('%s' e '%s')",
                    enum_para_tipo($1.tipo), enum_para_tipo($3.tipo));
            char *t = novo_temp();
            emitir(IC_BINOP, t, $1.lugar, "%", $3.lugar);
            $$.tipo = tipo_dominante($1.tipo, $3.tipo);
            $$.tem_assign = 0;
            if ($1.tem_valor && $3.tem_valor) { /* ALTERADO: folding % */
                $$.tem_valor = 1;
                if ($3.v.ival == 0) {
                    registrar_erro(yylineno, "módulo por zero");
                    $$.v.ival = 0;
                } else {
                    $$.v.ival = $1.v.ival % $3.v.ival;
                }
                snprintf(t, LUGAR_MAX, "%lld", $$.v.ival);
            } else {
                $$.tem_valor = 0; $$.v.ival = 0;
            }
            snprintf($$.lugar, LUGAR_MAX, "%s", t);
        }
    | expr TOK_OP_POW expr
        {
            if (nivel_numerico($1.tipo) < 0 || nivel_numerico($3.tipo) < 0)
                registrar_erro(yylineno, "operador aritmético entre tipos incompatíveis ('%s' e '%s')",
                    enum_para_tipo($1.tipo), enum_para_tipo($3.tipo));
            char *t = novo_temp();
            emitir(IC_BINOP, t, $1.lugar, "**", $3.lugar);
            $$.tipo = tipo_dominante($1.tipo, $3.tipo);
            $$.tem_assign = 0;
            if ($1.tem_valor && $3.tem_valor) { /* ALTERADO: folding ** */
                $$.tem_valor = 1;
                /* pow() inteiro simples por iteração para evitar #include <math.h> */
                if ($$.tipo == TIPO_WII || $$.tipo == TIPO_WIIII) {
                    double base = $1.v.dval, exp = $3.v.dval;
                    double r = 1.0;
                    long long ei = (long long)exp;
                    for (long long i = 0; i < (ei < 0 ? -ei : ei); i++) r *= base;
                    $$.v.dval = (ei < 0 && base != 0.0) ? (1.0 / r) : r;
                } else {
                    long long base = $1.v.ival, exp = $3.v.ival;
                    long long r = 1;
                    for (long long i = 0; i < (exp < 0 ? 0 : exp); i++) r *= base;
                    $$.v.ival = r;
                    snprintf(t, LUGAR_MAX, "%lld", $$.v.ival);
                }
            } else {
                $$.tem_valor = 0; $$.v.ival = 0;
            }
            snprintf($$.lugar, LUGAR_MAX, "%s", t);
        }

    /* ── Unários ── */
    /* ALTERADO: folding unário quando o operando tem valor */
    | TOK_OP_SUB expr %prec UMINUS
        {
            char *t = novo_temp();
            emitir(IC_UNOP, t, $2.lugar, "-", "");
            $$.tipo = $2.tipo; $$.tem_assign = 0;
            if ($2.tem_valor) { /* ALTERADO: folding unário - */
                $$.tem_valor = 1;
                if ($2.tipo == TIPO_WII || $2.tipo == TIPO_WIIII)
                    $$.v.dval = -$2.v.dval;
                else
                    $$.v.ival = -$2.v.ival;
                snprintf(t, LUGAR_MAX, "%lld", $$.v.ival);
            } else {
                $$.tem_valor = 0; $$.v.ival = 0;
            }
            snprintf($$.lugar, LUGAR_MAX, "%s", t);
        }
    | TOK_OP_ADD expr %prec UPLUS
        {
            char *t = novo_temp();
            emitir(IC_UNOP, t, $2.lugar, "+", "");
            $$.tipo = $2.tipo; $$.tem_assign = 0;
            if ($2.tem_valor) { /* ALTERADO: folding unário + (identidade) */
                $$.tem_valor = 1;
                $$.v = $2.v;
                snprintf(t, LUGAR_MAX, "%lld", $$.v.ival);
            } else {
                $$.tem_valor = 0; $$.v.ival = 0;
            }
            snprintf($$.lugar, LUGAR_MAX, "%s", t);
        }

    /*
     * Bug 3: masmas/minusminus dentro de expressão (ex: "x muack y masmas")
     * continuam aqui para cobrir uso em contexto de expr.
     * Para uso como statement standalone ("pontos masmas,") a regra
     * dedicada em stmt tem prioridade e chama aplicar_inc_dec().
     */
    | variable TOK_OP_INC
        {
            if ($1.tipo != TIPO_STUART && $1.tipo != TIPO_KEVIN &&
                $1.tipo != TIPO_BOB   && $1.tipo != TIPO_WII   && $1.tipo != TIPO_WIIII) {
                registrar_erro(yylineno,
                    "incremento (masmas) em variável não numérica ('%s')",
                    enum_para_tipo($1.tipo));
            }
            char *t = novo_temp();
            emitir(IC_ASSIGN, t, $1.lugar, "", "");
            emitir(IC_BINOP, $1.lugar, $1.lugar, "++", "1");
            $$.tipo = $1.tipo; $$.tem_valor = 0; $$.tem_assign = 0; $$.v.ival = 0;
            snprintf($$.lugar, LUGAR_MAX, "%s", t);
        }
    | variable TOK_OP_DEC
        {
            if ($1.tipo != TIPO_STUART && $1.tipo != TIPO_KEVIN &&
                $1.tipo != TIPO_BOB   && $1.tipo != TIPO_WII   && $1.tipo != TIPO_WIIII) {
                registrar_erro(yylineno,
                    "decremento (minusminus) em variável não numérica ('%s')",
                    enum_para_tipo($1.tipo));
            }
            char *t = novo_temp();
            emitir(IC_ASSIGN, t, $1.lugar, "", "");
            emitir(IC_BINOP, $1.lugar, $1.lugar, "--", "1");
            $$.tipo = $1.tipo; $$.tem_valor = 0; $$.tem_assign = 0; $$.v.ival = 0;
            snprintf($$.lugar, LUGAR_MAX, "%s", t);
        }

    /* ── Agrupamento ── */
    | TOK_PAREN_OPEN expr TOK_PAREN_CLOSE { $$ = $2; }

    /* ── Folhas ── */
    | literal        { $$ = $1; }
    | variable       { $$ = $1; }
    | func_call_expr { $$ = $1; }
    ;

/* ── ID | ID[EXPR] | VAR.ID ─────────────────────────────────────────── */
variable
    : TOK_ID
        {
            Simbolo *v = tabela_buscar_hierarquica(escopo_atual, $1);
            if (!v) {
                registrar_erro(yylineno,
                    "variável '%s' usada sem declaração", $1);
                $$.tipo = TIPO_INVALIDO;
            } else {
                if (!v->inicializado && v->categoria != TIPO_FUNCAO) {
                    registrar_erro(yylineno,
                        "'%s' usada antes de ser inicializada", $1);
                }
                v->usado = 1;
                $$.tipo = v->categoria;
            }
            /* ALTERADO: propaga valor da tabela de símbolos quando disponível.
             * Isso permite constant folding em expressões como "x + 1" quando
             * x foi declarado e inicializado com um literal concreto.          */
            $$.tem_valor  = 0;
            $$.tem_assign = 0;
            $$.v.ival     = 0;
            if (v && v->inicializado && v->dados.valor) {
                switch (v->categoria) {
                    case TIPO_STUART:
                        $$.tem_valor = 1;
                        $$.v.ival    = (long long)(*(int*)v->dados.valor);
                        break;
                    case TIPO_KEVIN:
                        $$.tem_valor = 1;
                        $$.v.ival    = *(long long*)v->dados.valor;
                        break;
                    case TIPO_BOB:
                        $$.tem_valor = 1;
                        $$.v.ival    = (long long)(*(short*)v->dados.valor);
                        break;
                    case TIPO_WII:
                        $$.tem_valor = 1;
                        $$.v.dval    = (double)(*(float*)v->dados.valor);
                        break;
                    case TIPO_WIIII:
                        $$.tem_valor = 1;
                        $$.v.dval    = *(double*)v->dados.valor;
                        break;
                    case TIPO_MOODI:
                        $$.tem_valor = 1;
                        $$.v.ival    = (long long)(*(char*)v->dados.valor);
                        break;
                    default:
                        /* Tipos compostos (gelato, tropa, etc.) não propagam valor */
                        break;
                }
            }
            snprintf($$.lugar, LUGAR_MAX, "%s", $1);
        }
    | TOK_ID TOK_BRACKET_OPEN expr TOK_BRACKET_CLOSE
        {
            Simbolo *v = tabela_buscar_hierarquica(escopo_atual, $1);
            if (!v) {
                registrar_erro(yylineno, "vetor '%s' não declarado", $1);
                $$.tipo = TIPO_INVALIDO;
            } else if (v->categoria != TIPO_TROPA) {
                registrar_erro(yylineno, "'%s' não é vetor", $1);
                $$.tipo = TIPO_INVALIDO;
            } else {
                if ($3.tipo != TIPO_STUART && $3.tipo != TIPO_KEVIN &&
                    $3.tipo != TIPO_BOB   && $3.tipo != TIPO_INVALIDO) {
                    registrar_erro(yylineno,
                        "índice de '%s[...]' não é inteiro (é '%s')",
                        $1, enum_para_tipo($3.tipo));
                }
                if ($3.tem_valor &&
                    ($3.tipo == TIPO_STUART || $3.tipo == TIPO_KEVIN || $3.tipo == TIPO_BOB)) {
                    if ($3.v.ival < 0) {
                        registrar_erro(yylineno,
                            "índice negativo em '%s[%lld]'",
                            $1, $3.v.ival);
                    } else if ($3.v.ival >= v->dados.tropa.tamanho) {
                        registrar_erro(yylineno,
                            "índice %lld fora dos limites em '%s[%d]'",
                            $3.v.ival, $1, v->dados.tropa.tamanho);
                    }
                }
                v->usado = 1;
                $$.tipo = v->dados.tropa.tipo_elemento;
                char *t = novo_temp();
                emitir(IC_INDEX_R, t, $1, "", $3.lugar);
                snprintf($$.lugar, LUGAR_MAX, "%s", t);
            }
            $$.tem_valor  = 0;
            $$.tem_assign = 0;
            $$.v.ival     = 0;
        }
    | variable TOK_DOT TOK_ID
        {
            if ($1.tipo != TIPO_GELATO && $1.tipo != TIPO_INVALIDO) {
                registrar_erro(yylineno,
                    "acesso a campo '.%s' em variável que não é struct", $3);
                $$.tipo = TIPO_INVALIDO;
            } else if ($1.tipo == TIPO_GELATO) {
                /* VERIFICAÇÃO SEMÂNTICA: confirma que o campo existe na struct */
                /* Extrai nome da variável base do $1.lugar (sem índices) */
                char base_nome[LUGAR_MAX];
                strncpy(base_nome, $1.lugar, LUGAR_MAX - 1);
                base_nome[LUGAR_MAX - 1] = '\0';
                
                /* Remove qualquer índice de vetor do nome (ex: "p[0]" -> "p") */
                char *bracket = strchr(base_nome, '[');
                if (bracket) *bracket = '\0';
                
                /* Obtém o nome da struct para essa variável */
                const char *struct_name = obter_struct_de_var(base_nome);
                if (struct_name) {
                    /* Procura o campo na struct */
                    Simbolo *campo = tabela_obter_campo_gelato(escopo_atual, struct_name, $3);
                    if (campo == NULL) {
                        registrar_erro(yylineno,
                            "campo '%s' não existe na struct '%s'", $3, struct_name);
                        $$.tipo = TIPO_INVALIDO;
                    } else {
                        /* Campo encontrado: use seu tipo */
                        $$.tipo = campo->categoria;
                        fprintf(stderr, "\033[0;33m Acesso válido a campo: %s.%s (tipo: %s)\033[0m\n",
                                struct_name, $3, enum_para_tipo($$.tipo));
                    }
                } else {
                    /* Não encontrou a struct: tipo inválido */
                    $$.tipo = TIPO_INVALIDO;
                }
            } else {
                /* TIPO_INVALIDO: propaga sem erro adicional */
                $$.tipo = TIPO_INVALIDO;
            }
            
            $$.tem_valor  = 0;
            $$.tem_assign = 0;
            $$.v.ival     = 0;
            {
                char base[LUGAR_MAX];
                size_t base_len;
                size_t campo_len;
                size_t campo_max;

                strncpy(base, $1.lugar, LUGAR_MAX - 2);
                base[LUGAR_MAX - 2] = '\0';
                base_len  = strlen(base);
                campo_len = strlen($3);
                campo_max = LUGAR_MAX - base_len - 2;
                if (campo_max > campo_len) campo_max = campo_len;

                memcpy($$.lugar, base, base_len);
                $$.lugar[base_len] = '.';
                memcpy($$.lugar + base_len + 1, $3, campo_max);
                $$.lugar[base_len + 1 + campo_max] = '\0';
            }
        }
    ;

/* ── Literais → tipo estático + valor concreto ───────────────────────── */
literal
    : TOK_LIT_INT
        {
            $$.tipo       = TIPO_STUART;
            $$.tem_valor  = 1;
            $$.tem_assign = 0;
            $$.v.ival     = atoll($1);
            snprintf($$.lugar, LUGAR_MAX, "%s", $1);
        }
    | TOK_LIT_FLOAT
        {
            $$.tipo       = TIPO_WII;
            $$.tem_valor  = 1;
            $$.tem_assign = 0;
            $$.v.dval     = atof($1);
            snprintf($$.lugar, LUGAR_MAX, "%s", $1);
        }
    | TOK_LIT_STRING
        {
            $$.tipo       = TIPO_BLABLABLA;
            $$.tem_valor  = 1;
            $$.tem_assign = 0;
            $$.v.sval     = $1;
            snprintf($$.lugar, LUGAR_MAX, "%s", $1);
        }
    | TOK_LIT_TRUE
        {
            $$.tipo       = TIPO_MOODI;
            $$.tem_valor  = 1;
            $$.tem_assign = 0;
            $$.v.ival     = 1;
            snprintf($$.lugar, LUGAR_MAX, "%s", "1");
        }
    | TOK_LIT_FALSE
        {
            $$.tipo       = TIPO_MOODI;
            $$.tem_valor  = 1;
            $$.tem_assign = 0;
            $$.v.ival     = 0;
            snprintf($$.lugar, LUGAR_MAX, "%s", "0");
        }
    /*
     * Bug 2 (corrigido): noo agora tem tem_valor=1 para que var_decl
     * detecte que houve uma cláusula "muack noo" e marque
     * inicializado=1 e nulo=1 no símbolo. tipo=TIPO_INVALIDO é mantido
     * pois noo não tem tipo concreto — atribuir_se_concreto ignora
     * TIPO_INVALIDO e não tenta gravar nada na tabela.
     */
    | TOK_LIT_NULL
        {
            $$.tipo       = TIPO_INVALIDO; /* sem tipo concreto */
            $$.tem_valor  = 1;             /* Bug 2: sinaliza que houve atribuição */
            $$.tem_assign = 0;
            $$.v.ival     = 0;
            snprintf($$.lugar, LUGAR_MAX, "%s", "noo");
        }
    ;

%%

/* ══════════════════════════════════════════════════════════════════════
   MAIN
   ══════════════════════════════════════════════════════════════════════= */

int main(int argc, char **argv) {
    printf(
        "\033[1;34m"
        "╔══════════════════════════════════════════════════════════════════════════════════════╗\n"
        "║           COMPILADOR MINIONESE — Analisador Sintático + Semântico                    ║\n"
        "╚══════════════════════════════════════════════════════════════════════════════════════╝\n"
        "\033[0m"
    );

    codegen_init();
    iniciar_escopo_global();

    if (argc >= 2) {
        FILE *f = fopen(argv[1], "r");
        if (!f) {
            fprintf(stderr,
                "\033[1;31m[ERRO] Não foi possível abrir '%s'\033[0m\n", argv[1]);
            return 1;
        }
        printf("\033[1;32m  Arquivo: %s\033[0m\n\n", argv[1]);

        set_arquivo_fonte(argv[1]);
        imprimir_fonte_numerado(argv[1]);
        fclose(f);

        yyin = fopen(argv[1], "r");
        if (!yyin) {
            fprintf(stderr,
                "\033[1;31m[ERRO] Não foi possível reabrir '%s'\033[0m\n", argv[1]);
            return 1;
        }
    } else {
        printf("\033[1;33m  Lendo da entrada padrão (stdin)...\033[0m\n\n");
    }

    int resultado = yyparse();

    if (argc >= 2) fclose(yyin);

    /* Imprime a tabela de símbolos do escopo global ao final */
    tabela_imprimir(escopo_atual);

    if (num_erros == 0 && resultado == 0) {
        codegen_imprimir(stdout);
    }

    /* ── Resumo de erros ── */
    if (num_erros == 0 && resultado == 0) {
        printf(
            "\033[1;32m\n"
            "╔═════════════════════════════════════════════════════════════════════════════════════╗\n"
            "║            Análise sintática e semântica concluída sem erros!                       ║\n"
            "╚═════════════════════════════════════════════════════════════════════════════════════╝\n"
            "\033[0m"
        );

    } else {
        #define LARGURA_CAIXA_ERRO 140

        fprintf(stderr, "\033[1;31m\n╔");
        for (int i = 0; i < LARGURA_CAIXA_ERRO; i++) fprintf(stderr, "═");
        fprintf(stderr, "╗\n");

        char titulo1[80], titulo2[80];
        snprintf(titulo1, sizeof(titulo1), "   Programa NÃO compilado. Total de %-2d erro(s).", num_erros);
        snprintf(titulo2, sizeof(titulo2), "     Léxicos: %-3d   Sintáticos: %-3d   Semânticos: %-3d",
                 num_erros_lexicos, num_erros_sintaticos, num_erros_semanticos);
        for (int t = 0; t < 2; t++) {
            const char *titulo = (t == 0) ? titulo1 : titulo2;
            int tbytes = (int)strlen(titulo);
            int tcols = 0;
            for (int i = 0; titulo[i]; ) {
                unsigned char c = titulo[i];
                if      (c < 0x80) { i += 1; }
                else if (c < 0xE0) { i += 2; }
                else if (c < 0xF0) { i += 3; }
                else               { i += 4; }
                tcols++;
            }
            int tpadding = LARGURA_CAIXA_ERRO + (tbytes - tcols);
            fprintf(stderr, "║%-*s║\n", tpadding, titulo);
        }

        fprintf(stderr, "╠");
        for (int i = 0; i < LARGURA_CAIXA_ERRO; i++) fprintf(stderr, "═");
        fprintf(stderr, "╣\n");

        int lim = num_erros < MAX_ERROS ? num_erros : MAX_ERROS;
        for (int e = 0; e < lim; e++) {
            const char *msg = lista_erros[e].msg;
            int len = (int)strlen(msg);
            int offset = 0;
            int primeira = 1;
            while (offset < len || primeira) {
                int MAX_COL = primeira ? (LARGURA_CAIXA_ERRO - 35) : LARGURA_CAIXA_ERRO;
                char chunk[256] = "";
                int chunk_cols = 0;
                int chunk_bytes = 0;
                int i = offset;
                int last_space_i = offset;
                int last_space_bytes = 0;
                int last_space_cols = 0;
                while (i < len && chunk_cols < MAX_COL) {
                    unsigned char c = msg[i];
                    int sz = (c < 0x80) ? 1 : (c < 0xE0) ? 2 : (c < 0xF0) ? 3 : 4;
                    if (chunk_cols + 1 > MAX_COL) break;
                    if (c == ' ') {
                        last_space_i = i + sz;
                        last_space_bytes = chunk_bytes + sz;
                        last_space_cols = chunk_cols + 1;
                    }
                    memcpy(chunk + chunk_bytes, msg + i, sz);
                    chunk_bytes += sz;
                    chunk_cols++;
                    i += sz;
                }
                if (i < len && last_space_i > offset) {
                    i = last_space_i;
                    chunk_bytes = last_space_bytes;
                    chunk_cols = last_space_cols;
                }
                chunk[chunk_bytes] = '\0';
                if (primeira) {
                    int padding = (LARGURA_CAIXA_ERRO - 35) + (chunk_bytes - chunk_cols);
                    fprintf(stderr, "║  Erro %2d %-11s → linha %3d: %-*s║\n",
                            e + 1, lista_erros[e].tipo,
                            lista_erros[e].linha, padding, chunk);
                    primeira = 0;
                } else {
                    int cbytes = (int)strlen(chunk);
                    int ccols = 0;
                    for (int ci = 0; chunk[ci]; ) {
                        unsigned char cc = chunk[ci];
                        if      (cc < 0x80) { ci += 1; }
                        else if (cc < 0xE0) { ci += 2; }
                        else if (cc < 0xF0) { ci += 3; }
                        else                { ci += 4; }
                        ccols++;
                    }
                    int cont_padding = LARGURA_CAIXA_ERRO + (cbytes - ccols);
                    fprintf(stderr, "║  %-*s║\n", cont_padding, chunk);
                }
                offset = i;
                if (offset >= len) break;
            }
        }
        fprintf(stderr, "╚");
        for (int i = 0; i < LARGURA_CAIXA_ERRO; i++) fprintf(stderr, "═");
        fprintf(stderr, "╝\n\033[0m");
        #undef LARGURA_CAIXA_ERRO
    }
    /* ── Resumo de avisos ── */
    if (num_avisos > 0) {
        fprintf(stderr, "\033[1;33m\n"
            "╔═══════════════════════════════════════════════════════════════════════════════════════════════════════════════╗\n"
            "║   Análise concluída com %-2d aviso(s).                                                                          ║\n"
            "╠═══════════════════════════════════════════════════════════════════════════════════════════════════════════════╣\n",
            num_avisos);

        int lim_av = num_avisos < MAX_ERROS ? num_avisos : MAX_ERROS;
        for (int a = 0; a < lim_av; a++) {
            const char *msg = lista_avisos[a].msg;
            int bytes = (int)strlen(msg);
            int colunas = 0;
            for (int i = 0; msg[i]; ) {
                unsigned char c = msg[i];
                if      (c < 0x80) { i += 1; }
                else if (c < 0xE0) { i += 2; }
                else if (c < 0xF0) { i += 3; }
                else               { i += 4; }
                colunas++;
            }
            int padding = 75 + (bytes - colunas);
            fprintf(stderr, "║   Aviso %2d → Próximo à linha %3d: %-*s ║\n",
                    a + 1, lista_avisos[a].linha, padding, msg);
        }
        fprintf(stderr,
            "╚═══════════════════════════════════════════════════════════════════════════════════════════════════════════════╝\n"
            "\033[0m\n");
    }

    tabela_liberar(escopo_atual);
    free(escopo_atual);
    codegen_liberar();

    return (num_erros > 0 || resultado != 0) ? 1 : 0;
}
