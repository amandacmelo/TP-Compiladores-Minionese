# Makefile — Compilador Minionese
#
# Dependências:
#   sudo apt install flex   (Debian/Ubuntu/WSL)
#   brew install flex       (macOS)

CC      = gcc
CFLAGS  = -Wall -Wextra -g3
TARGET  = output/minionese

LEX_SRC = LexMinionese.l
LEX_OUT = lex.yy.c
SOURCES = main.c tabela.c $(LEX_OUT)
HEADERS = tabela.h tipo.h tokens.h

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

# Gera lex.yy.c a partir do .l
$(LEX_OUT): $(LEX_SRC) $(HEADERS)
	flex $(LEX_SRC)

# Compila tudo junto
$(TARGET): $(SOURCES) $(HEADERS) | output
	$(CC) $(CFLAGS) $(SOURCES) -o $@ -lfl

# make run ARG=programa.min
run: all
	@echo ""
	./$(TARGET) $(ARG)

clean:
	$(RM) $(LEX_OUT)
	$(RM) $(TARGET)

distclean: clean
	$(RMDIR) output

rebuild: clean all

help:
	@echo "Targets:  all | run ARG=arquivo.min | clean | distclean | rebuild"