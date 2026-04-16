#include <iostream>

const int FILAS = 3;
const int COLUMNAS = 3;

// funcion que recorre la matriz y suma sus elementos 
int sumarMatriz(int matriz[FILAS][COLUMNAS]) {
    int suma = 0;
    for (int i = 0; i < FILAS; ++i) {
        for (int j = 0; j < COLUMNAS; ++j) {
            suma += matriz[i][j];
        }
    }
    return suma;
}

int main() {
    int matriz[FILAS][COLUMNAS] = {
        {1, 2, 3},
        {4, 5, 6},
        {7, 8, 9}
    };

    std::cout << "La suma de todos los elementos es: " << sumarMatriz(matriz) << std::endl;
    return 0;
}
