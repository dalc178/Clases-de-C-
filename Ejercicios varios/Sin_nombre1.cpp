#include <iostream>
#include "productos.h"
#include "usuarios.h"
#include "../data/config/seed_productos.h"
#include "../data/config/seed_usuarios.h"
#include "../data/config/seed_historial_preferencias.h"
#include "interfaz.h" // Tu header para las funciones del menú

int main() {

    // Mensaje de bienvenida
    std::cout << "=== Bienvenido al sistema de gestion de productos ===\n";
    std::cout << "Catalogo y usuarios cargados desde datos iniciales.\n";
    // Inicializar Catalogo y Cargar datasets (seeds) antes de mostrar el menú
    inicializarCatalogo(catalogo, 55);

    cargarSeedProductos(catalogo);
    cargarSeedUsuarios(usuarios);
    cargarSeedHistorialYPreferencias(usuarios);
    // Ejecutar menú principal
    mostrarMenuPrincipal(catalogo, usuarios, usuarioLogueado);

    // Liberar memoria antes de salir
    liberarCatalogo(catalogo);
    liberarArbol(usuarios);

    std::cout << "Memoria liberada. ¡Hasta luego!\n";
    return 0;
}
[3/7/2025 7:49 p. m.] Armando: main
[3/7/2025 7:49 p. m.] Armando: productos

#include "../include/productos.h"

#include <iostream>
#include <algorithm>
#include <cctype>

// Inicializar el catálogo
void inicializarCatalogo(Catalogo& catalogo, int capacidadInicial) {
    catalogo.productos = new Producto[capacidadInicial];
    catalogo.cantidad = 0;
    catalogo.capacidad = capacidadInicial;
}

// Agregar un producto
void agregarProducto(Catalogo& catalogo, const Producto& producto) {
    if (catalogo.cantidad == catalogo.capacidad) {
        redimensionarCatalogo(catalogo);
    }
    catalogo.productos[catalogo.cantidad] = producto;
    catalogo.cantidad++;
}

// Redimensionar catálogo dinámicamente
void redimensionarCatalogo(Catalogo& catalogo) {
    int nuevaCapacidad = catalogo.capacidad * 2;
    Producto* nuevosProductos = new Producto[nuevaCapacidad];
    for (int i = 0; i < catalogo.cantidad; ++i) {
        nuevosProductos[i] = catalogo.productos[i];
    }
    delete[] catalogo.productos;
    catalogo.productos = nuevosProductos;
    catalogo.capacidad = nuevaCapacidad;
}

// Listar productos por categoría
void listarPorCategoria(const Catalogo& catalogo, const std::string& categoria) {
    std::cout << "Productos en la categoría: " << categoria << std::endl;
    for (int i = 0; i < catalogo.cantidad; ++i) {
        if (catalogo.productos[i].categoria == categoria) {
            std::cout << "- " << catalogo.productos[i].descripcion
                      << " (Marca: " << catalogo.productos[i].marca
                      << ", Precio: $" << catalogo.productos[i].precio << ")\n";
        }
    }
}

// Listar productos por rango de precios
void listarPorRangoPrecios(const Catalogo& catalogo, float minPrecio, float maxPrecio) {
    std::cout << "Productos en el rango de precios: $" << minPrecio << " - $" << maxPrecio << std::endl;
    for (int i = 0; i < catalogo.cantidad; ++i) {
        if (catalogo.productos[i].precio >= minPrecio && catalogo.productos[i].precio <= maxPrecio) {
            std::cout << "- " << catalogo.productos[i].descripcion
                      << " (Marca: " << catalogo.productos[i].marca
                      << ", Precio: $" << catalogo.productos[i].precio << ")\n";
        }
    }
}

// Listar productos por marca
void listarPorMarca(const Catalogo& catalogo, const std::string& marca) {
    std::cout << "Productos de la marca: " << marca << std::endl;
    for (int i = 0; i < catalogo.cantidad; ++i) {
        if (catalogo.productos[i].marca == marca) {
            std::cout << "- " << catalogo.productos[i].descripcion
                      << " (Categoría: " << catalogo.productos[i].categoria
                      << ", Precio: $" << catalogo.productos[i].precio << ")\n";
        }
    }
}


// Listar productos por palabra clave en descripción
void listarPorDescripcion(const Catalogo& catalogo, const std::string& palabraClave) {
    std::cout << "Productos que contienen \"" << palabraClave << "\" en la descripción:" << std::endl;
    for (int i = 0; i < catalogo.cantidad; ++i) {
        if (contienePalabra(catalogo.productos[i].descripcion, palabraClave)) {
            std::cout << "- " << catalogo.productos[i].descripcion
                      << " (Marca: " << catalogo.productos[i].marca
                      << ", Precio: $" << catalogo.productos[i].precio << ")\n";
        }
    }
}

