import java.util.Scanner;

public class Soma {
    static int soma(int digitos){
        if(digitos < 0){
            digitos = -digitos;
        }
        if(digitos <= 9){
            return digitos;
        }
        return digitos % 10 + soma(digitos / 10);
    }//A funcao soma recebe os digitos a serem somados da main.Dai ela inverte o sinalcaso receba um numero negativo
    //O caso da base da recursao e quando o valor passado pela main e menor que 9, logo a soma seria = digitos.Se nao, a funcao pega o resto da
    //dviisao por 10 de digitos, e soma com digitos/10.
    //exemplo: 643-> 643%10=3+ 64%10 = 4 + 6%10= 6 => 3+4+6=13
    //
    public static void main(String[] args){
        Scanner scanner = new Scanner(System.in);
        while(scanner.hasNextInt()){
            int num = scanner.nextInt();
            int total = soma(num);
            System.out.println(total);
        }
    }// a main cria um objeto do tipo scanner, e cria um while que roda enquanto ha numeros para serem lidos do teclado.
    // o while chama a funcao soma e imprime a saida.
}
