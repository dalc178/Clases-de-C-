#include <iostream>
#include <cstring> 
#include <limits> 

using namespace std;

struct NodoAccion {
    char tipoAccion[30];     
    char descripcionDetalle[100];
    struct NodoAccion* siguiente; // Puntero al nodo anterior (el de abajo en la pila)
};

// Prototipos de funciones 
void registrarAccion(NodoAccion* &tope);
void deshacerAccion(NodoAccion* &tope);
void mostrarHistorial(NodoAccion* tope);
void verUltimaAccion(NodoAccion* tope);
void liberarMemoria(NodoAccion* &tope);

int main() {
    // Se declara la pila dntro del main
    NodoAccion* pilaHistorial = nullptr; 
    int opcion = 0;

    do {
        cout << "\n--- EDITOR DE TEXTO: SISTEMA DE HISTORIAL ---" << endl;
        cout << "1. Registrar accion (Push)" << endl;
        cout << "2. Deshacer ultima accion (Pop)" << endl;
        cout << "3. Mostrar historial de acciones" << endl;
        cout << "4. Ver ultima accion registrada (Top)" << endl;
        cout << "5. Salir" << endl;
        cout << "Seleccione una opcion: ";
        
        
        while(!(cin >> opcion)){
            cout << "Entrada invalida. Intente de nuevo: ";
            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
        }
        cin.ignore(); // Limpiar el salto de línea del buffer

        switch(opcion) {
            case 1:
                registrarAccion(pilaHistorial);
                break;
            case 2:
                deshacerAccion(pilaHistorial);
                break;
            case 3:
                mostrarHistorial(pilaHistorial);
                break;
            case 4:
                verUltimaAccion(pilaHistorial);
                break;
            case 5:
                cout << "Saliendo del sistema y limpiando memoria..." << endl;
                liberarMemoria(pilaHistorial);
                break;
            default:
                cout << "Opcion no valida. Intente nuevamente." << endl;
        }

    } while (opcion != 5);

    return 0;
}

//Implementación de Funciones

// Operación PUSH: Agrega un elemento a la cima
void registrarAccion(NodoAccion* &tope) {
    // Reservar memoria dinámica para el nuevo nodo
    NodoAccion* nuevoNodo = new NodoAccion();

    // Capturar datos
    cout << "Ingrese tipo de accion (Ej: Escribir): ";
    cin.getline(nuevoNodo->tipoAccion, 30);

    cout << "Ingrese descripcion (Ej: Escribir palabra 'Hola'): ";
    cin.getline(nuevoNodo->descripcionDetalle, 100);

    //El nuevo nodo apunta al que antes era el tope
    nuevoNodo->siguiente = tope;

    //Ahora el nuevo nodo es la cima
    tope = nuevoNodo;

    cout << ">> Accion registrada exitosamente en la pila." << endl;
}

// Operación POP: Elimina el elemento de la cima
void deshacerAccion(NodoAccion* &tope) {
    if (tope == nullptr) {
        cout << ">> Error: La pila esta vacia. No hay nada que deshacer." << endl;
        return;
    }

    // Guardamos el nodo actual para no perder la referencia y poder borrarlo
    NodoAccion* nodoAuxiliar = tope;

    // Movemos el tope al siguiente nodo hacia abajo
    tope = tope->siguiente;

    // Informamos qué se borró antes de eliminarlo de la memoria
    cout << ">> Deshaciendo: " << nodoAuxiliar->descripcionDetalle << endl;

    // Liberamos la memoria
    delete nodoAuxiliar;
}

// Operación MOSTRAR: Recorre la pila sin modificarla
void mostrarHistorial(NodoAccion* tope) {
    if (tope == nullptr) {
        cout << ">> Historial vacio." << endl;
        return;
    }

    NodoAccion* actual = tope;
    cout << "\nHistorial actual (LIFO):" << endl;
    while (actual != nullptr) {
        cout << "-> " << actual->descripcionDetalle << " [" << actual->tipoAccion << "]" << endl;
        actual = actual->siguiente;
    }
}

// Operación TOP: Muestra la cima sin borrar
void verUltimaAccion(NodoAccion* tope) {
    if (tope == nullptr) {
        cout << ">> Pila vacia. No hay acciones recientes." << endl;
    } else {
        cout << ">> Ultima accion registrada: " << tope->descripcionDetalle << endl;
    }
}

// Función extra para limpiar toda la memoria al salir
void liberarMemoria(NodoAccion* &tope) {
    while (tope != nullptr) {
        NodoAccion* aux = tope;
        tope = tope->siguiente;
        delete aux;
    }
    cout << "Memoria liberada correctamente." << endl;
}
