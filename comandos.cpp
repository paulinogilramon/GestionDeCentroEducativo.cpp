#include "comandos.h"
#include "sistema.h"
#include "evaluacion.h"
#include "inscripcion.h"
#include <iostream>
#include <sstream>
#include <algorithm>
#include <iomanip>
#include <ctime>
#include <regex>
#include <vector>
#include <map>
#include <fstream>
#include <cctype>

// Expresiones regulares
const std::string EXP_IDENTIFICADOR = "^[a-zA-Z]+[a-zA-Z0-9\\s]*[a-zA-Z0-9]+$|^[a-zA-Z]+$";
const std::string EXP_NOMBRE_APELLIDO = "^[A-Z]{1}[a-zA-Z\\s]+[a-z]+$";
const std::string EXP_DOCUMENTO = "^[a-zA-Z0-9]+$";
const std::string EXP_FECHA = "^[0-9]{2}/[0-9]{2}/[0-9]{4}$";
const std::string EXP_GRADO = "^[1-5]{1}$";
const std::string EXP_PUNTAJE = "^[0-9]{1,2}$";
const std::string EXP_EDICION = "^[0-9]+$";
const std::string EXP_ANNO = "^[0-9]{4}$";

// Códigos de error
const int ERROR_PARAMETROS_INCORRECTOS = 102;
const int ERROR_PARAMETRO_NO_EXISTE = 103;
const int ERROR_DOCUMENTO_FORMATO = 106;
const int ERROR_FECHA_FORMATO = 109;
const int ERROR_PUNTAJE_FORMATO = 110;
const int ERROR_CURSO_FORMATO = 113;
const int ERROR_EDICION_FORMATO = 114;
const int ERROR_CURSO_NO_EXISTE = 128;
const int ERROR_ESTUDIANTE_NO_EXISTE = 132;
const int ERROR_NO_INSCRITO = 134;
const int ERROR_NOTA_MAYOR_MAXIMO = 135;
const int ERROR_EXAMEN_NO_EXISTE = 139;
const int ERROR_NO_INSCRITO_EXAMEN = 142;
const int ERROR_EVALUACION_FALLIDA = 145;

// Estados de evaluación
const std::string ESTADO_CURSANDO = "-CU";
const std::string ESTADO_APROBADO = "-AP";
const std::string ESTADO_REPROBADO = "-RE";
const std::string ESTADO_EXAMEN = "-EX";

// Variable global para almacenar la última salida de MOSTRAR
std::string ultimaSalidaMostrar = "";

// Variable global para rastrear cambios pendientes
bool cambiosPendientes = false;

// Función auxiliar para capturar salida
void capturarSalida(const std::string& contenido) {
    ultimaSalidaMostrar = contenido;
}

std::vector<std::string> parsearComando(const std::string& linea) {
    std::vector<std::string> tokens;
    std::istringstream iss(linea);
    std::string token;
    
    while (iss >> token) {
        tokens.push_back(token);
    }
    
    return tokens;
}

void ejecutarComando(TSistema* sistema, const std::vector<std::string>& tokens) {
    if (tokens.empty()) return;
    
    std::string comando = tokens[0];
    std::string comandoOriginal = comando;
    std::transform(comando.begin(), comando.end(), comando.begin(), ::toupper);
    
    if (comando == "AYUDA") {
        mostrarAyuda();
    } else if (comando == "AGREGAR") {
        cmdAgregar(sistema, tokens);
    } else if (comando == "MODIFICAR") {
        cmdModificar(sistema, tokens);
    } else if (comando == "INSCRIBIR") {
        cmdInscribir(sistema, tokens);
    } else if (comando == "EVALUAR") {
        cmdEvaluar(sistema, tokens);
    } else if (comando == "ELIMINAR") {
        cmdEliminar(sistema, tokens);
    } else if (comando == "EXPORTAR") {
        cmdExportar(sistema, tokens);

    } else if (comando == "MOSTRAR") {
        cmdMostrar(sistema, tokens);
    } else if (comando == "GUARDAR") {
        cmdGuardar(sistema, tokens);
    } else if (comando == "CARGAR") {
        cmdCargar(sistema);
    } else if (comando == "SALIR") {
        cmdSalir(sistema, tokens);
    } else {
        std::cout << "(101) ERROR> El comando \"" << comandoOriginal << "\" no existe. Tipee AYUDA para ver la lista.\n";
    }
}

void mostrarAyuda() {
    std::cout << "AGREGAR [-M,-A,-D,-C,-E,-Ex] [Requerimientos...]\n";
    std::cout << "-M --> MATERIA: [NOMBRE]\n";
    std::cout << "-A --> ASIGNATURA: [NOMBRE] [MATERIA]\n";
    std::cout << "-D --> DOCENTE: [NOMBRE] [APELLIDO] [DOC] [F.NAC] [GRADO] [F.INGRESO o -H]\n";
    std::cout << "-C --> CURSO: [NOMBRE] [DOCENTE] [PUNTAJE] [ASIGNATURA] [EDICION] [AÑO]\n";
    std::cout << "-E --> ESTUDIANTE: [NOMBRE] [APELLIDO] [DOC] [F.NAC] [F.INGRESO o -H]\n";
    std::cout << "-Ex -> EXAMEN: [CURSO] [EDICION] [FECHA]\n";
    std::cout << "MODIFICAR [-M,-A,-D,-C,-E,-Ex] [Requerimientos...]\n";
    std::cout << "-M --> MATERIA: [NOMBRE_ACTUAL] [NUEVO_NOMBRE]\n";
    std::cout << "-A --> ASIGNATURA: [NOMBRE_ACTUAL] [NUEVO_NOMBRE]\n";
    std::cout << "-D --> DOCENTE: [DOC_ACTUAL] [NNOMBRE] [NAPELLIDO] [NF.NAC] [NGRADO] [NF.INGRESO o -H]\n";
    std::cout << " Usa # para los datos que no quieres modificar.\n";
    std::cout << "-C --> CURSO: [NOMBRE] [EDICION] [NNOMBRE] [NDOCENTE] [NPUNTAJE] [NASIGNATURA] [NEDICION] [NAÑO]\n";
    std::cout << " Usa # para los datos que no quieres modificar.\n";
    std::cout << "-E --> ESTUDIANTE: [DOCUMENTO] [NNOMBRE] [NAPELLIDO] [NF. NAC] [NF. INGRESO o -H]\n";
    std::cout << " Usa # para los datos que no quieres modificar.\n";
    std::cout << "-Ex -> EXAMEN: [CURSO] [EDICION] [FECHA] [NFECHA]\n";
    std::cout << "INSCRIBIR [-E -C, -E -Ex] [Requerimientos...]\n";
    std::cout << "-E -C -> ESTUDIANTE a CURSO: [DOCUMENTO][CURSO] [EDICION]\n";
    std::cout << "-E -Ex > ESTUDDIANTE a EXAMEN: [DOCCUMENTO] [CURSO] [EDICION] [FECHA]\n";
    std::cout << "-D -C -> DOCENTE a CURSO: [DOCUMENTO] [CURSO] [EDICION]\n";
    std::cout << "MOSTRAR [-M,-A,-D,-C,-E,-I]\n";
    std::cout << "-M --> MATERIAS\n";
    std::cout << "-A --> ASIGNATURAS: [] o [MATERIA]\n";
    std::cout << "-D --> DOCENTES: [] o [DOC]\n";
    std::cout << "-C --> CURSOS: [] o [[CURSO] [EDICION]]\n";
    std::cout << "-E --> ESTUDIANTES: [] o [-C] o [DOCUMENTO]\n";
    std::cout << "-Ex -> EXAMENES: [] o [-C,CURSO,EDICION]\n";
    std::cout << "-I --> INSCRIPCIONES:\n";
    std::cout << " -C: [] o [DOCUMENTO] o [-E] o [CURSO,EDICION]\n";
    std::cout << " -Ex: [] o [-E,DOCUMENTO] o [-C,CURSO,EDICION]\n";
    std::cout << "EVALUAR [-C o -Ex] [Requerimientos...]\n";
    std::cout << "-C --> [DOCUMENTO] [CURSO] [EDICION] [NOTA] [-Cu,-Ap,-Re,-Ex]\n";
    std::cout << " -Cu --> Cursando\n";
    std::cout << " -Ap --> Aprobado\n";
    std::cout << " -Re --> Reprobado (sin derecho a examen)\n";
    std::cout << " -Ex --> A examen\n";
    std::cout << "-Ex -> [DOCUMENTO] [CURSO] [EDICION] [FECHA] [NOTA] [-Cu,-Ap,-Re,-Ex]\n";
    std::cout << " -Ap --> Aprobado\n";
    std::cout << " -Re --> Reprobado\n";
    std::cout << "ELIMINAR [-M,-A,-D,-C,-E,-Ex,-I] [Requerimientos...]\n";
    std::cout << "-M --> MATERIA: [NOMBRE]\n";
    std::cout << "-A --> ASIGNATURA: [NOMBRE]\n";
    std::cout << "-D --> DOCENTE: [DOC]\n";
    std::cout << "-C --> CURSO: [NOMBRE] [EDICION]\n";
    std::cout << "-E --> ESTUDIANTE: [DOC]\n";
    std::cout << "-Ex -> EXAMEN: [CURSO] [EDICION] [FECHA]\n";
    std::cout << "-I --> INSCRIPCION: [-E o -Ex] [DOCUMENTO] [CURSO] [EDICION]\n";
    std::cout << "EXPORTAR [NOMBRE_ARCHIVO] (sin extensión)\n";
    std::cout << "GUARDAR\n";
    std::cout << "AYUDA\n";
    std::cout << "SALIR\n";
}

bool validarIdentificador(const std::string& nombre) {
    std::regex patron(EXP_IDENTIFICADOR);
    return std::regex_match(nombre, patron);
}

bool validarNombreApellido(const std::string& nombre) {
    std::regex patron(EXP_NOMBRE_APELLIDO);
    return std::regex_match(nombre, patron);
}

bool validarDocumentoFormato(const std::string& documento) {
    std::regex patron(EXP_DOCUMENTO);
    return std::regex_match(documento, patron);
}

bool validarFechaFormato(const std::string& fecha) {
    std::regex patron(EXP_FECHA);
    return std::regex_match(fecha, patron);
}

bool validarGrado(const std::string& grado) {
    std::regex patron(EXP_GRADO);
    return std::regex_match(grado, patron);
}

bool esValorReservado(const std::string& valor) {
    return valor == "NULL" || valor == "NULLDOC";
}

bool validarPuntaje(const std::string& puntaje) {
    std::regex patron(EXP_PUNTAJE);
    return std::regex_match(puntaje, patron);
}

bool validarEdicion(const std::string& edicion) {
    std::regex patron(EXP_EDICION);
    return std::regex_match(edicion, patron);
}

bool validarAnno(const std::string& anno) {
    std::regex patron(EXP_ANNO);
    return std::regex_match(anno, patron);
}

bool validarNota(const std::string& nota) {
    try {
        float notaFloat = std::stof(nota);
        return notaFloat >= 0.0f && notaFloat <= 100.0f;
    } catch (...) {
        return false;
    }
}

void cmdAgregar(TSistema* sistema, const std::vector<std::string>& params) {
    if (params.size() < 2) {
        std::cout << "(102) ERROR> Cantidad de parámetros incorrecta para \"AGREGAR\": -M|-A [parametros]. Tipee AYUDA para ver la lista.\n";
        return;
    }
    
    std::string parametro = params[1];
    std::transform(parametro.begin(), parametro.end(), parametro.begin(), ::toupper);
    
    if (parametro == "-M") {
        cmdAgregarMateria(sistema, params);
    } else if (parametro == "-A") {
        cmdAgregarAsignatura(sistema, params);
    } else if (parametro == "-D") {
        cmdAgregarDocente(sistema, params);
    } else if (parametro == "-C") {
        cmdAgregarCurso(sistema, params);
    } else if (parametro == "-E") {
        cmdAgregarEstudiante(sistema, params);
    } else if (parametro == "-EX") {
        cmdAgregarExamen(sistema, params);
    } else {
        std::cout << "(103) ERROR> El parámetro \"" << params[1] << "\" no existe o no es indicado para el comando \"AGREGAR\". Tipee AYUDA para ver la lista.\n";
    }
}

void cmdAgregarMateria(TSistema* sistema, const std::vector<std::string>& params) {
    if (params.size() < 3) {
        std::cout << "(102) ERROR> Cantidad de parámetros incorrecta para \"AGREGAR -M\": [NOMBRE_MATERIA]. Tipee AYUDA para ver la lista.\n";
        return;
    }
    
    std::string nombre = params[2];
    
    if (!validarIdentificador(nombre)) {
        std::cout << "(107) ERROR> El nombre de materia \"" << nombre << "\" no tiene un formato adecuado.\n";
        return;
    }
    
    if (materiaExiste(sistema, nombre)) {
        std::cout << "(116) ERROR> Ya existe en el sistema una materia con el nombre \"" << nombre << "\".\n";
        return;
    }
    
    TMateriaPtr materia = crearMateria(nombre);
    agregarMateria(sistema->materias, materia);
    cambiosPendientes = true;
    std::cout << "(1) OK> La materia \"" << nombre << "\" fue agregada con éxito.\n";
    std::cout << "AVISO: Use GUARDAR para persistir los cambios.\n";
}

void cmdAgregarAsignatura(TSistema* sistema, const std::vector<std::string>& params) {
    if (params.size() < 4) {
        std::cout << "(102) ERROR> Cantidad de parámetros incorrecta para \"AGREGAR -A\": [NOMBRE_ASIGNATURA] [MATERIA]. Tipee AYUDA para ver la lista.\n";
        return;
    }
    
    std::string nombreAsignatura = params[2];
    std::string nombreMateria = params[3];
    
    if (!validarIdentificador(nombreAsignatura)) {
        std::cout << "(108) ERROR> El nombre de asignatura \"" << nombreAsignatura << "\" no tiene un formato adecuado.\n";
        return;
    }
    
    if (!validarIdentificador(nombreMateria)) {
        std::cout << "(107) ERROR> El nombre de materia \"" << nombreMateria << "\" no tiene un formato adecuado.\n";
        return;
    }
    
    if (buscarAsignatura(sistema->asignaturas, nombreAsignatura)) {
        std::cout << "(117) ERROR> Ya existe en el sistema una asignatura con el nombre \"" << nombreAsignatura << "\".\n";
        return;
    }
    
    if (!materiaExiste(sistema, nombreMateria)) {
        std::cout << "(118) ERROR> No existe en el sistema una materia con el nombre \"" << nombreMateria << "\".\n";
        return;
    }
    
    TAsignaturaPtr asignatura = crearAsignatura(nombreAsignatura, nombreMateria);
    agregarAsignatura(sistema->asignaturas, asignatura);
    cambiosPendientes = true;
    std::cout << "(2) OK> La asignatura \"" << nombreAsignatura << "\" vinculada a \"" << nombreMateria << "\" fue agregada con éxito.\n";
    std::cout << "AVISO: Use GUARDAR para persistir los cambios.\n";
}

void cmdAgregarDocente(TSistema* sistema, const std::vector<std::string>& params) {
    if (params.size() < 8) {
        std::cout << "(102) ERROR> Cantidad de parámetros incorrecta para \"AGREGAR -D\": [NOMBRE] [APELLIDO] [DOCUMENTO] [FECHA_N] [GRADO] [FECHA_I o -H]. Tipee AYUDA para ver la lista.\n";
        return;
    }
    
    std::string nombre = params[2];
    std::string apellido = params[3];
    std::string documento = params[4];
    std::string fechaNacStr = params[5];
    std::string grado = params[6];
    std::string fechaIngStr = params[7];
    
    // Validar valores reservados
    if (esValorReservado(nombre) || esValorReservado(apellido) || esValorReservado(documento)) {
        std::cout << "(144) ERROR> Los valores \"NULLDOC\" y \"NULL\" están reservados por el sistema y no puedes usarlos como DOCUMENTO, NOMBRE y/o APELLIDO de un docente.\n";
        return;
    }
    
    // Validar formato de nombre
    if (!validarNombreApellido(nombre)) {
        std::cout << "(105) ERROR> El nombre o apellido \"" << nombre << "\" no tiene un formato adecuado.\n";
        return;
    }
    
    // Validar formato de apellido
    if (!validarNombreApellido(apellido)) {
        std::cout << "(105) ERROR> El nombre o apellido \"" << apellido << "\" no tiene un formato adecuado.\n";
        return;
    }
    
    // Validar formato de documento
    if (!validarDocumentoFormato(documento)) {
        std::cout << "(106) ERROR> El documento \"" << documento << "\" no tiene un formato adecuado.\n";
        return;
    }
    
    // Validar formato de fecha de nacimiento
    if (!validarFechaFormato(fechaNacStr)) {
        std::cout << "(109) ERROR> La fecha \"" << fechaNacStr << "\" no tiene un formato adecuado. Debe ser DD/MM/AAAA.\n";
        return;
    }
    
    // Validar formato de grado
    if (!validarGrado(grado)) {
        std::cout << "(111) ERROR> El grado \"" << grado << "\" no tiene formato adecuado. Debe ser un número de una cifra de 1 a 5.\n";
        return;
    }
    
    // Procesar fecha de ingreso
    TFecha fechaIngreso;
    if (fechaIngStr == "-H") {
        fechaIngreso = obtenerFechaActual();
    } else {
        if (!validarFechaFormato(fechaIngStr)) {
            std::cout << "(109) ERROR> La fecha \"" << fechaIngStr << "\" no tiene un formato adecuado. Debe ser DD/MM/AAAA.\n";
            return;
        }
        fechaIngreso = stringAFecha(fechaIngStr);
        if (!esFechaValida(fechaIngreso)) {
            std::cout << "(109) ERROR> La fecha \"" << fechaIngStr << "\" no tiene un formato adecuado. Debe ser DD/MM/AAAA.\n";
            return;
        }
    }
    
    // Validar fecha de nacimiento
    TFecha fechaNacimiento = stringAFecha(fechaNacStr);
    if (!esFechaValida(fechaNacimiento)) {
        std::cout << "(109) ERROR> La fecha \"" << fechaNacStr << "\" no tiene un formato adecuado. Debe ser DD/MM/AAAA.\n";
        return;
    }
    
    // Verificar si ya existe el docente
    if (docenteExiste(sistema, documento)) {
        TDocentePtr docenteExistente = buscarDocente(sistema->docentes, documento);
        std::cout << "(124) ERROR> Ya existe en el sistema un docente con documento \"" << documento << "\": \"" 
                  << obtenerNombreDocente(docenteExistente) << " " << obtenerApellidoDocente(docenteExistente) << "\".\n";
        return;
    }
    
    // Crear y agregar el docente
    TDocentePtr docente = crearDocente(nombre, apellido, documento, fechaNacimiento, grado, fechaIngreso);
    agregarDocente(sistema->docentes, docente);
    cambiosPendientes = true;
    std::cout << "(5) OK> El docente \"" << nombre << " " << apellido << "\" con documento \"" << documento << "\" fue agregado con éxito.\n";
    std::cout << "AVISO: Use GUARDAR para persistir los cambios.\n";
}

