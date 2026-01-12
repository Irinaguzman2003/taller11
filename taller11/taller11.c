#include <stdio.h>
#include <string.h>

#define MAX_LIBROS 10
#define MAX_TITULO 100
#define MAX_AUTOR 50
#define MAX_ESTADO 20

typedef struct {
    int id;
    char titulo[MAX_TITULO];
    char autor[MAX_AUTOR];
    int anio;                 
    char estado[MAX_ESTADO];  
} Libro;

void limpiarSaltoLinea(char texto[]) {
    texto[strcspn(texto, "\n")] = '\0';
}

int idExiste(Libro libros[], int cantidad, int id) {
    for (int i = 0; i < cantidad; i++) {
        if (libros[i].id == id) return 1;
    }
    return 0;
}

int esEstadoValido(char estado[]) {
    if (strcmp(estado, "Disponible") == 0) return 1;
    if (strcmp(estado, "Prestado") == 0) return 1;
    return 0;
}

int buscarPorID(Libro libros[], int cantidad, int id) {
    for (int i = 0; i < cantidad; i++) {
        if (libros[i].id == id) return i;
    }
    return -1;
}

int buscarPorTitulo(Libro libros[], int cantidad, char tituloBuscar[]) {
    for (int i = 0; i < cantidad; i++) {
        if (strcmp(libros[i].titulo, tituloBuscar) == 0) return i;
    }
    return -1;
}

void mostrarInfoLibro(Libro libro) {
    printf("\nINFORMACION DEL LIBRO\n");
    printf("ID: %d\n", libro.id);
    printf("Titulo: %s\n", libro.titulo);
    printf("Autor: %s\n", libro.autor);
    printf("Año: %d\n", libro.anio);
    printf("Estado: %s\n", libro.estado);
}

void registrarLibro(Libro libros[], int *cantidad) {
    if (*cantidad >= MAX_LIBROS) {
        printf("\nNo se pueden agregar mas de %d libros\n", MAX_LIBROS);
        return;
    }

    Libro nuevo;

    printf("\nREGISTRAR LIBRO\n");

    printf("Ingrese ID (entero unico): ");
    scanf("%d", &nuevo.id);
    getchar();

    while (nuevo.id <= 0 || idExiste(libros, *cantidad, nuevo.id)) {
        if (nuevo.id <= 0) printf("ID invalido. Ingrese un ID positivo: ");
        else printf("Ese ID ya existe. Ingrese otro ID: ");
        scanf("%d", &nuevo.id);
        getchar();
    }

    printf("Titulo: ");
    fgets(nuevo.titulo, MAX_TITULO, stdin);
    limpiarSaltoLinea(nuevo.titulo);

    while (strlen(nuevo.titulo) == 0) {
        printf("Titulo invalido. Ingrese el titulo: ");
        fgets(nuevo.titulo, MAX_TITULO, stdin);
        limpiarSaltoLinea(nuevo.titulo);
    }

    printf("Autor: ");
    fgets(nuevo.autor, MAX_AUTOR, stdin);
    limpiarSaltoLinea(nuevo.autor);

    while (strlen(nuevo.autor) == 0) {
        printf("Autor invalido. Ingrese el autor: ");
        fgets(nuevo.autor, MAX_AUTOR, stdin);
        limpiarSaltoLinea(nuevo.autor);
    }

    printf("Año de publicacion: ");
    scanf("%d", &nuevo.anio);
    getchar();

    while (nuevo.anio < 0 || nuevo.anio > 2100) {
        printf("Año invalido. Ingrese un año entre 0 y 2100: ");
        scanf("%d", &nuevo.anio);
        getchar();
    }

    printf("Estado (Disponible/Prestado): ");
    fgets(nuevo.estado, MAX_ESTADO, stdin);
    limpiarSaltoLinea(nuevo.estado);

    while (!esEstadoValido(nuevo.estado)) {
        printf("Estado invalido. Escriba exactamente 'Disponible' o 'Prestado': ");
        fgets(nuevo.estado, MAX_ESTADO, stdin);
        limpiarSaltoLinea(nuevo.estado);
    }

    libros[*cantidad] = nuevo;
    (*cantidad)++;

    printf("\nLibro registrado exitosamente\n");
}

