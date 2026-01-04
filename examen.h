#ifndef EXAMEN_H
#define EXAMEN_H

#include "tipos.h"
#include "fecha.h"
#include <string>

// TAD Examen
TExamenPtr crearExamen(const std::string& nombreCurso, const TFecha& fechaExamen);
void destruirExamen(TExamenPtr& examen);
std::string obtenerCursoExamen(TExamenPtr examen);
TFecha obtenerFechaExamen(TExamenPtr examen);
void modificarFechaExamen(TExamenPtr examen, const TFecha& nuevaFecha);

// TAD Lista de Exámenes
TListaExamenesPtr crearListaExamenes();
void destruirListaExamenes(TListaExamenesPtr& lista);
void agregarExamen(TListaExamenesPtr lista, TExamenPtr examen);
bool eliminarExamen(TListaExamenesPtr lista, const std::string& nombreCurso);
bool eliminarExamen(TListaExamenesPtr lista, const std::string& nombreCurso, const TFecha& fecha);
TExamenPtr buscarExamen(TListaExamenesPtr lista, const std::string& nombreCurso);
TExamenPtr buscarExamenPorFecha(TListaExamenesPtr lista, const std::string& nombreCurso, const TFecha& fecha);
void mostrarExamenes(TListaExamenesPtr lista);
void mostrarExamenesPorCurso(TListaExamenesPtr lista, const std::string& nombreCurso);
bool estaVaciaListaExamenes(TListaExamenesPtr lista);

// Persistencia
void guardarExamenes(TListaExamenesPtr lista, const std::string& archivo);
TListaExamenesPtr cargarExamenes(const std::string& archivo);

#endif