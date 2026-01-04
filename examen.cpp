#include "examen.h"
#include <iostream>
#include <fstream>
#include <sstream>

// Definición de estructuras
struct Examen {
    std::string nombreCurso;
    TFecha fechaExamen;
};



// Implementación TAD Examen
TExamenPtr crearExamen(const std::string& nombreCurso, const TFecha& fechaExamen) {
    TExamenPtr nuevo = new Examen;
    nuevo->nombreCurso = nombreCurso;
    nuevo->fechaExamen = fechaExamen;
    return nuevo;
}

void destruirExamen(TExamenPtr& examen) {
    if (examen) {
        delete examen;
        examen = nullptr;
    }
}

std::string obtenerCursoExamen(TExamenPtr examen) {
    return examen ? examen->nombreCurso : "";
}

TFecha obtenerFechaExamen(TExamenPtr examen) {
    return examen ? examen->fechaExamen : crearFecha(0, 0, 0);
}

void modificarFechaExamen(TExamenPtr examen, const TFecha& nuevaFecha) {
    if (examen) {
        examen->fechaExamen = nuevaFecha;
    }
}

// Implementación Lista de Exámenes
TListaExamenesPtr crearListaExamenes() {
    TListaExamenesPtr lista = new ListaExamenes;
    lista->primero = nullptr;
    return lista;
}

void destruirListaExamenes(TListaExamenesPtr& lista) {
    if (!lista) return;
    
    TNodoExamenPtr actual = lista->primero;
    while (actual) {
        TNodoExamenPtr siguiente = actual->siguiente;
        destruirExamen(actual->examen);
        delete actual;
        actual = siguiente;
    }
    delete lista;
    lista = nullptr;
}

void agregarExamen(TListaExamenesPtr lista, TExamenPtr examen) {
    if (!lista || !examen) return;
    
    TNodoExamenPtr nuevo = new NodoExamen;
    nuevo->examen = examen;
    nuevo->siguiente = lista->primero;
    lista->primero = nuevo;
}

bool eliminarExamen(TListaExamenesPtr lista, const std::string& nombreCurso) {
    if (!lista || !lista->primero) return false;
    
    if (obtenerCursoExamen(lista->primero->examen) == nombreCurso) {
        TNodoExamenPtr temp = lista->primero;
        lista->primero = lista->primero->siguiente;
        destruirExamen(temp->examen);
        delete temp;
        return true;
    }
    
    TNodoExamenPtr actual = lista->primero;
    while (actual->siguiente) {
        if (obtenerCursoExamen(actual->siguiente->examen) == nombreCurso) {
            TNodoExamenPtr temp = actual->siguiente;
            actual->siguiente = temp->siguiente;
            destruirExamen(temp->examen);
            delete temp;
            return true;
        }
        actual = actual->siguiente;
    }
    return false;
}

bool eliminarExamen(TListaExamenesPtr lista, const std::string& nombreCurso, const TFecha& fecha) {
    if (!lista || !lista->primero) return false;
    
    if (obtenerCursoExamen(lista->primero->examen) == nombreCurso) {
        TFecha fechaExamen = obtenerFechaExamen(lista->primero->examen);
        if (fechaExamen.dia == fecha.dia && fechaExamen.mes == fecha.mes && fechaExamen.anio == fecha.anio) {
            TNodoExamenPtr temp = lista->primero;
            lista->primero = lista->primero->siguiente;
            destruirExamen(temp->examen);
            delete temp;
            return true;
        }
    }
    
    TNodoExamenPtr actual = lista->primero;
    while (actual->siguiente) {
        if (obtenerCursoExamen(actual->siguiente->examen) == nombreCurso) {
            TFecha fechaExamen = obtenerFechaExamen(actual->siguiente->examen);
            if (fechaExamen.dia == fecha.dia && fechaExamen.mes == fecha.mes && fechaExamen.anio == fecha.anio) {
                TNodoExamenPtr temp = actual->siguiente;
                actual->siguiente = temp->siguiente;
                destruirExamen(temp->examen);
                delete temp;
                return true;
            }
        }
        actual = actual->siguiente;
    }
    return false;
}

