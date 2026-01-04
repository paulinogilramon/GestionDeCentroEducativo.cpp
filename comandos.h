#ifndef COMANDOS_H
#define COMANDOS_H

#include "tipos.h"
#include <string>
#include <vector>

// Procesamiento de comandos
std::vector<std::string> parsearComando(const std::string& linea);
void ejecutarComando(TSistema* sistema, const std::vector<std::string>& tokens);
void mostrarAyuda();

// Comandos específicos
void cmdAgregar(TSistema* sistema, const std::vector<std::string>& params);
void cmdAgregarMateria(TSistema* sistema, const std::vector<std::string>& params);
void cmdAgregarAsignatura(TSistema* sistema, const std::vector<std::string>& params);
void cmdAgregarDocente(TSistema* sistema, const std::vector<std::string>& params);
void cmdAgregarCurso(TSistema* sistema, const std::vector<std::string>& params);
bool validarIdentificador(const std::string& nombre);
bool validarNombreApellido(const std::string& nombre);
bool validarDocumentoFormato(const std::string& documento);
bool validarFechaFormato(const std::string& fecha);
bool validarGrado(const std::string& grado);
bool validarPuntaje(const std::string& puntaje);
bool validarEdicion(const std::string& edicion);
bool validarAnno(const std::string& anno);
bool validarNota(const std::string& nota);
bool esValorReservado(const std::string& valor);
bool cursoExisteConEdicion(TSistema* sistema, const std::string& nombre, int edicion);
void cmdAgregarEstudiante(TSistema* sistema, const std::vector<std::string>& params);
void cmdAgregarExamen(TSistema* sistema, const std::vector<std::string>& params);
void cmdModificar(TSistema* sistema, const std::vector<std::string>& params);
void cmdModificarMateria(TSistema* sistema, const std::vector<std::string>& params);
void cmdModificarAsignatura(TSistema* sistema, const std::vector<std::string>& params);
void cmdModificarDocente(TSistema* sistema, const std::vector<std::string>& params);
void cmdModificarCurso(TSistema* sistema, const std::vector<std::string>& params);
void cmdModificarEstudiante(TSistema* sistema, const std::vector<std::string>& params);
void cmdModificarExamen(TSistema* sistema, const std::vector<std::string>& params);
void cmdInscribir(TSistema* sistema, const std::vector<std::string>& params);
void cmdInscribirCurso(TSistema* sistema, const std::vector<std::string>& params);
void cmdInscribirExamen(TSistema* sistema, const std::vector<std::string>& params);
void cmdInscribirDocenteCurso(TSistema* sistema, const std::vector<std::string>& params);
void cmdEvaluar(TSistema* sistema, const std::vector<std::string>& params);
void cmdEvaluarCurso(TSistema* sistema, const std::vector<std::string>& params);
void cmdEvaluarExamen(TSistema* sistema, const std::vector<std::string>& params);
void cmdEliminar(TSistema* sistema, const std::vector<std::string>& params);
void cmdEliminarMateria(TSistema* sistema, const std::vector<std::string>& params);
void cmdEliminarAsignatura(TSistema* sistema, const std::vector<std::string>& params);
void cmdEliminarDocente(TSistema* sistema, const std::vector<std::string>& params);
void cmdEliminarCurso(TSistema* sistema, const std::vector<std::string>& params);
void cmdEliminarEstudiante(TSistema* sistema, const std::vector<std::string>& params);
void cmdEliminarExamen(TSistema* sistema, const std::vector<std::string>& params);
void cmdEliminarInscripcion(TSistema* sistema, const std::vector<std::string>& params);
void cmdExportar(TSistema* sistema, const std::vector<std::string>& params);
void cmdListar(TSistema* sistema, const std::vector<std::string>& params);
void cmdMostrar(TSistema* sistema, const std::vector<std::string>& params);
void mostrarAsignaturasTabla(TSistema* sistema);
void mostrarAsignaturasTablaMateria(TSistema* sistema, const std::string& nombreMateria);
void mostrarDocentesTabla(TSistema* sistema);
void mostrarDocenteCursos(TSistema* sistema, const std::string& documento);
void mostrarCursosTabla(TSistema* sistema);
void mostrarCursoEspecifico(TSistema* sistema, const std::string& nombreCurso, int edicion);
void mostrarEstudiantesTabla(TSistema* sistema);
void mostrarEstudiantesCursos(TSistema* sistema);
void mostrarEstudianteEspecifico(TSistema* sistema, const std::string& documento);
void mostrarExamenesTabla(TSistema* sistema);
void mostrarExamenesTablaEspecifico(TSistema* sistema, const std::string& nombreCurso, int edicion);
void mostrarInscripcionesCursosTabla(TSistema* sistema);
void mostrarInscripcionesCursosEstudianteTabla(TSistema* sistema, const std::string& documento);
void mostrarInscripcionesCursoEspecificoTabla(TSistema* sistema, const std::string& nombreCurso, int edicion);
void mostrarInscripcionesExamenesTabla(TSistema* sistema);
void mostrarInscripcionesExamenesEstudianteTabla(TSistema* sistema, const std::string& documento);
void mostrarInscripcionesExamenesCursoTabla(TSistema* sistema, const std::string& nombreCurso, int edicion);
void cmdGuardar(TSistema* sistema, const std::vector<std::string>& params);
void cmdCargar(TSistema* sistema);
void cmdSalir(TSistema* sistema, const std::vector<std::string>& params);

// Función para capturar salida de MOSTRAR
void capturarSalida(const std::string& contenido);

// Sistema de comandos principal
void mostrarEncabezado();
void sistemaComandos(TSistema* sistema);

#endif