#include <stdio.h>
#include <string.h>
#include "funciones.h"

void limpiarBuffer() {
    int c;
    while ((c = getchar()) != '\n' && c != EOF);
}

int buscarPorId(struct Libro biblioteca[], int cantidad, int id) {
    for (int i = 0; i < cantidad; i++) {
        if (biblioteca[i].id == id) {
            return i;
        }
    }
    return -1;
}

void registrarLibro(struct Libro biblioteca[], int *cantidad) {
    if (*cantidad >= 10) {
        printf("\nBiblioteca llena. No se pueden agregar mas de 10 libros.\n");
        return;
    }

    struct Libro nuevo;
    int idValido = 0;

    printf("\nRegistro de Libro #%d\n", *cantidad + 1);

    // Validar ID entero positivo y unico
    do {
        printf("Ingrese ID del libro (entero positivo): ");
        if (scanf("%d", &nuevo.id) != 1 || nuevo.id <= 0) {
            printf("Error: Debe ingresar un numero entero mayor a 0.\n");
            limpiarBuffer();
        } else if (buscarPorId(biblioteca, *cantidad, nuevo.id) != -1) {
            printf("Error: El ID %d ya existe. Ingrese un ID unico.\n", nuevo.id);
            limpiarBuffer();
        } else {
            idValido = 1;
            limpiarBuffer();
        }
    } while (!idValido);

    // Validar Titulo (no vacio, hasta 100 caracteres)
    do {
        printf("Ingrese titulo: ");
        fgets(nuevo.titulo, 100, stdin);
        nuevo.titulo[strcspn(nuevo.titulo, "\n")] = '\0';
        if (strlen(nuevo.titulo) == 0) {
            printf("Error: El titulo no puede estar vacio.\n");
        }
    } while (strlen(nuevo.titulo) == 0);

    // Validar Autor (no vacio, hasta 50 caracteres)
    do {
        printf("Ingrese autor: ");
        fgets(nuevo.autor, 50, stdin);
        nuevo.autor[strcspn(nuevo.autor, "\n")] = '\0';
        if (strlen(nuevo.autor) == 0) {
            printf("Error: El autor no puede estar vacio.\n");
        }
    } while (strlen(nuevo.autor) == 0);

    // Validar Anio de publicacion
    int anioValido = 0;
    do {
        printf("Ingrese anio de publicacion: ");
        if (scanf("%d", &nuevo.anio) != 1 || nuevo.anio <= 0 || nuevo.anio > 2026) {
            printf("Error: Ingrese un anio valido (1 - 2026).\n");
            limpiarBuffer();
        } else {
            anioValido = 1;
            limpiarBuffer();
        }
    } while (!anioValido);

    // Estado inicial por defecto
    strcpy(nuevo.estado, "Disponible");

    biblioteca[*cantidad] = nuevo;
    (*cantidad)++;
    printf("Libro registrado exitosamente con estado 'Disponible'.\n");
}

void mostrarLibros(struct Libro biblioteca[], int cantidad) {
    if (cantidad == 0) {
        printf("\nNo hay libros registrados en la biblioteca.\n");
        return;
    }

    printf("\n%-6s | %-30s | %-20s | %-6s | %-12s\n", "ID", "Titulo", "Autor", "Anio", "Estado");
    for (int i = 0; i < cantidad; i++) {
        printf("%-6d | %-30.30s | %-20.20s | %-6d | %-12s\n",
               biblioteca[i].id,
               biblioteca[i].titulo,
               biblioteca[i].autor,
               biblioteca[i].anio,
               biblioteca[i].estado);
    }
}

