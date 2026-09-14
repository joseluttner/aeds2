int anagrama(char *string1, char *string2){
	int tamanho1 = 0, tamanho2 = 0;
	int contador[26] = {0};

	while(string1[tamanho1] != '\0'){	
		tamanho1++;
	}
	while(string2[tamanho2] != '\0'){	
		tamanho2++;
	}
	if(tamanho1 != tamanho2){
		return 0;
	}
	for(int i = 0; i < tamanho1; i++){
		if(string1[i] >= 'A' && string1[i] <= 'Z'){
			string1[i] += 32;
		}
		if(string2[i] >= 'A' && string2[i] <= 'Z'){
			string2[i] += 32;
		}
		int pos1 = string1[i] - 'a';
		int pos2 = string2[i] - 'a';
		contador[pos1]++;
		contador[pos2]--;
	}
	for(int i = 0; i < 26; i++){
		if(contador[i] != 0){
			return 0;
		}
	}
	return 1;
}
	//primeiro, a funcao anagrama verifica o tamanho das duas strings.Se forem diferentes, 
	//nao da para ser anagrama. Depois disso, o lastro de repeticao percorre as duas strings,
	//Dai o vetor contador inicializado com 0 em todas as suas 26 posicoes para representar as
	//26 letras do alfabeto vai ser incrementado em posicao 
	//a posicao a partir do codigo ascii. pos1 incrementa 1 no vetor contador
	//para cada vez que o caracter aparece enquanto pos2 decrementa 1 para cada 
	//vez que o caracter aparece no vetor contador.Se o vetor contador terminar com todas as 
	//posicoes igualadas a 0 significa que todos os caracteres que apareceram eram iguais em 
	//quantidades iguais, nao importanto a ordem, logo as palavras sao anagramas e ai a funcao retorna 1
	//caso contrario retorna 0.

int main(){
	int resultado;
	char string1[100], string2[100];
	scanf(" %s", string1);
	while (!(string1[0] == 'F' && string1[1] == 'I' && string1[2] == 'M' && string1[3] == '\0')){
		scanf(" %s", string2);
		resultado = anagrama(string1, string2);
		if(resultado == 1){
			printf("SIM\n");
		}else{
			printf("NAO\n");
		}
		scanf(" %s", string1);
	}
}//A funcao main declara duas strings, scaneia apenas a primeira string e roda um while com 
 //a condicao de parada se ela e igual a 'FIM'.Se nao for, scaneia a string 2, e chama a funcao
 // resultado passando elas. Se o retorno for igual a 1, a imprime sim e se nao for imprime nao. 
 // no fim do while scaneia de novo a string 1 para testa la na condicao de parada.
