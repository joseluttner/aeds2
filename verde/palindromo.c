
#include <stdio.h>
	int main(){
                char frase[50];
                scanf(" %s",frase);
                while(!(frase[0]=='F'&&frase[1]=='I'&&frase[2]=='M'&&frase[3]=='\0')){
                        int tamanho=0;
                        while(frase[tamanho]!='\0'){
                                tamanho++;
                        }
                        int palindromo=1;
                        for(int i = 0;i<tamanho;i++){
                        if(frase[i]!=frase[tamanho-i-1]){
                                palindromo=0;
                                }
                        }
                if(palindromo==0){
                        printf("NAO\n");
                }
                else{
                        printf("SIM\n");
                }
        scanf(" %s" ,frase);
        }//endwhile1
        }//endmain