void mostrarTabla(Libro libros[], int cantidad) {
    if (cantidad == 0) {
        printf("\nNo hay libros registrados\n");
        return;
    }

    printf("\nLISTA COMPLETA DE LIBROS\n");
    printf("%-6s %-35s %-22s %-6s %-12s\n", "ID", "Titulo", "Autor", "Año", "Estado");
   
    for (int i = 0; i < cantidad; i++) {
        printf("%-6d %-35s %-22s %-6d %-12s\n",
               libros[i].id,
               libros[i].titulo,
               libros[i].autor,
               libros[i].anio,
               libros[i].estado);
    }
}

void buscarLibro(Libro libros[], int cantidad) {
    if (cantidad == 0) {
        printf("\nNo hay libros registrados\n");
        return;
    }

    int opcion;
    printf("\nBUSCAR LIBRO\n");
    printf("  1. Buscar por ID\n");
    printf("  2. Buscar por titulo (debe coincidir igual)\n");
    printf("Seleccione una opcion: ");
    scanf("%d", &opcion);
    getchar();

    if (opcion == 1) {
        int id;
        printf("Ingrese ID: ");
        scanf("%d", &id);
        getchar();

        int pos = buscarPorID(libros, cantidad, id);
        if (pos != -1) mostrarInfoLibro(libros[pos]);
        else printf("\nNo se encontro un libro con ID %d\n", id);

    } else if (opcion == 2) {
        char titulo[MAX_TITULO];
        printf("Ingrese titulo: ");
        fgets(titulo, MAX_TITULO, stdin);
        limpiarSaltoLinea(titulo);

        int pos = buscarPorTitulo(libros, cantidad, titulo);
        if (pos != -1) mostrarInfoLibro(libros[pos]);
        else printf("\nNo se encontro un libro con el titulo '%s'\n", titulo);

    } else {
        printf("\nOpcion invalida\n");
    }
}

void actualizarEstado(Libro libros[], int cantidad) {
    if (cantidad == 0) {
        printf("\nNo hay libros registrados\n");
        return;
    }

    int id;
    printf("\nACTUALIZAR ESTADO\n");
    printf("Ingrese el ID del libro: ");
    scanf("%d", &id);
    getchar();

    int pos = buscarPorID(libros, cantidad, id);
    if (pos == -1) {
        printf("\nNo existe un libro con ese ID\n");
        return;
    }

    if (strcmp(libros[pos].estado, "Disponible") == 0) {
        strcpy(libros[pos].estado, "Prestado");
    } else {
        strcpy(libros[pos].estado, "Disponible");
    }

    printf("\nEstado actualizado. Nuevo estado: %s\n", libros[pos].estado);
}

void eliminarLibro(Libro libros[], int *cantidad) {
    if (*cantidad == 0) {
        printf("\nNo hay libros registrados\n");
        return;
    }

    int id;
    printf("\nELIMINAR LIBRO\n");
    printf("Ingrese el ID del libro a eliminar: ");
    scanf("%d", &id);
    getchar();

    int pos = buscarPorID(libros, *cantidad, id);
    if (pos == -1) {
        printf("\nNo existe un libro con ese ID\n");
        return;
    }

    for (int i = pos; i < (*cantidad) - 1; i++) {
        libros[i] = libros[i + 1];
    }
    (*cantidad)--;

    printf("\nLibro eliminado exitosamente\n");
}

void mostrarMenu() {
    printf("\n\nSISTEMA DE BIBLIOTECA\n");
    printf("  1. Registrar libro\n");
    printf("  2. Mostrar lista completa (tabla)\n");
    printf("  3. Buscar libro (ID o titulo)\n");
    printf("  4. Actualizar estado (Disponible/Prestado)\n");
    printf("  5. Eliminar libro\n");
    printf("  6. Salir\n");
    printf("Seleccione una opcion: ");
}

int main() {
    Libro libros[MAX_LIBROS];
    int cantidad = 0;
    int opcion;

    printf("\nBIENVENIDO AL SISTEMA DE GESTION DE BIBLIOTECA\n");

    do {
        mostrarMenu();
        scanf("%d", &opcion);
        getchar();

        switch (opcion) {
            case 1: registrarLibro(libros, &cantidad); break;
            case 2: mostrarTabla(libros, cantidad); break;
            case 3: buscarLibro(libros, cantidad); break;
            case 4: actualizarEstado(libros, cantidad); break;
            case 5: eliminarLibro(libros, &cantidad); break;
            case 6: printf("\nGracias por usar el sistema\n\n"); break;
            default: printf("\nOpcion invalida. Elija del 1 al 6\n");
        }

    } while (opcion != 6);

    return 0;
}
