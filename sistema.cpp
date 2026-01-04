#include "sistema.h"
#include <iostream>
#include <string>
#include <regex>

TSistema* inicializarSistema() {
    TSistema* sistema = new TSistema;
    sistema->materias = crearListaMaterias();
    sistema->asignaturas = crearListaAsignaturas();
    sistema->docentes = crearListaDocentes();
    sistema->cursos = crearListaCursos();
    sistema->estudiantes = crearListaEstudiantes();
    sistema->inscripciones = crearListaInscripciones();
    sistema->examenes = crearListaExamenes();
    sistema->inscripcionesExamen = crearListaInscripcionesExamen();
    sistema->inscripcionesDocente = crearListaInscripcionesDocente();
    return sistema;
}

void finalizarSistema(TSistema*& sistema) {
    if (sistema) {
        destruirListaMaterias(sistema->materias);
        destruirListaAsignaturas(sistema->asignaturas);
        destruirListaDocentes(sistema->docentes);
        destruirListaCursos(sistema->cursos);
        destruirListaEstudiantes(sistema->estudiantes);
        destruirListaInscripciones(sistema->inscripciones);
        destruirListaExamenes(sistema->examenes);
        destruirListaInscripcionesExamen(sistema->inscripcionesExamen);
        destruirListaInscripcionesDocente(sistema->inscripcionesDocente);
        delete sistema;
        sistema = nullptr;
    }
}

void cargarDatos(TSistema* sistema) {
    if (!sistema) return;
    
    destruirListaMaterias(sistema->materias);
    destruirListaAsignaturas(sistema->asignaturas);
    destruirListaDocentes(sistema->docentes);
    destruirListaCursos(sistema->cursos);
    destruirListaEstudiantes(sistema->estudiantes);
    destruirListaInscripciones(sistema->inscripciones);
    destruirListaExamenes(sistema->examenes);
    destruirListaInscripcionesExamen(sistema->inscripcionesExamen);
    destruirListaInscripcionesDocente(sistema->inscripcionesDocente);
    
    sistema->materias = cargarMaterias("materias.txt");
    sistema->asignaturas = cargarAsignaturas("asignaturas.txt");
    sistema->docentes = cargarDocentes("docentes.txt");
    sistema->cursos = cargarCursos("cursos.txt");
    sistema->estudiantes = cargarEstudiantes("estudiantes.txt");
    sistema->inscripciones = cargarInscripcionesCompletas("inscripciones.txt");
    sistema->examenes = cargarExamenes("examenes.txt");
    sistema->inscripcionesExamen = cargarInscripcionesExamenes("inscripciones_examenes.txt");
    sistema->inscripcionesDocente = crearListaInscripcionesDocente();
}

void guardarDatos(TSistema* sistema) {
    if (!sistema) return;
    
    guardarMaterias(sistema->materias, "materias.txt");
    guardarAsignaturas(sistema->asignaturas, "asignaturas.txt");
    guardarDocentes(sistema->docentes, "docentes.txt");
    guardarCursos(sistema->cursos, "cursos.txt");
    guardarEstudiantes(sistema->estudiantes, "estudiantes.txt");
    guardarInscripcionesCompletas(sistema->inscripciones, "inscripciones.txt");
    guardarExamenes(sistema->examenes, "examenes.txt");
    guardarInscripcionesExamenes(sistema->inscripcionesExamen, "inscripciones_examenes.txt");
}

void mostrarMenuPrincipal() {
    std::cout << "\n=== SISTEMA DE GESTIÓN DE CURSOS ===\n";
    std::cout << "1. Gestión de Materias\n";
    std::cout << "2. Gestión de Asignaturas\n";
    std::cout << "3. Gestión de Docentes\n";
    std::cout << "4. Gestión de Cursos\n";
    std::cout << "5. Gestión de Estudiantes\n";
    std::cout << "6. Gestión de Exámenes\n";
    std::cout << "7. Gestión de Inscripciones\n";
    std::cout << "8. Sistema de Comandos\n";
    std::cout << "9. Guardar y Salir\n";
    std::cout << "Opción: ";
}

