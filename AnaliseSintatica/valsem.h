/*
 * valsem.h — Definição compartilhada de ValSem_s / ValSem
 *
 * PROBLEMA QUE ESTE HEADER RESOLVE:
 *   O Bison grava literalmente "struct ValSem_s val;" no .tab.h gerado.
 *   Quando o lexer (LexMinionese.l) inclui o .tab.h, o compilador precisa
 *   ver a definição COMPLETA de struct ValSem_s antes desse ponto — mas
 *   ela estava apenas no bloco %{ %} do .y, que só vai para o .tab.c,
 *   nunca para o .tab.h.
 *
 *   Solução: definir struct ValSem_s aqui e incluir este header ANTES
 *   do .tab.h em todo arquivo que use o union do Bison.
 *
 * ORDEM DE INCLUSÃO OBRIGATÓRIA (lexer e parser):
 *   #include "valsem.h"                             // 1º — define struct ValSem_s
 *   #include "AnaliseSintatica/parser_minionese.tab.h"  // 2º — usa struct ValSem_s
 *
 * DEPENDÊNCIA INTENCIONAL:
 *   Inclui apenas "tipo.h" (que define CategoriaSimbolo), NÃO "tabela.h".
 *   Isso evita dependência circular: tabela.h -> tipo.h -> ok,
 *   mas valsem.h -> tabela.h -> (tabela.h inclui tipo.h) seria redundante
 *   e poderia causar problemas de ordem em TUs que incluem ambos.
 */

#ifndef VALSEM_H
#define VALSEM_H

#include "TabelaDeSimbolos/tipo.h"   /* CategoriaSimbolo */

/*
 * Struct nomeada com tag "ValSem_s".
 *
 * A tag é OBRIGATÓRIA: o %union do Bison grava o campo como
 *   "struct ValSem_s val;"
 * O compilador precisa ver essa tag definida antes de processar o union.
 * Um typedef anônimo (typedef struct { ... } ValSem) não funcionaria aqui
 * porque o Bison usa a sintaxe "struct ValSem_s", não "ValSem".
 */
struct ValSem_s {
    CategoriaSimbolo tipo;
    int              tem_valor;   /* 1 = literal concreto; 0 = runtime */
    union {
        long long  ival;          /* TIPO_STUART, KEVIN, BOB, MOODI     */
        double     dval;          /* TIPO_WII, WIIII                    */
        char      *sval;          /* TIPO_BLABLABLA — ponteiro do lexer */
    } v;
};

/* Permite usar "ValSem" como nome curto no código C do parser */
typedef struct ValSem_s ValSem;

#endif /* VALSEM_H */
