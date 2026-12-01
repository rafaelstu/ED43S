#include "Grafo.h"
#include <stdio.h>
#include <stdlib.h>

int main() {
  int eh_digrafo = 1;
  char nomes[9][30] = {"app mobile",             // 0
                       "loja web",               // 1
                       "marketplace",            // 2
                       "carrinho abandonado",    // 3
                       "validação de estoque",   // 4
                       "gateway de pagamento",   // 5
                       "análise antifraude",     // 6
                       "emissao de nota fiscal", // 7
                       "centro de expedição"};   // 8

  printf(
      "Criado grafo digrafo com 9 vertices, "
      "grau maximo de entrada 3, de saida 2 (usei o de saida),  ponderado.\n");
  Grafo *gr = cria_Grafo(9, 2, 1);
  // grau entrada é 3, grau saida é 2

  insereAresta(gr, 0, 4, eh_digrafo, 3);
  insereAresta(gr, 0, 5, eh_digrafo, 8);
  insereAresta(gr, 1, 5, eh_digrafo, 6);
  insereAresta(gr, 2, 5, eh_digrafo, 4);
  insereAresta(gr, 2, 6, eh_digrafo, 11);
  insereAresta(gr, 3, 6, eh_digrafo, 15);
  insereAresta(gr, 5, 7, eh_digrafo, 12);
  insereAresta(gr, 5, 8, eh_digrafo, 20);
  insereAresta(gr, 6, 8, eh_digrafo, 25);

  imprime_Grafo(gr, nomes);

  int vis[2];
  int chave = 8; // centro de expedição
  printf("\n\n.......\nSimulacao de busca em largura a partir do Vertice 0 "
         "- %s:\n",
         nomes[0]);
  buscaLargura_Grafo(gr, 0, vis, chave, nomes);

  libera_Grafo(gr);
  return 0;
}
