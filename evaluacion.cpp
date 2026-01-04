#include "evaluacion.h"
#include "sistema.h"
#include <iostream>
#include <fstream>

bool evaluarCurso(TSistema* sistema, const std::string& documento, const std::string& curso, float nota) {
    if (!sistema || !estudianteExiste(sistema, documento) || !cursoExiste(sistema, curso)) {
        return false;
    }
    
    TCursoPtr cursoPtr = buscarCurso(sistema->cursos, curso);
    if (!cursoPtr) return false;
    
    float puntajeMaximo = obtenerPuntajeMaximoCurso(cursoPtr);
    if (nota > puntajeMaximo) {
        std::cout << "Error: La nota (" << nota << ") no puede ser mayor al puntaje máximo (" << puntajeMaximo << ").\n";
        return false;
    }
    
    TNodoInscripcionPtr actual = sistema->inscripciones->primero;
    while (actual) {
        if (obtenerEstudianteInscripcionCompleta(actual->inscripcion) == documento &&
            obtenerCursoInscripcionCompleta(actual->inscripcion) == curso) {
            
            modificarNotaInscripcion(actual->inscripcion, nota);
            TEstadoInscripcion estado = determinarEstadoCurso(nota, puntajeMaximo);
            modificarEstadoInscripcion(actual->inscripcion, estado);
            
            std::cout << "Evaluación registrada: Nota " << nota << "/" << puntajeMaximo 
                      << " - Estado: " << estadoInscripcionAString(estado) << "\n";
            return true;
        }
        actual = actual->siguiente;
    }
    
    std::cout << "Error: El estudiante no está inscrito en el curso.\n";
    return false;
}

bool evaluarCursoConEstado(TSistema* sistema, const std::string& documento, const std::string& curso, float nota, TEstadoInscripcion estado) {
    if (!sistema || !estudianteExiste(sistema, documento) || !cursoExiste(sistema, curso)) {
        return false;
    }
    
    TNodoInscripcionPtr actual = sistema->inscripciones->primero;
    while (actual) {
        if (obtenerEstudianteInscripcionCompleta(actual->inscripcion) == documento &&
            obtenerCursoInscripcionCompleta(actual->inscripcion) == curso) {
            
            modificarNotaInscripcion(actual->inscripcion, nota);
            modificarEstadoInscripcion(actual->inscripcion, estado);
            return true;
        }
        actual = actual->siguiente;
    }
    
    return false;
}

bool evaluarExamen(TSistema* sistema, const std::string& documento, const std::string& curso, float nota) {
    if (!sistema || !estudianteExiste(sistema, documento) || !cursoExiste(sistema, curso)) {
        return false;
    }
    
    TCursoPtr cursoPtr = buscarCurso(sistema->cursos, curso);
    if (!cursoPtr) return false;
    
    float puntajeMaximo = obtenerPuntajeMaximoCurso(cursoPtr);
    if (nota > puntajeMaximo) {
        std::cout << "Error: La nota (" << nota << ") no puede ser mayor al puntaje máximo (" << puntajeMaximo << ").\n";
        return false;
    }
    
    TNodoInscripcionExamenPtr actual = sistema->inscripcionesExamen->primero;
    while (actual) {
        if (obtenerEstudianteInscripcionExamen(actual->inscripcion) == documento &&
            obtenerCursoInscripcionExamen(actual->inscripcion) == curso) {
            
            modificarNotaInscripcionExamen(actual->inscripcion, nota);
            bool aprobado = determinarAprobacionExamen(nota, puntajeMaximo);
            
            std::cout << "Examen evaluado: Nota " << nota << "/" << puntajeMaximo 
                      << " - " << (aprobado ? "APROBADO" : "REPROBADO") << "\n";
            
            // Actualizar estado en inscripción de curso si aprobó el examen
            if (aprobado) {
                TNodoInscripcionPtr actualCurso = sistema->inscripciones->primero;
                while (actualCurso) {
                    if (obtenerEstudianteInscripcionCompleta(actualCurso->inscripcion) == documento &&
                        obtenerCursoInscripcionCompleta(actualCurso->inscripcion) == curso) {
                        modificarEstadoInscripcion(actualCurso->inscripcion, APROBADA);
                        break;
                    }
                    actualCurso = actualCurso->siguiente;
                }
            }
            
            return true;
        }
        actual = actual->siguiente;
    }
    
    std::cout << "Error: El estudiante no está inscrito en el examen.\n";
    return false;
}

