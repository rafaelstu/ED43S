#include "Grafo.h" //inclui os Protótipos
#include <stdio.h>
#include <stdlib.h>

// https://app.minhabiblioteca.com.br/reader/books/9788521638315/epubcfi/6/44[%3Bvnd.vst.idref%3Dchapter11]!/4/520[fig11-37]/2
// Definição do tipo Grafo
struct grafo {
  int eh_ponderado; // 0 indica que não é ponderado/valorado, e 1 indica que é
  int nro_vertices; // Número de vértices do grafo
  int grau_max;  // Número máximo de conexões entre vértices, tamanho das listas
  int **arestas; // Matriz para registrar os relacionamentos entre vértices, ou
                 // seja as arestas do grafo
  float **pesos; // Matriz para registrar o peso de cada aresta, se o grafo for
                 // ponderado/valorado
  int *grau; // Vetor que armazena o número de conexões (grau) de cada um dos
             // vértices, ou seja, quantidade de elementos em cada lista
};

Grafo *cria_Grafo(int nro_vertices, int grau_max, int eh_ponderado) {
  Grafo *gr;
  gr = (Grafo *)malloc(sizeof(struct grafo));
  if (gr != NULL) {
    int i;
    gr->nro_vertices = nro_vertices;
    gr->grau_max = grau_max;
    gr->eh_ponderado =
        (eh_ponderado != 0)
            ? 1
            : 0; // Se as arestas tem peso, eh_ponderado deve ser 1
    gr->grau = (int *)calloc(nro_vertices,
                             sizeof(int)); // Aloca memória para o vetor que vai
                                           // armazenar o grau de cada vértice

    // Aloca memória para a matriz de arestas
    gr->arestas = (int **)malloc(nro_vertices * sizeof(int *));
    for (i = 0; i < nro_vertices; i++) {
      gr->arestas[i] = (int *)malloc(grau_max * sizeof(int));
    }

    // Aloca memória para a matriz de pesos
    if (gr->eh_ponderado) {
      gr->pesos = (float **)malloc(nro_vertices * sizeof(float *));
      for (i = 0; i < nro_vertices; i++) {
        gr->pesos[i] = (float *)malloc(grau_max * sizeof(float));
      }
    }
  }
  return gr;
}

void geraMapa_Grafo(Grafo *gr, int extras) {
  int i = 1;
  int j = 0;
  int a, b;

  if (gr == NULL)
    return;

  // Liga cada cidade i a uma cidade anterior j (de 0 até i-1) sorteada.
  // Toda cidade nova se conecta a uma que já está no mapa, então o grafo
  // fica conexo (nenhuma cidade isolada).
  while (i < gr->nro_vertices) {
    j = rand() % i;
    insereAresta(gr, i, j, 0, rand() % 10 + 1); // peso de 1 a 10
    i++;
  }

  // Estradas extras: só entre cidades diferentes que ainda não têm estrada
  while (extras > 0) {
    a = rand() % gr->nro_vertices;
    b = rand() % gr->nro_vertices;
    if (a != b && pesoAresta_Grafo(gr, a, b) == -1) {
      insereAresta(gr, a, b, 0, rand() % 10 + 1);
      extras--;
    }
  }
}

void sorteiaPesos_Grafo(Grafo *gr) {
  int i, j, k, vizinho;
  float peso;

  if (gr == NULL || !gr->eh_ponderado)
    return;

  for (i = 0; i < gr->nro_vertices; i++) {
    for (j = 0; j < gr->grau[i]; j++) {
      vizinho = gr->arestas[i][j];
      // A estrada i-vizinho está guardada nas duas listas (i e vizinho).
      // Sorteia só quando i < vizinho, para cada estrada receber um único
      // peso.
      if (i < vizinho) {
        peso = rand() % 10 + 1; // peso de 1 a 10
        gr->pesos[i][j] = peso;

        // Procura i na lista de vizinho e grava o mesmo peso no outro sentido
        k = 0;
        while (k < gr->grau[vizinho] && gr->arestas[vizinho][k] != i)
          k++;
        if (k < gr->grau[vizinho])
          gr->pesos[vizinho][k] = peso;
      }
    }
  }
}

