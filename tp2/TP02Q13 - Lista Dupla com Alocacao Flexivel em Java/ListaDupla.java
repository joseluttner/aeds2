import java.io.File;
import java.util.Scanner;

public class ListaDupla {
    public static void main(String[] args) throws Exception {
        Veiculo[] todosVeiculos = LeitorCsv.ler("/tmp/veiculos.csv");
        Scanner scan = new Scanner(System.in);
        Lista lista = new Lista();

        int id = scan.nextInt();
        while (id != -1) {
            lista.inserirFim(buscarPorId(todosVeiculos, id));
            id = scan.nextInt();
        }

        int quantidade = scan.nextInt();
        for (int i = 0; i < quantidade; i++) {
            String comando = scan.next();
            if (comando.equals("II")) {
                lista.inserirInicio(buscarPorId(todosVeiculos, scan.nextInt()));
            } else if (comando.equals("I*")) {
                int posicao = scan.nextInt();
                lista.inserir(buscarPorId(todosVeiculos, scan.nextInt()), posicao);
            } else if (comando.equals("IF")) {
                lista.inserirFim(buscarPorId(todosVeiculos, scan.nextInt()));
            } else if (comando.equals("RI")) {
                mostrarRemovido(lista.removerInicio());
            } else if (comando.equals("R*")) {
                mostrarRemovido(lista.remover(scan.nextInt()));
            } else if (comando.equals("RF")) {
                mostrarRemovido(lista.removerFim());
            }
        }

        lista.mostrar();
    }
    /*
    O metodo main le os veiculos do csv, insere no fim da lista os da primeira parte da
    entrada e depois processa os comandos II, I*, IF, RI, R* e RF. No I* a posicao vem
    antes do id na entrada, entao ela e lida primeiro. No fim mostra a lista.
    */

    public static Veiculo buscarPorId(Veiculo[] todos, int id) {
        Veiculo resp = null;
        for (int i = 0; i < todos.length && resp == null; i++) {
            if (todos[i].getId() == id) {
                resp = todos[i];
            }
        }
        return resp;
    }
    /*
    O metodo buscarPorId faz uma pesquisa sequencial no arranjo com todos os veiculos e
    retorna o que tem o id procurado. A condicao resp == null no for faz o laco parar
    assim que o veiculo e encontrado. Se nao achar, retorna null.
    */

    public static void mostrarRemovido(Veiculo v) {
        System.out.println("(R)" + v.getMarca() + " " + v.getModelo());
    }
    /*
    O metodo mostrarRemovido imprime o veiculo removido no formato pedido: (R) seguido
    da marca e do modelo.
    */
}

class CelulaDupla {
    public Veiculo elemento;
    public CelulaDupla ant;
    public CelulaDupla prox;

    public CelulaDupla() {
        this(null);
    }
    /*
    O construtor vazio cria a celula cabeca, sem veiculo.
    */

    public CelulaDupla(Veiculo elemento) {
        this.elemento = elemento;
        this.ant = null;
        this.prox = null;
    }
    /*
    O construtor guarda o veiculo e deixa o ant e o prox como null.
    */
}

class Lista {
    private CelulaDupla primeiro;
    private CelulaDupla ultimo;

    public Lista() {
        primeiro = new CelulaDupla();
        ultimo = primeiro;
    }
    /*
    O construtor cria a lista vazia so com a celula cabeca, e o primeiro e o ultimo
    apontam pra ela.
    */

    public void inserirInicio(Veiculo veiculo) {
        CelulaDupla tmp = new CelulaDupla(veiculo);
        tmp.ant = primeiro;
        tmp.prox = primeiro.prox;
        primeiro.prox = tmp;
        if (primeiro == ultimo) {
            ultimo = tmp;
        } else {
            tmp.prox.ant = tmp;
        }
    }
    /*
    O metodo inserirInicio coloca a celula nova logo depois da cabeca, ligando os dois
    ponteiros dela. Se a lista estava vazia, a nova vira o ultimo; senao, o antigo
    primeiro passa a ter a nova como anterior.
    */

