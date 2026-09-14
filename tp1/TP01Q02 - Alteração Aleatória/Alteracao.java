import java.util.Scanner;
import java.util.Random;

public class Alteracao{

public static void main(String[] args) {
    Scanner ent = new Scanner(System.in);
    String entrada = ent.nextLine();
    while (!(entrada.equals("FIM"))) {
    String saida = alterar(entrada);   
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
public static String alterar(String s){
	int tam= s.length();
			
	Random gerador= new Random( ) ;
	gerador. setSeed ( 4 ) ;
	char rand = ( ( char ) ('a' + (Math. abs( gerador. nextInt ( ) ) % 26 ) ) ) ;
	char base = ( ( char ) ('a' + (Math. abs( gerador. nextInt ( ) ) % 26 ) ) ) ;
	String saida = "";
	for(int i =0;i<tam;i++){	
	
	if(s.charAt(i)==base){
		saida = saida + rand;
	}else{
		saida = saida + s.charAt(i);
	}

	}

	return(saida);
}
/*
 O metodo alterar, recebe a string de entrada da funcao main e gera dois caracteres aleatorios
 pela funcao rand,  um de base e um de substituicao.Depois percorre um loop e substitui o caracter base pelo 
 caracter rand em todas as suas ocorrencias na string e retorna a string alterada.
 */
}
