//Escriba una función recursiva que calcule un número elevado a una potencia entera mayor o igual que cero: x^y.
#include <iostream>
#include <conio.h>

using namespace std;

int potencia(int x,int y){
	int pot;
	if(y==1){
	pot=x;
	}else{
		pot = x * potencia(x, y-1); 
	}
	
	return pot;
}

int main (){
	
	int n=2, m=3;
	cout<<potencia(n,m);
	getch();
	return 0;
}
