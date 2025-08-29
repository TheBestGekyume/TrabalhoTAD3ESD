/* Tipo exportado */
/* cria uma medida de comprimento como m e cm*/
typedef struct altura Altura;

/* Funções exportadas */
/* Função cria - Aloca e retorna uma altura (m e cm) */
Altura* alt_cria(int m, int cm);

int converteParacm(Altura * p);

/* Função libera - Libera a memória de uma altura previamente criado */
void alt_libera(Altura* h);

/* Função acessa - Retorna os valores das coordenadas de um ponto */
void alt_acessa(Altura* h, int* x, int* y);

/* Função atribui - Atribui novos valores às coordenadas de um ponto */
void alt_atribui(Altura* h, int m, int cm);

/* Função exibe -Escreve na tela o ponto no formato m,cm/
void alt_exibe(Altura* h);

/* Função getPonto - Retorna uma string com os valores da altura m,cm*/
char* alt_getAltura(Altura* h);

/* função compara -1:se o h1 < h2, 0 se h1 == h2, +1 se o h1 > h2  */
int alt_compara(Altura*h1, Altura*h2);

//diferença: recebe duas alturas e retorna uma altura com a diferença absoluta entre elas

Altura* alt_diferenca(Altura* h1, Altura* h2);

Altura* alt_soma(Altura* h1, Altura* h2);



