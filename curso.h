#ifndef CURSO_H
#define CURSO_H

#include "tipos.h"
#include <string>

// TAD Curso
TCursoPtr crearCurso(const std::string& nombre, int puntajeMaximo, int edicion, 
                    int anio, const std::string& nombreAsignatura, 
                    const std::string& documentoDocente = "");
void destruirCurso(TCursoPtr& curso);
std::string obtenerNombreCurso(TCursoPtr curso);
int obtenerPuntajeMaximoCurso(TCursoPtr curso);
int obtenerEdicionCurso(TCursoPtr curso);
int obtenerAnioCurso(TCursoPtr curso);
std::string obtenerAsignaturaCurso(TCursoPtr curso);
std::string obtenerDocenteCurso(TCursoPtr curso);
TEstadoCurso obtenerEstadoCurso(TCursoPtr curso);

void modificarNombreCurso(TCursoPtr curso, const std::string& nuevoNombre);
void modificarPuntajeMaximoCurso(TCursoPtr curso, int nuevoPuntaje);
void modificarEdicionCurso(TCursoPtr curso, int nuevaEdicion);
void modificarAnioCurso(TCursoPtr curso, int nuevoAnio);
void modificarAsignaturaCurso(TCursoPtr curso, const std::string& nuevaAsignatura);
void asignarDocenteCurso(TCursoPtr curso, const std::string& documentoDocente);
void cambiarEstadoCurso(TCursoPtr curso, TEstadoCurso nuevoEstado);

// TAD Lista de Cursos
TListaCursosPtr crearListaCursos();
void destruirListaCursos(TListaCursosPtr& lista);
void agregarCurso(TListaCursosPtr lista, TCursoPtr curso);
bool eliminarCurso(TListaCursosPtr lista, const std::string& nombre);
bool eliminarCurso(TListaCursosPtr lista, const std::string& nombre, int edicion);
TCursoPtr buscarCurso(TListaCursosPtr lista, const std::string& nombre);
TCursoPtr buscarCursoPorNombreYEdicion(TListaCursosPtr lista, const std::string& nombre, int edicion);
void mostrarCursos(TListaCursosPtr lista);
void mostrarCursoDetallado(TCursoPtr curso);
bool estaVaciaListaCursos(TListaCursosPtr lista);

// Utilidades
std::string estadoAString(TEstadoCurso estado);
TEstadoCurso stringAEstado(const std::string& estadoStr);

// Persistencia
void guardarCursos(TListaCursosPtr lista, const std::string& archivo);
TListaCursosPtr cargarCursos(const std::string& archivo);

#endif