bool cursoExisteConEdicion(TSistema* sistema, const std::string& nombre, int edicion) {
    if (!sistema || !sistema->cursos) return false;
    
    TNodoCursoPtr actual = sistema->cursos->primero;
    while (actual) {
        if (obtenerNombreCurso(actual->curso) == nombre && 
            obtenerEdicionCurso(actual->curso) == edicion) {
            return true;
        }
        actual = actual->siguiente;
    }
    return false;
}

void cmdAgregarCurso(TSistema* sistema, const std::vector<std::string>& params) {
    if (params.size() < 8) {
        std::cout << "(102) ERROR> Cantidad de parámetros incorrecta para \"AGREGAR -C\": [NOMBRE] [DOCENTE] [PUNTAJE] [ASIGNATURA] [EDICION] [AÑO]. Tipee AYUDA para ver la lista.\n";
        return;
    }
    
    std::string nombre = params[2];
    std::string docente = params[3];
    std::string puntaje = params[4];
    std::string asignatura = params[5];
    std::string edicion = params[6];
    std::string anno = params[7];
    
    // Validar formato de nombre del curso
    if (!validarIdentificador(nombre)) {
        std::cout << "(113) ERROR> El nombre de curso \"" << nombre << "\" no tiene un formato adecuado.\n";
        return;
    }
    
    // Validar formato de documento del docente
    if (docente != "NULLDOC" && !validarDocumentoFormato(docente)) {
        std::cout << "(106) ERROR> El documento \"" << docente << "\" no tiene un formato adecuado.\n";
        return;
    }
    
    // Validar formato de puntaje
    if (!validarPuntaje(puntaje)) {
        std::cout << "(110) ERROR> El puntaje \"" << puntaje << "\" no tiene un formato adecuado. Debe ser un entero con 1 o 2 cifras.\n";
        return;
    }
    
    // Validar formato de asignatura
    if (!validarIdentificador(asignatura)) {
        std::cout << "(108) ERROR> El nombre de asignatura \"" << asignatura << "\" no tiene un formato adecuado.\n";
        return;
    }
    
    // Validar formato de edición
    if (!validarEdicion(edicion)) {
        std::cout << "(114) ERROR> La edición \"" << edicion << "\" no tiene un formato adecuado. Debe ser un número entero.\n";
        return;
    }
    
    // Validar formato de año
    if (!validarAnno(anno)) {
        std::cout << "(112) ERROR> El año \"" << anno << "\" no tiene un formato adecuado. Debe ser un entero de cuatro cifras.\n";
        return;
    }
    
    // Verificar si existe el docente (si no es NULLDOC)
    if (docente != "NULLDOC" && !docenteExiste(sistema, docente)) {
        std::cout << "(125) ERROR> No existe en el sistema un docente con el documento \"" << docente << "\".\n";
        return;
    }
    
    // Verificar si existe la asignatura
    if (!buscarAsignatura(sistema->asignaturas, asignatura)) {
        std::cout << "(121) ERROR> La asignatura \"" << asignatura << "\" no existe en el sistema.\n";
        return;
    }
    
    // Verificar si ya existe el curso con el mismo nombre y edición
    int edicionInt = std::stoi(edicion);
    if (cursoExisteConEdicion(sistema, nombre, edicionInt)) {
        std::cout << "(127) ERROR> Ya existe en el sistema un curso con el nombre \"" << nombre << "\" y edición \"" << edicion << "\".\n";
        return;
    }
    
    // Crear y agregar el curso
    int puntajeInt = std::stoi(puntaje);
    int annoInt = std::stoi(anno);
    std::string docenteDoc = (docente == "NULLDOC") ? "" : docente;
    
    TCursoPtr curso = crearCurso(nombre, puntajeInt, edicionInt, annoInt, asignatura, docenteDoc);
    agregarCurso(sistema->cursos, curso);
    cambiosPendientes = true;
    std::cout << "(7) OK> El curso \"" << nombre << "\" vinculado a la asignatura \"" << asignatura << "\" fue agregado con éxito.\n";
    std::cout << "AVISO: Use GUARDAR para persistir los cambios.\n";
}

void cmdAgregarEstudiante(TSistema* sistema, const std::vector<std::string>& params) {
    if (params.size() < 7) {
        std::cout << "(102) ERROR> Cantidad de parámetros incorrecta para \"AGREGAR -E\": [NOMBRE] [APELLIDO] [DOCUMENTO] [FECHA_N] [FECHA_I o -H]. Tipee AYUDA para ver la lista.\n";
        return;
    }
    
    std::string nombre = params[2];
    std::string apellido = params[3];
    std::string documento = params[4];
    std::string fechaNacStr = params[5];
    std::string fechaIngStr = params[6];
    
    // Validar valores reservados
    if (esValorReservado(nombre) || esValorReservado(apellido) || esValorReservado(documento)) {
        std::cout << "(144) ERROR> Los valores \"NULLDOC\" y \"NULL\" están reservados por el sistema y no puedes usarlos como DOCUMENTO, NOMBRE y/o APELLIDO de un estudiante.\n";
        return;
    }
    
    // Validar formato de nombre
    if (!validarNombreApellido(nombre)) {
        std::cout << "(105) ERROR> El nombre o apellido \"" << nombre << "\" no tiene un formato adecuado.\n";
        return;
    }
    
    // Validar formato de apellido
    if (!validarNombreApellido(apellido)) {
        std::cout << "(105) ERROR> El nombre o apellido \"" << apellido << "\" no tiene un formato adecuado.\n";
        return;
    }
    
    // Validar formato de documento
    if (!validarDocumentoFormato(documento)) {
        std::cout << "(106) ERROR> El documento \"" << documento << "\" no tiene un formato adecuado.\n";
        return;
    }
    
    // Validar formato de fecha de nacimiento
    if (!validarFechaFormato(fechaNacStr)) {
        std::cout << "(109) ERROR> La fecha \"" << fechaNacStr << "\" no tiene un formato adecuado. Debe ser DD/MM/AAAA.\n";
        return;
    }
    
    // Procesar fecha de ingreso
    TFecha fechaIngreso;
    if (fechaIngStr == "-H") {
        fechaIngreso = obtenerFechaActual();
    } else {
        if (!validarFechaFormato(fechaIngStr)) {
            std::cout << "(109) ERROR> La fecha \"" << fechaIngStr << "\" no tiene un formato adecuado. Debe ser DD/MM/AAAA.\n";
            return;
        }
        fechaIngreso = stringAFecha(fechaIngStr);
        if (!esFechaValida(fechaIngreso)) {
            std::cout << "(109) ERROR> La fecha \"" << fechaIngStr << "\" no tiene un formato adecuado. Debe ser DD/MM/AAAA.\n";
            return;
        }
    }
    
    // Validar fecha de nacimiento
    TFecha fechaNacimiento = stringAFecha(fechaNacStr);
    if (!esFechaValida(fechaNacimiento)) {
        std::cout << "(109) ERROR> La fecha \"" << fechaNacStr << "\" no tiene un formato adecuado. Debe ser DD/MM/AAAA.\n";
        return;
    }
    
    // Verificar si ya existe el estudiante
    if (estudianteExiste(sistema, documento)) {
        TEstudiantePtr estudianteExistente = buscarEstudiante(sistema->estudiantes, documento);
        std::cout << "(131) ERROR> Ya existe en el sistema un estudiante con el documento \"" << documento << "\": " 
                  << obtenerNombreEstudiante(estudianteExistente) << " " << obtenerApellidoEstudiante(estudianteExistente) << ".\n";
        return;
    }
    
    // Crear y agregar el estudiante
    TEstudiantePtr estudiante = crearEstudiante(nombre, apellido, documento, fechaNacimiento, fechaIngreso);
    agregarEstudiante(sistema->estudiantes, estudiante);
    cambiosPendientes = true;
    std::cout << "(8) OK> El estudiante \"" << nombre << " " << apellido << "\" con documento \"" << documento << "\" fue agregado con éxito.\n";
    std::cout << "AVISO: Use GUARDAR para persistir los cambios.\n";
}

void cmdAgregarExamen(TSistema* sistema, const std::vector<std::string>& params) {
    if (params.size() < 5) {
        std::cout << "(102) ERROR> Cantidad de parámetros incorrecta para \"AGREGAR -Ex\": [CURSO] [EDICION] [FECHA]. Tipee AYUDA para ver la lista.\n";
        return;
    }
    
    std::string nombreCurso = params[2];
    std::string edicion = params[3];
    std::string fechaStr = params[4];
    
    // Validar formato de nombre del curso
    if (!validarIdentificador(nombreCurso)) {
        std::cout << "(113) ERROR> El nombre de curso \"" << nombreCurso << "\" no tiene un formato adecuado.\n";
        return;
    }
    
    // Validar formato de edición
    if (!validarEdicion(edicion)) {
        std::cout << "(114) ERROR> La edición \"" << edicion << "\" no tiene un formato adecuado. Debe ser un número entero.\n";
        return;
    }
    
    // Validar formato de fecha
    if (!validarFechaFormato(fechaStr)) {
        std::cout << "(109) ERROR> La fecha \"" << fechaStr << "\" no tiene un formato adecuado. Debe ser DD/MM/AAAA.\n";
        return;
    }
    
    // Validar que la fecha sea válida
    TFecha fechaExamen = stringAFecha(fechaStr);
    if (!esFechaValida(fechaExamen)) {
        std::cout << "(109) ERROR> La fecha \"" << fechaStr << "\" no tiene un formato adecuado. Debe ser DD/MM/AAAA.\n";
        return;
    }
    
    // Verificar si existe el curso con la edición indicada
    int edicionInt = std::stoi(edicion);
    if (!cursoExisteConEdicion(sistema, nombreCurso, edicionInt)) {
        std::cout << "(128) ERROR> No existe en el sistema un curso con el nombre \"" << nombreCurso << "\" y edición \"" << edicion << "\".\n";
        return;
    }
    
    // Verificar si ya existe un examen para el curso
    if (buscarExamen(sistema->examenes, nombreCurso)) {
        TExamenPtr examenExistente = buscarExamen(sistema->examenes, nombreCurso);
        std::cout << "(138) ERROR> Ya existe un examen para el curso \"" << nombreCurso << "\" en su edición \"" << edicion << "\" con fecha " << fechaAString(obtenerFechaExamen(examenExistente)) << ".\n";
        return;
    }
    
    // Crear y agregar el examen
    TExamenPtr examen = crearExamen(nombreCurso, fechaExamen);
    agregarExamen(sistema->examenes, examen);
    cambiosPendientes = true;
    std::cout << "(11) OK> Se registró un examen para el curso \"" << nombreCurso << "\" en su edición \"" << edicion << "\" con fecha " << fechaStr << ".\n";
    std::cout << "AVISO: Use GUARDAR para persistir los cambios.\n";
}

void cmdModificar(TSistema* sistema, const std::vector<std::string>& params) {
    if (params.size() < 2) {
        std::cout << "(102) ERROR> Cantidad de parámetros incorrecta para \"MODIFICAR\": -M [parametros]. Tipee AYUDA para ver la lista.\n";
        return;
    }
    
    std::string parametro = params[1];
    std::transform(parametro.begin(), parametro.end(), parametro.begin(), ::toupper);
    
    if (parametro == "-M") {
        cmdModificarMateria(sistema, params);
    } else if (parametro == "-A") {
        cmdModificarAsignatura(sistema, params);
    } else if (parametro == "-D") {
        cmdModificarDocente(sistema, params);
    } else if (parametro == "-C") {
        cmdModificarCurso(sistema, params);
    } else if (parametro == "-E") {
        cmdModificarEstudiante(sistema, params);
    } else if (parametro == "-EX") {
        cmdModificarExamen(sistema, params);
    } else {
        std::cout << "(103) ERROR> El parámetro \"" << params[1] << "\" no existe o no es indicado para el comando \"MODIFICAR\". Tipee AYUDA para ver la lista.\n";
    }
}

void cmdModificarMateria(TSistema* sistema, const std::vector<std::string>& params) {
    if (params.size() < 4) {
        std::cout << "(102) ERROR> Cantidad de parámetros incorrecta para \"MODIFICAR -M\": [NOMBRE ACTUAL] [NUEVO NOMBRE]. Tipee AYUDA para ver la lista.\n";
        return;
    }
    
    std::string nombreActual = params[2];
    std::string nuevoNombre = params[3];
    
    // Validar formato del nombre actual
    if (!validarIdentificador(nombreActual)) {
        std::cout << "(107) ERROR> El nombre de materia \"" << nombreActual << "\" no tiene un formato adecuado.\n";
        return;
    }
    
    // Validar formato del nuevo nombre
    if (!validarIdentificador(nuevoNombre)) {
        std::cout << "(107) ERROR> El nombre de materia \"" << nuevoNombre << "\" no tiene un formato adecuado.\n";
        return;
    }
    
    // Verificar si existe la materia con el nombre actual
    TMateriaPtr materia = buscarMateria(sistema->materias, nombreActual);
    if (!materia) {
        std::cout << "(118) ERROR> No existe en el sistema una materia con el nombre \"" << nombreActual << "\".\n";
        return;
    }
    
    // Verificar si ya existe una materia con el nuevo nombre
    if (materiaExiste(sistema, nuevoNombre)) {
        std::cout << "(116) ERROR> Ya existe en el sistema una materia con el nombre \"" << nuevoNombre << "\".\n";
        return;
    }
    
    // Modificar la materia
    modificarNombreMateria(materia, nuevoNombre);
    cambiosPendientes = true;
    std::cout << "(20) OK> La materia fue modificada al nombre \"" << nuevoNombre << "\".\n";
    std::cout << "AVISO: Use GUARDAR para persistir los cambios.\n";
}

void cmdModificarAsignatura(TSistema* sistema, const std::vector<std::string>& params) {
    if (params.size() < 4) {
        std::cout << "(102) ERROR> Cantidad de parámetros incorrecta para \"MODIFICAR -A\": [NOMBRE ACTUAL] [NUEVO NOMBRE]. Tipee AYUDA para ver la lista.\n";
        return;
    }
    
    std::string nombreActual = params[2];
    std::string nuevoNombre = params[3];
    
    // Validar formato del nombre actual
    if (!validarIdentificador(nombreActual)) {
        std::cout << "(108) ERROR> El nombre de asignatura \"" << nombreActual << "\" no tiene un formato adecuado.\n";
        return;
    }
    
    // Validar formato del nuevo nombre
    if (!validarIdentificador(nuevoNombre)) {
        std::cout << "(108) ERROR> El nombre de asignatura \"" << nuevoNombre << "\" no tiene un formato adecuado.\n";
        return;
    }
    
    // Verificar si existe la asignatura con el nombre actual
    TAsignaturaPtr asignatura = buscarAsignatura(sistema->asignaturas, nombreActual);
    if (!asignatura) {
        std::cout << "(121) ERROR> La asignatura \"" << nombreActual << "\" no existe en el sistema.\n";
        return;
    }
    
    // Verificar si ya existe una asignatura con el nuevo nombre
    if (buscarAsignatura(sistema->asignaturas, nuevoNombre)) {
        std::cout << "(117) ERROR> Ya existe en el sistema una asignatura con el nombre \"" << nuevoNombre << "\".\n";
        return;
    }
    
    // Modificar la asignatura
    modificarNombreAsignatura(asignatura, nuevoNombre);
    cambiosPendientes = true;
    std::cout << "(21) OK> La asignatura fue modificada al nombre \"" << nuevoNombre << "\".\n";
    std::cout << "AVISO: Use GUARDAR para persistir los cambios.\n";
}

