#include <stdio.h>
#include <stdlib.h>

//declaracao das funcoes recursivas
int vogaisRecursivo(char string[], int n, int i);
int consoantesRecursivo(char string[], int n, int i);
int inteiroRecursivo(char string[], int n, int i);
int reaisRecursivo(char string[], int n, int i);


int tamanho(char string[]){
    int i = 0;
    while(string[i] != '\0' && string[i] != '\n'){
        i++;
    }
    return i;
}// essa funcao vai verificar o tamanho de cada string e retornar esse tamanho.


int Fim(char string[], int n){
    if(n != 3){
        return 0;
    }
    if(string[0]=='F' && string[1]=='I' && string[2]=='M'){
        return 1;
    }
    return 0;
}//essa funcao verifica se a sequencia fim ja chegou, se ja tiver chegado,retorna 1.




int vogaisInicial(char string[], int n){
    if(n == 0){
        return 0;
    }
    return vogaisRecursivo(string, n, 0);
}//incializa o contador da funcao em zero separado para a funcao nao se resetar a cada interacao.


int vogaisRecursivo(char string[], int n, int i){
    int resp;
    if(i == n){
        resp = 1;
    } else if(!(string[i]=='A'||string[i]=='E'||string[i]=='I'||string[i]=='O'||string[i]=='U'||
                string[i]=='a'||string[i]=='e'||string[i]=='i'||string[i]=='o'||string[i]=='u')){
        resp = 0;
    } else {
        resp = vogaisRecursivo(string, n, i + 1);
    }
    return resp;
}
// Percorre a string caractere por caractere e retorna 1 somente se todos forem vogais (A,E,I,O,U maiusculas ou minusculas).
// Caso base ocorre quando todos os elementos do vetor foram testados.

int consoantesInicial(char string[], int n){
    if(n == 0){
        return 0;
    }
    return consoantesRecursivo(string, n, 0);
}
//incializa o contador da funcao em zero separado para a funcao nao se resetar a cada interacao.

int consoantesRecursivo(char string[], int n, int i){
    int resp;
    if(i == n){
        resp = 1;
    } else if(!((string[i]>='A' && string[i]<='Z') || (string[i]>='a' && string[i]<='z'))
              || (string[i]=='A'||string[i]=='E'||string[i]=='I'||string[i]=='O'||string[i]=='U'||
                  string[i]=='a'||string[i]=='e'||string[i]=='i'||string[i]=='o'||string[i]=='u')){
        resp = 0;
    } else {
        resp = consoantesRecursivo(string, n, i + 1);
    }
    return resp;
}
// Percorre a string caractere por caractere e retorna 1 somente se todos forem consoantes
// (tudo no intervalo de a a z -(A,E,I,O,U) maiusculas ou minusculas).Caso base ocorre quando todos os elemntos do vetor sao testados

int inteiroInicial(char string[], int n){
    if(n == 0){
        return 0;
    }
    return inteiroRecursivo(string, n, 0);
}
//incializa o contador da funcao em zero separado para a funcao nao se resetar a cada interacao.

int inteiroRecursivo(char string[], int n, int i){
    int resp;
    if(i == n){
        resp = 1;
    } else if(!(string[i]>='0' && string[i]<='9')){
        resp = 0;
    } else {
        resp = inteiroRecursivo(string, n, i + 1);
    }
    return resp;
}
// Percorre a string caractere por caractere e retorna 1 somente se todos forem inteiros(de 1 ate 9)
// Caso base quando todas as posicoes da string sao testadas.

int reaisInicial(char string[], int n){
    if(n == 0){
        return 0;
    }
    return reaisRecursivo(string, n, 0) != -1;
}
//incializa o contador da funcao em zero separado para a funcao nao se resetar a cada interacao.

int reaisRecursivo(char string[], int n, int i){
    int resp;
    if(i == n){
        resp = 0; 
    } else if(!(string[i]>='0' && string[i]<='9') && string[i]!='.' && string[i]!=','){
        resp = -1;
    } else {
        int restante = reaisRecursivo(string, n, i + 1);
        if(restante == -1){
            resp = -1;
        } else if((string[i]=='.' || string[i]==',') && restante + 1 > 1){
            resp = -1;
        } else if(string[i]=='.' || string[i]==','){
            resp = restante + 1;
        } else {
            resp = restante;
        }
    }
    return resp;
}
//// Percorre a string caractere por caractere e retorna 1 somente se todos forem reais (de 1 ate 9) com no maximo um ponto ou virgula.
//caso base ocorre quando todos os elementos sao percorridos.
//



/* A main Le uma linha de entrada e verifica, chamando as 4 funcoes recursivas,
   se a string e composta somente por vogais, somente por consoantes,
   se representa um numero inteiro e se representa um numero real.
   Repete ate ler a linha "FIM", imprimindo o resultado de cada teste
   no formato X1 X2 X3 X4 (SIM ou NAO). */
int main(){
    char entrada[1000];
    int n;

    fgets(entrada, 1000, stdin);
    n = tamanho(entrada);

    while(Fim(entrada, n) == 0){
        char *x1, *x2, *x3, *x4;

        if(vogaisInicial(entrada, n)){
            x1 = "SIM";
        } else {
            x1 = "NAO";
        }

        if(consoantesInicial(entrada, n)){
            x2 = "SIM";
        } else {
            x2 = "NAO";
        }

        if(inteiroInicial(entrada, n)){
            x3 = "SIM";
        } else {
            x3 = "NAO";
        }

        if(reaisInicial(entrada, n)){
            x4 = "SIM";
        } else {
            x4 = "NAO";
        }

        printf("%s %s %s %s\n", x1, x2, x3, x4);

        fgets(entrada, 1000, stdin);
        n = tamanho(entrada);
    }

    return 0;
}
