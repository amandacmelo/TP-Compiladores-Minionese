#include "tabela.h"

// Variável global que aponta para o topo da pilha de tabelas
TabelaHash *escopo_atual = NULL;


// ========================================== FUNÇÕES DE ESCOPO ==========================================

// Inicializar o primeiro escopo (Global)
void iniciar_escopo_global() {
    escopo_atual = malloc(sizeof(TabelaHash));
    tabela_inicializar(escopo_atual);
    escopo_atual->pai = NULL; // É a base de tudo
}

// Criar novo escopo ao encontrar ":("
void criar_novo_escopo() {
    TabelaHash *novo_escopo = malloc(sizeof(TabelaHash));
    tabela_inicializar(novo_escopo);
    novo_escopo->pai = escopo_atual; // Aponta para o anterior
    escopo_atual = novo_escopo;      // Atualiza o topo
}

// Destruir escopo ao encontrar ":)"
void finalizar_escopo() {
    if (escopo_atual->pai != NULL) {
        TabelaHash *temp = escopo_atual;
        escopo_atual = escopo_atual->pai; // Volta para o pai
        tabela_liberar(temp);            // Libera a memória do escopo fechado
        free(temp);
    }
}


// ========================================== FUNÇÕES AUXILIARES ==========================================

// Converte enum de categoria para string (para impressão)
const char *enum_para_tipo(CategoriaSimbolo tipo) {
    switch (tipo) {
        case TIPO_STUART: return "Stuart";
        case TIPO_KEVIN:  return "Kevin";
        case TIPO_BOB:    return "Bob";
        case TIPO_WII:    return "Wii";
        case TIPO_WIIII:  return "Wiiii";
        case TIPO_MOODI:  return "Moodi";
        case TIPO_BLABLABLA: return "Blablabla";
        case TIPO_TROPA:  return "Tropa";
        case TIPO_GELATO: return "Gelato";
        case TIPO_FUNCAO: return "Funcao";
        case TIPO_ENUM:   return "Enum";
        case TIPO_CONSTANTE: return "Constante";
        case TIPO_TYPEDEF:   return "Typedef"; 
        default: return "Invalido";
    }
}

// Retorna o tamanho em bytes de um tipo
size_t tamanho_tipo(CategoriaSimbolo tipo) {
    switch (tipo) {
        case TIPO_STUART: return sizeof(int);
        case TIPO_KEVIN:  return sizeof(long int);
        case TIPO_BOB:    return sizeof(short int);
        case TIPO_WII:    return sizeof(float);
        case TIPO_WIIII:  return sizeof(double);
        case TIPO_MOODI:  return sizeof(char);
        
        case TIPO_BLABLABLA: return 0; // variável
        case TIPO_TROPA:  return 0; // tamanho variável - definido em inicializar_vetor
        case TIPO_GELATO: return 0; // estrutura - tamanho calculado dinamicamente
        case TIPO_FUNCAO: return 0; // função
        case TIPO_ENUM:   return 0; // enumeração
        case TIPO_TYPEDEF: return 0; // tipo_definido
        default: return 0;
    }
}

