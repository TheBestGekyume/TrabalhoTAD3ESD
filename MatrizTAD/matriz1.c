#include <stdio.h>
#include <stdlib.h>
#include "matriz1.h"

/* Função cria - Aloca e retorna uma matriz */
Matriz* matriz_cria(int linhas, int colunas) {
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

/* Função libera - Libera a memória de uma matriz */
void matriz_libera(Matriz* m) {
    if (!m) return;
    for (int i = 0; i < m->lin; i++) free(m->val[i]);
    free(m->val);
    free(m);
}

/* Função atribui - Atribui um valor à célula da matriz */
void matriz_atribui(Matriz* m, int linha, int coluna, int valor) {
    if (linha >= 0 && linha < m->lin && coluna >= 0 && coluna < m->col) 
        m->val[linha][coluna] = valor;
}

/* Função acessa - Retorna o valor da célula */
int matriz_acessa(const Matriz* m, int linha, int coluna) {
    if (linha >= 0 && linha < m->lin && coluna >= 0 && coluna < m->col)
        return m->val[linha][coluna];
    return 0;
}

/* Função acessa_safe - Retorna 1 (ok) ou 0 (falha); valor vai para *out */
int matriz_acessa_safe(const Matriz* m, int linha, int coluna, int* out) {
    if (!out) return 0;
    if (linha < 0 || linha >= m->lin || coluna < 0 || coluna >= m->col) return 0;
    *out = m->val[linha][coluna];
    return 1;
}

/* Função exibe - Exibe a matriz na tela */
void matriz_exibe(const Matriz* m) {
    if (!m) { printf("(matriz nula)\n"); return; }
    for (int i = 0; i < m->lin; i++) {
        for (int j = 0; j < m->col; j++) {
            printf("%4d", m->val[i][j]);
        }
        printf("\n");
    }
}

/* Função soma_linha - Retorna a soma de todos os elementos de uma linha */
int matriz_soma_linha(const Matriz* m, int linha, long long* soma_out) {
    if (!m || !soma_out) return 0;
    if (linha < 0 || linha >= m->lin) return 0;
    long long s = 0;
    for (int j = 0; j < m->col; j++) s += m->val[linha][j];
    *soma_out = s;
    return 1;
}

/* Função soma_coluna - Retorna a soma de todos os elementos de uma coluna */
int matriz_soma_coluna(const Matriz* m, int coluna, long long* soma_out) {
    if (!m || !soma_out) return 0;
    if (coluna < 0 || coluna >= m->col) return 0;
    long long s = 0;
    for (int i = 0; i < m->lin; i++) s += m->val[i][coluna];
    *soma_out = s;
    return 1;
}

/* Função soma_matrizes - Retorna a soma de duas matrizes (A + B) */
Matriz* matriz_soma_matrizes(const Matriz* A, const Matriz* B) {
    if (!A || !B) return NULL;
    if (A->lin != B->lin || A->col != B->col) return NULL;

    Matriz* R = matriz_cria(A->lin, A->col);
    if (!R) return NULL;

    for (int i = 0; i < A->lin; i++) {
        for (int j = 0; j < A->col; j++) {
            R->val[i][j] = A->val[i][j] + B->val[i][j];
        }
    }
    return R;
}
