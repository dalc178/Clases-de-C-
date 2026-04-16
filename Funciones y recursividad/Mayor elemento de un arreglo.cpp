//Desarrolle un programa que lea de la entrada estándar un vector de enteros y determine el mayor elemento del vector.
#include <iostream>

using namespace std;

int main(){
	
	int numeros[100], n, mayor=0;
	
	cout<<"Ingrese el tamaño de elementos que desea que tanga su vector: "<<flush;
	cin>>n;
	cout<<endl;
	
	for (int i=0; i<n; i++){
		cout<<"Ingrese un valor: "<<flush;
		cin>>numeros[i];
		
		if(numeros[i]>mayor){
			mayor= numeros[i];
		}
	}
	
	cout<<"El numeros mayor de tu vertor es: "<<mayor<<endl;
	
	return 0;
}
