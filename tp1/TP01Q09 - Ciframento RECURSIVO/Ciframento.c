#include <stdio.h>
#include <stdlib.h>

void cifra(char *s, int i) {
    if (s[i] != '\0' && s[i] != '\n') {
        s[i] = (char)(s[i] + 3);
        cifra(s, i + 1);
    }
}// a funcao cifra soma 3 valores ascii para cada elemnteo do vetor e tem caso de parada o \0

int FIM(char *linha, int i) {
    char fim[4] = {'F', 'I', 'M', '\0'};

    if (fim[i] == '\0') {
        if (linha[i] == '\0' || linha[i] == '\n') {
            return 1;
        } else {
            return 0;
        }
    }
    if (linha[i] != fim[i]) {
        return 0;
    }
    return FIM(linha, i + 1);
}	// a funcao FIM serve unicamente para verificar se o fgets chegou no FIM\0 ou FIM\n\0

void processa() {
    char linha[1000];

    if (fgets(linha, sizeof(linha), stdin) != NULL && !FIM(linha, 0)) {
        cifra(linha, 0);
        printf("%s", linha);
        processa();
    }
}// a funcao processa testa o FIM, depois cifra a linha lida e so se chama para rodar de novo se passar pelo teste do fim.

int main() {
    processa();
}//Nao da pra colocar os processos da funcao processa dentro da main por que a funcao principal do programa
 // deve ser recursiva porque ela e uma recursao que sempre tem que testar se a seuqencia e igual a FIM\0.
 //
 //
 //
