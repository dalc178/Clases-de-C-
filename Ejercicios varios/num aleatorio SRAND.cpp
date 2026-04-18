/*Realice un programa que solicite al usuario que piense un número entero entre el 1 y el 100. 
El programa debe generar un numero aleatorio en ese mismo rango[1-100],e indicarle al usuario 
si el numero que dígito es menor o mayor al numero aleatorio, así hasta que lo adivine. y por 
ultimo mostrarle el numero de intentos que le llevo.

variable = limite_inferior + rand() % (limite_superior + 1 - limite_inferior);
*/

#include <iostream>
#include <time.h> 

using namespace std;

int main(){
    // Se limpiaron espacios invisibles que causan error de compilación
    int numero, dato, contador = 0; 
    
    srand(time(NULL));
    // Simplificamos la fórmula: rand() % 100 genera de 0 a 99, sumamos 1 para 1 a 100
    dato = 1 + rand() % 100; 
    
    do {
        cout << "Ingrese un numero entre 1 y 100: "; 
        cin >> numero;
        
        if (numero > dato) {
            cout << "Ingrese un numero MENOR" << endl;
        } 
        else if (numero < dato) { // Usamos else if porque son excluyentes
            cout << "Ingrese un numero MAYOR" << endl;
        }
        
        contador++;
    } while(numero != dato);

    cout << "\n¡FELICIDADES, ADIVINASTE!" << endl;
    cout << "Numero de intentos: " << contador << endl;
    
    return 0;
}
