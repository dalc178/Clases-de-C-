//Escribir un procedimiento recursivo que escriba los números entre n a 1

#include <iostream>

using namespace std;

void ImprimirDecendente(int n){
	//necesitamos que el primer valor que entre sea n, porque en la pila se invierte 
	if(n==0){
		return;
	}else{
		cout<<n<<" "<<flush;
		ImprimirDecendente(n-1);
	}
	
}

int main() {

int n;
cout<<"Dame un numero: "<<flush;
cin>>n;

ImprimirDecendente(n);

return 0;
}
