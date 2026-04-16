//Dada la siguiente serie an=an-1+2n, para n > 0 (para n=0, an=0), diseñar una función recursiva que calcule el término n de la serie. 


#include <iostream>

using namespace std;

int calcularSerie(int n) {
    // PASO 1: El muro de contención (Caso Base)
    if (n == 0) {
        return 0; 
    }

    // PASO 2: La espera (Recursión)
    // Aquí es donde n se queda "congelado". 
    // Si entraste con n=1, aquí se queda esperando el resultado de calcularSerie(0)
    int valorAnterior = calcularSerie(n - 1);

    // PASO 3: El cálculo (Lo que te genera dudas)
    // Cuando el programa llega aquí, es porque ya regresó del nivel de abajo.
    // Si valorAnterior es 0, es porque venimos de n=0. 
    // Pero en ESTE nivel, n sigue valiendo 1.
    int elDobleDeN = 2 * n;
    int resultadoFinal = valorAnterior + elDobleDeN;

    return resultadoFinal;
}
//cuando la función retorna el 0, estamos parados en la llamada donde $n$ vale 1.
int main() {

int n;
cout<<"Dame un numero: "<<flush;
cin>>n;

cout<<calcularSerie(n);

return 0;
}