    public void inserirFim(Veiculo veiculo) {
        ultimo.prox = new CelulaDupla(veiculo);
        ultimo.prox.ant = ultimo;
        ultimo = ultimo.prox;
    }
    /*
    O metodo inserirFim liga uma celula nova depois do ultimo, faz ela apontar de volta
    pro ultimo e ela vira o novo ultimo.
    */

    public void inserir(Veiculo veiculo, int posicao) throws Exception {
        int tamanho = tamanho();
        if (posicao < 0 || posicao > tamanho) {
            throw new Exception("Erro ao inserir!");
        } else if (posicao == 0) {
            inserirInicio(veiculo);
        } else if (posicao == tamanho) {
            inserirFim(veiculo);
        } else {
            CelulaDupla i = primeiro;
            for (int j = 0; j < posicao; j++) {
                i = i.prox;
            }
            CelulaDupla tmp = new CelulaDupla(veiculo);
            tmp.ant = i;
            tmp.prox = i.prox;
            i.prox.ant = tmp;
            i.prox = tmp;
        }
    }
    /*
    O metodo inserir usa o inserirInicio ou o inserirFim nas pontas. No meio, anda ate a
    celula antes da posicao e faz quatro ligacoes: a nova aponta pros dois vizinhos e os
    dois vizinhos apontam pra ela. O i.prox.ant precisa ser mudado antes do i.prox,
    porque ainda usa o proximo antigo.
    */

    public Veiculo removerInicio() throws Exception {
        if (primeiro == ultimo) {
            throw new Exception("Erro ao remover!");
        }
        CelulaDupla tmp = primeiro;
        primeiro = primeiro.prox;
        Veiculo resp = primeiro.elemento;
        primeiro.elemento = null;
        primeiro.ant = null;
        tmp.prox = null;
        return resp;
    }
    /*
    O metodo removerInicio nao apaga a celula do primeiro elemento: ela vira a nova
    cabeca, e o veiculo que estava nela e retornado.
    */

    public Veiculo removerFim() throws Exception {
        if (primeiro == ultimo) {
            throw new Exception("Erro ao remover!");
        }
        Veiculo resp = ultimo.elemento;
        ultimo = ultimo.ant;
        ultimo.prox.ant = null;
        ultimo.prox = null;
        return resp;
    }
    /*
    O metodo removerFim volta uma celula pelo ant do ultimo, sem precisar percorrer a
    lista, e desliga a celula removida. Essa e a vantagem da lista dupla sobre a
    simples.
    */

    public Veiculo remover(int posicao) throws Exception {
        Veiculo resp;
        int tamanho = tamanho();
        if (primeiro == ultimo || posicao < 0 || posicao >= tamanho) {
            throw new Exception("Erro ao remover!");
        } else if (posicao == 0) {
            resp = removerInicio();
        } else if (posicao == tamanho - 1) {
            resp = removerFim();
        } else {
            CelulaDupla i = primeiro.prox;
            for (int j = 0; j < posicao; j++) {
                i = i.prox;
            }
            i.ant.prox = i.prox;
            i.prox.ant = i.ant;
            resp = i.elemento;
            i.prox = null;
            i.ant = null;
        }
        return resp;
    }
    /*
    O metodo remover usa o removerInicio ou o removerFim nas pontas. No meio, anda ate a
    celula da posicao e liga o anterior dela direto no proximo, e o proximo direto no
    anterior.
    */

    public int tamanho() {
        int tamanho = 0;
        for (CelulaDupla i = primeiro.prox; i != null; i = i.prox) {
            tamanho++;
        }
        return tamanho;
    }
    /*
    O metodo tamanho percorre a lista a partir da celula depois da cabeca e conta os
    elementos.
    */

