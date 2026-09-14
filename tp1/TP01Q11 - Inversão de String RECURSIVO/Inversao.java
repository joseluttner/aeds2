import java.util.Scanner;

public class Inversao {

    // Copia a String pra dentro de um vetor char[], caractere por caractere
    public static void copia(String s, char[] v, int i) {
        if (i < s.length()) {
            v[i] = s.charAt(i);
            copia(s, v, i + 1);
        }
    }//copia os elementos da string para um vetor de caracteres ja que a string e imutavel em java.

    // Troca os caracteres do vetor, de fora pra dentro, usando temp
    public static void troca(char[] v, int i, int j) {
        if (i < j) {
            char temp = v[i];
            v[i] = v[j];
            v[j] = temp;
            troca(v, i + 1, j - 1);
        }//vai trocando os elementos ate a metade do vetor.
    }

        public static void inversao(Scanner leitor, String linha) {
        if (!linha.equals("FIM")) {
            char[] v = new char[linha.length()];
            copia(linha, v, 0);
            troca(v, 0, v.length - 1);
            System.out.println(new String(v));

            inversao(leitor, leitor.nextLine());
        }
    }//a funcao inversao le linha linha por linha ate FIM e copia os caracteres da string e os inverte no vetor de caracteres

    public static void main(String[] args) {
        Scanner leitor = new Scanner(System.in);
        inversao(leitor, leitor.nextLine());
    }
}