void cmdModificarDocente(TSistema* sistema, const std::vector<std::string>& params) {
    if (params.size() < 8) {
        std::cout << "(102) ERROR> Cantidad de parámetros incorrecta para \"MODIFICAR -D\": [DOCUMENTO] [NNOMBRE] [NAPELLIDO] [NFECHA N] [NGRADO] [N FECHA I]. Tipee AYUDA para ver la lista.\n";
        return;
    }
    
    std::string documento = params[2];
    std::string nuevoNombre = params[3];
    std::string nuevoApellido = params[4];
    std::string nuevaFechaNacStr = params[5];
    std::string nuevoGrado = params[6];
    std::string nuevaFechaIngStr = params[7];
    
    // Validar formato del documento
    if (!validarDocumentoFormato(documento)) {
        std::cout << "(106) ERROR> El documento \"" << documento << "\" no tiene un formato adecuado.\n";
        return;
    }
    
    // Verificar si existe el docente
    TDocentePtr docente = buscarDocente(sistema->docentes, documento);
    if (!docente) {
        std::cout << "(125) ERROR> No existe en el sistema un docente con el documento \"" << documento << "\".\n";
        return;
    }
    
    // Validar y modificar nombre si no es #
    if (nuevoNombre != "#") {
        if (!validarNombreApellido(nuevoNombre)) {
            std::cout << "(105) ERROR> El nombre o apellido \"" << nuevoNombre << "\" no tiene un formato adecuado.\n";
            return;
        }
        modificarNombreDocente(docente, nuevoNombre);
    }
    
    // Validar y modificar apellido si no es #
    if (nuevoApellido != "#") {
        if (!validarNombreApellido(nuevoApellido)) {
            std::cout << "(105) ERROR> El nombre o apellido \"" << nuevoApellido << "\" no tiene un formato adecuado.\n";
            return;
        }
        modificarApellidoDocente(docente, nuevoApellido);
    }
    
    // Validar y modificar fecha de nacimiento si no es #
    if (nuevaFechaNacStr != "#") {
        if (!validarFechaFormato(nuevaFechaNacStr)) {
            std::cout << "(109) ERROR> La fecha \"" << nuevaFechaNacStr << "\" no tiene un formato adecuado. Debe ser DD/MM/AAAA.\n";
            return;
        }
        TFecha nuevaFechaNac = stringAFecha(nuevaFechaNacStr);
        if (!esFechaValida(nuevaFechaNac)) {
            std::cout << "(109) ERROR> La fecha \"" << nuevaFechaNacStr << "\" no tiene un formato adecuado. Debe ser DD/MM/AAAA.\n";
            return;
        }
        modificarFechaNacimientoDocente(docente, nuevaFechaNac);
    }
    
    // Validar y modificar grado si no es #
    if (nuevoGrado != "#") {
        if (!validarGrado(nuevoGrado)) {
            std::cout << "(111) ERROR> El grado \"" << nuevoGrado << "\" no tiene formato adecuado. Debe ser un número de una cifra de 1 a 5.\n";
            return;
        }
        modificarGradoDocente(docente, nuevoGrado);
    }
    
    // Validar y modificar fecha de ingreso si no es #
    if (nuevaFechaIngStr != "#") {
        TFecha nuevaFechaIng;
        if (nuevaFechaIngStr == "-H") {
            nuevaFechaIng = obtenerFechaActual();
        } else {
            if (!validarFechaFormato(nuevaFechaIngStr)) {
                std::cout << "(109) ERROR> La fecha \"" << nuevaFechaIngStr << "\" no tiene un formato adecuado. Debe ser DD/MM/AAAA.\n";
                return;
            }
            nuevaFechaIng = stringAFecha(nuevaFechaIngStr);
            if (!esFechaValida(nuevaFechaIng)) {
                std::cout << "(109) ERROR> La fecha \"" << nuevaFechaIngStr << "\" no tiene un formato adecuado. Debe ser DD/MM/AAAA.\n";
                return;
            }
        }
        modificarFechaIngresoDocente(docente, nuevaFechaIng);
    }
    
    cambiosPendientes = true;
    std::cout << "(22) OK> El docente con documento \"" << documento << "\" fue modificado con éxito.\n";
    std::cout << "AVISO: Use GUARDAR para persistir los cambios.\n";
}

void cmdModificarCurso(TSistema* sistema, const std::vector<std::string>& params) {
    if (params.size() < 11) {
        std::cout << "(102) ERROR> Cantidad de parámetros incorrecta para \"MODIFICAR -C\": [NOMBRE] [EDICION] [NNOMBRE] [NEDICION] [NDOCENTE] [NPUNTAJE] [NASIGNATURA] [NEDICION] [NAÑO]. Tipee AYUDA para ver la lista.\n";
        return;
    }
    
    std::string nombre = params[2];
    std::string edicion = params[3];
    std::string nuevoNombre = params[4];
    std::string nuevaEdicion = params[5];
    std::string nuevoDocente = params[6];
    std::string nuevoPuntaje = params[7];
    std::string nuevaAsignatura = params[8];
    std::string nuevaEdicion2 = params[9];
    std::string nuevoAnio = params[10];
    
    // Validar formato del nombre actual
    if (!validarIdentificador(nombre)) {
        std::cout << "(113) ERROR> El nombre de curso \"" << nombre << "\" no tiene un formato adecuado.\n";
        return;
    }
    
    // Validar formato de la edición actual
    if (!validarEdicion(edicion)) {
        std::cout << "(114) ERROR> La edición \"" << edicion << "\" no tiene un formato adecuado. Debe ser un número entero.\n";
        return;
    }
    
    // Buscar el curso
    int edicionInt = std::stoi(edicion);
    TCursoPtr curso = buscarCursoPorNombreYEdicion(sistema->cursos, nombre, edicionInt);
    if (!curso) {
        std::cout << "(128) ERROR> No existe en el sistema un curso con el nombre \"" << nombre << "\" y edición \"" << edicion << "\".\n";
        return;
    }
    
    // Validar nuevo nombre si no es #
    if (nuevoNombre != "#") {
        if (!validarIdentificador(nuevoNombre)) {
            std::cout << "(113) ERROR> El nombre de curso \"" << nuevoNombre << "\" no tiene un formato adecuado.\n";
            return;
        }
    }
    
    // Validar nueva edición si no es #
    int nuevaEdicionInt = edicionInt;
    if (nuevaEdicion != "#") {
        if (!validarEdicion(nuevaEdicion)) {
            std::cout << "(114) ERROR> La edición \"" << nuevaEdicion << "\" no tiene un formato adecuado. Debe ser un número entero.\n";
            return;
        }
        nuevaEdicionInt = std::stoi(nuevaEdicion);
    }
    
    // Verificar si ya existe curso con nuevo nombre y nueva edición
    std::string nombreFinal = (nuevoNombre != "#") ? nuevoNombre : nombre;
    if (nombreFinal != nombre || nuevaEdicionInt != edicionInt) {
        if (cursoExisteConEdicion(sistema, nombreFinal, nuevaEdicionInt)) {
            std::cout << "(127) ERROR> Ya existe en el sistema un curso con el nombre \"" << nombreFinal << "\" y edición \"" << nuevaEdicionInt << "\".\n";
            return;
        }
    }
    
    // Validar nuevo docente si no es # ni NULLDOC
    if (nuevoDocente != "#") {
        if (nuevoDocente != "NULLDOC" && !validarDocumentoFormato(nuevoDocente)) {
            std::cout << "(106) ERROR> El documento \"" << nuevoDocente << "\" no tiene un formato adecuado.\n";
            return;
        }
        if (nuevoDocente != "NULLDOC" && !docenteExiste(sistema, nuevoDocente)) {
            std::cout << "(125) ERROR> No existe en el sistema un docente con el documento \"" << nuevoDocente << "\".\n";
            return;
        }
    }
    
    // Validar nuevo puntaje si no es #
    if (nuevoPuntaje != "#") {
        if (!validarPuntaje(nuevoPuntaje)) {
            std::cout << "(110) ERROR> El puntaje \"" << nuevoPuntaje << "\" no tiene un formato adecuado. Debe ser un entero con 1 o 2 cifras.\n";
            return;
        }
    }
    
    // Validar nueva asignatura si no es #
    if (nuevaAsignatura != "#") {
        if (!validarIdentificador(nuevaAsignatura)) {
            std::cout << "(108) ERROR> El nombre de asignatura \"" << nuevaAsignatura << "\" no tiene un formato adecuado.\n";
            return;
        }
        if (!buscarAsignatura(sistema->asignaturas, nuevaAsignatura)) {
            std::cout << "(121) ERROR> La asignatura \"" << nuevaAsignatura << "\" no existe en el sistema.\n";
            return;
        }
    }
    
    // Validar nuevo año si no es #
    if (nuevoAnio != "#") {
        if (!validarAnno(nuevoAnio)) {
            std::cout << "(112) ERROR> El año \"" << nuevoAnio << "\" no tiene un formato adecuado. Debe ser un entero de cuatro cifras.\n";
            return;
        }
    }
    
    // Aplicar modificaciones
    if (nuevoNombre != "#") {
        modificarNombreCurso(curso, nuevoNombre);
    }
    if (nuevaEdicion != "#") {
        modificarEdicionCurso(curso, nuevaEdicionInt);
    }
    if (nuevoDocente != "#") {
        std::string docenteDoc = (nuevoDocente == "NULLDOC") ? "" : nuevoDocente;
        asignarDocenteCurso(curso, docenteDoc);
    }
    if (nuevoPuntaje != "#") {
        modificarPuntajeMaximoCurso(curso, std::stoi(nuevoPuntaje));
    }
    if (nuevaAsignatura != "#") {
        modificarAsignaturaCurso(curso, nuevaAsignatura);
    }
    if (nuevoAnio != "#") {
        modificarAnioCurso(curso, std::stoi(nuevoAnio));
    }
    
    cambiosPendientes = true;
    std::cout << "(23) OK> El curso \"" << nombre << "\" edición \"" << edicion << "\" fue modificado con éxito.\n";
    std::cout << "AVISO: Use GUARDAR para persistir los cambios.\n";
}

void cmdModificarEstudiante(TSistema* sistema, const std::vector<std::string>& params) {
    if (params.size() < 7) {
        std::cout << "(102) ERROR> Cantidad de parámetros incorrecta para \"MODIFICAR -E\": [DOCUMENTO] [NNOMBRE] [NAPELLIDO] [NFECHA N] [NFECHA I o -H]. Tipee AYUDA para ver la lista.\n";
        return;
    }
    
    std::string documento = params[2];
    std::string nuevoNombre = params[3];
    std::string nuevoApellido = params[4];
    std::string nuevaFechaNacStr = params[5];
    std::string nuevaFechaIngStr = params[6];
    
    // Validar formato del documento
    if (!validarDocumentoFormato(documento)) {
        std::cout << "(106) ERROR> El documento \"" << documento << "\" no tiene un formato adecuado.\n";
        return;
    }
    
    // Verificar si existe el estudiante
    TEstudiantePtr estudiante = buscarEstudiante(sistema->estudiantes, documento);
    if (!estudiante) {
        std::cout << "(132) ERROR> No existe en el sistema un estudiante con el documento \"" << documento << "\".\n";
        return;
    }
    
    // Validar y modificar nombre si no es #
    if (nuevoNombre != "#") {
        if (!validarNombreApellido(nuevoNombre)) {
            std::cout << "(105) ERROR> El nombre o apellido \"" << nuevoNombre << "\" no tiene un formato adecuado.\n";
            return;
        }
        modificarNombreEstudiante(estudiante, nuevoNombre);
    }
    
    // Validar y modificar apellido si no es #
    if (nuevoApellido != "#") {
        if (!validarNombreApellido(nuevoApellido)) {
            std::cout << "(105) ERROR> El nombre o apellido \"" << nuevoApellido << "\" no tiene un formato adecuado.\n";
            return;
        }
        modificarApellidoEstudiante(estudiante, nuevoApellido);
    }
    
    // Validar y modificar fecha de nacimiento si no es #
    if (nuevaFechaNacStr != "#") {
        if (!validarFechaFormato(nuevaFechaNacStr)) {
            std::cout << "(109) ERROR> La fecha \"" << nuevaFechaNacStr << "\" no tiene un formato adecuado. Debe ser DD/MM/AAAA.\n";
            return;
        }
        TFecha nuevaFechaNac = stringAFecha(nuevaFechaNacStr);
        if (!esFechaValida(nuevaFechaNac)) {
            std::cout << "(109) ERROR> La fecha \"" << nuevaFechaNacStr << "\" no tiene un formato adecuado. Debe ser DD/MM/AAAA.\n";
            return;
        }
        modificarFechaNacimientoEstudiante(estudiante, nuevaFechaNac);
    }
    
    // Validar y modificar fecha de ingreso si no es #
    if (nuevaFechaIngStr != "#") {
        TFecha nuevaFechaIng;
        if (nuevaFechaIngStr == "-H") {
            nuevaFechaIng = obtenerFechaActual();
        } else {
            if (!validarFechaFormato(nuevaFechaIngStr)) {
                std::cout << "(109) ERROR> La fecha \"" << nuevaFechaIngStr << "\" no tiene un formato adecuado. Debe ser DD/MM/AAAA.\n";
                return;
            }
            nuevaFechaIng = stringAFecha(nuevaFechaIngStr);
            if (!esFechaValida(nuevaFechaIng)) {
                std::cout << "(109) ERROR> La fecha \"" << nuevaFechaIngStr << "\" no tiene un formato adecuado. Debe ser DD/MM/AAAA.\n";
                return;
            }
        }
        modificarFechaIngresoEstudiante(estudiante, nuevaFechaIng);
    }
    
    cambiosPendientes = true;
    std::cout << "(24) OK> El estudiante con documento \"" << documento << "\" fue modificado con éxito.\n";
    std::cout << "AVISO: Use GUARDAR para persistir los cambios.\n";
}

void cmdModificarExamen(TSistema* sistema, const std::vector<std::string>& params) {
    if (params.size() < 6) {
        std::cout << "(102) ERROR> Cantidad de parámetros incorrecta para \"MODIFICAR -Ex\": [CURSO] [EDICION] [FECHA] [NFECHA]. Tipee AYUDA para ver la lista.\n";
        return;
    }
    
    std::string nombreCurso = params[2];
    std::string edicion = params[3];
    std::string fechaStr = params[4];
    std::string nuevaFechaStr = params[5];
    
    // Validar formato de nombre del curso
    if (!validarIdentificador(nombreCurso)) {
        std::cout << "(113) ERROR> El nombre de curso \"" << nombreCurso << "\" no tiene un formato adecuado.\n";
        return;
    }
    
    // Validar formato de fecha actual
    if (!validarFechaFormato(fechaStr)) {
        std::cout << "(109) ERROR> La fecha \"" << fechaStr << "\" no tiene un formato adecuado. Debe ser DD/MM/AAAA.\n";
        return;
    }
    
    // Validar formato de nueva fecha
    if (!validarFechaFormato(nuevaFechaStr)) {
        std::cout << "(109) ERROR> La fecha \"" << nuevaFechaStr << "\" no tiene un formato adecuado. Debe ser DD/MM/AAAA.\n";
        return;
    }
    
    // Validar que las fechas sean válidas
    TFecha fechaActual = stringAFecha(fechaStr);
    if (!esFechaValida(fechaActual)) {
        std::cout << "(109) ERROR> La fecha \"" << fechaStr << "\" no tiene un formato adecuado. Debe ser DD/MM/AAAA.\n";
        return;
    }
    
    TFecha nuevaFecha = stringAFecha(nuevaFechaStr);
    if (!esFechaValida(nuevaFecha)) {
        std::cout << "(109) ERROR> La fecha \"" << nuevaFechaStr << "\" no tiene un formato adecuado. Debe ser DD/MM/AAAA.\n";
        return;
    }
    
    // Verificar si existe el curso con la edición indicada
    int edicionInt = std::stoi(edicion);
    if (!cursoExisteConEdicion(sistema, nombreCurso, edicionInt)) {
        std::cout << "(128) ERROR> No existe en el sistema un curso con el nombre \"" << nombreCurso << "\" y edición \"" << edicion << "\".\n";
        return;
    }
    
    // Buscar el examen con la fecha específica
    TExamenPtr examen = buscarExamenPorFecha(sistema->examenes, nombreCurso, fechaActual);
    if (!examen) {
        std::cout << "(139) ERROR> No existe en el sistema un examen para el curso \"" << nombreCurso << "\" en su edición \"" << edicion << "\" con fecha " << fechaStr << ".\n";
        return;
    }
    
    // Verificar si ya existe un examen con la nueva fecha para el mismo curso
    TExamenPtr examenExistente = buscarExamenPorFecha(sistema->examenes, nombreCurso, nuevaFecha);
    if (examenExistente && examenExistente != examen) {
        std::cout << "(138) ERROR> Ya existe un examen para el curso \"" << nombreCurso << "\" en su edición \"" << edicion << "\" con fecha " << nuevaFechaStr << ".\n";
        return;
    }
    
    // Modificar la fecha del examen
    modificarFechaExamen(examen, nuevaFecha);
    cambiosPendientes = true;
    std::cout << "(25) OK> El examen del curso \"" << nombreCurso << "\" edición \"" << edicion << "\" fue modificado a la fecha \"" << nuevaFechaStr << "\".\n";
    std::cout << "AVISO: Use GUARDAR para persistir los cambios.\n";
}

