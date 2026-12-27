#include <stdio.h>
#include "arquivo.h"
#include "contato.h"


typedef struct Contato Contato



int salvar(const char *arquivo,const Contato *p,int n){
	
	FILE *f = fopen("contatos.txt","w");
if (f == NULL){

        fprintf(stderr,"Não pôde adicionar o arquivo\n");
	return 1;
}
for(int i = 0;i<n;i++){

fprintf(f,"%d","%s","%s","%s","%d","%d",b[i].codigo,p[i].nome,p[i].telefone,p[i].email,p[i].dia,p[i]mes);


}
fclose(f);
}
