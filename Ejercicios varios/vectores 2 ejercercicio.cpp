// Escriba un programa que lea de la entrada estandar un  vector de numeros y muestre en la salida estandar los numeros 
//del vector con sus indices asociados 

#include <iostream>
			
using namespace std;

int main(){
	
	int numero[100];
	int n;
	
	cout<<"Ingrese el numero de elementos: "<<endl;
	cin>> n;
	
	for(int i=0; i<n; i++){
		
	   cout<<"Digite un numero: "<<endl;
	   cin>>numero[i];         //todos los numeros del vector 
	   
	}
    
	for(int i=0; i<n; i++){
		 
	    cout<<i<<" = "<<numero[i]<<endl;
	}
	
	
	return 0;
	
	}
	
	
	
	
