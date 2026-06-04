# Code Analysis: main.c vs tabela.c

## 1. FUNCTIONS IN main.c

### Core Processing Functions:

| Function | Location | Purpose |
|----------|----------|---------|
| `preencher_demo()` | main.c [line 26-87] | **Static (local)** - Fills symbol table with demo data for all language types (primitives, constants, vectors, structs, enums, functions, typedefs) |
| `processar_tokens()` | main.c [line 96-365] | **Main processor** - Processes token stream and handles all language constructs (vector/struct/enum/typedef declarations and assignments) |
| `main()` | main.c [line 373-407] | **Entry point** - Initializes global scope, tokenizes input file, processes tokens, prints table, and cleans up |

---

## 2. FUNCTIONS IN tabela.c

### Scope Management:
| Function | Location | Purpose |
|----------|----------|---------|
| `iniciar_escopo_global()` | tabela.c [line 20-24] | Creates global scope (root of scope stack) |
| `criar_novo_escopo()` | tabela.c [line 27-32] | Creates new scope when encountering `:(`  |
| `finalizar_escopo()` | tabela.c [line 35-41] | Closes scope when encountering `:)` |

### Utility Functions:
| Function | Location | Purpose |
|----------|----------|---------|
| `enum_para_tipo()` | tabela.c [line 47-63] | **Conversion** - Converts CategoriaSimbolo enum to string representation for display |
| `tamanho_tipo()` | tabela.c [line 66-82] | Returns byte size of each Minionese type |
| `free_simbolo_contents()` | tabela.c [line 85-149] | Recursively frees symbol content (name, value, params, fields, etc.) |

### Hash Table Functions:
| Function | Location | Purpose |
|----------|----------|---------|
| `tabela_hash()` | tabela.c [line 154-160] | DJB2 hash algorithm for computing table index |
| `tabela_inicializar()` | tabela.c [line 163-167] | Zeros all hash table entry pointers |
| `tabela_declarar()` | tabela.c [line 171-215] | Declares new symbol without initial value |
| `tabela_atribuir()` | tabela.c [line 218-276] | Assigns value to already-declared symbol |
| `tabela_buscar()` | tabela.c [line 280-292] | Searches for symbol in current scope only |
| `tabela_buscar_hierarquica()` | tabela.c [line 295-309] | Searches for symbol with scope hierarchy climbing |
| `tabela_liberar()` | tabela.c [line 448-460] | Frees all allocated memory in hash table |

### Typedef Functions:
| Function | Location | Purpose |
|----------|----------|---------|
| `tabela_declarar_typedef()` | tabela.c [line 465-491] | Declares new typedef (type alias) |
| `tabela_resolver_tipo()` | tabela.c [line 494-507] | Resolves chained typedefs to primitive type |
| `tabela_resolver_gelato()` | tabela.c [line 510-521] | Resolves typedef to struct (gelato) symbol |

### Vector Functions (TIPO_TROPA):
| Function | Location | Purpose |
|----------|----------|---------|
| `tabela_inicializar_vetor()` | tabela.c [line 526-586] | Initializes vector with size and element type |
| `tabela_atribuir_elemento_vetor()` | tabela.c [line 589-652] | Assigns value to specific vector element |
| `tabela_acessar_elemento_vetor()` | tabela.c [line 655-698] | Accesses value of specific vector element |

### Enumeration Functions (TIPO_ENUM):
| Function | Location | Purpose |
|----------|----------|---------|
| `tabela_adicionar_valor_enum()` | tabela.c [line 703-762] | Adds value to enumeration |
| `tabela_buscar_valor_enum()` | tabela.c [line 765-782] | Searches for specific value within enumeration |
| `tabela_obter_indice_valor_enum()` | tabela.c [line 785-795] | Returns index of value within enumeration |

### Struct Functions (TIPO_GELATO):
| Function | Location | Purpose |
|----------|----------|---------|
| `tabela_adicionar_campo_gelato()` | tabela.c [line 800-852] | Adds field to structure |
| `tabela_obter_campo_gelato()` | tabela.c [line 855-872] | Gets specific field from structure |

### Function Functions (TIPO_FUNCAO):
| Function | Location | Purpose |
|----------|----------|---------|
| `tabela_definir_tipo_retorno()` | tabela.c [line 877-907] | Sets return type of function |
| `tabela_obter_tipo_retorno()` | tabela.c [line 910-925] | Gets return type of function |
| `tabela_adicionar_param()` | tabela.c [line 929-956] | Adds parameter to function |

### Print Function:
| Function | Location | Purpose |
|----------|----------|---------|
| `tabela_imprimir()` | tabela.c [line 312-445] | Prints entire symbol table with formatted output (uses ANSI colors) |

---

## 3. HELPER FUNCTIONS (NOT IN C FILES - HEADER ONLY)

