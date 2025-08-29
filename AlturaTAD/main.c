/******************************************************************************

Welcome to GDB Online.
GDB online is an online compiler and debugger tool for C, C++, Python, Java, PHP, Ruby, Perl,
C#, OCaml, VB, Swift, Pascal, Fortran, Haskell, Objective-C, Assembly, HTML, CSS, JS, SQLite, Prolog.
Code, Compile, Run and Debug online from anywhere in world.

*******************************************************************************/
#include <stdio.h>
#include "TAD_Altura.h"
int main()
{
    Altura *h1,*h2,*h3,;
    h1=alt_cria(1,50);
    h2=alt_cria(1,50);
    h3=alt_diferenca(h1, h2);
    char* altura3 = alt_getAltura(h3);
    //printf("%s", altura3);
    
    char* altura4 = alt_getAltura(alt_soma(h1, h2));
    printf("%s", altura4);
    
    //printf("%d",alt_compara(h1,h2));

    return 0;
}
