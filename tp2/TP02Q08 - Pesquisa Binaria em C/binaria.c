#include <stdio.h>
#include <stdlib.h>
#include <string.h>


typedef struct Data {
    int dia;
    int mes;
    int ano;
} Data;

typedef struct Veiculo {
    int id;
    char marca[50];
    char modelo[50];
    int ano;
    char categoria[50];
    char combustivel[5][20];
    int qtdCombustivel;
    int cilindros;
    double cilindrada;
    char transmissao[50];
    char tracao[50];
    double consumoCidade;
    double consumoEstrada;
    double co2;
    int turbo;
    Data dataRegistro;
} Veiculo;

Data parseData(char* s);
void formatData(Data d, char* texto);
Veiculo* parseVeiculo(char* s);
void formatVeiculo(Veiculo v, char* linha);
Veiculo* lerCsv(char* caminhoArquivo, int* n);

int compararModelo(char* a, char* b) {
    int i = 0;
    int diferenca = 0;
    while (a[i] != '\0' && b[i] != '\0' && diferenca == 0) {
        char ca = a[i];
        char cb = b[i];
        if (ca >= 'A' && ca <= 'Z') {
            ca = ca + 32;
        }
        if (cb >= 'A' && cb <= 'Z') {
            cb = cb + 32;
        }
        diferenca = ca - cb;
        i++;
    }
    if (diferenca == 0) {
        diferenca = a[i] - b[i];
    }
    return diferenca;
}
/*
A funcao compararModelo compara duas strings caractere por caractere sem diferenciar
maiuscula de minuscula, porque e assim que o pub.out ordena. Quando o caractere esta
entre A e Z, soma 32 pra virar minusculo, que e a distancia entre as duas na tabela
ascii. O laco para na primeira diferenca. Se uma string acabar antes da outra, compara o
\0 com a letra, e a mais curta fica antes. Retorna negativo, zero ou positivo, igual ao
strcmp.
*/

void ordenarPorModelo(Veiculo* array, int n) {
    for (int i = 0; i < n - 1; i++) {
        int menor = i;
        for (int j = i + 1; j < n; j++) {
            if (compararModelo(array[j].modelo, array[menor].modelo) < 0) {
                menor = j;
            }
        }
        Veiculo temp = array[i];
        array[i] = array[menor];
        array[menor] = temp;
    }
}
/*
A funcao ordenarPorModelo usa o algoritmo de selecao. Pra cada posicao i, o for de
dentro procura o menor modelo entre as posicoes que ainda nao foram ordenadas, guardando
o indice dele em menor. No fim de cada volta troca o menor com a posicao i, e assim a
parte da esquerda vai ficando ordenada.
*/

int pesquisaBinaria(Veiculo* array, int n, char* chave) {
    int esq = 0;
    int dir = n - 1;
    int encontrado = 0;
    while (esq <= dir && !encontrado) {
        int meio = (esq + dir) / 2;
        int comparacao = compararModelo(chave, array[meio].modelo);
        if (comparacao == 0) {
            encontrado = 1;
        } else if (comparacao < 0) {
            dir = meio - 1;
        } else {
            esq = meio + 1;
        }
    }
    return encontrado;
}
/*
A funcao pesquisaBinaria procura o modelo olhando sempre o meio da parte que ainda pode
ter a chave. Se a chave vem antes do modelo do meio, descarta a metade da direita; se
vem depois, descarta a da esquerda. Usa o compararModelo e nao o strcmp, porque a busca
precisa enxergar a mesma ordem que a ordenacao usou. Retorna 1 se achou e 0 se nao
achou.
*/

void tirarQuebraLinha(char* s) {
    int j = 0;
    while (s[j] != '\0' && s[j] != '\n') {
        j++;
    }
    s[j] = '\0';
}
/*
A funcao tirarQuebraLinha anda pela string ate achar o \n que o fgets deixa no fim e
troca ele por \0.
*/

int main() {
    int n;
    Veiculo* veiculos = lerCsv("/tmp/veiculos.csv", &n);
    Veiculo* selecionados = malloc(500 * sizeof(Veiculo));
    int k = 0;
    int id;

    scanf("%d", &id);
    while (id != -1) {
        int encontrado = 0;
        for (int i = 0; i < n && !encontrado; i++) {
            if (veiculos[i].id == id) {
                selecionados[k] = veiculos[i];
                k++;
                encontrado = 1;
            }
        }
        scanf("%d", &id);
    }

    ordenarPorModelo(selecionados, k);

    char linha[200];
    fgets(linha, 200, stdin);

    fgets(linha, 200, stdin);
    tirarQuebraLinha(linha);
    while (strcmp(linha, "FIM") != 0) {
        if (pesquisaBinaria(selecionados, k, linha)) {
            printf("SIM\n");
        } else {
            printf("NAO\n");
        }
        fgets(linha, 200, stdin);
        tirarQuebraLinha(linha);
    }

    free(selecionados);
    free(veiculos);
}
/*
A funcao main le os ids ate o -1, guarda os veiculos encontrados e ordena eles pelo
modelo com a selecao. O fgets sozinho depois disso consome o \n que o scanf deixou na
linha do -1, senao a primeira leitura viria vazia. Depois le cada modelo ate o FIM e
imprime SIM ou NAO conforme a pesquisa binaria.
*/


