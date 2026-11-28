# Correios Simulator

Jogo de console em C para o projeto final de **Estrutura de Dados 2** (UTFPR, Pato Branco).
O **grafo** é o centro da mecânica: cidades são vértices, estradas são arestas e o peso de cada aresta é o combustível gasto para percorrê-la.

O jogador é um carteiro que precisa fazer **o máximo de entregas antes do combustível acabar**. O jogo não tem vitória: termina quando o combustível fica negativo (ou quando o jogador sai), e a pontuação é o número de entregas.

> A versão completa, com dias, dificuldade, várias encomendas e vitória, está guardada em `../correiosSimulatorFull`.

---

## 1. Constantes (`Grafo.h`)

Todas as constantes do jogo ficam no `Grafo.h`:

| Constante | Valor | Uso |
|---|---|---|
| `NRO_CIDADES` | 8 | quantidade de cidades (vértices) |
| `ESTRADAS_EXTRAS` | 4 | estradas sorteadas além das `NRO_CIDADES - 1` mínimas |
| `PESO_MAXIMO` | 10 | custo das estradas: de 1 a `PESO_MAXIMO` |
| `TAM_NOME` | 20 | tamanho máximo do nome de uma cidade |
| `COMBUSTIVEL_INICIAL` | 30 | combustível no início do jogo |
| `CUSTO_MALHA` | 5 | combustível gasto para planejar a malha econômica |
| `CHANCE_AUSENTE` | 10 | % de chance do destinatário estar ausente |

Se mudar `NRO_CIDADES`, é preciso ajustar também o vetor `nomes` na `main` (um nome por cidade).

---

## 2. Mapa

- A **cidade 0 é a Agência**, onde o caminhão começa.
- O grafo é **ponderado** e **não direcionado**: a estrada A–B custa o mesmo nos dois sentidos.
- É criado com `cria_Grafo(NRO_CIDADES, NRO_CIDADES - 1, 1)`. O `grau_max = NRO_CIDADES - 1` existe porque `insereAresta` não confere o limite de grau.
- O mapa é **sorteado no início do jogo** (`geraMapa_Grafo`), e as estradas não mudam depois. Só os pesos mudam (trânsito, seção 5).

### Como o mapa é gerado
1. Cada cidade `i` (de 1 até `NRO_CIDADES - 1`) ganha uma estrada até uma cidade sorteada `j < i`. Toda cidade nova se liga a uma que já está no mapa, então **todas ficam conectadas**.
2. São sorteadas mais `ESTRADAS_EXTRAS` estradas entre cidades diferentes que **ainda não têm estrada** (conferido com `pesoAresta_Grafo`). As extras criam caminhos alternativos; sem elas o mapa seria uma árvore, com um único caminho entre duas cidades, e o Prim não teria o que cortar.
3. Os pesos são inteiros de 1 a `PESO_MAXIMO`.

---

## 3. Encomenda

- Sempre existe **uma encomenda ativa**, para uma cidade sorteada **diferente da cidade atual**.
- Quando a encomenda aparece, a **busca em largura** mostra a **rota sugerida**: a de **menos paradas** (menos estradas), sem olhar os pesos.
  ```
  nova encomenda para Foz do Iguacu! rota sugerida:
  Agencia -> Cascavel -> Foz do Iguacu (2 parada(s), custo 10.0)
  ```
- **Frete = custo da rota sugerida** (soma dos pesos das estradas dela). O valor é fixado quando a encomenda aparece.

O jogador **pode ganhar ou perder** combustível em cada entrega:
- seguindo a rota sugerida, ele gasta exatamente o frete, então empata (e perde quando o destinatário está ausente);
- **ganha** se achar um caminho mais barato (às vezes com mais paradas) ou se usar a malha econômica;
- **perde** se pegar estradas caras ou der voltas.

---

## 4. Menu

A cada turno aparece o status e o menu:

```
Combustivel: 25.5 | Local: Foz do Iguacu | Entregas: 1
Encomenda: Curitiba (frete 14.0) | Malha: inativa

1. viajar
2. entregar
3. planejar malha economica (Prim, custa 5)
0. sair
opcao:
```

