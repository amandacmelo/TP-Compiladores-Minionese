#ifndef TIPO_H
#define TIPO_H

typedef enum {
    // Tipos Primitivos
    TIPO_STUART,     // int
    TIPO_KEVIN,      // long int
    TIPO_BOB,        // short int
    TIPO_WII,        // float
    TIPO_WIIII,      // double
    TIPO_MOODI,      // booleano
    TIPO_BLABLABLA,  // string

    // Categorias de Símbolos
    TIPO_CONSTANTE,  // marca constants (underwear)

    // Novas Estruturas
    TIPO_TYPEDEF,
    TIPO_TROPA,      // Vetor
    TIPO_GELATO,     // Struct
    TIPO_FUNCAO,     // plano
    TIPO_ENUM,       // hanadulsae
    TIPO_INVALIDO
} CategoriaSimbolo;

#endif /* TIPO_H */