void cmdInscribir(TSistema* sistema, const std::vector<std::string>& params) {
    if (params.size() < 3) {
        std::cout << "(102) ERROR> Cantidad de parámetros incorrecta para \"INSCRIBIR\": -E -C|-Ex|-D -C [parametros]. Tipee AYUDA para ver la lista.\n";
        return;
    }
    
    std::string param1 = params[1];
    std::string param2 = params[2];
    std::transform(param1.begin(), param1.end(), param1.begin(), ::toupper);
    std::transform(param2.begin(), param2.end(), param2.begin(), ::toupper);
    
    if (param1 == "-E" && param2 == "-C") {
        cmdInscribirCurso(sistema, params);
    } else if (param1 == "-E" && param2 == "-EX") {
        cmdInscribirExamen(sistema, params);
    } else if (param1 == "-D" && param2 == "-C") {
        cmdInscribirDocenteCurso(sistema, params);
    } else {
        std::cout << "(103) ERROR> El parámetro \"" << params[1] << " " << params[2] << "\" no existe o no es indicado para el comando \"INSCRIBIR\". Tipee AYUDA para ver la lista.\n";
    }
}

void cmdInscribirCurso(TSistema* sistema, const std::vector<std::string>& params) {
    if (params.size() < 6) {
        std::cout << "(102) ERROR> Cantidad de parámetros incorrecta para \"INSCRIBIR -E -C\": [DOCUMENTO] [CURSO] [EDICION]. Tipee AYUDA para ver la lista.\n";
        return;
    }
    
    std::string documento = params[3];
    std::string nombreCurso = params[4];
    std::string edicion = params[5];
    
    // Validar formato de documento
    if (!validarDocumentoFormato(documento)) {
        std::cout << "(106) ERROR> El documento \"" << documento << "\" no tiene un formato adecuado.\n";
        return;
    }
    
    // Validar formato de nombre del curso
    if (!validarIdentificador(nombreCurso)) {
        std::cout << "(113) ERROR> El nombre de curso \"" << nombreCurso << "\" no tiene un formato adecuado.\n";
        return;
    }
    
    // Validar formato de edición
    if (!validarEdicion(edicion)) {
        std::cout << "(114) ERROR> La edición \"" << edicion << "\" no tiene un formato adecuado. Debe ser un número entero.\n";
        return;
    }
    
    // Verificar si existe el estudiante
    if (!estudianteExiste(sistema, documento)) {
        std::cout << "(132) ERROR> No existe en el sistema un estudiante con el documento \"" << documento << "\".\n";
        return;
    }
    
    // Verificar si existe el curso con la edición indicada
    int edicionInt = std::stoi(edicion);
    if (!cursoExisteConEdicion(sistema, nombreCurso, edicionInt)) {
        std::cout << "(128) ERROR> No existe en el sistema un curso con el nombre \"" << nombreCurso << "\" y edición \"" << edicion << "\".\n";
        return;
    }
    
    // Obtener datos del estudiante
    TEstudiantePtr estudiante = buscarEstudiante(sistema->estudiantes, documento);
    std::string nombreEstudiante = obtenerNombreEstudiante(estudiante);
    std::string apellidoEstudiante = obtenerApellidoEstudiante(estudiante);
    
    // Verificar si el estudiante ya está inscrito en el curso
    if (estaInscrito(sistema->inscripciones, documento, nombreCurso)) {
        std::cout << "(133) ERROR> El estudiante con el nombre \"" << nombreEstudiante << " " << apellidoEstudiante << "\" con documento \"" << documento << "\" ya está inscrito al curso \"" << nombreCurso << "\".\n";
        return;
    }
    
    // Crear y agregar la inscripción
    TInscripcionPtr inscripcion = crearInscripcionCompleta(documento, nombreCurso, 0.0, CURSANDO);
    agregarInscripcion(sistema->inscripciones, inscripcion);
    cambiosPendientes = true;
    std::cout << "(9) OK> El estudiante \"" << nombreEstudiante << " " << apellidoEstudiante << "\" con documento \"" << documento << "\" fue inscrito al curso \"" << nombreCurso << "\".\n";
    std::cout << "AVISO: Use GUARDAR para persistir los cambios.\n";
}

void cmdInscribirExamen(TSistema* sistema, const std::vector<std::string>& params) {
    if (params.size() < 7) {
        std::cout << "(102) ERROR> Cantidad de parámetros incorrecta para \"INSCRIBIR -E -Ex\": [DOCUMENTO] [CURSO] [EDICION] [FECHA]. Tipee AYUDA para ver la lista.\n";
        return;
    }
    
    std::string documento = params[3];
    std::string nombreCurso = params[4];
    std::string edicion = params[5];
    std::string fechaStr = params[6];
    
    // Validar formato de documento
    if (!validarDocumentoFormato(documento)) {
        std::cout << "(106) ERROR> El documento \"" << documento << "\" no tiene un formato adecuado.\n";
        return;
    }
    
    // Validar formato de nombre del curso
    if (!validarIdentificador(nombreCurso)) {
        std::cout << "(113) ERROR> El nombre de curso \"" << nombreCurso << "\" no tiene un formato adecuado.\n";
        return;
    }
    
    // Validar formato de edición
    if (!validarEdicion(edicion)) {
        std::cout << "(114) ERROR> La edición \"" << edicion << "\" no tiene un formato adecuado. Debe ser un número entero.\n";
        return;
    }
    
    // Validar formato de fecha
    if (!validarFechaFormato(fechaStr)) {
        std::cout << "(109) ERROR> La fecha \"" << fechaStr << "\" no tiene un formato adecuado. Debe ser DD/MM/AAAA.\n";
        return;
    }
    
    // Verificar si existe el estudiante
    if (!estudianteExiste(sistema, documento)) {
        std::cout << "(132) ERROR> No existe en el sistema un estudiante con el documento \"" << documento << "\".\n";
        return;
    }
    
    // Verificar si existe el curso con la edición indicada
    int edicionInt = std::stoi(edicion);
    if (!cursoExisteConEdicion(sistema, nombreCurso, edicionInt)) {
        std::cout << "(128) ERROR> No existe en el sistema un curso con el nombre \"" << nombreCurso << "\" y edición \"" << edicion << "\".\n";
        return;
    }
    
    // Obtener datos del estudiante
    TEstudiantePtr estudiante = buscarEstudiante(sistema->estudiantes, documento);
    std::string nombreEstudiante = obtenerNombreEstudiante(estudiante);
    std::string apellidoEstudiante = obtenerApellidoEstudiante(estudiante);
    
    // Verificar si el estudiante está inscrito al curso
    if (!estaInscrito(sistema->inscripciones, documento, nombreCurso)) {
        std::cout << "(137) ERROR> El estudiante con el nombre \"" << nombreEstudiante << " " << apellidoEstudiante << "\" con documento \"" << documento << "\" no está inscrito al curso \"" << nombreCurso << "\".\n";
        return;
    }
    
    // Verificar si existe un examen para el curso en la fecha indicada
    TFecha fechaExamen = stringAFecha(fechaStr);
    if (!buscarExamenPorFecha(sistema->examenes, nombreCurso, fechaExamen)) {
        std::cout << "(130) ERROR> No existe en el sistema un examen asignado al curso \"" << nombreCurso << "\" en su edición \"" << edicion << "\".\n";
        return;
    }
    
    // Verificar si el estudiante ya está inscrito en el examen
    if (estaInscritoExamen(sistema->inscripcionesExamen, documento, nombreCurso)) {
        std::cout << "(136) ERROR> El estudiante con nombre \"" << nombreEstudiante << " " << apellidoEstudiante << "\" con documento \"" << documento << "\" ya está inscrito al examen del curso \"" << nombreCurso << "\" en su edición \"" << edicion << "\".\n";
        return;
    }
    
    // Crear y agregar la inscripción al examen
    TInscripcionExamenPtr inscripcionExamen = crearInscripcionExamen(documento, nombreCurso, 0.0);
    agregarInscripcionExamen(sistema->inscripcionesExamen, inscripcionExamen);
    cambiosPendientes = true;
    std::cout << "(12) OK> El estudiante \"" << nombreEstudiante << " " << apellidoEstudiante << "\" con documento \"" << documento << "\" fue inscrito al examen del curso \"" << nombreCurso << "\" en su edición \"" << edicion << "\".\n";
    std::cout << "AVISO: Use GUARDAR para persistir los cambios.\n";
}

void cmdInscribirDocenteCurso(TSistema* sistema, const std::vector<std::string>& params) {
    if (params.size() < 6) {
        std::cout << "(102) ERROR> Cantidad de parámetros incorrecta para \"INSCRIBIR -D -C\": [DOCUMENTO] [CURSO] [EDICION]. Tipee AYUDA para ver la lista.\n";
        return;
    }
    
    std::string documento = params[3];
    std::string nombreCurso = params[4];
    std::string edicion = params[5];
    
    // Validar formato de documento
    if (!validarDocumentoFormato(documento)) {
        std::cout << "(106) ERROR> El documento \"" << documento << "\" no tiene un formato adecuado.\n";
        return;
    }
    
    // Validar formato de nombre del curso
    if (!validarIdentificador(nombreCurso)) {
        std::cout << "(113) ERROR> El nombre de curso \"" << nombreCurso << "\" no tiene un formato adecuado.\n";
        return;
    }
    
    // Validar formato de edición
    if (!validarEdicion(edicion)) {
        std::cout << "(114) ERROR> La edición \"" << edicion << "\" no tiene un formato adecuado. Debe ser un número entero.\n";
        return;
    }
    
    // Verificar si existe el docente
    if (!docenteExiste(sistema, documento)) {
        std::cout << "(125) ERROR> No existe en el sistema un docente con el documento \"" << documento << "\".\n";
        return;
    }
    
    // Verificar si existe el curso con la edición indicada
    int edicionInt = std::stoi(edicion);
    if (!cursoExisteConEdicion(sistema, nombreCurso, edicionInt)) {
        std::cout << "(128) ERROR> No existe en el sistema un curso con el nombre \"" << nombreCurso << "\" y edición \"" << edicion << "\".\n";
        return;
    }
    
    // Obtener datos del docente
    TDocentePtr docente = buscarDocente(sistema->docentes, documento);
    std::string nombreDocente = obtenerNombreDocente(docente);
    std::string apellidoDocente = obtenerApellidoDocente(docente);
    
    // Verificar si el docente ya está inscrito en el curso
    if (estaInscritoDocente(sistema->inscripcionesDocente, documento, nombreCurso, edicionInt)) {
        std::cout << "(126) ERROR> El docente con el nombre \"" << nombreDocente << " " << apellidoDocente << "\" con documento \"" << documento << "\" ya está inscrito al curso \"" << nombreCurso << "\" edición \"" << edicion << "\".\n";
        return;
    }
    
    // Crear y agregar la inscripción
    TInscripcionDocentePtr inscripcion = crearInscripcionDocente(documento, nombreCurso, edicionInt);
    agregarInscripcionDocente(sistema->inscripcionesDocente, inscripcion);
    cambiosPendientes = true;
    std::cout << "(6) OK> El docente \"" << nombreDocente << " " << apellidoDocente << "\" con documento \"" << documento << "\" fue inscrito al curso \"" << nombreCurso << "\" edición \"" << edicion << "\".\n";
    std::cout << "AVISO: Use GUARDAR para persistir los cambios.\n";
}

void cmdEvaluar(TSistema* sistema, const std::vector<std::string>& params) {
    if (params.size() < 2) {
        std::cout << "(102) ERROR> Cantidad de parámetros incorrecta para \"EVALUAR\": -C|-Ex [parametros]. Tipee AYUDA para ver la lista.\n";
        return;
    }
    
    std::string parametro = params[1];
    std::transform(parametro.begin(), parametro.end(), parametro.begin(), ::toupper);
    
    if (parametro == "-C") {
        cmdEvaluarCurso(sistema, params);
    } else if (parametro == "-EX") {
        cmdEvaluarExamen(sistema, params);
    } else {
        std::cout << "(103) ERROR> El parámetro \"" << params[1] << "\" no existe o no es indicado para el comando \"EVALUAR\". Tipee AYUDA para ver la lista.\n";
    }
}

void cmdEvaluarCurso(TSistema* sistema, const std::vector<std::string>& params) {
    if (params.size() < 7) {
        std::cout << "(102) ERROR> Cantidad de parámetros incorrecta para \"EVALUAR -C\": [DOCUMENTO] [CURSO] [EDICION] [NOTA] [ESTADO]. Tipee AYUDA para ver la lista.\n";
        return;
    }
    
    std::string documento = params[2];
    std::string nombreCurso = params[3];
    std::string edicion = params[4];
    std::string notaStr = params[5];
    std::string estado = params[6];
    
    // Validar formato de documento
    if (!validarDocumentoFormato(documento)) {
        std::cout << "(106) ERROR> El documento \"" << documento << "\" no tiene un formato adecuado.\n";
        return;
    }
    
    // Validar formato de nombre del curso
    if (!validarIdentificador(nombreCurso)) {
        std::cout << "(113) ERROR> El nombre de curso \"" << nombreCurso << "\" no tiene un formato adecuado.\n";
        return;
    }
    
    // Validar formato de edición
    if (!validarEdicion(edicion)) {
        std::cout << "(114) ERROR> La edición \"" << edicion << "\" no tiene un formato adecuado. Debe ser un número entero.\n";
        return;
    }
    
    // Validar formato de nota
    if (!validarNota(notaStr)) {
        std::cout << "(110) ERROR> El puntaje \"" << notaStr << "\" no tiene un formato adecuado. Debe ser un número entre 0 y 100.\n";
        return;
    }
    
    // Validar estado
    std::string estadoUpper = estado;
    std::transform(estadoUpper.begin(), estadoUpper.end(), estadoUpper.begin(), ::toupper);
    if (estadoUpper != "-CU" && estadoUpper != "-AP" && estadoUpper != "-RE" && estadoUpper != "-EX") {
        std::cout << "(103) ERROR> El parámetro \"" << estado << "\" no existe o no es indicado para el comando \"EVALUAR -C\". Tipee AYUDA para ver la lista.\n";
        return;
    }
    
    // Verificar si existe el estudiante
    if (!estudianteExiste(sistema, documento)) {
        std::cout << "(132) ERROR> No existe en el sistema un estudiante con el documento \"" << documento << "\".\n";
        return;
    }
    
    // Verificar si existe el curso con la edición indicada
    int edicionInt = std::stoi(edicion);
    if (!cursoExisteConEdicion(sistema, nombreCurso, edicionInt)) {
        std::cout << "(128) ERROR> No existe en el sistema un curso con el nombre \"" << nombreCurso << "\" y edición \"" << edicion << "\".\n";
        return;
    }
    
    // Verificar si el estudiante está inscrito al curso
    if (!estaInscrito(sistema->inscripciones, documento, nombreCurso)) {
        std::cout << "(134) ERROR> El estudiante con \"" << documento << "\" no está inscrito al curso \"" << nombreCurso << "\" en su edición \"" << edicion << "\".\n";
        return;
    }
    
    float nota = std::stof(notaStr);
    
    // Verificar si la nota es superior al puntaje máximo del curso
    TCursoPtr curso = buscarCursoPorNombreYEdicion(sistema->cursos, nombreCurso, edicionInt);
    if (curso) {
        int puntajeMaximo = obtenerPuntajeMaximoCurso(curso);
        if (nota > puntajeMaximo) {
            std::cout << "(135) ERROR> La nota \"" << notaStr << "\" es mayor a la nota máxima establecida para el curso \"" << nombreCurso << "\": " << puntajeMaximo << ".\n";
            return;
        }
    }
    
    // Convertir estado a enum
    TEstadoInscripcion estadoEnum = CURSANDO; // Inicialización por defecto
    std::string estadoFinal;
    if (estadoUpper == "-CU") {
        estadoEnum = CURSANDO;
        estadoFinal = "CURSANDO";
    } else if (estadoUpper == "-AP") {
        estadoEnum = APROBADA;
        estadoFinal = "APROBADO";
    } else if (estadoUpper == "-RE") {
        estadoEnum = REPROBADA;
        estadoFinal = "REPROBADO";
    } else if (estadoUpper == "-EX") {
        estadoEnum = EXAMEN;
        estadoFinal = "EXAMEN";
    }
    
    // Evaluar el curso con el estado específico
    if (evaluarCursoConEstado(sistema, documento, nombreCurso, nota, estadoEnum)) {
        cambiosPendientes = true;
        std::cout << "(10) OK> El estudiante con documento \"" << documento << "\" inscrito a \"" << nombreCurso << "\" en su edición \"" << edicion << "\" recibió una nota de \"" << notaStr << "\": " << estadoFinal << ".\n";
        std::cout << "AVISO: Use GUARDAR para persistir los cambios.\n";
    } else {
        std::cout << "(145) ERROR> No se pudo evaluar al estudiante en el curso.\n";
    }
}

