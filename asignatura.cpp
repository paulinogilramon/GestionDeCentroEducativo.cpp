#include "asignatura.h"
#include <iostream>
#include <fstream>
#include <sstream>

// Definición de estructuras
struct Asignatura {
    std::string nombre;
    std::string nombreMateria;
};

// Implementación TAD Asignatura
TAsignaturaPtr crearAsignatura(const std::string& nombre, const std::string& nombreMateria) {
    TAsignaturaPtr nueva = new Asignatura;
    nueva->nombre = nombre;
    nueva->nombreMateria = nombreMateria;
    return nueva;
}

void destruirAsignatura(TAsignaturaPtr& asignatura) {
    if (asignatura) {
        delete asignatura;
        asignatura = nullptr;
    }
}

std::string obtenerNombreAsignatura(TAsignaturaPtr asignatura) {
    return asignatura ? asignatura->nombre : "";
}

std::string obtenerMateriaAsignatura(TAsignaturaPtr asignatura) {
    return asignatura ? asignatura->nombreMateria : "";
}

void modificarNombreAsignatura(TAsignaturaPtr asignatura, const std::string& nuevoNombre) {
    if (asignatura) {
        asignatura->nombre = nuevoNombre;
    }
}

// Implementación Lista de Asignaturas
TListaAsignaturasPtr crearListaAsignaturas() {
    TListaAsignaturasPtr lista = new ListaAsignaturas;
    lista->primero = nullptr;
    return lista;
}

void destruirListaAsignaturas(TListaAsignaturasPtr& lista) {
    if (!lista) return;
    
    TNodoAsignaturaPtr actual = lista->primero;
    while (actual) {
        TNodoAsignaturaPtr siguiente = actual->siguiente;
        destruirAsignatura(actual->asignatura);
        delete actual;
        actual = siguiente;
    }
    delete lista;
    lista = nullptr;
}

void agregarAsignatura(TListaAsignaturasPtr lista, TAsignaturaPtr asignatura) {
    if (!lista || !asignatura) return;
    
    TNodoAsignaturaPtr nuevo = new NodoAsignatura;
    nuevo->asignatura = asignatura;
    nuevo->siguiente = lista->primero;
    lista->primero = nuevo;
}

bool eliminarAsignatura(TListaAsignaturasPtr lista, const std::string& nombre) {
    if (!lista || !lista->primero) return false;
    
    if (obtenerNombreAsignatura(lista->primero->asignatura) == nombre) {
        TNodoAsignaturaPtr temp = lista->primero;
        lista->primero = lista->primero->siguiente;
        destruirAsignatura(temp->asignatura);
        delete temp;
        return true;
    }
    
    TNodoAsignaturaPtr actual = lista->primero;
    while (actual->siguiente) {
        if (obtenerNombreAsignatura(actual->siguiente->asignatura) == nombre) {
            TNodoAsignaturaPtr temp = actual->siguiente;
            actual->siguiente = temp->siguiente;
            destruirAsignatura(temp->asignatura);
            delete temp;
            return true;
        }
        actual = actual->siguiente;
    }
    return false;
}

TAsignaturaPtr buscarAsignatura(TListaAsignaturasPtr lista, const std::string& nombre) {
    if (!lista) return nullptr;
    
    TNodoAsignaturaPtr actual = lista->primero;
    while (actual) {
        if (obtenerNombreAsignatura(actual->asignatura) == nombre) {
            return actual->asignatura;
        }
        actual = actual->siguiente;
    }
    return nullptr;
}

void mostrarAsignaturas(TListaAsignaturasPtr lista) {
    if (!lista || !lista->primero) {
        std::cout << "No hay asignaturas registradas.\n";
        return;
    }
    
    std::cout << "\n=== ASIGNATURAS ===\n";
    TNodoAsignaturaPtr actual = lista->primero;
    int contador = 1;
    while (actual) {
        std::cout << contador++ << ". " << obtenerNombreAsignatura(actual->asignatura) 
                  << " (Materia: " << obtenerMateriaAsignatura(actual->asignatura) << ")\n";
        actual = actual->siguiente;
    }
}

void mostrarAsignaturasPorMateria(TListaAsignaturasPtr lista, const std::string& nombreMateria) {
    if (!lista || !lista->primero) {
        std::cout << "No hay asignaturas para la materia " << nombreMateria << ".\n";
        return;
    }
    
    std::cout << "\n=== ASIGNATURAS DE " << nombreMateria << " ===\n";
    TNodoAsignaturaPtr actual = lista->primero;
    int contador = 1;
    bool encontrado = false;
    
    while (actual) {
        if (obtenerMateriaAsignatura(actual->asignatura) == nombreMateria) {
            std::cout << contador++ << ". " << obtenerNombreAsignatura(actual->asignatura) << "\n";
            encontrado = true;
        }
        actual = actual->siguiente;
    }
    
    if (!encontrado) {
        std::cout << "No hay asignaturas para la materia " << nombreMateria << ".\n";
    }
}

bool estaVaciaListaAsignaturas(TListaAsignaturasPtr lista) {
    return !lista || !lista->primero;
}

void guardarAsignaturas(TListaAsignaturasPtr lista, const std::string& archivo) {
    std::ofstream file(archivo);
    if (!file.is_open()) return;
    
    TNodoAsignaturaPtr actual = lista->primero;
    while (actual) {
        file << obtenerNombreAsignatura(actual->asignatura) << "|" 
             << obtenerMateriaAsignatura(actual->asignatura) << "\n";
        actual = actual->siguiente;
    }
    file.close();
}

TListaAsignaturasPtr cargarAsignaturas(const std::string& archivo) {
    TListaAsignaturasPtr lista = crearListaAsignaturas();
    std::ifstream file(archivo);
    if (!file.is_open()) return lista;
    
    std::string linea;
    while (std::getline(file, linea)) {
        if (!linea.empty()) {
            std::stringstream ss(linea);
            std::string nombre, materia;
            if (std::getline(ss, nombre, '|') && std::getline(ss, materia)) {
                TAsignaturaPtr asignatura = crearAsignatura(nombre, materia);
                agregarAsignatura(lista, asignatura);
            }
        }
    }
    file.close();
    return lista;
}