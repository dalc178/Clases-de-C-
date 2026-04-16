#include <iostream>
#include <limits> // Para std::numeric_limits

const int TAMANO_PILA = 5;
int pila[TAMANO_PILA];
int tope = -1; // Inicialmente la pila está vacía, el tope es -1

bool estaVacia() {
    return tope == -1;
}

bool estaLlena() {
    return tope == TAMANO_PILA - 1;
}

void apilar(int elemento) {
    if (estaLlena()) {
        std::cout << "Pila llena! No se puede apilar el elemento " << elemento << std::endl;
    } else {
        tope++;
        pila[tope] = elemento;
        std::cout << "Indice del tope: " << tope << std::endl;
        std::cout << "Elemento " << elemento << " apilado." << std::endl;
    }
}

void desapilar() {
    if (estaVacia()) {
        std::cout << "Pila vacia! No se puede desapilar." << std::endl;
    } else {
        int elementoDesapilado = pila[tope];
        tope--;
        std::cout << "Indice del tope: " << tope << std::endl;
        std::cout << "Elemento " << elementoDesapilado << " desapilado." << std::endl;
        
    }
}

void verPila() {
    if (estaVacia()) {
        std::cout << "La pila esta vacia." << std::endl;
        return;
    }
    std::cout << "Elementos en la pila (tope -> base):" << std::endl;
    std::cout << "Indice del tope: " << tope << std::endl;
	for (int i = tope; i >= 0; --i) {
        std::cout << pila[i] << std::endl;
    }
}

void mostrarTope() {
    if (!estaVacia()) {
        std::cout << "El tope de la pila es: " << pila[tope] << std::endl;
    } else {
        std::cout << "La pila esta vacia, no hay tope." << std::endl;
    }
}

int main() {
    int opcion;

    do {
        std::cout << "\n--- Menu de la Pila ---" << std::endl;
        std::cout << "1. Apilar elemento" << std::endl;
        std::cout << "2. Desapilar elemento" << std::endl;
        std::cout << "3. Ver pila" << std::endl;
        std::cout << "4. Ver tope" << std::endl;
        std::cout << "5. Salir" << std::endl;
        std::cout << "Elige una opcion: ";
        std::cin >> opcion;

        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');

        switch (opcion) {
            case 1: {
                int elemento;
                std::cout << "Introduce el elemento a apilar: ";
                std::cin >> elemento;
                apilar(elemento);
                break;
            }
            case 2:
                desapilar();
                break;
            case 3:
                verPila();
                break;
            case 4:
                mostrarTope();
                break;
            case 5:
                std::cout << "Saliendo del programa!!" << std::endl;
                break;
            default:
                std::cout << "Opción invalida. Por favor, intenta de nuevo." << std::endl;
        }
    } while (opcion != 5);

    return 0;
}
