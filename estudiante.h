#ifndef ESTUDIANTE_H
#define ESTUDIANTE_H

#include "tipos.h"
#include "fecha.h"
#include <string>

// TAD Estudiante
TEstudiantePtr crearEstudiante(const std::string& nombre, const std::string& apellido,
                              const std::string& documento, const TFecha& fechaNacimiento,
                              const TFecha& fechaIngreso);
void destruirEstudiante(TEstudiantePtr& estudiante);
std::string obtenerNombreEstudiante(TEstudiantePtr estudiante);
std::string obtenerApellidoEstudiante(TEstudiantePtr estudiante);
std::string obtenerDocumentoEstudiante(TEstudiantePtr estudiante);
TFecha obtenerFechaNacimientoEstudiante(TEstudiantePtr estudiante);
TFecha obtenerFechaIngresoEstudiante(TEstudiantePtr estudiante);
int obtenerEdadEstudiante(TEstudiantePtr estudiante);

void modificarNombreEstudiante(TEstudiantePtr estudiante, const std::string& nuevoNombre);
void modificarApellidoEstudiante(TEstudiantePtr estudiante, const std::string& nuevoApellido);
void modificarDocumentoEstudiante(TEstudiantePtr estudiante, const std::string& nuevoDocumento);
void modificarFechaNacimientoEstudiante(TEstudiantePtr estudiante, const TFecha& nuevaFecha);
void modificarFechaIngresoEstudiante(TEstudiantePtr estudiante, const TFecha& nuevaFecha);

// TAD Lista de Estudiantes
TListaEstudiantesPtr crearListaEstudiantes();
void destruirListaEstudiantes(TListaEstudiantesPtr& lista);
void agregarEstudiante(TListaEstudiantesPtr lista, TEstudiantePtr estudiante);
bool eliminarEstudiante(TListaEstudiantesPtr lista, const std::string& documento);
TEstudiantePtr buscarEstudiante(TListaEstudiantesPtr lista, const std::string& documento);
void mostrarEstudiantes(TListaEstudiantesPtr lista);
void mostrarEstudianteDetallado(TEstudiantePtr estudiante);
bool estaVaciaListaEstudiantes(TListaEstudiantesPtr lista);

// TAD Inscripción
TInscripcionPtr crearInscripcion(const std::string& documentoEstudiante, const std::string& nombreCurso);
void destruirInscripcion(TInscripcionPtr& inscripcion);
std::string obtenerEstudianteInscripcion(TInscripcionPtr inscripcion);
std::string obtenerCursoInscripcion(TInscripcionPtr inscripcion);

// TAD Lista de Inscripciones
TListaInscripcionesPtr crearListaInscripciones();
void destruirListaInscripciones(TListaInscripcionesPtr& lista);
void agregarInscripcion(TListaInscripcionesPtr lista, TInscripcionPtr inscripcion);
bool eliminarInscripcion(TListaInscripcionesPtr lista, const std::string& documento, const std::string& curso);
bool estaInscrito(TListaInscripcionesPtr lista, const std::string& documento, const std::string& curso);
void mostrarEstudiantesConCursos(TListaEstudiantesPtr estudiantes, TListaInscripcionesPtr inscripciones);
void mostrarCursosEstudiante(TListaInscripcionesPtr inscripciones, const std::string& documento);

// Persistencia
void guardarEstudiantes(TListaEstudiantesPtr lista, const std::string& archivo);
TListaEstudiantesPtr cargarEstudiantes(const std::string& archivo);
void guardarInscripciones(TListaInscripcionesPtr lista, const std::string& archivo);
TListaInscripcionesPtr cargarInscripciones(const std::string& archivo);

#endif