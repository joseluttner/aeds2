import java.util.Scanner;



public class Is{    
    

    public static void main(String[] args){
    Scanner ent = new Scanner(System.in);
    String entrada = ent.nextLine();
    while (!(entrada.equals("FIM"))) {
        int n = entrada.length();

        String x1;
        if(vogais(entrada, n)){
            x1 = "SIM";
        } else {
            x1 = "NAO";
        }

        String x2;
        if(consoantes(entrada, n)){
            x2 = "SIM";
        } else {
            x2 = "NAO";
        }

        String x3;
        if(inteiro(entrada, n)){
            x3 = "SIM";
        } else {
            x3 = "NAO";
        }

        String x4;
        if(reais(entrada, n)){
            x4 = "SIM";
        } else {
            x4 = "NAO";
        }

        System.out.println(x1 + " " + x2 + " " + x3 + " " + x4);

        entrada = ent.nextLine();
    }
    ent.close();
}
    /* A funcao main e responsavel por criar o objeto do tipo scanner, 
    criar um loop que roda ate encontrar a sequencia"FIM", e que enquanto nao encontra, testa a entrada de dados  
    em todas as funcoes por meio de varios if elses. Assim quando a string for composta somente por vogais, a funcao x1 
    retorna SIM e se tiver algo diferente de vogal a funcao x1 retorna nao.Isso vale para as 4 funcoes.
    */

    public static boolean vogais(String string, int n){
        if(n == 0){
            return false;
        }
        for(int i=0; i<n; i++){
           
                if(!(string.charAt(i)=='A'||string.charAt(i)=='E'||string.charAt(i)=='I'||string.charAt(i)=='O'||string.charAt(i)=='U'||string.charAt(i)=='a'||string.charAt(i)=='e'||string.charAt(i)=='i'||string.charAt(i)=='o'||string.charAt(i)=='u')){
                    return false;
                }
            
        }
        return true;
    }

	/* O metodo da funcao vogais para verificar se a funcao e composta somente por  vogais ou 
    nao funciona verificando se o caracter e diferente de A E I O U. Se o caracter for diferente, 
    significa que e uma consoante, e ai a funcao retorna false. Se todos os caracteres 
    da string passarem por esse teste, significa que nenhum
    	caracter era uma consoante, e portanto todos eram vogais.
    
    */ 

    public static boolean consoantes(String string, int n){
    if(n == 0){
        return false;
    }
    for(int i=0; i<n; i++){
        if(!(string.charAt(i)>='A' && string.charAt(i)<='Z' || (string.charAt(i)>='a' && string.charAt(i)<='z')) 
           || (string.charAt(i)=='A'||string.charAt(i)=='E'||string.charAt(i)=='I'||string.charAt(i)=='O'||string.charAt(i)=='U'||string.charAt(i)=='a'||string.charAt(i)=='e'||string.charAt(i)=='i'||string.charAt(i)=='o'||string.charAt(i)=='u')){
            return false;
        }
    }
    return true;
}
/*
    O metodo da funcao consoantes para verificar se a string e composta somente por consoante ou 
    nao funciona da seguinte forma: O if retorna false ou quando o caracter nao esta entre 'a' e 'z' 
    maiusculo ou minusculo, ou quando o caracter e igual a A E I O U, a e i o u.Assim os unicos caracteres 
    restantes sao consoantes
        
    */ 

    public static boolean inteiro(String string, int n){
        if(n == 0){
            return false;
        }
        for(int i=0; i<n; i++){
            if(!(string.charAt(i)>='0' && string.charAt(i)<='9')){
                return false;
            }
        }
        return true;
    }
    /*
    O metodo da funcao inteiro para verificar se a string e composta por apenas numeros inteiros 
       recebe a string e compara se cada caracter esta entre 0 e 9 na tabela ascii, caso ele nao esteje,
       a funcao retorna false.
     */

    public static boolean reais(String string, int n){
        if(n == 0){
            return false;
        }
        int pontoVirgula = 1;
        for(int i=0; i<n; i++){
            if(string.charAt(i)=='.'||string.charAt(i)==','){
                pontoVirgula--;
            } else if (!(string.charAt(i)>='0' && string.charAt(i)<='9')){
                return false;
            }
        }
        if(pontoVirgula >= 0){
            return true;
        } else {
            return false;
        }
    }
    /* O metodo reais verifica se a string representa um numero real percorrendo cada caractere
   se for ponto ou virgula, decrementa o contador pontoVirgula permitindo no maximo uma
   ocorrencia se nao for ponto ou virgula e tambem nao for digito (0-9), retorna false na hora.
   Ao final se pontoVirgula ainda for >= 0,
   a string e considerada um numero real valido.
*/    
}
