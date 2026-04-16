//Intercambiar el valor de dos variables usando el paso por referencia

#include <iostream>

using namespace std;


void intercam(int& cambio, float& inver){
	
	float aux= cambio;
	cambio= inver;
	inver= aux;
}

int main(){
	
	int a= 33;
	float b=3.15;
	
	cout<<"A vale: "<<a<<", y B vale: "<<b<<endl;
	
	intercam(a,b);
	
	cout<<"El nuevo valor de A es: "<<a<<endl;
	cout<<"El nuevo valor de B es: "<<b<<endl;
	
	return 0;
}