void menuMaterias(TSistema* sistema) {
    int opcion;
    std::string nombre, nuevoNombre;
    
    do {
        std::cout << "\n=== GESTIÓN DE MATERIAS ===\n";
        std::cout << "1. Agregar Materia\n";
        std::cout << "2. Modificar Materia\n";
        std::cout << "3. Eliminar Materia\n";
        std::cout << "4. Consultar Materias\n";
        std::cout << "5. Volver al Menú Principal\n";
        std::cout << "Opción: ";
        std::cin >> opcion;
        std::cin.ignore();
        
        switch (opcion) {
            case 1:
                std::cout << "Nombre de la materia: ";
                std::getline(std::cin, nombre);
                if (validarNombreNoVacio(nombre)) {
                    if (!materiaExiste(sistema, nombre)) {
                        TMateriaPtr materia = crearMateria(nombre);
                        agregarMateria(sistema->materias, materia);
                        std::cout << "Materia agregada exitosamente.\n";
                    } else {
                        std::cout << "La materia ya existe.\n";
                    }
                } else {
                    std::cout << "Nombre inválido.\n";
                }
                break;
                
            case 2:
                std::cout << "Nombre de la materia a modificar: ";
                std::getline(std::cin, nombre);
                if (TMateriaPtr materia = buscarMateria(sistema->materias, nombre)) {
                    std::cout << "Nuevo nombre: ";
                    std::getline(std::cin, nuevoNombre);
                    if (validarNombreNoVacio(nuevoNombre)) {
                        modificarNombreMateria(materia, nuevoNombre);
                        std::cout << "Materia modificada exitosamente.\n";
                    } else {
                        std::cout << "Nombre inválido.\n";
                    }
                } else {
                    std::cout << "Materia no encontrada.\n";
                }
                break;
                
            case 3:
                std::cout << "Nombre de la materia a eliminar: ";
                std::getline(std::cin, nombre);
                if (eliminarMateria(sistema->materias, nombre)) {
                    std::cout << "Materia eliminada exitosamente.\n";
                } else {
                    std::cout << "Materia no encontrada.\n";
                }
                break;
                
            case 4:
                mostrarMaterias(sistema->materias);
                break;
        }
    } while (opcion != 5);
}

void menuAsignaturas(TSistema* sistema) {
    int opcion;
    std::string nombre, materia, nuevoNombre;
    
    do {
        std::cout << "\n=== GESTIÓN DE ASIGNATURAS ===\n";
        std::cout << "1. Agregar Asignatura\n";
        std::cout << "2. Modificar Asignatura\n";
        std::cout << "3. Eliminar Asignatura\n";
        std::cout << "4. Consultar Todas las Asignaturas\n";
        std::cout << "5. Consultar Asignaturas por Materia\n";
        std::cout << "6. Volver al Menú Principal\n";
        std::cout << "Opción: ";
        std::cin >> opcion;
        std::cin.ignore();
        
        switch (opcion) {
            case 1:
                if (estaVaciaListaMaterias(sistema->materias)) {
                    std::cout << "Debe crear al menos una materia primero.\n";
                    break;
                }
                std::cout << "Nombre de la asignatura: ";
                std::getline(std::cin, nombre);
                std::cout << "Materia asociada: ";
                std::getline(std::cin, materia);
                
                if (validarNombreNoVacio(nombre) && materiaExiste(sistema, materia)) {
                    if (!buscarAsignatura(sistema->asignaturas, nombre)) {
                        TAsignaturaPtr asignatura = crearAsignatura(nombre, materia);
                        agregarAsignatura(sistema->asignaturas, asignatura);
                        std::cout << "Asignatura agregada exitosamente.\n";
                    } else {
                        std::cout << "La asignatura ya existe.\n";
                    }
                } else {
                    std::cout << "Datos inválidos o materia no existe.\n";
                }
                break;
                
            case 2:
                std::cout << "Nombre de la asignatura a modificar: ";
                std::getline(std::cin, nombre);
                if (TAsignaturaPtr asignatura = buscarAsignatura(sistema->asignaturas, nombre)) {
                    std::cout << "Nuevo nombre: ";
                    std::getline(std::cin, nuevoNombre);
                    if (validarNombreNoVacio(nuevoNombre)) {
                        modificarNombreAsignatura(asignatura, nuevoNombre);
                        std::cout << "Asignatura modificada exitosamente.\n";
                    } else {
                        std::cout << "Nombre inválido.\n";
                    }
                } else {
                    std::cout << "Asignatura no encontrada.\n";
                }
                break;
                
            case 3:
                std::cout << "Nombre de la asignatura a eliminar: ";
                std::getline(std::cin, nombre);
                if (eliminarAsignatura(sistema->asignaturas, nombre)) {
                    std::cout << "Asignatura eliminada exitosamente.\n";
                } else {
                    std::cout << "Asignatura no encontrada.\n";
                }
                break;
                
            case 4:
                mostrarAsignaturas(sistema->asignaturas);
                break;
                
            case 5:
                std::cout << "Nombre de la materia: ";
                std::getline(std::cin, materia);
                mostrarAsignaturasPorMateria(sistema->asignaturas, materia);
                break;
        }
    } while (opcion != 6);
}

