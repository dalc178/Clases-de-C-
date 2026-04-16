//Devolver valores multiples
//sumar y multiplicar 2 numeros

#include <iostream>

using namespace std;

void calcular(int n1,int n2, int& suma, int& pro){
	
	suma= n1 + n2;
	pro= n1 * n2;
}

int main(){
	
	int n1, n2, suma=0, pro=0;
	
	cout<<"Digite dos numeros: "<<endl;
	cin>>n1>>n2;
	
	calcular(n1,n2,suma,pro);
	
	cout<<"suma: "<<suma<<endl;
	cout<<"Producto :"<<pro<<endl;
	cout<<n1<<n2;
	return 0;
}
