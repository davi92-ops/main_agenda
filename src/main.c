#include <stdio.h>
#include <stdlib.h>
#include "contato.h"
#include "arquivo.h"

int main(void) {
    int n = 0;
    int capacidade = CAPACIDADE_INICIAL;
    Contato *lista = carregar("dados/contatos.txt",&n,&capacidade);

    if (lista == NULL) {
        fprintf(stderr, "Erro ao alocar memoria.\n");
        return 1;
    }

    int opcao = 0;
    do {
        printf("\n--- AGENDA DE CONTATOS ---\n");
        printf("1 - Cadastrar\n");
        printf("2 - Listar todos\n");
        printf("3 - Buscar por codigo\n");
        printf("4 - Alterar\n");
        printf("5 - Excluir\n");
        printf("6 - Aniversariantes de um unico mes\n");
        printf("0 - Sair\n");
        printf("Escolha uma opcao: ");

        int leitura = scanf("%d", &opcao);
        if (leitura == EOF) {
            opcao = 0;
        } else {
            int c;
            while ((c = getchar()) != '\n' && c != EOF) {
            }
            if (leitura != 1) {
                opcao = -1;
            }
        }

        switch (opcao) {
            case 1:
                cadastrar(&lista, &n, &capacidade);
                break;
            case 2:
                listar(lista, n);
                break;
            case 3:
                buscar(lista, n);
                break;
            case 4:
                alterar(Contato *lista,int n);
                break;
            case 5:
                void excluir(Contato *lista,int *n);
                break;
            case 6:
                void aniversariantes(const Contato *lista,int n);
                break;
            case 0:
                printf("Sistema desligando...\n");
                break;
            default:
                printf("Opcao invalida meu chefe =( // tente novamente.\n");
                break;
        }
    } while (opcao != 0);

if (salvar("dados/contatos.txt",lista,n) != 0){
    
       fprintf(stderr,"Não foi possível salvar o contato\n");
	return 1;
}

    free(lista);
    return 0;
}
