#ifndef ASIGNATURA_H
#define ASIGNATURA_H

#include "tipos.h"
#include <string>

// TAD Asignatura
TAsignaturaPtr crearAsignatura(const std::string& nombre, const std::string& nombreMateria);
void destruirAsignatura(TAsignaturaPtr& asignatura);
std::string obtenerNombreAsignatura(TAsignaturaPtr asignatura);
std::string obtenerMateriaAsignatura(TAsignaturaPtr asignatura);
void modificarNombreAsignatura(TAsignaturaPtr asignatura, const std::string& nuevoNombre);

// TAD Lista de Asignaturas
TListaAsignaturasPtr crearListaAsignaturas();
void destruirListaAsignaturas(TListaAsignaturasPtr& lista);
void agregarAsignatura(TListaAsignaturasPtr lista, TAsignaturaPtr asignatura);
bool eliminarAsignatura(TListaAsignaturasPtr lista, const std::string& nombre);
TAsignaturaPtr buscarAsignatura(TListaAsignaturasPtr lista, const std::string& nombre);
void mostrarAsignaturas(TListaAsignaturasPtr lista);
void mostrarAsignaturasPorMateria(TListaAsignaturasPtr lista, const std::string& nombreMateria);
bool estaVaciaListaAsignaturas(TListaAsignaturasPtr lista);

// Persistencia
void guardarAsignaturas(TListaAsignaturasPtr lista, const std::string& archivo);
TListaAsignaturasPtr cargarAsignaturas(const std::string& archivo);

#endif