//Hacer una matriz de tipo entera de 2 * 2, llenarla de números y luego copiar todo su contenido hacia otra matriz.

#include <iostream>

using namespace std;

int main(){
	
	int matriz[2][2]= {{1,2}, {3,4}};
	int filas=2;
	int columnas=2;
	
	int matriz2[2][2];
	
	//guardar una matriz en otra
	for(int i=0; i<filas; i++){
		for(int j=0; j<columnas; j++){
		matriz2[i][j]= matriz[i][j];	
		}
	}
	
	
	//motrar esa matriz
	for(int i=0; i<filas; i++){
		for(int j=0; j<columnas; j++){
		cout<<"Ahora el elemento en la  posicion ["<<i<<"]["<<j<<"] = "<<matriz2[i][j]<<endl;
		}
	}
	

	return 0;
}