bool validarNombreNoVacio(const std::string& nombre) {
    std::regex patron("^[a-zA-ZáéíóúÁÉÍÓÚñÑ ]+$");
    return !nombre.empty() && std::regex_match(nombre, patron);
}

bool materiaExiste(TSistema* sistema, const std::string& nombre) {
    return buscarMateria(sistema->materias, nombre) != nullptr;
}

void menuDocentes(TSistema* sistema) {
    int opcion;
    std::string nombre, apellido, documento, grado;
    TFecha fechaNac, fechaIng;
    
    do {
        std::cout << "\n=== GESTIÓN DE DOCENTES ===\n";
        std::cout << "1. Agregar Docente\n";
        std::cout << "2. Modificar Docente\n";
        std::cout << "3. Eliminar Docente\n";
        std::cout << "4. Consultar Docentes\n";
        std::cout << "5. Ver Detalles de Docente\n";
        std::cout << "6. Volver al Menú Principal\n";
        std::cout << "Opción: ";
        std::cin >> opcion;
        std::cin.ignore();
        
        switch (opcion) {
            case 1:
                std::cout << "Nombre: ";
                std::getline(std::cin, nombre);
                std::cout << "Apellido: ";
                std::getline(std::cin, apellido);
                std::cout << "Documento: ";
                std::getline(std::cin, documento);
                
                if (!validarNombreNoVacio(nombre) || !validarNombreNoVacio(apellido) || 
                    !validarDocumento(documento)) {
                    std::cout << "Datos inválidos.\n";
                    break;
                }
                
                if (docenteExiste(sistema, documento)) {
                    std::cout << "El docente ya existe.\n";
                    break;
                }
                
                fechaNac = leerFecha("Fecha de nacimiento (dd/mm/aaaa): ");
                if (!esFechaValida(fechaNac)) {
                    std::cout << "Fecha de nacimiento inválida.\n";
                    break;
                }
                
                std::cout << "Grado: ";
                std::getline(std::cin, grado);
                
                fechaIng = leerFecha("Fecha de ingreso (dd/mm/aaaa): ");
                if (!esFechaValida(fechaIng)) {
                    std::cout << "Fecha de ingreso inválida.\n";
                    break;
                }
                
                {
                    TDocentePtr docente = crearDocente(nombre, apellido, documento, 
                                                     fechaNac, grado, fechaIng);
                    agregarDocente(sistema->docentes, docente);
                    std::cout << "Docente agregado exitosamente.\n";
                }
                break;
                
            case 2:
                std::cout << "Documento del docente a modificar: ";
                std::getline(std::cin, documento);
                if (TDocentePtr docente = buscarDocente(sistema->docentes, documento)) {
                    int subOpcion;
                    std::cout << "\n1. Modificar nombre\n2. Modificar apellido\n";
                    std::cout << "3. Modificar documento\n4. Modificar grado\nOpción: ";
                    std::cin >> subOpcion;
                    std::cin.ignore();
                    
                    switch (subOpcion) {
                        case 1:
                            std::cout << "Nuevo nombre: ";
                            std::getline(std::cin, nombre);
                            if (validarNombreNoVacio(nombre)) {
                                modificarNombreDocente(docente, nombre);
                                std::cout << "Nombre modificado.\n";
                            }
                            break;
                        case 2:
                            std::cout << "Nuevo apellido: ";
                            std::getline(std::cin, apellido);
                            if (validarNombreNoVacio(apellido)) {
                                modificarApellidoDocente(docente, apellido);
                                std::cout << "Apellido modificado.\n";
                            }
                            break;
                        case 3:
                            std::cout << "Nuevo documento: ";
                            std::getline(std::cin, documento);
                            if (validarDocumento(documento)) {
                                modificarDocumentoDocente(docente, documento);
                                std::cout << "Documento modificado.\n";
                            }
                            break;
                        case 4:
                            std::cout << "Nuevo grado: ";
                            std::getline(std::cin, grado);
                            modificarGradoDocente(docente, grado);
                            std::cout << "Grado modificado.\n";
                            break;
                    }
                } else {
                    std::cout << "Docente no encontrado.\n";
                }
                break;
                
            case 3:
                std::cout << "Documento del docente a eliminar: ";
                std::getline(std::cin, documento);
                if (eliminarDocente(sistema->docentes, documento)) {
                    std::cout << "Docente eliminado exitosamente.\n";
                } else {
                    std::cout << "Docente no encontrado.\n";
                }
                break;
                
            case 4:
                mostrarDocentes(sistema->docentes);
                break;
                
            case 5:
                std::cout << "Documento del docente: ";
                std::getline(std::cin, documento);
                if (TDocentePtr docente = buscarDocente(sistema->docentes, documento)) {
                    mostrarDocenteDetallado(docente);
                } else {
                    std::cout << "Docente no encontrado.\n";
                }
                break;
        }
    } while (opcion != 6);
}

