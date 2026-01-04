#ifndef INSCRIPCION_H
#define INSCRIPCION_H

#include "tipos.h"
#include <string>

// TAD Inscripción a Curso (extendida)
TInscripcionPtr crearInscripcionCompleta(const std::string& documentoEstudiante, 
                                        const std::string& nombreCurso, 
                                        float nota = 0.0, 
                                        TEstadoInscripcion estado = CURSANDO);
void destruirInscripcionCompleta(TInscripcionPtr& inscripcion);
std::string obtenerEstudianteInscripcionCompleta(TInscripcionPtr inscripcion);
std::string obtenerCursoInscripcionCompleta(TInscripcionPtr inscripcion);
float obtenerNotaInscripcion(TInscripcionPtr inscripcion);
TEstadoInscripcion obtenerEstadoInscripcion(TInscripcionPtr inscripcion);
void modificarNotaInscripcion(TInscripcionPtr inscripcion, float nuevaNota);
void modificarEstadoInscripcion(TInscripcionPtr inscripcion, TEstadoInscripcion nuevoEstado);

// TAD Inscripción a Examen
TInscripcionExamenPtr crearInscripcionExamen(const std::string& documentoEstudiante,
                                            const std::string& nombreCurso,
                                            float nota = 0.0);
void destruirInscripcionExamen(TInscripcionExamenPtr& inscripcion);
std::string obtenerEstudianteInscripcionExamen(TInscripcionExamenPtr inscripcion);
std::string obtenerCursoInscripcionExamen(TInscripcionExamenPtr inscripcion);
float obtenerNotaInscripcionExamen(TInscripcionExamenPtr inscripcion);
void modificarNotaInscripcionExamen(TInscripcionExamenPtr inscripcion, float nuevaNota);

// TAD Lista de Inscripciones a Curso
TListaInscripcionesPtr crearListaInscripciones();
void destruirListaInscripciones(TListaInscripcionesPtr& lista);
void agregarInscripcion(TListaInscripcionesPtr lista, TInscripcionPtr inscripcion);
bool eliminarInscripcion(TListaInscripcionesPtr lista, const std::string& documento, const std::string& curso);
bool estaInscrito(TListaInscripcionesPtr lista, const std::string& documento, const std::string& curso);

// TAD Lista de Inscripciones a Examen
TListaInscripcionesExamenPtr crearListaInscripcionesExamen();
void destruirListaInscripcionesExamen(TListaInscripcionesExamenPtr& lista);
void agregarInscripcionExamen(TListaInscripcionesExamenPtr lista, TInscripcionExamenPtr inscripcion);
bool eliminarInscripcionExamen(TListaInscripcionesExamenPtr lista, const std::string& documento, const std::string& curso);
bool estaInscritoExamen(TListaInscripcionesExamenPtr lista, const std::string& documento, const std::string& curso);

// TAD Inscripción de Docente a Curso
TInscripcionDocentePtr crearInscripcionDocente(const std::string& documentoDocente, const std::string& nombreCurso, int edicion);
void destruirInscripcionDocente(TInscripcionDocentePtr& inscripcion);
std::string obtenerDocenteInscripcionDocente(TInscripcionDocentePtr inscripcion);
std::string obtenerCursoInscripcionDocente(TInscripcionDocentePtr inscripcion);
int obtenerEdicionInscripcionDocente(TInscripcionDocentePtr inscripcion);

// TAD Lista de Inscripciones de Docente
TListaInscripcionesDocentePtr crearListaInscripcionesDocente();
void destruirListaInscripcionesDocente(TListaInscripcionesDocentePtr& lista);
void agregarInscripcionDocente(TListaInscripcionesDocentePtr lista, TInscripcionDocentePtr inscripcion);
bool eliminarInscripcionDocente(TListaInscripcionesDocentePtr lista, const std::string& documento, const std::string& curso, int edicion);
bool estaInscritoDocente(TListaInscripcionesDocentePtr lista, const std::string& documento, const std::string& curso, int edicion);

// Utilidades
std::string estadoInscripcionAString(TEstadoInscripcion estado);
TEstadoInscripcion stringAEstadoInscripcion(const std::string& estadoStr);
void eliminarTodasInscripcionesEstudiante(TListaInscripcionesPtr lista, const std::string& documento);
void eliminarTodasInscripcionesExamenEstudiante(TListaInscripcionesExamenPtr lista, const std::string& documento);
void eliminarTodasInscripcionesExamenCurso(TListaInscripcionesExamenPtr lista, const std::string& nombreCurso);

// Consultas avanzadas
void mostrarInscripcionesCursos(TListaInscripcionesPtr inscripciones);
void mostrarInscripcionesCursosEstudiante(TListaInscripcionesPtr inscripciones, const std::string& documento);
void mostrarInscripcionesCursoEspecifico(TListaInscripcionesPtr inscripciones, const std::string& nombreCurso);
void mostrarInscripcionesExamenes(TListaInscripcionesExamenPtr inscripciones);
void mostrarInscripcionesExamenesEstudiante(TListaInscripcionesExamenPtr inscripciones, const std::string& documento);
void mostrarInscripcionesExamenesCurso(TListaInscripcionesExamenPtr inscripciones, const std::string& nombreCurso);

// Persistencia
void guardarInscripcionesCompletas(TListaInscripcionesPtr lista, const std::string& archivo);
TListaInscripcionesPtr cargarInscripcionesCompletas(const std::string& archivo);
void guardarInscripcionesExamenes(TListaInscripcionesExamenPtr lista, const std::string& archivo);
TListaInscripcionesExamenPtr cargarInscripcionesExamenes(const std::string& archivo);

#endif