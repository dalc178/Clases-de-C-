#include <iostream>
#include <iomanip> // Para setw manipulador de flujo que establece el ancho campo para la 
				   // siguiente operacion de salida.
				   
using namespace std;				   
int main() {
    // Definician de la matriz
    const int FILAS = 3;
    const int COLUMNAS = 4;
    int matriz[FILAS][COLUMNAS] = {
        {9, 2, 7, 1},
        {5, 8, 3, 6},
        {4, 0, 10, 2}
    };

    cout << "Matriz original:" << endl;
    for (int i = 0; i < FILAS; ++i) {
        for (int j = 0; j < COLUMNAS; ++j) {
            cout << setw(4) << matriz[i][j];
        }
        cout << endl;
    }

    // Ordenar cada fila de la matriz
    for (int i = 0; i < FILAS; ++i) { // Itera sobre cada fila
        // Aplica el algoritmo de ordenamiento de burbuja a la fila actual
        for (int j = 0; j < COLUMNAS - 1; ++j) { // Bucle para las pasadas
            for (int k = 0; k < COLUMNAS - 1 - j; ++k) { // Bucle para las comparaciones e intercambios
                if (matriz[i][k] > matriz[i][k + 1]) {
                    // Intercambia los elementos si estan en el orden incorrecto
                    int temp = matriz[i][k];
                    matriz[i][k] = matriz[i][k + 1];
                    matriz[i][k + 1] = temp;
                }
            }
        }
    }

    cout << "\nMatriz ordenada por filas:" << std::endl;
    for (int i = 0; i < FILAS; ++i) {
        for (int j = 0; j < COLUMNAS; ++j) {
            cout << setw(4) << matriz[i][j];
        }
        cout << endl;
    }
	
	//Podrias agrgra mas funciones a este peque;o programa como sumar todos los elementos de la matriz
	// asi como el maximo el minimo, el promedio de valores, entre otros..!


    return 0;
}
