
	//Diseña un progrma que extraiga los 4 bits mas significativos 
	
#include <iostream>
#include <bitset> // Para mostrar los bits

using namespace std;

int main() {
    unsigned int valor;

    cout << "Ingrese un valor entero (0-255): ";
    cin >> valor;

    // Paso 1: desplazar a la derecha (suponiendo 8 bits)
    unsigned int msb = valor >> 4;

    // Paso 2: aplicar máscara para asegurar solo 4 bits
    msb = msb & 0b00001111 ; // 0x0F = 00001111 en binario

    // Mostrar resultados
    cout << "Valor original en binario: " << bitset<8>(valor) << endl;
    cout << "Los 4 bits más significativos: " << bitset<8>(msb) << endl;
    cout << "En decimal: " << msb << endl;
    cout << "En hexadecimal: " << hex << msb << endl;

    
    
    
	
	return 0;
}
