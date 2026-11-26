# Resolução do Problema da Mochila 0/1 com MPI

Projeto em C para comparar uma busca sequencial com uma busca paralela/distribuída usando MPI. A estratégia inicial é força bruta: todas as `2^n` combinações são avaliadas, e o espaço de busca é dividido entre os processos MPI.

## 1. Requisitos

No Ubuntu/WSL:

```bash
sudo apt update
sudo apt install build-essential openmpi-bin libopenmpi-dev
```

## 2. Instância do problema

As versões sequencial e MPI utilizam a mesma instância, definida em
`include/knapsack_instance.h`. A instância atual tem 25 itens e capacidade 50,
totalizando 33.554.432 combinações. Para testar outros valores, altere a
capacidade ou os itens nesse arquivo e recompile o projeto.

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

Todos os processos usam os mesmos dados, definidos em
`include/knapsack_instance.h`. O processo 0 envia tarefas aos trabalhadores com
`MPI_Send` e também calcula uma parte da busca. Cada trabalhador recebe sua
tarefa com `MPI_Recv`, calcula sua melhor solução e a envia de volta. O processo
0 recebe os resultados e seleciona a melhor solução global.

A busca é dividida entre os processos; cada um começa em um ponto diferente e
avança pelo total de processos. Em caso de empate, vence a solução de maior
valor e, depois, de menor peso.