bool validarDocumento(const std::string& documento) {
    std::regex patron("^[0-9]+$");
    return !documento.empty() && std::regex_match(documento, patron);
}

bool docenteExiste(TSistema* sistema, const std::string& documento) {
    return buscarDocente(sistema->docentes, documento) != nullptr;
}

TFecha leerFecha(const std::string& prompt) {
    std::string fechaStr;
    std::cout << prompt;
    std::getline(std::cin, fechaStr);
    return stringAFecha(fechaStr);
}

void menuCursos(TSistema* sistema) {
    int opcion;
    std::string nombre, asignatura, docente;
    int puntaje, edicion, anio;
    
    do {
        std::cout << "\n=== GESTIÓN DE CURSOS ===\n";
        std::cout << "1. Agregar Curso\n";
        std::cout << "2. Modificar Curso\n";
        std::cout << "3. Eliminar Curso\n";
        std::cout << "4. Consultar Cursos\n";
        std::cout << "5. Ver Detalles de Curso\n";
        std::cout << "6. Cambiar Estado de Curso\n";
        std::cout << "7. Asignar Docente a Curso\n";
        std::cout << "8. Volver al Menú Principal\n";
        std::cout << "Opción: ";
        std::cin >> opcion;
        std::cin.ignore();
        
        switch (opcion) {
            case 1:
                if (estaVaciaListaAsignaturas(sistema->asignaturas)) {
                    std::cout << "Debe crear al menos una asignatura primero.\n";
                    break;
                }
                
                std::cout << "Nombre del curso: ";
                std::getline(std::cin, nombre);
                std::cout << "Puntaje máximo: ";
                std::cin >> puntaje;
                std::cout << "Edición: ";
                std::cin >> edicion;
                std::cout << "Año: ";
                std::cin >> anio;
                std::cin.ignore();
                std::cout << "Asignatura: ";
                std::getline(std::cin, asignatura);
                
                if (!validarNombreNoVacio(nombre) || puntaje <= 0 || 
                    !asignaturaExiste(sistema, asignatura)) {
                    std::cout << "Datos inválidos o asignatura no existe.\n";
                    break;
                }
                
                if (cursoExiste(sistema, nombre)) {
                    std::cout << "El curso ya existe.\n";
                    break;
                }
                
                std::cout << "Documento del docente (opcional, Enter para omitir): ";
                std::getline(std::cin, docente);
                
                if (!docente.empty() && !docenteExiste(sistema, docente)) {
                    std::cout << "Docente no encontrado. Curso creado sin docente asignado.\n";
                    docente = "";
                }
                
                {
                    TCursoPtr curso = crearCurso(nombre, puntaje, edicion, anio, asignatura, docente);
                    agregarCurso(sistema->cursos, curso);
                    std::cout << "Curso agregado exitosamente.\n";
                }
                break;
                
            case 2:
                std::cout << "Nombre del curso a modificar: ";
                std::getline(std::cin, nombre);
                if (TCursoPtr curso = buscarCurso(sistema->cursos, nombre)) {
                    int subOpcion;
                    std::cout << "\n1. Modificar nombre\n2. Modificar puntaje\n";
                    std::cout << "3. Modificar edición\n4. Modificar año\nOpción: ";
                    std::cin >> subOpcion;
                    std::cin.ignore();
                    
                    switch (subOpcion) {
                        case 1:
                            std::cout << "Nuevo nombre: ";
                            std::getline(std::cin, nombre);
                            if (validarNombreNoVacio(nombre)) {
                                modificarNombreCurso(curso, nombre);
                                std::cout << "Nombre modificado.\n";
                            }
                            break;
                        case 2:
                            std::cout << "Nuevo puntaje: ";
                            std::cin >> puntaje;
                            if (puntaje > 0) {
                                modificarPuntajeMaximoCurso(curso, puntaje);
                                std::cout << "Puntaje modificado.\n";
                            }
                            break;
                        case 3:
                            std::cout << "Nueva edición: ";
                            std::cin >> edicion;
                            modificarEdicionCurso(curso, edicion);
                            std::cout << "Edición modificada.\n";
                            break;
                        case 4:
                            std::cout << "Nuevo año: ";
                            std::cin >> anio;
                            modificarAnioCurso(curso, anio);
                            std::cout << "Año modificado.\n";
                            break;
                    }
                } else {
                    std::cout << "Curso no encontrado.\n";
                }
                break;
                
            case 3:
                std::cout << "Nombre del curso a eliminar: ";
                std::getline(std::cin, nombre);
                if (eliminarCurso(sistema->cursos, nombre)) {
                    std::cout << "Curso eliminado exitosamente.\n";
                } else {
                    std::cout << "Curso no encontrado.\n";
                }
                break;
                
            case 4:
                mostrarCursos(sistema->cursos);
                break;
                
            case 5:
                std::cout << "Nombre del curso: ";
                std::getline(std::cin, nombre);
                if (TCursoPtr curso = buscarCurso(sistema->cursos, nombre)) {
                    mostrarCursoDetallado(curso);
                    std::string materia = obtenerMateriaPorAsignatura(sistema, obtenerAsignaturaCurso(curso));
                    if (!materia.empty()) {
                        std::cout << "Materia: " << materia << "\n";
                    }
                } else {
                    std::cout << "Curso no encontrado.\n";
                }
                break;
                
            case 6:
                std::cout << "Nombre del curso: ";
                std::getline(std::cin, nombre);
                if (TCursoPtr curso = buscarCurso(sistema->cursos, nombre)) {
                    int estado;
                    std::cout << "Nuevo estado (1-Pendiente, 2-En Curso, 3-Finalizado): ";
                    std::cin >> estado;
                    if (estado >= 1 && estado <= 3) {
                        cambiarEstadoCurso(curso, static_cast<TEstadoCurso>(estado - 1));
                        std::cout << "Estado cambiado exitosamente.\n";
                    } else {
                        std::cout << "Estado inválido.\n";
                    }
                } else {
                    std::cout << "Curso no encontrado.\n";
                }
                break;
                
            case 7:
                std::cout << "Nombre del curso: ";
                std::getline(std::cin, nombre);
                if (TCursoPtr curso = buscarCurso(sistema->cursos, nombre)) {
                    std::cout << "Documento del docente: ";
                    std::getline(std::cin, docente);
                    if (docenteExiste(sistema, docente)) {
                        asignarDocenteCurso(curso, docente);
                        std::cout << "Docente asignado exitosamente.\n";
                    } else {
                        std::cout << "Docente no encontrado.\n";
                    }
                } else {
                    std::cout << "Curso no encontrado.\n";
                }
                break;
        }
    } while (opcion != 8);
}

