
#include <iostream>
#include <math.h>
			
using namespace std;

int main(){
	int n, suma= 0, elevado=0;
	
	cout<<"Digite el numero de vese que se sumara : ";
	cin>>n;
	
	for(int i=1; i<=n; i++){
		
		elevado = pow(2,i);
		suma = suma + elevado;
		
	}

     cout<<"la suma de los numeros es : "<<suma<<endl;

	return 0;
	}
