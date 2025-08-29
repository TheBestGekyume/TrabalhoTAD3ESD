#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include "matriz1.h"

void preenche_acessos(Matriz *m)
{
    srand(time(NULL));
    int linhas = linhasMatriz(m);
    int colunas = colunasMatriz(m);

    for (int i = 0; i < linhas; i++)
    {
        for (int j = 0; j < colunas; j++)
        {
            int uso = rand() % 51;
            atribuiMatriz(m, i, j, uso);
        }
    }
}

float mediaHorario(Matriz *m, int hora)
{
    if (hora < 0 || hora >= colunasMatriz(m))
    {
        return -1;
    }

    long long soma;
    if (somaColunaMatriz(m, hora, &soma))
    {
        return (float)soma / linhasMatriz(m);
    }
    return -1;
}

void maiorUso(Matriz *m, int *dia_max, int *hora_max)
{
    int max = -1;
    *dia_max = -1;
    *hora_max = -1;

    int linhas = linhasMatriz(m);
    int colunas = colunasMatriz(m);

    for (int i = 0; i < linhas; i++)
    {
        for (int j = 0; j < colunas; j++)
        {
            int valor = acessaMatriz(m, i, j);
            if (valor > max)
            {
                max = valor;
                *dia_max = i;
                *hora_max = j;
            }
        }
    }
}

char *nomeDia(int dia)
{
    char *dias[] = {"Domingo", "Segunda", "Terca", "Quarta", "Quinta", "Sexta", "Sabado"};
    if (dia >= 0 && dia <= 6)
    {
        return dias[dia];
    }
    return "Invalido";
}

int main()
{
    Matriz *uso_equipamentos = criaMatriz(7, 14);
    if (!uso_equipamentos)
    {
        printf("Erro ao criar matriz!!!\n");
        return 1;
    }

    preenche_acessos(uso_equipamentos);

    printf("Matriz de uso dos equipamentos (Dias x Horarios 8h-21h):\n");
    printf("           8h  9h 10h 11h 12h 13h 14h 15h 16h 17h 18h 19h 20h 21h\n");
    printf("--------------------------------------------------------------------------------\n");

    for (int i = 0; i < 7; i++)
    {
        printf("%s: ", nomeDia(i));
        if (i == 1 || i == 2 || i == 3 || i == 4 || i == 5)
            printf(" ");
        for (int j = 0; j < 14; j++)
        {
            printf("%4d", acessaMatriz(uso_equipamentos, i, j));
        }
        printf("\n");
    }
    printf("\n");

    printf("Media de uso por horario: \n");
    int horas_exemplo[] = {0, 3, 6, 9, 12};
    int num_exemplos = 5;

    for (int i = 0; i < num_exemplos; i++)
    {
        int hora = horas_exemplo[i];
        float media = mediaHorario(uso_equipamentos, hora);
        if (media >= 0)
        {
            printf("Media de uso as %dh: %.2f atualizacoes: \n", hora + 8, media);
        }
    }
    printf("\n");

    printf("Total de uso por dia: \n");
    for (int d = 0; d < 7; d++)
    {
        long long total;
        if (somaLinhaMatriz(uso_equipamentos, d, &total))
        {
            printf("Total de atualizacoes - %s: %lld\n", nomeDia(d), total);
        }
    }
    printf("\n");

    printf("Maior uso: \n");
    int dia_max, hora_max;
    maiorUso(uso_equipamentos, &dia_max, &hora_max);

    if (dia_max >= 0 && hora_max >= 0)
    {
        int valor_max = acessaMatriz(uso_equipamentos, dia_max, hora_max);
        printf("Maior uso encontrado: %d atualizacoes\n", valor_max);
        printf("Dia: %s\n", nomeDia(dia_max));
        printf("Horario: %dh\n", hora_max + 8);
    }
    printf("\n");

    liberaMatriz(uso_equipamentos);

    return 0;
}