// Liberar la memoria del catálogo
void liberarCatalogo(Catalogo& catalogo) {
    if (catalogo.productos) {
        delete[] catalogo.productos;
        catalogo.productos = nullptr;
        catalogo.cantidad = 0;
        catalogo.capacidad = 0;
    }
}
[3/7/2025 7:49 p. m.] Armando: recomendaciones
#include "../include/recomendaciones.h"
#include <cmath>

// Función auxiliar: verificar si una marca es preferida
bool esMarcaPreferida(const PerfilUsuario* usuario, const std::string& marca) {
    Preferencias* pref = usuario->preferencias;
    while (pref) {
        if (pref->marca == marca)
            return true;
        pref = pref->siguiente;
    }
    return false;
}

// Función auxiliar: verifica si un producto está en el historial
bool productoEnHistorial(const PerfilUsuario* usuario, int productoID) {
    HistorialInteracciones* hist = usuario->historial;
    while (hist) {
        if (hist->productoID == productoID)
            return true;
        hist = hist->siguiente;
    }
    return false;
}

// Añadir producto a la lista de recomendaciones
void anadirRecomendacion(Recomendacion*& cabeza, Producto* producto) {
    Recomendacion* nuevo = new Recomendacion{producto, nullptr};
    if (!cabeza) {
        cabeza = nuevo;
    } else {
        Recomendacion* tmp = cabeza;
        while (tmp->siguiente) tmp = tmp->siguiente;
        tmp->siguiente = nuevo;
    }
}

// Lógica de recomendaciones
Recomendacion* generarRecomendaciones(const PerfilUsuario* usuario, const Catalogo& catalogo, int cantidadMaxima) {
    Recomendacion* recomendaciones = nullptr;
    int count = 0;

    // 1. Productos de marcas preferidas (prioridad)
    for (int i = 0; i < catalogo.cantidad && count < cantidadMaxima; ++i) {
        if (esMarcaPreferida(usuario, catalogo.productos[i].marca) &&
            !productoEnHistorial(usuario, catalogo.productos[i].id)) {
            anadirRecomendacion(recomendaciones, &catalogo.productos[i]);
            count++;
        }
    }

    // 2. Productos similares al historial (categoría, marca, calidad)
    if (count < cantidadMaxima) {
        HistorialInteracciones* hist = usuario->historial;
        while (hist && count < cantidadMaxima) {
            Producto* visto = buscarProductoPorID(catalogo, hist->productoID);
            if (visto) {
                for (int i = 0; i < catalogo.cantidad && count < cantidadMaxima; ++i) {
                    Producto& candidato = catalogo.productos[i];
                    if (candidato.id == visto->id || productoEnHistorial(usuario, candidato.id))
                        continue;
                    // Misma categoría o marca, o calidad similar (diferencia <=1)
                    bool similar = (candidato.categoria == visto->categoria) ||
                                   (candidato.marca == visto->marca) ||
                                   (std::abs(candidato.calidad - visto->calidad) <= 1);
                    if (similar) {
                        anadirRecomendacion(recomendaciones, &candidato);
                        count++;
                    }
                }
            }
            hist = hist->siguiente;
        }
    }
    return recomendaciones;
}

// Liberar memoria
void liberarRecomendaciones(Recomendacion* cabeza) {
    while (cabeza) {
        Recomendacion* temp = cabeza;
        cabeza = cabeza->siguiente;
        delete temp;
    }
}
[3/7/2025 7:50 p. m.] Armando: usuarios
#include "../include/usuarios.h"

#include <iostream>
#include <string>


// Función para crear un nuevo perfil de usuario
PerfilUsuario* crearPerfilUsuario(int id, const std::string& nombre, const std::string& apellido, 
                                  const std::string& usuario, const std::string& contrasena) {
    PerfilUsuario* nuevoPerfil = new PerfilUsuario();
    nuevoPerfil->id = id;
    nuevoPerfil->nombre = nombre;
    nuevoPerfil->apellido = apellido;
    nuevoPerfil->usuario = usuario;
    nuevoPerfil->contrasena = contrasena;
    nuevoPerfil->preferencias = nullptr; // Inicialmente sin preferencias
    nuevoPerfil->historial = nullptr;    // Inicialmente sin historial
    return nuevoPerfil;
}

bool existeIdONombreUsuario(NodoArbol* raiz, int id, const std::string& username) {
    if (!raiz) return false;
    if (raiz->perfil->id == id || raiz->perfil->usuario == username)
        return true;
    // Busca en ambos subárboles porque puede estar en cualquier lado
    return existeIdONombreUsuario(raiz->izquierda, id, username)
        || existeIdONombreUsuario(raiz->derecha, id, username);
}

