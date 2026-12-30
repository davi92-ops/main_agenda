#ifndef ARQUIVO_H
#define ARQUIVO_H
#include "contato.h" 

int salvar(const char *arquivo,const Contato *p,int n);
Contato *carregar(const char *arquivo,int *qtd, int *capacidade);


#endif