bool evaluarExamenConEstado(TSistema* sistema, const std::string& documento, const std::string& curso, float nota, bool aprobado) {
    if (!sistema || !estudianteExiste(sistema, documento) || !cursoExiste(sistema, curso)) {
        return false;
    }
    
    TNodoInscripcionExamenPtr actual = sistema->inscripcionesExamen->primero;
    while (actual) {
        if (obtenerEstudianteInscripcionExamen(actual->inscripcion) == documento &&
            obtenerCursoInscripcionExamen(actual->inscripcion) == curso) {
            
            modificarNotaInscripcionExamen(actual->inscripcion, nota);
            
            // Actualizar estado en inscripción de curso según el resultado del examen
            TNodoInscripcionPtr actualCurso = sistema->inscripciones->primero;
            while (actualCurso) {
                if (obtenerEstudianteInscripcionCompleta(actualCurso->inscripcion) == documento &&
                    obtenerCursoInscripcionCompleta(actualCurso->inscripcion) == curso) {
                    if (aprobado) {
                        modificarEstadoInscripcion(actualCurso->inscripcion, APROBADA);
                    } else {
                        modificarEstadoInscripcion(actualCurso->inscripcion, REPROBADA);
                    }
                    break;
                }
                actualCurso = actualCurso->siguiente;
            }
            
            return true;
        }
        actual = actual->siguiente;
    }
    
    return false;
}

TEstadoInscripcion determinarEstadoCurso(float nota, float puntajeMaximo) {
    float porcentaje = (nota / puntajeMaximo) * 100;
    
    if (porcentaje >= 70) return APROBADA;
    if (porcentaje >= 40) return EXAMEN;
    return REPROBADA;
}

bool determinarAprobacionExamen(float nota, float puntajeMaximo) {
    float porcentaje = (nota / puntajeMaximo) * 100;
    return porcentaje >= 60;
}

void exportarInscripcionesCursos(TSistema* sistema, const std::string& archivo) {
    std::ofstream file(archivo);
    if (!file.is_open()) {
        std::cout << "Error: No se pudo crear el archivo " << archivo << "\n";
        return;
    }
    
    file << "=== INSCRIPCIONES A CURSOS ===\n";
    file << "Curso\tEdicion\tNota\tEstado\tDocumento\tNombre\tApellido\n";
    
    TNodoInscripcionPtr actual = sistema->inscripciones->primero;
    while (actual) {
        std::string documento = obtenerEstudianteInscripcionCompleta(actual->inscripcion);
        std::string curso = obtenerCursoInscripcionCompleta(actual->inscripcion);
        
        TEstudiantePtr estudiante = buscarEstudiante(sistema->estudiantes, documento);
        TCursoPtr cursoPtr = buscarCurso(sistema->cursos, curso);
        
        if (estudiante && cursoPtr) {
            file << curso << "\t"
                 << obtenerEdicionCurso(cursoPtr) << "\t"
                 << obtenerNotaInscripcion(actual->inscripcion) << "\t"
                 << estadoInscripcionAString(obtenerEstadoInscripcion(actual->inscripcion)) << "\t"
                 << documento << "\t"
                 << obtenerNombreEstudiante(estudiante) << "\t"
                 << obtenerApellidoEstudiante(estudiante) << "\n";
        }
        actual = actual->siguiente;
    }
    
    file.close();
    std::cout << "Inscripciones exportadas a " << archivo << "\n";
}