// Función para insertar un perfil en el árbol binario de búsqueda
NodoArbol* insertarUsuario(NodoArbol* raiz, PerfilUsuario* nuevoPerfil) {
    if (raiz == nullptr) {
        NodoArbol* nodo = new NodoArbol();
        nodo->perfil = nuevoPerfil;
        nodo->izquierda = nullptr;
        nodo->derecha = nullptr;
        return nodo;
    }

    if (nuevoPerfil->id < raiz->perfil->id) {
        raiz->izquierda = insertarUsuario(raiz->izquierda, nuevoPerfil);
    } else {
        raiz->derecha = insertarUsuario(raiz->derecha, nuevoPerfil);
    }

    return raiz;
}

// Función para buscar un perfil por ID
PerfilUsuario* buscarUsuario(NodoArbol* raiz, int id) {
    if (raiz == nullptr || raiz->perfil->id == id) {
        return raiz == nullptr ? nullptr : raiz->perfil;
    }

    if (id < raiz->perfil->id) {
        return buscarUsuario(raiz->izquierda, id);
    } else {
        return buscarUsuario(raiz->derecha, id);
    }
}

PerfilUsuario* buscarUsuarioPorUsername(NodoArbol* raiz, const std::string& username) {
    if (!raiz) return nullptr;
    if (raiz->perfil->usuario == username) {
        return raiz->perfil;
    }
    // Buscar en ambos subárboles porque el árbol está ordenado por ID, no por username
    PerfilUsuario* found = buscarUsuarioPorUsername(raiz->izquierda, username);
    if (found) return found;
    return buscarUsuarioPorUsername(raiz->derecha, username);
}

// Función para liberar memoria del árbol binario
void liberarArbol(NodoArbol* raiz) {
    if (!raiz) return;
    liberarArbol(raiz->izquierda);
    liberarArbol(raiz->derecha);

    // Libera listas de historial y preferencias de cada perfil
    HistorialInteracciones* h = raiz->perfil->historial;
    while (h) {
        HistorialInteracciones* temp = h;
        h = h->siguiente;
        delete temp;
    }
    Preferencias* p = raiz->perfil->preferencias;
    while (p) {
        Preferencias* temp = p;
        p = p->siguiente;
        delete temp;
    }

    delete raiz->perfil; // Si la creaste con new
    delete raiz;
}

// Función para mostrar los perfiles en el árbol (ordenado por ID)
void mostrarUsuarios(NodoArbol* raiz) {
    if (raiz != nullptr) {
        mostrarUsuarios(raiz->izquierda);
        std::cout << "ID: " << raiz->perfil->id << ", Usuario: " << raiz->perfil->usuario << std::endl;
        mostrarUsuarios(raiz->derecha);
    }
}
[3/7/2025 7:50 p. m.] Armando: interfaz
#include "../include/interfaz.h"
#include "../include/usuarios.h"
#include "../include/recomendaciones.h"

#include <iostream>
#include <string>
#include <cstdlib>

// Variables externas de interfaz.h definidas aqui
Catalogo catalogo;
NodoArbol* usuarios = nullptr;
PerfilUsuario* usuarioLogueado = nullptr;

void mostrarMenuPrincipal(Catalogo& catalogo, NodoArbol*& usuarios, PerfilUsuario*& usuarioLogueado) {
    int opcion;

    do {
        std::cout << "\n=== MENU PRINCIPAL ===\n";
        std::cout << "1. Crear usuario\n";
        std::cout << "2. Iniciar sesion\n";
        std::cout << "3. Agregar producto\n";
        std::cout << "4. Buscar productos\n";
        std::cout << "5. Ver recomendaciones\n";
        std::cout << "6. Mostrar todos los usuarios\n";
        std::cout << "7. Mostrar catálogo de productos\n";
        std::cout << "8. Salir\n";
        std::cout << "Seleccione una opcion: ";
        std::cin >> opcion;
        std::cin.ignore();

        switch(opcion) {
            case 1: menuCrearUsuario(); break;
            case 2: menuIniciarSesion(); break;
            case 3: menuAgregarProducto(); break;
            case 4: menuBuscarProductos(); break;
            case 5: menuVerRecomendaciones(); break;
            case 6: menuMostrarUsuarios(); break;
            case 7: menuMostrarCatalogo(); break;
            case 8: 
                liberarCatalogo(catalogo);
                liberarArbol(usuarios);
                std::cout << "Memoria liberada. Saliendo...\n"; 
                break;
            default:
                std::cout << "Opcion invalida.\n";
                std::cin.get();
                #ifdef _WIN32
                    std::system("cls"); // Para Windows
                #else
                    std::system("clear"); // Para sistemas tipo Unix
                #endif
                std::cout<<"\npulse enter para continuar...\n";
        }
    } while (opcion != 8);

}

