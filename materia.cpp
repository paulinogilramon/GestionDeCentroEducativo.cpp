#include "materia.h"
#include <iostream>
#include <fstream>
#include <iomanip>
#include <vector>

// Definición de estructuras
struct Materia {
    std::string nombre;
};

// Implementación TAD Materia
TMateriaPtr crearMateria(const std::string& nombre) {
    TMateriaPtr nueva = new Materia;
    nueva->nombre = nombre;
    return nueva;
}

void destruirMateria(TMateriaPtr& materia) {
    if (materia) {
        delete materia;
        materia = nullptr;
    }
}

std::string obtenerNombreMateria(TMateriaPtr materia) {
    return materia ? materia->nombre : "";
}

void modificarNombreMateria(TMateriaPtr materia, const std::string& nuevoNombre) {
    if (materia) {
        materia->nombre = nuevoNombre;
    }
}

// Implementación Lista de Materias
TListaMateriasPtr crearListaMaterias() {
    TListaMateriasPtr lista = new ListaMaterias;
    lista->primero = nullptr;
    return lista;
}

void destruirListaMaterias(TListaMateriasPtr& lista) {
    if (!lista) return;
    
    TNodoMateriaPtr actual = lista->primero;
    while (actual) {
        TNodoMateriaPtr siguiente = actual->siguiente;
        destruirMateria(actual->materia);
        delete actual;
        actual = siguiente;
    }
    delete lista;
    lista = nullptr;
}

void agregarMateria(TListaMateriasPtr lista, TMateriaPtr materia) {
    if (!lista || !materia) return;
    
    TNodoMateriaPtr nuevo = new NodoMateria;
    nuevo->materia = materia;
    nuevo->siguiente = lista->primero;
    lista->primero = nuevo;
}

bool eliminarMateria(TListaMateriasPtr lista, const std::string& nombre) {
    if (!lista || !lista->primero) return false;
    
    if (obtenerNombreMateria(lista->primero->materia) == nombre) {
        TNodoMateriaPtr temp = lista->primero;
        lista->primero = lista->primero->siguiente;
        destruirMateria(temp->materia);
        delete temp;
        return true;
    }
    
    TNodoMateriaPtr actual = lista->primero;
    while (actual->siguiente) {
        if (obtenerNombreMateria(actual->siguiente->materia) == nombre) {
            TNodoMateriaPtr temp = actual->siguiente;
            actual->siguiente = temp->siguiente;
            destruirMateria(temp->materia);
            delete temp;
            return true;
        }
        actual = actual->siguiente;
    }
    return false;
}

TMateriaPtr buscarMateria(TListaMateriasPtr lista, const std::string& nombre) {
    if (!lista) return nullptr;
    
    TNodoMateriaPtr actual = lista->primero;
    while (actual) {
        if (obtenerNombreMateria(actual->materia) == nombre) {
            return actual->materia;
        }
        actual = actual->siguiente;
    }
    return nullptr;
}

void mostrarMaterias(TListaMateriasPtr lista) {
    if (!lista || !lista->primero) {
        std::cout << "No hay materias registradas.\n";
        return;
    }
    
    std::cout << "\n=== MATERIAS ===\n";
    TNodoMateriaPtr actual = lista->primero;
    int contador = 1;
    while (actual) {
        std::cout << contador++ << ". " << obtenerNombreMateria(actual->materia) << "\n";
        actual = actual->siguiente;
    }
}

void mostrarMateriasTabla(TListaMateriasPtr lista) {
    if (!lista || !lista->primero) {
        std::cout << "No hay materias registradas.\n";
        return;
    }
    
    // Mostrar encabezado centrado
    std::cout << " ID | MATERIAS\n";
    std::cout << "--------------------------\n";
    
    // Mostrar cada materia con ID y alineación a la derecha
    TNodoMateriaPtr actual = lista->primero;
    int id = 0;
    while (actual) {
        std::cout << std::setw(3) << std::right << id << "| " << obtenerNombreMateria(actual->materia) << "\n";
        actual = actual->siguiente;
        id++;
    }
}

std::vector<std::string> obtenerNombresMaterias(TListaMateriasPtr lista) {
    std::vector<std::string> nombres;
    if (!lista || !lista->primero) {
        return nombres;
    }
    
    TNodoMateriaPtr actual = lista->primero;
    while (actual) {
        nombres.push_back(obtenerNombreMateria(actual->materia));
        actual = actual->siguiente;
    }
    return nombres;
}

bool estaVaciaListaMaterias(TListaMateriasPtr lista) {
    return !lista || !lista->primero;
}

void guardarMaterias(TListaMateriasPtr lista, const std::string& archivo) {
    std::ofstream file(archivo);
    if (!file.is_open()) return;
    
    TNodoMateriaPtr actual = lista->primero;
    while (actual) {
        file << obtenerNombreMateria(actual->materia) << "\n";
        actual = actual->siguiente;
    }
    file.close();
}

TListaMateriasPtr cargarMaterias(const std::string& archivo) {
    TListaMateriasPtr lista = crearListaMaterias();
    std::ifstream file(archivo);
    if (!file.is_open()) return lista;
    
    std::string nombre;
    while (std::getline(file, nombre)) {
        if (!nombre.empty()) {
            TMateriaPtr materia = crearMateria(nombre);
            agregarMateria(lista, materia);
        }
    }
    file.close();
    return lista;
}