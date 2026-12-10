import java.io.File;
import java.util.Scanner;

public class PilhaFlexivel {
    public static void main(String[] args) throws Exception {
        Veiculo[] todosVeiculos = LeitorCsv.ler("/tmp/veiculos.csv");
        Scanner scan = new Scanner(System.in);
        Pilha pilha = new Pilha();

        int id = scan.nextInt();
        while (id != -1) {
            pilha.inserir(buscarPorId(todosVeiculos, id));
            id = scan.nextInt();
        }

        int quantidade = scan.nextInt();
        for (int i = 0; i < quantidade; i++) {
            String comando = scan.next();
            if (comando.equals("I")) {
                pilha.inserir(buscarPorId(todosVeiculos, scan.nextInt()));
            } else if (comando.equals("R")) {
                mostrarRemovido(pilha.remover());
            }
        }

        pilha.mostrar();
    }
    /*
    O metodo main le os veiculos do csv, empilha os da primeira parte da entrada e
    depois processa os comandos: I empilha o veiculo do id informado e R desempilha e
    mostra o do topo. No fim mostra a pilha a partir do topo.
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

class Celula {
    public Veiculo elemento;
    public Celula prox;

    public Celula(Veiculo elemento) {
        this.elemento = elemento;
        this.prox = null;
    }
    /*
    O construtor da celula guarda o veiculo e deixa o prox como null.
    */
}

class Pilha {
    private Celula topo;

    public Pilha() {
        topo = null;
    }
    /*
    O construtor cria a pilha vazia, com o topo null.
    */

    public void inserir(Veiculo veiculo) {
        Celula tmp = new Celula(veiculo);
        tmp.prox = topo;
        topo = tmp;
    }
    /*
    O metodo inserir cria uma celula que aponta pro topo antigo e faz ela virar o topo.
    A ordem das duas linhas importa, porque se o topo mudasse antes, o antigo se
    perderia.
    */

    public Veiculo remover() throws Exception {
        if (topo == null) {
            throw new Exception("Erro ao remover!");
        }
        Veiculo resp = topo.elemento;
        Celula tmp = topo;
        topo = topo.prox;
        tmp.prox = null;
        return resp;
    }
    /*
    O metodo remover guarda o veiculo do topo, faz o topo passar pra celula de baixo e
    desliga a celula removida.
    */

    public void mostrar() {
        for (Celula i = topo; i != null; i = i.prox) {
            System.out.println(i.elemento.format());
        }
    }
    /*
    O metodo mostrar percorre a pilha do topo ate a base, que e do mais recente pro mais
    antigo.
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