// Crear usuario
void menuCrearUsuario() {
    PerfilUsuario* nuevo = new PerfilUsuario;
    std::cout << "Nombre: "; std::getline(std::cin, nuevo->nombre);
    std::cout << "Apellido: "; std::getline(std::cin, nuevo->apellido);
    std::cout << "ID: "; std::cin >> nuevo->id; std::cin.ignore();
    std::cout << "Usuario: "; std::getline(std::cin, nuevo->usuario);
    std::cout << "Contraseña: "; std::getline(std::cin, nuevo->contrasena);
    nuevo->preferencias = nullptr;
    nuevo->historial = nullptr;

    // VALIDACIÓN
    if (existeIdONombreUsuario(usuarios, nuevo->id, nuevo->usuario)) {
        std::cout << "ERROR: Ya existe un usuario con ese ID o username. Intente con otros datos.\n";
        delete nuevo;
        return;
    }
    usuarios = insertarUsuario(usuarios, nuevo);
    std::cout << "Usuario creado!\n";
    std::cout<<"\npulse enter para continuar...\n";
    std::cin.get();
    #ifdef _WIN32
        std::system("cls"); // Para Windows
    #else
        std::system("clear"); // Para sistemas tipo Unix
    #endif
}

// Iniciar sesión
void menuIniciarSesion() {
    std::string user, pass;
    std::cout << "Usuario: "; std::getline(std::cin, user);
    std::cout << "Contraseña: "; std::getline(std::cin, pass);
    // Busca recursivamente en el árbol
    PerfilUsuario* encontrado = buscarUsuarioPorUsername(usuarios, user);
    if (encontrado && encontrado->contrasena == pass) {
        usuarioLogueado = encontrado;
        std::cout << "Bienvenido/a, " << usuarioLogueado->nombre << "!\n";
    } else {
        std::cout << "Usuario o contraseña incorrectos.\n";
        std::cout<<"\npulse enter para continuar...\n";
        std::cin.get();
        #ifdef _WIN32
            std::system("cls"); // Para Windows
        #else
            std::system("clear"); // Para sistemas tipo Unix
        #endif
    }
}

// Agregar producto
void menuAgregarProducto() {
    Producto p;
    std::cout << "ID: "; std::cin >> p.id; std::cin.ignore();
    std::cout << "Descripcion: "; std::getline(std::cin, p.descripcion);
    std::cout << "Marca: "; std::getline(std::cin, p.marca);
    std::cout << "Precio: "; std::cin >> p.precio; std::cin.ignore();
    std::cout << "Calidad (1-5): "; std::cin >> p.calidad; std::cin.ignore();
    std::cout << "Categoria: "; std::getline(std::cin, p.categoria);
    agregarProducto(catalogo, p);
    std::cout << "Producto agregado!\n";
    std::cout<<"\npulse enter para continuar...\n";
    std::cin.get();
    #ifdef _WIN32
        std::system("cls"); // Para Windows
    #else
        std::system("clear"); // Para sistemas tipo Unix
    #endif
}

// Buscar productos
void menuBuscarProductos() {
    int op;
    std::cout << "Buscar por:\n1. Categoria\n2. Precio\n3. Marca\n4. Palabra clave\nOpcion: ";
    std::cin >> op; std::cin.ignore();
    if (op == 1) {
        std::string cat;
        std::cout << "Categoria: "; std::getline(std::cin, cat);
        listarPorCategoria(catalogo, cat);
    } else if (op == 2) {
        float min, max;
        std::cout << "Precio minimo: "; std::cin >> min;
        std::cout << "Precio maximo: "; std::cin >> max; std::cin.ignore();
        listarPorRangoPrecios(catalogo, min, max);
    } else if (op == 3) {
        std::string marca;
        std::cout << "Marca: "; std::getline(std::cin, marca);
        listarPorMarca(catalogo, marca);
    } else if (op == 4) {
        std::string clave;
        std::cout << "Palabra clave: "; std::getline(std::cin, clave);
        listarPorDescripcion(catalogo, clave);
    }
}

// Ver recomendaciones
void menuVerRecomendaciones() {
    if (!usuarioLogueado) {
        std::cout << "Primero inicie sesión.\n";
        return;
    }
    Recomendacion* recs = generarRecomendaciones(usuarioLogueado, catalogo, 5);
    std::cout << "Recomendaciones para " << usuarioLogueado->usuario << ":\n";
    for (Recomendacion* r = recs; r; r = r->siguiente) {
        std::cout << "- " << r->producto->descripcion << " (Marca: " << r->producto->marca << ")\n";
    }
    liberarRecomendaciones(recs);
}

