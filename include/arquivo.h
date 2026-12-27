#include <stdio.h>
#include "contato.h"
#ifndef SAVE_LOAD
#define SAVE_LOAD


int salvar(const char *arquivo,const Contato *p,int n);
Contato *carregar(const char *arquivo,int *qtd);


#endif



