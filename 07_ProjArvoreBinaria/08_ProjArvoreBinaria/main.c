#include "ArvoreBinaria.h"
#include <stdio.h>
#include <stdlib.h>


int main() {
  int N = 7, dados[7] = {7, 342, 199, 201, 310, 258, 274};

  NoArvBin *raiz = cria_ArvBin();

  int vazia = estaVazia_ArvBin(raiz);
  printf("Arvore vazia? %d", vazia);
  int i;
  for (i = 0; i < N; i++)
    insere_ArvBin(raiz, dados[i]);

  // vazia = estaVazia_ArvBin(raiz);
  // printf("\nArvore vazia? %d\n", vazia);

  // printf("Total nos: %d\n", totalNO_ArvBin(raiz));

  // printf("Impressao de arvore binaria em preOrdem: \n");
  printf(" achou %d", consulta_ArvBin(raiz, 274));

  libera_ArvBin(raiz);

  return 0;
}