// Mostrar usuarios
void mostrarUsuariosRec(NodoArbol* nodo) {
    if (!nodo) return;
    mostrarUsuariosRec(nodo->izquierda);
    std::cout << "ID: " << nodo->perfil->id << " - " << nodo->perfil->usuario << "\n";
    mostrarUsuariosRec(nodo->derecha);
}
void menuMostrarUsuarios() {
    std::cout << "Usuarios registrados:\n";
    mostrarUsuariosRec(usuarios);
    std::cout<<"\npulse enter para continuar...\n";
    std::cin.get();
    #ifdef _WIN32
        std::system("cls"); // Para Windows
    #else
        std::system("clear"); // Para sistemas tipo Unix
    #endif
}

// Mostrar catálogo
void menuMostrarCatalogo() {
    std::cout << "Catalogo de productos:\n";
    for (int i = 0; i < catalogo.cantidad; ++i) {
        std::cout << "- " << catalogo.productos[i].descripcion << " ($" << catalogo.productos[i].precio << ")\n";
    }
    std::cout<<"\npulse enter para continuar...\n";
    std::cin.get();
}
[3/7/2025 7:51 p. m.] Armando: búsqueda

#include "../include/productos.h"

#include <iostream>
#include <string>
#include <algorithm>
#include <cctype>


// Buscar producto por ID
Producto* buscarProductoPorID(const Catalogo& catalogo, int id) {
    for (int i = 0; i < catalogo.cantidad; ++i) {
        if (catalogo.productos[i].id == id) {
            return &catalogo.productos[i];
        }
    }
    return nullptr;
}

// Función auxiliar para búsqueda insensible a mayúsculas/minúsculas
bool contienePalabra(const std::string& texto, const std::string& palabra) {
    auto it = std::search(
        texto.begin(), texto.end(),
        palabra.begin(), palabra.end(),
        [](char ch1, char ch2) { return std::tolower(static_cast<unsigned char>(ch1)) == std::tolower(static_cast<unsigned char>(ch2)); }
    );
    return (it != texto.end());
}
[3/7/2025 7:51 p. m.] Armando: usuarios.h
#include <string>

#ifndef USUARIOS_H
#define USUARIOS_H

// Estructura para las preferencias del usuario (lista enlazada simple)
struct Preferencias {
    std::string categoria;
    std::string marca;
    Preferencias* siguiente; // Puntero al siguiente elemento
};

// Estructura para el historial de interacciones (lista enlazada simple)
struct HistorialInteracciones {
    int productoID; // ID del producto
    HistorialInteracciones* siguiente; // Puntero al siguiente elemento
};

// Estructura para almacenar el perfil de usuario
struct PerfilUsuario {
    std::string nombre;
    std::string apellido;
    int id; // Identificador único
    std::string usuario; // Nombre de usuario para inicio de sesión
    std::string contrasena;
    Preferencias* preferencias; // Lista enlazada de categorías y marcas preferidas
    HistorialInteracciones* historial; // Lista enlazada de productos interactuados
};

// Nodo para el árbol binario de búsqueda
struct NodoArbol {
    PerfilUsuario* perfil;
    NodoArbol* izquierda; // Subárbol izquierdo
    NodoArbol* derecha;   // Subárbol derecho
};

PerfilUsuario* crearPerfilUsuario(int id, const std::string& nombre, const std::string& apellido, const std::string& usuario, const std::string& contrasena);
NodoArbol* insertarUsuario(NodoArbol* raiz, PerfilUsuario* nuevoPerfil);
PerfilUsuario* buscarUsuario(NodoArbol* raiz, int id);
void liberarArbol(NodoArbol* raiz);
void mostrarUsuarios(NodoArbol* raiz);
PerfilUsuario* buscarUsuarioPorUsername(NodoArbol* raiz, const std::string& username);
bool existeIdONombreUsuario(NodoArbol* raiz, int id, const std::string& username);

#endif
[3/7/2025 7:52 p. m.] Armando: recomendaciones.h
#pragma once
#include "./usuarios.h"
#include "./productos.h" // Debes separar structs de usuario en un header

#ifndef RECOMENDACIONES_H
#define RECOMENDACIONES_H

struct Recomendacion {
    Producto* producto;
    Recomendacion* siguiente;
};

Recomendacion* generarRecomendaciones(const PerfilUsuario* usuario, const Catalogo& catalogo, int cantidadMaxima);
void liberarRecomendaciones(Recomendacion* cabeza);
bool esMarcaPreferida(const PerfilUsuario* usuario, const std::string& marca);
bool productoEnHistorial(const PerfilUsuario* usuario, int productoID);
void añadirRecomendacion(Recomendacion*& cabeza, Producto* producto);

#endif
[3/7/2025 7:52 p. m.] Armando: productos.h
#include <string>

#ifndef PRODUCTOS_H
#define PRODUCTOS_H

