#include <stdio.h>
#include <string.h>

#define MAX_PRODUCTOS 5
#define LARGO_NOMBRE 40

int buscar(char nombres[][LARGO_NOMBRE], int n, char nom[]) {
    for (int i = 0; i < n; i++)
        if (strcmp(nombres[i], nom) == 0) return i;
    return -1;
}

float leerFloatNoNeg(char mensaje[]) {
    float x;
    do {
        printf("%s", mensaje);
        scanf("%f", &x);
        if (x < 0) printf("No se permiten valores negativos.\n");
    } while (x < 0);
    return x;
}

int leerIntNoNeg(char mensaje[]) {
    int x;
    do {
        printf("%s", mensaje);
        scanf("%d", &x);
        if (x < 0) printf("No se permiten valores negativos.\n");
    } while (x < 0);
    return x;
}

float totalHoras(float horas[], int cant[], int n) {
    float t = 0;
    for (int i = 0; i < n; i++)
        t += horas[i] * cant[i];
    return t;
}

int totalRecursos(int rec[], int cant[], int n) {
    int t = 0;
    for (int i = 0; i < n; i++)
        t += rec[i] * cant[i];
    return t;
}

int main() {
    char nombres[MAX_PRODUCTOS][LARGO_NOMBRE];
    float horasU[MAX_PRODUCTOS];
    int recU[MAX_PRODUCTOS], cantPedida[MAX_PRODUCTOS];

    int n = 0, op;
    char nom[LARGO_NOMBRE];

    do {
        printf("\n=====================================\n");
        printf("      SISTEMA DE PRODUCCION\n");
        printf("=====================================\n");
        printf("1) Ingresar lista de productos\n");
        printf("2) Editar un producto\n");
        printf("3) Eliminar un producto\n");
        printf("4) Mostrar resumen de produccion\n");
        printf("5) Verificar capacidad de la fabrica\n");
        printf("0) Salir\n");
        printf("=====================================\n");
        printf("Elige una opcion: ");
        scanf("%d", &op);

        if (op < 0 || op > 5) {
            printf("Opcion no valida.\n");
            continue;
        }

        if (op == 1) {
            int cant;
            printf("Cuantos productos deseas registrar? (1 a %d): ", MAX_PRODUCTOS);
            scanf("%d", &cant);

            if (cant < 1 || cant > MAX_PRODUCTOS) {
                printf("Cantidad no valida.\n");
                continue;
            }

            n = cant;
            for (int i = 0; i < n; i++) {
                printf("\n--- Producto %d ---\n", i + 1);
                printf("Nombre del producto: ");
                scanf(" %39[^\n]", nombres[i]);
                horasU[i]      = leerFloatNoNeg("Horas por unidad (>= 0): ");
                recU[i]        = leerIntNoNeg("Recursos por unidad (>= 0): ");
                cantPedida[i]  = leerIntNoNeg("Cantidad pedida (>= 0): ");
            }
        }

        else if (op == 2) {
            if (n == 0) { printf("No hay productos registrados.\n"); continue; }

            printf("Ingresa el nombre del producto que deseas editar: ");
            scanf(" %39[^\n]", nom);

            int pos = buscar(nombres, n, nom);
            if (pos == -1) { printf("No se encontro el producto.\n"); continue; }

            printf("\nEditando producto: %s\n", nombres[pos]);

            printf("Nuevo nombre: ");
            scanf(" %39[^\n]", nombres[pos]);

            horasU[pos]     = leerFloatNoNeg("Nuevas horas por unidad (>= 0): ");
            recU[pos]       = leerIntNoNeg("Nuevos recursos por unidad (>= 0): ");
            cantPedida[pos] = leerIntNoNeg("Nueva cantidad pedida (>= 0): ");

            printf("Producto actualizado.\n");
        }

        else if (op == 3) {
            if (n == 0) { printf("No hay productos registrados.\n"); continue; }

            printf("Ingresa el nombre del producto a eliminar: ");
            scanf(" %39[^\n]", nom);

            int pos = buscar(nombres, n, nom);
            if (pos == -1) { printf("No se encontro ese producto.\n"); continue; }

            for (int i = pos; i < n - 1; i++) {
                strcpy(nombres[i], nombres[i + 1]);
                horasU[i]     = horasU[i + 1];
                recU[i]       = recU[i + 1];
                cantPedida[i] = cantPedida[i + 1];
            }
            n--;

            printf("Producto eliminado correctamente.\n");
        }

        else if (op == 4) {
            if (n == 0) { printf("No hay productos registrados.\n"); continue; }

            printf("\n=========== RESUMEN DE PRODUCCION ===========\n");
            printf("%-18s %-8s %-8s %-8s %-10s %-10s\n",
                   "Producto", "H/U", "R/U", "Cant", "H Tot", "R Tot");

            for (int i = 0; i < n; i++) {
                float h = horasU[i] * cantPedida[i];
                int   r = recU[i] * cantPedida[i];

                printf("%-18s %-8.2f %-8d %-8d %-10.2f %-10d\n",
                       nombres[i], horasU[i], recU[i],
                       cantPedida[i], h, r);
            }

            printf("---------------------------------------------\n");
            printf("Horas totales necesarias: %.2f\n", totalHoras(horasU, cantPedida, n));
            printf("Recursos totales necesarios: %d\n", totalRecursos(recU, cantPedida, n));
        }

        else if (op == 5) {
            if (n == 0) { printf("No hay productos registrados.\n"); continue; }

            float hNec = totalHoras(horasU, cantPedida, n);
            int   rNec = totalRecursos(recU, cantPedida, n);

            printf("\n--- DEMANDA A CUBRIR ---\n");
            printf("Horas necesarias: %.2f\n", hNec);
            printf("Recursos necesarios: %d\n", rNec);

            float hDisp = leerFloatNoNeg("Horas de produccion DISPONIBLES (>= 0): ");
            int   rDisp = leerIntNoNeg("Recursos DISPONIBLES (>= 0): ");

            printf("\n--- COMPARACION NECESARIO vs DISPONIBLE ---\n");
            printf("Horas necesarias: %.2f | Horas disponibles: %.2f\n", hNec, hDisp);
            printf("Recursos necesarios: %d | Recursos disponibles: %d\n", rNec, rDisp);

            if (hNec <= hDisp && rNec <= rDisp) {
                printf("La fabrica SI puede cumplir con la demanda.\n");
            } else {
                printf("La fabrica NO puede cumplir con la demanda.\n");
                if (hNec > hDisp)
                    printf("- Faltan %.2f horas de produccion.\n", hNec - hDisp);
                if (rNec > rDisp)
                    printf("- Faltan %d unidades de recursos.\n", rNec - rDisp);
            }
        }

    } while (op != 0);

    printf("Saliendo del sistema...\n");

    return 0;
}
