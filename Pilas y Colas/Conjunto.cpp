#include <iostream> // Para entrada/salida estándar
#include <set>      // Para usar la clase std::set
#include <algorithm> // Para usar funciones como std::set_union, std::set_intersection, etc.
#include <iterator>  // Para usar std::ostream_iterator

// Usar el espacio de nombres std para no tener que prefijar con "std::"
using namespace std;

// Función para imprimir un conjunto
void imprimirConjunto(const set<int>& conjunto, const string& nombre) {
    cout << nombre << ": { ";
    // Bucle for básico con iteradores
    for (set<int>::const_iterator it = conjunto.begin(); it != conjunto.end(); ++it) {
        cout << *it << " ";
    }
    cout << "}" << endl;
}

int main() {
    // 1. Declaración e inicialización de conjuntos
    set<int> conjunto1; // Conjunto vacío
    set<int> conjunto2 = {5, 6, 7, 8, 9}; // Conjunto inicializado con una lista de inicializadores

    // 2. Inserción de elementos (Operación: Añadir)
    conjunto1.insert(1);
    conjunto1.insert(2);
    conjunto1.insert(3);
    conjunto1.insert(4);
    conjunto1.insert(5); // Intentar insertar un elemento duplicado (no tendrá efecto)

    imprimirConjunto(conjunto1, "Conjunto 1 después de insercion");
    imprimirConjunto(conjunto2, "Conjunto 2 inicial");

    // 3. Eliminación de elementos (Operación: Eliminar)
    conjunto1.erase(3); // Eliminar el elemento 3
    conjunto1.erase(10); // Intentar eliminar un elemento que no existe (no tendrá efecto)

    imprimirConjunto(conjunto1, "Conjunto 1 despues de eliminar 3");

    // 4. Verifica la existencia de un elemento (Operación: Buscar/Contiene)
    if (conjunto1.count(2)) {
        cout << "El 2 está en Conjunto 1." << endl;
    } else {
        cout << "El 2 NO está en Conjunto 1." << endl;
    }

    if (conjunto1.count(3)) {
        cout << "El 3 está en Conjunto 1." << endl;
    } else {
        cout << "El 3 NO está en Conjunto 1." << endl;
    }

    // 5. Tamaño del conjunto
    cout << "Tamaño de Conjunto 1: " << conjunto1.size() << endl;
    cout << "Tamaño de Conjunto 2: " << conjunto2.size() << endl;

    // 6. Verificación de si el conjunto está vacío
    if (conjunto1.empty()) {
        cout << "Conjunto 1 está vacío." << endl;
    } else {
        cout << "Conjunto 1 NO está vacío." << endl;
    }

    // 7. Iteración sobre el conjunto (ejemplo adicional con iterador en main)
    cout << "Elementos de Conjunto 2 usando un iterador en main: ";
    // Bucle for básico con iteradores aquí también
    for (set<int>::iterator it = conjunto2.begin(); it != conjunto2.end(); ++it) {
        cout << *it << " ";
    }
    cout << endl;

    // 8. Operaciones de conjuntos matemáticos (requieren <algorithm>)

    set<int> unionConjuntos;
    set_union(conjunto1.begin(), conjunto1.end(),
                   conjunto2.begin(), conjunto2.end(),
                   inserter(unionConjuntos, unionConjuntos.begin()));
    imprimirConjunto(unionConjuntos, "Unión de Conjunto 1 y Conjunto 2");

    set<int> interseccionConjuntos;
    set_intersection(conjunto1.begin(), conjunto1.end(),
                          conjunto2.begin(), conjunto2.end(),
                          inserter(interseccionConjuntos, interseccionConjuntos.begin()));
    imprimirConjunto(interseccionConjuntos, "Intersección de Conjunto 1 y Conjunto 2");

    set<int> diferenciaConjuntos;
    set_difference(conjunto1.begin(), conjunto1.end(),
                        conjunto2.begin(), conjunto2.end(),
                        inserter(diferenciaConjuntos, diferenciaConjuntos.begin()));
    imprimirConjunto(diferenciaConjuntos, "Diferencia (Conjunto 1 - Conjunto 2)");

    set<int> diferenciaSimetricaConjuntos;
    set_symmetric_difference(conjunto1.begin(), conjunto1.end(),
                                  conjunto2.begin(), conjunto2.end(),
                                  inserter(diferenciaSimetricaConjuntos, diferenciaSimetricaConjuntos.begin()));
    imprimirConjunto(diferenciaSimetricaConjuntos, "Diferencia Simétrica");

    // 9. Limpiar el conjunto
    conjunto1.clear();
    imprimirConjunto(conjunto1, "Conjunto 1 después de limpiar");
    cout << "Tamaño de Conjunto 1 después de limpiar: " << conjunto1.size() << endl;

    return 0;
}