// Estructura para producto
struct Producto {
    int id;
    std::string descripcion;
    std::string marca;
    float precio;
    int calidad; // 1 a 5
    std::string categoria;
};

// Estructura para el catálogo
struct Catalogo {
    Producto* productos;
    int cantidad;
    int capacidad;
};

void inicializarCatalogo(Catalogo& catalogo, int capacidadInicial);
void redimensionarCatalogo(Catalogo& catalogo);
void agregarProducto(Catalogo& catalogo, const Producto& producto);
void listarPorCategoria(const Catalogo& catalogo, const std::string& categoria);
void listarPorRangoPrecios(const Catalogo& catalogo, float minPrecio, float maxPrecio);
void listarPorMarca(const Catalogo& catalogo, const std::string& marca);
void listarPorDescripcion(const Catalogo& catalogo, const std::string& palabraClave);
void liberarCatalogo(Catalogo& catalogo);

//Definicion de funciones implementadas en el archivo busqueda.cpp
bool contienePalabra(const std::string& texto, const std::string& palabra);
Producto* buscarProductoPorID(const Catalogo& catalogo, int id);

#endif
[3/7/2025 7:52 p. m.] Armando: interfaz
#include <iostream>
#include <string>
#include "./productos.h"
#include "./usuarios.h"
#include "./recomendaciones.h"

#ifndef INTERFAZ_H
#define INTERFAZ_H

// Variables externas
extern Catalogo catalogo;
extern NodoArbol* usuarios;
extern PerfilUsuario* usuarioLogueado;

// Funciones auxiliares para el menú
void mostrarMenuPrincipal(Catalogo& catalogo, NodoArbol*& usuarios, PerfilUsuario*& usuarioLogueado);
void menuCrearUsuario();
void menuIniciarSesion();
void menuAgregarProducto();
void menuBuscarProductos();
void menuVerRecomendaciones();
void menuMostrarUsuarios();
void menuMostrarCatalogo();

#endif
[3/7/2025 7:57 p. m.] Armando: seed_usuarios
#include "../include/usuarios.h"
#include "./config/seed_usuarios.h"
#include <string>

// NOTA: El árbol se arma con IDs únicos y usernames únicos, para evitar duplicados (¡ya lo validas!)
// Contraseñas son simples para pruebas.

void cargarSeedUsuarios(NodoArbol*& raiz) {
    PerfilUsuario* u1 = new PerfilUsuario{"Juan", "Pérez", 1, "juanp", "1234", nullptr, nullptr};
    PerfilUsuario* u2 = new PerfilUsuario{"Ana", "Gómez", 2, "anag", "abcd", nullptr, nullptr};
    PerfilUsuario* u3 = new PerfilUsuario{"Luis", "Martínez", 3, "luism", "pass", nullptr, nullptr};
    PerfilUsuario* u4 = new PerfilUsuario{"María", "Fernández", 4, "maryf", "qwerty", nullptr, nullptr};
    PerfilUsuario* u5 = new PerfilUsuario{"Sofía", "Ramírez", 5, "sofiar", "zxcv", nullptr, nullptr};
    PerfilUsuario* u6 = new PerfilUsuario{"Carlos", "Sánchez", 6, "carloss", "asdf", nullptr, nullptr};
    PerfilUsuario* u7 = new PerfilUsuario{"Valentina", "López", 7, "valel", "9876", nullptr, nullptr};
    PerfilUsuario* u8 = new PerfilUsuario{"Martín", "Díaz", 8, "martind", "mypass", nullptr, nullptr};
    PerfilUsuario* u9 = new PerfilUsuario{"Lucía", "Moreno", 9, "luciam", "123abc", nullptr, nullptr};
    PerfilUsuario* u10 = new PerfilUsuario{"Pablo", "Torres", 10, "pablot", "torres", nullptr, nullptr};

    raiz = nullptr;
    raiz = insertarUsuario(raiz, u1);
    raiz = insertarUsuario(raiz, u2);
    raiz = insertarUsuario(raiz, u3);
    raiz = insertarUsuario(raiz, u4);
    raiz = insertarUsuario(raiz, u5);
    raiz = insertarUsuario(raiz, u6);
    raiz = insertarUsuario(raiz, u7);
    raiz = insertarUsuario(raiz, u8);
    raiz = insertarUsuario(raiz, u9);
    raiz = insertarUsuario(raiz, u10);
}
[3/7/2025 7:57 p. m.] Armando: seed_productos

#include "../include/productos.h"
#include "./config/seed_productos.h"   
#include <string>

