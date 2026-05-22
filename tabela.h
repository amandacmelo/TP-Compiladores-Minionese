#ifndef TABELA_H
#define TABELA_H


 // tabela.h — Tabela de Símbolos (Hash)
 // Linguagem: Minionese
 
#include "tipo.h"
#include <stdio.h>
#include <stdlib.h>
#include <stddef.h>
#include <string.h>

#define TAM_HASH 211   // tamanho da tabela (primo = menos colisões) 


typedef struct Simbolo {
    char *nome;
    CategoriaSimbolo categoria; // tipo do símbolo (Stuart, Kevin, Bob, Blablabla, Tropa, Gelato, Funcao, Enum, TypeDef)
    int linha; // para mensagens de erro
    int inicializado; // 0 = declarado mas sem valor, 1 = declarado e com valor (pode ser nulo explicitamente)
    int constante; // 0 = variável normal, 1 = constante (underwear)
    int nulo; // 0 = nao eh nulo, 1 = valor explicitamente nulo (noo) 

    // apenas um desses será usado por vez
    union {
        void *valor;    // Para Stuart, Kevin, Bob, (tipos primitivos) e Blablabla (string )
        
        // Para Tropa (vetor)
        struct {
            int tamanho;
            CategoriaSimbolo tipo_elemento; // tipo dos elementos 
            void *dados;   // ponteiro para o array alocado
        } tropa;
        

        // Para Funções
        struct {                
            int n_params;
            struct Simbolo *params; 
            CategoriaSimbolo *tipo_retorno; // tipo de retorno (NULL se void ou ainda não definido)
        } func;
       
        // Para structs (gelato)
        struct Simbolo *campos;  

        // Para enum (hanadulsae)
        struct {
            int n_valores;
            struct Simbolo *valores;  // lista encadeada de valores do enum (cada um é um Simbolo com nome e índice)
        } enum_data;

        struct {
            CategoriaSimbolo tipo_alvo;   // tipo primitivo ou categoria-alvo
            struct Simbolo  *simbolo_alvo;  // se for typedef de Gelato, aponta para o símbolo do Gelato; caso contrário, NULL
        } td;

    } dados;

    struct Simbolo *proximo; // para resolver colisões na tabela (lista encadeada)
} Simbolo;



// A tabela: vetor de ponteiros para Simbolo
typedef struct TabelaHash {
    Simbolo *entradas[TAM_HASH];
    struct TabelaHash *pai; // Aponta para o escopo anterior
} TabelaHash;



// Gerenciamento de escopos (pilha de tabelas)
void iniciar_escopo_global(void);
void criar_novo_escopo(void);
void finalizar_escopo(void);

// =================================================================================
// Funções de manipulação da tabela

// Inicializa a tabela (zera todos os ponteiros)              
void tabela_inicializar(TabelaHash *t);

// Função de hash: transforma o nome num índice          
unsigned int tabela_hash(const char *nome);

// para tu Stuart x
// Declara um símbolo sem valor (inicializado = 0)
// Erro se o nome já existir no mesmo escopo
// Retorna 0 = ok, -1 = já declarado
int tabela_declarar(TabelaHash *t,
                    const char *nome,
                    CategoriaSimbolo tipo,
                    int         linha);
 
// x muack 42
// Atribui valor a um símbolo já declarado (inicializado = 1)
// Retorna  0 = ok
//         -1 = variável não declarada (erro semântico)
//         -2 = tipo incompatível (reservado para expansão)
//         -3 = tentativa de atribuir a uma constante
int tabela_atribuir(TabelaHash *t,
                    const char *nome,
                    const void *valor);
 

// Busca um símbolo pelo nome, Retorna o nó ou NULL        
Simbolo *tabela_buscar(TabelaHash *t, const char *nome);

// Imprime toda a tabela (modo stand-alone)
void tabela_imprimir(TabelaHash *t);

// Libera toda a memória alocada (nome, tipo, valor e nós)   
void tabela_liberar(TabelaHash *t);

// Busca com regras hierárquicas (procura no escopo atual e sobe)
Simbolo *tabela_buscar_hierarquica(TabelaHash *t, const char *nome);


// ==================================================================================================
// Funções para manipular typedefs
int tabela_declarar_typedef(TabelaHash *t, const char *nome, CategoriaSimbolo tipo_alvo, Simbolo *simbolo_alvo, int linha);
CategoriaSimbolo tabela_resolver_tipo(TabelaHash *t, CategoriaSimbolo cat, const char *nome_tipo);
Simbolo *tabela_resolver_gelato(TabelaHash *t, const char *nome_tipo);

// ==================================================================================================
// Funções para manipular vetores (TIPO_TROPA)

// Inicializa um vetor com tamanho e tipo de elemento
int tabela_inicializar_vetor(TabelaHash *t, const char *nome_vetor, int tamanho, CategoriaSimbolo tipo_elemento, int linha);

// Atribui valor a um elemento específico do vetor
int tabela_atribuir_elemento_vetor(TabelaHash *t, const char *nome_vetor, int indice, const void *valor, int linha);

// Acessa o valor de um elemento do vetor
void *tabela_acessar_elemento_vetor(TabelaHash *t, const char *nome_vetor, int indice, int linha);

// ==================================================================================================
// Funções para manipular enumerações (TIPO_ENUM)

// Adiciona um valor a uma enumeração (hanadulsae)
int tabela_adicionar_valor_enum(TabelaHash *t, const char *nome_enum, const char *nome_valor, int indice, int linha);

// Busca um valor específico dentro de uma enumeração
Simbolo *tabela_buscar_valor_enum(TabelaHash *t, const char *nome_enum, const char *nome_valor);

// Retorna o índice de um valor dentro de uma enumeração
int tabela_obter_indice_valor_enum(TabelaHash *t, const char *nome_enum, const char *nome_valor);

// ==================================================================================================
// Funções para manipular structs (TIPO_GELATO)

// Adiciona um campo a uma estrutura (gelato)
int tabela_adicionar_campo_gelato(TabelaHash *t, const char *nome_struct, const char *nome_campo, CategoriaSimbolo tipo_campo, int linha);

// Obtém um campo específico de uma estrutura
Simbolo *tabela_obter_campo_gelato(TabelaHash *t, const char *nome_struct, const char *nome_campo);


// ==================================================================================================
// Funções para manipular funções (TIPO_FUNCAO)

// Adicionar parâmetro a função
int tabela_adicionar_param(TabelaHash *t, const char *nome_funcao, const char *nome_param, CategoriaSimbolo tipo_param, int linha);

// Define o tipo de retorno de uma função
int tabela_definir_tipo_retorno(TabelaHash *t, const char *nome_funcao, CategoriaSimbolo tipo_retorno, int linha);

// Obtém o tipo de retorno de uma função
CategoriaSimbolo tabela_obter_tipo_retorno(TabelaHash *t, const char *nome_funcao);

// ==================================================================================================


// Retorna o tamanho em bytes de cada tipo da Minionese
size_t tamanho_tipo(CategoriaSimbolo tipo);

// Retorna o nome do tipo a partir da categoria (usado na impressão)
const char *enum_para_tipo(CategoriaSimbolo cat);

// Libera conteúdo de um símbolo
void free_simbolo_contents(Simbolo *s);


#endif /* TABELA_H */