void buscarLibro(struct Libro biblioteca[], int cantidad) {
    if (cantidad == 0) {
        printf("\nNo hay libros registrados para buscar.\n");
        return;
    }

    int opcionBusqueda;
    printf("\nBuscar libro por:\n");
    printf("1. ID\n");
    printf("2. Titulo\n");
    printf("Seleccione una opcion: ");
    if (scanf("%d", &opcionBusqueda) != 1) {
        printf("Error: Entrada invalida.\n");
        limpiarBuffer();
        return;
    }
    limpiarBuffer();

    if (opcionBusqueda == 1) {
        int idBuscado;
        printf("Ingrese el ID a buscar: ");
        if (scanf("%d", &idBuscado) != 1) {
            printf("Error: ID invalido.\n");
            limpiarBuffer();
            return;
        }
        limpiarBuffer();

        int idx = buscarPorId(biblioteca, cantidad, idBuscado);
        if (idx != -1) {
            printf("\nLibro encontrado:\n");
            printf("ID: %d\n", biblioteca[idx].id);
            printf("Titulo: %s\n", biblioteca[idx].titulo);
            printf("Autor: %s\n", biblioteca[idx].autor);
            printf("Anio: %d\n", biblioteca[idx].anio);
            printf("Estado: %s\n", biblioteca[idx].estado);
        } else {
            printf("No se encontro ningun libro con el ID %d.\n", idBuscado);
        }
    } else if (opcionBusqueda == 2) {
        char tituloBuscado[100];
        printf("Ingrese el titulo exacto a buscar: ");
        fgets(tituloBuscado, 100, stdin);
        tituloBuscado[strcspn(tituloBuscado, "\n")] = '\0';

        int encontrado = 0;
        for (int i = 0; i < cantidad; i++) {
            if (strcmp(biblioteca[i].titulo, tituloBuscado) == 0) {
                printf("\nLibro encontrado:\n");
                printf("ID: %d\n", biblioteca[i].id);
                printf("Titulo: %s\n", biblioteca[i].titulo);
                printf("Autor: %s\n", biblioteca[i].autor);
                printf("Anio: %d\n", biblioteca[i].anio);
                printf("Estado: %s\n", biblioteca[i].estado);
                encontrado = 1;
            }
        }
        if (!encontrado) {
            printf("No se encontro ningun libro con ese titulo.\n");
        }
    } else {
        printf("Opcion de busqueda no valida.\n");
    }
}

void actualizarEstado(struct Libro biblioteca[], int cantidad) {
    if (cantidad == 0) {
        printf("\nNo hay libros registrados.\n");
        return;
    }

    int idBuscado;
    printf("\nIngrese el ID del libro para cambiar su estado: ");
    if (scanf("%d", &idBuscado) != 1) {
        printf("Error: ID invalido.\n");
        limpiarBuffer();
        return;
    }
    limpiarBuffer();

    int idx = buscarPorId(biblioteca, cantidad, idBuscado);
    if (idx == -1) {
        printf("Libro con ID %d no encontrado.\n", idBuscado);
        return;
    }

    if (strcmp(biblioteca[idx].estado, "Disponible") == 0) {
        strcpy(biblioteca[idx].estado, "Prestado");
    } else {
        strcpy(biblioteca[idx].estado, "Disponible");
    }

    printf("Estado actualizado: El libro '%s' ahora esta '%s'.\n", 
           biblioteca[idx].titulo, biblioteca[idx].estado);
}

void eliminarLibro(struct Libro biblioteca[], int *cantidad) {
    if (*cantidad == 0) {
        printf("\nNo hay libros registrados para eliminar.\n");
        return;
    }

    int idBuscado;
    printf("\nIngrese el ID del libro a eliminar: ");
    if (scanf("%d", &idBuscado) != 1) {
        printf("Error: ID invalido.\n");
        limpiarBuffer();
        return;
    }
    limpiarBuffer();

    int idx = buscarPorId(biblioteca, *cantidad, idBuscado);
    if (idx == -1) {
        printf("Libro con ID %d no encontrado.\n", idBuscado);
        return;
    }

    // Desplazamiento hacia la izquierda en el arreglo de estructuras
    for (int i = idx; i < (*cantidad - 1); i++) {
        biblioteca[i] = biblioteca[i + 1];
    }

    (*cantidad)--;
    printf("Libro con ID %d eliminado correctamente.\n", idBuscado);
}