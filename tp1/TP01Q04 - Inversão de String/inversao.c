#include <stdio.h>

char* inversao(char string[],int tam){

	for (int i =0; i<(tam)/2;i++){
	int temp;
	temp=string[i];
	string[i]=string[tam-i-1];
	string[tam-i-1]=temp;
	}
	return(string);
}// Capanema, do jeito que voce falou pra fazer no laboratorio,
 // a funcao inversao recebe uma string e seu tamanho e percorre metade do vetor 
 // trocando o elemento mais a esquerda
 // com o elemnto na posicao mais a direita, precisando de percorrer apenas 
 // metade do vetor e reduzindo a complexidade.


int main(){
	char string[100];
while (fgets(string, 100, stdin) != NULL) {
    
	int tam;
	for (tam= 0; string[tam] != '\0'; tam++);
	

		if (tam>0 && string[tam-1] == '\n') {
    			string[tam-1] = '\0';
   			tam--;
}

if(!(tam==3 && string[0]=='F' && string[1]=='I' &&string[2]=='M')){
	inversao(string,tam);
	printf("%s\n",string);

	}
}
}//a main le um string com fgets, descobre o tamanho da string, remove o \n e chama a funcao inversao 
 //e imprime a string retornada se ela for diferente de FIM.A verificacao e feita dessa foerma para evitar falsos positivos como FIMO.
