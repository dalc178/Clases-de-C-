//Paso por referencia

#include <iostream>

using namespace std;

void cambio(int x, int y){        //sin el & me da los mismos datos pero con el me da el nuevo valor
	cout<<"Valor de A: "<<x<<endl;
	cout<<"Valor de B: "<<y<<endl;
	cout<<endl;
	x=100;
	y=200;
	
	cout<<"Nuevo valor de X: "<<x<<endl;
	cout<<"Nuevo valor de Y: "<<y<<endl;
		cout<<endl;
}
int main(){
	
	int a=10, b=20;
	
	cambio(a,b);
	
	cout<<"Nuevo valor de A: "<<a<<endl;
	cout<<"Nuevo valor de B: "<<b<<endl;
	
	return 0;
}
