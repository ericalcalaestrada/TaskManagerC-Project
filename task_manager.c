#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Definición de la estructura de una Tarea
typedef struct {
    int id;
    char description[100];
    int priority; // 1 (Alta), 2 (Media), 3 (Baja)
    int is_completed; // 0 (Pendiente), 1 (Completada)
} Task;

// Almacenamiento (Usaremos un array de tamaño fijo para simplificar el manejo de memoria en C)
#define MAX_TASKS 100
Task tasks[MAX_TASKS]; 
int task_count = 0; // Contador de tareas actuales
const char* DATA_FILE = "tasks.dat"; // Nombre del archivo para guardar los datos

// Declaración de funciones (para que main pueda llamarlas)
void display_menu();
void add_task();
void list_tasks(int completed);
void mark_complete();
void save_tasks();
void load_tasks();

// ---------------------------------------------------------------------
// FUNCIÓN PRINCIPAL
// ---------------------------------------------------------------------
int main() {
    int choice;
    load_tasks(); // Cargar tareas al inicio

    do {
        display_menu();
        printf("\nSelecciona una opción: ");
        // Aseguramos que la entrada sea un entero
        if (scanf("%d", &choice) != 1) {
            printf("Entrada inválida. Por favor, ingresa un número.\n");
            // Limpiar el búfer de entrada para evitar un bucle infinito
            while (getchar() != '\n');
            choice = 0;
            continue;
        }

        switch (choice) {
            case 1: add_task(); break;
            case 2: list_tasks(0); break; // Listar pendientes
            case 3: list_tasks(1); break; // Listar completadas
            case 4: mark_complete(); break;
            case 5: 
                save_tasks(); // Guardar antes de salir
                printf("Saliendo del Gestor de Tareas. ¡Adiós!\n");
                break;
            default: printf("Opción no válida. Inténtalo de nuevo.\n");
        }
    } while (choice != 5);

    return 0;
}

// ---------------------------------------------------------------------
// FUNCIÓN DE UTILIDAD: Mostrar Menú
// ---------------------------------------------------------------------
void display_menu() {
    printf("\n--- GESTOR DE TAREAS CLI ---\n");
    printf("1. Agregar nueva tarea\n");
    printf("2. Mostrar tareas pendientes\n");
    printf("3. Mostrar tareas completadas\n");
    printf("4. Marcar tarea como completada\n");
    printf("5. Salir y Guardar\n");
}
// ---------------------------------------------------------------------
// MÉTODOS PENDIENTES DE IMPLEMENTACIÓN
// ---------------------------------------------------------------------

// 1. Agregar Tarea
void add_task() {
    if (task_count >= MAX_TASKS) {
        printf("ERROR: Límite de %d tareas alcanzado.\n", MAX_TASKS);
        return;
    }

    // Limpia el búfer de entrada después de scanf en main
    while (getchar() != '\n'); 

    printf("Ingresa la descripción de la tarea (máx 99 chars): ");
    if (fgets(tasks[task_count].description, 100, stdin) == NULL) {
        printf("Error de lectura.\n");
        return;
    }
    // Eliminar el salto de línea que fgets añade
    tasks[task_count].description[strcspn(tasks[task_count].description, "\n")] = 0; 
    
    printf("Prioridad (1:Alta, 2:Media, 3:Baja): ");
    // Asumimos que el usuario ingresa un número válido
    scanf("%d", &tasks[task_count].priority); 
    
    // Inicializar campos
    tasks[task_count].id = task_count + 1; // ID simple basado en el índice
    tasks[task_count].is_completed = 0;
    
    task_count++;
    printf("Tarea #%d agregada exitosamente.\n", tasks[task_count - 1].id);
}

// 2. Listar Tareas (por estado: 0=Pendiente, 1=Completada)
void list_tasks(int completed) {
    const char* status = completed ? "COMPLETADAS" : "PENDIENTES";
    printf("\n--- TAREAS %s ---\n", status);
    int found = 0;

    for (int i = 0; i < task_count; i++) {
        if (tasks[i].is_completed == completed) {
            printf("[ID %d] P%d: %s\n", 
                   tasks[i].id, 
                   tasks[i].priority, 
                   tasks[i].description);
            found = 1;
        }
    }

    if (!found) {
        printf("No hay tareas %s.\n", status);
    }
}

// 3. Marcar Tarea como Completada
void mark_complete() {
    int id_to_complete;
    printf("Ingresa el ID de la tarea a marcar como completada: ");
    if (scanf("%d", &id_to_complete) != 1) {
        printf("Entrada inválida.\n");
        while (getchar() != '\n');
        return;
    }

    // Buscar la tarea por ID
    for (int i = 0; i < task_count; i++) {
        if (tasks[i].id == id_to_complete) {
            tasks[i].is_completed = 1;
            printf("Tarea #%d marcada como completada.\n", id_to_complete);
            return;
        }
    }
    
    printf("Error: No se encontró la tarea con ID %d.\n", id_to_complete);
}

// 4. Persistencia: Guardar Tareas en un Archivo Binario
void save_tasks() {
    // 'wb' = write binary
    FILE *file = fopen(DATA_FILE, "wb"); 
    if (file == NULL) {
        perror("Error al abrir archivo para guardar");
        return;
    }
    
    // Escribir el número total de tareas
    fwrite(&task_count, sizeof(int), 1, file);
    
    // Escribir el array completo de tareas
    if (task_count > 0) {
        fwrite(tasks, sizeof(Task), task_count, file);
    }
    
    fclose(file);
    printf("✅ Tareas guardadas exitosamente en %s.\n", DATA_FILE);
}

// 5. Persistencia: Cargar Tareas desde un Archivo Binario
void load_tasks() {
    // 'rb' = read binary
    FILE *file = fopen(DATA_FILE, "rb"); 
    if (file == NULL) {
        // Archivo no existe o no se puede abrir, iniciamos con 0 tareas
        task_count = 0;
        return;
    }
    
    // Leer el número total de tareas
    fread(&task_count, sizeof(int), 1, file);
    
    // Leer el array completo de tareas
    if (task_count > 0) {
        fread(tasks, sizeof(Task), task_count, file);
    }
    
    fclose(file);
    printf("Cargadas %d tareas desde %s.\n", task_count, DATA_FILE);
}