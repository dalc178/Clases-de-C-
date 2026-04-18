//Suma de elementos de un arreglo
//escriba un programa que defina un vector de numeros y calcula la suma de sus elementos 

#include <iostream>
			
using namespace std;

int main(){
	
	int numero[] = {1, 2, 3, 4, 5};
    int suma=0;
	
	for(int i=0; i<5; i++){
		suma = suma + numero[i];
	}
	
	cout<<"la suma de los elementos del vector es: "<<suma<<endl;
	
	return 0;
	
	}
