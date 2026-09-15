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
		private double cilindrada;
		private String transmissao;
		private String tracao;
		private double consumoCidade;
		private double consumoEstrada;
		private float co2;
		private boolean turbo;
		private Data dataRegistro;
	
		
		public int getId(){return id;}
		public String getMarca(){return marca;}
		public String getModelo(){return modelo;}
		public int getAno(){return ano;}
		public String getCategoria(){return categoria;}
		public String[] getCombustivel(){return combustivel;}
		public int getCilindros(){return cilindros;}
		public double getCilindrada(){return cilindrada;}
		public String getTransmissao(){return transmissao;}
		public String getTracao(){return tracao;}
		public double getConsumoCidade(){return consumoCidade;}
		public double getConsumoEstrada(){return consumoEstrada;}
		public float getCo2(){return co2;}
		public boolean getTurbo(){return turbo;}
		public Data getDataRegistro(){return dataRegistro;}

			
		public static Veiculo(){
			this.id=0;
			this.marca=" ";
			this.modelo= " ";
			this.ano=0;
			this.categoria=" ";
			this.combustivel=new String[0];
			this.cilindros=0;
			this.transmissao=" ";	
			this.tracao=" ";
			this.consumoCidade=0;
			this.consumoEstrada=0
			this.co2=0;
			this.turbo=false;
			this.dataRegistro= new Data()
		}

		Veiculo(id , marca , modelo , ano , categoria , combustivel , cilindros , cilindrada , transmissao , tracao , consumoCidade , consumoEstrada , co2 , turbo , dataRegistro){
			this.id=id;
			this.marca=marca;
			this.modelo=modelo;
			this.ano=ano;
			this.categoria=categoria;
			this.combustivel=combustivel;
			this.cilindros=cilindros;
			this.transmissao=transmissao;	
			this.tracao=tracao;
			this.consumoCidade=consumoCidade;
			this.consumoEstrada=consumoEstrada;
			this.co2=co2;
			this.turbo=turbo;
			this.dataRegistro=dataregistro;

		}
		
		
		
		public Veiculo parseVeiculo(String s){
		




		
		return new Veiculo(id , marca , modelo , ano , categoria , combustivel , cilindros , cilindrada , transmissao , tracao , consumoCidade , consumoEstrada , co2 , turbo , dataRegistro);
		}
		public String format(){
			return String.format("[%d ## %s ## %s ## %d ## %s ## [%s] ## %d ## %.1f ## %s ## %s ## %.2f ## %.2f ## %.1f ## %b ## %s]",id,marca,modelo,ano,categoria,combustivel,cilindros,cilindrada,transmissao,tracao,consumoCidade,consumoEstrada,co2,turbo,dataRegistro.format())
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

		public int getAno(){
			return ano;
		}
		public int getMes(){
			return mes;
		}
		public int getDia(){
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
		return	String.format("%02d/%02d/%04d",ano, mes,dia);
		}
		
	}
	
	
	
	
	
	


