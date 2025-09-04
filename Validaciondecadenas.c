#include <stdio.h>
#include <string.h>

// Función para validar L₁ = 0⁺ ∪ 11⁺
int validarL1(const char *cadena) {
    int longitud = strlen(cadena);
    if (longitud == 0) return 0; // Cadena vacía no es válida

    int todosCeros = 1; // 1 = verdadero, 0 = falso
    int todosUnos = 1;

    // Verificar si todos los caracteres son '0' o todos son '1'
    for (int i = 0; i < longitud; i++) {
        if (cadena[i] != '0') todosCeros = 0;
        if (cadena[i] != '1') todosUnos = 0;
    }

    // Aceptar si:
    // - Todos son '0' y la longitud es ≥ 1, O
    // - Todos son '1' y la longitud es ≥ 2
    return (todosCeros && longitud >= 1) || (todosUnos && longitud >= 2);
}

// Función para validar L₂ = 0 1 0*
int validarL2(const char *cadena) {
    int longitud = strlen(cadena);
    if (longitud < 2) return 0; // Necesita al menos 2 caracteres: '0' y '1'

    int contadorUnos = 0;
    int tieneCeroAntesDelUno = 0; // 0 = falso, 1 = verdadero

    for (int i = 0; i < longitud; i++) {
        if (cadena[i] == '1') {
            contadorUnos++;
            if (i > 0 && cadena[i-1] == '0') {
                tieneCeroAntesDelUno = 1; // Hay un '0' antes del '1'
            }
        }
    }

    // Aceptar si hay exactamente un '1' y al menos un '0' antes de él
    return (contadorUnos == 1) && tieneCeroAntesDelUno;
}

// Función para validar L₃ = 000 ∪ 1*
int validarL3(const char *cadena) {
    // Caso especial: "000"
    if (strcmp(cadena, "000") == 0) return 1;

    // Verificar si todos los caracteres son '1'
    for (int i = 0; i < strlen(cadena); i++) {
        if (cadena[i] != '1') return 0;
    }

    return 1; // Todos son '1' (incluye cadena vacía, pero fgets no la captura)
}

int main() {
    int opcion;
    char cadena[100];

    // Leer opción de lenguaje
    printf("Seleccione el lenguaje (1, 2 o 3): ");
    scanf("%d", &opcion);
    getchar(); // Limpiar el buffer del teclado (para evitar problemas con fgets)

    // Leer cadena
    printf("Ingrese una cadena sobre {0,1}: ");
    fgets(cadena, sizeof(cadena), stdin);
    cadena[strcspn(cadena, "\n")] = '\0'; // Eliminar el salto de línea

    // Validar que la cadena solo contenga '0' y '1'
    for (int i = 0; i < strlen(cadena); i++) {
        if (cadena[i] != '0' && cadena[i] != '1') {
            printf("RECHAZADA (la cadena contiene símbolos no permitidos)\n");
            return 0;
        }
    }

    // Validar según el lenguaje seleccionado
    switch (opcion) {
        case 1:
            if (validarL1(cadena)) {
                printf("ACEPTADA\n");
            } else {
                printf("RECHAZADA\n");
            }
            break;

        case 2:
            if (validarL2(cadena)) {
                printf("ACEPTADA\n");
            } else {
                printf("RECHAZADA\n");
            }
            break;

        case 3:
            if (validarL3(cadena)) {
                printf("ACEPTADA\n");
            } else {
                printf("RECHAZADA\n");
            }
            break;

        default:
            printf("Opción de lenguaje no válida.\n");
    }

    return 0;
}
