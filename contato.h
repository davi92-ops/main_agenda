#ifndef CONTATO_H
#define CONTATO_H
#define CAPACIDADE_INICIAL 10
typedef struct {
	int codigo;
	char nome[61];
	char telefone[20];
	char email[61];
	int dia;
	int mes;
} Contato;

// Prtototipo das funcoes (para Luis)

void cadastrar(Contato **lista, int *n, int *capacidade);
void listar(const Contato *lista, int n);
void buscar(const Contato *lista, int n);

// Prototipo das funcoes (para Leandro)

void alterar(Contato *lista, int n);
void excluir(Contato *lista, int *n);
void aniversariantes (const Contato *lista, int n);

#endif 
