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

Veiculo* buscarPorId(Veiculo* todos, int n, int id) {
    Veiculo* resp = NULL;
    for (int i = 0; i < n && resp == NULL; i++) {
        if (todos[i].id == id) {
            resp = &todos[i];
        }
    }
    return resp;
}
/*
A funcao buscarPorId faz uma pesquisa sequencial no arranjo com todos os veiculos e
retorna o endereco do que tem o id procurado. A condicao resp == NULL no for faz o laco
parar assim que o veiculo e encontrado. Se nao achar, retorna NULL.
*/

void mostrarRemovido(Veiculo v) {
    printf("(R)%s %s\n", v.marca, v.modelo);
}
/*
A funcao mostrarRemovido imprime o veiculo removido no formato pedido: (R) seguido da
marca e do modelo.
*/

typedef struct Celula {
    Veiculo elemento;
    struct Celula* prox;
} Celula;

Celula* primeiro;
Celula* ultimo;

Celula* novaCelula(Veiculo v) {
    Celula* nova = malloc(sizeof(Celula));
    nova->elemento = v;
    nova->prox = NULL;
    return nova;
}
/*
A funcao novaCelula aloca uma celula com malloc, guarda o veiculo nela e deixa o prox
como NULL.
*/

void iniciarLista() {
    primeiro = malloc(sizeof(Celula));
    primeiro->prox = NULL;
    ultimo = primeiro;
}
/*
A funcao iniciarLista cria a celula cabeca, que nunca guarda veiculo. Ela serve pra
sempre existir uma celula antes do primeiro elemento, e por isso a lista vazia e quando
primeiro e ultimo sao a mesma celula.
*/

int tamanho() {
    int tamanho = 0;
    for (Celula* i = primeiro->prox; i != NULL; i = i->prox) {
        tamanho++;
    }
    return tamanho;
}
/*
A funcao tamanho percorre a lista a partir da celula depois da cabeca e conta quantos
elementos existem.
*/

void inserirInicio(Veiculo v) {
    Celula* tmp = novaCelula(v);
    tmp->prox = primeiro->prox;
    primeiro->prox = tmp;
    if (primeiro == ultimo) {
        ultimo = tmp;
    }
}
/*
A funcao inserirInicio cria uma celula e coloca ela logo depois da cabeca: a nova aponta
pro antigo primeiro e a cabeca passa a apontar pra nova. Se a lista estava vazia, a nova
tambem vira o ultimo.
*/

void inserirFim(Veiculo v) {
    ultimo->prox = novaCelula(v);
    ultimo = ultimo->prox;
}
/*
A funcao inserirFim liga uma celula nova depois do ultimo e ela passa a ser o ultimo.
*/

void inserir(Veiculo v, int posicao) {
    int total = tamanho();
    if (posicao < 0 || posicao > total) {
        printf("Erro ao inserir!\n");
        exit(1);
    } else if (posicao == 0) {
        inserirInicio(v);
    } else if (posicao == total) {
        inserirFim(v);
    } else {
        Celula* i = primeiro;
        for (int j = 0; j < posicao; j++) {
            i = i->prox;
        }
        Celula* tmp = novaCelula(v);
        tmp->prox = i->prox;
        i->prox = tmp;
    }
}
/*
A funcao inserir coloca o veiculo na posicao informada. Se a posicao for 0 ou o tamanho,
usa o inserirInicio ou o inserirFim. Senao, anda da cabeca ate a celula que fica antes
da posicao e liga a nova entre ela e a proxima.
*/

Veiculo removerInicio() {
    if (primeiro == ultimo) {
        printf("Erro ao remover!\n");
        exit(1);
    }
    Celula* tmp = primeiro;
    primeiro = primeiro->prox;
    Veiculo resp = primeiro->elemento;
    free(tmp);
    return resp;
}
/*
A funcao removerInicio nao apaga a celula do primeiro elemento. Ela libera a cabeca
antiga e transforma a celula do primeiro elemento na nova cabeca, retornando o veiculo
que estava nela.
*/

