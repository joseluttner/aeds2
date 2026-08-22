#include <stdio.h>
int parimpar(int x){
	if(x%2==0){
		return 0;
	}else{
		return 1;
	}
}


int main(){
	int n;
	scanf("%d",&n);
	for(int i=0;i<n;i++){
	int x;
	scanf("%d",&x);
	if(parimpar(x)==0){
		printf("PAR\n");
	}
	else{
		printf("IMPAR\n");
			}
	}




}
