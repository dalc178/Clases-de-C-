//Sacar el valor absoluto de un numero: siemore positivo (n * -1)
#include <iostream>

using namespace std;

template <class tipoDato> //plantilla de funcion
void Absoluto(tipoDato n){ //void no retorna nada
	if (n<0){
	n = n * -1;	
	}
cout<<"El valor absoluto es: "<<n<<endl;	//aca ya se muestra por pantalla, no hace falta que lo hagas en el main
}

int main(){
	
	int n1;
	cout<<"Digite su numero: "<<flush;
	cin>>n1;
	
	Absoluto(n1); 
	return 0;
}
