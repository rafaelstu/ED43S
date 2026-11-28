# Correios Simulator

Jogo de console em C para o projeto final de **Estrutura de Dados 2** (UTFPR, Pato Branco).
O **grafo** é o centro da mecânica: cidades são vértices, estradas são arestas e o peso de cada aresta é o combustível gasto para percorrê-la.

O jogador é um carteiro que precisa entregar as encomendas de cada dia gastando o mínimo de combustível. A cada dia o número de encomendas aumenta. O jogador vence se aguentar até o volume de encomendas passar do limite (`MAX_ENCOMENDAS`) e perde se ficar sem combustível no meio do caminho.

---

## 1. Mapa

- O mapa tem **n cidades**, e **n depende da dificuldade** (tabela da seção 2).
- A **cidade 0 é sempre a Agência**.
- Os nomes das cidades vêm de um vetor fixo de 12 nomes. São usados os **n primeiros**.
- O grafo é **ponderado** (`eh_ponderado = 1`) e **não direcionado** (`eh_digrafo = 0`): uma estrada A–B pode ser percorrida nos dois sentidos, com o mesmo peso.
- O grafo é criado com `cria_Grafo(n, n - 1, 1)`. O `grau_max = n - 1` existe porque `insereAresta` não confere o limite de grau, e com esse valor ele nunca estoura.
- O mapa é **sorteado no início do jogo** e as estradas **não mudam durante o jogo**. Só os pesos mudam (seção 3).

### Como o mapa é gerado
1. Para cada cidade `i` de 1 até n-1, cria uma estrada entre `i` e uma cidade sorteada `j < i`. Isso **garante que todas as cidades estão conectadas**.
2. Depois, sorteia **estradas extras** (a quantidade depende da dificuldade) entre pares de cidades que **ainda não têm estrada**. Antes de inserir, a existência da estrada é conferida com `pesoAresta_Grafo`, porque `insereAresta` não impede estradas repetidas.
3. Os pesos são inteiros sorteados de **1 a 10**.

---

## 2. Dificuldade

O jogador escolhe a dificuldade no início do jogo.

| Dificuldade | Cidades (n) | Estradas extras | Combustível inicial | Bônus por dia | Encomendas no dia 1 | Multiplicador do frete |
|---|---|---|---|---|---|---|
| 1 - Fácil   | 5  | 2 | 30 | +20 | 2 | 1.5 |
| 2 - Médio   | 8  | 4 | 30 | +15 | 3 | 1.2 |
| 3 - Difícil | 12 | 6 | 30 | +10 | 4 | 1.0 |

> Os valores são iniciais e serão ajustados no balanceamento (seção 12).

---

## 3. O dia

Cada dia segue esta ordem:

1. O caminhão está na **Agência**.
2. **Trânsito:** os pesos de todas as estradas são sorteados de novo (1 a 10). A mesma estrada A–B recebe **um único peso**, gravado nos dois sentidos.
3. A **malha econômica** do dia anterior é desativada (seção 7).
4. São geradas as **encomendas do dia**:
   - **novas:** `encomendas do dia 1 + (dia - 1)`, ou seja, uma a mais a cada dia;
   - **adiadas:** as encomendas cujo destinatário estava ausente no dia anterior (seção 5).
5. Cada encomenda nova recebe um **destino sorteado diferente da Agência**. **Pode haver mais de uma encomenda para a mesma cidade.**
6. O **frete** de todas as encomendas do dia é calculado com os pesos do dia, incluindo as adiadas (seção 6).
7. O jogador joga pelo menu até **todas as encomendas do dia terem sido tentadas** (entregues ou adiadas).
8. **Fim do dia:**
   - o caminhão **volta para a Agência de graça**, sem gastar combustível;
   - o jogador ganha o **bônus de combustível** da dificuldade;
   - o jogo confere a **condição de vitória** (seção 9) antes de começar o próximo dia.

---

## 4. Viajar

- O jogador só pode viajar para uma **cidade vizinha**, ou seja, ligada por estrada à cidade atual.
- O custo da viagem é o **peso da estrada**.
- Se a **malha econômica estiver ativa** e a estrada fizer parte dela, o custo é **metade do peso**.
- Se o combustível **não for suficiente**, a viagem é **recusada** e o jogador continua na mesma cidade.

---

## 5. Entregar

