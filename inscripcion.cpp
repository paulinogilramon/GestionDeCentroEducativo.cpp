#include "inscripcion.h"
#include <iostream>
#include <fstream>
#include <sstream>

// Redefinición de estructuras para inscripciones completas
struct Inscripcion {
    std::string documentoEstudiante;
    std::string nombreCurso;
    float nota;
    TEstadoInscripcion estado;
};

struct InscripcionExamen {
    std::string documentoEstudiante;
    std::string nombreCurso;
    float nota;
};

struct InscripcionDocente {
    std::string documentoDocente;
    std::string nombreCurso;
    int edicion;
};

// Implementación TAD Inscripción Completa
TInscripcionPtr crearInscripcionCompleta(const std::string& documentoEstudiante, 
                                        const std::string& nombreCurso, 
                                        float nota, 
                                        TEstadoInscripcion estado) {
    TInscripcionPtr nueva = new Inscripcion;
    nueva->documentoEstudiante = documentoEstudiante;
    nueva->nombreCurso = nombreCurso;
    nueva->nota = nota;
    nueva->estado = estado;
    return nueva;
}

void destruirInscripcionCompleta(TInscripcionPtr& inscripcion) {
    if (inscripcion) {
        delete inscripcion;
        inscripcion = nullptr;
    }
}

std::string obtenerEstudianteInscripcionCompleta(TInscripcionPtr inscripcion) {
    return inscripcion ? inscripcion->documentoEstudiante : "";
}

std::string obtenerCursoInscripcionCompleta(TInscripcionPtr inscripcion) {
    return inscripcion ? inscripcion->nombreCurso : "";
}

float obtenerNotaInscripcion(TInscripcionPtr inscripcion) {
    return inscripcion ? inscripcion->nota : 0.0f;
}

TEstadoInscripcion obtenerEstadoInscripcion(TInscripcionPtr inscripcion) {
    return inscripcion ? inscripcion->estado : CURSANDO;
}

void modificarNotaInscripcion(TInscripcionPtr inscripcion, float nuevaNota) {
    if (inscripcion) inscripcion->nota = nuevaNota;
}

void modificarEstadoInscripcion(TInscripcionPtr inscripcion, TEstadoInscripcion nuevoEstado) {
    if (inscripcion) inscripcion->estado = nuevoEstado;
}

// Implementación TAD Inscripción a Examen
TInscripcionExamenPtr crearInscripcionExamen(const std::string& documentoEstudiante,
                                            const std::string& nombreCurso,
                                            float nota) {
    TInscripcionExamenPtr nueva = new InscripcionExamen;
    nueva->documentoEstudiante = documentoEstudiante;
    nueva->nombreCurso = nombreCurso;
    nueva->nota = nota;
    return nueva;
}

void destruirInscripcionExamen(TInscripcionExamenPtr& inscripcion) {
    if (inscripcion) {
        delete inscripcion;
        inscripcion = nullptr;
    }
}

std::string obtenerEstudianteInscripcionExamen(TInscripcionExamenPtr inscripcion) {
    return inscripcion ? inscripcion->documentoEstudiante : "";
}

std::string obtenerCursoInscripcionExamen(TInscripcionExamenPtr inscripcion) {
    return inscripcion ? inscripcion->nombreCurso : "";
}

float obtenerNotaInscripcionExamen(TInscripcionExamenPtr inscripcion) {
    return inscripcion ? inscripcion->nota : 0.0f;
}

void modificarNotaInscripcionExamen(TInscripcionExamenPtr inscripcion, float nuevaNota) {
    if (inscripcion) inscripcion->nota = nuevaNota;
}

// Implementación Lista de Inscripciones a Curso
TListaInscripcionesPtr crearListaInscripciones() {
    TListaInscripcionesPtr lista = new ListaInscripciones;
    lista->primero = nullptr;
    return lista;
}

void destruirListaInscripciones(TListaInscripcionesPtr& lista) {
    if (!lista) return;
    
    TNodoInscripcionPtr actual = lista->primero;
    while (actual) {
        TNodoInscripcionPtr siguiente = actual->siguiente;
        destruirInscripcionCompleta(actual->inscripcion);
        delete actual;
        actual = siguiente;
    }
    delete lista;
    lista = nullptr;
}

