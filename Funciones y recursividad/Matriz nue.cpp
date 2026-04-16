//Hacer un programa para rellenar una matriz pidiendo al usuario el número de filas y columnas, 
//Posteriormente mostrar la matriz en pantalla.

#include <iostream>

using namespace std;

int main(){
	
	int filas, columnas;
	int matriz[100][100];
	
	cout<<"Ingrese el numero de filas: "<<endl;
	cin>>filas;
	cout<<"Ingrese el numero de columnas: "<<endl;
	cin>>columnas;
	
	
	//Almacenando elementos en pantalla
	for(int i=0; i<filas; i++){
		for(int j=0; j<columnas; i++){
			cout<<"	Dijite elemento ["<<i<<"]["<<j<<"] = "<<flush;
			cin>>matriz[i][j];
		}
	}
		
		
   //mostrar matriz
   for(int i=0; i<filas; i++){
		for(int j=0; j<columnas; i++){
			cout<<matriz[i][j];
		}
	}
   		
	return 0;
}