### 1. Viajar
- Mostra o mapa (`imprime_Grafo`), com o número e o nome de cada cidade e o custo de cada estrada:
  ```
  .0-Agencia, vinculado a: 1-Curitiba(Peso 7.00)*, 3-Cascavel(Peso 9.00),
  ```
- O jogador digita o **número** de uma cidade **vizinha** da atual.
- O custo é o peso da estrada, ou **metade** se a malha estiver ativa e a estrada for dela (`custoViagem_Grafo`).
- A viagem é **sempre permitida**, mesmo sem combustível suficiente. Se o combustível ficar negativo, o jogo acaba (seção 6).
- Se não existir estrada até a cidade digitada, aparece uma mensagem e nada muda.

### 2. Entregar
- Só funciona na **cidade da encomenda**. Em outra cidade, aparece para onde é a encomenda.
- Não gasta combustível: o custo está nas viagens.
- **90%:** entregue, o jogador ganha o frete em combustível e soma uma entrega.
- **10% (`CHANCE_AUSENTE`):** destinatário ausente, sem frete.
- Nos dois casos, depois da tentativa:
  - o **trânsito muda**: todos os pesos são sorteados de novo (`sorteiaPesos_Grafo`), com o mesmo peso nos dois sentidos de cada estrada;
  - a **malha econômica é desativada**;
  - aparece uma **nova encomenda**, saindo da cidade atual.

### 3. Planejar malha econômica (Prim)
- Custa `CUSTO_MALHA` (5) de combustível. Também pode deixar o combustível negativo e acabar o jogo.
- Roda o **algoritmo de Prim** a partir da Agência e mostra o mapa com `*` nas estradas da **árvore geradora mínima**: o conjunto de estradas mais barato que ainda liga todas as cidades.
- Enquanto a malha está ativa, **as estradas marcadas custam metade**.
- Vale **até o trânsito mudar**, ou seja, até a próxima entrega. Se já estiver ativa, a opção avisa e não cobra de novo.
- O jogador decide se vale a pena: compensa quando a viagem até a encomenda passa por estradas da malha que somam mais de 10 (metade de 10 = 5 economizados).

### 0. Sair
Encerra o jogo e mostra o total de entregas.

---

## 5. Trânsito

Depois de **cada tentativa de entrega** (entregue ou ausente), os pesos de todas as estradas são sorteados de novo. Por isso:
- a rota mais barata muda a cada encomenda;
- a malha econômica comprada vale só para uma encomenda, e o jogador decide a cada vez se ela compensa.

---

## 6. Fim de jogo

- O jogo acaba quando o **combustível fica negativo** (depois de uma viagem ou de planejar a malha): `seu caminhao ficou sem combustivel! fim de jogo`.
- Ou quando o jogador escolhe **0 – sair**.
- Nos dois casos aparece `entregas feitas: N`, que é a pontuação.

---

## 7. Implementação

### Regras do repositório (`AGENTS.md`)
- A base da professora (`Grafo.c` / `Grafo.h`, código do André Backes) é **preservada**: `cria_Grafo`, `libera_Grafo`, `insereAresta`, `removeAresta`, `buscaProfundidade_Grafo` e `menorCaminho_Grafo` não foram alteradas.
- **Exceções, ajustadas em vez de criar funções novas:**
  - **`imprime_Grafo`:** recebe `nomes` (impressos junto do número, ex.: `1-Curitiba`) e `pai` (resultado do Prim, para marcar a malha com `*`). Com `imprime_Grafo(gr, NULL, NULL)` a saída é igual à original.
  - **`buscaLargura_Grafo`:** virou a busca da rota sugerida (seção 3). Detalhes abaixo.
- A `struct grafo` continua só no `Grafo.c`, e a `main` não acessa os campos internos.
- A `main` tem só o estado do jogo, o menu e o `switch`, sem funções auxiliares.
- Os arquivos `Grafo.c` / `Grafo.h` estão em **Latin-1** com quebra de linha CRLF.