void agregarInscripcion(TListaInscripcionesPtr lista, TInscripcionPtr inscripcion) {
    if (!lista || !inscripcion) return;
    
    TNodoInscripcionPtr nuevo = new NodoInscripcion;
    nuevo->inscripcion = inscripcion;
    nuevo->siguiente = lista->primero;
    lista->primero = nuevo;
}

bool eliminarInscripcion(TListaInscripcionesPtr lista, const std::string& documento, const std::string& curso) {
    if (!lista || !lista->primero) return false;
    
    if (obtenerEstudianteInscripcionCompleta(lista->primero->inscripcion) == documento &&
        obtenerCursoInscripcionCompleta(lista->primero->inscripcion) == curso) {
        TNodoInscripcionPtr temp = lista->primero;
        lista->primero = lista->primero->siguiente;
        destruirInscripcionCompleta(temp->inscripcion);
        delete temp;
        return true;
    }
    
    TNodoInscripcionPtr actual = lista->primero;
    while (actual->siguiente) {
        if (obtenerEstudianteInscripcionCompleta(actual->siguiente->inscripcion) == documento &&
            obtenerCursoInscripcionCompleta(actual->siguiente->inscripcion) == curso) {
            TNodoInscripcionPtr temp = actual->siguiente;
            actual->siguiente = temp->siguiente;
            destruirInscripcionCompleta(temp->inscripcion);
            delete temp;
            return true;
        }
        actual = actual->siguiente;
    }
    return false;
}

bool estaInscrito(TListaInscripcionesPtr lista, const std::string& documento, const std::string& curso) {
    if (!lista) return false;
    
    TNodoInscripcionPtr actual = lista->primero;
    while (actual) {
        if (obtenerEstudianteInscripcionCompleta(actual->inscripcion) == documento &&
            obtenerCursoInscripcionCompleta(actual->inscripcion) == curso) {
            return true;
        }
        actual = actual->siguiente;
    }
    return false;
}

// Implementación Lista de Inscripciones a Examen
TListaInscripcionesExamenPtr crearListaInscripcionesExamen() {
    TListaInscripcionesExamenPtr lista = new ListaInscripcionesExamen;
    lista->primero = nullptr;
    return lista;
}

void destruirListaInscripcionesExamen(TListaInscripcionesExamenPtr& lista) {
    if (!lista) return;
    
    TNodoInscripcionExamenPtr actual = lista->primero;
    while (actual) {
        TNodoInscripcionExamenPtr siguiente = actual->siguiente;
        destruirInscripcionExamen(actual->inscripcion);
        delete actual;
        actual = siguiente;
    }
    delete lista;
    lista = nullptr;
}

void agregarInscripcionExamen(TListaInscripcionesExamenPtr lista, TInscripcionExamenPtr inscripcion) {
    if (!lista || !inscripcion) return;
    
    TNodoInscripcionExamenPtr nuevo = new NodoInscripcionExamen;
    nuevo->inscripcion = inscripcion;
    nuevo->siguiente = lista->primero;
    lista->primero = nuevo;
}

bool eliminarInscripcionExamen(TListaInscripcionesExamenPtr lista, const std::string& documento, const std::string& curso) {
    if (!lista || !lista->primero) return false;
    
    if (obtenerEstudianteInscripcionExamen(lista->primero->inscripcion) == documento &&
        obtenerCursoInscripcionExamen(lista->primero->inscripcion) == curso) {
        TNodoInscripcionExamenPtr temp = lista->primero;
        lista->primero = lista->primero->siguiente;
        destruirInscripcionExamen(temp->inscripcion);
        delete temp;
        return true;
    }
    
    TNodoInscripcionExamenPtr actual = lista->primero;
    while (actual->siguiente) {
        if (obtenerEstudianteInscripcionExamen(actual->siguiente->inscripcion) == documento &&
            obtenerCursoInscripcionExamen(actual->siguiente->inscripcion) == curso) {
            TNodoInscripcionExamenPtr temp = actual->siguiente;
            actual->siguiente = temp->siguiente;
            destruirInscripcionExamen(temp->inscripcion);
            delete temp;
            return true;
        }
        actual = actual->siguiente;
    }
    return false;
}

