//Escribe un programa que lea de la entrada estándar un vector 
//de números y muestre en la salida estándar los números del 
//vector con sus índices asociados.

#include <iostream>

using namespace std;

int main(){
	 
int numeros[100], n;

cout<<"Numero de elementos de la matriz: "<<flush;
cin>>n;

for(int i=0; i<n; i++){
	cout<<"* Digite un numero: "<<flush;
	cin>>numeros[i]; 
	cout<<endl;  //guardamos todos los elementos en el vector
}

for(int i=0; i<n; i++){    //vamos a mostrar los elemntos con sus inices
    	
	cout<<"El elemento ["<<i<<"] = "<<numeros[i]<<endl;
}
	return 0;
}