void cmdEvaluarExamen(TSistema* sistema, const std::vector<std::string>& params) {
    if (params.size() < 8) {
        std::cout << "(102) ERROR> Cantidad de parámetros incorrecta para \"EVALUAR -Ex\": [DOCUMENTO] [CURSO] [EDICION] [FECHA] [NOTA] [ESTADO]. Tipee AYUDA para ver la lista.\n";
        return;
    }
    
    std::string documento = params[2];
    std::string nombreCurso = params[3];
    std::string edicion = params[4];
    std::string fechaStr = params[5];
    std::string notaStr = params[6];
    std::string estado = params[7];
    
    // Validar formato de documento
    if (!validarDocumentoFormato(documento)) {
        std::cout << "(106) ERROR> El documento \"" << documento << "\" no tiene un formato adecuado.\n";
        return;
    }
    
    // Validar formato de nombre del curso
    if (!validarIdentificador(nombreCurso)) {
        std::cout << "(113) ERROR> El nombre de curso \"" << nombreCurso << "\" no tiene un formato adecuado.\n";
        return;
    }
    
    // Validar formato de edición
    if (!validarEdicion(edicion)) {
        std::cout << "(114) ERROR> La edición \"" << edicion << "\" no tiene un formato adecuado. Debe ser un número entero.\n";
        return;
    }
    
    // Validar formato de fecha
    if (!validarFechaFormato(fechaStr)) {
        std::cout << "(109) ERROR> La fecha \"" << fechaStr << "\" no tiene un formato adecuado. Debe ser DD/MM/AAAA.\n";
        return;
    }
    
    // Validar formato de nota
    if (!validarNota(notaStr)) {
        std::cout << "(110) ERROR> El puntaje \"" << notaStr << "\" no tiene un formato adecuado. Debe ser un número entre 0 y 100.\n";
        return;
    }
    
    // Validar estado
    std::string estadoUpper = estado;
    std::transform(estadoUpper.begin(), estadoUpper.end(), estadoUpper.begin(), ::toupper);
    if (estadoUpper != "-AP" && estadoUpper != "-RE") {
        std::cout << "(103) ERROR> El parámetro \"" << estado << "\" no existe o no es indicado para el comando \"EVALUAR -Ex\". Tipee AYUDA para ver la lista.\n";
        return;
    }
    
    // Verificar si existe el estudiante
    if (!estudianteExiste(sistema, documento)) {
        std::cout << "(132) ERROR> No existe en el sistema un estudiante con el documento \"" << documento << "\".\n";
        return;
    }
    
    // Verificar si existe el curso con la edición indicada
    int edicionInt = std::stoi(edicion);
    if (!cursoExisteConEdicion(sistema, nombreCurso, edicionInt)) {
        std::cout << "(128) ERROR> No existe en el sistema un curso con el nombre \"" << nombreCurso << "\" y edición \"" << edicion << "\".\n";
        return;
    }
    
    // Verificar si existe un examen para el curso con la fecha dada
    TFecha fechaExamen = stringAFecha(fechaStr);
    if (!buscarExamenPorFecha(sistema->examenes, nombreCurso, fechaExamen)) {
        std::cout << "(139) ERROR> No existe en el sistema un examen para el curso \"" << nombreCurso << "\" en su edición \"" << edicion << "\" con fecha " << fechaStr << ".\n";
        return;
    }
    
    float nota = std::stof(notaStr);
    
    // Verificar si la nota es superior al puntaje máximo del curso
    TCursoPtr curso = buscarCursoPorNombreYEdicion(sistema->cursos, nombreCurso, edicionInt);
    if (curso) {
        int puntajeMaximo = obtenerPuntajeMaximoCurso(curso);
        if (nota > puntajeMaximo) {
            std::cout << "(135) ERROR> La nota \"" << notaStr << "\" es mayor a la nota máxima establecida para el curso \"" << nombreCurso << "\": " << puntajeMaximo << ".\n";
            return;
        }
    }
    
    // Verificar si el estudiante está inscrito al curso
    if (!estaInscrito(sistema->inscripciones, documento, nombreCurso)) {
        std::cout << "(134) ERROR> El estudiante con \"" << documento << "\" no está inscrito al curso \"" << nombreCurso << "\" en su edición \"" << edicion << "\".\n";
        return;
    }
    
    // Verificar si el estudiante está inscrito al examen
    if (!estaInscritoExamen(sistema->inscripcionesExamen, documento, nombreCurso)) {
        TEstudiantePtr estudiante = buscarEstudiante(sistema->estudiantes, documento);
        std::string nombre = obtenerNombreEstudiante(estudiante);
        std::string apellido = obtenerApellidoEstudiante(estudiante);
        std::cout << "(142) ERROR> El estudiante \"" << nombre << " " << apellido << "\" con documento \"" << documento << "\" no está inscrito al examen de \"" << nombreCurso << "\" en su edición \"" << edicion << "\".\n";
        return;
    }
    
    // Evaluar el examen con estado específico
    if (evaluarExamenConEstado(sistema, documento, nombreCurso, nota, estadoUpper == "-AP")) {
        TEstudiantePtr estudiante = buscarEstudiante(sistema->estudiantes, documento);
        std::string nombre = obtenerNombreEstudiante(estudiante);
        std::string apellido = obtenerApellidoEstudiante(estudiante);
        cambiosPendientes = true;
        std::cout << "(12) OK> El examen de \"" << nombreCurso << "\" edición \"" << edicion << "\" para \"" << nombre << " " << apellido << "\", documento \"" << documento << "\" fue evaluado con nota \"" << notaStr << "\".\n";
        std::cout << "AVISO: Use GUARDAR para persistir los cambios.\n";
    } else {
        std::cout << "(145) ERROR> No se pudo evaluar al estudiante en el examen.\n";
    }
}

void cmdEliminar(TSistema* sistema, const std::vector<std::string>& params) {
    if (params.size() < 2) {
        std::cout << "(102) ERROR> Cantidad de parámetros incorrecta para \"ELIMINAR\": -M|-A|-D|-C|-E|-Ex|-I [parametros]. Tipee AYUDA para ver la lista.\n";
        return;
    }
    
    std::string parametro = params[1];
    std::transform(parametro.begin(), parametro.end(), parametro.begin(), ::toupper);
    
    if (parametro == "-M") {
        cmdEliminarMateria(sistema, params);
    } else if (parametro == "-A") {
        cmdEliminarAsignatura(sistema, params);
    } else if (parametro == "-D") {
        cmdEliminarDocente(sistema, params);
    } else if (parametro == "-C") {
        cmdEliminarCurso(sistema, params);
    } else if (parametro == "-E") {
        cmdEliminarEstudiante(sistema, params);
    } else if (parametro == "-EX") {
        cmdEliminarExamen(sistema, params);
    } else if (parametro == "-I") {
        cmdEliminarInscripcion(sistema, params);
    } else {
        std::cout << "(103) ERROR> El parámetro \"" << params[1] << "\" no existe o no es indicado para el comando \"ELIMINAR\". Tipee AYUDA para ver la lista.\n";
    }
}

void cmdEliminarMateria(TSistema* sistema, const std::vector<std::string>& params) {
    if (params.size() < 3) {
        std::cout << "(102) ERROR> Cantidad de parámetros incorrecta para \"ELIMINAR -M\": [NOMBRE_MATERIA]. Tipee AYUDA para ver la lista.\n";
        return;
    }
    
    std::string nombre = params[2];
    
    if (!validarIdentificador(nombre)) {
        std::cout << "(103) ERROR> El formato del nombre no cumple lo establecido.\n";
        return;
    }
    
    if (!materiaExiste(sistema, nombre)) {
        std::cout << "(118) ERROR> No existe en el sistema una materia con el nombre \"" << nombre << "\".\n";
        return;
    }
    
    // Verificar si hay asignaturas vinculadas a esta materia
    if (sistema->asignaturas) {
        TNodoAsignaturaPtr actual = sistema->asignaturas->primero;
        while (actual) {
            if (obtenerMateriaAsignatura(actual->asignatura) == nombre) {
                std::cout << "(120) No se puede eliminar la materia \"" << nombre << "\" por tener asignaturas activas.\n";
                return;
            }
            actual = actual->siguiente;
        }
    }
    
    eliminarMateria(sistema->materias, nombre);
    cambiosPendientes = true;
    std::cout << "(3) OK> La materia \"" << nombre << "\" fue eliminada con éxito.\n";
    std::cout << "AVISO: Use GUARDAR para persistir los cambios.\n";
}

void cmdEliminarAsignatura(TSistema* sistema, const std::vector<std::string>& params) {
    if (params.size() < 3) {
        std::cout << "(102) ERROR> Cantidad de parámetros incorrecta para \"ELIMINAR -A\": [NOMBRE_ASIGNATURA]. Tipee AYUDA para ver la lista.\n";
        return;
    }
    
    std::string nombre = params[2];
    
    if (!validarIdentificador(nombre)) {
        std::cout << "(108) ERROR> El nombre de asignatura \"" << nombre << "\" no tiene un formato adecuado.\n";
        return;
    }
    
    if (!buscarAsignatura(sistema->asignaturas, nombre)) {
        std::cout << "(121) ERROR> La asignatura \"" << nombre << "\" no existe en el sistema.\n";
        return;
    }
    
    eliminarAsignatura(sistema->asignaturas, nombre);
    cambiosPendientes = true;
    std::cout << "(4) OK> La asignatura \"" << nombre << "\" fue eliminada con éxito.\n";
    std::cout << "AVISO: Use GUARDAR para persistir los cambios.\n";
}

void cmdEliminarDocente(TSistema* sistema, const std::vector<std::string>& params) {
    if (params.size() < 3) {
        std::cout << "(102) ERROR> Cantidad de parámetros incorrecta para \"ELIMINAR -D\": [DOCUMENTO]. Tipee AYUDA para ver la lista.\n";
        return;
    }
    
    std::string documento = params[2];
    
    if (!validarDocumentoFormato(documento)) {
        std::cout << "(106) ERROR> El documento \"" << documento << "\" no tiene un formato adecuado.\n";
        return;
    }
    
    if (documento == "NULLDOC") {
        std::cout << "(143) ERROR> El docente que intentas eliminar es un valor reservado por el sistema y no puede ser borrado.\n";
        return;
    }
    
    if (!docenteExiste(sistema, documento)) {
        std::cout << "(125) ERROR> No existe en el sistema un docente con el documento \"" << documento << "\".\n";
        return;
    }
    
    TDocentePtr docente = buscarDocente(sistema->docentes, documento);
    std::string nombre = obtenerNombreDocente(docente);
    std::string apellido = obtenerApellidoDocente(docente);
    
    // Quitar el docente de todos los cursos donde esté asignado
    if (sistema->cursos) {
        TNodoCursoPtr actual = sistema->cursos->primero;
        while (actual) {
            if (obtenerDocenteCurso(actual->curso) == documento) {
                asignarDocenteCurso(actual->curso, ""); // Asignar docente vacío (NULL)
            }
            actual = actual->siguiente;
        }
    }
    
    eliminarDocente(sistema->docentes, documento);
    cambiosPendientes = true;
    std::cout << "(14) OK> El docente con documento \"" << documento << "\" y nombre \"" << nombre << " " << apellido << "\" fue eliminado con éxito y quitado de todos los cursos que dictaba.\n";
    std::cout << "AVISO: Use GUARDAR para persistir los cambios.\n";
}

void cmdEliminarCurso(TSistema* sistema, const std::vector<std::string>& params) {
    if (params.size() < 4) {
        std::cout << "(102) ERROR> Cantidad de parámetros incorrecta para \"ELIMINAR -C\": [NOMBRE] [EDICION]. Tipee AYUDA para ver la lista.\n";
        return;
    }
    
    std::string nombre = params[2];
    std::string edicion = params[3];
    
    if (!validarIdentificador(nombre)) {
        std::cout << "(113) ERROR> El nombre de curso \"" << nombre << "\" no tiene un formato adecuado.\n";
        return;
    }
    
    if (!validarEdicion(edicion)) {
        std::cout << "(114) ERROR> La edición \"" << edicion << "\" no tiene un formato adecuado. Debe ser un número entero.\n";
        return;
    }
    
    int edicionInt = std::stoi(edicion);
    if (!buscarCursoPorNombreYEdicion(sistema->cursos, nombre, edicionInt)) {
        std::cout << "(128) ERROR> No existe en el sistema un curso con el nombre \"" << nombre << "\" y edición \"" << edicion << "\".\n";
        return;
    }
    
    // Eliminar todos los exámenes asociados al curso
    bool eliminandoExamenes = true;
    while (eliminandoExamenes) {
        eliminandoExamenes = eliminarExamen(sistema->examenes, nombre);
    }
    
    // Finalmente eliminar el curso
    eliminarCurso(sistema->cursos, nombre, edicionInt);
    
    cambiosPendientes = true;
    std::cout << "(15) OK> El curso \"" << nombre << "\" edición \"" << edicion << "\" fue eliminado, junto a todos los exámenes asociados, inscripciones y rendiciones.\n";
    std::cout << "AVISO: Use GUARDAR para persistir los cambios.\n";
}

void cmdEliminarEstudiante(TSistema* sistema, const std::vector<std::string>& params) {
    if (params.size() < 3) {
        std::cout << "(102) ERROR> Cantidad de parámetros incorrecta para \"ELIMINAR -E\": [DOCUMENTO]. Tipee AYUDA para ver la lista.\n";
        return;
    }
    
    std::string documento = params[2];
    
    if (!validarDocumentoFormato(documento)) {
        std::cout << "(106) ERROR> El documento \"" << documento << "\" no tiene un formato adecuado.\n";
        return;
    }
    
    if (!estudianteExiste(sistema, documento)) {
        std::cout << "(132) ERROR> No existe en el sistema un estudiante con el documento \"" << documento << "\".\n";
        return;
    }
    
    TEstudiantePtr estudiante = buscarEstudiante(sistema->estudiantes, documento);
    std::string nombre = obtenerNombreEstudiante(estudiante);
    std::string apellido = obtenerApellidoEstudiante(estudiante);
    
    // Eliminar todas las inscripciones a cursos del estudiante
    eliminarTodasInscripcionesEstudiante(sistema->inscripciones, documento);
    
    // Eliminar todas las inscripciones a exámenes del estudiante
    eliminarTodasInscripcionesExamenEstudiante(sistema->inscripcionesExamen, documento);
    
    // Finalmente eliminar el estudiante
    eliminarEstudiante(sistema->estudiantes, documento);
    
    cambiosPendientes = true;
    std::cout << "(16) OK> El estudiante \"" << nombre << " " << apellido << "\" con documento \"" << documento << "\" fue eliminado correctamente junto a todas sus inscripciones.\n";
    std::cout << "AVISO: Use GUARDAR para persistir los cambios.\n";
}

void cmdEliminarExamen(TSistema* sistema, const std::vector<std::string>& params) {
    if (params.size() < 5) {
        std::cout << "(102) ERROR> Cantidad de parámetros incorrecta para \"ELIMINAR -Ex\": [CURSO] [EDICION] [FECHA]. Tipee AYUDA para ver la lista.\n";
        return;
    }
    
    std::string nombreCurso = params[2];
    std::string edicion = params[3];
    std::string fechaStr = params[4];
    
    if (!validarIdentificador(nombreCurso)) {
        std::cout << "(113) ERROR> El nombre de curso \"" << nombreCurso << "\" no tiene un formato adecuado.\n";
        return;
    }
    
    if (!validarEdicion(edicion)) {
        std::cout << "(114) ERROR> La edición \"" << edicion << "\" no tiene un formato adecuado. Debe ser un número entero.\n";
        return;
    }
    
    int edicionInt = std::stoi(edicion);
    if (!cursoExisteConEdicion(sistema, nombreCurso, edicionInt)) {
        std::cout << "(128) ERROR> No existe en el sistema un curso con el nombre \"" << nombreCurso << "\" y edición \"" << edicion << "\".\n";
        return;
    }
    
    // Eliminar todas las inscripciones al examen del curso
    eliminarTodasInscripcionesExamenCurso(sistema->inscripcionesExamen, nombreCurso);
    
    // Eliminar el examen
    eliminarExamen(sistema->examenes, nombreCurso);
    
    cambiosPendientes = true;
    std::cout << "(17) OK> El examen de \"" << nombreCurso << "\" edicion \"" << edicion << "\" fue eliminado con éxito junto a todas sus rendiciones.\n";
    std::cout << "AVISO: Use GUARDAR para persistir los cambios.\n";
}