### Funções novas e ajustadas no TAD (`Grafo.h`)
```c
void  imprime_Grafo(Grafo *gr, char nomes[][TAM_NOME], int *pai);   // AJUSTADA: nomes e malha (NULL, NULL = original)
float pesoAresta_Grafo(Grafo *gr, int orig, int dest);              // peso da estrada, -1 se nao existe
void  geraMapa_Grafo(Grafo *gr, int extras);                       // mapa conexo aleatorio (secao 2)
void  sorteiaPesos_Grafo(Grafo *gr);                               // transito (secao 5)
float custoViagem_Grafo(Grafo *gr, int orig, int dest, int *pai);  // peso, ou metade se for da malha; -1 se nao existe
float buscaLargura_Grafo(Grafo *gr, int ini, int chave, char nomes[][TAM_NOME]); // AJUSTADA: imprime a rota, retorna o custo
void  arvoreGeradoraMinima_Grafo(Grafo *gr, int orig, int *pai);   // Prim (secao 4.3)
```

- Nas funções que recebem `pai`, passar `NULL` significa que a malha **não está ativa** (sem desconto e sem marcação).
- **`buscaLargura_Grafo`** é a busca em largura da base, **ajustada** para o jogo. A `chave` continua sendo o vértice procurado (a cidade da encomenda). A original não servia como estava: ela imprimia a fila de debug, e o `visitado[]` dela guardava a ordem em que os vértices saíam da fila, e não o caminho. A ajustada:
  - recebe `nomes` no lugar do vetor `visitado` (que agora é alocado dentro dela);
  - usa uma fila simples (cada vértice entra uma vez só) e guarda em `ant[v]` de qual vértice se chegou em `v`;
  - para assim que tira a `chave` da fila;
  - volta pelo `ant[]` somando os pesos e imprime a rota na ordem origem → destino;
  - retorna o custo da rota, ou `-1` se a `chave` não é alcançável.
- **Prim:** adaptado de BACKES, André. *Estrutura de Dados Descomplicada em Linguagem C*. 1. ed. Rio de Janeiro: LTC, 2016, cap. 11 (Grafos), com a fonte em comentário no código. A cada passo, escolhe a aresta mais barata que liga um vértice já na árvore a um vértice fora dela. A variável `dest` é inicializada com `-1` para evitar o aviso do `-Wall`.

### Estado do jogo na `main`
| Variável | Uso |
|---|---|
| `nomes[NRO_CIDADES][TAM_NOME]` | nome de cada cidade |
| `pai[NRO_CIDADES]` | resultado do Prim |
| `atual` | cidade onde o caminhão está |
| `destino` | cidade da encomenda; `-1` = gerar uma nova no próximo turno |
| `frete` | frete da encomenda atual |
| `combustivel` | combustível atual (`float`, porque a malha gera meios) |
| `usouMalha` | 1 se a malha está ativa |
| `entregas` | pontuação |

### Compilação e testes
- Compilar com `gcc -std=c99 -Wall -Wextra *.c -o correios`.
- O código usa **`srand(1)`**, para o mapa e os sorteios saírem sempre iguais e o `teste.txt` bater. Na versão final, trocar por **`srand(time(NULL))`** (o `time.h` já está incluído).
- O `teste.txt` testa: entregar na cidade errada, planejar a malha, viajar duas vezes (uma com desconto), entregar, opção inválida, cidade inválida e sair. Termina com `0`.
- Não rodar `./correios < teste.txt` direto, por causa do `setbuf(stdin, NULL)`. Use a task do Zed ou:
  ```
  while IFS= read -r l || [ -n "$l" ]; do printf '%s\n' "$l"; sleep 0.05; done < teste.txt | ./correios
  ```

---

## 8. Critérios de avaliação × onde cada um entra

| Critério | Peso | Onde entra no jogo |
|---|---|---|
| Estrutura de Dados e TAD | 1,0 | Base da professora preservada; funções novas no TAD; `struct` encapsulada |
| Modelagem do Jogo | 1,5 | Cidades e estradas como grafo ponderado, com trânsito que muda os custos ("rotas dinâmicas", e não um labirinto) |
| Algoritmo de Busca | 1,0 | Busca em largura na **rota sugerida** e no **frete** de cada encomenda |
| Árvore Geradora Mínima | 2,0 | Prim na **malha econômica**, com desconto real nas viagens; fonte citada em comentário |
| Interface e Usabilidade | 1,5 | Regras no início, status a cada turno, mapa com números e nomes, mensagens claras |
| Apresentação | 3,0 | Defesa oral |

**Entrega:** 14/12/2026.
