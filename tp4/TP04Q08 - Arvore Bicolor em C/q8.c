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


typedef struct No {
    Veiculo elemento;
    struct No* esq;
    struct No* dir;
    int cor;
} No;

No* raiz = NULL;

No* novoNo(Veiculo veiculo, int cor) {
    No* no = (No*)malloc(sizeof(No));
    no->elemento = veiculo;
    no->esq = NULL;
    no->dir = NULL;
    no->cor = cor;
    return no;
}

int comparar(Veiculo a, Veiculo b) {
    return strcmp(a.modelo, b.modelo);
}

No* rotacionarDir(No* no) {
    No* noEsq = no->esq;
    No* noEsqDir = noEsq->dir;
    noEsq->dir = no;
    no->esq = noEsqDir;
    return noEsq;
}

No* rotacionarEsq(No* no) {
    No* noDir = no->dir;
    No* noDirEsq = noDir->esq;
    noDir->esq = no;
    no->dir = noDirEsq;
    return noDir;
}

No* rotacionarDirEsq(No* no) {
    no->dir = rotacionarDir(no->dir);
    return rotacionarEsq(no);
}

No* rotacionarEsqDir(No* no) {
    no->esq = rotacionarEsq(no->esq);
    return rotacionarDir(no);
}

void balancear(No* bisavo, No* avo, No* pai, No* i) {
    if (pai->cor == 1) {
        if (comparar(pai->elemento, avo->elemento) > 0) {
            if (comparar(i->elemento, pai->elemento) > 0) {
                avo = rotacionarEsq(avo);
            } else {
                avo = rotacionarDirEsq(avo);
            }
        } else {
            if (comparar(i->elemento, pai->elemento) < 0) {
                avo = rotacionarDir(avo);
            } else {
                avo = rotacionarEsqDir(avo);
            }
        }
        if (bisavo == NULL) {
            raiz = avo;
        } else if (comparar(avo->elemento, bisavo->elemento) < 0) {
            bisavo->esq = avo;
        } else {
            bisavo->dir = avo;
        }
        avo->cor = 0;
        avo->esq->cor = 1;
        avo->dir->cor = 1;
    }
}

void inserirRec(Veiculo veiculo, No* bisavo, No* avo, No* pai, No* i) {
    if (i == NULL) {
        if (comparar(veiculo, pai->elemento) < 0) {
            i = pai->esq = novoNo(veiculo, 1);
        } else {
            i = pai->dir = novoNo(veiculo, 1);
        }
        if (pai->cor == 1) {
            balancear(bisavo, avo, pai, i);
        }
    } else {
        if (i->esq != NULL && i->dir != NULL && i->esq->cor == 1 && i->dir->cor == 1) {
            i->cor = 1;
            i->esq->cor = 0;
            i->dir->cor = 0;
            if (i == raiz) {
                i->cor = 0;
            } else if (pai->cor == 1) {
                balancear(bisavo, avo, pai, i);
            }
        }
        if (comparar(veiculo, i->elemento) < 0) {
            inserirRec(veiculo, avo, pai, i, i->esq);
        } else if (comparar(veiculo, i->elemento) > 0) {
            inserirRec(veiculo, avo, pai, i, i->dir);
        }
    }
}

void inserir(Veiculo veiculo) {
    if (raiz == NULL) {
        raiz = novoNo(veiculo, 0);
    } else if (raiz->esq == NULL && raiz->dir == NULL) {
        if (comparar(veiculo, raiz->elemento) < 0) {
            raiz->esq = novoNo(veiculo, 1);
        } else if (comparar(veiculo, raiz->elemento) > 0) {
            raiz->dir = novoNo(veiculo, 1);
        }
    } else if (raiz->esq == NULL) {
        if (comparar(veiculo, raiz->elemento) < 0) {
            raiz->esq = novoNo(veiculo, 1);
        } else if (comparar(veiculo, raiz->dir->elemento) < 0 && comparar(veiculo, raiz->elemento) > 0) {
            raiz->esq = novoNo(raiz->elemento, 1);
            raiz->elemento = veiculo;
        } else if (comparar(veiculo, raiz->dir->elemento) > 0) {
            raiz->esq = novoNo(raiz->elemento, 1);
            raiz->elemento = raiz->dir->elemento;
            raiz->dir->elemento = veiculo;
        }
        raiz->esq->cor = 0;
        raiz->dir->cor = 0;
    } else if (raiz->dir == NULL) {
        if (comparar(veiculo, raiz->elemento) > 0) {
            raiz->dir = novoNo(veiculo, 1);
        } else if (comparar(veiculo, raiz->esq->elemento) > 0 && comparar(veiculo, raiz->elemento) < 0) {
            raiz->dir = novoNo(raiz->elemento, 1);
            raiz->elemento = veiculo;
        } else if (comparar(veiculo, raiz->esq->elemento) < 0) {
            raiz->dir = novoNo(raiz->elemento, 1);
            raiz->elemento = raiz->esq->elemento;
            raiz->esq->elemento = veiculo;
        }
        raiz->esq->cor = 0;
        raiz->dir->cor = 0;
    } else {
        inserirRec(veiculo, NULL, NULL, NULL, raiz);
    }
    raiz->cor = 0;
}

int pesquisarRec(No* i, char* modelo) {
    int resp;
    if (i == NULL) {
        resp = 0;
    } else if (strcmp(modelo, i->elemento.modelo) < 0) {
        printf("esq ");
        resp = pesquisarRec(i->esq, modelo);
    } else if (strcmp(modelo, i->elemento.modelo) > 0) {
        printf("dir ");
        resp = pesquisarRec(i->dir, modelo);
    } else {
        resp = 1;
    }
    return resp;
}

void pesquisar(char* modelo) {
    printf("raiz ");
    if (pesquisarRec(raiz, modelo) == 0) {
        printf("NAO\n");
    } else {
        printf("SIM\n");
    }
}

void caminharEM(No* i) {
    if (i != NULL) {
        caminharEM(i->esq);
        char linha[500];
        formatVeiculo(i->elemento, linha);
        printf("%s\n", linha);
        caminharEM(i->dir);
    }
}

int main() {
    int n;
    Veiculo* veiculos = lerCsv("/tmp/veiculos.csv", &n);

    int id;
    scanf("%d", &id);
    while (id != -1) {
        for (int i = 0; i < n; i++) {
            if (veiculos[i].id == id) {
                inserir(veiculos[i]);
            }
        }
        scanf("%d", &id);
    }

    char modelo[100];
    scanf(" %[^\n]", modelo);
    while (strcmp(modelo, "FIM") != 0) {
        pesquisar(modelo);
        scanf(" %[^\n]", modelo);
    }

    caminharEM(raiz);
    free(veiculos);
}
