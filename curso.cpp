#include "curso.h"
#include <iostream>
#include <fstream>
#include <sstream>

// Definición de estructuras
struct Curso {
    std::string nombre;
    int puntajeMaximo;
    int edicion;
    int anio;
    std::string nombreAsignatura;
    std::string documentoDocente;
    TEstadoCurso estado;
};

// Implementación TAD Curso
TCursoPtr crearCurso(const std::string& nombre, int puntajeMaximo, int edicion, 
                    int anio, const std::string& nombreAsignatura, 
                    const std::string& documentoDocente) {
    TCursoPtr nuevo = new Curso;
    nuevo->nombre = nombre;
    nuevo->puntajeMaximo = puntajeMaximo;
    nuevo->edicion = edicion;
    nuevo->anio = anio;
    nuevo->nombreAsignatura = nombreAsignatura;
    nuevo->documentoDocente = documentoDocente;
    nuevo->estado = PENDIENTE;
    return nuevo;
}

void destruirCurso(TCursoPtr& curso) {
    if (curso) {
        delete curso;
        curso = nullptr;
    }
}

std::string obtenerNombreCurso(TCursoPtr curso) {
    return curso ? curso->nombre : "";
}

int obtenerPuntajeMaximoCurso(TCursoPtr curso) {
    return curso ? curso->puntajeMaximo : 0;
}

int obtenerEdicionCurso(TCursoPtr curso) {
    return curso ? curso->edicion : 0;
}

int obtenerAnioCurso(TCursoPtr curso) {
    return curso ? curso->anio : 0;
}

std::string obtenerAsignaturaCurso(TCursoPtr curso) {
    return curso ? curso->nombreAsignatura : "";
}

std::string obtenerDocenteCurso(TCursoPtr curso) {
    return curso ? curso->documentoDocente : "";
}

TEstadoCurso obtenerEstadoCurso(TCursoPtr curso) {
    return curso ? curso->estado : PENDIENTE;
}

void modificarNombreCurso(TCursoPtr curso, const std::string& nuevoNombre) {
    if (curso) curso->nombre = nuevoNombre;
}

void modificarPuntajeMaximoCurso(TCursoPtr curso, int nuevoPuntaje) {
    if (curso) curso->puntajeMaximo = nuevoPuntaje;
}

void modificarEdicionCurso(TCursoPtr curso, int nuevaEdicion) {
    if (curso) curso->edicion = nuevaEdicion;
}

void modificarAnioCurso(TCursoPtr curso, int nuevoAnio) {
    if (curso) curso->anio = nuevoAnio;
}

void modificarAsignaturaCurso(TCursoPtr curso, const std::string& nuevaAsignatura) {
    if (curso) curso->nombreAsignatura = nuevaAsignatura;
}

void asignarDocenteCurso(TCursoPtr curso, const std::string& documentoDocente) {
    if (curso) curso->documentoDocente = documentoDocente;
}

void cambiarEstadoCurso(TCursoPtr curso, TEstadoCurso nuevoEstado) {
    if (curso) curso->estado = nuevoEstado;
}

// Implementación Lista de Cursos
TListaCursosPtr crearListaCursos() {
    TListaCursosPtr lista = new ListaCursos;
    lista->primero = nullptr;
    return lista;
}

void destruirListaCursos(TListaCursosPtr& lista) {
    if (!lista) return;
    
    TNodoCursoPtr actual = lista->primero;
    while (actual) {
        TNodoCursoPtr siguiente = actual->siguiente;
        destruirCurso(actual->curso);
        delete actual;
        actual = siguiente;
    }
    delete lista;
    lista = nullptr;
}

void agregarCurso(TListaCursosPtr lista, TCursoPtr curso) {
    if (!lista || !curso) return;
    
    TNodoCursoPtr nuevo = new NodoCurso;
    nuevo->curso = curso;
    nuevo->siguiente = lista->primero;
    lista->primero = nuevo;
}

bool eliminarCurso(TListaCursosPtr lista, const std::string& nombre) {
    if (!lista || !lista->primero) return false;
    
    if (obtenerNombreCurso(lista->primero->curso) == nombre) {
        TNodoCursoPtr temp = lista->primero;
        lista->primero = lista->primero->siguiente;
        destruirCurso(temp->curso);
        delete temp;
        return true;
    }
    
    TNodoCursoPtr actual = lista->primero;
    while (actual->siguiente) {
        if (obtenerNombreCurso(actual->siguiente->curso) == nombre) {
            TNodoCursoPtr temp = actual->siguiente;
            actual->siguiente = temp->siguiente;
            destruirCurso(temp->curso);
            delete temp;
            return true;
        }
        actual = actual->siguiente;
    }
    return false;
}

bool eliminarCurso(TListaCursosPtr lista, const std::string& nombre, int edicion) {
    if (!lista || !lista->primero) return false;
    
    if (obtenerNombreCurso(lista->primero->curso) == nombre && 
        obtenerEdicionCurso(lista->primero->curso) == edicion) {
        TNodoCursoPtr temp = lista->primero;
        lista->primero = lista->primero->siguiente;
        destruirCurso(temp->curso);
        delete temp;
        return true;
    }
    
    TNodoCursoPtr actual = lista->primero;
    while (actual->siguiente) {
        if (obtenerNombreCurso(actual->siguiente->curso) == nombre &&
            obtenerEdicionCurso(actual->siguiente->curso) == edicion) {
            TNodoCursoPtr temp = actual->siguiente;
            actual->siguiente = temp->siguiente;
            destruirCurso(temp->curso);
            delete temp;
            return true;
        }
        actual = actual->siguiente;
    }
    return false;
}

