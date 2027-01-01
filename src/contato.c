#include "contato.h"
#include "entrada.h"

#include <limits.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>


static void imprimir_contato(const Contato *c) {
    printf("\nCodigo: %d\n", c->codigo);
    printf("Nome: %s\n", c->nome);
    printf("Telefone: %s\n", c->telefone);
    printf("E-mail: %s\n", c->email);
    printf("Aniversario: %02d/%02d\n", c->dia, c->mes);
}

static int gerar_codigo(const Contato *lista, int qtd) {
    if (lista == NULL || qtd <= 0) {
        return 1;
    }

    int maior = 0;
    for (int i = 0; i < qtd; i++) {
        if (lista[i].codigo > maior) {
            maior = lista[i].codigo;
        }
    }
    return maior + 1;
}

static int garantir_espaco(Contato **lista, int qtd, int *capacidade) {
    if (*lista != NULL && qtd < *capacidade) {
        return 1;
    }

    int nova_cap = (*capacidade > 0) ? (*capacidade * 2) : CAPACIDADE_INICIAL;
    if (nova_cap <= qtd) {
        nova_cap = qtd + CAPACIDADE_INICIAL;
    }

    Contato *tmp = realloc(*lista, (size_t)nova_cap * sizeof(Contato));
    if (tmp == NULL) {
        printf("Erro: falta de memoria.\n");
        return 0;
    }

    *lista = tmp;
    *capacidade = nova_cap;
    return 1;
}


int buscar_indice_por_codigo(const Contato *lista, int qtd, int codigo) {
    if (lista == NULL || qtd <= 0) {
        return -1;
    }

    for (int i = 0; i < qtd; i++) {
        if (lista[i].codigo == codigo) {
            return i;
        }
    }
    return -1;
}

void cadastrar(Contato **lista, int *qtd, int *capacidade) {
    if (lista == NULL || qtd == NULL || capacidade == NULL || *qtd < 0) {
        return;
    }

    Contato novo = {0};

    printf("\n--- Novo Contato ---\n");
    if (!ler_texto("Nome: ", novo.nome, sizeof(novo.nome), 1)) return;
    if (!ler_texto("Telefone: ", novo.telefone, sizeof(novo.telefone), 1)) return;
    if (!ler_texto("E-mail: ", novo.email, sizeof(novo.email), 1)) return;
    if (!ler_data_aniversario(&novo.dia, &novo.mes)) return;

    novo.codigo = gerar_codigo(*lista, *qtd);

    if (!garantir_espaco(lista, *qtd, capacidade)) {
        return;
    }

    (*lista)[*qtd] = novo;
    (*qtd)++;

    printf("\nContato salvo com codigo %d.\n", novo.codigo);
    return;
}

void listar(const Contato *lista, int qtd) {
    if (lista == NULL || qtd <= 0) {
        printf("\nNenhum contato cadastrado.\n");
        return;
    }

    printf("\n--- Contatos (%d) ---\n", qtd);
    for (int i = 0; i < qtd; i++) {
        imprimir_contato(&lista[i]);
    }
}

void buscar(const Contato *lista, int qtd) {
    if (lista == NULL || qtd <= 0) {
        printf("\nNenhum contato cadastrado.\n");
        return;
    }

    int codigo = 0;
    if (!ler_inteiro_intervalo("Codigo do contato: ", 1, INT_MAX, &codigo)) {
        return;
    }

    int idx = buscar_indice_por_codigo(lista, qtd, codigo);
    if (idx == -1) {
        printf("\nContato nao encontrado.\n");
        return;
    }

    imprimir_contato(&lista[idx]);
}

// Parte do Leandro //

void alterar(Contato *lista, int qtd){
	if (lista == NULL || qtd <= 0){
		   printf("\nNenhum contato cadastrado.\n");
		   return;
	}

	int codigo = 0;
	if (!ler_inteiro_intervalo("Codigo do contato a alterar: ", 1, INT_MAX, &codigo)){
		   return;
	}

	int idx = buscar_indice_por_codigo(lista, qtd, codigo);
	if (idx == -1){
		   printf("\nContato nao encontrado.\n");
		   return;
	}

	imprimir_contato(&lista[idx]);

// Edição de cópia. Se a entrada falhar no meio do caminho o original fica tranquilo //

	Contato editado = lista[idx];
	char nome[sizeof(editado.nome)];
	char telefone[sizeof(editado.telefone)];
	char email[sizeof(editado.email)];

	printf("\n--- Alterar Contato (Enter mantem o valor atual) ---\n");
	if (!ler_texto("Novo nome: ", nome, sizeof(nome), 0)) return;
	if (!ler_texto("Novo telefone: ", telefone, sizeof(telefone), 0)) return;
	if (!ler_texto("Novo e-mail: ", email, sizeof(email), 0)) return;

	if (nome[0] != '\0') strcpy(editado.nome, nome);
	if (telefone[0] != '\0') strcpy(editado.telefone, telefone);
	if (email[0] != '\0') strcpy(editado.email, email);

	int mudar_data = 0;
	if (!ler_confirmacao("Alterar aniversario? (S/N): ", &mudar_data)) return;
	if (mudar_data && !ler_data_aniversario(&editado.dia, &editado.mes)) return;

	lista[idx] = editado;
	printf("\nContato alterado com sucesso.\n");
	return;
}

void excluir(Contato *lista, int *qtd){
	if (lista == NULL || qtd == NULL || *qtd <= 0){
		printf("\nNenhum contato cadastrado.\n");
		return;
	}
	int codigo = 0;
	if (!ler_inteiro_intervalo("Codigo do contato a excluir: ", 1, INT_MAX, &codigo)) return;
	int idx = buscar_indice_por_codigo(lista, *qtd, codigo);
	if (idx == -1){
		   printf("\nContato nao encontrado.\n");
		   return;
	}

	imprimir_contato(&lista[idx]);

	int confirmado = 0;
	if (!ler_confirmacao("Confirmar a exclusao? (S/N): ", &confirmado)) return;
	if (!confirmado){
		   printf("\nExclusao cancelada.\n");
		   return;
	}

// Vai puxar os contatos seguintes para uma posição para tras //

	for (int i = idx; i < *qtd - 1; i++){
		   lista[i] = lista [i + 1];
	}
	(*qtd)--;

	printf("\nContato excluido com sucesso.\n");
	return;
}

void aniversariantes(const Contato *lista, int qtd){
	   if (lista == NULL || qtd <=0){
			 printf("\nNenhum contato cadastrado.\n");
			 return;
	   }

	   int mes = 0;
	   if (!ler_mes("Mes (1 - 12): ", &mes)){
			 return;
	   }

	   printf("\n--- Aniversariantes do mes %02d ---\n", mes);
	   int encontrados = 0;
	   for (int i = 0; i < qtd; i++){
			 if (lista[i].mes == mes){
				    imprimir_contato(&lista[i]);
				    encontrados++;
			 }
	   }

	   if (encontrados == 0){
			 printf("\nNenhum aniversariante neste mes.\n");
	   }
}