bool asignaturaExiste(TSistema* sistema, const std::string& nombre) {
    return buscarAsignatura(sistema->asignaturas, nombre) != nullptr;
}

bool cursoExiste(TSistema* sistema, const std::string& nombre) {
    return buscarCurso(sistema->cursos, nombre) != nullptr;
}

std::string obtenerMateriaPorAsignatura(TSistema* sistema, const std::string& asignatura) {
    TAsignaturaPtr asig = buscarAsignatura(sistema->asignaturas, asignatura);
    return asig ? obtenerMateriaAsignatura(asig) : "";
}

void menuEstudiantes(TSistema* sistema) {
    int opcion;
    std::string nombre, apellido, documento, curso;
    TFecha fechaNac, fechaIng;
    
    do {
        std::cout << "\n=== GESTIÓN DE ESTUDIANTES ===\n";
        std::cout << "1. Agregar Estudiante\n";
        std::cout << "2. Modificar Estudiante\n";
        std::cout << "3. Eliminar Estudiante\n";
        std::cout << "4. Consultar Estudiantes\n";
        std::cout << "5. Ver Detalles de Estudiante\n";
        std::cout << "6. Inscribir Estudiante a Curso\n";
        std::cout << "7. Desinscribir Estudiante de Curso\n";
        std::cout << "8. Ver Estudiantes con Cursos\n";
        std::cout << "9. Ver Cursos de Estudiante\n";
        std::cout << "10. Volver al Menú Principal\n";
        std::cout << "Opción: ";
        std::cin >> opcion;
        std::cin.ignore();
        
        switch (opcion) {
            case 1:
                std::cout << "Nombre: ";
                std::getline(std::cin, nombre);
                std::cout << "Apellido: ";
                std::getline(std::cin, apellido);
                std::cout << "Documento: ";
                std::getline(std::cin, documento);
                
                if (!validarNombreNoVacio(nombre) || !validarNombreNoVacio(apellido) ||
                    !validarDocumento(documento)) {
                    std::cout << "Datos inválidos.\n";
                    break;
                }
                
                if (estudianteExiste(sistema, documento)) {
                    std::cout << "El estudiante ya existe.\n";
                    break;
                }
                
                fechaNac = leerFecha("Fecha de nacimiento (dd/mm/aaaa): ");
                if (!esFechaValida(fechaNac)) {
                    std::cout << "Fecha de nacimiento inválida.\n";
                    break;
                }
                
                fechaIng = leerFecha("Fecha de ingreso (dd/mm/aaaa): ");
                if (!esFechaValida(fechaIng)) {
                    std::cout << "Fecha de ingreso inválida.\n";
                    break;
                }
                
                {
                    TEstudiantePtr estudiante = crearEstudiante(nombre, apellido, documento,
                                                              fechaNac, fechaIng);
                    agregarEstudiante(sistema->estudiantes, estudiante);
                    std::cout << "Estudiante agregado exitosamente.\n";
                }
                break;
                
            case 2:
                std::cout << "Documento del estudiante a modificar: ";
                std::getline(std::cin, documento);
                if (TEstudiantePtr estudiante = buscarEstudiante(sistema->estudiantes, documento)) {
                    int subOpcion;
                    std::cout << "\n1. Modificar nombre\n2. Modificar apellido\n";
                    std::cout << "3. Modificar documento\nOpción: ";
                    std::cin >> subOpcion;
                    std::cin.ignore();
                    
                    switch (subOpcion) {
                        case 1:
                            std::cout << "Nuevo nombre: ";
                            std::getline(std::cin, nombre);
                            if (validarNombreNoVacio(nombre)) {
                                modificarNombreEstudiante(estudiante, nombre);
                                std::cout << "Nombre modificado.\n";
                            }
                            break;
                        case 2:
                            std::cout << "Nuevo apellido: ";
                            std::getline(std::cin, apellido);
                            if (validarNombreNoVacio(apellido)) {
                                modificarApellidoEstudiante(estudiante, apellido);
                                std::cout << "Apellido modificado.\n";
                            }
                            break;
                        case 3:
                            std::cout << "Nuevo documento: ";
                            std::getline(std::cin, documento);
                            if (validarDocumento(documento)) {
                                modificarDocumentoEstudiante(estudiante, documento);
                                std::cout << "Documento modificado.\n";
                            }
                            break;
                    }
                } else {
                    std::cout << "Estudiante no encontrado.\n";
                }
                break;
                
            case 3:
                std::cout << "Documento del estudiante a eliminar: ";
                std::getline(std::cin, documento);
                if (eliminarEstudiante(sistema->estudiantes, documento)) {
                    std::cout << "Estudiante eliminado exitosamente.\n";
                } else {
                    std::cout << "Estudiante no encontrado.\n";
                }
                break;
                
            case 4:
                mostrarEstudiantes(sistema->estudiantes);
                break;
                
            case 5:
                std::cout << "Documento del estudiante: ";
                std::getline(std::cin, documento);
                if (TEstudiantePtr estudiante = buscarEstudiante(sistema->estudiantes, documento)) {
                    mostrarEstudianteDetallado(estudiante);
                } else {
                    std::cout << "Estudiante no encontrado.\n";
                }
                break;
                
            case 6:
                if (estaVaciaListaCursos(sistema->cursos)) {
                    std::cout << "No hay cursos disponibles.\n";
                    break;
                }
                
                std::cout << "Documento del estudiante: ";
                std::getline(std::cin, documento);
                if (!estudianteExiste(sistema, documento)) {
                    std::cout << "Estudiante no encontrado.\n";
                    break;
                }
                
                std::cout << "Nombre del curso: ";
                std::getline(std::cin, curso);
                if (!cursoExiste(sistema, curso)) {
                    std::cout << "Curso no encontrado.\n";
                    break;
                }
                
                if (estaInscrito(sistema->inscripciones, documento, curso)) {
                    std::cout << "El estudiante ya está inscrito en este curso.\n";
                } else {
                    TInscripcionPtr inscripcion = crearInscripcionCompleta(documento, curso, 0.0, CURSANDO);
                    agregarInscripcion(sistema->inscripciones, inscripcion);
                    std::cout << "Estudiante inscrito exitosamente.\n";
                }
                break;
                
            case 7:
                std::cout << "Documento del estudiante: ";
                std::getline(std::cin, documento);
                std::cout << "Nombre del curso: ";
                std::getline(std::cin, curso);
                
                if (eliminarInscripcion(sistema->inscripciones, documento, curso)) {
                    std::cout << "Estudiante desinscrito exitosamente.\n";
                } else {
                    std::cout << "Inscripción no encontrada.\n";
                }
                break;
                
            case 8:
                mostrarEstudiantesConCursos(sistema->estudiantes, sistema->inscripciones);
                break;
                
            case 9:
                std::cout << "Documento del estudiante: ";
                std::getline(std::cin, documento);
                if (estudianteExiste(sistema, documento)) {
                    mostrarCursosEstudiante(sistema->inscripciones, documento);
                } else {
                    std::cout << "Estudiante no encontrado.\n";
                }
                break;
        }
    } while (opcion != 10);
}