void exportarInscripcionesEstudiante(TSistema* sistema, const std::string& documento, const std::string& archivo) {
    std::ofstream file(archivo);
    if (!file.is_open()) {
        std::cout << "Error: No se pudo crear el archivo " << archivo << "\n";
        return;
    }
    
    TEstudiantePtr estudiante = buscarEstudiante(sistema->estudiantes, documento);
    if (!estudiante) {
        std::cout << "Error: Estudiante no encontrado.\n";
        file.close();
        return;
    }
    
    file << "=== INSCRIPCIONES DEL ESTUDIANTE " << documento << " ===\n";
    file << "Nombre: " << obtenerNombreEstudiante(estudiante) << " " << obtenerApellidoEstudiante(estudiante) << "\n";
    file << "Curso\tEdicion\tNota\tEstado\n";
    
    TNodoInscripcionPtr actual = sistema->inscripciones->primero;
    while (actual) {
        if (obtenerEstudianteInscripcionCompleta(actual->inscripcion) == documento) {
            std::string curso = obtenerCursoInscripcionCompleta(actual->inscripcion);
            TCursoPtr cursoPtr = buscarCurso(sistema->cursos, curso);
            
            if (cursoPtr) {
                file << curso << "\t"
                     << obtenerEdicionCurso(cursoPtr) << "\t"
                     << obtenerNotaInscripcion(actual->inscripcion) << "\t"
                     << estadoInscripcionAString(obtenerEstadoInscripcion(actual->inscripcion)) << "\n";
            }
        }
        actual = actual->siguiente;
    }
    
    file.close();
    std::cout << "Inscripciones del estudiante exportadas a " << archivo << "\n";
}

void exportarInscripcionesCurso(TSistema* sistema, const std::string& curso, const std::string& archivo) {
    std::ofstream file(archivo);
    if (!file.is_open()) {
        std::cout << "Error: No se pudo crear el archivo " << archivo << "\n";
        return;
    }
    
    TCursoPtr cursoPtr = buscarCurso(sistema->cursos, curso);
    if (!cursoPtr) {
        std::cout << "Error: Curso no encontrado.\n";
        file.close();
        return;
    }
    
    file << "=== INSCRIPCIONES DEL CURSO " << curso << " ===\n";
    file << "Edicion: " << obtenerEdicionCurso(cursoPtr) << "\n";
    file << "Documento\tNombre\tApellido\tNota\tEstado\n";
    
    TNodoInscripcionPtr actual = sistema->inscripciones->primero;
    while (actual) {
        if (obtenerCursoInscripcionCompleta(actual->inscripcion) == curso) {
            std::string documento = obtenerEstudianteInscripcionCompleta(actual->inscripcion);
            TEstudiantePtr estudiante = buscarEstudiante(sistema->estudiantes, documento);
            
            if (estudiante) {
                file << documento << "\t"
                     << obtenerNombreEstudiante(estudiante) << "\t"
                     << obtenerApellidoEstudiante(estudiante) << "\t"
                     << obtenerNotaInscripcion(actual->inscripcion) << "\t"
                     << estadoInscripcionAString(obtenerEstadoInscripcion(actual->inscripcion)) << "\n";
            }
        }
        actual = actual->siguiente;
    }
    
    file.close();
    std::cout << "Inscripciones del curso exportadas a " << archivo << "\n";
}

void exportarInscripcionesExamenes(TSistema* sistema, const std::string& archivo) {
    std::ofstream file(archivo);
    if (!file.is_open()) {
        std::cout << "Error: No se pudo crear el archivo " << archivo << "\n";
        return;
    }
    
    file << "=== INSCRIPCIONES A EXAMENES ===\n";
    file << "Fecha\tCurso\tEdicion\tDocumento\tNombre\tApellido\tNota\n";
    
    TNodoInscripcionExamenPtr actual = sistema->inscripcionesExamen->primero;
    while (actual) {
        std::string documento = obtenerEstudianteInscripcionExamen(actual->inscripcion);
        std::string curso = obtenerCursoInscripcionExamen(actual->inscripcion);
        
        TEstudiantePtr estudiante = buscarEstudiante(sistema->estudiantes, documento);
        TCursoPtr cursoPtr = buscarCurso(sistema->cursos, curso);
        TExamenPtr examen = buscarExamen(sistema->examenes, curso);
        
        if (estudiante && cursoPtr && examen) {
            file << fechaAString(obtenerFechaExamen(examen)) << "\t"
                 << curso << "\t"
                 << obtenerEdicionCurso(cursoPtr) << "\t"
                 << documento << "\t"
                 << obtenerNombreEstudiante(estudiante) << "\t"
                 << obtenerApellidoEstudiante(estudiante) << "\t"
                 << obtenerNotaInscripcionExamen(actual->inscripcion) << "\n";
        }
        actual = actual->siguiente;
    }
    
    file.close();
    std::cout << "Inscripciones a exámenes exportadas a " << archivo << "\n";
}

