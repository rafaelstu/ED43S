#include "Grafo.h"
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_ENCOMENDAS 12 // passou disso no dia seguinte: vitoria
#define CUSTO_MALHA 5     // combustivel gasto para planejar a malha (Prim)

// Situacao de cada encomenda do dia
#define PENDENTE 0
#define ENTREGUE 1
#define ADIADA 2 // destinatario ausente: volta no dia seguinte

int main() {
  char nomes[12][20] = {"Agencia",       "Curitiba",   "Ponta Grossa",
                        "Cascavel",      "Londrina",   "Maringa",
                        "Foz do Iguacu", "Guarapuava", "Toledo",
                        "Pato Branco",   "Umuarama",   "Apucarana"};
  int destino[MAX_ENCOMENDAS], situacao[MAX_ENCOMENDAS];
  float frete[MAX_ENCOMENDAS];
  int *pai, *ant;
  int dificuldade, n, extras, encomendasIniciais;
  float combustivel, bonus, multiplicador;
  int dia = 1, diasCompletos = 0, atual = 0, usouMalha = 0, entregasTotal = 0;
  int qtd = 0, novoDia = 1, fim = 0; // fim: 1 vitoria, 2 derrota, 3 saiu
  int opcao, i, k, cidade, pendentes, pendentesAqui, adiadas, paradas;
  float custo, menor;

  srand(1);
  // srand(time(NULL));

  printf("\n========== CORREIOS SIMULATOR ==========\n");
  printf("Entregue as encomendas de cada dia gastando o minimo de "
         "combustivel.\nA cada dia chegam mais encomendas. Aguente ate o "
         "volume passar de %d\nencomendas para vencer. Se o combustivel "
         "acabar no caminho, voce perde.\n(opcao 6 do menu mostra todas as "
         "regras)\n",
         MAX_ENCOMENDAS);

  printf("");

  do {
    printf("\nDificuldade:\n");
    printf("1. facil   (5 cidades)\n");
    printf("2. medio   (8 cidades)\n");
    printf("3. dificil (12 cidades)\n");
    printf("opcao: ");
    dificuldade = -1;
    scanf("%d", &dificuldade);
    setbuf(stdin, NULL);
  } while (dificuldade < 1 || dificuldade > 3);

  if (dificuldade == 1) {
    n = 5;
    extras = 2;
    bonus = 20;
    encomendasIniciais = 2;
    multiplicador = 1.5;
  } else if (dificuldade == 2) {
    n = 8;
    extras = 4;
    bonus = 15;
    encomendasIniciais = 3;
    multiplicador = 1.2;
  } else {
    n = 12;
    extras = 6;
    bonus = 10;
    encomendasIniciais = 4;
    multiplicador = 1.0;
  }
  combustivel = 30;

  Grafo *gr = cria_Grafo(n, n - 1, 1); // ponderado, grau maximo n - 1
  geraMapa_Grafo(gr, extras);
  pai = (int *)malloc(n * sizeof(int));
  ant = (int *)malloc(n * sizeof(int));

  do {
    if (novoDia) {
      // Inicio do dia: transito novo, malha desativada, caminhao na Agencia
      sorteiaPesos_Grafo(gr);
      usouMalha = 0;
      atual = 0;

      // Encomendas adiadas de ontem vao para o inicio da lista como pendentes
      k = 0;
      for (i = 0; i < qtd; i++) {
        if (situacao[i] == ADIADA) {
          destino[k] = destino[i];
          situacao[k] = PENDENTE;
          k++;
        }
      }
      // Encomendas novas: uma a mais a cada dia, destino diferente da Agencia
      for (i = 0; i < encomendasIniciais + dia - 1; i++) {
        destino[k] = rand() % (n - 1) + 1;
        situacao[k] = PENDENTE;
        k++;
      }
      qtd = k;

      // Frete = custo da rota da busca em largura (Agencia ate o destino),
      // com os pesos do dia, vezes o multiplicador da dificuldade
      for (i = 0; i < qtd; i++) {
        frete[i] = rotaLargura_Grafo(gr, 0, destino[i], ant) * multiplicador;
      }

      printf("\n========== DIA %d ==========\n", dia);
      printf("O transito mudou: os custos das estradas foram sorteados de "
             "novo.\n");
      novoDia = 0;
    }

    printf("\nDIA %d | Combustivel: %.1f | Local: %s | Malha: %s\n", dia,
           combustivel, nomes[atual], usouMalha ? "ativa" : "inativa");
    printf("Encomendas hoje:\n");
    for (i = 0; i < qtd; i++) {
      printf("  %d) %-18s - frete %5.1f - %s\n", i + 1, nomes[destino[i]],
             frete[i],
             situacao[i] == PENDENTE   ? "pendente"
             : situacao[i] == ENTREGUE ? "entregue"
                                       : "ausente (volta amanha)");
    }

    printf("\n1. ver mapa");
    printf("\n2. viajar");
    printf("\n3. entregar");
    printf("\n4. rastrear encomenda (busca em largura)");
    printf("\n5. planejar malha economica (Prim, custa %d)", CUSTO_MALHA);
    printf("\n6. regras");
    printf("\n0. sair\n");
    printf("opcao: ");
    opcao = -1;
    scanf("%d", &opcao);
    setbuf(stdin, NULL);

    switch (opcao) {
    case 1: {
      printf("\nmapa do dia %d:\n", dia);
      imprime_Grafo(gr, nomes, usouMalha ? pai : NULL);
      break;
    }
    case 2: {
      printf("\nestradas saindo de %s:\n", nomes[atual]);
      imprimeVizinhos_Grafo(gr, atual, nomes, usouMalha ? pai : NULL);
      printf("cidade de destino: ");
      cidade = -1;
      scanf("%d", &cidade);
      setbuf(stdin, NULL);

      custo = custoViagem_Grafo(gr, atual, cidade, usouMalha ? pai : NULL);
      if (custo < 0)
        printf("nao existe estrada de %s ate essa cidade\n", nomes[atual]);
      else if (custo > combustivel)
        printf("combustivel insuficiente (precisa de %.1f)\n", custo);
      else {
        combustivel -= custo;
        atual = cidade;
        printf("voce chegou em %s (gastou %.1f de combustivel)\n", nomes[atual],
               custo);
      }
      break;
    }
    case 3: {
      k = 0;
      for (i = 0; i < qtd; i++) {
        if (situacao[i] == PENDENTE && destino[i] == atual) {
          k++;
          if (rand() % 10 == 0) { // 10% de chance de estar ausente
            situacao[i] = ADIADA;
            printf("encomenda %d: destinatario ausente! volta amanha\n", i + 1);
          } else {
            situacao[i] = ENTREGUE;
            combustivel += frete[i];
            entregasTotal++;
            printf("encomenda %d: entregue! +%.1f de combustivel\n", i + 1,
                   frete[i]);
          }
        }
      }
      if (k == 0)
        printf("nenhuma encomenda pendente para %s\n", nomes[atual]);
      break;
    }
    case 4: {
      printf("numero da encomenda: ");
      k = -1;
      scanf("%d", &k);
      setbuf(stdin, NULL);
      k--;

      if (k < 0 || k >= qtd || situacao[k] != PENDENTE)
        printf("encomenda invalida ou ja finalizada\n");
      else if (destino[k] == atual)
        printf("voce ja esta em %s\n", nomes[atual]);
      else {
        custo = rotaLargura_Grafo(gr, atual, destino[k], ant);
        printf("rota com menos paradas: ");
        paradas = imprimeRota_Grafo(atual, destino[k], ant, nomes);
        printf("\n%d parada(s), custo %.1f (sem desconto da malha)\n", paradas,
               custo);
      }
      break;
    }
    case 5: {
      if (usouMalha)
        printf("a malha economica de hoje ja foi planejada\n");
      else if (combustivel < CUSTO_MALHA)
        printf("combustivel insuficiente (precisa de %d)\n", CUSTO_MALHA);
      else {
        combustivel -= CUSTO_MALHA;
        arvoreGeradoraMinima_Grafo(gr, 0, pai);
        usouMalha = 1;
        printf("\nmalha economica planejada! hoje as estradas marcadas com * "
               "custam metade:\n");
        imprime_Grafo(gr, nomes, pai);
      }
      break;
    }
    case 6: {
      printf("\n========== REGRAS ==========\n");
      printf("- Cada estrada gasta combustivel igual ao seu custo.\n");
      printf("- Todo dia o caminhao sai da Agencia e o transito muda (novos "
             "custos).\n");
      printf("- Viajar: so para cidades vizinhas, se houver combustivel.\n");
      printf("- Entregar: tenta as encomendas da cidade atual. 90%%: recebe "
             "o frete.\n");
      printf("  10%%: destinatario ausente, sem frete, a encomenda volta "
             "amanha.\n");
      printf("- Frete: custo da rota com menos paradas (Agencia ate o "
             "destino) x %.1f.\n",
             multiplicador);
      printf("  Achar rotas mais baratas ou juntar entregas = lucro.\n");
      printf("- Rastrear: mostra a rota com menos paradas ate uma encomenda "
             "(gratis).\n");
      printf("- Malha economica: custa %d, vale so hoje. Liga todas as "
             "cidades\n",
             CUSTO_MALHA);
      printf("  com as estradas mais baratas (Prim) e elas passam a custar "
             "metade.\n");
      printf("- Fim do dia: tentou todas as encomendas -> volta gratis para a "
             "Agencia,\n");
      printf("  ganha +%.0f de combustivel e amanha chega 1 encomenda a "
             "mais.\n",
             bonus);
      printf("- Vitoria: as encomendas do dia seguinte passam de %d.\n",
             MAX_ENCOMENDAS);
      printf("- Derrota: sem encomenda na cidade e sem combustivel para "
             "nenhuma estrada.\n");
      break;
    }
    case 0: {
      fim = 3;
      break;
    }
    default: {
      printf("opcao invalida\n");
      break;
    }
    }

    if (fim == 0) {
      pendentes = 0;
      pendentesAqui = 0;
      adiadas = 0;
      for (i = 0; i < qtd; i++) {
        if (situacao[i] == PENDENTE) {
          pendentes++;
          if (destino[i] == atual)
            pendentesAqui++;
        } else if (situacao[i] == ADIADA)
          adiadas++;
      }

      if (pendentes == 0) {
        // Fim do dia: volta gratis para a Agencia e ganha o bonus
        diasCompletos = dia;
        combustivel += bonus;
        printf("\n========== FIM DO DIA %d ==========\n", dia);
        printf("todas as encomendas foram tentadas. o caminhao volta para a "
               "Agencia.\n");
        printf("+%.0f de combustivel (total: %.1f)\n", bonus, combustivel);

        // Encomendas de amanha = novas (uma a mais) + adiadas de hoje
        if (encomendasIniciais + dia + adiadas > MAX_ENCOMENDAS)
          fim = 1;
        else {
          dia++;
          novoDia = 1;
        }
      } else if (pendentesAqui == 0) {
        menor = menorSaida_Grafo(gr, atual, usouMalha ? pai : NULL);
        if (menor < 0 || menor > combustivel)
          fim = 2;
      }
    }
  } while (fim == 0);

  if (fim == 1)
    printf("\n*** PARABENS, VOCE VENCEU! ***\n"
           "o volume de encomendas passou de %d e voce deu conta de tudo!\n",
           MAX_ENCOMENDAS);
  else if (fim == 2)
    printf("\nSeu caminhao ficou sem combustivel em %s. Fim de jogo!\n",
           nomes[atual]);
  else
    printf("\njogo encerrado.\n");

  printf("\n========== RESUMO ==========\n");
  printf("dias completos: %d\n", diasCompletos);
  printf("entregas feitas: %d\n", entregasTotal);
  printf("combustivel restante: %.1f\n", combustivel);

  free(pai);
  free(ant);
  libera_Grafo(gr);

  return 0;
}
