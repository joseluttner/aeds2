
import java.util.Scanner;
public class  Ciframento{

public static void main(String[] args) {
    Scanner ent = new Scanner(System.in);
    String entrada = ent.nextLine();
    while (!(entrada.equals("FIM"))) {
        int n = entrada.length();
   	String saida = cifrar(entrada,n);   
    	System.out.println(saida);
    	entrada = ent.nextLine();
    }
    ent.close();
}

/*
O metodo main, cria um objeto do tipo scanner para ler a
entrada de dados, conta a quantidade de caracteres a serem
cifrados usando a funcao length, chama a funcao cifrar e imprime 
a saida de dados enquanto nao encontra a sequencia "FIM"
*/
public static String cifrar(String s,int n) {
        String saida = "";
    for(int i =0;i<n;i++){
    saida= saida + (char)(s.charAt(i)+3);

}
return saida;
}
/*
O metodo cifrar recebe uma string e o seu tamnaho, e depois roda um loop
que percorre a string caracter a caracter substituindo pelo seu equivalente
na tabela ascii 3 caracteres a frente
*/
}
