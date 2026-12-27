#include "entrada.h"

#include <ctype.h>
#include <errno.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

static int dias_no_mes(int mes) {
    if (mes == 2) return 29; // sem ano de nascimento, aceita 29/02
    if (mes == 4 || mes == 6 || mes == 9 || mes == 11) return 30;
    if (mes >= 1 && mes <= 12) return 31;
    return 0;
}

static void remover_espacos(char *s) {
    char *inicio = s;
    while (*inicio != '\0' && isspace((unsigned char)*inicio)) {
        inicio++;
    }
    if (inicio != s) {
        memmove(s, inicio, strlen(inicio) + 1);
    }

    size_t n = strlen(s);
    while (n > 0 && isspace((unsigned char)s[n - 1])) {
        s[--n] = '\0';
    }
}

// Retorno: 1 ok | 0 EOF | -1 digitou mais do que cabe no buffer
static int ler_linha(const char *prompt, char *buf, size_t tam) {
    if (prompt != NULL) {
        printf("%s", prompt);
        fflush(stdout);
    }

    if (fgets(buf, (int)tam, stdin) == NULL) {
        return 0;
    }

    if (strchr(buf, '\n') == NULL && !feof(stdin)) {
        int c;
        int sobrou = 0;
        while ((c = getchar()) != '\n' && c != EOF) {
            if (c != '\r') {
                sobrou = 1;
            }
        }
        if (sobrou) {
            return -1;
        }
    }

    buf[strcspn(buf, "\r\n")] = '\0';
    return 1;
}

int contem_ponto_virgula(const char *texto) {
    return texto != NULL && strchr(texto, ';') != NULL;
}

int ler_texto(const char *prompt, char *destino, size_t tamanho, int obrigatorio) {
    if (destino == NULL || tamanho < 2) {
        return 0;
    }

    while (1) {
        int status = ler_linha(prompt, destino, tamanho);
        if (status == 0) return 0;

        if (status == -1) {
            printf("Texto muito longo (max. %zu caracteres).\n", tamanho - 1);
            continue;
        }

        if (contem_ponto_virgula(destino)) {
            printf("Nao use ';' neste campo.\n");
            continue;
        }

        remover_espacos(destino);

        if (obrigatorio && destino[0] == '\0') {
            printf("Campo obrigatorio.\n");
            continue;
        }

        return 1;
    }
}

int ler_inteiro_intervalo(const char *prompt, int min, int max, int *saida) {
    if (saida == NULL || min > max) {
        return 0;
    }

    char buf[64];
    while (1) {
        int status = ler_linha(prompt, buf, sizeof(buf));
        if (status == 0) return 0;

        if (status == -1) {
            printf("Entrada invalida. Digite um numero entre %d e %d.\n", min, max);
            continue;
        }

        remover_espacos(buf);
        if (buf[0] == '\0') {
            printf("Digite um numero entre %d e %d.\n", min, max);
            continue;
        }

        errno = 0;
        char *fim = NULL;
        long valor = strtol(buf, &fim, 10);

        if (fim == buf || *fim != '\0' || errno == ERANGE || valor < min || valor > max) {
            printf("Valor invalido. Digite um numero entre %d e %d.\n", min, max);
            continue;
        }

        *saida = (int)valor;
        return 1;
    }
}

int ler_mes(const char *prompt, int *mes) {
    return ler_inteiro_intervalo(prompt, 1, 12, mes);
}

int ler_dia_do_mes(const char *prompt, int mes, int *dia) {
    int max_dias = dias_no_mes(mes);
    if (max_dias == 0) return 0;
    return ler_inteiro_intervalo(prompt, 1, max_dias, dia);
}

int ler_data_aniversario(int *dia, int *mes) {
    if (dia == NULL || mes == NULL) return 0;

    if (!ler_mes("Mes de aniversario (1-12): ", mes)) {
        return 0;
    }

    char msg[50];
    snprintf(msg, sizeof(msg), "Dia de aniversario (1-%d): ", dias_no_mes(*mes));
    return ler_dia_do_mes(msg, *mes, dia);
}

int ler_confirmacao(const char *prompt, int *confirmado) {
    if (confirmado == NULL) return 0;

    char buf[16];
    while (1) {
        int status = ler_linha(prompt, buf, sizeof(buf));
        if (status == 0) return 0;

        if (status == 1) {
            remover_espacos(buf);
            if (strlen(buf) == 1) {
                char resp = (char)toupper((unsigned char)buf[0]);
                if (resp == 'S' || resp == 'N') {
                    *confirmado = (resp == 'S');
                    return 1;
                }
            }
        }

        printf("Responda apenas com S ou N.\n");
    }
}
