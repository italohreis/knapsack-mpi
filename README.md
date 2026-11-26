# Resolução do Problema da Mochila 0/1 com MPI

Projeto em C para comparar uma busca sequencial com uma busca paralela/distribuída usando MPI. A estratégia inicial é força bruta: todas as `2^n` combinações são avaliadas, e o espaço de busca é dividido entre os processos MPI.

## 1. Requisitos

No Ubuntu/WSL:

```bash
sudo apt update
sudo apt install build-essential openmpi-bin libopenmpi-dev
```

## 2. Instância do problema

As versões sequencial e MPI utilizam a mesma instância definida diretamente no
código-fonte, com a capacidade e os itens declarados no início da função `main`
de cada programa. A instância atual usa 25 itens e capacidade 50, totalizando
33.554.432 combinações. Esse tamanho foi escolhido para que a busca seja suficientemente
longa para demonstrar o speedup sem tornar a execução inviável. Para testar
outros valores, altere essas declarações nas duas versões e recompile o projeto.

A implementação aceita de 1 a 63 itens. Pesos e valores devem ser inteiros não
negativos e suas somas devem caber em um inteiro sem sinal de 64 bits.

## 3. Compilação

Compilar as duas versões:

```bash
make
```

Ou compilar apenas uma:

```bash
make sequential
make mpi
```

Os executáveis ficam em `bin/`.

## 4. Execução

Versão sequencial, que utiliza os itens definidos no código:

```bash
./bin/knapsack_seq
```

Versão MPI, que utiliza os itens definidos no código, com 2, 4 ou 8 processos:

```bash
mpirun -np 2 ./bin/knapsack_mpi
mpirun -np 4 ./bin/knapsack_mpi
mpirun -np 8 ./bin/knapsack_mpi
```

Se o Open MPI bloquear a execução com mais processos do que slots disponíveis, em um ambiente local de testes pode-se utilizar:

```bash
mpirun --use-hwthread-cpus -np 8 ./bin/knapsack_mpi
```

Isso permite usar os processadores lógicos disponíveis, mas não significa que existam oito núcleos físicos.

## 5. Como a distribuição funciona

Todos os processos MPI possuem a mesma capacidade e os mesmos itens, definidos
diretamente no código. O espaço de busca, com `2^n` combinações, é dividido de
forma simples: cada processo começa em um índice diferente e avança pulando a
quantidade de processos. Cada processo procura a melhor solução entre as
combinações que recebeu. Ao final, `MPI_Gather` reúne os melhores resultados
locais por `MPI_Send`/`MPI_Recv` e o processo 0 seleciona o melhor resultado
global. O processo 0 também executa sua própria parte da busca.

A enumeração usa uma máscara de bits: cada combinação é representada por um número, e cada bit indica se um item entra ou não na mochila. Para distribuir o trabalho, o processo 0 avalia as combinações 0, `quantidade_de_processos`, `2 * quantidade_de_processos` etc.; o processo 1 começa em 1; e assim por diante. Dessa forma, os processos dividem a busca sem que seja necessário criar estruturas complexas.

Em caso de empate, as implementações adotam a mesma regra: maior valor; depois menor peso; depois menor máscara de seleção. Isso torna o resultado determinístico e facilita a comparação.