    public void mostrar() {
        for (CelulaDupla i = primeiro.prox; i != null; i = i.prox) {
            System.out.println(i.elemento.format());
        }
    }
    /*
    O metodo mostrar imprime os veiculos do primeiro ate o ultimo.
    */
}


class Veiculo {
    private int id;
    private String marca;
    private String modelo;
    private int ano;
    private String categoria;
    private String[] combustivel;
    private int cilindros;
    private double cilindrada;
    private String transmissao;
    private String tracao;
    private double consumoCidade;
    private double consumoEstrada;
    private double co2;
    private boolean turbo;
    private Data dataRegistro;

    public Veiculo() {
        this.id = 0;
        this.marca = "";
        this.modelo = "";
        this.ano = 0;
        this.categoria = "";
        this.combustivel = new String[0];
        this.cilindros = 0;
        this.cilindrada = 0;
        this.transmissao = "";
        this.tracao = "";
        this.consumoCidade = 0;
        this.consumoEstrada = 0;
        this.co2 = 0;
        this.turbo = false;
        this.dataRegistro = new Data();
    }
    /*
    O construtor vazio cria um veiculo com os numeros zerados, as strings vazias, o
    arranjo de combustivel sem nenhuma posicao e uma Data padrao.
    */

    public Veiculo(int id, String marca, String modelo, int ano, String categoria,
                   String[] combustivel, int cilindros, double cilindrada,
                   String transmissao, String tracao, double consumoCidade,
                   double consumoEstrada, double co2, boolean turbo, Data dataRegistro) {
        this.id = id;
        this.marca = marca;
        this.modelo = modelo;
        this.ano = ano;
        this.categoria = categoria;
        this.combustivel = combustivel;
        this.cilindros = cilindros;
        this.cilindrada = cilindrada;
        this.transmissao = transmissao;
        this.tracao = tracao;
        this.consumoCidade = consumoCidade;
        this.consumoEstrada = consumoEstrada;
        this.co2 = co2;
        this.turbo = turbo;
        this.dataRegistro = dataRegistro;
    }
    /*
    O construtor completo recebe os 15 atributos na mesma ordem do csv e guarda cada um
    no atributo correspondente usando o this, ja que os parametros tem o mesmo nome dos
    atributos.
    */

    public int getId() { return id; }
    public String getMarca() { return marca; }
    public String getModelo() { return modelo; }
    public int getAno() { return ano; }
    public String getCategoria() { return categoria; }
    public String[] getCombustivel() { return combustivel; }
    public int getCilindros() { return cilindros; }
    public double getCilindrada() { return cilindrada; }
    public String getTransmissao() { return transmissao; }
    public String getTracao() { return tracao; }
    public double getConsumoCidade() { return consumoCidade; }
    public double getConsumoEstrada() { return consumoEstrada; }
    public double getCo2() { return co2; }
    public boolean getTurbo() { return turbo; }
    public Data getDataRegistro() { return dataRegistro; }
    /*
    Os metodos get retornam o valor de cada atributo, ja que eles sao privados. O
    veiculo nao tem sets porque ele nunca e alterado depois de criado.
    */

    public static Veiculo parseVeiculo(String s) {
        String[] campos = s.split(",");
        int id = Integer.parseInt(campos[0]);
        String marca = campos[1];
        String modelo = campos[2];
        int ano = Integer.parseInt(campos[3]);
        String categoria = campos[4];
        String[] combustivel = campos[5].split(";");
        int cilindros = Integer.parseInt(campos[6]);
        double cilindrada = Double.parseDouble(campos[7]);
        String transmissao = campos[8];
        String tracao = campos[9];
        double consumoCidade = Double.parseDouble(campos[10]);
        double consumoEstrada = Double.parseDouble(campos[11]);
        double co2 = Double.parseDouble(campos[12]);
        boolean turbo = Boolean.parseBoolean(campos[13]);
        Data dataRegistro = Data.parseData(campos[14]);
        return new Veiculo(id, marca, modelo, ano, categoria, combustivel, cilindros,
                cilindrada, transmissao, tracao, consumoCidade, consumoEstrada,
                co2, turbo, dataRegistro);
    }
    /*
    O metodo parseVeiculo recebe uma linha do csv e quebra ela nas virgulas com o split.
    Depois converte cada posicao pro tipo certo: parseInt nos inteiros, parseDouble nos
    reais e parseBoolean no turbo. O combustivel e quebrado de novo no ";" porque pode
    ter mais de um, e a data e convertida pelo parseData da classe Data. No fim retorna
    um veiculo novo com tudo preenchido.
    */