void cmdEliminarInscripcion(TSistema* sistema, const std::vector<std::string>& params) {
    if (params.size() < 3) {
        std::cout << "(102) ERROR> Cantidad de parámetros incorrecta para \"ELIMINAR -I\": [-E o -Ex] [DOCUMENTO] [CURSO] [EDICION]. Tipee AYUDA para ver la lista.\n";
        return;
    }
    
    std::string tipo = params[2];
    std::transform(tipo.begin(), tipo.end(), tipo.begin(), ::toupper);
    
    if (tipo == "-E") {
        // ELIMINAR -I -E [DOCUMENTO] [CURSO] [EDICION]
        if (params.size() < 6) {
            std::cout << "(102) ERROR> Cantidad de parámetros incorrecta para \"ELIMINAR -I -E\": [DOCUMENTO] [CURSO] [EDICION]. Tipee AYUDA para ver la lista.\n";
            return;
        }
        
        std::string documento = params[3];
        std::string nombreCurso = params[4];
        std::string edicion = params[5];
        
        if (!validarDocumentoFormato(documento)) {
            std::cout << "(106) ERROR> El documento \"" << documento << "\" no tiene un formato adecuado.\n";
            return;
        }
        
        if (!validarIdentificador(nombreCurso)) {
            std::cout << "(113) ERROR> El nombre de curso \"" << nombreCurso << "\" no tiene un formato adecuado.\n";
            return;
        }
        
        if (!validarEdicion(edicion)) {
            std::cout << "(114) ERROR> La edición \"" << edicion << "\" no tiene un formato adecuado. Debe ser un número entero.\n";
            return;
        }
        
        if (!estudianteExiste(sistema, documento)) {
            std::cout << "(132) ERROR> No existe en el sistema un estudiante con el documento \"" << documento << "\".\n";
            return;
        }
        
        int edicionInt = std::stoi(edicion);
        if (!cursoExisteConEdicion(sistema, nombreCurso, edicionInt)) {
            std::cout << "(128) ERROR> No existe en el sistema un curso con el nombre \"" << nombreCurso << "\" y edición \"" << edicion << "\".\n";
            return;
        }
        
        if (!estaInscrito(sistema->inscripciones, documento, nombreCurso)) {
            std::cout << "(134) ERROR> El estudiante con \"" << documento << "\" no está inscrito al curso \"" << nombreCurso << "\" en su edición \"" << edicion << "\".\n";
            return;
        }
        
        // Obtener datos del estudiante para el mensaje
        TEstudiantePtr estudiante = buscarEstudiante(sistema->estudiantes, documento);
        std::string nombre = obtenerNombreEstudiante(estudiante);
        std::string apellido = obtenerApellidoEstudiante(estudiante);
        
        // Eliminar inscripción al curso
        eliminarInscripcion(sistema->inscripciones, documento, nombreCurso);
        
        // Eliminar también inscripciones a exámenes del curso
        eliminarInscripcionExamen(sistema->inscripcionesExamen, documento, nombreCurso);
        
        cambiosPendientes = true;
        std::cout << "(18) OK> El estudiante \"" << nombre << " " << apellido << "\" con documento \"" << documento << "\" fue eliminado del curso \"" << nombreCurso << "\" en su edición \"" << edicion << "\".\n";
        std::cout << "AVISO: Use GUARDAR para persistir los cambios.\n";
        
    } else if (tipo == "-EX") {
        // ELIMINAR -I -Ex [DOCUMENTO] [CURSO] [EDICION]
        if (params.size() < 6) {
            std::cout << "(102) ERROR> Cantidad de parámetros incorrecta para \"ELIMINAR -I -Ex\": [DOCUMENTO] [CURSO] [EDICION]. Tipee AYUDA para ver la lista.\n";
            return;
        }
        
        std::string documento = params[3];
        std::string nombreCurso = params[4];
        std::string edicion = params[5];
        
        if (!validarDocumentoFormato(documento)) {
            std::cout << "(106) ERROR> El documento \"" << documento << "\" no tiene un formato adecuado.\n";
            return;
        }
        
        if (!validarIdentificador(nombreCurso)) {
            std::cout << "(113) ERROR> El nombre de curso \"" << nombreCurso << "\" no tiene un formato adecuado.\n";
            return;
        }
        
        if (!validarEdicion(edicion)) {
            std::cout << "(114) ERROR> La edición \"" << edicion << "\" no tiene un formato adecuado. Debe ser un número entero.\n";
            return;
        }
        
        if (!estudianteExiste(sistema, documento)) {
            std::cout << "(132) ERROR> No existe en el sistema un estudiante con el documento \"" << documento << "\".\n";
            return;
        }
        
        int edicionInt = std::stoi(edicion);
        if (!cursoExisteConEdicion(sistema, nombreCurso, edicionInt)) {
            std::cout << "(128) ERROR> No existe en el sistema un curso con el nombre \"" << nombreCurso << "\" y edición \"" << edicion << "\".\n";
            return;
        }
        
        if (!estaInscritoExamen(sistema->inscripcionesExamen, documento, nombreCurso)) {
            TEstudiantePtr estudiante = buscarEstudiante(sistema->estudiantes, documento);
            std::string nombre = obtenerNombreEstudiante(estudiante);
            std::string apellido = obtenerApellidoEstudiante(estudiante);
            std::cout << "(142) ERROR> El estudiante \"" << nombre << " " << apellido << "\" con documento \"" << documento << "\" no está inscrito al examen de \"" << nombreCurso << "\" en su edición \"" << edicion << "\".\n";
            return;
        }
        
        // Obtener datos del estudiante para el mensaje
        TEstudiantePtr estudiante = buscarEstudiante(sistema->estudiantes, documento);
        std::string nombre = obtenerNombreEstudiante(estudiante);
        std::string apellido = obtenerApellidoEstudiante(estudiante);
        
        // Eliminar solo inscripción al examen
        eliminarInscripcionExamen(sistema->inscripcionesExamen, documento, nombreCurso);
        
        cambiosPendientes = true;
        std::cout << "(19) OK> La inscripción de \"" << nombre << " " << apellido << "\", documento \"" << documento << "\" al examen de \"" << nombreCurso << "\" edición \"" << edicion << "\" fue eliminada con éxito.\n";
        std::cout << "AVISO: Use GUARDAR para persistir los cambios.\n";
        
    } else {
        std::cout << "(103) ERROR> El parámetro \"" << params[2] << "\" no existe o no es indicado para el comando \"ELIMINAR -I\". Tipee AYUDA para ver la lista.\n";
    }
}

















void cmdExportar(TSistema* sistema, const std::vector<std::string>& params) {
    if (params.size() < 2) {
        std::cout << "(102) ERROR> Cantidad de parámetros incorrecta para \"EXPORTAR\": [NOMBRE_ARCHIVO]. Tipee AYUDA para ver la lista.\n";
        return;
    }
    
    std::string nombreArchivo = params[1];
    
    // Validar formato del nombre de archivo (mismo que identificador)
    if (!validarIdentificador(nombreArchivo)) {
        std::cout << "(115) ERROR> El nombre de archivo \"" << nombreArchivo << "\" no es adecuado para exportar.\n";
        return;
    }
    
    // Verificar que hay contenido para exportar
    if (ultimaSalidaMostrar.empty()) {
        std::cout << "(145) ERROR> No se ha podido realizar la exportación del archivo \"" << nombreArchivo << "\". No hay consulta previa para exportar.\n";
        return;
    }
    
    try {
        // Crear ruta completa del archivo
        std::string rutaArchivo = "exportaciones/" + nombreArchivo + ".txt";
        
        // Crear y escribir archivo
        std::ofstream archivo(rutaArchivo);
        if (!archivo.is_open()) {
            std::cout << "(145) ERROR> No se ha podido realizar la exportación del archivo \"" << nombreArchivo << "\". Verifica que no exista otro archivo con el mismo nombre o permisos del sistema.\n";
            return;
        }
        
        archivo << ultimaSalidaMostrar;
        archivo.close();
        
        std::cout << "(26) OK> El archivo \"" << nombreArchivo << "\" fue creado correctamente.\n";
        
    } catch (const std::exception&) {
        std::cout << "(145) ERROR> No se ha podido realizar la exportación del archivo \"" << nombreArchivo << "\". Verifica que no exista otro archivo con el mismo nombre o permisos del sistema.\n";
    }
}

void cmdListar(TSistema* sistema, const std::vector<std::string>& params) {
    if (params.size() < 2) {
        std::cout << "(102) ERROR> Cantidad de parámetros incorrecta para \"LISTAR\": <tipo>. Tipee AYUDA para ver la lista.\n";
        return;
    }
    
    std::string tipo = params[1];
    std::string tipoOriginal = tipo;
    std::transform(tipo.begin(), tipo.end(), tipo.begin(), ::toupper);
    
    if (tipo == "MATERIAS") {
        mostrarMaterias(sistema->materias);
    } else if (tipo == "ASIGNATURAS") {
        mostrarAsignaturas(sistema->asignaturas);
    } else if (tipo == "DOCENTES") {
        mostrarDocentes(sistema->docentes);
    } else if (tipo == "CURSOS") {
        mostrarCursos(sistema->cursos);
    } else if (tipo == "ESTUDIANTES") {
        mostrarEstudiantes(sistema->estudiantes);
    } else if (tipo == "EXAMENES") {
        mostrarExamenes(sistema->examenes);
    } else {
        std::cout << "(103) ERROR> El parámetro \"" << tipoOriginal << "\" no existe o no es indicado para el comando \"LISTAR\". Tipee AYUDA para ver la lista.\n";
    }
}

void cmdGuardar(TSistema* sistema, const std::vector<std::string>& params) {
    if (params.size() > 1) {
        std::cout << "(102) ERROR> Cantidad de parámetros incorrecta para \"GUARDAR\". Tipee AYUDA para ver la lista.\n";
        return;
    }
    
    try {
        guardarDatos(sistema);
        cambiosPendientes = false;
        std::cout << "(27) OK> Se han guardado todos los cambios exitosamente.\n";
    } catch (const std::exception&) {
        std::cout << "(146) ERROR INESPERADO> Algo ha fallado al tratar de guardar los cambios.\n";
    }
}

void cmdCargar(TSistema* sistema) {
    cargarDatos(sistema);
    std::cout << "Datos cargados exitosamente.\n";
}

void cmdSalir(TSistema* sistema, const std::vector<std::string>& params) {
    if (cambiosPendientes) {
        std::string respuesta;
        std::cout << "Hay cambios pendientes de guardar. ¿Desea guardar antes de salir? (s/n): ";
        std::getline(std::cin, respuesta);
        
        // Convertir a minúsculas para comparación
        std::transform(respuesta.begin(), respuesta.end(), respuesta.begin(), ::tolower);
        
        if (respuesta == "s" || respuesta == "si" || respuesta == "y" || respuesta == "yes") {
            std::vector<std::string> guardarParams = {"GUARDAR"};
            cmdGuardar(sistema, guardarParams);
        }
    }
    
    finalizarSistema(sistema);
    exit(0);
}

void mostrarEncabezado() {
    time_t t = time(0);
    tm* now;
#ifdef _WIN32
    tm timeinfo;
    localtime_s(&timeinfo, &t);
    now = &timeinfo;
#else
    now = localtime(&t);
#endif
    
    std::cout << "Gestion de cursos V1.0.0 - KA EduSoft (C) 2024\n";
    std::cout << std::setfill('0') << std::setw(2) << now->tm_mday << "/"
              << std::setw(2) << (now->tm_mon + 1) << "/"
              << (now->tm_year + 1900) << "\n";
}

void mostrarExamenesTabla(TSistema* sistema) {
    mostrarExamenes(sistema->examenes);
}

void mostrarExamenesTablaEspecifico(TSistema* sistema, const std::string& nombreCurso, int edicion) {
    mostrarExamenesPorCurso(sistema->examenes, nombreCurso);
}

void mostrarInscripcionesCursosTabla(TSistema* sistema) {
    mostrarInscripcionesCursos(sistema->inscripciones);
}

void mostrarInscripcionesCursosEstudianteTabla(TSistema* sistema, const std::string& documento) {
    std::ostringstream salida;
    
    if (!sistema || !sistema->inscripciones) {
        salida << "No hay inscripciones registradas.\n";
        std::cout << salida.str();
        capturarSalida(salida.str());
        return;
    }
    
    // Mostrar encabezado
    salida << " CURSO |EDIC|NOTA| ESTADO | NOMBRE | APELLIDO |DOCUMENTO\n";
    salida << "------------------------------------------------------------------------------\n";
    
    // Buscar inscripciones del estudiante
    TNodoInscripcionPtr actual = sistema->inscripciones->primero;
    bool encontrado = false;
    
    while (actual) {
        std::string docInsc = obtenerEstudianteInscripcionCompleta(actual->inscripcion);
        
        if (docInsc == documento) {
            std::string nombreCurso = obtenerCursoInscripcionCompleta(actual->inscripcion);
            float nota = obtenerNotaInscripcion(actual->inscripcion);
            TEstadoInscripcion estado = obtenerEstadoInscripcion(actual->inscripcion);
            
            // Buscar datos del estudiante
            TEstudiantePtr estudiante = buscarEstudiante(sistema->estudiantes, documento);
            if (estudiante) {
                std::string nombre = obtenerNombreEstudiante(estudiante);
                std::string apellido = obtenerApellidoEstudiante(estudiante);
                
                // Buscar edición del curso
                int edicion = 0;
                TNodoCursoPtr actualCurso = sistema->cursos->primero;
                while (actualCurso) {
                    if (obtenerNombreCurso(actualCurso->curso) == nombreCurso) {
                        edicion = obtenerEdicionCurso(actualCurso->curso);
                        break;
                    }
                    actualCurso = actualCurso->siguiente;
                }
                
                salida << " " << std::setw(12) << nombreCurso << "| " 
                       << std::setw(3) << edicion << "| " 
                       << std::setw(3) << (int)nota << "| " 
                       << std::setw(8) << estadoInscripcionAString(estado) << "| " 
                       << std::setw(6) << nombre << "| " 
                       << std::setw(8) << apellido << "| " 
                       << documento << "\n";
                encontrado = true;
            }
        }
        
        actual = actual->siguiente;
    }
    
    if (!encontrado) {
        salida << "No hay inscripciones para el estudiante con documento \"" << documento << "\".\n";
    }
    
    std::cout << salida.str();
    capturarSalida(salida.str());
}

void mostrarInscripcionesCursoEspecificoTabla(TSistema* sistema, const std::string& nombreCurso, int edicion) {
    std::ostringstream salida;
    
    if (!sistema || !sistema->inscripciones) {
        salida << "No hay inscripciones registradas.\n";
        std::cout << salida.str();
        capturarSalida(salida.str());
        return;
    }
    
    // Mostrar encabezado
    salida << " CURSO |EDIC|NOTA| ESTADO | NOMBRE | APELLIDO |DOCUMENTO\n";
    salida << "------------------------------------------------------------------------------\n";
    
    // Buscar inscripciones del curso específico
    TNodoInscripcionPtr actual = sistema->inscripciones->primero;
    bool encontrado = false;
    
    while (actual) {
        std::string cursoInsc = obtenerCursoInscripcionCompleta(actual->inscripcion);
        
        if (cursoInsc == nombreCurso) {
            // Verificar que la edición coincida
            TCursoPtr curso = buscarCursoPorNombreYEdicion(sistema->cursos, nombreCurso, edicion);
            if (curso) {
                std::string documento = obtenerEstudianteInscripcionCompleta(actual->inscripcion);
                float nota = obtenerNotaInscripcion(actual->inscripcion);
                TEstadoInscripcion estado = obtenerEstadoInscripcion(actual->inscripcion);
                
                // Buscar datos del estudiante
                TEstudiantePtr estudiante = buscarEstudiante(sistema->estudiantes, documento);
                if (estudiante) {
                    std::string nombre = obtenerNombreEstudiante(estudiante);
                    std::string apellido = obtenerApellidoEstudiante(estudiante);
                    
                    salida << " " << std::setw(12) << nombreCurso << "| " 
                           << std::setw(3) << edicion << "| " 
                           << std::setw(3) << (int)nota << "| " 
                           << std::setw(8) << estadoInscripcionAString(estado) << "| " 
                           << std::setw(6) << nombre << "| " 
                           << std::setw(8) << apellido << "| " 
                           << documento << "\n";
                    encontrado = true;
                }
            }
        }
        
        actual = actual->siguiente;
    }
    
    if (!encontrado) {
        salida << "No hay inscripciones para el curso \"" << nombreCurso << "\" edición \"" << edicion << "\".\n";
    }
    
    std::cout << salida.str();
    capturarSalida(salida.str());
}

void mostrarInscripcionesExamenesTabla(TSistema* sistema) {
    if (!sistema || !sistema->inscripcionesExamen) {
        std::cout << "No hay inscripciones a exámenes registradas.\n";
        return;
    }
    
    // Mostrar encabezado
    std::cout << "FECHA | CURSO |EDIC|DOCUMENTO | NOMBRE | APELLIDO |NOTA\n";
    std::cout << "-------------------------------------------------------------------------------\n";
    
    // Mostrar inscripciones a exámenes
    TNodoInscripcionExamenPtr actual = sistema->inscripcionesExamen->primero;
    while (actual) {
        std::string documento = obtenerEstudianteInscripcionExamen(actual->inscripcion);
        std::string nombreCurso = obtenerCursoInscripcionExamen(actual->inscripcion);
        float nota = obtenerNotaInscripcionExamen(actual->inscripcion);
        
        // Buscar datos del estudiante
        TEstudiantePtr estudiante = buscarEstudiante(sistema->estudiantes, documento);
        if (estudiante) {
            std::string nombre = obtenerNombreEstudiante(estudiante);
            std::string apellido = obtenerApellidoEstudiante(estudiante);
            
            // Buscar fecha del examen y edición del curso
            TFecha fechaExamen = {0, 0, 0};
            int edicion = 0;
            
            TNodoExamenPtr actualExamen = sistema->examenes->primero;
            while (actualExamen) {
                if (obtenerCursoExamen(actualExamen->examen) == nombreCurso) {
                    fechaExamen = obtenerFechaExamen(actualExamen->examen);
                    break;
                }
                actualExamen = actualExamen->siguiente;
            }
            
            TNodoCursoPtr actualCurso = sistema->cursos->primero;
            while (actualCurso) {
                if (obtenerNombreCurso(actualCurso->curso) == nombreCurso) {
                    edicion = obtenerEdicionCurso(actualCurso->curso);
                    break;
                }
                actualCurso = actualCurso->siguiente;
            }
            
            std::cout << fechaAString(fechaExamen) << "| " 
                      << std::setw(12) << nombreCurso << "| " 
                      << std::setw(3) << edicion << "|" 
                      << std::setw(9) << documento << "| " 
                      << std::setw(6) << nombre << "| " 
                      << std::setw(8) << apellido << "|" 
                      << std::setw(4) << (int)nota << "\n";
        }
        
        actual = actual->siguiente;
    }
}

