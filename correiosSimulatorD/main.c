#include "Grafo.h"
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

int main() {
  // Um nome para cada cidade (NRO_CIDADES). A cidade 0 e a Agencia.
  char nomes[NRO_CIDADES][TAM_NOME] = {
      "Agencia",  "Curitiba", "Ponta Grossa",  "Cascavel",
      "Londrina", "Maringa",  "Foz do Iguacu", "Guarapuava"};
  int pai[NRO_CIDADES]; // resultado do Prim (malha economica)
  int opcao, cidade, atual = 0, destino = -1, entregas = 0, usouMalha = 0;
  float combustivel = COMBUSTIVEL_INICIAL, frete = 0, custo;

  srand(1); // mapa sempre igual (teste.txt); versao final: srand(time(NULL))

  Grafo *gr = cria_Grafo(NRO_CIDADES, NRO_CIDADES - 1, 1);
  geraMapa_Grafo(gr, ESTRADAS_EXTRAS);

  printf("\n========== CORREIOS SIMULATOR ==========\n");
  printf("Faca o maximo de entregas antes do combustivel acabar!\n");
  printf("- Cada estrada gasta o seu custo em combustivel.\n");
  printf("- Cada encomenda vem com uma rota sugerida (busca em largura: menos "
         "paradas).\n");
  printf("  Entregar paga o custo dessa rota. Achar um caminho mais barato da "
         "lucro.\n");
  printf("- %d%% de chance do destinatario estar ausente: sem frete.\n",
         CHANCE_AUSENTE);
  printf("- Depois de cada entrega o transito muda (novos custos).\n");
  printf("- Malha economica (custa %d): as estradas mais baratas que ligam "
         "todas\n",
         CUSTO_MALHA);
  printf("  as cidades (Prim) custam metade, ate o transito mudar.\n");
  printf("- Se o combustivel ficar negativo, fim de jogo.\n");

  do {
    if (destino == -1) { // nova encomenda, para uma cidade diferente da atual
      do {
        destino = rand() % NRO_CIDADES;
      } while (destino == atual);
      printf("\nnova encomenda para %s! rota sugerida:\n", nomes[destino]);
      frete = buscaLargura_Grafo(gr, atual, destino, nomes);
    }

    printf("\nCombustivel: %.1f | Local: %s | Entregas: %d\n", combustivel,
           nomes[atual], entregas);
    printf("Encomenda: %s (frete %.1f) | Malha: %s\n", nomes[destino], frete,
           usouMalha ? "ativa" : "inativa");
    printf("\n1. viajar");
    printf("\n2. entregar");
    printf("\n3. planejar malha economica (Prim, custa %d)", CUSTO_MALHA);
    printf("\n0. sair\n");
    printf("opcao: ");
    opcao = -1;
    scanf("%d", &opcao);
    setbuf(stdin, NULL);

    switch (opcao) {
    case 1: {
      imprime_Grafo(gr, nomes, usouMalha ? pai : NULL);
      printf("cidade de destino: ");
      cidade = -1;
      scanf("%d", &cidade);
      setbuf(stdin, NULL);

      custo = custoViagem_Grafo(gr, atual, cidade, usouMalha ? pai : NULL);
      if (custo < 0)
        printf("nao existe estrada de %s ate essa cidade\n", nomes[atual]);
      else {
        combustivel -= custo;
        atual = cidade;
        printf("voce chegou em %s (gastou %.1f)\n", nomes[atual], custo);
      }
      break;
    }
    case 2: {
      if (atual != destino)
        printf("a encomenda e para %s\n", nomes[destino]);
      else {
        if (rand() % 100 < CHANCE_AUSENTE)
          printf("destinatario ausente! sem frete\n");
        else {
          combustivel += frete;
          entregas++;
          printf("entregue! +%.1f de combustivel\n", frete);
        }
        sorteiaPesos_Grafo(gr); // transito muda e a malha deixa de valer
        usouMalha = 0;
        destino = -1;
        printf("o transito mudou!\n");
      }
      break;
    }
    case 3: {
      if (usouMalha)
        printf("a malha economica ja esta ativa\n");
      else {
        combustivel -= CUSTO_MALHA;
        arvoreGeradoraMinima_Grafo(gr, 0, pai);
        usouMalha = 1;
        printf("\nmalha economica: estradas com * custam metade\n");
        imprime_Grafo(gr, nomes, pai);
      }
      break;
    }
    case 0:
      break;
    default:
      printf("opcao invalida\n");
    }
  } while (opcao != 0 && combustivel >= 0);

  if (combustivel < 0)
    printf("\nseu caminhao ficou sem combustivel! fim de jogo\n");
  printf("\nentregas feitas: %d\n", entregas);

  libera_Grafo(gr);

  return 0;
}
