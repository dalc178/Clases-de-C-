#include <iostream>
#include <limits> // Para std::numeric_limits

const int TAMANO_COLA = 5;
int cola[TAMANO_COLA];
int frente = 0;
int final = 0;
int contador = 0;

bool estaLlena() {
    return final == TAMANO_COLA;
}

bool estaVacia() {
    return contador == 0;
}

void encolar(int elemento) {
    if (estaLlena()) {
        std::cout << "..Cola llena! No se puede encolar el elemento " << elemento << std::endl;
    } else {
        cola[final] = elemento;
        final++;
        contador++;
        std::cout << "Elemento " << elemento << " encolado." << std::endl;
    }
}

void desencolar() {
    if (estaVacia()) {
        std::cout << "Cola vacia! No se puede desencolar." << std::endl;
    } else {
        int elementoDesencolado = cola[frente];
        for (int i = 0; i < final - 1; ++i) {
            cola[i] = cola[i + 1];
        }
        if (contador > 0) {
            final--;
            contador--;
        }
        std::cout << "Elemento " << elementoDesencolado << " desencolado." << std::endl;
    }
}

void verCola() {
    if (estaVacia()) {
        std::cout << "La cola esta vacia." << std::endl;
        return;
    }
    std::cout << "Elementos en la cola:" << std::endl;
    // Mostrar indices
    std::cout << "Indice:  ";
    for (int i = 0; i < contador; ++i) {
        std::cout << i << (i == contador - 1 ? " " : "     ");
    }
    std::cout << std::endl;
    // Mostrar elementos
    std::cout << "Valor:  ";
    for (int i = 0; i < contador; ++i) {
        std::cout << cola[i] << (i == contador - 1 ? "" : " <- ");
    }
    std::cout << std::endl;
}

void mostrarEstado() {
    std::cout << "Estado de la Cola:" << std::endl;
    std::cout << "  Frente: " << frente << std::endl;
    std::cout << "  Final:  " << final << std::endl;
    std::cout << "  Elementos: " << contador << std::endl;
}

int main() {
    int opcion;

    do {
        mostrarEstado(); // Mostrar el estado de la cola antes del menú

        std::cout << "\n--- Menu de la Cola (Con Desplazamiento Ineficiente) ---" << std::endl;
        std::cout << "1. Encolar elemento" << std::endl;
        std::cout << "2. Desencolar elemento" << std::endl;
        std::cout << "3. Ver cola" << std::endl;
        std::cout << "4. Salir" << std::endl;
        std::cout << "Elige una opcion: ";
        std::cin >> opcion;

        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');

        switch (opcion) {
            case 1: {
                int elemento;
                std::cout << "Introduce el elemento a encolar: ";
                std::cin >> elemento;
                encolar(elemento);
                break;
            }
            case 2:
                desencolar();
                break;
            case 3:
                verCola();
                break;
            case 4:
                std::cout << "...Saliendo del programa!!" << std::endl;
                break;
            default:
                std::cout << "Opcion invalida. Por favor, intenta de nuevo." << std::endl;
        }
    } while (opcion != 4);

    return 0;
}