// Libera conteúdo (nome, valor, campos/params) de um símbolo, sem liberar o nó em si
void free_simbolo_contents(Simbolo *s) {
    if (!s) return;
    free(s->nome);

    // libera valor se existir
    if (s->categoria == TIPO_BLABLABLA ||
        s->categoria == TIPO_STUART ||
        s->categoria == TIPO_KEVIN ||
        s->categoria == TIPO_BOB ||
        s->categoria == TIPO_WII ||
        s->categoria == TIPO_WIIII ||
        s->categoria == TIPO_MOODI) {
        if (s->dados.valor != NULL) {
            free(s->dados.valor);
            s->dados.valor = NULL;
        }
    }

    // libera parametros de função se existirem
    if (s->categoria == TIPO_FUNCAO && s->dados.func.params != NULL) {
        Simbolo *p = s->dados.func.params;
        while (p != NULL) {
            Simbolo *prox = p->proximo;
            free_simbolo_contents(p);
            free(p);
            p = prox;
        }
        s->dados.func.params = NULL;
    }

    // libera tipo de retorno da função se existir
    if (s->categoria == TIPO_FUNCAO && s->dados.func.tipo_retorno != NULL) {
        free(s->dados.func.tipo_retorno);
        s->dados.func.tipo_retorno = NULL;
    }

    // libera campos de struct se existirem
    if (s->categoria == TIPO_GELATO && s->dados.campos != NULL) {
        Simbolo *c = s->dados.campos;
        while (c != NULL) {
            Simbolo *prox = c->proximo;
            free_simbolo_contents(c);
            free(c);
            c = prox;
        }
        s->dados.campos = NULL;
    }

    // libera valores de enumeração se existirem
    if (s->categoria == TIPO_ENUM && s->dados.enum_data.valores != NULL) {
        Simbolo *v = s->dados.enum_data.valores;
        while (v != NULL) {
            Simbolo *prox = v->proximo;
            free_simbolo_contents(v);
            free(v);
            v = prox;
        }
        s->dados.enum_data.valores = NULL;
    }

    // libera elementos do vetor se existirem
    if (s->categoria == TIPO_TROPA && s->dados.tropa.dados != NULL) {
        // Para BLABLABLA: liberar cada string individualmente
        if (s->dados.tropa.tipo_elemento == TIPO_BLABLABLA) {
            for (int i = 0; i < s->dados.tropa.tamanho; i++) {
                char **arr = (char **)s->dados.tropa.dados;
                if (arr[i] != NULL) free(arr[i]);
            }
        }
        free(s->dados.tropa.dados);
        s->dados.tropa.dados = NULL;
    }
}


// ========================================== FUNÇÕES DA TABELA HASH ==========================================

// Transforma o nome em um índice dentro de [0, TAM_HASH) usando algoritmo djb2
unsigned int tabela_hash(const char *nome) {
    unsigned int hash = 5381;
    int c;
    while ((c = (unsigned char)*nome++))
        hash = ((hash << 5) + hash) + c;  // hash * 33 + c
    return hash % TAM_HASH;
}

// Zera todos os ponteiros do vetor de entradas
void tabela_inicializar(TabelaHash *t) {
    for (int i = 0; i < TAM_HASH; i++)
        t->entradas[i] = NULL;
}


// Declara um novo símbolo na tabela (sem valor inicial)
int tabela_declarar(TabelaHash *t,
                    const char *nome,
                    CategoriaSimbolo tipo,
                    int linha) {
 
    // verifica se já foi declarado 
    if (tabela_buscar(t, nome) != NULL) { // busca apenas no escopo atual
        fprintf(stderr,
            "[ERRO linha %d] variavel '%s' ja foi declarada.\n",
            linha, nome);
        return -1;
    }
 
    Simbolo *novo = malloc(sizeof(Simbolo));
 
    novo->nome  = malloc(strlen(nome) + 1);
    strcpy(novo->nome, nome);
 
    novo->categoria = tipo;
    novo->linha = linha;
    novo->inicializado = 0;
    novo->constante = (tipo == TIPO_CONSTANTE) ? 1 : 0; // marca automaticamente se categoria for TIPO_CONSTANTE
    novo->dados.valor = NULL;
    novo->nulo = 0;

    if (novo->categoria == TIPO_FUNCAO) {
        novo->dados.func.n_params    = 0;
        novo->dados.func.params      = NULL;
        novo->dados.func.tipo_retorno = NULL;
        novo->inicializado = 1; // tipos compostos existem ao serem declarados

    } else if (novo->categoria == TIPO_GELATO) {
        novo->dados.campos = NULL;
        novo->inicializado = 1;

    } else if (novo->categoria == TIPO_TROPA) {
        novo->dados.tropa.tamanho = 0;
        novo->dados.tropa.tipo_elemento = TIPO_INVALIDO;
        novo->dados.tropa.dados = NULL;

    } else if (novo->categoria == TIPO_ENUM) {
        novo->dados.enum_data.n_valores = 0;
        novo->dados.enum_data.valores = NULL;
        novo->inicializado = 1;
    }
    
    unsigned int idx   = tabela_hash(nome);
    novo->proximo      = t->entradas[idx];
    t->entradas[idx]   = novo;
 
    return 0;
}

