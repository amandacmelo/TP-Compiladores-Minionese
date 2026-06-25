/*
 * main.c — Ponto de entrada do compilador Minionese (IC → ASM MOS6502)
 *
 * Uso:
 *    gcc main.c asm6502.c -o compilador.exe; .\compilador.exe .\programa.ic .\saida.asm; Get-Content .\saida.asm
 *   ./compilador entrada.ic              (saída no terminal)
 *   ./compilador entrada.ic saida.asm    (saída em arquivo)
 */

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "asm6502.h"

#define MAX_INSTRS 2048

int main(int argc, char *argv[]) {

    /* ── Argumentos ──────────────────────────────────────────────────── */
    if (argc < 2) {
        fprintf(stderr,
            "Uso: %s <entrada.ic> [saida.asm]\n"
            "\n"
            "  entrada.ic  — arquivo de código intermediário\n"
            "  saida.asm   — arquivo de saída (opcional; padrão: stdout)\n",
            argv[0]);
        return 1;
    }

    const char *caminho_entrada = argv[1];
    const char *caminho_saida   = argc >= 3 ? argv[2] : NULL;

    /* ── Arquivo de saída ────────────────────────────────────────────── */
    FILE *saida = stdout;
    if (caminho_saida) {
        saida = fopen(caminho_saida, "w");
        if (!saida) {
            fprintf(stderr, "[ERRO] Não foi possível criar '%s'\n", caminho_saida);
            return 1;
        }
    }

    /* ── Leitura do arquivo .ic ──────────────────────────────────────── */
    InstrIC *instrs = malloc(MAX_INSTRS * sizeof(InstrIC));
    if (!instrs) {
        fprintf(stderr, "[ERRO] Memória insuficiente\n");
        if (caminho_saida) fclose(saida);
        return 1;
    }

    int n = asm_ler_ic(caminho_entrada, instrs, MAX_INSTRS);
    if (n < 0) {
        free(instrs);
        if (caminho_saida) fclose(saida);
        return 1;
    }

    fprintf(stderr, "[INFO] %d instruções lidas de '%s'\n", n, caminho_entrada);

    /* ── Tradução ────────────────────────────────────────────────────── */
    ContextoASM ctx;
    asm_init(&ctx);
    asm_traduzir(&ctx, instrs, n, saida);

    /* ── Finalização ─────────────────────────────────────────────────── */
    free(instrs);
    if (caminho_saida) {
        fclose(saida);
        fprintf(stderr, "[INFO] Assembly salvo em '%s'\n", caminho_saida);
    }

    return 0;
}