- **Entregar não gasta combustível.** O custo da entrega é o combustível gasto nas viagens até o destino.
- A ação tenta entregar **todas as encomendas pendentes do dia cujo destino é a cidade atual**.
- Se não houver nenhuma encomenda para a cidade atual, aparece uma mensagem e nada acontece.
- Cada encomenda tem um sorteio próprio, **independente das outras**:
  - **90% – entregue:** o jogador ganha o **frete** dessa encomenda em combustível;
  - **10% – destinatário ausente:** a encomenda **não paga frete** e fica **adiada para o dia seguinte**.
- A encomenda adiada **não pode ser tentada de novo no mesmo dia**. O combustível gasto para chegar até ela fica perdido.

---

## 6. Frete

**Frete = custo da rota da busca em largura (BFS) da Agência até o destino × multiplicador da dificuldade**

- A **rota da BFS** é a de **menos paradas** (menos estradas) entre a Agência e o destino.
- O **custo** dessa rota é a **soma dos pesos** das estradas dela, com os pesos do dia.
- O frete é calculado **no início do dia** e não muda durante o dia.
- Encomendas adiadas têm o frete **recalculado** no dia seguinte, com o novo trânsito.

O jogador **pode ganhar mais ou menos do que gastou**:
- **ganha mais** se encontrar uma rota mais barata que a da BFS, se aproveitar a mesma viagem para várias entregas ou se usar a malha econômica;
- **ganha menos** se andar em zigue-zague, pegar estradas caras ou o destinatário estiver ausente.

---

## 7. Malha econômica (Prim – Árvore Geradora Mínima)

- A opção do menu roda o **algoritmo de Prim** a partir da Agência (vértice 0) e mostra as estradas da **árvore geradora mínima**: o conjunto de estradas mais barato que ainda liga todas as cidades.
- **Custa 5 de combustível.** Se o jogador não tiver 5, a opção é recusada.
- **Vale só para o dia atual.** No dia seguinte o trânsito muda e a malha é desativada.
- **Só pode ser usada uma vez por dia**, porque no mesmo dia o resultado seria igual.
- Enquanto está ativa, **as viagens por estradas da malha custam metade do peso**.
- Uma estrada A–B faz parte da malha se `pai[A] == B` ou `pai[B] == A`, onde `pai[]` é o vetor devolvido pelo Prim.
- O jogador decide **se vale a pena pagar** em cada dia, dependendo de quantas encomendas existem e de onde elas estão.

**Fonte:** o Prim será adaptado de BACKES, André. *Estrutura de Dados Descomplicada em Linguagem C*. 1. ed. Rio de Janeiro: LTC, 2016, capítulo de Grafos. A fonte também fica registrada em comentário no código, como pede a especificação.

---

## 8. Rastrear encomenda (Busca em largura)

- O jogador escolhe uma encomenda pendente do dia.
- A **busca em largura** a partir da **cidade atual** mostra:
  - a rota com **menos paradas** até o destino (ex.: `Agencia -> Ponta Grossa -> Cascavel`);
  - o número de paradas;
  - o **custo** dessa rota com os pesos do dia.
- **Rastrear não gasta combustível.**
- A BFS também é usada no cálculo do frete (seção 6).

---

## 9. Vitória

No **fim de cada dia**, antes de gerar o dia seguinte, é calculado:

```
encomendasAmanha = (encomendas do dia 1 + dia) + adiadas
```

O primeiro termo é a quantidade de encomendas novas do dia seguinte.

- Se **`encomendasAmanha > MAX_ENCOMENDAS`**, aparece **"Parabéns, você venceu!"** e o jogo termina com o resumo (seção 11).
- Senão, o próximo dia começa.

`MAX_ENCOMENDAS` é um `#define` com valor inicial **12**. Ele também é o tamanho dos vetores de encomendas. Como a conferência é feita **antes** de gerar as encomendas, os vetores nunca estouram.

---

## 10. Derrota

Depois de cada ação, se o dia ainda tem encomendas pendentes, o jogador **perde** quando as duas condições abaixo valem ao mesmo tempo:

- **nenhuma** encomenda pendente é para a cidade atual (ou seja, ele não pode entregar onde está);
- o combustível **não é suficiente para nenhuma estrada** que sai da cidade atual, já contando o desconto da malha, se ela estiver ativa.

Aparece a mensagem **"Seu caminhão ficou sem combustível. Fim de jogo!"** e o resumo.

---

## 11. Sair e resumo final

- A opção **0 – Sair** encerra o jogo a qualquer momento e mostra o resumo.
- O **resumo** (em vitória, derrota ou saída) mostra:
  - dias completos;
  - total de entregas feitas;
  - combustível restante.

---

## 12. Menu

A cada turno aparece o status e depois o menu:

```
DIA 2 | Combustivel: 62.0 | Local: Agencia | Malha: inativa
Encomendas hoje:
  1) Ponta Grossa       - frete   1.5 - pendente
  2) Cascavel           - frete  13.5 - pendente
  3) Cascavel           - frete  13.5 - pendente

1. ver mapa
2. viajar
3. entregar
4. rastrear encomenda (busca em largura)
5. planejar malha economica (Prim, custa 5)
6. regras
0. sair
opcao:
```

O menu segue o padrão dos outros projetos do repositório (`1.`, `2.`, … em minúsculas, `scanf` seguido de `setbuf(stdin, NULL)`). A situação de cada encomenda aparece como `pendente`, `entregue` ou `ausente (volta amanha)`.

- **2 – Viajar:** lista as estradas que saem da cidade atual com o número da cidade e o custo (`imprimeVizinhos_Grafo`), marcando com `*malha` as que têm desconto. O jogador digita o número da cidade.
- **4 – Rastrear:** pede o número da encomenda (o da lista) e mostra, por exemplo: `Agencia -> Curitiba -> Londrina`, `2 parada(s), custo 11.0 (sem desconto da malha)`.

- **1 – Ver mapa:** chama `imprime_Grafo(gr, nomes, pai)`. Mostra cada cidade, com o nome, e as estradas que saem dela, com o peso do dia. Se a malha estiver ativa, marca com `*` as estradas que fazem parte dela. Sem malha, a chamada passa `NULL` no lugar de `pai`:
  ```
  .Agencia, vinculado a: Ponta Grossa(Peso 7.00)*, Cascavel(Peso 10.00),
  .Ponta Grossa, vinculado a: Agencia(Peso 7.00)*, Cascavel(Peso 6.00), Londrina(Peso 3.00)*,
  * = estrada da malha economica
  ```
- **6 – Regras:** mostra um resumo destas regras no console.
- Os combustíveis e fretes são `float`, porque os pesos da base são `float` e o desconto da malha gera meios. Eles aparecem com 1 casa decimal.

---

## 13. Implementação

### Regras do repositório (`AGENTS.md`)
- **Preservar a base** da professora (`Grafo.c` / `Grafo.h`, código do André Backes). As funções existentes **não são alteradas**: `cria_Grafo`, `libera_Grafo`, `insereAresta`, `removeAresta`, `buscaProfundidade_Grafo`, `buscaLargura_Grafo`, `menorCaminho_Grafo`.
- **Exceção: `imprime_Grafo`** foi ajustada em vez de criar uma função nova de impressão. Ela passou a receber `nomes` (nome de cada cidade) e `pai` (resultado do Prim, para marcar a malha com `*`). Com `imprime_Grafo(gr, NULL, NULL)` a saída é **igual à original**, com números no lugar dos nomes e sem marcação.
- A `struct grafo` continua **só no `Grafo.c`**, e a `main` **não acessa** os campos internos.
- A **lógica fica no TAD**. A `main` fica só com o estado do jogo, o menu e o `switch`, **sem funções auxiliares**.
- Os arquivos originais estão em **Latin-1**, e é preciso **manter essa codificação** ao editar.

### Funções novas e ajustadas no TAD (`Grafo.h`)
```c
void  imprime_Grafo(Grafo *gr, char nomes[][20], int *pai);        // AJUSTADA: nomes e malha (NULL, NULL = original)
float pesoAresta_Grafo(Grafo *gr, int orig, int dest);              // peso da estrada, -1 se nao existe
void  geraMapa_Grafo(Grafo *gr, int extras);                       // mapa conexo aleatorio (secao 1)
void  sorteiaPesos_Grafo(Grafo *gr);                               // transito do dia (secao 3)
float custoViagem_Grafo(Grafo *gr, int orig, int dest, int *pai);  // peso da estrada (metade se for da malha), -1 se nao existe
float menorSaida_Grafo(Grafo *gr, int v, int *pai);                // estrada mais barata saindo de v (usada na derrota)
void  imprimeVizinhos_Grafo(Grafo *gr, int v, char nomes[][20], int *pai); // opcoes do "viajar", com custo
float rotaLargura_Grafo(Grafo *gr, int ini, int dest, int *ant);    // BFS: custo da rota de menos paradas, -1 se inalcancavel
int   imprimeRota_Grafo(int ini, int dest, int *ant, char nomes[][20]); // imprime a rota da BFS, retorna nro de paradas
void  arvoreGeradoraMinima_Grafo(Grafo *gr, int orig, int *pai);   // Prim (secao 7)
```

