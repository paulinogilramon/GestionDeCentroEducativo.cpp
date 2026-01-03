# Implementación del Comando SALIR

## Resumen de Cambios

Se ha implementado el comando SALIR según los requerimientos especificados:

### 1. Funcionalidad Principal
- **Sin cambios pendientes**: Cierra la aplicación directamente sin mostrar mensajes
- **Con cambios pendientes**: Pregunta al usuario si desea guardar antes de salir
- **Respuesta "sí"**: Ejecuta GUARDAR y luego sale
- **Respuesta "no"**: Sale sin guardar
- **Control de parámetros**: Funciona independientemente de los parámetros adicionales

### 2. Archivos Modificados

#### `comandos.cpp`
- **Variable global agregada**: `bool cambiosPendientes = false`
- **Función nueva**: `cmdSalir(TSistema* sistema, const std::vector<std::string>& params)`
- **Modificación en `ejecutarComando`**: Cambio de lógica directa a llamada de función
- **Marcado de cambios**: Todas las operaciones que modifican datos ahora marcan `cambiosPendientes = true`
- **Reset de cambios**: `cmdGuardar` resetea `cambiosPendientes = false` después de guardar exitosamente

#### `comandos.h`
- **Declaración agregada**: `void cmdSalir(TSistema* sistema, const std::vector<std::string>& params)`
- **Firma corregida**: `cmdGuardar` ahora acepta parámetros para consistencia

### 3. Operaciones que Marcan Cambios Pendientes

#### Comandos AGREGAR:
- Agregar Materia
- Agregar Asignatura  
- Agregar Docente
- Agregar Curso
- Agregar Estudiante
- Agregar Examen

#### Comandos MODIFICAR:
- Modificar Materia
- Modificar Asignatura
- Modificar Docente
- Modificar Curso
- Modificar Estudiante
- Modificar Examen

#### Comandos INSCRIBIR:
- Inscribir Estudiante a Curso
- Inscribir Estudiante a Examen
- Inscribir Docente a Curso

#### Comandos EVALUAR:
- Evaluar Curso
- Evaluar Examen

#### Comandos ELIMINAR:
- Eliminar Materia
- Eliminar Asignatura
- Eliminar Docente
- Eliminar Curso
- Eliminar Estudiante
- Eliminar Examen
- Eliminar Inscripciones

### 4. Comportamiento del Usuario

La función `cmdSalir` acepta las siguientes respuestas para guardar:
- "s", "si", "y", "yes" (en cualquier combinación de mayúsculas/minúsculas)

### 5. Mejoras Implementadas

- **Avisos consistentes**: Todos los comandos que modifican datos muestran "AVISO: Use GUARDAR para persistir los cambios"
- **Manejo robusto de entrada**: La función acepta múltiples formatos de respuesta del usuario
- **Limpieza de memoria**: Se llama a `finalizarSistema` antes de salir
- **Compatibilidad**: El comando funciona con cualquier cantidad de parámetros adicionales

### 6. Archivos de Prueba

- `test_salir.cpp`: Programa de prueba para verificar el funcionamiento del comando

## Uso

```
>> SALIR
```

Si hay cambios pendientes:
```
Hay cambios pendientes de guardar. ¿Desea guardar antes de salir? (s/n): 
```

Si no hay cambios pendientes, la aplicación se cierra directamente.

## Compilación

El código se compila sin errores y es compatible con el resto del sistema existente.