void mostrarInscripcionesExamenesEstudianteTabla(TSistema* sistema, const std::string& documento) {
    if (!sistema || !sistema->inscripcionesExamen) {
        std::cout << "No hay inscripciones a exámenes registradas.\n";
        return;
    }
    
    // Mostrar encabezado
    std::cout << "FECHA | CURSO |EDIC|DOCUMENTO | NOMBRE | APELLIDO |NOTA\n";
    std::cout << "-------------------------------------------------------------------------------\n";
    
    // Buscar inscripciones del estudiante
    TNodoInscripcionExamenPtr actual = sistema->inscripcionesExamen->primero;
    bool encontrado = false;
    
    while (actual) {
        std::string docInsc = obtenerEstudianteInscripcionExamen(actual->inscripcion);
        
        if (docInsc == documento) {
            std::string nombreCurso = obtenerCursoInscripcionExamen(actual->inscripcion);
            float nota = obtenerNotaInscripcionExamen(actual->inscripcion);
            
            // Buscar datos del estudiante
            TEstudiantePtr estudiante = buscarEstudiante(sistema->estudiantes, documento);
            if (estudiante) {
                std::string nombre = obtenerNombreEstudiante(estudiante);
                std::string apellido = obtenerApellidoEstudiante(estudiante);
                
                // Buscar fecha del examen y edición del curso
                TFecha fechaExamen = {0, 0, 0};
                int edicion = 0;
                
                TNodoExamenPtr actualExamen = sistema->examenes->primero;
                while (actualExamen) {
                    if (obtenerCursoExamen(actualExamen->examen) == nombreCurso) {
                        fechaExamen = obtenerFechaExamen(actualExamen->examen);
                        break;
                    }
                    actualExamen = actualExamen->siguiente;
                }
                
                TNodoCursoPtr actualCurso = sistema->cursos->primero;
                while (actualCurso) {
                    if (obtenerNombreCurso(actualCurso->curso) == nombreCurso) {
                        edicion = obtenerEdicionCurso(actualCurso->curso);
                        break;
                    }
                    actualCurso = actualCurso->siguiente;
                }
                
                std::cout << fechaAString(fechaExamen) << "| " 
                          << std::setw(12) << nombreCurso << "| " 
                          << std::setw(3) << edicion << "|" 
                          << std::setw(9) << documento << "| " 
                          << std::setw(6) << nombre << "| " 
                          << std::setw(8) << apellido << "|" 
                          << std::setw(4) << (int)nota << "\n";
                encontrado = true;
            }
        }
        
        actual = actual->siguiente;
    }
    
    if (!encontrado) {
        std::cout << "No hay inscripciones a exámenes para el estudiante con documento \"" << documento << "\".\n";
    }
}

void mostrarInscripcionesExamenesCursoTabla(TSistema* sistema, const std::string& nombreCurso, int edicion) {
    if (!sistema || !sistema->inscripcionesExamen) {
        std::cout << "No hay inscripciones a exámenes registradas.\n";
        return;
    }
    
    // Mostrar encabezado
    std::cout << "FECHA | CURSO |EDIC|DOCUMENTO | NOMBRE | APELLIDO |NOTA\n";
    std::cout << "-------------------------------------------------------------------------------\n";
    
    // Buscar inscripciones del curso específico
    TNodoInscripcionExamenPtr actual = sistema->inscripcionesExamen->primero;
    bool encontrado = false;
    
    while (actual) {
        std::string cursoInsc = obtenerCursoInscripcionExamen(actual->inscripcion);
        
        if (cursoInsc == nombreCurso) {
            // Verificar que la edición coincida
            TCursoPtr curso = buscarCursoPorNombreYEdicion(sistema->cursos, nombreCurso, edicion);
            if (curso) {
                std::string documento = obtenerEstudianteInscripcionExamen(actual->inscripcion);
                float nota = obtenerNotaInscripcionExamen(actual->inscripcion);
                
                // Buscar datos del estudiante
                TEstudiantePtr estudiante = buscarEstudiante(sistema->estudiantes, documento);
                if (estudiante) {
                    std::string nombre = obtenerNombreEstudiante(estudiante);
                    std::string apellido = obtenerApellidoEstudiante(estudiante);
                    
                    // Buscar fecha del examen
                    TFecha fechaExamen = {0, 0, 0};
                    TNodoExamenPtr actualExamen = sistema->examenes->primero;
                    while (actualExamen) {
                        if (obtenerCursoExamen(actualExamen->examen) == nombreCurso) {
                            fechaExamen = obtenerFechaExamen(actualExamen->examen);
                            break;
                        }
                        actualExamen = actualExamen->siguiente;
                    }
                    
                    std::cout << fechaAString(fechaExamen) << "| " 
                              << std::setw(12) << nombreCurso << "| " 
                              << std::setw(3) << edicion << "|" 
                              << std::setw(9) << documento << "| " 
                              << std::setw(6) << nombre << "| " 
                              << std::setw(8) << apellido << "|" 
                              << std::setw(4) << (int)nota << "\n";
                    encontrado = true;
                }
            }
        }
        
        actual = actual->siguiente;
    }
    
    if (!encontrado) {
        std::cout << "No hay inscripciones a exámenes para el curso \"" << nombreCurso << "\" edición \"" << edicion << "\".\n";
    }
}

void sistemaComandos(TSistema* sistema) {
    mostrarEncabezado();
    
    std::string linea;
    while (true) {
        std::cout << ">> ";
        std::getline(std::cin, linea);
        
        if (linea.empty()) continue;
        
        std::vector<std::string> tokens = parsearComando(linea);
        ejecutarComando(sistema, tokens);
        std::cout << "\n";
    }
}


void mostrarDocentesTabla(TSistema* sistema) {
    if (!sistema || !sistema->docentes) {
        std::cout << "No hay docentes registrados.\n";
        return;
    }
    
    // Mostrar encabezado
    std::cout << "DOCUMENTO | NOMBRE | APELLIDO | F. NACIM |EDAD|GRADO|F. INGRESO\n";
    std::cout << "----------------------------------------------------------------------------\n";
    
    // Mostrar docentes
    TNodoDocentePtr actual = sistema->docentes->primero;
    while (actual) {
        TDocentePtr docente = actual->docente;
        std::string documento = obtenerDocumentoDocente(docente);
        std::string nombre = obtenerNombreDocente(docente);
        std::string apellido = obtenerApellidoDocente(docente);
        TFecha fechaNac = obtenerFechaNacimientoDocente(docente);
        TFecha fechaIng = obtenerFechaIngresoDocente(docente);
        int edad = obtenerEdadDocente(docente);
        std::string grado = obtenerGradoDocente(docente);
        
        // Manejar caso especial de NULLDOC
        if (documento.empty()) {
            documento = "NULLDOC";
            nombre = "NULL";
            apellido = "NULL";
        }
        
        std::cout << std::setw(9) << documento << "| " 
                  << std::setw(8) << nombre << "| " 
                  << std::setw(9) << apellido << "|" 
                  << fechaAString(fechaNac) << "|" 
                  << std::setw(3) << edad << "|" 
                  << std::setw(5) << grado << "|" 
                  << fechaAString(fechaIng) << "\n";
        
        actual = actual->siguiente;
    }
}

void mostrarDocenteCursos(TSistema* sistema, const std::string& documento) {
    if (!sistema || !sistema->docentes || !sistema->cursos || !sistema->asignaturas) {
        std::cout << "No hay datos suficientes para mostrar.\n";
        return;
    }
    
    TDocentePtr docente = buscarDocente(sistema->docentes, documento);
    if (!docente) return;
    
    std::string nombre = obtenerNombreDocente(docente);
    std::string apellido = obtenerApellidoDocente(docente);
    
    // Mostrar encabezado
    std::cout << "DOCUMENTO | NOMBRE | APELLIDO | ASIGNATURA | CURSO\n";
    std::cout << "--------------------------------------------------------------------------\n";
    
    // Buscar cursos del docente
    TNodoCursoPtr actualCurso = sistema->cursos->primero;
    bool encontrado = false;
    
    while (actualCurso) {
        TCursoPtr curso = actualCurso->curso;
        std::string docenteCurso = obtenerDocenteCurso(curso);
        
        if (docenteCurso == documento) {
            std::string nombreCurso = obtenerNombreCurso(curso);
            std::string asignaturaCurso = obtenerAsignaturaCurso(curso);
            
            std::cout << std::setw(9) << documento << "| " 
                      << std::setw(8) << nombre << "| " 
                      << std::setw(9) << apellido << "| " 
                      << std::setw(11) << asignaturaCurso << "| " 
                      << nombreCurso << "\n";
            encontrado = true;
        }
        
        actualCurso = actualCurso->siguiente;
    }
    
    if (!encontrado) {
        std::cout << std::setw(9) << documento << "| " 
                  << std::setw(8) << nombre << "| " 
                  << std::setw(9) << apellido << "| Sin cursos asignados\n";
    }
}

void mostrarEstudiantesTabla(TSistema* sistema) {
    if (!sistema || !sistema->estudiantes) {
        std::cout << "No hay estudiantes registrados.\n";
        return;
    }
    
    // Mostrar encabezado
    std::cout << "DOCUMENTO | NOMBRE | APELLIDO | F. NACIM |EDAD|F. INGRESO\n";
    std::cout << "---------------------------------------------------------------------\n";
    
    // Mostrar estudiantes
    TNodoEstudiantePtr actual = sistema->estudiantes->primero;
    while (actual) {
        TEstudiantePtr estudiante = actual->estudiante;
        std::string documento = obtenerDocumentoEstudiante(estudiante);
        std::string nombre = obtenerNombreEstudiante(estudiante);
        std::string apellido = obtenerApellidoEstudiante(estudiante);
        TFecha fechaNac = obtenerFechaNacimientoEstudiante(estudiante);
        TFecha fechaIng = obtenerFechaIngresoEstudiante(estudiante);
        int edad = obtenerEdadEstudiante(estudiante);
        
        std::cout << std::setw(9) << documento << "| " 
                  << std::setw(8) << nombre << "| " 
                  << std::setw(9) << apellido << "|" 
                  << fechaAString(fechaNac) << "|" 
                  << std::setw(3) << edad << "|" 
                  << fechaAString(fechaIng) << "\n";
        
        actual = actual->siguiente;
    }
}

void mostrarEstudiantesCursos(TSistema* sistema) {
    if (!sistema || !sistema->estudiantes || !sistema->inscripciones || !sistema->cursos || !sistema->asignaturas) {
        std::cout << "No hay datos suficientes para mostrar.\n";
        return;
    }
    
    // Mostrar encabezado
    std::cout << "DOCUMENTO | NOMBRE | APELLIDO | CURSO | ASIGNATURA\n";
    std::cout << "--------------------------------------------------------------------------\n";
    
    // Recorrer inscripciones
    TNodoInscripcionPtr actualInsc = sistema->inscripciones->primero;
    while (actualInsc) {
        TInscripcionPtr inscripcion = actualInsc->inscripcion;
        std::string documento = obtenerEstudianteInscripcionCompleta(inscripcion);
        std::string nombreCurso = obtenerCursoInscripcionCompleta(inscripcion);
        
        // Buscar estudiante
        TEstudiantePtr estudiante = buscarEstudiante(sistema->estudiantes, documento);
        if (estudiante) {
            std::string nombre = obtenerNombreEstudiante(estudiante);
            std::string apellido = obtenerApellidoEstudiante(estudiante);
            
            // Buscar asignatura del curso
            std::string asignatura = "";
            TNodoCursoPtr actualCurso = sistema->cursos->primero;
            while (actualCurso) {
                if (obtenerNombreCurso(actualCurso->curso) == nombreCurso) {
                    asignatura = obtenerAsignaturaCurso(actualCurso->curso);
                    break;
                }
                actualCurso = actualCurso->siguiente;
            }
            
            std::cout << std::setw(9) << documento << "| " 
                      << std::setw(8) << nombre << "| " 
                      << std::setw(9) << apellido << "| " 
                      << std::setw(12) << nombreCurso << "|" 
                      << asignatura << "\n";
        }
        
        actualInsc = actualInsc->siguiente;
    }
}

void mostrarEstudianteEspecifico(TSistema* sistema, const std::string& documento) {
    if (!sistema || !sistema->estudiantes || !sistema->inscripciones || !sistema->cursos) {
        std::cout << "No hay datos suficientes para mostrar.\n";
        return;
    }
    
    TEstudiantePtr estudiante = buscarEstudiante(sistema->estudiantes, documento);
    if (!estudiante) return;
    
    std::string nombre = obtenerNombreEstudiante(estudiante);
    std::string apellido = obtenerApellidoEstudiante(estudiante);
    
    // Mostrar encabezado
    std::cout << "DOCUMENTO | NOMBRE | APELLIDO | CURSO | ASIGNATURA\n";
    std::cout << "--------------------------------------------------------------------------\n";
    
    // Buscar inscripciones del estudiante
    TNodoInscripcionPtr actualInsc = sistema->inscripciones->primero;
    bool encontrado = false;
    
    while (actualInsc) {
        TInscripcionPtr inscripcion = actualInsc->inscripcion;
        std::string docInsc = obtenerEstudianteInscripcionCompleta(inscripcion);
        
        if (docInsc == documento) {
            std::string nombreCurso = obtenerCursoInscripcionCompleta(inscripcion);
            
            // Buscar asignatura del curso
            std::string asignatura = "";
            TNodoCursoPtr actualCurso = sistema->cursos->primero;
            while (actualCurso) {
                if (obtenerNombreCurso(actualCurso->curso) == nombreCurso) {
                    asignatura = obtenerAsignaturaCurso(actualCurso->curso);
                    break;
                }
                actualCurso = actualCurso->siguiente;
            }
            
            std::cout << std::setw(9) << documento << "| " 
                      << std::setw(8) << nombre << "| " 
                      << std::setw(9) << apellido << "| " 
                      << std::setw(12) << nombreCurso << "|" 
                      << asignatura << "\n";
            encontrado = true;
        }
        
        actualInsc = actualInsc->siguiente;
    }
    
    if (!encontrado) {
        std::cout << std::setw(9) << documento << "| " 
                  << std::setw(8) << nombre << "| " 
                  << std::setw(9) << apellido << "| Sin cursos\n";
    }
}

void mostrarCursosTabla(TSistema* sistema) {
    if (!sistema || !sistema->cursos || !sistema->asignaturas) {
        std::cout << "No hay cursos registrados.\n";
        return;
    }
    
    // Crear mapa para obtener IDs de cursos
    std::map<std::string, int> cursoIds;
    TNodoCursoPtr actualCurso = sistema->cursos->primero;
    int idCurso = 0;
    while (actualCurso) {
        std::string clave = obtenerNombreCurso(actualCurso->curso) + "_" + std::to_string(obtenerEdicionCurso(actualCurso->curso));
        cursoIds[clave] = idCurso++;
        actualCurso = actualCurso->siguiente;
    }
    
    // Mostrar encabezado
    std::cout << " MATERIA | ASIGNATURA |ID. CURSO | CURSO | ESTADO\n";
    std::cout << "--------------------------------------------------------------------\n";
    
    // Mostrar cursos
    actualCurso = sistema->cursos->primero;
    while (actualCurso) {
        TCursoPtr curso = actualCurso->curso;
        std::string nombreCurso = obtenerNombreCurso(curso);
        std::string asignatura = obtenerAsignaturaCurso(curso);
        int edicion = obtenerEdicionCurso(curso);
        TEstadoCurso estado = obtenerEstadoCurso(curso);
        
        // Obtener materia de la asignatura
        std::string materia = "";
        TNodoAsignaturaPtr actualAsig = sistema->asignaturas->primero;
        while (actualAsig) {
            if (obtenerNombreAsignatura(actualAsig->asignatura) == asignatura) {
                materia = obtenerMateriaAsignatura(actualAsig->asignatura);
                break;
            }
            actualAsig = actualAsig->siguiente;
        }
        
        std::string clave = nombreCurso + "_" + std::to_string(edicion);
        int idCur = cursoIds[clave];
        std::string estadoStr = estadoAString(estado);
        
        std::cout << " " << std::setw(10) << materia << "| " 
                  << std::setw(11) << asignatura << "|" 
                  << std::setw(8) << idCur << " | " 
                  << std::setw(5) << nombreCurso << " | " 
                  << estadoStr << "\n";
        
        actualCurso = actualCurso->siguiente;
    }
}