void libera_Grafo(Grafo *gr) {
  if (gr != NULL) {
    int i;
    // Libera matriz de arestas
    for (i = 0; i < gr->nro_vertices; i++) {
      free(gr->arestas[i]);
    }
    free(gr->arestas);

    // Libera matriz de pesos
    if (gr->eh_ponderado) {
      for (i = 0; i < gr->nro_vertices; i++) {
        free(gr->pesos[i]);
      }
      free(gr->pesos);
    }
    free(gr->grau);
    free(gr);
  }
}

int insereAresta(Grafo *gr, int orig, int dest, int eh_digrafo, float peso) {
  if (gr == NULL)
    return 0;
  // Verifica se vértices de origem e destino existem
  if (orig < 0 || orig >= gr->nro_vertices) {
    return 0;
  }
  if (dest < 0 || dest >= gr->nro_vertices) {
    return 0;
  }

  // Insere no final da linha
  gr->arestas[orig][gr->grau[orig]] = dest;
  if (gr->eh_ponderado) {
    gr->pesos[orig][gr->grau[orig]] = peso;
  }
  gr->grau[orig]++;

  // Insere outra aresta se não for dígrafo, pois neste caso o relacionamento é
  // em ambos os sentidos
  if (eh_digrafo == 0) {
    insereAresta(gr, dest, orig, 1, peso);
  }
  return 1;
}

int removeAresta(Grafo *gr, int orig, int dest, int eh_digrafo) {
  if (gr == NULL) {
    return 0;
  }
  // Verifica se vértices de origem e destino existem
  if (orig < 0 || orig >= gr->nro_vertices) {
    return 0;
  }
  if (dest < 0 || dest >= gr->nro_vertices) {
    return 0;
  }

  // Busca o elemento a ser removido e armazena em i a posição
  int i = 0;
  while (i < gr->grau[orig] && gr->arestas[orig][i] != dest) {
    i++;
  }
  if (i == gr->grau[orig]) // elemento nao encontrado
  {
    return 0;
  }

  // Diminui o grau do vértice removido, pois ele terá um relacionamento a menos
  gr->grau[orig]--;
  // Substitui a aresta removida pela aresta que está na última posição da lista
  gr->arestas[orig][i] = gr->arestas[orig][gr->grau[orig]];

  // Se é ponderado atualiza a matriz de pesos
  if (gr->eh_ponderado) {
    gr->pesos[orig][i] = gr->pesos[orig][gr->grau[orig]];
  }

  // Se é dígrafo existe uma segunda aresta armazenada, então é preciso remover
  if (eh_digrafo == 0) {
    removeAresta(gr, dest, orig, 1);
  }
  return 1;
}

float pesoAresta_Grafo(Grafo *gr, int orig, int dest) {
  if (gr == NULL) {
    return -1;
  }
  // Verifica se vértices de origem e destino existem
  if (orig < 0 || orig >= gr->nro_vertices) {
    return -1;
  }
  if (dest < 0 || dest >= gr->nro_vertices) {
    return -1;
  }

  // Busca a estrada orig -> dest e armazena em i a posição
  int i = 0;
  while (i < gr->grau[orig] && gr->arestas[orig][i] != dest) {
    i++;
  }

  if (i == gr->grau[orig]) // elemento nao encontrado
    return -1;

  if (gr->eh_ponderado)
    return gr->pesos[orig][i];

  return 1;
}

// Custo para viajar de orig até dest: o peso da estrada, ou metade do peso se
// a estrada fizer parte da malha econômica (pai = resultado do Prim).
// pai == NULL indica que a malha não está ativa. Retorna -1 se não há estrada.
float custoViagem_Grafo(Grafo *gr, int orig, int dest, int *pai) {
  float peso = pesoAresta_Grafo(gr, orig, dest);
  if (peso < 0) {
    return -1;
  }
  if (pai != NULL && (pai[orig] == dest || pai[dest] == orig)) {
    return peso / 2;
  }
  return peso;
}

