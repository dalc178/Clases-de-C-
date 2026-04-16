/* Escriba una función llamada mult() que acepte dos números en punto flotante como parámetros, 
 multiplique estos dos números y despliegue el resultado.*/
 #include <iostream>
 
 using namespace std;
   float n, m;
 
 void mult(float x, float y){ //void porque despliega el resultado
 	
     float multiplicar = x * y;
     cout<<multiplicar<<endl;
 }
 void PedirDatos(){
 	//float n, m;  Es incorrecto porque el nivel de alacance, seria loca n la funcion por eso se hace de forma global
	cout<<"Digite dos numeros: "<<flush;
 	cin>>n>>m;
 }

 int main() {
    
    PedirDatos();
 	mult(n,m);
 	
 	return 0;
 }