- Em todas as funções que recebem `pai`, passar `NULL` significa que a malha **não está ativa** (sem desconto e sem marcação).
- `rotaLargura_Grafo` é uma função **nova**, baseada na `buscaLargura_Grafo`. A original não serve como está: ela imprime a fila de debug, e o `visitado[]` dela guarda a ordem em que os vértices saem da fila, e não o número de paradas. A nova usa uma fila simples (cada vértice entra uma vez só), para assim que chega ao destino e depois volta pelo `ant[]` somando os pesos.
- `imprimeRota_Grafo` é recursiva: imprime primeiro o caminho até `ant[dest]` e depois o próprio `dest`, para a rota sair na ordem certa (origem → destino).
- No Prim, a variável `dest` é **inicializada** com `-1` para evitar o aviso do `-Wall`.

### Estado do jogo na `main`
| Variável | Uso |
|---|---|
| `n` | número de cidades |
| `dia` | dia atual |
| `combustivel` | combustível atual (`float`) |
| `atual` | cidade onde o caminhão está |
| `usouMalha` | 1 se a malha está ativa no dia |
| `pai[]` | resultado do Prim (`malloc(n)`) |
| `ant[]` | rota da BFS (`malloc(n)`) |
| `destino[]`, `frete[]`, `situacao[]` | encomendas do dia (`MAX_ENCOMENDAS`); `situacao`: pendente / entregue / adiada |
| `qtd` | quantidade de encomendas do dia |
| `novoDia` | 1 quando o próximo turno deve montar um dia novo (trânsito, encomendas, frete) |
| `fim` | 0 jogando, 1 vitória, 2 derrota, 3 saiu |
| `diasCompletos` | dias terminados (para o resumo) |
| `entregasTotal` | total de entregas feitas |
| `nomes[12][20]` | nomes das cidades |

Como a `main` não pode ter funções auxiliares, a montagem do dia fica dentro do próprio laço do menu: quando `novoDia == 1`, o início do laço sorteia o trânsito, coloca as adiadas no começo da lista, gera as novas e calcula os fretes. A conferência de fim do dia, vitória e derrota fica logo depois do `switch`.

### Compilação e testes
- Compilar com `gcc -std=c99 -Wall -Wextra *.c -o correios`.
- Durante o desenvolvimento, usar **`srand(1)`** para o mapa e os sorteios saírem sempre iguais e o `teste.txt` ser reproduzível. Na versão final, trocar por **`srand(time(NULL))`**.
- O `teste.txt` deve **terminar com `0`** (sair).
- Não rodar `./correios < teste.txt` direto, por causa do `setbuf(stdin, NULL)`. Use a task do Zed ou:
  ```
  while IFS= read -r l || [ -n "$l" ]; do printf '%s\n' "$l"; sleep 0.05; done < teste.txt | ./correios
  ```

---

## 14. Critérios de avaliação × onde cada um entra

| Critério | Peso | Onde entra no jogo |
|---|---|---|
| Estrutura de Dados e TAD | 1,0 | Base da professora preservada; funções novas no TAD; `struct` encapsulada |
| Modelagem do Jogo | 1,5 | Cidades e estradas como grafo ponderado, trânsito dinâmico e economia de combustível ("rotas dinâmicas", e não um labirinto) |
| Algoritmo de Busca | 1,0 | Busca em largura no **frete** e no **rastreio** |
| Árvore Geradora Mínima | 2,0 | Prim na **malha econômica**, com desconto real nas viagens; fonte citada em comentário |
| Interface e Usabilidade | 1,5 | Status a cada turno, tela de regras, mensagens claras, resumo final |
| Apresentação | 3,0 | Defesa oral |

---

## 15. Cronograma (1 semana)

| Dia | Tarefa |
|---|---|
| 1 | `pesoAresta_Grafo`, `geraMapa_Grafo`, `sorteiaPesos_Grafo`, ajuste do `imprime_Grafo` + testar a geração do mapa |
| 2 | `rotaLargura_Grafo` (BFS) |
| 3 | `arvoreGeradoraMinima_Grafo` (Prim) + comentário com a fonte |
| 4 | `main`: dificuldade, menu, viajar, entregar (10%), encomendas e frete |
| 5 | Fim do dia, vitória, derrota, rastreio, malha, tela de regras e resumo |
| 6 | Balancear os valores (tabela da seção 2 e `MAX_ENCOMENDAS`) + `teste.txt` |
| 7 | Revisar o código e preparar a defesa oral |

**Entrega:** 14/12/2026.