// Atribui um valor a um símbolo já declarado
int tabela_atribuir(TabelaHash *t,
                    const char *nome,
                    const void *valor) {
 
    Simbolo *s = tabela_buscar_hierarquica(t, nome); // busca hierárquica: sobe na pilha de tabelas
    
    if (s == NULL) {
        fprintf(stderr,
            "[ERRO] variavel '%s' nao foi declarada (falta o 'para tu').\n",
            nome);
        return -1;
    }
 
    if (s->constante) {
        fprintf(stderr,
            "[ERRO] variavel '%s' e constante; atribuicao proibida.\n",
            nome);
        return -3;
    }

    // Rejeita atribuição direta em vetores (use tabela_atribuir_elemento_vetor)
    if (s->categoria == TIPO_TROPA) {
        fprintf(stderr,
            "[ERRO] nao e possivel atribuir valor diretamente a um vetor '%s'. Use indexacao.\n",
            nome);
        return -4;
    }

    // Trata atribuição nula explícita (valor == NULL significa 'noo')
    if (valor == NULL) {
        // libera valor anterior se existia
        if (s->dados.valor != NULL) {
            free(s->dados.valor);
            s->dados.valor = NULL;
        }
        s->nulo = 1;
        s->inicializado = 1;
        return 0;
    }

    // libera valor anterior se já existia
    if (s->dados.valor != NULL) {
        free(s->dados.valor);
        s->dados.valor = NULL;
    }

    size_t tam = tamanho_tipo(s->categoria);
    if (tam == 0) {
        // Blablabla: copia a string inteira
        tam = strlen((const char *)valor) + 1;
        s->dados.valor = malloc(tam);
        strcpy((char *)s->dados.valor, (const char *)valor);
    } else {
        s->dados.valor = malloc(tam);
        memcpy(s->dados.valor, valor, tam);
    }

    s->nulo = 0;
    s->inicializado = 1;
    return 0;
}
 

// Busca um símbolo apenas na tabela atual (sem subir a hierarquia)
Simbolo *tabela_buscar(TabelaHash *t, const char *nome) {
    unsigned int idx = tabela_hash(nome);
    Simbolo *atual = t->entradas[idx];

    while (atual != NULL) {
        if (strcmp(atual->nome, nome) == 0)
            return atual;
        atual = atual->proximo;
    }
    return NULL;
}

// Busca um símbolo na tabela atual e sobe na cadeia de escopos pais
Simbolo *tabela_buscar_hierarquica(TabelaHash *t, const char *nome) {
    TabelaHash *it = t;
    
    while (it != NULL) {
        // Tenta achar na tabela do nível atual
        Simbolo *s = tabela_buscar(it, nome);
        if (s != NULL) {
            return s; // Encontrou
        }
        // Move para o escopo pai
        it = it->pai;
    }
    
    return NULL; // Percorreu tudo até a raiz e não encontrou
}

// Declara um novo tipo (typedef) na tabela
int tabela_declarar_typedef(TabelaHash      *t,
                            const char      *nome,
                            CategoriaSimbolo  tipo_alvo,
                            Simbolo         *simbolo_alvo,
                            int              linha) {
 
    if (tabela_buscar(t, nome) != NULL) {
        fprintf(stderr,
            "[ERRO linha %d] tipo '%s' ja foi definido.\n", linha, nome);
        return -1;
    }
 
    Simbolo *novo           = malloc(sizeof(Simbolo));
    novo->nome              = malloc(strlen(nome) + 1);
    strcpy(novo->nome, nome);
    novo->categoria         = TIPO_TYPEDEF;
    novo->linha             = linha;
    novo->inicializado      = 1;   // typedef não precisa de atribuição
    novo->constante         = 0;
    novo->nulo              = 0;
    novo->dados.td.tipo_alvo    = tipo_alvo;
    novo->dados.td.simbolo_alvo = simbolo_alvo;  // NULL se não for Gelato (struct)
 
    unsigned int idx  = tabela_hash(nome);
    novo->proximo     = t->entradas[idx];
    t->entradas[idx]  = novo;
    return 0;
}

