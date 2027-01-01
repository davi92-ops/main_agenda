#include <stdio.h>
#include "arquivo.h"
#include "contato.h"
#include <stdlib.h>


int salvar(const char *arquivo,const Contato *p,int n){
	
	FILE *f = fopen(arquivo,"w");
if (f == NULL){

        fprintf(stderr,"Não pôde adicionar o arquivo\n");
	return 1;
}
for(int i = 0;i<n;i++){

fprintf(f,"%d;%s;%s;%s;%d;%d\n",p[i].codigo,p[i].nome,p[i].telefone,p[i].email,p[i].dia,p[i].mes);


}
fclose(f);
return 0;
}

Contato *carregar(const char *arquivo,int *qtd, int *capacidade) {

*qtd = 0;
*capacidade = 10;
FILE *t = fopen(arquivo,"r");
if( t == NULL){
  fprintf(stderr,"Não foi possivel carregar o arquivo\n");
  return NULL;
}

Contato *lista = malloc(*capacidade * sizeof *lista);

if(lista == NULL){
	fprintf(stderr,"Memória insuficiente\n");
        fclose(t);
	return NULL;
}

Contato temp;

while(fscanf(t,"%d;%60[^;];%19[^;];%60[^;];%d;%d",&temp.codigo,temp.nome,temp.telefone,temp.email,&temp.dia,&temp.mes) == 6){
  if(*qtd == *capacidade){
     *capacidade = *capacidade * 2; 
     Contato *aux = realloc(lista, *capacidade * sizeof *lista); 
if( aux == NULL){
fprintf(stderr,"Memoria insuficiente\n");
free(lista);
fclose(t);
*qtd = 0;
return NULL;

  }
   lista = aux;
  }

  lista[*qtd] = temp;
  (*qtd)++;

}
fclose(t);
return lista;
}