void cargarSeedProductos(Catalogo& catalogo) {
    inicializarCatalogo(catalogo, 50);
    agregarProducto(catalogo, {1,   "Smart TV 50'' 4K",           "Samsung",   499.99, 5, "Electronica"});
    agregarProducto(catalogo, {2,   "Smartphone Redmi 12",        "Xiaomi",    199.99, 4, "Telefonía"});
    agregarProducto(catalogo, {3,   "Notebook Inspiron 14",       "Dell",      799.99, 5, "Computacion"});
    agregarProducto(catalogo, {4,   "Auriculares WH-1000XM4",     "Sony",       89.99, 5, "Audio"});
    agregarProducto(catalogo, {5,   "Smartwatch Band 7",          "Xiaomi",    119.99, 4, "Accesorios"});
    agregarProducto(catalogo, {6,   "Cafetera Espresso",          "Oster",      59.99, 3, "Hogar"});
    agregarProducto(catalogo, {7,   "Tablet Galaxy Tab A8",       "Samsung",   299.99, 4, "Electrónica"});
    agregarProducto(catalogo, {8,   "Mouse inalámbrico M185",     "Logitech",   39.99, 4, "Computacion"});
    agregarProducto(catalogo, {9,   "Monitor 24'' IPS",           "LG",        179.99, 4, "Computacion"});
    agregarProducto(catalogo, {10,  "Parlante portátil Go 3",     "JBL",        49.99, 3, "Audio"});
    agregarProducto(catalogo, {11,  "Heladera No Frost 300L",     "Whirlpool", 799.00, 5, "Electrodomesticos"});
    agregarProducto(catalogo, {12,  "Cámara deportiva Hero 9",    "GoPro",     299.99, 5, "Fotografía"});
    agregarProducto(catalogo, {13,  "Licuadora PowerMax",         "Philips",    44.99, 3, "Hogar"});
    agregarProducto(catalogo, {14,  "Plancha a vapor Serie 3000", "Philips",    29.99, 4, "Hogar"});
    agregarProducto(catalogo, {15,  "Router WiFi 6 AX50",         "TP-Link",    59.99, 4, "Redes"});
    agregarProducto(catalogo, {16,  "Teclado mecánico Kumara",    "Redragon",   69.99, 5, "Computacion"});
    agregarProducto(catalogo, {17,  "TV Box Android Mi Box",      "Xiaomi",     79.99, 3, "Electronica"});
    agregarProducto(catalogo, {18,  "Disco SSD 1TB A400",         "Kingston",   99.99, 5, "Almacenamiento"});
    agregarProducto(catalogo, {19,  "Impresora multifunción 2775","HP",        119.99, 4, "Computación"});
    agregarProducto(catalogo, {20,  "Microondas digital 20L",     "Samsung",   149.99, 4, "Electrodomesticos"});
    agregarProducto(catalogo, {21,  "Lámpara LED de escritorio",  "Xiaomi",     24.99, 4, "Hogar"});
    agregarProducto(catalogo, {22,  "Batería externa 20000mAh",   "Anker",      39.99, 5, "Accesorios"});
    agregarProducto(catalogo, {23,  "Cámara IP WiFi",             "TP-Link",    44.99, 4, "Seguridad"});
    agregarProducto(catalogo, {24,  "Silla gamer",                "Cougar",    249.99, 5, "Muebles"});
    agregarProducto(catalogo, {25,  "Teclado inalámbrico K380",   "Logitech",   49.99, 4, "Computación"});
    agregarProducto(catalogo, {26,  "Freidora de aire 3.5L",      "Philips",   139.99, 4, "Hogar"});
    agregarProducto(catalogo, {27,  "Aspiradora robot",           "Xiaomi",    299.99, 5, "Hogar"});
    agregarProducto(catalogo, {28,  "Bicicleta urbana",           "Venzo",     399.99, 5, "Deportes"});
    agregarProducto(catalogo, {29,  "Set mancuernas 20kg",        "Everlast",   69.99, 4, "Deportes"});
    agregarProducto(catalogo, {30,  "Guitarra criolla",           "Yamaha",    159.99, 4, "Instrumentos"});
    agregarProducto(catalogo, {31,  "Cámara instantánea Mini",    "Fujifilm",   89.99, 3, "Fotografía"});
    agregarProducto(catalogo, {32,  "Proyector portátil",         "Xiaomi",    299.99, 4, "Electrónica"});
    agregarProducto(catalogo, {33,  "Auriculares In-Ear T110",    "JBL",        19.99, 3, "Audio"});
    agregarProducto(catalogo, {34,  "Smartwatch Galaxy Watch 5",  "Samsung",   299.99, 5, "Accesorios"});
    agregarProducto(catalogo, {35,  "Cámara réflex EOS 4000D",    "Canon",     399.99, 5, "Fotografía"});
    agregarProducto(catalogo, {36,  "Monitor 27'' Gaming",        "AOC",       249.99, 5, "Computación"});
    agregarProducto(catalogo, {37,  "Celular Moto G32",           "Motorola",  179.99, 4, "Telefonia"});
    agregarProducto(catalogo, {38,  "Balanza digital",            "Xiaomi",     34.99, 4, "Hogar"});
    agregarProducto(catalogo, {39,  "Tablet iPad 9th Gen",        "Apple",     329.99, 5, "Electronica"});
    agregarProducto(catalogo, {40,  "Auricular gamer G733",       "Logitech",  129.99, 5, "Audio"});
    agregarProducto(catalogo, {41,  "Teclado Magic Keyboard",     "Apple",     249.99, 5, "Computacion"});
    agregarProducto(catalogo, {42,  "Mouse Magic Mouse",          "Apple",      99.99, 5, "Computacion"});
    agregarProducto(catalogo, {43,  "Monitor 32'' 4K",            "Samsung",   449.99, 5, "Computacion"});
    agregarProducto(catalogo, {44,  "Celular iPhone 13",          "Apple",     799.99, 5, "Telefonia"});
    agregarProducto(catalogo, {45,  "Parlante Echo Dot",          "Amazon",     49.99, 4, "Audio"});
    agregarProducto(catalogo, {46,  "Smartwatch Amazfit Bip",     "Amazfit",    59.99, 4, "Accesorios"});
    agregarProducto(catalogo, {47,  "Cámara de acción",           "SJCAM",      59.99, 3, "Fotografia"});
    agregarProducto(catalogo, {48,  "Notebook MacBook Air",       "Apple",    1099.99, 5, "Computacion"});
    agregarProducto(catalogo, {49,  "Microondas Grill",           "LG",        189.99, 4, "Electrodomesticos"});
    agregarProducto(catalogo, {50,  "Bicicleta de montaña",       "TopMega",   499.99, 4, "Deportes"});
}
[3/7/2025 7:57 p. m.] Armando: seed_historial_preferencias
#include "../include/usuarios.h"
#include "./config/seed_historial_preferencias.h"
#include <string>

