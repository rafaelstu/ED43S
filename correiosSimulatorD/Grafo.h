#define NRO_CIDADES 8
#define ESTRADAS_EXTRAS 4
#define PESO_MAXIMO 10
#define TAM_NOME 20
#define COMBUSTIVEL_INICIAL 30
#define CUSTO_MALHA 5
#define CHANCE_AUSENTE 10

typedef struct grafo Grafo;

Grafo *cria_Grafo(int nro_vertices, int grau_max, int eh_ponderado);
void libera_Grafo(Grafo *gr);
int insereAresta(Grafo *gr, int orig, int dest, int eh_digrafo, float peso);
int removeAresta(Grafo *gr, int orig, int dest, int eh_digrafo);
void buscaProfundidade_Grafo(Grafo *gr, int ini, int *visitado, int chave);
float buscaLargura_Grafo(Grafo *gr, int ini, int chave, char nomes[][TAM_NOME]);
void menorCaminho_Grafo(Grafo *gr, int ini, int *antecessor, float *distancia,
                        int chave);
void imprime_Grafo(Grafo *gr, char nomes[][TAM_NOME], int *pai);
void arvoreGeradoraMinima_Grafo(Grafo *gr, int orig, int *pai);
float pesoAresta_Grafo(Grafo *gr, int orig, int dest);
void geraMapa_Grafo(Grafo *gr, int extras);
void sorteiaPesos_Grafo(Grafo *gr);
float custoViagem_Grafo(Grafo *gr, int orig, int dest, int *pai);
