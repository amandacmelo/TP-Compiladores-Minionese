# Makefile — Compilador Minionese
#
# Dependências:
#   sudo apt install flex bison   (Debian/Ubuntu/WSL)
#   brew install flex bison       (macOS)

CC      = gcc
CFLAGS  = -Wall -Wextra -g3
TARGET  = output/minionese

LEX_SRC  = LexMinionese.l
YACC_SRC = parser_minionese.y
LEX_OUT  = lex.yy.c
YACC_OUT = parser_minionese.tab.c
YACC_HDR = parser_minionese.tab.h

SOURCES = tabela.c cores.c $(YACC_OUT) $(LEX_OUT)
HEADERS = tabela.h tipo.h tokens.h cores.h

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
	bison -d -v $(YACC_SRC)

# 2. Gera lex.yy.c a partir do .l  (depende do .tab.h gerado pelo bison)
$(LEX_OUT): $(LEX_SRC) $(YACC_HDR) $(HEADERS)
	flex $(LEX_SRC)

# 3. Compila tudo junto  (o main() agora está em parser_minionese.y, não em main.c)
$(TARGET): $(SOURCES) $(HEADERS) | output
	$(CC) $(CFLAGS) $(SOURCES) -o $@ -lfl

# make run ARG=programa.min
run: all
	@echo ""
	./$(TARGET) $(ARG)

clean:
	$(RM) $(LEX_OUT)
	$(RM) $(YACC_OUT) $(YACC_HDR)
	$(RM) parser_minionese.output
	$(RM) $(TARGET)

distclean: clean
	$(RMDIR) output

rebuild: clean all

help:
	@echo "Targets:  all | run ARG=arquivo.min | clean | distclean | rebuild"
	@echo ""
	@echo "Mudanca em relacao ao Makefile anterior:"
	@echo "  - Adicionado passo Bison: $(YACC_SRC) -> $(YACC_OUT) + $(YACC_HDR)"
	@echo "  - main() agora vive em $(YACC_SRC), main.c foi removido das SOURCES"
	@echo "  - Ordem obrigatoria: bison primeiro, flex depois (lex precisa do .tab.h)"