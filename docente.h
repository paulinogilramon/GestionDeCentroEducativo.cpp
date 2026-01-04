#ifndef DOCENTE_H
#define DOCENTE_H

#include "tipos.h"
#include "fecha.h"
#include <string>

// TAD Docente
TDocentePtr crearDocente(const std::string& nombre, const std::string& apellido, 
                        const std::string& documento, const TFecha& fechaNacimiento,
                        const std::string& grado, const TFecha& fechaIngreso);
void destruirDocente(TDocentePtr& docente);
std::string obtenerNombreDocente(TDocentePtr docente);
std::string obtenerApellidoDocente(TDocentePtr docente);
std::string obtenerDocumentoDocente(TDocentePtr docente);
TFecha obtenerFechaNacimientoDocente(TDocentePtr docente);
std::string obtenerGradoDocente(TDocentePtr docente);
TFecha obtenerFechaIngresoDocente(TDocentePtr docente);
int obtenerEdadDocente(TDocentePtr docente);

void modificarNombreDocente(TDocentePtr docente, const std::string& nuevoNombre);
void modificarApellidoDocente(TDocentePtr docente, const std::string& nuevoApellido);
void modificarDocumentoDocente(TDocentePtr docente, const std::string& nuevoDocumento);
void modificarGradoDocente(TDocentePtr docente, const std::string& nuevoGrado);
void modificarFechaNacimientoDocente(TDocentePtr docente, const TFecha& nuevaFecha);
void modificarFechaIngresoDocente(TDocentePtr docente, const TFecha& nuevaFecha);

// TAD Lista de Docentes
TListaDocentesPtr crearListaDocentes();
void destruirListaDocentes(TListaDocentesPtr& lista);
void agregarDocente(TListaDocentesPtr lista, TDocentePtr docente);
bool eliminarDocente(TListaDocentesPtr lista, const std::string& documento);
TDocentePtr buscarDocente(TListaDocentesPtr lista, const std::string& documento);
void mostrarDocentes(TListaDocentesPtr lista);
void mostrarDocenteDetallado(TDocentePtr docente);
bool estaVaciaListaDocentes(TListaDocentesPtr lista);

// Persistencia
void guardarDocentes(TListaDocentesPtr lista, const std::string& archivo);
TListaDocentesPtr cargarDocentes(const std::string& archivo);

#endif