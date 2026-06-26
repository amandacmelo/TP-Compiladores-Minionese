# Makefile — Compilador Minionese
#
# Dependências:
#   sudo apt install flex bison   (Debian/Ubuntu/WSL)
#   brew install flex bison       (macOS)

CC      = gcc
CFLAGS  = -Wall -Wextra -g3
TARGET  = output/minionese

# --- Diretórios ---
DIR_LEX  = AnaliseLexica
DIR_SIN  = AnaliseSintatica
DIR_COR  = AnaliseSintatica/Formatacao
DIR_TAB  = TabelaDeSimbolos
DIR_CODE = CodTresEnd
DIR_ASM  = Assembly6502

LEX_SRC  = $(DIR_LEX)/LexMinionese.l
YACC_SRC = $(DIR_SIN)/parser_minionese.y
LEX_OUT  = $(DIR_LEX)/lex.yy.c
YACC_OUT = $(DIR_SIN)/parser_minionese.tab.c
YACC_HDR = $(DIR_SIN)/parser_minionese.tab.h

SOURCES = $(DIR_TAB)/tabela.c $(DIR_COR)/formatacao.c $(DIR_CODE)/codegen.c $(DIR_ASM)/asm6502.c $(YACC_OUT) $(LEX_OUT)
HEADERS = $(DIR_TAB)/tabela.h $(DIR_TAB)/tipo.h $(DIR_TAB)/tokens.h $(DIR_COR)/formatacao.h $(DIR_CODE)/codegen.h $(DIR_ASM)/asm6502.h

ifeq ($(OS),Windows_NT)
    RM    = del /Q
    MKDIR = if not exist output mkdir output
    RMDIR = rmdir /S /Q
else
    RM    = rm -f
    MKDIR = mkdir -p output
    RMDIR = rm -rf
endif

.PHONY: all run clean distclean rebuild help

all: output $(TARGET)

output:
	$(MKDIR)

# 1. Gera parser_minionese.tab.c + parser_minionese.tab.h a partir do .y
$(YACC_OUT) $(YACC_HDR): $(YACC_SRC)
	bison -d -v -o $(YACC_OUT) $(YACC_SRC)

# 2. Gera lex.yy.c a partir do .l  (depende do .tab.h gerado pelo bison)
$(LEX_OUT): $(LEX_SRC) $(YACC_HDR) $(HEADERS)
	flex -o $(LEX_OUT) $(LEX_SRC)

# 3. Compila tudo junto
$(TARGET): $(SOURCES) $(HEADERS) | output
	$(CC) $(CFLAGS) -I. -I$(DIR_SIN) -I$(DIR_TAB) -I$(DIR_COR) -I$(DIR_CODE) -I$(DIR_ASM) $(SOURCES) -o $@ -lfl

# make run ARG=programa.gru
run: all
	@echo ""
	./$(TARGET) $(ARG)

clean:
	$(RM) $(LEX_OUT)
	$(RM) $(YACC_OUT) $(YACC_HDR)
	$(RM) $(DIR_SIN)/parser_minionese.output
	$(RM) $(TARGET)

distclean: clean
	$(RMDIR) output

rebuild: clean all

help:
	@echo "Targets:  all | run ARG=arquivo.gru | clean | distclean | rebuild"
	@echo ""
	@echo "Estrutura de pastas:"
	@echo "  $(DIR_LEX)/   -> lexer (.l, lex.yy.c)"
	@echo "  $(DIR_SIN)/   -> parser (.y, .tab.c, .tab.h)"
	@echo "  $(DIR_COR)/   -> utilitarios de cores"
	@echo "  $(DIR_TAB)/   -> tabela de simbolos, tipos, tokens"
	@echo "  $(DIR_CODE)/  -> geracao de codigo intermediario"
	@echo "  $(DIR_ASM)/   -> geracao de codigo assembly 6502"
	@echo "  output/        -> binario gerado"