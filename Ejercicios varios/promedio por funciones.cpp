//función que calcula el promedio de notas modificando el parámetro. NOtas=suma de notas/ nuemro de materias

#include <iostream>

using namespace std;

float promNotas(int n1,int n2,int n3, float &promedio){
	
	return promedio= (n1 + n2 + n3) / 3.0;
	
}

int main() {
	
	//numero fijo de notas, pq al parecer hacen falta areglos para hacerlo de otra forma 
	//en este caso con 4 notas
	int num1,num2,num3;
	float prom;
	cout<<"1era nota: "<<endl;
	cin>>num1;
	cout<<"2da nota: "<<endl;
	cin>>num2;
	cout<<"3era nota: "<<endl;
	cin>>num3;
	
	promNotas(num1,num2,num3,prom);
	
	cout<<"prom:"<<prom<<endl;
	return 0;
}

