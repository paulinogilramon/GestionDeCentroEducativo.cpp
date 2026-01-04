#include "docente.h"
#include <iostream>
#include <fstream>
#include <sstream>

// Definición de estructuras
struct Docente {
    std::string nombre;
    std::string apellido;
    std::string documento;
    TFecha fechaNacimiento;
    std::string grado;
    TFecha fechaIngreso;
};



// Implementación TAD Docente
TDocentePtr crearDocente(const std::string& nombre, const std::string& apellido, 
                        const std::string& documento, const TFecha& fechaNacimiento,
                        const std::string& grado, const TFecha& fechaIngreso) {
    TDocentePtr nuevo = new Docente;
    nuevo->nombre = nombre;
    nuevo->apellido = apellido;
    nuevo->documento = documento;
    nuevo->fechaNacimiento = fechaNacimiento;
    nuevo->grado = grado;
    nuevo->fechaIngreso = fechaIngreso;
    return nuevo;
}

void destruirDocente(TDocentePtr& docente) {
    if (docente) {
        delete docente;
        docente = nullptr;
    }
}

std::string obtenerNombreDocente(TDocentePtr docente) {
    return docente ? docente->nombre : "";
}

std::string obtenerApellidoDocente(TDocentePtr docente) {
    return docente ? docente->apellido : "";
}

std::string obtenerDocumentoDocente(TDocentePtr docente) {
    return docente ? docente->documento : "";
}

TFecha obtenerFechaNacimientoDocente(TDocentePtr docente) {
    return docente ? docente->fechaNacimiento : crearFecha(0, 0, 0);
}

std::string obtenerGradoDocente(TDocentePtr docente) {
    return docente ? docente->grado : "";
}

TFecha obtenerFechaIngresoDocente(TDocentePtr docente) {
    return docente ? docente->fechaIngreso : crearFecha(0, 0, 0);
}

int obtenerEdadDocente(TDocentePtr docente) {
    return docente ? calcularEdad(docente->fechaNacimiento) : 0;
}

void modificarNombreDocente(TDocentePtr docente, const std::string& nuevoNombre) {
    if (docente) docente->nombre = nuevoNombre;
}

void modificarApellidoDocente(TDocentePtr docente, const std::string& nuevoApellido) {
    if (docente) docente->apellido = nuevoApellido;
}

void modificarDocumentoDocente(TDocentePtr docente, const std::string& nuevoDocumento) {
    if (docente) docente->documento = nuevoDocumento;
}

void modificarGradoDocente(TDocentePtr docente, const std::string& nuevoGrado) {
    if (docente) docente->grado = nuevoGrado;
}

void modificarFechaNacimientoDocente(TDocentePtr docente, const TFecha& nuevaFecha) {
    if (docente) docente->fechaNacimiento = nuevaFecha;
}

void modificarFechaIngresoDocente(TDocentePtr docente, const TFecha& nuevaFecha) {
    if (docente) docente->fechaIngreso = nuevaFecha;
}

// Implementación Lista de Docentes
TListaDocentesPtr crearListaDocentes() {
    TListaDocentesPtr lista = new ListaDocentes;
    lista->primero = nullptr;
    return lista;
}

void destruirListaDocentes(TListaDocentesPtr& lista) {
    if (!lista) return;
    
    TNodoDocentePtr actual = lista->primero;
    while (actual) {
        TNodoDocentePtr siguiente = actual->siguiente;
        destruirDocente(actual->docente);
        delete actual;
        actual = siguiente;
    }
    delete lista;
    lista = nullptr;
}

void agregarDocente(TListaDocentesPtr lista, TDocentePtr docente) {
    if (!lista || !docente) return;
    
    TNodoDocentePtr nuevo = new NodoDocente;
    nuevo->docente = docente;
    nuevo->siguiente = lista->primero;
    lista->primero = nuevo;
}

bool eliminarDocente(TListaDocentesPtr lista, const std::string& documento) {
    if (!lista || !lista->primero) return false;
    
    if (obtenerDocumentoDocente(lista->primero->docente) == documento) {
        TNodoDocentePtr temp = lista->primero;
        lista->primero = lista->primero->siguiente;
        destruirDocente(temp->docente);
        delete temp;
        return true;
    }
    
    TNodoDocentePtr actual = lista->primero;
    while (actual->siguiente) {
        if (obtenerDocumentoDocente(actual->siguiente->docente) == documento) {
            TNodoDocentePtr temp = actual->siguiente;
            actual->siguiente = temp->siguiente;
            destruirDocente(temp->docente);
            delete temp;
            return true;
        }
        actual = actual->siguiente;
    }
    return false;
}

