#include "estudiante.h"
#include "inscripcion.h"
#include <iostream>
#include <fstream>
#include <sstream>

// Definición de estructuras
struct Estudiante {
    std::string nombre;
    std::string apellido;
    std::string documento;
    TFecha fechaNacimiento;
    TFecha fechaIngreso;
};



// Implementación TAD Estudiante
TEstudiantePtr crearEstudiante(const std::string& nombre, const std::string& apellido,
                              const std::string& documento, const TFecha& fechaNacimiento,
                              const TFecha& fechaIngreso) {
    TEstudiantePtr nuevo = new Estudiante;
    nuevo->nombre = nombre;
    nuevo->apellido = apellido;
    nuevo->documento = documento;
    nuevo->fechaNacimiento = fechaNacimiento;
    nuevo->fechaIngreso = fechaIngreso;
    return nuevo;
}

void destruirEstudiante(TEstudiantePtr& estudiante) {
    if (estudiante) {
        delete estudiante;
        estudiante = nullptr;
    }
}

std::string obtenerNombreEstudiante(TEstudiantePtr estudiante) {
    return estudiante ? estudiante->nombre : "";
}

std::string obtenerApellidoEstudiante(TEstudiantePtr estudiante) {
    return estudiante ? estudiante->apellido : "";
}

std::string obtenerDocumentoEstudiante(TEstudiantePtr estudiante) {
    return estudiante ? estudiante->documento : "";
}

TFecha obtenerFechaNacimientoEstudiante(TEstudiantePtr estudiante) {
    return estudiante ? estudiante->fechaNacimiento : crearFecha(0, 0, 0);
}

TFecha obtenerFechaIngresoEstudiante(TEstudiantePtr estudiante) {
    return estudiante ? estudiante->fechaIngreso : crearFecha(0, 0, 0);
}

int obtenerEdadEstudiante(TEstudiantePtr estudiante) {
    return estudiante ? calcularEdad(estudiante->fechaNacimiento) : 0;
}

void modificarNombreEstudiante(TEstudiantePtr estudiante, const std::string& nuevoNombre) {
    if (estudiante) estudiante->nombre = nuevoNombre;
}

void modificarApellidoEstudiante(TEstudiantePtr estudiante, const std::string& nuevoApellido) {
    if (estudiante) estudiante->apellido = nuevoApellido;
}

void modificarDocumentoEstudiante(TEstudiantePtr estudiante, const std::string& nuevoDocumento) {
    if (estudiante) estudiante->documento = nuevoDocumento;
}

void modificarFechaNacimientoEstudiante(TEstudiantePtr estudiante, const TFecha& nuevaFecha) {
    if (estudiante) estudiante->fechaNacimiento = nuevaFecha;
}

void modificarFechaIngresoEstudiante(TEstudiantePtr estudiante, const TFecha& nuevaFecha) {
    if (estudiante) estudiante->fechaIngreso = nuevaFecha;
}

// Implementación Lista de Estudiantes
TListaEstudiantesPtr crearListaEstudiantes() {
    TListaEstudiantesPtr lista = new ListaEstudiantes;
    lista->primero = nullptr;
    return lista;
}

void destruirListaEstudiantes(TListaEstudiantesPtr& lista) {
    if (!lista) return;
    
    TNodoEstudiantePtr actual = lista->primero;
    while (actual) {
        TNodoEstudiantePtr siguiente = actual->siguiente;
        destruirEstudiante(actual->estudiante);
        delete actual;
        actual = siguiente;
    }
    delete lista;
    lista = nullptr;
}

void agregarEstudiante(TListaEstudiantesPtr lista, TEstudiantePtr estudiante) {
    if (!lista || !estudiante) return;
    
    TNodoEstudiantePtr nuevo = new NodoEstudiante;
    nuevo->estudiante = estudiante;
    nuevo->siguiente = lista->primero;
    lista->primero = nuevo;
}

bool eliminarEstudiante(TListaEstudiantesPtr lista, const std::string& documento) {
    if (!lista || !lista->primero) return false;
    
    if (obtenerDocumentoEstudiante(lista->primero->estudiante) == documento) {
        TNodoEstudiantePtr temp = lista->primero;
        lista->primero = lista->primero->siguiente;
        destruirEstudiante(temp->estudiante);
        delete temp;
        return true;
    }
    
    TNodoEstudiantePtr actual = lista->primero;
    while (actual->siguiente) {
        if (obtenerDocumentoEstudiante(actual->siguiente->estudiante) == documento) {
            TNodoEstudiantePtr temp = actual->siguiente;
            actual->siguiente = temp->siguiente;
            destruirEstudiante(temp->estudiante);
            delete temp;
            return true;
        }
        actual = actual->siguiente;
    }
    return false;
}

TEstudiantePtr buscarEstudiante(TListaEstudiantesPtr lista, const std::string& documento) {
    if (!lista) return nullptr;
    
    TNodoEstudiantePtr actual = lista->primero;
    while (actual) {
        if (obtenerDocumentoEstudiante(actual->estudiante) == documento) {
            return actual->estudiante;
        }
        actual = actual->siguiente;
    }
    return nullptr;
}

void mostrarEstudiantes(TListaEstudiantesPtr lista) {
    if (!lista || !lista->primero) {
        std::cout << "No hay estudiantes registrados.\n";
        return;
    }
    
    std::cout << "\n=== ESTUDIANTES ===\n";
    TNodoEstudiantePtr actual = lista->primero;
    int contador = 1;
    while (actual) {
        std::cout << contador++ << ". " << obtenerApellidoEstudiante(actual->estudiante)
                  << ", " << obtenerNombreEstudiante(actual->estudiante)
                  << " (Doc: " << obtenerDocumentoEstudiante(actual->estudiante)
                  << ", Edad: " << obtenerEdadEstudiante(actual->estudiante) << ")\n";
        actual = actual->siguiente;
    }
}

