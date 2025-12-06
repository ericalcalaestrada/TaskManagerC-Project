# Gestor de Tareas CLI (C)

Aplicación de consola (_Command Line Interface_ - CLI) desarrollada enteramente en lenguaje **C** para demostrar el uso de estructuras de datos fijas, manejo de memoria y persistencia de datos mediante lectura y escritura en archivos binarios.

El gestor permite a los usuarios administrar sus tareas pendientes con identificadores únicos y prioridades.

---

## Funcionalidades Principales

- **Agregar Tareas:** Permite al usuario ingresar una descripción y asignarle un nivel de prioridad (Alta, Media, Baja).
- **Listado de Tareas:** Muestra por separado las tareas **Pendientes** y **Completadas**.
- **Marcar como Completada:** Permite cambiar el estado de una tarea usando su ID único.
- **Persistencia de Datos:** Carga y guarda automáticamente las tareas en un archivo binario (`tasks.dat`) al iniciar y salir del programa, asegurando que el estado se mantenga entre sesiones.

---

## Habilidades Técnicas Demostradas

Este proyecto resalta el dominio de conceptos fundamentales de programación estructurada y de bajo nivel:

- **Estructuras de Datos (`struct`):** Uso de tipos de datos personalizados para modelar entidades complejas (`Task`).
- **Manejo de I/O de Archivos:** Implementación de lógica de persistencia utilizando las funciones `fopen`, `fread` y `fwrite` para manejar archivos binarios de forma eficiente.
- **Programación Estructurada:** Diseño modular con funciones claras y un bucle principal de control.

---

## Configuración y Ejecución

### 1. Requisitos

- Compilador de C (**GCC** o **MinGW**).

### 2. Compilación

Navega hasta el directorio raíz del proyecto (`TaskManagerC`) en tu terminal y compila el código fuente:

```
gcc task_manager.c -o task_manager

#### Solución de Codificación (¡Importante para Windows!)
Si utilizas la terminal de Windows (CMD o PowerShell), es probable que los caracteres especiales (como acentos ó, á, ñ) se muestren incorrectamente (├│, ├í).

Para asegurar la correcta visualización del menú y los mensajes del programa (en codificación UTF-8), es necesario cambiar la página de código de la terminal antes de ejecutar el programa.

Ejecuta el siguiente comando en tu terminal de Windows: chcp 65001

Ejecución
Una vez que la compilación y la configuración de codificación estén listas, ejecuta el programa con su nombre: task_manager
```
