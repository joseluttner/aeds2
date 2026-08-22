
class Selecao extends Geracao{
	public: Selecao(){
		super();
	}
	public Selecao(int tamanho){
		super (tamanho);
	}
	public void sort(){
	
	for(int i=0;i<n-1;i++){
		int menor = i;
		for(int j=i+1;j<n;j++){
			if (array[j]<array[menor]){
			menor=j;
			}
		swap(i,menor)
			}
		}
	
	}
}