// Menor custo entre as estradas que saem do vértice v (considerando a malha).
// Retorna -1 se v não tem estradas.
float menorSaida_Grafo(Grafo *gr, int v, int *pai) {
  int i;
  float menor = -1, custo;
  if (gr == NULL || v < 0 || v >= gr->nro_vertices) {
    return -1;
  }
  for (i = 0; i < gr->grau[v]; i++) {
    custo = custoViagem_Grafo(gr, v, gr->arestas[v][i], pai);
    if (menor < 0 || custo < menor) {
      menor = custo;
    }
  }
  return menor;
}

// Lista os vizinhos de v com o custo da viagem até cada um.
// Marca com * as estradas da malha econômica (quando pai != NULL).
void imprimeVizinhos_Grafo(Grafo *gr, int v, char nomes[][20], int *pai) {
  int i, vizinho;
  if (gr == NULL || v < 0 || v >= gr->nro_vertices) {
    return;
  }
  for (i = 0; i < gr->grau[v]; i++) {
    vizinho = gr->arestas[v][i];
    printf("  %d - %s (custo %.1f)", vizinho, nomes[vizinho],
           custoViagem_Grafo(gr, v, vizinho, pai));
    if (pai != NULL && (pai[v] == vizinho || pai[vizinho] == v)) {
      printf(" *malha");
    }
    printf("\n");
  }
}

// nomes: nome de cada vértice; se NULL, imprime os números dos vértices.
// pai: resultado do Prim (malha econômica); se diferente de NULL, marca com *
// as arestas que fazem parte da árvore geradora mínima.
void imprime_Grafo(Grafo *gr, char nomes[][20], int *pai) {
  if (gr == NULL) {
    return;
  }

  int i, j, vizinho;
  for (i = 0; i < gr->nro_vertices; i++) {
    if (nomes != NULL) {
      printf(".%s, vinculado a: ", nomes[i]);
    } else {
      printf(".Vertice %d, vinculado a: ", i);
    }
    for (j = 0; j < gr->grau[i]; j++) {
      vizinho = gr->arestas[i][j];
      if (nomes != NULL) {
        printf("%s", nomes[vizinho]);
      } else {
        printf("%d", vizinho);
      }
      if (gr->eh_ponderado) {
        printf("(Peso %.2f)", gr->pesos[i][j]);
      }
      // Aresta da malha econômica: um dos vértices é o pai do outro
      if (pai != NULL && (pai[i] == vizinho || pai[vizinho] == i)) {
        printf("*");
      }
      printf(", ");
    }
    printf("\n");
  }
  if (pai != NULL) {
    printf("* = estrada da malha economica\n");
  }
}

int procuraMenorDistancia(float *dist, int *visitado, int NV) {
  int i, menor = -1, primeiro = 1;
  // Procura vértice com menor distância e que não tenha sido visitado
  for (i = 0; i < NV; i++) {
    if (dist[i] >= 0 && visitado[i] == 0) {
      if (primeiro) {
        menor = i;
        primeiro = 0;
      } else {
        if (dist[menor] > dist[i]) {
          menor = i;
        }
      }
    }
  }
  return menor;
}

void menorCaminho_Grafo(Grafo *gr, int ini, int *ant, float *dist, int chave) {
  int i, cont, NV, ind, *visitado, vert, encontrou = 0;
  cont = NV = gr->nro_vertices;
  // Cria vetor auxiliar e inicializa vetor de distâncias e anteriores
  visitado = (int *)malloc(NV * sizeof(int));
  for (i = 0; i < NV; i++) {
    ant[i] = -1;
    dist[i] = -1;
    visitado[i] = 0;
  }

  // Procura vértice com menor distância e marca como visitado
  dist[ini] = 0;
  while (cont > 0) {
    vert = procuraMenorDistancia(dist, visitado, NV);

    if (vert == -1)
      break;

    if (vert == chave) // verifica se a chave está no grafo
    {
      printf("\nChave %d procurada, encontra-se no grafo\n", vert);
      encontrou = 1;
    }
    visitado[vert] = 1;
    cont--;
    // Para cada vértice vizinho
    for (i = 0; i < gr->grau[vert]; i++) {
      ind = gr->arestas[vert][i];
      if (dist[ind] < 0) {
        dist[ind] = dist[vert] + 1; // ou peso da aresta
        ant[ind] = vert;
      } else {
        if (dist[ind] > dist[vert] + 1) {
          dist[ind] = dist[vert] + 1; // ou peso da aresta
          ant[ind] = vert;
        }
      }
    }
  }

  free(visitado);
  if (!encontrou) {
    printf("\nChave %d procurada, nao encontra-se no grafo!\n\n", chave);
  }
}