    public String format() {
        String combustiveis = combustivel[0];
        for (int i = 1; i < combustivel.length; i++) {
            combustiveis = combustiveis + "," + combustivel[i];
        }
        return String.format(
            "[%d ## %s ## %s ## %d ## %s ## [%s] ## %d ## %.1f ## %s ## %s ## %.2f ## %.2f ## %.1f ## %b ## %s]",
            id, marca, modelo, ano, categoria, combustiveis, cilindros, cilindrada,
            transmissao, tracao, consumoCidade, consumoEstrada, co2, turbo,
            dataRegistro.format());
    }
    /*
    O metodo format primeiro junta os combustiveis em uma string so, separados por
    virgula, comecando pelo primeiro e colocando a virgula antes de cada um dos outros.
    Depois monta a linha do veiculo no formato pedido com o String.format, usando %.1f e
    %.2f pras casas decimais e o format da data no ultimo campo.
    */
}

class Data {
    private int ano;
    private int mes;
    private int dia;

    public Data() {
        this.ano = 1;
        this.mes = 1;
        this.dia = 1;
    }
    /*
    O construtor vazio cria a data 01/01/0001.
    */

    public Data(int ano, int mes, int dia) {
        this.ano = ano;
        this.mes = mes;
        this.dia = dia;
    }
    /*
    O construtor completo recebe ano, mes e dia e guarda cada um no seu atributo.
    */

    public int getAno() { return ano; }
    public int getMes() { return mes; }
    public int getDia() { return dia; }
    /*
    Os metodos get retornam o ano, o mes e o dia da data.
    */

    public static Data parseData(String s) {
        String[] dataNumeros = s.split("-");
        int ano = Integer.parseInt(dataNumeros[0]);
        int mes = Integer.parseInt(dataNumeros[1]);
        int dia = Integer.parseInt(dataNumeros[2]);
        return new Data(ano, mes, dia);
    }
    /*
    O metodo parseData recebe a data no formato AAAA-MM-DD, quebra ela nos hifens com o
    split e converte cada parte pra inteiro com o parseInt. Como a data vem com o ano
    primeiro, a posicao 0 e o ano, a 1 e o mes e a 2 e o dia. Retorna uma Data nova com
    esses valores.
    */

    public String format() {
        return String.format("%02d/%02d/%04d", dia, mes, ano);
    }
    /*
    O metodo format retorna a data no formato DD/MM/AAAA. O %02d completa o dia e o mes
    com zero a esquerda quando eles tem so um digito.
    */
}

class LeitorCsv {
    public static Veiculo[] ler(String caminhoArquivo) throws Exception {
        Veiculo[] veiculos = new Veiculo[500];
        Scanner arquivo = new Scanner(new File(caminhoArquivo));
        arquivo.nextLine();
        for (int i = 0; i < 500; i++) {
            veiculos[i] = Veiculo.parseVeiculo(arquivo.nextLine());
        }
        arquivo.close();
        return veiculos;
    }
    /*
    O metodo ler abre o csv com um Scanner, descarta a primeira linha que e o cabecalho
    e le as 500 linhas seguintes, transformando cada uma em veiculo com o parseVeiculo.
    No fim fecha o arquivo e retorna o arranjo com todos os veiculos.
    */
}
