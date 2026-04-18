/*Escriba una funcion nombrada funpot() que eleve un numero 
entero que se le transmita a una potencia en numero entero 
positivo y despliegue el resultado. El numero entero positivo 
debera ser el segundo valor transmitido a la funcion.
*/
#include <iostream>

using namespace std;

int base, expo; //de tipo global

void PedirDatos(){
	cout<<"Digite la base: "<<flush;
	cin>>base;
	cout<<"Digite el exponente: "<<flush;
	cin>>expo;
}

void funpot(int n , int m){
	                        
	long resul= 1;            //long es un entero int pero mas grande de 64bits / 2 a la 3= 2*2*2
	                            
	for(int i=1 ;i<=m ;i++){
		resul= resul * n;
	}   
	        
	cout<<"El resultado es: "<<resul<<endl;
}

int main(){
	
	PedirDatos();
	funpot(base,expo);
	
	return 0;
}