TExamenPtr buscarExamen(TListaExamenesPtr lista, const std::string& nombreCurso) {
    if (!lista) return nullptr;
    
    TNodoExamenPtr actual = lista->primero;
    while (actual) {
        if (obtenerCursoExamen(actual->examen) == nombreCurso) {
            return actual->examen;
        }
        actual = actual->siguiente;
    }
    return nullptr;
}

TExamenPtr buscarExamenPorFecha(TListaExamenesPtr lista, const std::string& nombreCurso, const TFecha& fecha) {
    if (!lista) return nullptr;
    
    TNodoExamenPtr actual = lista->primero;
    while (actual) {
        if (obtenerCursoExamen(actual->examen) == nombreCurso) {
            TFecha fechaExamen = obtenerFechaExamen(actual->examen);
            if (fechaExamen.dia == fecha.dia && fechaExamen.mes == fecha.mes && fechaExamen.anio == fecha.anio) {
                return actual->examen;
            }
        }
        actual = actual->siguiente;
    }
    return nullptr;
}

void mostrarExamenes(TListaExamenesPtr lista) {
    if (!lista || !lista->primero) {
        std::cout << "No hay exámenes registrados.\n";
        return;
    }
    
    std::cout << "\n=== EXÁMENES ===\n";
    TNodoExamenPtr actual = lista->primero;
    int contador = 1;
    while (actual) {
        std::cout << contador++ << ". Curso: " << obtenerCursoExamen(actual->examen)
                  << " - Fecha: " << fechaAString(obtenerFechaExamen(actual->examen)) << "\n";
        actual = actual->siguiente;
    }
}

void mostrarExamenesPorCurso(TListaExamenesPtr lista, const std::string& nombreCurso) {
    if (!lista || !lista->primero) {
        std::cout << "No hay exámenes para el curso " << nombreCurso << ".\n";
        return;
    }
    
    std::cout << "\n=== EXÁMENES DEL CURSO " << nombreCurso << " ===\n";
    TNodoExamenPtr actual = lista->primero;
    int contador = 1;
    bool encontrado = false;
    
    while (actual) {
        if (obtenerCursoExamen(actual->examen) == nombreCurso) {
            std::cout << contador++ << ". Fecha: " << fechaAString(obtenerFechaExamen(actual->examen)) << "\n";
            encontrado = true;
        }
        actual = actual->siguiente;
    }
    
    if (!encontrado) {
        std::cout << "No hay exámenes para el curso " << nombreCurso << ".\n";
    }
}

bool estaVaciaListaExamenes(TListaExamenesPtr lista) {
    return !lista || !lista->primero;
}

void guardarExamenes(TListaExamenesPtr lista, const std::string& archivo) {
    std::ofstream file(archivo);
    if (!file.is_open()) return;
    
    TNodoExamenPtr actual = lista->primero;
    while (actual) {
        file << obtenerCursoExamen(actual->examen) << "|"
             << fechaAString(obtenerFechaExamen(actual->examen)) << "\n";
        actual = actual->siguiente;
    }
    file.close();
}

TListaExamenesPtr cargarExamenes(const std::string& archivo) {
    TListaExamenesPtr lista = crearListaExamenes();
    std::ifstream file(archivo);
    if (!file.is_open()) return lista;
    
    std::string linea;
    while (std::getline(file, linea)) {
        if (!linea.empty()) {
            std::stringstream ss(linea);
            std::string curso, fechaStr;
            
            if (std::getline(ss, curso, '|') && std::getline(ss, fechaStr)) {
                TFecha fecha = stringAFecha(fechaStr);
                TExamenPtr examen = crearExamen(curso, fecha);
                agregarExamen(lista, examen);
            }
        }
    }
    file.close();
    return lista;
}