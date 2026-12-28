#include <stdio.h> 
#include <stdlib.h>
#include "contato.h"

int main(void) {
	int n = 0;
	int capacidade = CAPACIDADE_INICIAL;
	Contato *lista = malloc(capacidade * sizeof(Contato));

	if (lista == NULL) { 
		fprintf(stderr, "Erro ao alocar memoria.\n");
		return 1;
	}
	int opcao;
	do { 
		printf("\n--- AGENDA DE CONTATOS ---\n");
		printf("1 - Cadastrar\n");
		printf("2 - Listar todos\n");
		printf("3 - Buscar por codigo\n");
		printf("4 - Alterar\n");
		printf("5 - Excluir\n"); 
		printf("6 - Aniversariantes de um unico mes\n");
		printf("0 - Sair\n");
		printf("Escolha uma opcao"):
		 if (scanf("%d", &opcao) != 1) { 
			 while (getchar() != '\n');
			 opcao= -1;
		 }
// QUEM LER ISSO AQUI É VIADAO =D
		switch (opcao) {
                          case 1:
                                 cadastrar_contato(&lista, &n, &capacidade);
                                 break;
                          case 2:
                                listar_contatos(lista, n);
                                break;
                          case 3:
                                buscar_contato_por_codigo(lista, n);
                                break;
			case 4:
				printf("[Opcao 4: Alterar - ESPERANDO LEANDRO]\n");
			case 5:
				printf("[Opcao 5: Excluir - ESPERANDO LEANDRO]\n");
			case 6:
				printf("[Opcao 6: Aniversariantes - ESPERANDO POR LEANDRO]\n");
			case 0:
				printf("Sistema desligando...\n");
			default:
				printf("Opcao invalida meu chefe =( // tente novamente.\n");
		}
	
	} while (opcao != 0);

	free(lista);
	return 0;
}
