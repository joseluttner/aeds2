
import java.util.Scanner;
public class Espelho{
	public static void main(String[] args){
		Scanner scanner = new Scanner(System.in);
		while (scanner.hasNextInt()){		
		int num1 = scanner.nextInt();
		int num2 = scanner.nextInt();
		int dif = num2 - num1;
		for(int i = 0; i <dif+1; i++){
			System.out.printf("%d",num1);
			num1++;
	
		}
		for (int i =0;i<dif+1;i++){
			System.out.printf("%d",num2);
			num2--;
		}
		System.out.printf("%n");

		}
	}
}
