#include  <iostream>

using namespace std;
/*
int main(){

int miMatriz[2][3] = {{10, 20, 30}, {40, 50, 60}};
int numFilas = 2;
int numColumnas = 3;
for (int i = 0; i < numFilas; i++) {
 for (int j = 0; j < numColumnas; j++) {
 cout << "Elemento en [" << i << "][" << j << "]: " <<
 miMatriz[i][j] << endl;
 }
}
return 0;
}

*/

#include <iostream>
#include <string>
using namespace std;

// 1. DEFINICIÓN DE STRUCTS (Los "Planos")
// Definimos primero el struct más pequeño (el de adentro)
struct Domicilio {
    string calle;
    string ciudad;
}; // <--- ¡Punto y coma!

// Definimos el struct principal que USA al anterior
struct Empleado {
    string nombre;
    float sueldo;
    Domicilio casa; // <--- AQUÍ ANIDAMOS: La variable 'casa' es tipo Domicilio
};

int main(){
    // 2. CREACIÓN DEL ARREGLO
    // Un equipo de 3 empleados
    Empleado equipo[3];

    // 3. LLENADO DE DATOS (Input)
    cout << "--- INGRESO DE DATOS ---" << endl;
    for(int i = 0; i < 3; i++) {
        cout << "\nEmpleado #" << i + 1 << endl;
        
        cout << "Nombre: ";
        cin >> equipo[i].nombre; // Acceso simple
        
        cout << "Sueldo: ";
        cin >> equipo[i].sueldo;
        
        // --- AQUÍ VIENE EL ACCESO PROFUNDO ---
        cout << "Calle: ";
        cin >> equipo[i].casa.calle; // Arreglo -> Empleado -> Domicilio -> Calle
        
        cout << "Ciudad: ";
        cin >> equipo[i].casa.ciudad; // Fíjate en los dos puntos (.)
    }

    // 4. LÓGICA DE EXAMEN (Búsqueda)
    cout << "\n--- EMPLEADOS QUE VIVEN EN MADRID ---" << endl;
    
    for(int i = 0; i < 3; i++) {
        // ¿Cómo preguntamos la ciudad? Encadenando.
        if (equipo[i].casa.ciudad == "Madrid") {
            cout << "Nombre: " << equipo[i].nombre << endl;
            cout << "Sueldo: " << equipo[i].sueldo << endl;
            cout << "-----------------" << endl;
        }
    }

return 0;
}







