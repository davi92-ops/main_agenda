#include <stdio.h>
#ifndef SAVE_LOAD
#define SAVE_LOAD


int salvar(const char *arquivo,const contatos *p,int n);
contatos *carregar(const char *arquivo,int *qtd);


#endif