TDocentePtr buscarDocente(TListaDocentesPtr lista, const std::string& documento) {
    if (!lista) return nullptr;
    
    TNodoDocentePtr actual = lista->primero;
    while (actual) {
        if (obtenerDocumentoDocente(actual->docente) == documento) {
            return actual->docente;
        }
        actual = actual->siguiente;
    }
    return nullptr;
}

void mostrarDocentes(TListaDocentesPtr lista) {
    if (!lista || !lista->primero) {
        std::cout << "No hay docentes registrados.\n";
        return;
    }
    
    std::cout << "\n=== DOCENTES ===\n";
    TNodoDocentePtr actual = lista->primero;
    int contador = 1;
    while (actual) {
        std::cout << contador++ << ". " << obtenerApellidoDocente(actual->docente) 
                  << ", " << obtenerNombreDocente(actual->docente)
                  << " (Doc: " << obtenerDocumentoDocente(actual->docente) 
                  << ", Edad: " << obtenerEdadDocente(actual->docente) << ")\n";
        actual = actual->siguiente;
    }
}

void mostrarDocenteDetallado(TDocentePtr docente) {
    if (!docente) return;
    
    std::cout << "\n=== DATOS DEL DOCENTE ===\n";
    std::cout << "Nombre: " << obtenerNombreDocente(docente) << "\n";
    std::cout << "Apellido: " << obtenerApellidoDocente(docente) << "\n";
    std::cout << "Documento: " << obtenerDocumentoDocente(docente) << "\n";
    std::cout << "Fecha de Nacimiento: " << fechaAString(obtenerFechaNacimientoDocente(docente)) << "\n";
    std::cout << "Edad: " << obtenerEdadDocente(docente) << " años\n";
    std::cout << "Grado: " << obtenerGradoDocente(docente) << "\n";
    std::cout << "Fecha de Ingreso: " << fechaAString(obtenerFechaIngresoDocente(docente)) << "\n";
}

bool estaVaciaListaDocentes(TListaDocentesPtr lista) {
    return !lista || !lista->primero;
}

void guardarDocentes(TListaDocentesPtr lista, const std::string& archivo) {
    std::ofstream file(archivo);
    if (!file.is_open()) return;
    
    TNodoDocentePtr actual = lista->primero;
    while (actual) {
        file << obtenerNombreDocente(actual->docente) << "|"
             << obtenerApellidoDocente(actual->docente) << "|"
             << obtenerDocumentoDocente(actual->docente) << "|"
             << fechaAString(obtenerFechaNacimientoDocente(actual->docente)) << "|"
             << obtenerGradoDocente(actual->docente) << "|"
             << fechaAString(obtenerFechaIngresoDocente(actual->docente)) << "\n";
        actual = actual->siguiente;
    }
    file.close();
}

TListaDocentesPtr cargarDocentes(const std::string& archivo) {
    TListaDocentesPtr lista = crearListaDocentes();
    std::ifstream file(archivo);
    if (!file.is_open()) return lista;
    
    std::string linea;
    while (std::getline(file, linea)) {
        if (!linea.empty()) {
            std::stringstream ss(linea);
            std::string nombre, apellido, documento, fechaNacStr, grado, fechaIngStr;
            
            if (std::getline(ss, nombre, '|') && 
                std::getline(ss, apellido, '|') &&
                std::getline(ss, documento, '|') &&
                std::getline(ss, fechaNacStr, '|') &&
                std::getline(ss, grado, '|') &&
                std::getline(ss, fechaIngStr)) {
                
                TFecha fechaNac = stringAFecha(fechaNacStr);
                TFecha fechaIng = stringAFecha(fechaIngStr);
                
                TDocentePtr docente = crearDocente(nombre, apellido, documento, 
                                                 fechaNac, grado, fechaIng);
                agregarDocente(lista, docente);
            }
        }
    }
    file.close();
    return lista;
}