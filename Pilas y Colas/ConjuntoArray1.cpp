#include <iostream> // Para entrada/salida



// Función para imprimir un array (representación de un conjunto)
void imprimirConjunto(const int arr[], int size) {
    std::cout << "{ ";
    for (int i = 0; i < size; ++i) {
        std::cout << arr[i];
        if (i < size - 1) {
            std::cout << ", ";
        }
    }
    std::cout << " }" << std::endl;
}

// Funcion para verificar si un elemento existe en un array
bool existeEnArray(int elemento, int arr[], int size) {
    for (int i = 0; i < size; ++i) {
        if (arr[i] == elemento) {
            return true;
        }
    }
    return false;
}

// --- Operaciones de Conjuntos (Implementacion Manual para Arreglos) ---

// Función para calcular la UNION de dos conjuntos
int unionConjuntos(const int arr1[], int size1, int arr2[], int size2, int resultado[]) {
    int k = 0;

    // Copiar todos los elementos de arr1 al resultado
    for (int i = 0; i < size1; ++i) {
        resultado[k++] = arr1[i];
    }

    // Anadir los elementos de arr2 que no estén ya en resultado
    for (int i = 0; i < size2; ++i) {
        if (!existeEnArray(arr2[i], resultado, k)) {
            resultado[k++] = arr2[i];
        }
    }
    return k;
}

// Función para calcular la INTERSECCION de dos conjuntos
int interseccionConjuntos( int arr1[], int size1, int arr2[], int size2, int resultado[]) {
    int k = 0;
    for (int i = 0; i < size1; ++i) {
        if (existeEnArray(arr1[i], arr2, size2)) {
            if (!existeEnArray(arr1[i], resultado, k)) {
                resultado[k++] = arr1[i];
            }
        }
    }
    return k;
}

// Función para calcular la DIFERENCIA de dos conjuntos (arr1 - arr2)
int diferenciaConjuntos(int arr1[], int size1, int arr2[], int size2, int resultado[]) {
    int k = 0;
    for (int i = 0; i < size1; ++i) {
        if (!existeEnArray(arr1[i], arr2, size2)) {
            resultado[k++] = arr1[i];
        }
    }
    return k;
}

// --- Menu y Logica Principal ---

void mostrarMenu() {
    std::cout << "\n--- OPERACIONES CON CONJUNTOS (ARRAYS FIJOS) ---" << std::endl;
    std::cout << "1. Mostrar Conjuntos Iniciales (A y B)" << std::endl;
    std::cout << "2. Union (A U B)" << std::endl;
    std::cout << "3. Interseccion (A n B)" << std::endl;
    std::cout << "4. Diferencia (A - B)" << std::endl;
    std::cout << "5. Salir" << std::endl; // Opción 5 es ahora Salir
    std::cout << "---------------------------------------------------" << std::endl;
    std::cout << "Elige una opcion: ";
}

int main() {
    // Declaraciones de los arreglos originales (sin hortalizas)
    int conjuntoA[] = {1, 2, 3, 4, 5};
    int sizeA = sizeof(conjuntoA) / sizeof(conjuntoA[0]);

    int conjuntoB[] = {3, 5, 6, 7, 8};
    int sizeB = sizeof(conjuntoB) / sizeof(conjuntoB[0]);

    // Calcular el tamanio maximo posible para los arrays de resultado
    const int MAX_RESULT_SIZE = sizeA + sizeB; // La union puede ser la mas grande
    int resultado[MAX_RESULT_SIZE];            // Array para almacenar los resultados
    int sizeResultado;                         // Variable para guardar el tamaño real del resultado

    int opcion;
    do {
        mostrarMenu();
        std::cin >> opcion;

        // Validar entrada para evitar bucles infinitos por entrada no numerica
        while (std::cin.fail()) {
            std::cout << "Entrada invalida. Por favor, ingresa un numero: ";
            std::cin.clear();          // Limpiar el estado de error
            std::cin.ignore(256, '\n'); // Descartar la entrada incorrecta
            std::cin >> opcion;
        }

        std::cout << std::endl; // Salto de línea para mejor formato

        switch (opcion) {
            case 1: {
                std::cout << "Conjunto A: ";
                imprimirConjunto(conjuntoA, sizeA);
                std::cout << "Conjunto B: ";
                imprimirConjunto(conjuntoB, sizeB);
                break;
            }
            case 2: { // Unión (A U B)
                sizeResultado = unionConjuntos(conjuntoA, sizeA, conjuntoB, sizeB, resultado);
                std::cout << "Union (A U B): ";
                imprimirConjunto(resultado, sizeResultado);
                break;
            }
            case 3: { // Intersección (A n B)
                sizeResultado = interseccionConjuntos(conjuntoA, sizeA, conjuntoB, sizeB, resultado);
                std::cout << "Interseccion (A n B): ";
                imprimirConjunto(resultado, sizeResultado);
                break;
            }
            case 4: { // Diferencia (A - B)
                sizeResultado = diferenciaConjuntos(conjuntoA, sizeA, conjuntoB, sizeB, resultado);
                std::cout << "Diferencia (A - B): ";
                imprimirConjunto(resultado, sizeResultado);
                break;
            }
            case 5: { // Opción 5 ahora es Salir
                std::cout << "Saliendo del programa... Hasta luego!" << std::endl;
                break;
            }
            default: {
                std::cout << "Opcion invalida. Por favor, intenta de nuevo." << std::endl;
                break;
            }
        }
    } while (opcion != 5); // El bucle continúa hasta que la opción sea 5

    return 0;
}
