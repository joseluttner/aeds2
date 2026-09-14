#include <stdio.h>

int substring(char *string, int tamanho){
	int maior = 0;
	for(int i = 0 ; i < tamanho; i++){
		int vetor[26] = {0};
		int contador = 0;
		int j = i;

		while(j < tamanho && vetor[string[j] - 'a'] == 0){
			vetor[string[j] - 'a'] = 1;
			contador++;
			j++;
		}
		if(contador > maior){
            		maior = contador;
        	}
	
	}
	return maior;

}

//A funcao substring recebe uma string e seu tamanho e procura a maior 
//sequencia de caracteres seguidos sem repeticao. Para cada posicao i da 
//string, ela tenta expandir uma janela a partir dali, marcando no vetor 
//quais letras ja apareceram, enquanto o proximo caractere ainda nao tiver 
//sido visto nessa janela, ela continua andando e contando. Quando ela encontra 
//uma letra repetida, para essa janela  compara o tamanho encontrado com o 
//maior ja visto, guardando o maior e comeca uma nova janela de i+1. 
//No final, retorna o tamanho da maior sequencia sem repeticao encontrada em toda a string.

int main(){
	char string[100];
	int tamanho;

	scanf("%s", string);
	while(string[0] != 'F' || string[1] != 'I' || string[2] != 'M' || string[3] != '\0'){
		tamanho = 0;
		while(string[tamanho] != '\0'){
			tamanho++;
		}

		int resultado = substring(string, tamanho);
		printf("%d\n", resultado);

		scanf("%s", string);
	}
}//A main cria uma string, le do teclado ate a string ser diferente de fim, 
 //conta o tamanho da string e passa a string e seu tamanho para a funcao 
 //substring e imprime o resultado. no fim do while recomeca lendo outra string.
