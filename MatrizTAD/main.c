#include <stdio.h>
#include "matriz.h"

int main() {
    Matriz* M = criaMatriz(7, 14);
    preencher_uso(M);

    printf("Matriz de usos (dias x horas):\n");
    imprimeMatriz(M);

    // a) média em uma hora
    int hora;
    printf("\nDigite a hora (8 a 21): ");
    scanf("%d", &hora);
    printf("Média de uso às %dh: %d\n", hora, mediaHora(M, hora));

    // b) total em um dia
    int dia;
    printf("\nDigite o dia (0=Dom, 6=Sab): ");
    scanf("%d", &dia);
    printf("Total de uso no dia %d: %lld\n", dia, totalDia(M, dia));

    // c) maior uso
    int maxDia, maxHora, maxVal;
    maiorUso(M, &maxDia, &maxHora, &maxVal);
    printf("Maior uso: %d ocorrências no dia %d às %dh\n",
           maxVal, maxDia, maxHora);

    liberaMatriz(M);
    return 0;
}