void mostrarEstudianteDetallado(TEstudiantePtr estudiante) {
    if (!estudiante) return;
    
    std::cout << "\n=== DATOS DEL ESTUDIANTE ===\n";
    std::cout << "Nombre: " << obtenerNombreEstudiante(estudiante) << "\n";
    std::cout << "Apellido: " << obtenerApellidoEstudiante(estudiante) << "\n";
    std::cout << "Documento: " << obtenerDocumentoEstudiante(estudiante) << "\n";
    std::cout << "Fecha de Nacimiento: " << fechaAString(obtenerFechaNacimientoEstudiante(estudiante)) << "\n";
    std::cout << "Edad: " << obtenerEdadEstudiante(estudiante) << " años\n";
    std::cout << "Fecha de Ingreso: " << fechaAString(obtenerFechaIngresoEstudiante(estudiante)) << "\n";
}

bool estaVaciaListaEstudiantes(TListaEstudiantesPtr lista) {
    return !lista || !lista->primero;
}



void mostrarEstudiantesConCursos(TListaEstudiantesPtr estudiantes, TListaInscripcionesPtr inscripciones) {
    if (!estudiantes || !estudiantes->primero) {
        std::cout << "No hay estudiantes registrados.\n";
        return;
    }
    
    std::cout << "\n=== ESTUDIANTES Y SUS CURSOS ===\n";
    TNodoEstudiantePtr actual = estudiantes->primero;
    int contador = 1;
    
    while (actual) {
        std::cout << contador++ << ". " << obtenerApellidoEstudiante(actual->estudiante)
                  << ", " << obtenerNombreEstudiante(actual->estudiante)
                  << " (Doc: " << obtenerDocumentoEstudiante(actual->estudiante) << ")\n";
        
        std::string documento = obtenerDocumentoEstudiante(actual->estudiante);
        TNodoInscripcionPtr inscr = inscripciones ? inscripciones->primero : nullptr;
        bool tieneCursos = false;
        
        while (inscr) {
            if (obtenerEstudianteInscripcionCompleta(inscr->inscripcion) == documento) {
                if (!tieneCursos) {
                    std::cout << "   Cursos: ";
                    tieneCursos = true;
                } else {
                    std::cout << ", ";
                }
                std::cout << obtenerCursoInscripcionCompleta(inscr->inscripcion);
            }
            inscr = inscr->siguiente;
        }
        
        if (!tieneCursos) {
            std::cout << "   Sin cursos asignados";
        }
        std::cout << "\n";
        actual = actual->siguiente;
    }
}

void mostrarCursosEstudiante(TListaInscripcionesPtr inscripciones, const std::string& documento) {
    if (!inscripciones) {
        std::cout << "El estudiante no está inscrito en ningún curso.\n";
        return;
    }
    
    std::cout << "\n=== CURSOS DEL ESTUDIANTE ===\n";
    TNodoInscripcionPtr actual = inscripciones->primero;
    int contador = 1;
    bool encontrado = false;
    
    while (actual) {
        if (obtenerEstudianteInscripcionCompleta(actual->inscripcion) == documento) {
            std::cout << contador++ << ". " << obtenerCursoInscripcionCompleta(actual->inscripcion) << "\n";
            encontrado = true;
        }
        actual = actual->siguiente;
    }
    
    if (!encontrado) {
        std::cout << "El estudiante no está inscrito en ningún curso.\n";
    }
}

// Persistencia
void guardarEstudiantes(TListaEstudiantesPtr lista, const std::string& archivo) {
    std::ofstream file(archivo);
    if (!file.is_open()) return;
    
    TNodoEstudiantePtr actual = lista->primero;
    while (actual) {
        file << obtenerNombreEstudiante(actual->estudiante) << "|"
             << obtenerApellidoEstudiante(actual->estudiante) << "|"
             << obtenerDocumentoEstudiante(actual->estudiante) << "|"
             << fechaAString(obtenerFechaNacimientoEstudiante(actual->estudiante)) << "|"
             << fechaAString(obtenerFechaIngresoEstudiante(actual->estudiante)) << "\n";
        actual = actual->siguiente;
    }
    file.close();
}

TListaEstudiantesPtr cargarEstudiantes(const std::string& archivo) {
    TListaEstudiantesPtr lista = crearListaEstudiantes();
    std::ifstream file(archivo);
    if (!file.is_open()) return lista;
    
    std::string linea;
    while (std::getline(file, linea)) {
        if (!linea.empty()) {
            std::stringstream ss(linea);
            std::string nombre, apellido, documento, fechaNacStr, fechaIngStr;
            
            if (std::getline(ss, nombre, '|') &&
                std::getline(ss, apellido, '|') &&
                std::getline(ss, documento, '|') &&
                std::getline(ss, fechaNacStr, '|') &&
                std::getline(ss, fechaIngStr)) {
                
                TFecha fechaNac = stringAFecha(fechaNacStr);
                TFecha fechaIng = stringAFecha(fechaIngStr);
                
                TEstudiantePtr estudiante = crearEstudiante(nombre, apellido, documento,
                                                          fechaNac, fechaIng);
                agregarEstudiante(lista, estudiante);
            }
        }
    }
    file.close();
    return lista;
}