Veiculo removerFim() {
    if (primeiro == ultimo) {
        printf("Erro ao remover!\n");
        exit(1);
    }
    Celula* i = primeiro;
    while (i->prox != ultimo) {
        i = i->prox;
    }
    Veiculo resp = ultimo->elemento;
    free(ultimo);
    ultimo = i;
    ultimo->prox = NULL;
    return resp;
}
/*
A funcao removerFim precisa andar desde o inicio ate a penultima celula, porque a lista
so aponta pra frente. Depois libera o ultimo, a penultima vira o ultimo e o prox dela
vira NULL.
*/

Veiculo remover(int posicao) {
    Veiculo resp;
    int total = tamanho();
    if (primeiro == ultimo || posicao < 0 || posicao >= total) {
        printf("Erro ao remover!\n");
        exit(1);
    } else if (posicao == 0) {
        resp = removerInicio();
    } else if (posicao == total - 1) {
        resp = removerFim();
    } else {
        Celula* i = primeiro;
        for (int j = 0; j < posicao; j++) {
            i = i->prox;
        }
        Celula* tmp = i->prox;
        resp = tmp->elemento;
        i->prox = tmp->prox;
        free(tmp);
    }
    return resp;
}
/*
A funcao remover tira o veiculo da posicao informada. Se for a primeira ou a ultima, usa
o removerInicio ou o removerFim. Senao, anda ate a celula antes da posicao, liga ela
direto na celula depois da removida e libera a removida.
*/

void mostrar() {
    char linhaFormatada[400];
    for (Celula* i = primeiro->prox; i != NULL; i = i->prox) {
        formatVeiculo(i->elemento, linhaFormatada);
        printf("%s\n", linhaFormatada);
    }
}
/*
A funcao mostrar percorre a lista a partir da celula depois da cabeca e imprime cada
veiculo formatado.
*/

void liberarLista() {
    Celula* i = primeiro;
    while (i != NULL) {
        Celula* proxima = i->prox;
        free(i);
        i = proxima;
    }
}
/*
A funcao liberarLista percorre a lista liberando cada celula com free, inclusive a
cabeca. Ela guarda o proximo antes do free, porque depois de liberar a celula nao da
mais pra ler o prox dela.
*/

int main() {
    int n;
    Veiculo* veiculos = lerCsv("/tmp/veiculos.csv", &n);
    int id;
    iniciarLista();

    scanf("%d", &id);
    while (id != -1) {
        inserirFim(*buscarPorId(veiculos, n, id));
        scanf("%d", &id);
    }

    int quantidade;
    int posicao;
    char comando[3];
    scanf("%d", &quantidade);
    for (int i = 0; i < quantidade; i++) {
        scanf("%s", comando);
        if (strcmp(comando, "II") == 0) {
            scanf("%d", &id);
            inserirInicio(*buscarPorId(veiculos, n, id));
        } else if (strcmp(comando, "I*") == 0) {
            scanf("%d %d", &posicao, &id);
            inserir(*buscarPorId(veiculos, n, id), posicao);
        } else if (strcmp(comando, "IF") == 0) {
            scanf("%d", &id);
            inserirFim(*buscarPorId(veiculos, n, id));
        } else if (strcmp(comando, "RI") == 0) {
            mostrarRemovido(removerInicio());
        } else if (strcmp(comando, "R*") == 0) {
            scanf("%d", &posicao);
            mostrarRemovido(remover(posicao));
        } else if (strcmp(comando, "RF") == 0) {
            mostrarRemovido(removerFim());
        }
    }

    mostrar();
    liberarLista();
    free(veiculos);
}
/*
A funcao main le os veiculos do csv, insere no fim da lista os da primeira parte da
entrada e depois processa os comandos II, I*, IF, RI, R* e RF. No I* a posicao vem antes
do id na entrada. No fim mostra a lista e libera a memoria.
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