TCursoPtr buscarCurso(TListaCursosPtr lista, const std::string& nombre) {
    if (!lista) return nullptr;
    
    TNodoCursoPtr actual = lista->primero;
    while (actual) {
        if (obtenerNombreCurso(actual->curso) == nombre) {
            return actual->curso;
        }
        actual = actual->siguiente;
    }
    return nullptr;
}

TCursoPtr buscarCursoPorNombreYEdicion(TListaCursosPtr lista, const std::string& nombre, int edicion) {
    if (!lista) return nullptr;
    
    TNodoCursoPtr actual = lista->primero;
    while (actual) {
        if (obtenerNombreCurso(actual->curso) == nombre && 
            obtenerEdicionCurso(actual->curso) == edicion) {
            return actual->curso;
        }
        actual = actual->siguiente;
    }
    return nullptr;
}

void mostrarCursos(TListaCursosPtr lista) {
    if (!lista || !lista->primero) {
        std::cout << "No hay cursos registrados.\n";
        return;
    }
    
    std::cout << "\n=== CURSOS ===\n";
    TNodoCursoPtr actual = lista->primero;
    int contador = 1;
    while (actual) {
        std::cout << contador++ << ". " << obtenerNombreCurso(actual->curso)
                  << " - " << obtenerAsignaturaCurso(actual->curso)
                  << " (" << estadoAString(obtenerEstadoCurso(actual->curso)) << ")\n";
        actual = actual->siguiente;
    }
}

void mostrarCursoDetallado(TCursoPtr curso) {
    if (!curso) return;
    
    std::cout << "\n=== DETALLES DEL CURSO ===\n";
    std::cout << "Nombre: " << obtenerNombreCurso(curso) << "\n";
    std::cout << "Asignatura: " << obtenerAsignaturaCurso(curso) << "\n";
    std::cout << "Puntaje Máximo: " << obtenerPuntajeMaximoCurso(curso) << "\n";
    std::cout << "Edición: " << obtenerEdicionCurso(curso) << "\n";
    std::cout << "Año: " << obtenerAnioCurso(curso) << "\n";
    std::cout << "Estado: " << estadoAString(obtenerEstadoCurso(curso)) << "\n";
    
    std::string docente = obtenerDocenteCurso(curso);
    if (docente.empty()) {
        std::cout << "Docente: Sin asignar\n";
    } else {
        std::cout << "Docente: " << docente << "\n";
    }
}

bool estaVaciaListaCursos(TListaCursosPtr lista) {
    return !lista || !lista->primero;
}

std::string estadoAString(TEstadoCurso estado) {
    switch (estado) {
        case PENDIENTE: return "Pendiente";
        case EN_CURSO: return "En Curso";
        case FINALIZADO: return "Finalizado";
        default: return "Desconocido";
    }
}

TEstadoCurso stringAEstado(const std::string& estadoStr) {
    if (estadoStr == "En Curso") return EN_CURSO;
    if (estadoStr == "Finalizado") return FINALIZADO;
    return PENDIENTE;
}

void guardarCursos(TListaCursosPtr lista, const std::string& archivo) {
    std::ofstream file(archivo);
    if (!file.is_open()) return;
    
    TNodoCursoPtr actual = lista->primero;
    while (actual) {
        file << obtenerNombreCurso(actual->curso) << "|"
             << obtenerPuntajeMaximoCurso(actual->curso) << "|"
             << obtenerEdicionCurso(actual->curso) << "|"
             << obtenerAnioCurso(actual->curso) << "|"
             << obtenerAsignaturaCurso(actual->curso) << "|"
             << obtenerDocenteCurso(actual->curso) << "|"
             << estadoAString(obtenerEstadoCurso(actual->curso)) << "\n";
        actual = actual->siguiente;
    }
    file.close();
}

TListaCursosPtr cargarCursos(const std::string& archivo) {
    TListaCursosPtr lista = crearListaCursos();
    std::ifstream file(archivo);
    if (!file.is_open()) return lista;
    
    std::string linea;
    while (std::getline(file, linea)) {
        if (!linea.empty()) {
            std::stringstream ss(linea);
            std::string nombre, asignatura, docente, estadoStr;
            int puntaje, edicion, anio;
            
            if (std::getline(ss, nombre, '|')) {
                std::string temp;
                if (std::getline(ss, temp, '|')) puntaje = std::stoi(temp);
                if (std::getline(ss, temp, '|')) edicion = std::stoi(temp);
                if (std::getline(ss, temp, '|')) anio = std::stoi(temp);
                if (std::getline(ss, asignatura, '|') &&
                    std::getline(ss, docente, '|') &&
                    std::getline(ss, estadoStr)) {
                    
                    TCursoPtr curso = crearCurso(nombre, puntaje, edicion, anio, asignatura, docente);
                    cambiarEstadoCurso(curso, stringAEstado(estadoStr));
                    agregarCurso(lista, curso);
                }
            }
        }
    }
    file.close();
    return lista;
}