int buscaProfundidade(Grafo *gr, int ini, int *visitado, int cont, int chave,
                      int encontrou) {
  int i;
  visitado[ini] = cont;
  if (ini == chave) // verifica se a chave está no grafo
  {
    printf("\nChave %d procurada, encontra-se no grafo\n", ini);
    encontrou = 1;
  }
  for (i = 0; i < gr->grau[ini]; i++) {
    if (!visitado[gr->arestas[ini][i]])
      encontrou = buscaProfundidade(gr, gr->arestas[ini][i], visitado, cont + 1,
                                    chave, encontrou);
  }

  return encontrou;
}
void buscaProfundidade_Grafo(Grafo *gr, int ini, int *visitado, int chave) {
  int i, cont = 1, encontrou = 0;
  for (i = 0; i < gr->nro_vertices; i++) {
    visitado[i] = 0;
  }
  encontrou = buscaProfundidade(gr, ini, visitado, cont, chave, 0);

  for (i = 0; i < gr->nro_vertices; i++) {
    printf(". Vertice %d -> Visita na iteracao %d\n", i, visitado[i]);
  }

  if (!encontrou) {
    printf("\nChave %d procurada, nao encontra-se no grafo!\n", chave);
  }
}

void buscaLargura_Grafo(Grafo *gr, int ini, int *visitado, int chave) {
  int i, vert, NV, cont = 1, encontrou = 0;
  int *fila, IF = 0, FF = 0;
  for (i = 0; i < gr->nro_vertices; i++) {
    visitado[i] = 0;
  }

  NV = gr->nro_vertices;
  fila = (int *)malloc(NV * sizeof(int));
  FF++;
  fila[FF] = ini;

  visitado[ini] = cont;
  printf("\nFila: \n");
  printf(".[%d]=%d \t", FF, fila[FF]);
  while (IF != FF) {
    IF = (IF + 1) % NV;
    vert = fila[IF];
    if (vert == chave) // verifica se a chave está no grafo
    {
      printf("\nChave %d procurada, encontra-se no grafo", vert);
      encontrou = 1;
    }
    cont++;
    printf("\n");
    for (i = 0; i < gr->grau[vert]; i++) {
      if (!visitado[gr->arestas[vert][i]]) {
        FF = (FF + 1) % NV;
        fila[FF] = gr->arestas[vert][i];
        visitado[gr->arestas[vert][i]] = cont;
      }
      printf(".[%d]=%d \t", FF, fila[FF]);
    }
  }

  printf("\n\n");
  free(fila);

  for (i = 0; i < gr->nro_vertices; i++) {
    printf(". Vertice %d -> Visita na iteracao %d\n", i, visitado[i]);
  }

  if (!encontrou) {
    printf("\nChave %d procurada, nao encontra-se no grafo!\n", chave);
  }
}

