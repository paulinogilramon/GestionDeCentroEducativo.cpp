#include "fecha.h"
#include <ctime>
#include <sstream>

TFecha crearFecha(int dia, int mes, int anio) {
    TFecha fecha;
    fecha.dia = dia;
    fecha.mes = mes;
    fecha.anio = anio;
    return fecha;
}

bool esFechaValida(const TFecha& fecha) {
    if (fecha.mes < 1 || fecha.mes > 12) return false;
    if (fecha.dia < 1) return false;
    
    int diasPorMes[] = {31, 28, 31, 30, 31, 30, 31, 31, 30, 31, 30, 31};
    
    // Año bisiesto
    if (fecha.mes == 2 && ((fecha.anio % 4 == 0 && fecha.anio % 100 != 0) || fecha.anio % 400 == 0)) {
        diasPorMes[1] = 29;
    }
    
    return fecha.dia <= diasPorMes[fecha.mes - 1];
}

int calcularEdad(const TFecha& fechaNacimiento) {
    TFecha hoy = obtenerFechaActual();
    
    int edad = hoy.anio - fechaNacimiento.anio;
    
    if (hoy.mes < fechaNacimiento.mes || 
        (hoy.mes == fechaNacimiento.mes && hoy.dia < fechaNacimiento.dia)) {
        edad--;
    }
    
    return edad;
}

std::string fechaAString(const TFecha& fecha) {
    std::ostringstream oss;
    oss << (fecha.dia < 10 ? "0" : "") << fecha.dia << "/"
        << (fecha.mes < 10 ? "0" : "") << fecha.mes << "/"
        << fecha.anio;
    return oss.str();
}

TFecha stringAFecha(const std::string& fechaStr) {
    TFecha fecha = {0, 0, 0};
    std::istringstream iss(fechaStr);
    std::string token;
    
    if (std::getline(iss, token, '/')) fecha.dia = std::stoi(token);
    if (std::getline(iss, token, '/')) fecha.mes = std::stoi(token);
    if (std::getline(iss, token)) fecha.anio = std::stoi(token);
    
    return fecha;
}

TFecha obtenerFechaActual() {
    time_t t = time(0);
    tm now;
#ifdef _WIN32
    localtime_s(&now, &t);
#else
    now = *localtime(&t);
#endif
    return crearFecha(now.tm_mday, now.tm_mon + 1, now.tm_year + 1900);
}