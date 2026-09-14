import java.util.Scanner;

public class Validacao{
    public static void main(String[] args) {
        Scanner ent = new Scanner(System.in);
        String linha = ent.nextLine();

        while (!linha.equals("FIM")) {
            if (validacao(linha)) {
                System.out.println("SIM");
            } else {
                System.out.println("NAO");
            }
            linha = ent.nextLine();
        }

        ent.close();
    }
/*
A funcao main cria um objeto scanner, le a primeira string e roda o while. Enquanto a string
for diferente de FIM, ela testa a validacao, se der true, imprime Senha valida e se nao Senha invalida. 
o loop fecha lendo denovo a entrada do scanner testando a condicao de parada.
*/
public static boolean validacao(String s){
	int tam = s.length();
	if(tam<8){
		return false;
		}
	int maiusculas=0;
	int special=0;
	int minusculas=0;
	for(int i =0; i<tam;i++){
		
		if (s.charAt(i)>='a' && s.charAt(i)<='z'){
			minusculas++;
		}
		if (s.charAt(i)>='A' && s.charAt(i)<='Z'){
			maiusculas++;
		}
		if (s.charAt(i)>='!' && s.charAt(i)<='/'|| s.charAt(i)>=':' && s.charAt(i)<='@'|| s.charAt(i)>='[' && s.charAt(i)<='`' || s.charAt(i)>='{' && s.charAt(i)<='~'){
			special++;
		}

	}
	if(maiusculas>0 && special>0){
	return true;
	}else{
	return false;
	}
}
/*
 A funcao validacao, primeiro checa se o tamnho da senha e menor do que 8, 
 se for menor que 8 nem testa nada e ja retorna false. Depois a funcao cria um contador
 para minusculas e um para maiusculas e um para especias. Caso apareca uma maiuscula ou minuscula ou um especial na string e incrementado ++
 em seus respectivos contadores. Depois disso a funcao retorna true se os contadores sao >0 e se nao retorna false
 */
}