// Resolve typedef encadeados até chegar num tipo primitivo
CategoriaSimbolo tabela_resolver_tipo(TabelaHash      *t,
                                      CategoriaSimbolo  cat,
                                      const char       *nome_tipo) {
    int guard = TAM_HASH;   // teto de iterações para evitar loop infinito
 
    while (cat == TIPO_TYPEDEF && nome_tipo != NULL && guard-- > 0) {
        Simbolo *tipo_definido = tabela_buscar_hierarquica(t, nome_tipo);
        if (tipo_definido == NULL || tipo_definido->categoria != TIPO_TYPEDEF)
            break;
        cat       = tipo_definido->dados.td.tipo_alvo;
        nome_tipo = NULL;   // no próximo ciclo só interessa se ainda for TYPEDEF
    }
    return cat;
}

// Se nome_tipo é um typedef de um Gelato, retorna o símbolo do struct original
Simbolo *tabela_resolver_gelato(TabelaHash *t, const char *nome_tipo) {
    Simbolo *tipo_definido = tabela_buscar_hierarquica(t, nome_tipo);
    if (tipo_definido == NULL || tipo_definido->categoria != TIPO_TYPEDEF)
        return NULL;

    if (tipo_definido->dados.td.tipo_alvo != TIPO_GELATO)
        return NULL;
        
    return tipo_definido->dados.td.simbolo_alvo;
}

// Imprime todos os símbolos da tabela com seus tipos e valores
void tabela_imprimir(TabelaHash *t) {
    printf("\n===== TABELA DE SIMBOLOS =====\n");
    printf("%-20s %-12s %s\n", "NOME", "TIPO", "VALOR");
    printf("--------------------------------------------\n");

    for (int i = 0; i < TAM_HASH; i++) {
        Simbolo *atual = t->entradas[i];
        while (atual != NULL) {
            printf("%-20s %-12s ", atual->nome, enum_para_tipo(atual->categoria));

            // imprime valor / estado de acordo com a categoria
            if (!atual->inicializado) {
                printf("(nao inicializado)");
            } else if (atual->nulo) {
                printf("(nulo)");
            } else {
                switch (atual->categoria) {
                    case TIPO_STUART:
                        printf("%d", *(int *)atual->dados.valor);
                        break;
                    case TIPO_KEVIN:
                        printf("%ld", *(long int *)atual->dados.valor);
                        break;
                    case TIPO_BOB:
                        printf("%d", *(short int *)atual->dados.valor);
                        break;
                    case TIPO_WII:
                        printf("%f", *(float *)atual->dados.valor);
                        break;
                    case TIPO_WIIII:
                        printf("%lf", *(double *)atual->dados.valor);
                        break;
                    case TIPO_MOODI:
                        printf("%d", *(char *)atual->dados.valor);
                        break;
                    case TIPO_BLABLABLA:
                        printf("\"%s\"", (char *)atual->dados.valor);
                        break;
                    case TIPO_TROPA:
                        printf("[tamanho: %d, tipo: %s]", atual->dados.tropa.tamanho, enum_para_tipo(atual->dados.tropa.tipo_elemento));
                        break;
                    case TIPO_GELATO: {
                        Simbolo *campo = atual->dados.campos;
                        if (campo == NULL) {
                            printf("{ (sem campos) }");
                        } else {
                            printf("{\n");
                            while (campo != NULL) {
                                printf("    %-20s %s\n", campo->nome, enum_para_tipo(campo->categoria));
                                campo = campo->proximo;
                            }
                            printf("%-20s %-12s }", "", "");
                        }
                        break;
                    }
                    case TIPO_FUNCAO: {
                        // Tipo de retorno
                        const char *ret = (atual->dados.func.tipo_retorno != NULL)
                            ? enum_para_tipo(*atual->dados.func.tipo_retorno)
                            : "?";
                        printf("-> %s (", ret);
                        // Parâmetros
                        Simbolo *p = atual->dados.func.params;
                        while (p != NULL) {
                            printf("%s: %s", p->nome, enum_para_tipo(p->categoria));
                            if (p->proximo != NULL) printf(", ");
                            p = p->proximo;
                        }
                        if (atual->dados.func.n_params == 0) printf("sem parametros");
                        printf(")");
                        break;
                    }
                    case TIPO_ENUM: {
                        Simbolo *v = atual->dados.enum_data.valores;
                        if (v == NULL) {
                            printf("{ (sem valores) }");
                        } else {
                            printf("{\n");
                            while (v != NULL) {
                                int idx = (v->dados.valor != NULL) ? *(int *)v->dados.valor : -1;
                                printf("    %-20s = %d\n", v->nome, idx);
                                v = v->proximo;
                            }
                            printf("%-20s %-12s }", "", "");
                        }
                        break;
                    }
                    case TIPO_TYPEDEF:
                        printf("[tipo_definido de %s]", enum_para_tipo(atual->dados.td.tipo_alvo));
                        break;
                    default:
                        printf("?");
                        break;
                }
            }

            printf("\n");
            atual = atual->proximo;
        }
    }
    printf("============================\n");
}

