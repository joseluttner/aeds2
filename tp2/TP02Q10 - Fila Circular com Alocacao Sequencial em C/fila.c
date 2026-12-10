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

/*
A fila tem capacidade 5, mas o arranjo tem 6 posicoes porque uma fica sempre vazia.
E assim que da pra diferenciar a fila cheia da fila vazia.
*/
Veiculo fila[6];
int primeiro = 0;
int ultimo = 0;

Veiculo remover() {
    if (primeiro == ultimo) {
        printf("Erro ao remover!\n");
        exit(1);
    }
    Veiculo resp = fila[primeiro];
    primeiro = (primeiro + 1) % 6;
    return resp;
}
/*
A funcao remover tira o veiculo da frente da fila, que esta na posicao primeiro, e
avanca o primeiro. O % 6 faz o indice voltar pro 0 depois do 5. Se a fila estiver vazia,
mostra erro e encerra.
*/

void inserir(Veiculo v) {
    if ((ultimo + 1) % 6 == primeiro) {
        mostrarRemovido(remover());
    }
    fila[ultimo] = v;
    ultimo = (ultimo + 1) % 6;
}
/*
A funcao inserir coloca o veiculo na posicao ultimo e avanca o ultimo, dando a volta com
o % 6. A fila esta cheia quando o proximo do ultimo e o primeiro, e nesse caso ela
remove e mostra o veiculo da frente antes de inserir, como o enunciado pede.
*/

void mostrar() {
    char linhaFormatada[400];
    for (int i = primeiro; i != ultimo; i = (i + 1) % 6) {
        formatVeiculo(fila[i], linhaFormatada);
        printf("%s\n", linhaFormatada);
    }
}
/*
A funcao mostrar percorre a fila do primeiro ate o ultimo. O for usa != em vez de <,
porque depois de dar a volta o ultimo pode ter um indice menor que o primeiro.
*/

int main() {
    int n;
    Veiculo* veiculos = lerCsv("/tmp/veiculos.csv", &n);
    int id;

    scanf("%d", &id);
    while (id != -1) {
        inserir(*buscarPorId(veiculos, n, id));
        scanf("%d", &id);
    }

    int quantidade;
    char comando[3];
    scanf("%d", &quantidade);
    for (int i = 0; i < quantidade; i++) {
        scanf("%s", comando);
        if (strcmp(comando, "I") == 0) {
            scanf("%d", &id);
            inserir(*buscarPorId(veiculos, n, id));
        } else if (strcmp(comando, "R") == 0) {
            mostrarRemovido(remover());
        }
    }

    mostrar();
    free(veiculos);
}
/*
A funcao main le os veiculos do csv, insere na fila os da primeira parte da entrada e
depois processa os comandos: I insere o veiculo do id informado e R remove e mostra o da
frente. No fim mostra a fila.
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
