#include <iostream>
#include <conio.h>
using namespace std;

int suma(int n){
	if(n==1){
	   n=1;
	}else{
		n= n + suma(n-1);
	}
	return n;
}

int main(){
	
	int n=5;
	cout<<suma(n);
	
	getch();
	return 0;
}