void exportarInscripcionesExamenesEstudiante(TSistema* sistema, const std::string& documento, const std::string& archivo) {
    std::ofstream file(archivo);
    if (!file.is_open()) {
        std::cout << "Error: No se pudo crear el archivo " << archivo << "\n";
        return;
    }
    
    TEstudiantePtr estudiante = buscarEstudiante(sistema->estudiantes, documento);
    if (!estudiante) {
        std::cout << "Error: Estudiante no encontrado.\n";
        file.close();
        return;
    }
    
    file << "=== EXAMENES DEL ESTUDIANTE " << documento << " ===\n";
    file << "Nombre: " << obtenerNombreEstudiante(estudiante) << " " << obtenerApellidoEstudiante(estudiante) << "\n";
    file << "Fecha\tCurso\tEdicion\tNota\n";
    
    TNodoInscripcionExamenPtr actual = sistema->inscripcionesExamen->primero;
    while (actual) {
        if (obtenerEstudianteInscripcionExamen(actual->inscripcion) == documento) {
            std::string curso = obtenerCursoInscripcionExamen(actual->inscripcion);
            TCursoPtr cursoPtr = buscarCurso(sistema->cursos, curso);
            TExamenPtr examen = buscarExamen(sistema->examenes, curso);
            
            if (cursoPtr && examen) {
                file << fechaAString(obtenerFechaExamen(examen)) << "\t"
                     << curso << "\t"
                     << obtenerEdicionCurso(cursoPtr) << "\t"
                     << obtenerNotaInscripcionExamen(actual->inscripcion) << "\n";
            }
        }
        actual = actual->siguiente;
    }
    
    file.close();
    std::cout << "Exámenes del estudiante exportados a " << archivo << "\n";
}

void exportarInscripcionesExamenesCurso(TSistema* sistema, const std::string& curso, const std::string& archivo) {
    std::ofstream file(archivo);
    if (!file.is_open()) {
        std::cout << "Error: No se pudo crear el archivo " << archivo << "\n";
        return;
    }
    
    TCursoPtr cursoPtr = buscarCurso(sistema->cursos, curso);
    TExamenPtr examen = buscarExamen(sistema->examenes, curso);
    if (!cursoPtr || !examen) {
        std::cout << "Error: Curso o examen no encontrado.\n";
        file.close();
        return;
    }
    
    file << "=== EXAMEN DEL CURSO " << curso << " ===\n";
    file << "Fecha: " << fechaAString(obtenerFechaExamen(examen)) << "\n";
    file << "Edicion: " << obtenerEdicionCurso(cursoPtr) << "\n";
    file << "Documento\tNombre\tApellido\tNota\n";
    
    TNodoInscripcionExamenPtr actual = sistema->inscripcionesExamen->primero;
    while (actual) {
        if (obtenerCursoInscripcionExamen(actual->inscripcion) == curso) {
            std::string documento = obtenerEstudianteInscripcionExamen(actual->inscripcion);
            TEstudiantePtr estudiante = buscarEstudiante(sistema->estudiantes, documento);
            
            if (estudiante) {
                file << documento << "\t"
                     << obtenerNombreEstudiante(estudiante) << "\t"
                     << obtenerApellidoEstudiante(estudiante) << "\t"
                     << obtenerNotaInscripcionExamen(actual->inscripcion) << "\n";
            }
        }
        actual = actual->siguiente;
    }
    
    file.close();
    std::cout << "Examen del curso exportado a " << archivo << "\n";
}