public class Modelagem
{

	public static void main(String [] args)
	{
	
	
	}
}
	
	class Veiculo{
		private int id;
		private String marca;
		private String modelo;
		private int ano;
		private String categoria;
		private String[]  combustivel;
		private int cilindros;
		private float cilindrada;
		private String transmissao;
		private String tracao;
		private float consumoCidade;
		private float consumoEstrada;
		private float co2;
		private boolean turbo;
		private Data dataRegistro;
	
		public format(){
			
		
		}
	
	}


	class Data{
		private	int ano;
		private int mes;
		private int dia;
		
		public Data(){
			ano = 1;
			mes = 1;
			dia = 1;	
		}
		public Data(int ano, int mes, int dia){
			this.ano = ano;
			this.mes = mes;
			this.dia = dia;	
		}

		int getAno(){
			return ano;
		}
		int getMes(){
			return mes;
		}
		int getDia(){
			return dia;
		}
		

		public static Data parseData(String s){
			String[] dataNumeros =	s.split("-");
			int ano = Integer.parseInt(dataNumeros[0]);			
			int mes = Integer.parseInt(dataNumeros[1]);	
			int dia = Integer.parseInt(dataNumeros[2]);
			return new Data(ano, mes , dia);
		}
		public String format(){
		return	String.format("%04d/%02d/%02d",ano, mes,dia);
		}
		
	}
	
	
	
	
	
	


