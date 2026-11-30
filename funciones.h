#include <stdio.h>
#include <string.h>

struct Libro {
    int id;
    char titulo[100];
    char autor[50];
    int anio;
    char estado[15];
};

void limpiarBuffer();
int buscarPorId(struct Libro biblioteca[], int cantidad, int id);
void registrarLibro(struct Libro biblioteca[], int *cantidad);
void mostrarLibros(struct Libro biblioteca[], int cantidad);
void buscarLibro(struct Libro biblioteca[], int cantidad);
void actualizarEstado(struct Libro biblioteca[], int cantidad);
void eliminarLibro(struct Libro biblioteca[], int *cantidad);