// Libera toda a memória alocada na tabela hash
void tabela_liberar(TabelaHash *t) {
    for (int i = 0; i < TAM_HASH; i++) {
        Simbolo *atual = t->entradas[i];
        while (atual != NULL) {
            Simbolo *prox = atual->proximo;
            free_simbolo_contents(atual);
            free(atual);
            atual = prox;
        }
        t->entradas[i] = NULL;
    }
}

// Adiciona um parâmetro a uma função já declarada
int tabela_adicionar_param(TabelaHash      *t,
                           const char      *nome_funcao,
                           const char      *nome_param,
                           CategoriaSimbolo tipo_param,
                           int              linha) {
    Simbolo *func = tabela_buscar_hierarquica(t, nome_funcao);
    if (func == NULL || func->categoria != TIPO_FUNCAO) return -1;

    Simbolo *param = malloc(sizeof(Simbolo));
    param->nome          = malloc(strlen(nome_param) + 1);
    strcpy(param->nome, nome_param);
    param->categoria     = tipo_param;
    param->linha         = linha;
    param->inicializado  = 1;
    param->constante     = 0;
    param->nulo          = 0;
    param->dados.valor   = NULL;
    param->proximo       = NULL;

    // Anexa no fim da lista para preservar a ordem dos parâmetros
    if (func->dados.func.params == NULL) {
        func->dados.func.params = param;
    } else {
        Simbolo *ultimo = func->dados.func.params;
        while (ultimo->proximo != NULL)
            ultimo = ultimo->proximo;
        ultimo->proximo = param;
    }

    func->dados.func.n_params++;
    return 0;
}


// ========================================== FUNÇÕES PARA VETORES (TIPO_TROPA) ==========================================

// Inicializa um vetor com tamanho e tipo de elemento
int tabela_inicializar_vetor(TabelaHash       *t,
                             const char       *nome_vetor,
                             int               tamanho,
                             CategoriaSimbolo  tipo_elemento,
                             int               linha) {
    if (tamanho <= 0) {
        fprintf(stderr,
            "[ERRO linha %d] tamanho do vetor '%s' deve ser positivo.\n",
            linha, nome_vetor);
        return -1;
    }

    Simbolo *vetor = tabela_buscar_hierarquica(t, nome_vetor);
    if (vetor == NULL) {
        fprintf(stderr,
            "[ERRO linha %d] vetor '%s' nao foi declarado.\n",
            linha, nome_vetor);
        return -1;
    }

    if (vetor->categoria != TIPO_TROPA) {
        fprintf(stderr,
            "[ERRO linha %d] '%s' nao e um vetor.\n",
            linha, nome_vetor);
        return -2;
    }

    if (vetor->inicializado) {
        fprintf(stderr,
            "[ERRO linha %d] vetor '%s' ja foi inicializado.\n",
            linha, nome_vetor);
        return -3;
    }

    // Calcula tamanho total baseado no tipo de elemento
    size_t tam_elemento = tamanho_tipo(tipo_elemento);
    if (tam_elemento == 0 && tipo_elemento != TIPO_BLABLABLA) {
        fprintf(stderr,
            "[ERRO linha %d] tipo de elemento '%s' nao pode ser armazenado em vetor.\n",
            linha, enum_para_tipo(tipo_elemento));
        return -4;
    }

    // Para strings (BLABLABLA), aloca array de ponteiros
    if (tipo_elemento == TIPO_BLABLABLA) {
        vetor->dados.tropa.dados = malloc(tamanho * sizeof(char *));
        for (int i = 0; i < tamanho; i++) {
            ((char **)vetor->dados.tropa.dados)[i] = NULL;
        }
    } else {
        // Para tipos primitivos, aloca array contíguo
        vetor->dados.tropa.dados = malloc(tamanho * tam_elemento);
        memset(vetor->dados.tropa.dados, 0, tamanho * tam_elemento);
    }

    vetor->dados.tropa.tamanho = tamanho;
    vetor->dados.tropa.tipo_elemento = tipo_elemento;
    vetor->inicializado = 1;
    vetor->nulo = 0;

    return 0;
}