// Asigna historial/preferencias a cada usuario según su ID/username.
// Puedes personalizar según tus productos y estructura.

void cargarSeedHistorialYPreferencias(NodoArbol* raiz) {
    // Recorrido in-order para asignar datos (puedes adaptar a tus necesidades)
    if (!raiz) return;
    cargarSeedHistorialYPreferencias(raiz->izquierda);

    PerfilUsuario* u = raiz->perfil;
    // Preferencias (máx 2 por usuario)
    if (u->usuario == "juanp") {
        u->preferencias = new Preferencias{"Electronica", "Samsung", nullptr};
        u->preferencias->siguiente = new Preferencias{"Telefonia", "Xiaomi", nullptr};
        u->historial = new HistorialInteracciones{1, new HistorialInteracciones{2, nullptr}};
    }
    if (u->usuario == "anag") {
        u->preferencias = new Preferencias{"Computacion", "Dell", nullptr};
        u->historial = new HistorialInteracciones{3, new HistorialInteracciones{9, nullptr}};
    }
    if (u->usuario == "luism") {
        u->preferencias = new Preferencias{"Audio", "Sony", nullptr};
        u->historial = new HistorialInteracciones{4, nullptr};
    }
    if (u->usuario == "maryf") {
        u->preferencias = new Preferencias{"Accesorios", "Xiaomi", nullptr};
        u->preferencias->siguiente = new Preferencias{"Electrodomesticos", "Whirlpool", nullptr};
        u->historial = new HistorialInteracciones{5, nullptr};
    }
    if (u->usuario == "sofiar") {
        u->preferencias = new Preferencias{"Hogar", "Philips", nullptr};
        u->historial = new HistorialInteracciones{13, nullptr};
    }
    if (u->usuario == "carloss") {
        u->preferencias = new Preferencias{"Redes", "TP-Link", nullptr};
        u->historial = new HistorialInteracciones{15, nullptr};
    }
    if (u->usuario == "valel") {
        u->preferencias = new Preferencias{"Deportes", "Venzo", nullptr};
        u->historial = new HistorialInteracciones{28, nullptr};
    }
    if (u->usuario == "martind") {
        u->preferencias = new Preferencias{"Fotografia", "GoPro", nullptr};
        u->historial = new HistorialInteracciones{12, nullptr};
    }
    if (u->usuario == "luciam") {
        u->preferencias = new Preferencias{"Telefonia", "Apple", nullptr};
        u->historial = new HistorialInteracciones{44, nullptr};
    }
    if (u->usuario == "pablot") {
        u->preferencias = new Preferencias{"Computacion", "Apple", nullptr};
        u->preferencias->siguiente = new Preferencias{"Audio", "JBL", nullptr};
        u->historial = new HistorialInteracciones{48, new HistorialInteracciones{40, nullptr}};
    }

    cargarSeedHistorialYPreferencias(raiz->derecha);
}
