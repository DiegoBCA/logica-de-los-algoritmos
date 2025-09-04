/*
Diego Bedolla- 181439   
Matematicas Discretas
01/09/2025

Conjuntos:
Union (A∪B)
Interseccion (A∩B)
Diferencia (A-B)(B-A)
Diferencia simetrica (A-B ∪ B-A)
*/

#include <stdio.h>
#include <stdbool.h> //para poder usr True o false en el codigo

//usare funciones para que el main quede mas limpio

void mostrarConjunto(int conjunto[], int tamano){
    printf("{"); //mostrar la llave, solo visual
    for(int i=0; i<tamano; i++){ //recorrer el conjunto
        printf("%d", conjunto[i]); //imprime cada elemento
        if (i<tamano -1) printf(","); //imprime una coma, solo visual, mientras no sea el ultimo elemento
    }
    printf("}\n"); //muestra la llave, solo visual
}

// para verificar que no existan elementos repetidos en el conjunto y poder almacenar nuevos
bool elementoConjunto(int conjunto[], int tamano, int elemento){
    for(int i=0; i<tamano; i++){ //recorrer el conjunto
        if(conjunto[i]==elemento){ //si el elemento esta en el conjunto
            return true; //retorna true
        }
    }
    return false; //retorna false si no esta en el conjunto
}

void unionC(int conjuntoA[], int tamanoA, int conjuntoB[], int tamanoB, int *tamanoTotal, int conjuntoResultado[]){
    *tamanoTotal=0;
    for (int i = 0; i < tamanoA; i++){
        conjuntoResultado[(*tamanoTotal)++]=conjuntoA[i]; //agrega el elemento al conjunto resultado
    }
    for (int i = 0; i < tamanoB; i++){
        if(!elementoConjunto(conjuntoResultado, *tamanoTotal, conjuntoB[i])){ //si el elemento no esta en el conjunto resultado
            conjuntoResultado[(*tamanoTotal)++]=conjuntoB[i]; //agrega el elemento al conjunto resultado
        }
    }

}

void interseccionC(int conjuntoA[], int tamanoA, int conjuntoB[], int tamanoB, int *tamanoTotal, int conjuntoResultado[]){
    *tamanoTotal=0;
    for (int i = 0; i < tamanoA; i++){
        if(elementoConjunto(conjuntoB, tamanoB, conjuntoA[i])){ //si el elemento esta en el conjunto B
            conjuntoResultado[(*tamanoTotal)++]=conjuntoA[i]; //agrega el elemento al conjunto resultado
        }
    }
}

void diferenciaC (int conjuntoA[], int tamanoA, int conjuntoB[], int tamanoB, int *tamanoTotal, int conjuntoResultado[]){
    *tamanoTotal=0;
    for (int i = 0; i < tamanoA; i++){
        if(!elementoConjunto(conjuntoB, tamanoB, conjuntoA[i])){ //si el elemento no esta en el conjunto B
            conjuntoResultado[(*tamanoTotal)++]=conjuntoA[i]; //agrega el elemento al conjunto resultado
        }
    }
}

void diferenciaSimetricaC (int conjuntoA[], int tamanoA, int conjuntoB[], int tamanoB, int *tamanoTotal, int conjuntoResultado[]){
    int unionAB[50], tamanoUnionAB; //arreglo para la union de A y B, y su tamaño
    int interseccionAB[50], tamanoInterseccionAB; //areglo para la interseccion de A y B, y su tamaño
    unionC(conjuntoA, tamanoA, conjuntoB, tamanoB, &tamanoUnionAB, unionAB); //obtener el valor de la union
    interseccionC(conjuntoA, tamanoA, conjuntoB, tamanoB, &tamanoInterseccionAB, interseccionAB); // obtener el valor de la interseccion
    *tamanoTotal=0;
    for (int i = 0; i < tamanoA; i++){
        if(!elementoConjunto(interseccionAB, tamanoInterseccionAB, conjuntoA[i])){ //si el elemento no esta en la interseccion
            conjuntoResultado[(*tamanoTotal)++]=unionAB[i]; //agrega el elemento al conjunto resultado
        }
    }
}

int main(){
int conjuntoA[]= {1, 2, 3, 4, 5};; //dar los valores del conjunto
int conjuntoB[]= {4, 5, 6, 7, 8}; //valores conjunto B

int tamanoA= sizeof(conjuntoA)/sizeof(conjuntoA[0]); //obtener el tamaño del conjunto A
int tamanoB= sizeof(conjuntoB)/sizeof(conjuntoB[0]); //obtener el tamaño del conjunto B

int unionAB[50], tamanoUnionAB; //arreglo para la union de A y B, y su tamaño
int interseccionAB[50], tamanoInterseccionAB; //areglo para la interseccion de A y B, y su tamaño
int diferenciaAB[50], tamanoDiferenciaAB; //arreglo para la diferencia de A y B, y su tamaño
int diferenciaSimetricaAB[50], tamanoDiferenciaSimetricaAB; //arreglo para la diferencia simetrica de A y B, y su tamaño

printf("Conjunto A:");
mostrarConjunto(conjuntoA, tamanoA);

printf("\nConjunto B:");
mostrarConjunto(conjuntoB, tamanoB);

unionC(conjuntoA, tamanoA, conjuntoB, tamanoB, &tamanoUnionAB, unionAB); //obtener el valor de la union
printf("\nUnion de A y B:");
mostrarConjunto(unionAB, tamanoUnionAB);


interseccionC(conjuntoA, tamanoA, conjuntoB, tamanoB, &tamanoInterseccionAB, interseccionAB); // obtener el valor de la interseccion
printf("\nInterseccion de A y B:");
mostrarConjunto(interseccionAB, tamanoInterseccionAB);

diferenciaC(conjuntoA, tamanoA, conjuntoB, tamanoB, &tamanoDiferenciaAB, diferenciaAB); // obtener el valor de la diferencia
printf("\nDiferencia de A y B:");
mostrarConjunto(diferenciaAB, tamanoDiferenciaAB);

diferenciaSimetricaC(conjuntoA, tamanoA, conjuntoB, tamanoB, &tamanoDiferenciaSimetricaAB, diferenciaSimetricaAB); // obtener el valor de la diferencia simetrica
printf("\nDiferencia simetrica de A y B:");
mostrarConjunto(diferenciaSimetricaAB, tamanoDiferenciaSimetricaAB);
}