// Atribui valor a um elemento específico do vetor
int tabela_atribuir_elemento_vetor(TabelaHash *t,
                                   const char *nome_vetor,
                                   int         indice,
                                   const void *valor,
                                   int         linha) {
    Simbolo *vetor = tabela_buscar_hierarquica(t, nome_vetor);

    if (vetor == NULL) {
        fprintf(stderr,
            "[ERRO linha %d] vetor '%s' nao foi declarado.\n",
            linha, nome_vetor);
        return -1;
    }

    if (vetor->categoria != TIPO_TROPA) {
        fprintf(stderr,
            "[ERRO linha %d] '%s' nao e um vetor.\n",
            linha, nome_vetor);
        return -2;
    }

    if (!vetor->inicializado) {
        fprintf(stderr,
            "[ERRO linha %d] vetor '%s' nao foi inicializado.\n",
            linha, nome_vetor);
        return -3;
    }

    if (indice < 0 || indice >= vetor->dados.tropa.tamanho) {
        fprintf(stderr,
            "[ERRO linha %d] indice %d fora dos limites do vetor '%s' (tamanho: %d).\n",
            linha, indice, nome_vetor, vetor->dados.tropa.tamanho);
        return -4;
    }

    if (valor == NULL) {
        fprintf(stderr,
            "[ERRO linha %d] nao e possivel atribuir 'noo' a um elemento de vetor.\n",
            linha);
        return -5;
    }

    size_t tam_elemento = tamanho_tipo(vetor->dados.tropa.tipo_elemento);

    // Para strings
    if (vetor->dados.tropa.tipo_elemento == TIPO_BLABLABLA) {
        char **arr = (char **)vetor->dados.tropa.dados;
        if (arr[indice] != NULL) {
            free(arr[indice]);
        }
        arr[indice] = malloc(strlen((const char *)valor) + 1);
        strcpy(arr[indice], (const char *)valor);
    } else {
        // Para tipos primitivos
        void *endereco = (char *)vetor->dados.tropa.dados + (indice * tam_elemento);
        memcpy(endereco, valor, tam_elemento);
    }

    return 0;
}

// Acessa o valor de um elemento específico do vetor
void *tabela_acessar_elemento_vetor(TabelaHash *t,
                                    const char *nome_vetor,
                                    int         indice,
                                    int         linha) {
    Simbolo *vetor = tabela_buscar_hierarquica(t, nome_vetor);

    if (vetor == NULL) {
        fprintf(stderr,
            "[ERRO linha %d] vetor '%s' nao foi declarado.\n",
            linha, nome_vetor);
        return NULL;
    }

    if (vetor->categoria != TIPO_TROPA) {
        fprintf(stderr,
            "[ERRO linha %d] '%s' nao e um vetor.\n",
            linha, nome_vetor);
        return NULL;
    }

    if (!vetor->inicializado) {
        fprintf(stderr,
            "[ERRO linha %d] vetor '%s' nao foi inicializado.\n",
            linha, nome_vetor);
        return NULL;
    }

    if (indice < 0 || indice >= vetor->dados.tropa.tamanho) {
        fprintf(stderr,
            "[ERRO linha %d] indice %d fora dos limites do vetor '%s' (tamanho: %d).\n",
            linha, indice, nome_vetor, vetor->dados.tropa.tamanho);
        return NULL;
    }

    size_t tam_elemento = tamanho_tipo(vetor->dados.tropa.tipo_elemento);

    // Para strings, retorna diretamente o ponteiro
    if (vetor->dados.tropa.tipo_elemento == TIPO_BLABLABLA) {
        return ((char **)vetor->dados.tropa.dados)[indice];
    }

    // Para tipos primitivos, calcula o endereço
    return (char *)vetor->dados.tropa.dados + (indice * tam_elemento);
}


