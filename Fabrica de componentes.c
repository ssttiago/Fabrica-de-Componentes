#include <stdio.h>

#define N 5

char  nombre[N][50];
int   cantidad[N], recurso[N];
float tiempo[N];
int   total = 0;

int iguales(char *a, char *b) {
    int i = 0;
    while (a[i] != '\0' && b[i] != '\0') {
        if (a[i] != b[i]) return 0;
        i++;
    }
    return a[i] == '\0' && b[i] == '\0';
}

void copiar(char *d, char *o) {
    int i = 0;
    while (o[i] != '\0') { d[i] = o[i]; i++; }
    d[i] = '\0';
}

int buscar(char *b) {
    int i;
    for (i = 0; i < total; i++)
        if (iguales(nombre[i], b)) return i;
    return -1;
}

void ingresar() {
    if (total >= N) { printf("Maximo %d productos.\n", N); return; }
    printf("Nombre: ");    scanf(" %49[^\n]", nombre[total]);
    if (buscar(nombre[total]) != -1) { printf("Ya existe.\n"); return; }
    printf("Cantidad: ");   scanf("%d", &cantidad[total]);
    printf("Tiempo/u: ");   scanf("%f", &tiempo[total]);
    printf("Recursos/u: "); scanf("%d", &recurso[total]);
    printf("Registrado: %s\n", nombre[total]);
    total++;
}

void mostrar() {
    int i;
    if (!total) { printf("Sin productos.\n"); return; }
    printf("\n%-20s %6s %8s %8s\n", "Nombre", "Cant", "Tiempo/u", "Recurs/u");
    printf("----------------------------------------------\n");
    for (i = 0; i < total; i++)
        printf("%-20s %6d %8.2f %8d\n", nombre[i], cantidad[i], tiempo[i], recurso[i]);
}

void editar() {
    char b[50]; int idx, op;
    printf("Nombre a editar: "); scanf(" %49[^\n]", b);
    idx = buscar(b);
    if (idx == -1) { printf("No encontrado.\n"); return; }
    printf("1-Nombre 2-Cantidad 3-Tiempo 4-Recursos: "); scanf("%d", &op);
    if      (op == 1) scanf(" %49[^\n]", nombre[idx]);
    else if (op == 2) scanf("%d", &cantidad[idx]);
    else if (op == 3) scanf("%f", &tiempo[idx]);
    else if (op == 4) scanf("%d", &recurso[idx]);
    printf("Actualizado.\n");
}

void eliminar() {
    char b[50]; int idx, i;
    printf("Nombre a eliminar: "); scanf(" %49[^\n]", b);
    idx = buscar(b);
    if (idx == -1) { printf("No encontrado.\n"); return; }
    for (i = idx; i < total - 1; i++) {
        copiar(nombre[i], nombre[i+1]);
        cantidad[i] = cantidad[i+1];
        tiempo[i]   = tiempo[i+1];
        recurso[i]  = recurso[i+1];
    }
    total--;
    printf("Eliminado.\n");
}

void calcular() {
    float td, tt = 0; int rd, rt = 0, i;
    if (!total) { printf("Sin productos.\n"); return; }
    printf("Tiempo disponible (h): "); scanf("%f", &td);
    printf("Recursos disponibles:  "); scanf("%d", &rd);
    for (i = 0; i < total; i++) {
        tt += tiempo[i] * cantidad[i];
        rt += recurso[i] * cantidad[i];
    }
    printf("\nTiempo requerido:    %.2f h\n", tt);
    printf("Recursos requeridos: %d\n", rt);
    if (tt <= td && rt <= rd)
        printf("La fabrica SI puede cumplir la demanda.\n");
    else {
        printf("La fabrica NO puede cumplir la demanda.\n");
        if (tt > td) printf("  Deficit tiempo:    %.2f h\n", tt - td);
        if (rt > rd) printf("  Deficit recursos:  %d\n",    rt - rd);
    }
}

int main() {
    int op;
    do {
        printf("\n1-Ingresar 2-Mostrar 3-Editar 4-Eliminar 5-Calcular 6-Salir\nOpcion: ");
        scanf("%d", &op);
        if      (op == 1) ingresar();
        else if (op == 2) mostrar();
        else if (op == 3) editar();
        else if (op == 4) eliminar();
        else if (op == 5) calcular();
    } while (op != 6);
    return 0;
}
