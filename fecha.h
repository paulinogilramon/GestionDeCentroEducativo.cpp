#ifndef FECHA_H
#define FECHA_H

#include "tipos.h"
#include <string>

// Funciones para manejo de fechas
TFecha crearFecha(int dia, int mes, int anio);
bool esFechaValida(const TFecha& fecha);
int calcularEdad(const TFecha& fechaNacimiento);
std::string fechaAString(const TFecha& fecha);
TFecha stringAFecha(const std::string& fechaStr);
TFecha obtenerFechaActual();

#endif