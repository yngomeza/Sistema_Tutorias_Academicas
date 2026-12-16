# Sistema de Gestión de Tutorías Académicas

## 1. Nombre y descripción del proyecto

**Sistema de Gestión de Tutorías Académicas**

Proyecto desarrollado en C++ que busca facilitar la organización y administración de tutorías académicas. Permitirá gestionar estudiantes y tutores, programar sesiones de tutoría, registrar seguimientos académicos y realizar consultas y reportes.

El sistema utilizará programación orientada a objetos y archivos de texto para almacenar y recuperar la información.

## 2. Integrantes del equipo y usuarios de GitHub

| Integrante | Usuario de GitHub |
|---|---|
| Rodrigo | `@rodrigoLLC` |
| Jaasiel | `@JaasielG30` |
| Yamilé | `@yngomeza` |

*Nota: Reemplazar los usuarios de ejemplo por los nombres de usuario reales de GitHub.*

## 3. Enlace al informe colaborativo en Google Docs

[Informe del proyecto - Google Docs](https://docs.google.com/document/d/1GAkBZ1U6LOXK-RzYpyQTafPP7BmhgwZr2VjVftPgU7o/edit?usp=sharing)

## 4. Problema abordado y solución implementada

### Problema abordado

La organización de las tutorías académicas requiere administrar información de estudiantes, tutores, horarios y sesiones. Cuando estos datos se registran de manera desorganizada, resulta complicado consultar las sesiones programadas, conocer el historial de tutorías y conservar las observaciones de cada encuentro.

### Solución propuesta

Se desarrollará una aplicación de consola en C++ que centralice la gestión de estudiantes, tutores y sesiones de tutoría.

El sistema permitirá registrar y administrar la información, asignar estudiantes y tutores a las sesiones, registrar seguimientos académicos y generar reportes. Los datos se conservarán mediante archivos de texto.

## 5. Requisitos de compilación y ejecución

Para compilar y ejecutar el proyecto se necesitará:

- Un compilador compatible con C++, como GCC (g++).
- Compatibilidad con el estándar de C++ seleccionado por el equipo.
- Una terminal o consola de comandos.
- Git para obtener el código del repositorio.
- Un sistema operativo compatible con el compilador utilizado.

## 6. Instrucciones para compilar y ejecutar el programa

### 1. Clonar el repositorio

```bash
git clone URL_DEL_REPOSITORIO
```

### 2. Ingresar a la carpeta del proyecto

```bash
cd Sistema-Tutorias-Academicas
```

### 3. Compilar el programa

Ejemplo utilizando g++ y C++17:

```bash
g++ -std=c++17 src/main.cpp src/Persona.cpp src/Estudiante.cpp src/Tutor.cpp src/SesionTutoria.cpp src/Seguimiento.cpp src/ConsultasEstudiante.cpp src/ConsultasReportes.cpp -o sistema_tutorias
```

### 4. Ejecutar el programa

En Linux o macOS:

```bash
./sistema_tutorias
```

En Windows:

```bash
sistema_tutorias.exe
```

*Las instrucciones definitivas se actualizarán de acuerdo con la estructura y configuración final del código.*

## 7. Principales funcionalidades

### Gestión de estudiantes
- Registrar estudiantes.
- Listar estudiantes.
- Buscar estudiantes.
- Modificar información.
- Eliminar estudiantes.
- Ordenar registros.

### Gestión de tutores
- Registrar tutores.
- Listar tutores.
- Buscar tutores.
- Modificar información.
- Eliminar tutores.
- Ordenar registros.

### Gestión de tutorías
- Programar sesiones.
- Listar sesiones.
- Buscar sesiones.
- Modificar sesiones.
- Cancelar sesiones.
- Registrar seguimientos.
- Consultar seguimientos.

### Consultas y reportes
- Consultar historial de tutorías por estudiante.
- Consultar sesiones por tutor.
- Consultar sesiones por fecha.
- Generar reporte general.
- Generar reporte por estudiante.

## 8. Casos de prueba para demostrar el funcionamiento

**Estado del proyecto:** En desarrollo.

Los resultados de las pruebas se actualizarán conforme se implementen y ejecuten las funcionalidades.
