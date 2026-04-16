/*Escriba una plantilla de función llamada despliegue() que despliegue el valor del 
argumento único que se le transmite cuando es invocada la función.*/

#include <iostream>

using namespace std;
int n = 10; //global

template <class dato>   //plantilla de funcion
void despliegue(dato x){
	cout<<" El valor es: "<<x<<endl;

}

int main(){
	
	int a = 10;
	float b = 30.40;
	char c= 'A';
	
	despliegue(a);
	despliegue(b);
	despliegue(n);
	despliegue(c);
	return 0;
}
