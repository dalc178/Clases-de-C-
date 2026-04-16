#include <iostream>

using namespace std;

int main(){
	
int miMatriz[2][3] = {{10, 20, 30}, {40, 50, 60}};
int numFilas = 2;
int numColumnas = 3;

 for (int i = 0; i < numFilas; i++) {
     for (int j = 0; j < numColumnas; j++) {
          cout << "Elemento en [" << i << "][" << j << "]: " <<
          miMatriz[i][j] << endl;
 }
}
	
	return 0;
}




