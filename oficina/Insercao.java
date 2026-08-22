class Insercao extends Geracao{
	public Insercao(){
		super();
	}
	public Insercao(int tamanho){
		super(tamanho);
	}
	public void sort(){
		int temp;
		for(int i =1; i<n-1; i++){
			int j=i-1;		
			temp = array[i];
			while(j>=0 && temp<array[j]){
			array[j]=array[j-1];
			j--;
			}
			array[j+1]=temp;	
	
	
	
	}	













}
