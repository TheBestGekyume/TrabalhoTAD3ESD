#include "TAD_Altura.h"
#include <stdlib.h>
#include <stdio.h>
#include <math.h>
/* Implementação TAD: Altura (m,cm) */
/*definição do tipo exportado*/ 
struct altura {
   int m;
   int cm;
};

/*definição das funções exportadas*/ 
/* Função cria - Aloca e retorna uma altura m,cm */
Altura* alt_cria(int m, int cm){
   Altura* h = (Altura*) malloc(sizeof(Altura));
   if (h == NULL) {
      printf("Memória insuficiente!\n");
      exit(1);
   }
   h->m = m;
   h->cm = cm;
   return h;
}

int converteParacm(Altura * p){
    return p->m *100 + p->cm;
}

/* Função libera - Libera a memória de um ponto previamente criado */
void alt_libera(Altura* h) {
  free(h);
}

/* Função acessa - Retorna os valores das coordenadas de um ponto */
void alt_acessa(Altura* h, int* m, int* cm) {
  *m=h->m;
  *cm=h->cm;
}

/* Função atribui - Atribui novos valores às coordenadas de um ponto */
void alt_atribui(Altura* h, int m, int cm) {
  h->m=m;
  h->cm=cm;
}

/* Função getPonto - Retorna uma string com os valores do ponto formato(x,y)*/
char* alt_getAltura(Altura* h1) {
  char* h;
  int tam = sizeof(*h1)+ 3;
  h = (char*)malloc(tam);
  sprintf(h,"%d,%02d", h1->m, h1->cm);
  return h;

}

/* Função exibe -Escreve na tela o ponto no formato  (xxx.xx,yyy.yy)*/
void alt_exibe(Altura* h) {
  printf(" (%d,%02d) ",h->m,h->cm);
}

/* função compara -1:se o pt1 < pt2, 0 se pt1 == pt2, +1 se o pt1 > pt2  */
/* um ponto é menor do que o outro se estiver mais próximo da origem*/
int alt_compara(Altura*h1,Altura*h2){
    int m1, m2, cm1, cm2;
    alt_acessa(h1, &m1, &cm1);
    alt_acessa(h2, &m2, &cm2);

     if (m1 == m2){
        if(cm1 == cm2) return 0;
        if(cm1 > cm2) return 1;
        return -1;
     }else if(m1 > m2){
        return 1;
     }else{
        return -1;
     }
}

//diferença: recebe duas alturas e retorna uma altura com a diferença absoluta entre elas
Altura* alt_diferenca(Altura* h1, Altura* h2){
    int m1, cm1, m2, cm2, total1, total2, dif;

    alt_acessa(h1, &m1, &cm1);
    alt_acessa(h2, &m2, &cm2);
    total1 = converteParacm(h1);
    total2 = converteParacm(h2);

    dif = abs(total1 - total2);

    int mDiferenca = dif / 100;
    int cmDiferenca = dif % 100;

    return alt_cria(mDiferenca, cmDiferenca);
}

Altura* alt_soma(Altura* h1, Altura* h2){
    int h1Total = converteParacm(h1);
    int h2Total = converteParacm(h2);

    int h3Total = h1Total + h2Total;

    int m = h3Total / 100;
    int cm = h3Total % 100;

    return alt_cria(m, cm);
}


//copia: recebe uma altura e retorna uma nova altura com mesmos valores da recebida

Altura* alt_copia(Altura* h) {
    int m, cm;
    alt_acessa(h, &m, &cm);
    return alt_cria(m, cm);      
}