| Function | Location | Purpose |
|----------|----------|---------|
| `palavra_para_tipo()` | tokens.h [line 36-45] | **Inline** - Converts language keyword (lexeme) to CategoriaSimbolo type |
| `enum_para_tipo()` | **Declared in** tabela.h [line 179], **Defined in** tabela.c [line 47] | Converts CategoriaSimbolo enum to string for display |

---

## 4. DUPLICATION & OVERLAPPING LOGIC

### ✅ **No Direct Duplication Found**

The code is already well-organized:
- **tabela.c**: Contains generic symbol table operations (declaration, assignment, lookup, printing)
- **main.c**: Contains language-specific token processing logic

### ⚠️ **Minor Pattern Observation (Not Duplication)**

Both files use similar type conversion patterns:
- `main.c` [lines 117, 197, 318, 351]: Uses `palavra_para_tipo()` to convert token lexemes to types
- `tabela.c` [line 47-63]: Uses `enum_para_tipo()` to convert types to strings

This is **appropriate separation**: conversion utilities live in their respective modules where they're most needed.

---

## 5. CANDIDATE FUNCTIONS FOR POTENTIAL MOVES

### From main.c → tabela.c (Currently NOT a candidate):

**None recommended.** All functions in main.c are domain-specific to language token processing:

1. ❌ `preencher_demo()` - Test/demo data setup (language-specific)
2. ❌ `processar_tokens()` - Language parser (token processing - not a generic table operation)
3. ❌ `main()` - Application entry point

These are appropriately kept in main.c because they represent **higher-level application logic** rather than **symbol table operations**.

---

## 6. SUMMARY TABLE - ALL FUNCTIONS

| **File** | **Function** | **Type** | **Scope** | **Lines** |
|----------|------------|---------|-----------|-----------|
| main.c | `preencher_demo` | Void, no params | Static | 26-87 |
| main.c | `processar_tokens` | Void, Token*, int | Global | 96-365 |
| main.c | `main` | Int, argc/argv | Global | 373-407 |
| tabela.c | `iniciar_escopo_global` | Void | Global | 20-24 |
| tabela.c | `criar_novo_escopo` | Void | Global | 27-32 |
| tabela.c | `finalizar_escopo` | Void | Global | 35-41 |
| tabela.c | `enum_para_tipo` | const char* | Global | 47-63 |
| tabela.c | `tamanho_tipo` | size_t | Global | 66-82 |
| tabela.c | `free_simbolo_contents` | Void | Global | 85-149 |
| tabela.c | `tabela_hash` | unsigned int | Global | 154-160 |
| tabela.c | `tabela_inicializar` | Void | Global | 163-167 |
| tabela.c | `tabela_declarar` | Int | Global | 171-215 |
| tabela.c | `tabela_atribuir` | Int | Global | 218-276 |
| tabela.c | `tabela_buscar` | Simbolo* | Global | 280-292 |
| tabela.c | `tabela_buscar_hierarquica` | Simbolo* | Global | 295-309 |
| tabela.c | `tabela_imprimir` | Void | Global | 312-445 |
| tabela.c | `tabela_liberar` | Void | Global | 448-460 |
| tabela.c | `tabela_declarar_typedef` | Int | Global | 465-491 |
| tabela.c | `tabela_resolver_tipo` | CategoriaSimbolo | Global | 494-507 |
| tabela.c | `tabela_resolver_gelato` | Simbolo* | Global | 510-521 |
| tabela.c | `tabela_inicializar_vetor` | Int | Global | 526-586 |
| tabela.c | `tabela_atribuir_elemento_vetor` | Int | Global | 589-652 |
| tabela.c | `tabela_acessar_elemento_vetor` | void* | Global | 655-698 |
| tabela.c | `tabela_adicionar_valor_enum` | Int | Global | 703-762 |
| tabela.c | `tabela_buscar_valor_enum` | Simbolo* | Global | 765-782 |
| tabela.c | `tabela_obter_indice_valor_enum` | Int | Global | 785-795 |
| tabela.c | `tabela_adicionar_campo_gelato` | Int | Global | 800-852 |
| tabela.c | `tabela_obter_campo_gelato` | Simbolo* | Global | 855-872 |
| tabela.c | `tabela_definir_tipo_retorno` | Int | Global | 877-907 |
| tabela.c | `tabela_obter_tipo_retorno` | CategoriaSimbolo | Global | 910-925 |
| tabela.c | `tabela_adicionar_param` | Int | Global | 929-956 |
| tokens.h | `palavra_para_tipo` | CategoriaSimbolo | Inline | 36-45 |

---

## 7. ARCHITECTURE ASSESSMENT

✅ **Well-Organized Architecture:**
- **tabela.c/tabela.h**: Pure symbol table library - no language-specific logic
- **main.c**: Language processor using tabela.c as a library
- **tokens.h**: Token definitions and utilities
- **tipo.h**: Type definitions used by both

**Recommendation**: Keep current structure. The separation of concerns is clean and maintainable.
