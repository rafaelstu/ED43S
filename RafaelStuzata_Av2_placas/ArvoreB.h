#ifndef ARVOREB_H_INCLUDED
#define ARVOREB_H_INCLUDED

#define M                                                                      \
  4 // M refere-se à ordem da árvore, ou seja, quantos filhos cada nó pode ter
    // M-1 é o número máximo de chaves que um nó pode ter

typedef struct placa Placa;
typedef struct node Node;
typedef enum statusChave StatusChave;

Node *inserirNo(Node *raiz, char placa[8]);
StatusChave ins(Node *ptr, Placa chave, Placa *chaveIni, Node **novoNo);
void busca(Node *raiz, char chave[8]);
int buscaChave(Node *raiz, char chave[8], Placa *chaves_arr, int n);
Node *excluirNo(Node *raiz, char chave[8]);
StatusChave del(Node *raiz, Node *ptr, char chave[8]);
void imprime_arvore(Node *ptr, int nivel);
void imprime_arvore_personalizada(Node *ptr, int nivel);
void imprime_no(Node *ptr);

#endif // ARVOREB_H_INCLUDED
