
//Escriba un programa que pida al usuario escribir dos n�meros, que obtenga los dos
//n�meros por parte del usuario, y que imprime la suma, el producto, la diferencia, el
//cociente y el residuo de los dos n�meros. 

#include <iostream>

using namespace std;

int main() {
	
	int a=0,b=0;
	
	cout<<"Ingrese el primer digito: "<<endl;
	cin>>a;
	cout<<"Ingrese el segundo digito: "<<endl;
	cin>>b;
	
	float suma = a + b;
	float resta = a - b; 
	float producto = a * b;
	
	cout<<"suma: "<<suma<<endl;
	cout<<"resta: "<<resta<<endl;
	cout<<"producto: "<<producto<<endl;
	
	
	if(b==0){
		cout<<"error de division por 0, ingrese otro valor distinto de 0 para a division porfavor."<<endl;
	}else{
		
		float cociente = a / b;
		int residuo = a % b;
		cout<<"cociente: "<<cociente<<endl;
	    cout<<"residuo: "<<residuo<<endl;
	}
		
	
	
	
	return 0;
}




