bool estaInscritoExamen(TListaInscripcionesExamenPtr lista, const std::string& documento, const std::string& curso) {
    if (!lista) return false;
    
    TNodoInscripcionExamenPtr actual = lista->primero;
    while (actual) {
        if (obtenerEstudianteInscripcionExamen(actual->inscripcion) == documento &&
            obtenerCursoInscripcionExamen(actual->inscripcion) == curso) {
            return true;
        }
        actual = actual->siguiente;
    }
    return false;
}

// Utilidades
std::string estadoInscripcionAString(TEstadoInscripcion estado) {
    switch (estado) {
        case CURSANDO: return "CURSANDO";
        case APROBADA: return "APROBADA";
        case REPROBADA: return "REPROBADA";
        case EXAMEN: return "EXAMEN";
        default: return "CURSANDO";
    }
}

TEstadoInscripcion stringAEstadoInscripcion(const std::string& estadoStr) {
    if (estadoStr == "APROBADA") return APROBADA;
    if (estadoStr == "REPROBADA") return REPROBADA;
    if (estadoStr == "EXAMEN") return EXAMEN;
    return CURSANDO;
}

// Consultas avanzadas
void mostrarInscripcionesCursos(TListaInscripcionesPtr inscripciones) {
    if (!inscripciones || !inscripciones->primero) {
        std::cout << "No hay inscripciones a cursos.\n";
        return;
    }
    
    std::cout << "\n=== INSCRIPCIONES A CURSOS ===\n";
    TNodoInscripcionPtr actual = inscripciones->primero;
    int contador = 1;
    
    while (actual) {
        std::cout << contador++ << ". Curso: " << obtenerCursoInscripcionCompleta(actual->inscripcion)
                  << ", Estudiante: " << obtenerEstudianteInscripcionCompleta(actual->inscripcion)
                  << ", Nota: " << obtenerNotaInscripcion(actual->inscripcion)
                  << ", Estado: " << estadoInscripcionAString(obtenerEstadoInscripcion(actual->inscripcion)) << "\n";
        actual = actual->siguiente;
    }
}

void mostrarInscripcionesCursosEstudiante(TListaInscripcionesPtr inscripciones, const std::string& documento) {
    if (!inscripciones) {
        std::cout << "No hay inscripciones para el estudiante.\n";
        return;
    }
    
    std::cout << "\n=== INSCRIPCIONES DEL ESTUDIANTE " << documento << " ===\n";
    TNodoInscripcionPtr actual = inscripciones->primero;
    int contador = 1;
    bool encontrado = false;
    
    while (actual) {
        if (obtenerEstudianteInscripcionCompleta(actual->inscripcion) == documento) {
            std::cout << contador++ << ". Curso: " << obtenerCursoInscripcionCompleta(actual->inscripcion)
                      << ", Nota: " << obtenerNotaInscripcion(actual->inscripcion)
                      << ", Estado: " << estadoInscripcionAString(obtenerEstadoInscripcion(actual->inscripcion)) << "\n";
            encontrado = true;
        }
        actual = actual->siguiente;
    }
    
    if (!encontrado) {
        std::cout << "No hay inscripciones para el estudiante " << documento << ".\n";
    }
}

void mostrarInscripcionesCursoEspecifico(TListaInscripcionesPtr inscripciones, const std::string& nombreCurso) {
    if (!inscripciones) {
        std::cout << "No hay inscripciones para el curso.\n";
        return;
    }
    
    std::cout << "\n=== INSCRIPCIONES DEL CURSO " << nombreCurso << " ===\n";
    TNodoInscripcionPtr actual = inscripciones->primero;
    int contador = 1;
    bool encontrado = false;
    
    while (actual) {
        if (obtenerCursoInscripcionCompleta(actual->inscripcion) == nombreCurso) {
            std::cout << contador++ << ". Estudiante: " << obtenerEstudianteInscripcionCompleta(actual->inscripcion)
                      << ", Nota: " << obtenerNotaInscripcion(actual->inscripcion)
                      << ", Estado: " << estadoInscripcionAString(obtenerEstadoInscripcion(actual->inscripcion)) << "\n";
            encontrado = true;
        }
        actual = actual->siguiente;
    }
    
    if (!encontrado) {
        std::cout << "No hay inscripciones para el curso " << nombreCurso << ".\n";
    }
}