bool estudianteExiste(TSistema* sistema, const std::string& documento) {
    return buscarEstudiante(sistema->estudiantes, documento) != nullptr;
}

void mostrarExamenesCompletos(TSistema* sistema) {
    if (!sistema->examenes || estaVaciaListaExamenes(sistema->examenes)) {
        std::cout << "No hay exámenes registrados.\n";
        return;
    }
    
    std::cout << "\n=== EXÁMENES COMPLETOS ===\n";
    TNodoExamenPtr actual = sistema->examenes->primero;
    int contador = 1;
    
    while (actual) {
        std::string nombreCurso = obtenerCursoExamen(actual->examen);
        TCursoPtr curso = buscarCurso(sistema->cursos, nombreCurso);
        
        std::cout << contador++ << ". ";
        if (curso) {
            std::string asignatura = obtenerAsignaturaCurso(curso);
            std::string materia = obtenerMateriaPorAsignatura(sistema, asignatura);
            
            std::cout << "Materia: " << materia
                      << ", Asignatura: " << asignatura
                      << ", Curso: " << nombreCurso
                      << ", Edición: " << obtenerEdicionCurso(curso)
                      << ", Fecha: " << fechaAString(obtenerFechaExamen(actual->examen)) << "\n";
        } else {
            std::cout << "Curso: " << nombreCurso << " (Curso no encontrado)"
                      << ", Fecha: " << fechaAString(obtenerFechaExamen(actual->examen)) << "\n";
        }
        actual = actual->siguiente;
    }
}

