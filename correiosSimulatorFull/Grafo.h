// Arquivo Grafo.h

typedef struct grafo Grafo;

Grafo *cria_Grafo(int nro_vertices, int grau_max, int eh_ponderado);
void libera_Grafo(Grafo *gr);
int insereAresta(Grafo *gr, int orig, int dest, int eh_digrafo, float peso);
int removeAresta(Grafo *gr, int orig, int dest, int eh_digrafo);
void buscaProfundidade_Grafo(Grafo *gr, int ini, int *visitado, int chave);
void buscaLargura_Grafo(Grafo *gr, int ini, int *visitado, int chave);
void menorCaminho_Grafo(Grafo *gr, int ini, int *antecessor, float *distancia,
                        int chave);
void imprime_Grafo(Grafo *gr, char nomes[][20], int *pai);
void arvoreGeradoraMinima_Grafo(Grafo *gr, int orig, int *pai);
float pesoAresta_Grafo(Grafo *gr, int orig, int dest);
void geraMapa_Grafo(Grafo *gr, int extras);
void sorteiaPesos_Grafo(Grafo *gr);
float custoViagem_Grafo(Grafo *gr, int orig, int dest, int *pai);
float menorSaida_Grafo(Grafo *gr, int v, int *pai);
void imprimeVizinhos_Grafo(Grafo *gr, int v, char nomes[][20], int *pai);
float rotaLargura_Grafo(Grafo *gr, int ini, int dest, int *ant);
int imprimeRota_Grafo(int ini, int dest, int *ant, char nomes[][20]);
