#include <iostream>
#include <limits> // Para std::numeric_limits

const int TAMANO_COLA = 5;
int cola[TAMANO_COLA];
int frente = 0;
int final = -1; // Inicializamos 'final' a -1 para una cola vacia
int elementos = 0;

bool estaLlena() {
    return elementos == TAMANO_COLA;
}

bool estaVacia() {
    return elementos == 0;
}

void encolar(int valor) {
    if (estaLlena()) {
        std::cout << "Cola llena, no se puede encolar.\n"<<std::endl;
        return;
    }
    final = (final + 1) % TAMANO_COLA; // 'final' avanza a la siguiente posición
    cola[final] = valor;             // Encolar en la nueva posición de 'final'
    elementos++;
    std::cout << "Elemento " << valor << " encolado.\n";
}

void desencolar() {
    if (estaVacia()) {
        std::cout << "Cola vacia, no se puede desencolar.\n";
        return;
    }
    std::cout << "Elemento " << cola[frente] << " desencolado.\n";
    cola[frente] = 0; // Se coloca el elemento a cero (opcional)
    frente = (frente + 1) % TAMANO_COLA; // 'frente' avanza
    elementos--;
}

void verCola() {
    if (estaVacia()) {
        std::cout << "La cola esta vacia.\n";
        return;
    }
    std::cout << "Elementos en la cola:\n";
    std::cout << "Indice: ";
    for (int i = 0; i < elementos; ++i) {
        std::cout << (frente + i) % TAMANO_COLA << (i == elementos - 1 ? " " : "     ");
    }
    std::cout << std::endl;
    std::cout << "Valor:  ";
    for (int i = 0; i < elementos; ++i) {
        std::cout << cola[(frente + i) % TAMANO_COLA] << (i == elementos - 1 ? " " : " <- ");
    }
    std::cout << std::endl;
}

void mostrarEstado() {
    std::cout << "Estado de la Cola:\n";
    std::cout << "  Frente: " << frente << std::endl;
    std::cout << "  Final:  " << final << std::endl;
    std::cout << "  Elementos: " << elementos << std::endl;
    
}

int main() {
    int opcion;

    do {
        mostrarEstado();

        std::cout << "\n--- Menu de la Cola (Arreglo Circular - Final Apunta al ultimo) ---" << std::endl;
        std::cout << "1. Encolar elemento" << std::endl;
        std::cout << "2. Desencolar elemento" << std::endl;
        std::cout << "3. Ver cola" << std::endl;
        std::cout << "4. Salir" << std::endl;
        std::cout << "Elige una opcion: ";
        std::cin >> opcion;

        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');

        switch (opcion) {
            case 1: {
                int valor;
                std::cout << "Introduce el elemento a encolar: ";
                std::cin >> valor;
                encolar(valor);
                break;
            }
            case 2:
                desencolar();
                break;
            case 3:
                verCola();
                break;
            case 4:
                std::cout << "Saliendo del programa!!" << std::endl;
                break;
            default:
                std::cout << "Opcion invalida. Por favor, intenta de nuevo.\n";
        }
    } while (opcion != 4);

    return 0;
}