void menuExamenes(TSistema* sistema) {
    int opcion;
    std::string curso;
    TFecha fecha;
    
    do {
        std::cout << "\n=== GESTIÓN DE EXÁMENES ===\n";
        std::cout << "1. Agregar Examen\n";
        std::cout << "2. Modificar Fecha de Examen\n";
        std::cout << "3. Eliminar Examen\n";
        std::cout << "4. Consultar Todos los Exámenes\n";
        std::cout << "5. Consultar Exámenes por Curso\n";
        std::cout << "6. Volver al Menú Principal\n";
        std::cout << "Opción: ";
        std::cin >> opcion;
        std::cin.ignore();
        
        switch (opcion) {
            case 1:
                if (estaVaciaListaCursos(sistema->cursos)) {
                    std::cout << "Debe crear al menos un curso primero.\n";
                    break;
                }
                
                std::cout << "Nombre del curso: ";
                std::getline(std::cin, curso);
                
                if (!cursoExiste(sistema, curso)) {
                    std::cout << "Curso no encontrado.\n";
                    break;
                }
                
                if (buscarExamen(sistema->examenes, curso)) {
                    std::cout << "Ya existe un examen para este curso.\n";
                    break;
                }
                
                fecha = leerFecha("Fecha del examen (dd/mm/aaaa): ");
                if (!esFechaValida(fecha)) {
                    std::cout << "Fecha inválida.\n";
                    break;
                }
                
                {
                    TExamenPtr examen = crearExamen(curso, fecha);
                    agregarExamen(sistema->examenes, examen);
                    std::cout << "Examen agregado exitosamente.\n";
                }
                break;
                
            case 2:
                std::cout << "Nombre del curso: ";
                std::getline(std::cin, curso);
                if (TExamenPtr examen = buscarExamen(sistema->examenes, curso)) {
                    std::cout << "Fecha actual: " << fechaAString(obtenerFechaExamen(examen)) << "\n";
                    fecha = leerFecha("Nueva fecha (dd/mm/aaaa): ");
                    if (esFechaValida(fecha)) {
                        modificarFechaExamen(examen, fecha);
                        std::cout << "Fecha modificada exitosamente.\n";
                    } else {
                        std::cout << "Fecha inválida.\n";
                    }
                } else {
                    std::cout << "Examen no encontrado.\n";
                }
                break;
                
            case 3:
                std::cout << "Nombre del curso: ";
                std::getline(std::cin, curso);
                if (eliminarExamen(sistema->examenes, curso)) {
                    std::cout << "Examen eliminado exitosamente.\n";
                } else {
                    std::cout << "Examen no encontrado.\n";
                }
                break;
                
            case 4:
                mostrarExamenesCompletos(sistema);
                break;
                
            case 5:
                std::cout << "Nombre del curso: ";
                std::getline(std::cin, curso);
                if (cursoExiste(sistema, curso)) {
                    mostrarExamenesPorCurso(sistema->examenes, curso);
                } else {
                    std::cout << "Curso no encontrado.\n";
                }
                break;
        }
    } while (opcion != 6);
}

