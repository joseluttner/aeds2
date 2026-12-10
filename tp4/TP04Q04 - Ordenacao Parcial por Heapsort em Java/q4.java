import java.io.File;
import java.util.Scanner;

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

    public Data(int ano, int mes, int dia) {
        this.ano = ano;
        this.mes = mes;
        this.dia = dia;
    }

    public int getAno() { return ano; }
    public int getMes() { return mes; }
    public int getDia() { return dia; }

    public static Data parseData(String s) {
        String[] dataNumeros = s.split("-");
        int ano = Integer.parseInt(dataNumeros[0]);
        int mes = Integer.parseInt(dataNumeros[1]);
        int dia = Integer.parseInt(dataNumeros[2]);
        return new Data(ano, mes, dia);
    }

    public String format() {
        return String.format("%02d/%02d/%04d", dia, mes, ano);
    }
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
}

public class q4 {
    public static void main(String[] args) throws Exception {
        Veiculo[] todos = LeitorCsv.ler("/tmp/veiculos.csv");
        Veiculo[] selecionados = new Veiculo[501];
        int qtdVeiculos = 0;
        Scanner entrada = new Scanner(System.in);

        int id = entrada.nextInt();
        while (id != -1) {
            int pos = 0;
            while (pos < 500 && todos[pos].getId() != id) {
                pos++;
            }
            if (pos < 500) {
                qtdVeiculos++;
                selecionados[qtdVeiculos] = todos[pos];
            }
            id = entrada.nextInt();
        }
        entrada.close();

        heapsortParcial(selecionados, qtdVeiculos, 10);

        int quantidade = 10;
        if (qtdVeiculos < 10) {
            quantidade = qtdVeiculos;
        }
        for (int i = 1; i <= quantidade; i++) {
            System.out.println(selecionados[i].format());
        }
    }

    static int comparar(Veiculo a, Veiculo b) {
        int resp;
        if (a.getCo2() < b.getCo2()) {
            resp = -1;
        } else if (a.getCo2() > b.getCo2()) {
            resp = 1;
        } else {
            resp = a.getTransmissao().compareTo(b.getTransmissao());
        }
        return resp;
    }

    static void heapsortParcial(Veiculo[] array, int n, int k) {
        int limite = k;
        if (n < k) {
            limite = n;
        }
        for (int tam = 2; tam <= limite; tam++) {
            construir(array, tam);
        }
        for (int i = limite + 1; i <= n; i++) {
            if (comparar(array[i], array[1]) < 0) {
                swap(array, i, 1);
                reconstruir(array, limite);
            }
        }
        int tam = limite;
        while (tam > 1) {
            swap(array, 1, tam--);
            reconstruir(array, tam);
        }
    }

    static void construir(Veiculo[] array, int tam) {
        for (int i = tam; i > 1 && comparar(array[i], array[i / 2]) > 0; i = i / 2) {
            swap(array, i, i / 2);
        }
    }

    static void reconstruir(Veiculo[] array, int tam) {
        int i = 1;
        while (hasFilho(i, tam) == true) {
            int filho = getMaiorFilho(array, i, tam);
            if (comparar(array[i], array[filho]) < 0) {
                swap(array, i, filho);
                i = filho;
            } else {
                i = tam;
            }
        }
    }

    static void swap(Veiculo[] array, int i, int j) {
        Veiculo tmp = array[i];
        array[i] = array[j];
        array[j] = tmp;
    }

    static boolean hasFilho(int i, int tam) {
        return (i <= tam / 2);
    }

    static int getMaiorFilho(Veiculo[] array, int i, int tam) {
        int filho;
        if (2 * i == tam || comparar(array[2 * i], array[2 * i + 1]) >= 0) {
            filho = 2 * i;
        } else {
            filho = 2 * i + 1;
        }
        return filho;
    }
}
