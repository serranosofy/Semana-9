#include <stdio.h>
#include "funciones.h"

int main() {
    struct Libro biblioteca[10];
    int cantidad = 0;
    int opcion;

    do {
        printf("\nGESTION DE BIBLIOTECA\n");
        printf("1. Registrar libro\n");
        printf("2. Mostrar lista de libros\n");
        printf("3. Buscar libro (por ID o titulo)\n");
        printf("4. Actualizar estado de un libro\n");
        printf("5. Eliminar libro\n");
        printf("6. Salir\n");
        printf("Seleccione una opcion: ");

        if (scanf("%d", &opcion) != 1) {
            printf("Error: Debe ingresar un numero del 1 al 6.\n");
            limpiarBuffer();
            opcion = 0;
            continue;
        }
        limpiarBuffer();

        switch (opcion) {
            case 1:
                registrarLibro(biblioteca, &cantidad);
                break;
            case 2:
                mostrarLibros(biblioteca, cantidad);
                break;
            case 3:
                buscarLibro(biblioteca, cantidad);
                break;
            case 4:
                actualizarEstado(biblioteca, cantidad);
                break;
            case 5:
                eliminarLibro(biblioteca, &cantidad);
                break;
            case 6:
                printf("Saliendo del sistema de biblioteca...\n");
                break;
            default:
                printf("Opcion invalida. Intente nuevamente.\n");
                break;
        }
    } while (opcion != 6);

    return 0;
}