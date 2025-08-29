#ifndef MATRIZ1_H
#define MATRIZ1_H

/* Definição completa da estrutura Matriz */
typedef struct matriz {
    int lin;
    int col;
    int **val; // A matriz é uma matriz bidimensional
} Matriz;

/* Funções exportadas */

/* Função cria - Aloca e retorna uma matriz com um número específico de linhas e colunas */
Matriz* matriz_cria(int linhas, int colunas);

/* Função libera - Libera a memória de uma matriz previamente criada */
void matriz_libera(Matriz* m);

/* Função atribui - Atribui um valor a uma posição específica na matriz */
void matriz_atribui(Matriz* m, int linha, int coluna, int valor);

/* Função acessa - Retorna o valor de uma posição específica na matriz */
int matriz_acessa(const Matriz* m, int linha, int coluna);

/* Função acessa segura - Retorna 1 se sucesso e 0 se falha, o valor vai para *out */
int matriz_acessa_safe(const Matriz* m, int linha, int coluna, int* out);

/* Função exibe - Exibe a matriz na tela */
void matriz_exibe(const Matriz* m);

/* Função soma_linha - Retorna a soma de todos os elementos de uma linha */
int matriz_soma_linha(const Matriz* m, int linha, long long* soma_out);

/* Função soma_coluna - Retorna a soma de todos os elementos de uma coluna */
int matriz_soma_coluna(const Matriz* m, int coluna, long long* soma_out);

/* Função soma_matrizes - Retorna a soma de duas matrizes (A + B) */
Matriz* matriz_soma_matrizes(const Matriz* A, const Matriz* B);

#endif // MATRIZ1_H
