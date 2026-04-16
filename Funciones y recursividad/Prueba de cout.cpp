#include <iostream>

using namespace std;

int factorial(int n){
	
	if(n==0) {  //caso base
		n=1;
    }else{    // llamada recursiva 
	    n = n * factorial(n - 1);
    }
   return n;
} 

int main(){
	
	int n;
	cout<<"numero= "<<flush;
	cin>>n;
	
    cout<<"factorial= "<<factorial(n);
	
	return 0;
}
