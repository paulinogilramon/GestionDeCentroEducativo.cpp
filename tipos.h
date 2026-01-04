#ifndef TIPOS_H
#define TIPOS_H

#include <string>

// Forward declarations
struct Materia;
struct Asignatura;
struct Docente;
struct Curso;
struct Estudiante;
struct Examen;
struct Inscripcion;
struct InscripcionExamen;
struct InscripcionDocente;

// Tipos opacos de datos
typedef struct Materia* TMateriaPtr;
typedef struct Asignatura* TAsignaturaPtr;
typedef struct Docente* TDocentePtr;
typedef struct Curso* TCursoPtr;
typedef struct Estudiante* TEstudiantePtr;
typedef struct Examen* TExamenPtr;

// Nodos para listas encadenadas
struct NodoMateria {
    TMateriaPtr materia;
    struct NodoMateria* siguiente;
};
typedef struct NodoMateria* TNodoMateriaPtr;

struct NodoAsignatura {
    TAsignaturaPtr asignatura;
    struct NodoAsignatura* siguiente;
};
typedef struct NodoAsignatura* TNodoAsignaturaPtr;

struct NodoDocente {
    TDocentePtr docente;
    struct NodoDocente* siguiente;
};
typedef struct NodoDocente* TNodoDocentePtr;

struct NodoCurso {
    TCursoPtr curso;
    struct NodoCurso* siguiente;
};
typedef struct NodoCurso* TNodoCursoPtr;

struct NodoEstudiante {
    TEstudiantePtr estudiante;
    struct NodoEstudiante* siguiente;
};
typedef struct NodoEstudiante* TNodoEstudiantePtr;

struct NodoExamen {
    TExamenPtr examen;
    struct NodoExamen* siguiente;
};
typedef struct NodoExamen* TNodoExamenPtr;

// Listas
struct ListaMaterias {
    TNodoMateriaPtr primero;
};
typedef struct ListaMaterias* TListaMateriasPtr;

struct ListaAsignaturas {
    TNodoAsignaturaPtr primero;
};
typedef struct ListaAsignaturas* TListaAsignaturasPtr;

struct ListaDocentes {
    TNodoDocentePtr primero;
};
typedef struct ListaDocentes* TListaDocentesPtr;

struct ListaCursos {
    TNodoCursoPtr primero;
};
typedef struct ListaCursos* TListaCursosPtr;

struct ListaEstudiantes {
    TNodoEstudiantePtr primero;
};
typedef struct ListaEstudiantes* TListaEstudiantesPtr;

struct ListaExamenes {
    TNodoExamenPtr primero;
};
typedef struct ListaExamenes* TListaExamenesPtr;

// Fecha
typedef struct {
    int dia;
    int mes;
    int anio;
} TFecha;

// Estado del curso
typedef enum {
    PENDIENTE,
    EN_CURSO,
    FINALIZADO
} TEstadoCurso;

// Estado de inscripción
typedef enum {
    CURSANDO,
    APROBADA,
    REPROBADA,
    EXAMEN
} TEstadoInscripcion;

// Inscripción de estudiante a curso
typedef struct Inscripcion* TInscripcionPtr;

struct NodoInscripcion {
    TInscripcionPtr inscripcion;
    struct NodoInscripcion* siguiente;
};
typedef struct NodoInscripcion* TNodoInscripcionPtr;

struct ListaInscripciones {
    TNodoInscripcionPtr primero;
};
typedef struct ListaInscripciones* TListaInscripcionesPtr;

// Inscripción de estudiante a examen
typedef struct InscripcionExamen* TInscripcionExamenPtr;

struct NodoInscripcionExamen {
    TInscripcionExamenPtr inscripcion;
    struct NodoInscripcionExamen* siguiente;
};
typedef struct NodoInscripcionExamen* TNodoInscripcionExamenPtr;

struct ListaInscripcionesExamen {
    TNodoInscripcionExamenPtr primero;
};
typedef struct ListaInscripcionesExamen* TListaInscripcionesExamenPtr;

// Inscripción de docente a curso
typedef struct InscripcionDocente* TInscripcionDocentePtr;

struct NodoInscripcionDocente {
    TInscripcionDocentePtr inscripcion;
    struct NodoInscripcionDocente* siguiente;
};
typedef struct NodoInscripcionDocente* TNodoInscripcionDocentePtr;

struct ListaInscripcionesDocente {
    TNodoInscripcionDocentePtr primero;
};
typedef struct ListaInscripcionesDocente* TListaInscripcionesDocentePtr;

// Sistema principal
typedef struct {
    TListaMateriasPtr materias;
    TListaAsignaturasPtr asignaturas;
    TListaDocentesPtr docentes;
    TListaCursosPtr cursos;
    TListaEstudiantesPtr estudiantes;
    TListaInscripcionesPtr inscripciones;
    TListaExamenesPtr examenes;
    TListaInscripcionesExamenPtr inscripcionesExamen;
    TListaInscripcionesDocentePtr inscripcionesDocente;
} TSistema;

#endif