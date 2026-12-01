#include "ArvoreAVL.h"
#include <stdio.h>
#include <stdlib.h>

int main() {
  NoArvAVL *avl;
  int res, i;
  // int N = 10, dados[10] = {50,25,10,5,7,3,30,20,8,15};
  // int N = 11, dados[11] = {50,25,10,5,5,7,3,30,20,8,15};
  int N = 5, dados[5] = {16, 5, 1, 8, 7};

  avl = cria_ArvAVL();
  printf("Inserindo dados: \n\n");
  for (i = 0; i < N; i++) {
    printf("\nInsere no %d: %d\n", i, dados[i]);
    res = insere_ArvAVL(avl, dados[i]);
  }
  printf("\n\n");

  printf("\nImpressao da arvore AVL - pre ordem:\n");
  preOrdem_ArvAVL(avl, -1);
  printf("\n\n");

  libera_ArvAVL(avl);

  return 0;
}
