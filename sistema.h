#ifndef SISTEMA_H
#define SISTEMA_H

#include "tipos.h"
#include "materia.h"
#include "asignatura.h"
#include "docente.h"
#include "curso.h"
#include "estudiante.h"
#include "examen.h"
#include "inscripcion.h"
#include "fecha.h"

// Funciones del sistema
TSistema* inicializarSistema();
void finalizarSistema(TSistema*& sistema);
void cargarDatos(TSistema* sistema);
void guardarDatos(TSistema* sistema);

// Menús
void mostrarMenuPrincipal();
void menuMaterias(TSistema* sistema);
void menuAsignaturas(TSistema* sistema);
void menuDocentes(TSistema* sistema);
void menuCursos(TSistema* sistema);
void menuEstudiantes(TSistema* sistema);
void menuExamenes(TSistema* sistema);
void menuInscripciones(TSistema* sistema);

// Validaciones
bool validarNombreNoVacio(const std::string& nombre);
bool materiaExiste(TSistema* sistema, const std::string& nombre);
bool validarDocumento(const std::string& documento);
bool docenteExiste(TSistema* sistema, const std::string& documento);
bool asignaturaExiste(TSistema* sistema, const std::string& nombre);
bool cursoExiste(TSistema* sistema, const std::string& nombre);
bool estudianteExiste(TSistema* sistema, const std::string& documento);
TFecha leerFecha(const std::string& prompt);
std::string obtenerMateriaPorAsignatura(TSistema* sistema, const std::string& asignatura);

#endif