void mostrarInscripcionesExamenes(TListaInscripcionesExamenPtr inscripciones) {
    if (!inscripciones || !inscripciones->primero) {
        std::cout << "No hay inscripciones a exámenes.\n";
        return;
    }
    
    std::cout << "\n=== INSCRIPCIONES A EXÁMENES ===\n";
    TNodoInscripcionExamenPtr actual = inscripciones->primero;
    int contador = 1;
    
    while (actual) {
        std::cout << contador++ << ". Curso: " << obtenerCursoInscripcionExamen(actual->inscripcion)
                  << ", Estudiante: " << obtenerEstudianteInscripcionExamen(actual->inscripcion)
                  << ", Nota: " << obtenerNotaInscripcionExamen(actual->inscripcion) << "\n";
        actual = actual->siguiente;
    }
}

void mostrarInscripcionesExamenesEstudiante(TListaInscripcionesExamenPtr inscripciones, const std::string& documento) {
    if (!inscripciones) {
        std::cout << "No hay inscripciones a exámenes para el estudiante.\n";
        return;
    }
    
    std::cout << "\n=== INSCRIPCIONES A EXÁMENES DEL ESTUDIANTE " << documento << " ===\n";
    TNodoInscripcionExamenPtr actual = inscripciones->primero;
    int contador = 1;
    bool encontrado = false;
    
    while (actual) {
        if (obtenerEstudianteInscripcionExamen(actual->inscripcion) == documento) {
            std::cout << contador++ << ". Curso: " << obtenerCursoInscripcionExamen(actual->inscripcion)
                      << ", Nota: " << obtenerNotaInscripcionExamen(actual->inscripcion) << "\n";
            encontrado = true;
        }
        actual = actual->siguiente;
    }
    
    if (!encontrado) {
        std::cout << "No hay inscripciones a exámenes para el estudiante " << documento << ".\n";
    }
}

void mostrarInscripcionesExamenesCurso(TListaInscripcionesExamenPtr inscripciones, const std::string& nombreCurso) {
    if (!inscripciones) {
        std::cout << "No hay inscripciones a exámenes para el curso.\n";
        return;
    }
    
    std::cout << "\n=== INSCRIPCIONES A EXÁMENES DEL CURSO " << nombreCurso << " ===\n";
    TNodoInscripcionExamenPtr actual = inscripciones->primero;
    int contador = 1;
    bool encontrado = false;
    
    while (actual) {
        if (obtenerCursoInscripcionExamen(actual->inscripcion) == nombreCurso) {
            std::cout << contador++ << ". Estudiante: " << obtenerEstudianteInscripcionExamen(actual->inscripcion)
                      << ", Nota: " << obtenerNotaInscripcionExamen(actual->inscripcion) << "\n";
            encontrado = true;
        }
        actual = actual->siguiente;
    }
    
    if (!encontrado) {
        std::cout << "No hay inscripciones a exámenes para el curso " << nombreCurso << ".\n";
    }
}

// Persistencia
void guardarInscripcionesCompletas(TListaInscripcionesPtr lista, const std::string& archivo) {
    std::ofstream file(archivo);
    if (!file.is_open()) return;
    
    TNodoInscripcionPtr actual = lista->primero;
    while (actual) {
        file << obtenerEstudianteInscripcionCompleta(actual->inscripcion) << "|"
             << obtenerCursoInscripcionCompleta(actual->inscripcion) << "|"
             << obtenerNotaInscripcion(actual->inscripcion) << "|"
             << estadoInscripcionAString(obtenerEstadoInscripcion(actual->inscripcion)) << "\n";
        actual = actual->siguiente;
    }
    file.close();
}

