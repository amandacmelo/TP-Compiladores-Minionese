# Compilador Minionese 🍌

Compilador escrito em C, com Flex e Bison, para a **Minionese**, uma linguagem de programação inspirada nos Minions. Ele lê um programa `.gru`, verifica se está correto, otimiza o código e gera **assembly para o processador MOS 6502**.

```text
missao :)
    para tu stuart soma muack 0,

    kampai i em 0 & 5 & 1 :)
        soma muack soma mas i,
    :(
:(
```

*Soma os números de 0 a 4. `stuart` é um inteiro, `muack` é a atribuição e `kampai` é o for.*

## Etapas do compilador

| Etapa | O que faz |
|---|---|
| **Análise léxica** | Reconhece as palavras, os números e os símbolos da linguagem, com Flex |
| **Análise sintática** | Verifica a estrutura do programa, com Bison |
| **Análise semântica** | Verifica tipos, escopos, funções, vetores, structs e enums |
| **Código intermediário** | Traduz o programa para código de três endereços |
| **Otimização** | Simplifica o código intermediário |
| **Geração de código** | Produz o assembly 6502 |

## Destaques

**Tabela de símbolos**
Usa tabela hash com escopos encadeados. Guarda variáveis, constantes, vetores, structs, enums, funções e typedefs.

**Mensagens de erro**
Mostra todos os erros encontrados, com tipo e linha, em vez de parar no primeiro:

```text
Erro 1 [Semantico] → linha 16: variável 'z' usada sem declaração
Erro 2 [Semantico] → linha 21: variável 'y' já declarada neste escopo
Erro 3 [Semantico] → linha 26: variável 'k': tipo incompatível — declarada como 'Stuart', mas inicializada com 'Wii'
```

Também avisa sobre variáveis nunca usadas e laços que não terminam.

**Otimizações**
- Cálculo antecipado e propagação de constantes
- Eliminação de subexpressões repetidas
- Remoção de cópias inúteis e de código morto
- Troca de multiplicação por potência de 2 por deslocamento de bits
- Remoção de leituras de memória desnecessárias no assembly

**Extensão para o VS Code**
Colore a sintaxe dos arquivos `.gru`, mostra a documentação ao passar o mouse e inclui o Minion Theme.

## A linguagem

| Minionese | Significado |
|---|---|
| `missao` | Programa principal |
| `para tu` | Declaração de variável |
| `muack` | Atribuição |
| `:)` e `:(` | Início e fim de bloco |
| `,` | Fim de comando |
| `stuart`, `kevin`, `bob` | Inteiros: int, long e short |
| `wii`, `wiiii` | Decimais: float e double |
| `moodi` | Booleano, com `bananana` (verdadeiro) e `bananonina` (falso) |
| `blablabla` | Texto |
| `potato?`, `papaya?`, `bapple` | if, else if e else |
| `pwede na`, `kampai`, `whaaat` | while, for e foreach |
| `stopa` | break |
| `plano`, `TOMA`, `!VAMOS!` | Função, retorno e chamada |
| `tropa`, `gelato`, `HanaDulSae` | Vetor, struct e enum |
| `underwear`, `madama` | Constante e typedef |
| `mas`, `minus`, `moltiplicare`, `paghahati`, `resto`, `potensering` | `+`, `-`, `*`, `/`, `%` e potência |
| `vector`, `agnes`, `margo`, `edith`, `el macho`, `fluffy` | `>`, `<`, `==`, `!=`, `>=` e `<=` |
| `et`, `silas`, `tatata` | e, ou e não |
| `plano secreto \| texto \|` | Comentário |

## Exemplo de saída

Para a linha `soma muack soma mas i,` do primeiro exemplo:

**Código de três endereços**

```text
t2 = soma + i
soma = t2
```

**Assembly 6502**

```asm
LDA $10     ; soma
CLC
ADC $11     ; i
STA $41     ; t2
STA $10     ; soma
```

## Como rodar

Precisa de `gcc`, `make`, `flex` e `bison`.

```bash
# Ubuntu, Debian ou WSL
sudo apt install gcc make flex bison

# compila o compilador
make rebuild

# executa um programa e mostra o assembly no terminal
make run ARG=ArquivosTeste/programaSimples.gru

# salva o assembly em um arquivo
./output/minionese ArquivosTeste/programaSimples.gru saida.asm
```

A pasta `ArquivosTeste` tem exemplos de cada recurso. Os que terminam em `_erro` mostram a detecção de erros.

### Extensão do VS Code

1. Abra a paleta de comandos com `Ctrl+Shift+P`.
2. Escolha **Extensions: Install from VSIX...**.
3. Selecione o arquivo `ExtMinioneseVSCODE.vsix`.

## Estrutura

```text
AnaliseLexica/       regras do Flex
AnaliseSintatica/    gramática do Bison, análise semântica e formatação da saída
TabelaDeSimbolos/    tabela hash, escopos e tipos
CodTresEnd/          código de três endereços e otimizações
Assembly6502/        geração do assembly
ArquivosTeste/       programas de exemplo
```

## Limitações

- O assembly trabalha com inteiros de 8 bits.
- Divisão, resto e potência só funcionam no assembly quando os valores são constantes, calculados durante a compilação.
- A linguagem ainda não tem entrada e saída de dados.
- `stopa` ainda não funciona dentro de `whaaat`.

## Equipe

- Amanda Caroline Melo Assunção
- Caio Menezes Oliveira
- Dalmo Rainer
- Edgar Alves
- Guilherme Pianetti
- Letícia Cristina Almeida da Silva
- Melissa Alanis Santos Oliveira

**Principais contribuições de Amanda:** análise de tipos em chamadas de função e vetores, suporte a recursão, otimização de subexpressões repetidas, exibição do código numerado e colorido e programas de teste.

Trabalho prático da disciplina de Compiladores, UFV - Campus Florestal (2026).