// ========================================== FUNÇÕES PARA ENUMERAÇÕES (TIPO_ENUM) ==========================================

// Adiciona um valor a uma enumeração
int tabela_adicionar_valor_enum(TabelaHash       *t,
                                const char       *nome_enum,
                                const char       *nome_valor,
                                int               indice,
                                int               linha) {
    Simbolo *enum_sym = tabela_buscar_hierarquica(t, nome_enum);

    if (enum_sym == NULL) {
        fprintf(stderr,
            "[ERRO linha %d] enumeracao '%s' nao foi declarada.\n",
            linha, nome_enum);
        return -1;
    }

    if (enum_sym->categoria != TIPO_ENUM) {
        fprintf(stderr,
            "[ERRO linha %d] '%s' nao e uma enumeracao.\n",
            linha, nome_enum);
        return -2;
    }

    // Verifica se o valor já existe
    if (tabela_buscar_valor_enum(t, nome_enum, nome_valor) != NULL) {
        fprintf(stderr,
            "[ERRO linha %d] valor '%s' ja existe na enumeracao '%s'.\n",
            linha, nome_valor, nome_enum);
        return -3;
    }

    // Cria novo valor
    Simbolo *novo_valor = malloc(sizeof(Simbolo));
    novo_valor->nome = malloc(strlen(nome_valor) + 1);
    strcpy(novo_valor->nome, nome_valor);
    novo_valor->categoria = TIPO_STUART;  // Armazena índice como inteiro
    novo_valor->linha = linha;
    novo_valor->inicializado = 1;
    novo_valor->constante = 0;
    novo_valor->nulo = 0;
    novo_valor->proximo = NULL;

    // Armazena o índice como valor inteiro
    int *indice_ptr = malloc(sizeof(int));
    *indice_ptr = indice;
    novo_valor->dados.valor = indice_ptr;

    // Anexa na lista de valores
    if (enum_sym->dados.enum_data.valores == NULL) {
        enum_sym->dados.enum_data.valores = novo_valor;
    } else {
        Simbolo *ultimo = enum_sym->dados.enum_data.valores;
        while (ultimo->proximo != NULL)
            ultimo = ultimo->proximo;
        ultimo->proximo = novo_valor;
    }

    enum_sym->dados.enum_data.n_valores++;
    return 0;
}

// Busca um valor específico dentro de uma enumeração
Simbolo *tabela_buscar_valor_enum(TabelaHash *t,
                                  const char *nome_enum,
                                  const char *nome_valor) {
    Simbolo *enum_sym = tabela_buscar_hierarquica(t, nome_enum);

    if (enum_sym == NULL || enum_sym->categoria != TIPO_ENUM) {
        return NULL;
    }

    Simbolo *valor = enum_sym->dados.enum_data.valores;
    while (valor != NULL) {
        if (strcmp(valor->nome, nome_valor) == 0) {
            return valor;
        }
        valor = valor->proximo;
    }

    return NULL;
}

// Retorna o índice de um valor dentro de uma enumeração
int tabela_obter_indice_valor_enum(TabelaHash *t,
                                   const char *nome_enum,
                                   const char *nome_valor) {
    Simbolo *valor = tabela_buscar_valor_enum(t, nome_enum, nome_valor);

    if (valor == NULL) {
        return -1;  // Valor não encontrado
    }

    return *(int *)valor->dados.valor;
}


// ========================================== FUNÇÕES PARA STRUCTS (TIPO_GELATO) ==========================================