TListaInscripcionesPtr cargarInscripcionesCompletas(const std::string& archivo) {
    TListaInscripcionesPtr lista = crearListaInscripciones();
    std::ifstream file(archivo);
    if (!file.is_open()) return lista;
    
    std::string linea;
    while (std::getline(file, linea)) {
        if (!linea.empty()) {
            std::stringstream ss(linea);
            std::string documento, curso, notaStr, estadoStr;
            
            if (std::getline(ss, documento, '|') &&
                std::getline(ss, curso, '|') &&
                std::getline(ss, notaStr, '|') &&
                std::getline(ss, estadoStr)) {
                
                float nota = std::stof(notaStr);
                TEstadoInscripcion estado = stringAEstadoInscripcion(estadoStr);
                
                TInscripcionPtr inscripcion = crearInscripcionCompleta(documento, curso, nota, estado);
                agregarInscripcion(lista, inscripcion);
            }
        }
    }
    file.close();
    return lista;
}

void guardarInscripcionesExamenes(TListaInscripcionesExamenPtr lista, const std::string& archivo) {
    std::ofstream file(archivo);
    if (!file.is_open()) return;
    
    TNodoInscripcionExamenPtr actual = lista->primero;
    while (actual) {
        file << obtenerEstudianteInscripcionExamen(actual->inscripcion) << "|"
             << obtenerCursoInscripcionExamen(actual->inscripcion) << "|"
             << obtenerNotaInscripcionExamen(actual->inscripcion) << "\n";
        actual = actual->siguiente;
    }
    file.close();
}

TListaInscripcionesExamenPtr cargarInscripcionesExamenes(const std::string& archivo) {
    TListaInscripcionesExamenPtr lista = crearListaInscripcionesExamen();
    std::ifstream file(archivo);
    if (!file.is_open()) return lista;
    
    std::string linea;
    while (std::getline(file, linea)) {
        if (!linea.empty()) {
            std::stringstream ss(linea);
            std::string documento, curso, notaStr;
            
            if (std::getline(ss, documento, '|') &&
                std::getline(ss, curso, '|') &&
                std::getline(ss, notaStr)) {
                
                float nota = std::stof(notaStr);
                TInscripcionExamenPtr inscripcion = crearInscripcionExamen(documento, curso, nota);
                agregarInscripcionExamen(lista, inscripcion);
            }
        }
    }
    file.close();
    return lista;
}
// Implementación TAD Inscripción de Docente
TInscripcionDocentePtr crearInscripcionDocente(const std::string& documentoDocente, const std::string& nombreCurso, int edicion) {
    TInscripcionDocentePtr nueva = new InscripcionDocente;
    nueva->documentoDocente = documentoDocente;
    nueva->nombreCurso = nombreCurso;
    nueva->edicion = edicion;
    return nueva;
}

void destruirInscripcionDocente(TInscripcionDocentePtr& inscripcion) {
    if (inscripcion) {
        delete inscripcion;
        inscripcion = nullptr;
    }
}

std::string obtenerDocenteInscripcionDocente(TInscripcionDocentePtr inscripcion) {
    return inscripcion ? inscripcion->documentoDocente : "";
}

std::string obtenerCursoInscripcionDocente(TInscripcionDocentePtr inscripcion) {
    return inscripcion ? inscripcion->nombreCurso : "";
}

int obtenerEdicionInscripcionDocente(TInscripcionDocentePtr inscripcion) {
    return inscripcion ? inscripcion->edicion : 0;
}

// Implementación Lista de Inscripciones de Docente
TListaInscripcionesDocentePtr crearListaInscripcionesDocente() {
    TListaInscripcionesDocentePtr lista = new ListaInscripcionesDocente;
    lista->primero = nullptr;
    return lista;
}

void destruirListaInscripcionesDocente(TListaInscripcionesDocentePtr& lista) {
    if (!lista) return;
    
    TNodoInscripcionDocentePtr actual = lista->primero;
    while (actual) {
        TNodoInscripcionDocentePtr siguiente = actual->siguiente;
        destruirInscripcionDocente(actual->inscripcion);
        delete actual;
        actual = siguiente;
    }
    delete lista;
    lista = nullptr;
}

void agregarInscripcionDocente(TListaInscripcionesDocentePtr lista, TInscripcionDocentePtr inscripcion) {
    if (!lista || !inscripcion) return;
    
    TNodoInscripcionDocentePtr nuevo = new NodoInscripcionDocente;
    nuevo->inscripcion = inscripcion;
    nuevo->siguiente = lista->primero;
    lista->primero = nuevo;
}

