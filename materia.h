#ifndef MATERIA_H
#define MATERIA_H

#include "tipos.h"
#include <string>
#include <vector>

// TAD Materia
TMateriaPtr crearMateria(const std::string& nombre);
void destruirMateria(TMateriaPtr& materia);
std::string obtenerNombreMateria(TMateriaPtr materia);
void modificarNombreMateria(TMateriaPtr materia, const std::string& nuevoNombre);

// TAD Lista de Materias
TListaMateriasPtr crearListaMaterias();
void destruirListaMaterias(TListaMateriasPtr& lista);
void agregarMateria(TListaMateriasPtr lista, TMateriaPtr materia);
bool eliminarMateria(TListaMateriasPtr lista, const std::string& nombre);
TMateriaPtr buscarMateria(TListaMateriasPtr lista, const std::string& nombre);
void mostrarMaterias(TListaMateriasPtr lista);
void mostrarMateriasTabla(TListaMateriasPtr lista);
std::vector<std::string> obtenerNombresMaterias(TListaMateriasPtr lista);
bool estaVaciaListaMaterias(TListaMateriasPtr lista);

// Persistencia
void guardarMaterias(TListaMateriasPtr lista, const std::string& archivo);
TListaMateriasPtr cargarMaterias(const std::string& archivo);

#endif