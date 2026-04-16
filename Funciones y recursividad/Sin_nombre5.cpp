#include <iostream>

using namespace std;

int main() {
    // 1. Declaraci?n e Inicializaci?n de un Arreglo
    int numeros[5]; // Declara un arreglo de 5 enteros (sin inicializar)

    // Inicializaci?n individual por ?ndice
    numeros[0] = 10;
    numeros[1] = 25;
    numeros[2] = 5;
    numeros[3] = 40;
    numeros[4] = 15;

    cout << "Arreglo inicial:" << endl;
    for (size_t i = 0; i < sizeof(numeros) / sizeof(numeros[0]); ++i) {
        cout << "numeros[" << i << "] = " << numeros[i] << endl;
    }

    cout << "\n--- Operaciones ---" << endl;

    // 2. Acceso a un Elemento
    int primerElemento = numeros[0];
    cout << "El primer elemento del arreglo es: " << primerElemento << endl;

    // 3. Modificaci?n de un Elemento
    numeros[2] = 100; // Cambiamos el valor del elemento en el Indice 2
    cout << "El arreglo despues de la modificacion en el Indice 2:" << endl;
    for (size_t i = 0; i < sizeof(numeros) / sizeof(numeros[0]); ++i) {
        cout << "numeros[" << i << "] = " << numeros[i] << endl;
    }

    // 4. Recorrido del Arreglo para Sumar sus Elementos
    int suma = 0;
    for (size_t i = 0; i < sizeof(numeros) / sizeof(numeros[0]); ++i) {
        suma += numeros[i];
    }
    cout << "\nLa suma de todos los elementos del arreglo es: " << suma << endl;

    // 5. Recorrido del Arreglo para Encontrar el Maximo
    int maximo = numeros[0]; // Asumimos que el primer elemento es el maximo inicial
    for (size_t i = 1; i < sizeof(numeros) / sizeof(numeros[0]); ++i) {
        if (numeros[i] > maximo) {
            maximo = numeros[i];
        }
    }
    cout << "El valor maximo en el arreglo es: " << maximo << endl;

    return 0;
}