bool eliminarInscripcionDocente(TListaInscripcionesDocentePtr lista, const std::string& documento, const std::string& curso, int edicion) {
    if (!lista || !lista->primero) return false;
    
    if (obtenerDocenteInscripcionDocente(lista->primero->inscripcion) == documento &&
        obtenerCursoInscripcionDocente(lista->primero->inscripcion) == curso &&
        obtenerEdicionInscripcionDocente(lista->primero->inscripcion) == edicion) {
        TNodoInscripcionDocentePtr temp = lista->primero;
        lista->primero = lista->primero->siguiente;
        destruirInscripcionDocente(temp->inscripcion);
        delete temp;
        return true;
    }
    
    TNodoInscripcionDocentePtr actual = lista->primero;
    while (actual->siguiente) {
        if (obtenerDocenteInscripcionDocente(actual->siguiente->inscripcion) == documento &&
            obtenerCursoInscripcionDocente(actual->siguiente->inscripcion) == curso &&
            obtenerEdicionInscripcionDocente(actual->siguiente->inscripcion) == edicion) {
            TNodoInscripcionDocentePtr temp = actual->siguiente;
            actual->siguiente = temp->siguiente;
            destruirInscripcionDocente(temp->inscripcion);
            delete temp;
            return true;
        }
        actual = actual->siguiente;
    }
    return false;
}

bool estaInscritoDocente(TListaInscripcionesDocentePtr lista, const std::string& documento, const std::string& curso, int edicion) {
    if (!lista) return false;
    
    TNodoInscripcionDocentePtr actual = lista->primero;
    while (actual) {
        if (obtenerDocenteInscripcionDocente(actual->inscripcion) == documento &&
            obtenerCursoInscripcionDocente(actual->inscripcion) == curso &&
            obtenerEdicionInscripcionDocente(actual->inscripcion) == edicion) {
            return true;
        }
        actual = actual->siguiente;
    }
    return false;
}

// Funciones auxiliares para eliminar todas las inscripciones de un estudiante
void eliminarTodasInscripcionesEstudiante(TListaInscripcionesPtr lista, const std::string& documento) {
    if (!lista) return;
    
    TNodoInscripcionPtr actual = lista->primero;
    TNodoInscripcionPtr anterior = nullptr;
    
    while (actual) {
        if (obtenerEstudianteInscripcionCompleta(actual->inscripcion) == documento) {
            TNodoInscripcionPtr temp = actual;
            if (anterior) {
                anterior->siguiente = actual->siguiente;
            } else {
                lista->primero = actual->siguiente;
            }
            actual = actual->siguiente;
            destruirInscripcionCompleta(temp->inscripcion);
            delete temp;
        } else {
            anterior = actual;
            actual = actual->siguiente;
        }
    }
}

void eliminarTodasInscripcionesExamenEstudiante(TListaInscripcionesExamenPtr lista, const std::string& documento) {
    if (!lista) return;
    
    TNodoInscripcionExamenPtr actual = lista->primero;
    TNodoInscripcionExamenPtr anterior = nullptr;
    
    while (actual) {
        if (obtenerEstudianteInscripcionExamen(actual->inscripcion) == documento) {
            TNodoInscripcionExamenPtr temp = actual;
            if (anterior) {
                anterior->siguiente = actual->siguiente;
            } else {
                lista->primero = actual->siguiente;
            }
            actual = actual->siguiente;
            destruirInscripcionExamen(temp->inscripcion);
            delete temp;
        } else {
            anterior = actual;
            actual = actual->siguiente;
        }
    }
}

void eliminarTodasInscripcionesExamenCurso(TListaInscripcionesExamenPtr lista, const std::string& nombreCurso) {
    if (!lista) return;
    
    TNodoInscripcionExamenPtr actual = lista->primero;
    TNodoInscripcionExamenPtr anterior = nullptr;
    
    while (actual) {
        if (obtenerCursoInscripcionExamen(actual->inscripcion) == nombreCurso) {
            TNodoInscripcionExamenPtr temp = actual;
            if (anterior) {
                anterior->siguiente = actual->siguiente;
            } else {
                lista->primero = actual->siguiente;
            }
            actual = actual->siguiente;
            destruirInscripcionExamen(temp->inscripcion);
            delete temp;
        } else {
            anterior = actual;
            actual = actual->siguiente;
        }
    }
}