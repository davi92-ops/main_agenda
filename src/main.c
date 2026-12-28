#include <stdio.h>
#include <stdlib.h>
#include "contato.h"

int main(void) {
    int n = 0;
    int capacidade = CAPACIDADE_INICIAL;
    Contato *lista = malloc((size_t)capacidade * sizeof(Contato));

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
                break;
            case 5:
                printf("[Opcao 5: Excluir - ESPERANDO LEANDRO]\n");
                break;
            case 6:
                printf("[Opcao 6: Aniversariantes - ESPERANDO POR LEANDRO]\n");
                break;
            case 0:
                printf("Sistema desligando...\n");
                break;
            default:
                printf("Opcao invalida meu chefe =( // tente novamente.\n");
                break;
        }
    } while (opcao != 0);

    free(lista);
    return 0;
}
