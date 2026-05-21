# Makefile - Compilador Minionese (Windows + WSL)

CC = gcc
CFLAGS = -Wall -Wextra -g3
TARGET = output/main.exe
SOURCES = main.c tabela.c
OBJECTS = main.o tabela.o
HEADERS = tabela.h tipo.h tokens.h

# Detectar ambiente
ifeq ($(OS),Windows_NT)
    RM = del /Q
    MKDIR = if not exist output mkdir output
    RMDIR = rmdir /S /Q
    EXE = $(TARGET)
else
    RM = rm -f
    MKDIR = mkdir -p output
    RMDIR = rm -rf
    EXE = ./$(TARGET)
endif

# Targets padrão
all: $(TARGET)

# Criar diretório output
output:
	$(MKDIR)

# Link do executável
$(TARGET): $(OBJECTS) output
	$(CC) $(CFLAGS) $(OBJECTS) -o $@

# Compilar main.o
main.o: main.c $(HEADERS)
	$(CC) $(CFLAGS) -c main.c

# Compilar tabela.o
tabela.o: tabela.c $(HEADERS)
	$(CC) $(CFLAGS) -c tabela.c

# Rodar o programa
run: $(TARGET)
	@echo ""
	@echo "Executando $(TARGET)..."
	@echo ""
	$(EXE)

# Limpar arquivos compilados
clean:
	$(RM) $(OBJECTS)

# Limpar tudo
distclean: clean
	$(RMDIR) output

# Recompilar tudo
rebuild: clean all

# Ajuda
help:
	@echo ""
	@echo "Compilador Minionese - Targets disponiveis:"
	@echo "  make         - Compila o programa"
	@echo "  make run     - Compila e executa"
	@echo "  make clean   - Remove arquivos .o"
	@echo "  make distclean - Remove tudo"
	@echo "  make rebuild - Limpa e compila"
	@echo "  make help    - Mostra esta mensagem"
	@echo ""

.PHONY: all run clean distclean rebuild help output