void mostrarCursoEspecifico(TSistema* sistema, const std::string& nombreCurso, int edicion) {
    if (!sistema || !sistema->cursos) {
        std::cout << "No hay cursos registrados.\n";
        return;
    }
    
    TCursoPtr curso = buscarCursoPorNombreYEdicion(sistema->cursos, nombreCurso, edicion);
    if (!curso) return;
    
    std::string docente = obtenerDocenteCurso(curso);
    int puntaje = obtenerPuntajeMaximoCurso(curso);
    int anio = obtenerAnioCurso(curso);
    std::string asignatura = obtenerAsignaturaCurso(curso);
    TEstadoCurso estado = obtenerEstadoCurso(curso);
    
    // Manejar docente vacío
    if (docente.empty()) {
        docente = "NULLDOC";
    }
    
    // Mostrar encabezado
    std::cout << " NOMBRE CURSO | DOCENTE |PUNTAJE|EDICION|AÑO | ASIGNATURA | ESTADO\n";
    std::cout << "--------------------------------------------------------------------------\n";
    
    std::cout << " " << std::setw(12) << nombreCurso << "| " 
              << std::setw(8) << docente << "| " 
              << std::setw(6) << puntaje << "| " 
              << std::setw(6) << edicion << "|" 
              << std::setw(4) << anio << "| " 
              << std::setw(11) << asignatura << "| " 
              << estadoAString(estado) << "\n";
}

void mostrarAsignaturasTabla(TSistema* sistema) {
    if (!sistema || !sistema->asignaturas || !sistema->materias) {
        std::cout << "No hay asignaturas registradas.\n";
        return;
    }
    
    // Crear mapas para obtener IDs
    std::map<std::string, int> materiaIds;
    std::map<std::string, int> asignaturaIds;
    
    // Asignar IDs a materias
    TNodoMateriaPtr actualMateria = sistema->materias->primero;
    int idMateria = 1;
    while (actualMateria) {
        materiaIds[obtenerNombreMateria(actualMateria->materia)] = idMateria++;
        actualMateria = actualMateria->siguiente;
    }
    
    // Asignar IDs a asignaturas
    TNodoAsignaturaPtr actualAsignatura = sistema->asignaturas->primero;
    int idAsignatura = 8;
    while (actualAsignatura) {
        asignaturaIds[obtenerNombreAsignatura(actualAsignatura->asignatura)] = idAsignatura++;
        actualAsignatura = actualAsignatura->siguiente;
    }
    
    // Mostrar encabezado
    std::cout << "ID MATERIA| MATERIA | ID ASIGN.| ASIGNATURA\n";
    std::cout << "-----------------------------------------------------\n";
    
    // Mostrar asignaturas
    actualAsignatura = sistema->asignaturas->primero;
    while (actualAsignatura) {
        std::string nombreAsignatura = obtenerNombreAsignatura(actualAsignatura->asignatura);
        std::string nombreMateria = obtenerMateriaAsignatura(actualAsignatura->asignatura);
        
        int idMat = materiaIds[nombreMateria];
        int idAsig = asignaturaIds[nombreAsignatura];
        
        std::cout << std::setw(2) << idMat << "| " << nombreMateria << "| " 
                  << std::setw(2) << idAsig << "| " << nombreAsignatura << "\n";
        
        actualAsignatura = actualAsignatura->siguiente;
    }
}

void mostrarAsignaturasTablaMateria(TSistema* sistema, const std::string& nombreMateria) {
    if (!sistema || !sistema->asignaturas || !sistema->materias) {
        std::cout << "No hay asignaturas registradas.\n";
        return;
    }
    
    // Crear mapas para obtener IDs
    std::map<std::string, int> materiaIds;
    std::map<std::string, int> asignaturaIds;
    
    // Asignar IDs a materias
    TNodoMateriaPtr actualMateria = sistema->materias->primero;
    int idMateria = 1;
    while (actualMateria) {
        materiaIds[obtenerNombreMateria(actualMateria->materia)] = idMateria++;
        actualMateria = actualMateria->siguiente;
    }
    
    // Asignar IDs a asignaturas
    TNodoAsignaturaPtr actualAsignatura = sistema->asignaturas->primero;
    int idAsignatura = 8;
    while (actualAsignatura) {
        asignaturaIds[obtenerNombreAsignatura(actualAsignatura->asignatura)] = idAsignatura++;
        actualAsignatura = actualAsignatura->siguiente;
    }
    
    // Mostrar encabezado
    std::cout << "ID MATERIA| MATERIA |ID ASIGN. | ASIGNATURA\n";
    std::cout << "-----------------------------------------------------\n";
    
    // Mostrar solo asignaturas de la materia especificada
    actualAsignatura = sistema->asignaturas->primero;
    bool encontrado = false;
    while (actualAsignatura) {
        std::string nombreAsignatura = obtenerNombreAsignatura(actualAsignatura->asignatura);
        std::string materiaAsignatura = obtenerMateriaAsignatura(actualAsignatura->asignatura);
        
        if (materiaAsignatura == nombreMateria) {
            int idMat = materiaIds[nombreMateria];
            int idAsig = asignaturaIds[nombreAsignatura];
            
            std::cout << std::setw(2) << idMat << "| " << nombreMateria << "| " 
                      << std::setw(2) << idAsig << "| " << nombreAsignatura << "\n";
            encontrado = true;
        }
        
        actualAsignatura = actualAsignatura->siguiente;
    }
    
    if (!encontrado) {
        std::cout << "No hay asignaturas para la materia " << nombreMateria << ".\n";
    }
}

void cmdMostrar(TSistema* sistema, const std::vector<std::string>& params) {
    if (params.size() < 2) {
        std::cout << "(102) ERROR> Cantidad de parámetros incorrecta para \"MOSTRAR\": <tipo> [parametros]. Tipee AYUDA para ver la lista.\n";
        return;
    }
    
    std::string tipo = params[1];
    std::transform(tipo.begin(), tipo.end(), tipo.begin(), ::toupper);
    
    if (tipo == "-M") {
        mostrarMateriasTabla(sistema->materias);
    } else if (tipo == "-A") {
        if (params.size() == 2) {
            // MOSTRAR -A (todas las asignaturas)
            mostrarAsignaturasTabla(sistema);
        } else if (params.size() == 3) {
            // MOSTRAR -A [MATERIA]
            std::string nombreMateria = params[2];
            
            // Validar formato de materia
            if (!validarIdentificador(nombreMateria)) {
                std::cout << "(107) ERROR> El nombre de materia \"" << nombreMateria << "\" no tiene un formato adecuado.\n";
                return;
            }
            
            // Verificar si existe la materia
            if (!materiaExiste(sistema, nombreMateria)) {
                std::cout << "(118) ERROR> No existe en el sistema una materia con el nombre \"" << nombreMateria << "\".\n";
                return;
            }
            
            mostrarAsignaturasTablaMateria(sistema, nombreMateria);
        } else {
            std::cout << "(102) ERROR> Cantidad de parámetros incorrecta para \"MOSTRAR -A\": [MATERIA]. Tipee AYUDA para ver la lista.\n";
        }
    } else if (tipo == "-D") {
        if (params.size() == 2) {
            // MOSTRAR -D (todos los docentes)
            mostrarDocentesTabla(sistema);
        } else if (params.size() == 3) {
            // MOSTRAR -D [DOCUMENTO]
            std::string documento = params[2];
            
            // Validar formato de documento
            if (!validarDocumentoFormato(documento)) {
                std::cout << "(106) ERROR> El documento \"" << documento << "\" no tiene un formato adecuado.\n";
                return;
            }
            
            // Verificar si existe el docente
            if (!docenteExiste(sistema, documento)) {
                std::cout << "(125) ERROR> No existe en el sistema un docente con el documento \"" << documento << "\".\n";
                return;
            }
            
            mostrarDocenteCursos(sistema, documento);
        } else {
            std::cout << "(102) ERROR> Cantidad de parámetros incorrecta para \"MOSTRAR -D\": [DOCUMENTO]. Tipee AYUDA para ver la lista.\n";
        }
    } else if (tipo == "-C") {
        if (params.size() == 2) {
            // MOSTRAR -C (todos los cursos)
            mostrarCursosTabla(sistema);
        } else if (params.size() == 4) {
            // MOSTRAR -C [CURSO] [EDICION]
            std::string nombreCurso = params[2];
            std::string edicion = params[3];
            
            // Validar formato de nombre del curso
            if (!validarIdentificador(nombreCurso)) {
                std::cout << "(113) ERROR> El nombre de curso \"" << nombreCurso << "\" no tiene un formato adecuado.\n";
                return;
            }
            
            // Validar formato de edición
            if (!validarEdicion(edicion)) {
                std::cout << "(114) ERROR> La edición \"" << edicion << "\" no tiene un formato adecuado. Debe ser un número entero.\n";
                return;
            }
            
            // Verificar si existe el curso con la edición
            int edicionInt = std::stoi(edicion);
            if (!cursoExisteConEdicion(sistema, nombreCurso, edicionInt)) {
                std::cout << "(128) ERROR> No existe en el sistema un curso con el nombre \"" << nombreCurso << "\" y edición \"" << edicion << "\".\n";
                return;
            }
            
            mostrarCursoEspecifico(sistema, nombreCurso, edicionInt);
        } else {
            std::cout << "(102) ERROR> Cantidad de parámetros incorrecta para \"MOSTRAR -C\": [CURSO] [EDICION]. Tipee AYUDA para ver la lista.\n";
        }
    } else if (tipo == "-E") {
        if (params.size() == 2) {
            // MOSTRAR -E (todos los estudiantes)
            mostrarEstudiantesTabla(sistema);
        } else if (params.size() == 3) {
            std::string param2 = params[2];
            std::transform(param2.begin(), param2.end(), param2.begin(), ::toupper);
            
            if (param2 == "-C") {
                // MOSTRAR -E -C (estudiantes con cursos)
                mostrarEstudiantesCursos(sistema);
            } else {
                // MOSTRAR -E [DOCUMENTO]
                std::string documento = params[2];
                
                // Validar formato de documento
                if (!validarDocumentoFormato(documento)) {
                    std::cout << "(113) ERROR> El nombre de curso \"" << documento << "\" no tiene un formato adecuado.\n";
                    return;
                }
                
                // Verificar si existe el estudiante
                if (!estudianteExiste(sistema, documento)) {
                    std::cout << "(132) ERROR> No existe en el sistema un estudiante con el documento \"" << documento << "\".\n";
                    return;
                }
                
                mostrarEstudianteEspecifico(sistema, documento);
            }
        } else {
            std::cout << "(102) ERROR> Cantidad de parámetros incorrecta para \"MOSTRAR -E\": [-C] o [DOCUMENTO]. Tipee AYUDA para ver la lista.\n";
        }
    } else if (tipo == "-EX") {
        if (params.size() == 2) {
            // MOSTRAR -Ex (todos los exámenes)
            mostrarExamenesTabla(sistema);
        } else if (params.size() == 4) {
            // MOSTRAR -Ex [CURSO] [EDICION]
            std::string nombreCurso = params[2];
            std::string edicion = params[3];
            
            // Validar formato de nombre del curso
            if (!validarIdentificador(nombreCurso)) {
                std::cout << "(113) ERROR> El nombre de curso \"" << nombreCurso << "\" no tiene un formato adecuado.\n";
                return;
            }
            
            // Validar formato de edición
            if (!validarEdicion(edicion)) {
                std::cout << "(114) ERROR> La edición \"" << edicion << "\" no tiene un formato adecuado. Debe ser un número entero.\n";
                return;
            }
            
            // Verificar si existe el curso con la edición
            int edicionInt = std::stoi(edicion);
            if (!cursoExisteConEdicion(sistema, nombreCurso, edicionInt)) {
                std::cout << "(128) ERROR> No existe en el sistema un curso con el nombre \"" << nombreCurso << "\" y edición \"" << edicion << "\".\n";
                return;
            }
            
            mostrarExamenesTablaEspecifico(sistema, nombreCurso, edicionInt);
        } else {
            std::cout << "(102) ERROR> Cantidad de parámetros incorrecta para \"MOSTRAR -Ex\": [CURSO] [EDICION]. Tipee AYUDA para ver la lista.\n";
        }
    } else if (tipo == "-I") {
        if (params.size() >= 3) {
            std::string param2 = params[2];
            std::transform(param2.begin(), param2.end(), param2.begin(), ::toupper);
            
            if (param2 == "-C") {
                if (params.size() == 3) {
                    // MOSTRAR -I -C (todas las inscripciones a cursos)
                    mostrarInscripcionesCursosTabla(sistema);
                } else if (params.size() == 4) {
                    std::string param3 = params[3];
                    std::transform(param3.begin(), param3.end(), param3.begin(), ::toupper);
                    
                    if (param3 == "-E") {
                        // MOSTRAR -I -C -E (equivalente a MOSTRAR -I -C)
                        mostrarInscripcionesCursosTabla(sistema);
                    } else {
                        // MOSTRAR -I -C [DOCUMENTO]
                        std::string documento = params[3];
                        
                        if (!validarDocumentoFormato(documento)) {
                            std::cout << "(106) ERROR> El documento \"" << documento << "\" no tiene un formato adecuado.\n";
                            return;
                        }
                        
                        if (!estudianteExiste(sistema, documento)) {
                            std::cout << "(132) ERROR> No existe en el sistema un estudiante con el documento \"" << documento << "\".\n";
                            return;
                        }
                        
                        mostrarInscripcionesCursosEstudianteTabla(sistema, documento);
                    }
                } else if (params.size() == 5) {
                    // MOSTRAR -I -C [CURSO] [EDICION]
                    std::string nombreCurso = params[3];
                    std::string edicion = params[4];
                    
                    if (!validarIdentificador(nombreCurso)) {
                        std::cout << "(113) ERROR> El nombre de curso \"" << nombreCurso << "\" no tiene un formato adecuado.\n";
                        return;
                    }
                    
                    if (!validarEdicion(edicion)) {
                        std::cout << "(114) ERROR> La edición \"" << edicion << "\" no tiene un formato adecuado. Debe ser un número entero.\n";
                        return;
                    }
                    
                    int edicionInt = std::stoi(edicion);
                    if (!cursoExisteConEdicion(sistema, nombreCurso, edicionInt)) {
                        std::cout << "(128) ERROR> No existe en el sistema un curso con el nombre \"" << nombreCurso << "\" y edición \"" << edicion << "\".\n";
                        return;
                    }
                    
                    mostrarInscripcionesCursoEspecificoTabla(sistema, nombreCurso, edicionInt);
                } else {
                    std::cout << "(102) ERROR> Cantidad de parámetros incorrecta para \"MOSTRAR -I -C\". Tipee AYUDA para ver la lista.\n";
                }
            } else if (param2 == "-EX") {
                if (params.size() == 3) {
                    // MOSTRAR -I -Ex (todas las inscripciones a exámenes)
                    mostrarInscripcionesExamenesTabla(sistema);
                } else if (params.size() == 5) {
                    std::string param3 = params[3];
                    std::transform(param3.begin(), param3.end(), param3.begin(), ::toupper);
                    
                    if (param3 == "-E") {
                        // MOSTRAR -I -Ex -E [DOCUMENTO]
                        std::string documento = params[4];
                        
                        if (!validarDocumentoFormato(documento)) {
                            std::cout << "(106) ERROR> El documento \"" << documento << "\" no tiene un formato adecuado.\n";
                            return;
                        }
                        
                        if (!estudianteExiste(sistema, documento)) {
                            std::cout << "(132) ERROR> No existe en el sistema un estudiante con el documento \"" << documento << "\".\n";
                            return;
                        }
                        
                        mostrarInscripcionesExamenesEstudianteTabla(sistema, documento);
                    } else if (param3 == "-C") {
                        // MOSTRAR -I -Ex -C [CURSO] [EDICION]
                        if (params.size() == 6) {
                            std::string nombreCurso = params[4];
                            std::string edicion = params[5];
                            
                            if (!validarIdentificador(nombreCurso)) {
                                std::cout << "(113) ERROR> El nombre de curso \"" << nombreCurso << "\" no tiene un formato adecuado.\n";
                                return;
                            }
                            
                            if (!validarEdicion(edicion)) {
                                std::cout << "(114) ERROR> La edición \"" << edicion << "\" no tiene un formato adecuado. Debe ser un número entero.\n";
                                return;
                            }
                            
                            int edicionInt = std::stoi(edicion);
                            if (!cursoExisteConEdicion(sistema, nombreCurso, edicionInt)) {
                                std::cout << "(128) ERROR> No existe en el sistema un curso con el nombre \"" << nombreCurso << "\" y edición \"" << edicion << "\".\n";
                                return;
                            }
                            
                            mostrarInscripcionesExamenesCursoTabla(sistema, nombreCurso, edicionInt);
                        } else {
                            std::cout << "(102) ERROR> Cantidad de parámetros incorrecta para \"MOSTRAR -I -Ex -C\". Tipee AYUDA para ver la lista.\n";
                        }
                    } else {
                        std::cout << "(103) ERROR> El parámetro \"" << params[3] << "\" no existe o no es indicado para el comando \"MOSTRAR -I -Ex\". Tipee AYUDA para ver la lista.\n";
                    }
                } else {
                    std::cout << "(102) ERROR> Cantidad de parámetros incorrecta para \"MOSTRAR -I -Ex\". Tipee AYUDA para ver la lista.\n";
                }
            } else {
                std::cout << "(103) ERROR> El parámetro \"" << params[2] << "\" no existe o no es indicado para el comando \"MOSTRAR -I\". Tipee AYUDA para ver la lista.\n";
            }
        } else {
            std::cout << "(102) ERROR> Cantidad de parámetros incorrecta para \"MOSTRAR -I\". Tipee AYUDA para ver la lista.\n";
        }
    } else {
        std::cout << "(103) ERROR> El parámetro \"" << params[1] << "\" no existe o no es indicado para el comando \"MOSTRAR\". Tipee AYUDA para ver la lista.\n";
    }
}