#include <stdio.h>

int soma(int digitos){
    int total = 0;

    if(digitos < 0){
        digitos = -digitos;
    }

    while(digitos > 0){
        total = total + digitos % 10;
        digitos = digitos / 10;
    }

    return total;
}//a funcao soma checa se o numero e negativo, inverte o sinal caso seja negativo, e roda um lastro de repeticao
 //enquanto a variavel digitos e maior que 0. dai o lastro pega o mod da divisao por 10 e soma em total e depois
 // faz sucessivas divisoes por 10 ate a variavel digitos se igualar a 0.

int main(){
    int num;
    while(scanf("%d", &num)!=EOF){
    int total = soma(num);
    printf("%d\n", total);
    }
}//a funcao main le um numero do teclado,e enquanto ha numeros para serem lidos
 //(!=EOF)  chama a funcao soma e imprime o retorno na tela