Data parseData(char* s) {
    Data d;

    char* pedaco = strtok(s, "-");
    d.ano = atoi(pedaco);

    pedaco = strtok(NULL, "-");
    d.mes = atoi(pedaco);

    pedaco = strtok(NULL, "-");
    d.dia = atoi(pedaco);

    return d;
}
/*
A funcao parseData recebe a data no formato AAAA-MM-DD e quebra ela nos hifens com o
strtok. A primeira chamada recebe a string e as outras recebem NULL pra continuar de
onde parou. Cada pedaco e convertido pra inteiro com o atoi e guardado no campo certo da
Data, que e retornada por valor, sem malloc.
*/

void formatData(Data d, char* texto) {
    sprintf(texto, "%02d/%02d/%04d", d.dia, d.mes, d.ano);
}
/*
A funcao formatData escreve a data no formato DD/MM/AAAA dentro do texto recebido,
usando o sprintf. O %02d completa o dia e o mes com zero a esquerda.
*/

Veiculo* parseVeiculo(char* s) {
    Veiculo* v = malloc(sizeof(Veiculo));
    char* campos[15];

    campos[0] = strtok(s, ",");
    for (int i = 1; i < 15; i++) {
        campos[i] = strtok(NULL, ",");
    }

    v->id = atoi(campos[0]);
    sprintf(v->marca, "%s", campos[1]);
    sprintf(v->modelo, "%s", campos[2]);
    v->ano = atoi(campos[3]);
    sprintf(v->categoria, "%s", campos[4]);

    v->qtdCombustivel = 0;
    char* pedaco = strtok(campos[5], ";");
    while (pedaco != NULL) {
        sprintf(v->combustivel[v->qtdCombustivel], "%s", pedaco);
        v->qtdCombustivel++;
        pedaco = strtok(NULL, ";");
    }

    v->cilindros = atoi(campos[6]);
    v->cilindrada = atof(campos[7]);
    sprintf(v->transmissao, "%s", campos[8]);
    sprintf(v->tracao, "%s", campos[9]);
    v->consumoCidade = atof(campos[10]);
    v->consumoEstrada = atof(campos[11]);
    v->co2 = atof(campos[12]);

    if (strcmp(campos[13], "true") == 0) {
        v->turbo = 1;
    } else {
        v->turbo = 0;
    }

    v->dataRegistro = parseData(campos[14]);

    return v;
}
/*
A funcao parseVeiculo aloca um veiculo com malloc e quebra a linha do csv nas virgulas
com o strtok, guardando os 15 pedacos no arranjo campos antes de converter qualquer
coisa. Isso e necessario porque o strtok nao pode ser usado em duas strings ao mesmo
tempo, e o combustivel precisa de outro strtok no ";". Os numeros sao convertidos com
atoi e atof, os textos sao copiados com sprintf, o turbo vira 1 ou 0 comparando com
"true" pelo strcmp, e a data e convertida pelo parseData.
*/

void formatVeiculo(Veiculo v, char* linha) {
    char combustiveis[100];
    int tamanho = sprintf(combustiveis, "%s", v.combustivel[0]);
    for (int i = 1; i < v.qtdCombustivel; i++) {
        tamanho = tamanho + sprintf(combustiveis + tamanho, ",%s", v.combustivel[i]);
    }

    char turbo[10];
    if (v.turbo == 1) {
        sprintf(turbo, "%s", "true");
    } else {
        sprintf(turbo, "%s", "false");
    }

    char data[11];
    formatData(v.dataRegistro, data);

    sprintf(linha,
        "[%d ## %s ## %s ## %d ## %s ## [%s] ## %d ## %.1f ## %s ## %s ## %.2f ## %.2f ## %.1f ## %s ## %s]",
        v.id, v.marca, v.modelo, v.ano, v.categoria, combustiveis, v.cilindros,
        v.cilindrada, v.transmissao, v.tracao, v.consumoCidade, v.consumoEstrada,
        v.co2, turbo, data);
}
/*
A funcao formatVeiculo junta os combustiveis separados por virgula. O sprintf retorna
quantos caracteres escreveu, entao a variavel tamanho guarda onde o texto termina e cada
combustivel novo e escrito a partir dali. Depois o turbo vira o texto true ou false, a
data e formatada pelo formatData e a linha inteira e montada com o sprintf no formato
pedido.
*/

Veiculo* lerCsv(char* caminhoArquivo, int* n) {
    FILE* arquivo = fopen(caminhoArquivo, "r");
    char linha[200];
    Veiculo* veiculos = malloc(500 * sizeof(Veiculo));

    fgets(linha, 200, arquivo);

    for (int i = 0; i < 500; i++) {
        fgets(linha, 200, arquivo);

        int j = 0;
        while (linha[j] != '\0' && linha[j] != '\n') {
            j++;
        }
        linha[j] = '\0';

        Veiculo* temp = parseVeiculo(linha);
        veiculos[i] = *temp;
        free(temp);
    }

    fclose(arquivo);
    *n = 500;
    return veiculos;
}
/*
A funcao lerCsv abre o arquivo com fopen, descarta o cabecalho com um fgets e le as 500
linhas. Em cada linha o while anda ate achar o \n que o fgets deixa no fim e troca ele
por \0. O parseVeiculo cria um veiculo avulso, que e copiado pro arranjo com o * e
depois liberado com free. O n recebe a quantidade de veiculos pelo ponteiro, e a funcao
retorna o arranjo.
*/