// Adiciona um campo a uma estrutura
int tabela_adicionar_campo_gelato(TabelaHash       *t,
                                  const char       *nome_struct,
                                  const char       *nome_campo,
                                  CategoriaSimbolo  tipo_campo,
                                  int               linha) {
    Simbolo *struct_sym = tabela_buscar_hierarquica(t, nome_struct);

    if (struct_sym == NULL) {
        fprintf(stderr,
            "[ERRO linha %d] estrutura '%s' nao foi declarada.\n",
            linha, nome_struct);
        return -1;
    }

    if (struct_sym->categoria != TIPO_GELATO) {
        fprintf(stderr,
            "[ERRO linha %d] '%s' nao e uma estrutura.\n",
            linha, nome_struct);
        return -2;
    }

    // Verifica se o campo já existe
    if (tabela_obter_campo_gelato(t, nome_struct, nome_campo) != NULL) {
        fprintf(stderr,
            "[ERRO linha %d] campo '%s' ja existe na estrutura '%s'.\n",
            linha, nome_campo, nome_struct);
        return -3;
    }

    // Cria novo campo
    Simbolo *novo_campo = malloc(sizeof(Simbolo));
    novo_campo->nome = malloc(strlen(nome_campo) + 1);
    strcpy(novo_campo->nome, nome_campo);
    novo_campo->categoria = tipo_campo;
    novo_campo->linha = linha;
    novo_campo->inicializado = 0;
    novo_campo->constante = 0;
    novo_campo->nulo = 0;
    novo_campo->dados.valor = NULL;
    novo_campo->proximo = NULL;

    // Inicializa subcampos se necessário
    if (tipo_campo == TIPO_FUNCAO) {
        novo_campo->dados.func.n_params = 0;
        novo_campo->dados.func.params = NULL;
        novo_campo->dados.func.tipo_retorno = NULL;
    } else if (tipo_campo == TIPO_TROPA) {
        novo_campo->dados.tropa.tamanho = 0;
        novo_campo->dados.tropa.tipo_elemento = TIPO_INVALIDO;
    }

    // Anexa na lista de campos
    if (struct_sym->dados.campos == NULL) {
        struct_sym->dados.campos = novo_campo;
    } else {
        Simbolo *ultimo = struct_sym->dados.campos;
        while (ultimo->proximo != NULL)
            ultimo = ultimo->proximo;
        ultimo->proximo = novo_campo;
    }

    return 0;
}

// Obtém um campo específico de uma estrutura
Simbolo *tabela_obter_campo_gelato(TabelaHash *t,
                                   const char *nome_struct,
                                   const char *nome_campo) {
    Simbolo *struct_sym = tabela_buscar_hierarquica(t, nome_struct);

    if (struct_sym == NULL || struct_sym->categoria != TIPO_GELATO) {
        return NULL;
    }

    Simbolo *campo = struct_sym->dados.campos;
    while (campo != NULL) {
        if (strcmp(campo->nome, nome_campo) == 0) {
            return campo;
        }
        campo = campo->proximo;
    }

    return NULL;
}


// ========================================== FUNÇÕES PARA FUNÇÕES (TIPO_FUNCAO) ==========================================

// Define o tipo de retorno de uma função
int tabela_definir_tipo_retorno(TabelaHash       *t,
                                const char       *nome_funcao,
                                CategoriaSimbolo  tipo_retorno,
                                int               linha) {
    Simbolo *func = tabela_buscar_hierarquica(t, nome_funcao);

    if (func == NULL) {
        fprintf(stderr,
            "[ERRO linha %d] funcao '%s' nao foi declarada.\n",
            linha, nome_funcao);
        return -1;
    }

    if (func->categoria != TIPO_FUNCAO) {
        fprintf(stderr,
            "[ERRO linha %d] '%s' nao e uma funcao.\n",
            linha, nome_funcao);
        return -2;
    }

    if (func->dados.func.tipo_retorno != NULL) {
        fprintf(stderr,
            "[ERRO linha %d] tipo de retorno da funcao '%s' ja foi definido.\n",
            linha, nome_funcao);
        return -3;
    }

    // Aloca espaço para o tipo de retorno
    func->dados.func.tipo_retorno = malloc(sizeof(CategoriaSimbolo));
    *func->dados.func.tipo_retorno = tipo_retorno;

    return 0;
}

// Obtém o tipo de retorno de uma função
CategoriaSimbolo tabela_obter_tipo_retorno(TabelaHash *t,
                                           const char *nome_funcao) {
    Simbolo *func = tabela_buscar_hierarquica(t, nome_funcao);

    if (func == NULL || func->categoria != TIPO_FUNCAO) {
        return TIPO_INVALIDO;
    }

    if (func->dados.func.tipo_retorno == NULL) {
        return TIPO_INVALIDO;  // Função ainda não tem tipo de retorno definido
    }

    return *func->dados.func.tipo_retorno;
}