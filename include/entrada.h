#ifndef ENTRADA_H
#define ENTRADA_H

#include <stddef.h>

int contem_ponto_virgula(const char *texto);

int ler_texto(const char *prompt, char *destino, size_t tamanho, int obrigatorio);

// Le um numero inteiro dentro de [min, max]
int ler_inteiro_intervalo(const char *prompt, int min, int max, int *saida);

// Le um mes valido (1 a 12)
int ler_mes(const char *prompt, int *mes);

// Le um dia valido para o mes informado (fev aceita ate 29)
int ler_dia_do_mes(const char *prompt, int mes, int *dia);

// Pede o mes primeiro e depois o dia correspondente
int ler_data_aniversario(int *dia, int *mes);

int ler_confirmacao(const char *prompt, int *confirmado);

#endif
