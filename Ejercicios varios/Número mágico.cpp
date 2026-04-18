// variable = limite inferior + rand()%(limite superior +1 - limite inferior)

#include <iostream>
#include <stdlib.h>  //para generar un numero aleatorio, es necesario
#include <time.h>     //tambien se usa para generar el numero aleatorio 
			
using namespace std;

int main(){
	int numero, dato, contador = 0 ;
	
	
	//crear un numero aleatorio
    srand(time(NULL));
    dato = 1 + rand()%(100 +1 - 1);
    
    
    do{
    	
    	cout<<"Ingrese un numero ";
	    cin>> numero;
	
	    if(numero>dato){
	    	
	    	cout<<"\nDigite un numero menor: \n";
		}
		if(numero<dato){
			
			cout<< "\nDigite un numero mayor:\n";
		}
	   
	   contador++;
	    
	}while(numero != dato);
		
	cout<<"Felicidades, ";
	cout<<"numero de intentos : "<<contador<<endl;
	
	
	return 0;
	}
