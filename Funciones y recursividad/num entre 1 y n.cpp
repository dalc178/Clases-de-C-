//Escribir un procedimiento recursivo que escriba los números entre 1 y n

#include <iostream>

using namespace std;

void ImprimirAscendente(int n){
	//necesitamos que el primer valor que entre sea n, porque en la pila se invierte 
	if(n==0){
		return;
	}else{
		ImprimirAscendente(n-1);
		cout<<n<<" "<<flush;
	}
	
}

int main() {

int n;
cout<<"Dame un numero: "<<flush;
cin>>n;

ImprimirAscendente(n);

return 0;
}
