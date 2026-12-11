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

typedef struct Celula {
    Veiculo elemento;
    struct Celula* prox;
} Celula;

typedef struct Lista {
    Celula* primeiro;
    Celula* ultimo;
} Lista;

Celula* novaCelula() {
    Celula* nova = malloc(sizeof(Celula));
    nova->prox = NULL;
    return nova;
}
/*
A funcao novaCelula aloca uma celula com malloc e deixa o prox como NULL.
*/

void iniciarLista(Lista* lista) {
    lista->primeiro = novaCelula();
    lista->ultimo = lista->primeiro;
}
/*
A funcao iniciarLista cria a lista vazia so com a celula cabeca.
*/

void inserirFim(Lista* lista, Veiculo veiculo) {
    lista->ultimo->prox = novaCelula();
    lista->ultimo = lista->ultimo->prox;
    lista->ultimo->elemento = veiculo;
}
/*
A funcao inserirFim liga uma celula nova depois do ultimo, e ela vira o novo ultimo.
*/

void trocar(Celula* a, Celula* b) {
    Veiculo temp = a->elemento;
    a->elemento = b->elemento;
    b->elemento = temp;
}
/*
A funcao trocar troca so os veiculos das duas celulas. Os ponteiros prox ficam iguais.
*/

void selecao(Lista* lista) {
    for (Celula* i = lista->primeiro->prox; i != NULL; i = i->prox) {
        Celula* menor = i;
        for (Celula* j = i->prox; j != NULL; j = j->prox) {
            if (compararModelo(j->elemento.modelo, menor->elemento.modelo) < 0) {
                menor = j;
            }
        }
        trocar(menor, i);
    }
}
/*
A funcao selecao e igual a do arranjo, mas i, j e menor sao ponteiros pra celula. O i
comeca depois da cabeca, o j procura o menor modelo do i pra frente e no fim de cada
volta o menor troca com o i.
*/

void mostrar(Lista* lista) {
    char linhaFormatada[400];
    for (Celula* i = lista->primeiro->prox; i != NULL; i = i->prox) {
        formatVeiculo(i->elemento, linhaFormatada);
        printf("%s\n", linhaFormatada);
    }
}
/*
A funcao mostrar anda pela lista e imprime cada veiculo formatado.
*/

void liberarLista(Lista* lista) {
    Celula* i = lista->primeiro;
    while (i != NULL) {
        Celula* temp = i;
        i = i->prox;
        free(temp);
    }
    lista->primeiro = NULL;
    lista->ultimo = NULL;
}
/*
A funcao liberarLista guarda a celula atual em temp antes de andar, pra poder dar free
sem perder o resto da lista.
*/

int main() {
    int n;
    Veiculo* veiculos = lerCsv("/tmp/veiculos.csv", &n);
    Lista lista;
    iniciarLista(&lista);
    int id;

    scanf("%d", &id);
    while (id != -1) {
        int encontrado = 0;
        for (int i = 0; i < n && !encontrado; i++) {
            if (veiculos[i].id == id) {
                inserirFim(&lista, veiculos[i]);
                encontrado = 1;
            }
        }
        scanf("%d", &id);
    }

    selecao(&lista);
    mostrar(&lista);

    liberarLista(&lista);
    free(veiculos);
}
/*
A funcao main le o csv e depois os ids ate o -1, inserindo na lista os veiculos
encontrados. Depois ordena a lista pelo modelo e imprime.
*/
