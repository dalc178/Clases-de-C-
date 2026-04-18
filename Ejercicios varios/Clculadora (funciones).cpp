/*
Calculadora para sumar,restar,multiplicar y dividir usando funciones y pasando sus parametros por valor 
*/

#include <iostream>

using namespace std;

int sumar(int a, int b){
	return a + b;
}

int restar(int a, int b){
	return a - b;
}

int multiplicar(int a, int b){
	return a * b;
}

float dividir(int a, int b){
	if(b==0){
		cout<<"error de division por 0"<<endl;
		return 0;
	}else{
		return static_cast<float>(a) / b;
	}
}

int main() {
	
	int x,y;
	
	cout<<"dame un digito"<<endl;
	cin>>x;
	cout<<"dame un 2do digito"<<endl;
	cin>>y;
	
	cout<<"Suma= "<<sumar(x,y)<<endl;
	cout<<"Resta= "<<restar(x,y)<<endl;
    cout<<"Multiplicacion= "<<multiplicar(x,y)<<endl;
	cout<<"Division= "<<dividir(x,y)<<endl;
	
	
	
	return 0;
}