// Busca em largura de ini até dest: encontra a rota com MENOS PARADAS
// (menos arestas), sem considerar os pesos. Baseada na buscaLargura_Grafo.
// ant[v] guarda de qual vértice se chegou em v (ant[ini] == -1).
// Retorna o custo da rota (soma dos pesos das arestas), ou -1 se dest não é
// alcançável a partir de ini.
float rotaLargura_Grafo(Grafo *gr, int ini, int dest, int *ant) {
  int i, vert, vizinho, NV, IF = 0, FF = 0;
  int *visitado, *fila;
  float custo = 0;

  if (gr == NULL) {
    return -1;
  }
  if (ini < 0 || ini >= gr->nro_vertices) {
    return -1;
  }
  if (dest < 0 || dest >= gr->nro_vertices) {
    return -1;
  }

  NV = gr->nro_vertices;
  visitado = (int *)malloc(NV * sizeof(int));
  fila = (int *)malloc(NV * sizeof(int)); // cada vértice entra 1 vez só
  for (i = 0; i < NV; i++) {
    visitado[i] = 0;
    ant[i] = -1;
  }

  fila[FF] = ini; // insere no fim da fila
  FF++;
  visitado[ini] = 1;
  while (IF < FF) { // enquanto a fila não está vazia
    vert = fila[IF]; // remove do início da fila
    IF++;
    if (vert == dest) { // chegou no destino: a rota já está em ant[]
      break;
    }
    for (i = 0; i < gr->grau[vert]; i++) {
      vizinho = gr->arestas[vert][i];
      if (!visitado[vizinho]) {
        visitado[vizinho] = 1;
        ant[vizinho] = vert;
        fila[FF] = vizinho;
        FF++;
      }
    }
  }

  if (!visitado[dest]) { // destino não alcançável
    free(visitado);
    free(fila);
    return -1;
  }

  // Volta do destino até a origem pelo ant[], somando o peso de cada aresta
  vert = dest;
  while (vert != ini) {
    custo += pesoAresta_Grafo(gr, ant[vert], vert);
    vert = ant[vert];
  }

  free(visitado);
  free(fila);
  return custo;
}

// Imprime a rota de ini até dest usando o ant[] preenchido pela
// rotaLargura_Grafo (ex.: Agencia -> Cascavel -> Toledo).
// Retorna o número de paradas (arestas) da rota.
int imprimeRota_Grafo(int ini, int dest, int *ant, char nomes[][20]) {
  int paradas;
  if (dest == ini || ant[dest] == -1) {
    printf("%s", nomes[dest]);
    return 0;
  }
  // Imprime primeiro o caminho até o anterior, depois o destino
  paradas = imprimeRota_Grafo(ini, ant[dest], ant, nomes) + 1;
  printf(" -> %s", nomes[dest]);
  return paradas;
}

// Árvore Geradora Mínima - Algoritmo de Prim
// Fonte: BACKES, André. Estrutura de Dados Descomplicada em Linguagem C.
// 1. ed. Rio de Janeiro: LTC, 2016. Capítulo 11 (Grafos),
// algoritmoPRIM_Grafo.
// https://app.minhabiblioteca.com.br/reader/books/9788521638315
// A partir do vértice orig, a cada passo escolhe a aresta de menor peso que
// liga um vértice já na árvore (pai != -1) a um vértice fora dela (pai ==
// -1). Ao final, pai[v] guarda o vértice ao qual v está ligado na árvore
// (pai[orig] == orig).
void arvoreGeradoraMinima_Grafo(Grafo *gr, int orig, int *pai) {
  int i, j, dest = -1, NV, primeiro;
  double menorPeso = 0;
  NV = gr->nro_vertices;
  for (i = 0; i < NV; i++)
    pai[i] = -1; // sem pai

  pai[orig] = orig;
  while (1) {
    primeiro = 1;
    for (i = 0; i < NV; i++) {                // percorre todos os vértices
      if (pai[i] != -1) {                     // achou vértice já na árvore
        for (j = 0; j < gr->grau[i]; j++) {   // percorre os vizinhos dele
          if (pai[gr->arestas[i][j]] == -1) { // vizinho fora da árvore
            if (primeiro) {                   // primeira aresta candidata
              menorPeso = gr->pesos[i][j];
              orig = i;
              dest = gr->arestas[i][j];
              primeiro = 0;
            } else {
              if (menorPeso > gr->pesos[i][j]) { // aresta de menor peso
                menorPeso = gr->pesos[i][j];
                orig = i;
                dest = gr->arestas[i][j];
              }
            }
          }
        }
      }
    }
    if (primeiro == 1) // nenhuma aresta nova: todos os vértices na árvore
      break;

    pai[dest] = orig;
  }
}
