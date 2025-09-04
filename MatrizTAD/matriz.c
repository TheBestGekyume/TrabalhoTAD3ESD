#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include "matriz.h"

struct matriz {
    int lin;
    int col;
    int **val; // val[lin][col]
};

static int dentro(const Matriz* m, int i, int j) {
    return (m && i >= 0 && i < m->lin && j >= 0 && j < m->col);
}

Matriz* criaMatriz(int linhas, int colunas) {
    if (linhas <= 0 || colunas <= 0) return NULL;

    Matriz* m = (Matriz*) malloc(sizeof(Matriz));
    if (!m) return NULL;

    m->lin = linhas;
    m->col = colunas;

    m->val = (int**) malloc(linhas * sizeof(int*));
    if (!m->val) { free(m); return NULL; }

    for (int i = 0; i < linhas; i++) {
        m->val[i] = (int*) calloc(colunas, sizeof(int));
        if (!m->val[i]) {
            for (int k = 0; k < i; k++) free(m->val[k]);
            free(m->val);
            free(m);
            return NULL;
        }
    }
    return m;
}

void liberaMatriz(Matriz* m) {
    if (!m) return;
    for (int i = 0; i < m->lin; i++) free(m->val[i]);
    free(m->val);
    free(m);
}

int linhasMatriz(const Matriz* m) { return m ? m->lin : 0; }
int colunasMatriz(const Matriz* m) { return m ? m->col : 0; }

void atribuiMatriz(Matriz* m, int linha, int coluna, int valor) {
    if (dentro(m, linha, coluna)) m->val[linha][coluna] = valor;
}

int acessaMatriz(const Matriz* m, int linha, int coluna) {
    if (dentro(m, linha, coluna)) return m->val[linha][coluna];
    return 0; // convenção simples
}

int acessaMatrizSafe(const Matriz* m, int linha, int coluna, int* out) {
    if (!out) return 0;
    if (!dentro(m, linha, coluna)) return 0;
    *out = m->val[linha][coluna];
    return 1;
}

void imprimeMatriz(const Matriz* m) {
    if (!m) { printf("(matriz nula)\n"); return; }
    for (int i = 0; i < m->lin; i++) {
        for (int j = 0; j < m->col; j++) {
            printf("%4d", m->val[i][j]);
        }
        printf("\n");
    }
}


int somaLinhaMatriz(const Matriz* m, int linha, long long* soma_out) {
    if (!m || !soma_out) return 0;
    if (linha < 0 || linha >= m->lin) return 0;
    long long s = 0;
    for (int j = 0; j < m->col; j++) s += m->val[linha][j];
    *soma_out = s;
    return 1;
}

int somaColunaMatriz(const Matriz* m, int coluna, long long* soma_out) {
    if (!m || !soma_out) return 0;
    if (coluna < 0 || coluna >= m->col) return 0;
    long long s = 0;
    for (int i = 0; i < m->lin; i++) s += m->val[i][coluna];
    *soma_out = s;
    return 1;
}

Matriz* somaMatrizes(const Matriz* A, const Matriz* B) {
    if (!A || !B) return NULL;
    if (A->lin != B->lin || A->col != B->col) return NULL;

    Matriz* R = criaMatriz(A->lin, A->col);
    if (!R) return NULL;

    for (int i = 0; i < A->lin; i++) {
        for (int j = 0; j < A->col; j++) {
            R->val[i][j] = A->val[i][j] + B->val[i][j];
        }
    }
    return R;
}

void preencher_uso(Matriz* m) {
    srand(time(NULL));
    for (int i = 0; i < linhasMatriz(m); i++) {
        for (int j = 0; j < colunasMatriz(m); j++) {
            atribuiMatriz(m, i, j, rand() % 101); // 0 a 20 usos
        }
    }
}

// a) média de uso em determinada hora
int mediaHora(const Matriz* m, int hora) {
    int col = hora - 8; // converter hora real para índice (8h -> 0, 21h -> 13)
    long long soma = 0;
    if (!somaColunaMatriz(m, col, &soma)) return 0;
    return (int) (double)soma / linhasMatriz(m);
}

// b) total de uso em determinado dia
long long totalDia(const Matriz* m, int dia) {
    long long soma = 0;
    if (!somaLinhaMatriz(m, dia, &soma)) return 0;
    return soma;
}

// c) encontra maior uso e retorna dia/hora/valor
void maiorUso(const Matriz* m, int* dia_out, int* hora_out, int* valor_out) {
    int maxDia = 0, maxHora = 0, maxVal = -1;
    for (int i = 0; i < linhasMatriz(m); i++) {
        for (int j = 0; j < colunasMatriz(m); j++) {
            int val = acessaMatriz(m, i, j);
            if (val > maxVal) {
                maxVal = val;
                maxDia = i;
                maxHora = j;
            }
        }
    }
    if (dia_out) *dia_out = maxDia;
    if (hora_out) *hora_out = maxHora + 8; // converte índice para hora real
    if (valor_out) *valor_out = maxVal;
}
