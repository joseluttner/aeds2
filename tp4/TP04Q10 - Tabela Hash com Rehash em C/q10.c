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


#define TAMTAB 83

Veiculo* tabela[TAMTAB];

int somaAscii(char* modelo) {
    int soma = 0;
    for (int i = 0; modelo[i] != '\0'; i++) {
        soma = soma + (int)modelo[i];
    }
    return soma;
}

int h1(char* modelo) {
    return somaAscii(modelo) % TAMTAB;
}

int h2(char* modelo) {
    return (somaAscii(modelo) + 1) % TAMTAB;
}

void inicializar() {
    for (int i = 0; i < TAMTAB; i++) {
        tabela[i] = NULL;
    }
}

void inserir(Veiculo* veiculo) {
    int pos = h1(veiculo->modelo);
    if (tabela[pos] == NULL) {
        tabela[pos] = veiculo;
    } else {
        pos = h2(veiculo->modelo);
        if (tabela[pos] == NULL) {
            tabela[pos] = veiculo;
        } else {
            printf("%s\n", veiculo->modelo);
        }
    }
}

int pesquisar(char* modelo) {
    int resp = -1;
    int pos = h1(modelo);
    if (tabela[pos] != NULL && strcmp(tabela[pos]->modelo, modelo) == 0) {
        resp = pos;
    } else {
        pos = h2(modelo);
        if (tabela[pos] != NULL && strcmp(tabela[pos]->modelo, modelo) == 0) {
            resp = pos;
        }
    }
    return resp;
}

int main() {
    int n;
    Veiculo* veiculos = lerCsv("/tmp/veiculos.csv", &n);
    inicializar();

    int id;
    scanf("%d", &id);
    while (id != -1) {
        for (int i = 0; i < n; i++) {
            if (veiculos[i].id == id) {
                inserir(&veiculos[i]);
            }
        }
        scanf("%d", &id);
    }

    char modelo[100];
    scanf(" %[^\n]", modelo);
    while (strcmp(modelo, "FIM") != 0) {
        int pos = pesquisar(modelo);
        if (pos == -1) {
            printf("-1\n");
        } else {
            char linha[500];
            formatVeiculo(*tabela[pos], linha);
            printf("%d %s\n", pos, linha);
        }
        scanf(" %[^\n]", modelo);
    }

    free(veiculos);
}
