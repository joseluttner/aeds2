#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef struct Data {
    int dia;
    int mes;
    int ano;
} Data;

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

void formatData(Data d, char* buffer) {
    sprintf(buffer, "%02d/%02d/%04d", d.dia, d.mes, d.ano);
}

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

void formatVeiculo(Veiculo v, char* linha) {
    char combustiveis[100];
    char temp[150];
    sprintf(combustiveis, "%s", v.combustivel[0]);
    for (int i = 1; i < v.qtdCombustivel; i++) {
        sprintf(temp, "%s,%s", combustiveis, v.combustivel[i]);
        sprintf(combustiveis, "%s", temp);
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

int comparar(Veiculo a, Veiculo b) {
    int resp;
    if (a.consumoEstrada < b.consumoEstrada) {
        resp = -1;
    } else if (a.consumoEstrada > b.consumoEstrada) {
        resp = 1;
    } else {
        resp = strcmp(a.marca, b.marca);
    }
    return resp;
}
/*
A funcao comparar olha primeiro o consumo na estrada e, se der empate, usa a marca.
Retorna negativo, zero ou positivo, igual ao strcmp.
*/

void trocar(Veiculo* array, int i, int j) {
    Veiculo temp = array[i];
    array[i] = array[j];
    array[j] = temp;
}
/*
A funcao trocar troca os veiculos das posicoes i e j.
*/

Veiculo medianaDeTres(Veiculo* array, int esq, int dir) {
    int meio = (esq + dir) / 2;
    if (comparar(array[meio], array[esq]) < 0) {
        trocar(array, esq, meio);
    }
    if (comparar(array[dir], array[esq]) < 0) {
        trocar(array, esq, dir);
    }
    if (comparar(array[dir], array[meio]) < 0) {
        trocar(array, meio, dir);
    }
    return array[meio];
}
/*
A funcao medianaDeTres deixa o primeiro, o do meio e o ultimo em ordem entre eles. Com
isso a mediana dos tres fica na posicao do meio, e e ela que retorna pra ser o pivo.
*/

void quicksort(Veiculo* array, int esq, int dir) {
    if (esq < dir) {
        int i = esq;
        int j = dir;
        Veiculo pivo = medianaDeTres(array, esq, dir);
        while (i <= j) {
            while (comparar(array[i], pivo) < 0) {
                i++;
            }
            while (comparar(array[j], pivo) > 0) {
                j--;
            }
            if (i <= j) {
                trocar(array, i, j);
                i++;
                j--;
            }
        }
        quicksort(array, esq, j);
        quicksort(array, i, dir);
    }
}
/*
A funcao quicksort usa a mediana de tres como pivo. O i anda da esquerda pra direita
pulando quem e menor que o pivo e o j anda da direita pra esquerda pulando quem e maior.
Quando os dois param, troca. Depois que eles se cruzam, ordena cada lado separado.
*/

int main() {
    int n;
    Veiculo* veiculos = lerCsv("/tmp/veiculos.csv", &n);
    Veiculo* selecionados = malloc(500 * sizeof(Veiculo));
    int qtd = 0;
    int id;

    scanf("%d", &id);
    while (id != -1) {
        int encontrado = 0;
        for (int i = 0; i < n && !encontrado; i++) {
            if (veiculos[i].id == id) {
                selecionados[qtd] = veiculos[i];
                qtd++;
                encontrado = 1;
            }
        }
        scanf("%d", &id);
    }

    quicksort(selecionados, 0, qtd - 1);

    char linhaFormatada[400];
    for (int i = 0; i < qtd; i++) {
        formatVeiculo(selecionados[i], linhaFormatada);
        printf("%s\n", linhaFormatada);
    }

    free(selecionados);
    free(veiculos);
}
/*
A funcao main le o csv e depois os ids ate o -1, guardando em selecionados os veiculos
encontrados. Depois ordena com o quicksort e imprime cada um formatado.
*/
