/*Gekyume Serna e Tallyson Pereira*/


#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include "matriz1.h"



/* Função para preencher a matriz com valores aleatórios entre 0 e 100 */
void preenche_uso(Matriz* m) {
    srand(time(NULL));

    for (int i = 0; i < m->lin; i++) {
        for (int j = 0; j < m->col; j++) {
            matriz_atribui(m, i, j, rand() % 101);
        }
    }
}

/* Função para calcular e exibir a média de uso em uma hora específica */
void mediaHora(const Matriz* m, int hora) {
    long long soma = 0;
    for (int i = 0; i < m->lin; i++) {
        soma += matriz_acessa(m, i, hora);
    }
    printf("Média de uso na hora %d: %.2f\n", hora + 8, soma / (float)m->lin);
}

/* Função para calcular e exibir o total de utilizações em um dia específico */
void totalDia(const Matriz* m, int dia) {
    long long soma = 0;
    for (int j = 0; j < m->col; j++) {
        soma += matriz_acessa(m, dia, j);
    }
    printf("Total de utilizações no dia %d: %lld\n", dia, soma);
}

/* Função para encontrar e exibir o dia e a hora com maior utilização */
void maiorUso(const Matriz* m) {
    int diaMaior = 0, horaMaior = 0;
    int maior = matriz_acessa(m, 0, 0);

    for (int i = 0; i < m->lin; i++) {
        for (int j = 0; j < m->col; j++) {
            int uso = matriz_acessa(m, i, j);
            if (uso > maior) {
                maior = uso;
                diaMaior = i;
                horaMaior = j;
            }
        }
    }
    printf("Maior uso: %d vezes no dia %d, hora %d\n", maior, diaMaior, horaMaior + 8);
}

int main() {
    // Cria a matriz 7x14
    Matriz* m = matriz_cria(7, 14);
    if (!m) {
        printf("Erro ao criar a matriz.\n");
        return 1;
    }

    // Preenche a matriz com valores aleatórios
    preenche_uso(m);

    // Exibe a matriz
    printf("Matriz de uso dos equipamentos:\n");
    matriz_exibe(m);

    // Exibe a média de utilização em uma hora específica
    mediaHora(m, 9 - 8); // Hora 9

    // Exibe o total de utilizações no dia 3 (quarta-feira)
    totalDia(m, 3);

    // Exibe o dia e a hora com maior utilização
    maiorUso(m);

    // Libera a memória alocada
    matriz_libera(m);

    return 0;
}
