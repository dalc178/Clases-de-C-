// sumar dentro de un rango= Escriba un programa que lea valores enteros  hasta que e instroduzca un valor ene el rango de [20-30]
// o se introdusca el valor 0. El programa debe entregar la suma de los valores mayores a 0 introducidOS

#include <iostream>

using namespace std;

int main() {
	
	int numero, suma=0;
	
	do{
	    cout<<"ingrese un numero"<<endl;
	    cin>> numero;
	    
	    if(numero>0){
		
	    suma= suma + numero;	}
	
	}while ( ((numero<20) || (numero>30)) && (numero !=0));
	
	
         
         cout<<"la suma de los valores mayores a 0 es : "<< suma<<endl;
         
	
	return 0;
}




