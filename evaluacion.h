#ifndef EVALUACION_H
#define EVALUACION_H

#include "tipos.h"
#include <string>

// Funciones de evaluación
bool evaluarCurso(TSistema* sistema, const std::string& documento, const std::string& curso, float nota);
bool evaluarCursoConEstado(TSistema* sistema, const std::string& documento, const std::string& curso, float nota, TEstadoInscripcion estado);
bool evaluarExamen(TSistema* sistema, const std::string& documento, const std::string& curso, float nota);
bool evaluarExamenConEstado(TSistema* sistema, const std::string& documento, const std::string& curso, float nota, bool aprobado);
TEstadoInscripcion determinarEstadoCurso(float nota, float puntajeMaximo);
bool determinarAprobacionExamen(float nota, float puntajeMaximo);

// Exportaciones
void exportarInscripcionesCursos(TSistema* sistema, const std::string& archivo);
void exportarInscripcionesEstudiante(TSistema* sistema, const std::string& documento, const std::string& archivo);
void exportarInscripcionesCurso(TSistema* sistema, const std::string& curso, const std::string& archivo);
void exportarInscripcionesExamenes(TSistema* sistema, const std::string& archivo);
void exportarInscripcionesExamenesEstudiante(TSistema* sistema, const std::string& documento, const std::string& archivo);
void exportarInscripcionesExamenesCurso(TSistema* sistema, const std::string& curso, const std::string& archivo);

#endif