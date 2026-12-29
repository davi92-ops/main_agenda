CC = gcc
CFLAGS = -std=c11 -Wall -Wextra -Iinclude
TARGET = agenda

SRCS = src/main.c src/contato.c src/arquivo.c src/entrada.c
OBJS = build/main.o build/contato.o build/arquivo.o build/entrada.o
all: $(TARGET)

build: 
	mkdir -p build #pra criar o build, pq como ele ta dentro do .gitignore o git nao recebe ele, entao tem que criar antes de compilar

build/%.o: src/%.c | build   #CRIANDO OS ARQ OBJETOS 
	$(CC) $(CFLAGS) -c $< -o $@

$(TARGET): $(OBJS)	#CRIANDO O EXECUTAVEL "agenda"
	@echo "Ta compilando o programa =D"
	$(CC) $(CFLAGS) -o $(TARGET) $(OBJS)

run: $(TARGET)
	./$(TARGET)
clean: 
	rm -rf build $(TARGET)

.PHONY: all run clean


