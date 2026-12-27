#include <stdio.h>
#include "arquivo.h"
#include "contato.h"


int salvar(const char *arquivo,const Contato *p,int n){
	
	FILE *f = fopen(arquivo,"w");
if (f == NULL){

        fprintf(stderr,"Não pôde adicionar o arquivo\n");
	return 1;
}
for(int i = 0;i<n;i++){

fprintf(f,"%d";"%s";"%s";"%s";"%d";"%d\n",p[i].codigo,p[i].nome,p[i].telefone,p[i].email,p[i].dia,p[i]mes);


}
fclose(f);
}

Contato *carregar(const char *arquivo,int *qtd){

*qtd = 0;
FILE *t = fopen(arquivo,"r");
if( t == NULL){
  fprintf(stderr,"Não foi possivel carregar o arquivo\n");
  return NULL;
}
 int capacidade = CAPACIDADE_INICIAL;





}
