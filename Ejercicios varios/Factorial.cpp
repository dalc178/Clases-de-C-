//programa que haga 1*2*3*4*...n
// 2!= 2*1

#include <iostream>

using namespace std;

int main(){
	int factorial= 1, n;	
	
	cout<<"Digite un numero : "<<flush; cin>> n;
	
	for (int i=1; i<=n; i++){
		
		factorial = factorial * i;
	}
	
	cout<<"El factorial de "<<n<<" es: "<<factorial<<endl;
	
	return 0;

}
