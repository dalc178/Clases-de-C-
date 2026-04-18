#include <iostream>
#include <math.h>
#include <iomanip>
using namespace std;
/*
int saludar() {
    cout << "Hola, Daniel!" << endl;

void contador(){
    static int c = 0;  // local con contexto global
    c++;
    cout << c << endl;
}
*/
int main(){ 

//entero

/*int entero = 20;
cout<< entero;
-------------------------------------------
//flotante oadmite decimales

float flotante = 2.2345678;
cout<< "\n";
cout<< flotante;

---------------------------------------------
int x=20, y=10;

x*=y;
cout<<x;
--------------------------------------------

//REALIZAR UN PROGRAMA QUE CALCULE EL INDICE DE MASA CORPORAL

float peso=0,altura=0;

cout<<"calculadora de IMC"<<endl<<endl;

cout<<"ingrese el peso en kg"<<endl;
cin>> peso;
cout<<"ingrses la altura en metros"<<endl;
cin>>altura;

double resultado = peso / (altura*altura);   //otra forma era con pow(altura,2);

cout<<"su imc es:"<<setprecision(4)<<resultado <<endl;

----------------------------------------------------------------------------------------
OPERADORES LOGICOS (BOOLEANO)

int a=10,b=20,c=30,d=40 ;

bool resultado;

resultado= !(a<b || b>c) ;

cout<<resultado;
---------------------------------------------------------

//ESTRUCTURAS DE CONTROL IF ELSE


int a, b;

cin>>a;
cin>>b;

if(a<b) {
	
	cout<<a<<" es menor que "<<b<<endl;
	
} else {
	cout<<b<<" es menor que "<<a<<endl;
}

------------------------------------------------------------



// CICLO WHILE 1-10 y 10-1

int i=1, j=10;

while(i<=10) {
	
	cout<<i<<endl;
	i++;
}

cout<<"\n";

while(j>=1){
	cout<<j<<endl;
	j--;
}

----------------------------------------------------

int i=1, j=10;
do {
	cout<<i<<endl;
	i++;
} while(i<=10);

cout<<"\n";

do {
	cout<<j<<endl;
	j--;
} while(j>=1);

--------------------------------------------------------

*/
//bucle for 

for(int i=10;i>=1; i--){
	
	cout<<i<<endl;
}

//---------------------------------------------
/*


//VARIABLE LOCAL CON CONTEXTO GLOBAL
    contador(); // imprime 1
    contador(); // imprime 2
    contador(); // imprime 3

----------------------------------------------------


   saludar();
*/

  return 0;
}