void menuInscripciones(TSistema* sistema) {
    int opcion;
    std::string documento, curso;
    
    do {
        std::cout << "\n=== GESTIÓN DE INSCRIPCIONES ===\n";
        std::cout << "1. Inscribir Estudiante a Curso\n";
        std::cout << "2. Inscribir Estudiante a Examen\n";
        std::cout << "3. Ver Todas las Inscripciones a Cursos\n";
        std::cout << "4. Ver Inscripciones de Estudiante\n";
        std::cout << "5. Ver Inscripciones de Curso\n";
        std::cout << "6. Ver Todas las Inscripciones a Exámenes\n";
        std::cout << "7. Ver Inscripciones a Exámenes de Estudiante\n";
        std::cout << "8. Ver Inscripciones a Exámenes de Curso\n";
        std::cout << "9. Volver al Menú Principal\n";
        std::cout << "Opción: ";
        std::cin >> opcion;
        std::cin.ignore();
        
        switch (opcion) {
            case 1:
                std::cout << "Documento del estudiante: ";
                std::getline(std::cin, documento);
                std::cout << "Nombre del curso: ";
                std::getline(std::cin, curso);
                
                if (!estudianteExiste(sistema, documento) || !cursoExiste(sistema, curso)) {
                    std::cout << "Estudiante o curso no encontrado.\n";
                    break;
                }
                
                if (estaInscrito(sistema->inscripciones, documento, curso)) {
                    std::cout << "El estudiante ya está inscrito en este curso.\n";
                } else {
                    TInscripcionPtr inscripcion = crearInscripcionCompleta(documento, curso);
                    agregarInscripcion(sistema->inscripciones, inscripcion);
                    std::cout << "Estudiante inscrito exitosamente.\n";
                }
                break;
                
            case 2:
                std::cout << "Documento del estudiante: ";
                std::getline(std::cin, documento);
                std::cout << "Nombre del curso: ";
                std::getline(std::cin, curso);
                
                if (!estudianteExiste(sistema, documento) || !cursoExiste(sistema, curso)) {
                    std::cout << "Estudiante o curso no encontrado.\n";
                    break;
                }
                
                if (!estaInscrito(sistema->inscripciones, documento, curso)) {
                    std::cout << "El estudiante debe estar inscrito en el curso primero.\n";
                    break;
                }
                
                if (!buscarExamen(sistema->examenes, curso)) {
                    std::cout << "No existe examen para este curso.\n";
                    break;
                }
                
                if (estaInscritoExamen(sistema->inscripcionesExamen, documento, curso)) {
                    std::cout << "El estudiante ya está inscrito en este examen.\n";
                } else {
                    TInscripcionExamenPtr inscripcion = crearInscripcionExamen(documento, curso);
                    agregarInscripcionExamen(sistema->inscripcionesExamen, inscripcion);
                    std::cout << "Estudiante inscrito al examen exitosamente.\n";
                }
                break;
                
            case 3:
                mostrarInscripcionesCursos(sistema->inscripciones);
                break;
                
            case 4:
                std::cout << "Documento del estudiante: ";
                std::getline(std::cin, documento);
                mostrarInscripcionesCursosEstudiante(sistema->inscripciones, documento);
                break;
                
            case 5:
                std::cout << "Nombre del curso: ";
                std::getline(std::cin, curso);
                mostrarInscripcionesCursoEspecifico(sistema->inscripciones, curso);
                break;
                
            case 6:
                mostrarInscripcionesExamenes(sistema->inscripcionesExamen);
                break;
                
            case 7:
                std::cout << "Documento del estudiante: ";
                std::getline(std::cin, documento);
                mostrarInscripcionesExamenesEstudiante(sistema->inscripcionesExamen, documento);
                break;
                
            case 8:
                std::cout << "Nombre del curso: ";
                std::getline(std::cin, curso);
                mostrarInscripcionesExamenesCurso(sistema->inscripcionesExamen, curso);
                break;
        }
    } while (opcion != 9);
}