# Resolução do Problema da Mochila 0/1 com MPI

Projeto em C para comparar uma busca sequencial com uma busca paralela/distribuída usando MPI. A estratégia inicial é força bruta: todas as `2^n` combinações são avaliadas, e o espaço de busca é dividido entre os processos MPI.

## 1. Requisitos

No Ubuntu/WSL:

```bash
sudo apt update
sudo apt install build-essential openmpi-bin libopenmpi-dev python3
```

## 2. Instância da versão MPI

A versão MPI utiliza uma instância definida diretamente em
`src/knapsack_mpi.c`, com a capacidade e os itens declarados no início da
função `main`. Para testar outros valores, altere essas declarações e
recompile o projeto.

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

Versão sequencial, que ainda utiliza um arquivo de entrada:

```bash
./bin/knapsack_seq instances/exemplo_20.txt
```

Versão MPI, que utiliza os itens definidos no código, com 2, 4 ou 8 processos:

```bash
mpirun -np 2 ./bin/knapsack_mpi
mpirun -np 4 ./bin/knapsack_mpi
mpirun -np 8 ./bin/knapsack_mpi
```

Se o Open MPI bloquear a execução com mais processos do que slots disponíveis, em um ambiente local de testes pode-se utilizar:

```bash
mpirun --use-hwthread-cpus -np 8 ./bin/knapsack_mpi instances/exemplo_20.txt
```

Isso permite usar os processadores lógicos disponíveis, mas não significa que existam oito núcleos físicos.

## 5. Gerar instâncias para a versão sequencial

O gerador usa uma semente fixa por padrão, então os mesmos parâmetros produzem a mesma instância:

```bash
python3 tools/generate_instance.py --items 25 --seed 42 --output instances/itens_25.txt
python3 tools/generate_instance.py --items 28 --seed 42 --output instances/itens_28.txt
python3 tools/generate_instance.py --items 30 --seed 42 --output instances/itens_30.txt
```

A capacidade é calculada como uma porcentagem da soma dos pesos. O padrão é 35%.

## 6. Como a distribuição funciona

Todos os processos MPI possuem a mesma capacidade e os mesmos itens, definidos
diretamente no código. O espaço de busca, com `2^n` combinações, é dividido de
forma simples: cada processo começa em um índice diferente e avança pulando a
quantidade de processos. Cada processo procura a melhor solução entre as
combinações que recebeu. Ao final, `MPI_Gather` reúne os melhores resultados
locais por `MPI_Send`/`MPI_Recv` e o processo 0 seleciona o melhor resultado
global. O processo 0 também executa sua própria parte da busca.

A enumeração usa uma máscara de bits: cada combinação é representada por um número, e cada bit indica se um item entra ou não na mochila. Para distribuir o trabalho, o processo 0 avalia as combinações 0, `quantidade_de_processos`, `2 * quantidade_de_processos` etc.; o processo 1 começa em 1; e assim por diante. Dessa forma, os processos dividem a busca sem que seja necessário criar estruturas complexas.

Em caso de empate, as implementações adotam a mesma regra: maior valor; depois menor peso; depois menor máscara de seleção. Isso torna o resultado determinístico e facilita a comparação.

## 7. Validação e experimento

Primeiro, execute a versão sequencial com uma instância e a versão MPI com os
valores equivalentes definidos em `src/knapsack_mpi.c`. Confira se elas
retornam o mesmo valor, peso e conjunto de itens:

```bash
./bin/knapsack_seq instances/exemplo_20.txt
mpirun -np 4 ./bin/knapsack_mpi
```

Depois repita com 1, 2, 4 e 8 processos e com instâncias de tamanhos diferentes. Anote os tempos e calcule:

- `Speedup = tempo_sequencial / tempo_MPI`
- `Eficiência = Speedup / quantidade_de_processos`

O tempo sequencial mede a busca. O tempo MPI informado mede a inicialização da comunicação, a distribuição dos dados, a busca paralela e a reunião dos resultados (a leitura do arquivo é excluída de ambos). Execute cada experimento várias vezes e use a média. Não presuma que oito processos serão mais rápidos: o notebook tem quatro núcleos físicos e o excesso de processos pode aumentar a disputa por CPU e memória.

## 8. Limitações e escopo

- Esta primeira implementação usa força bruta para encontrar a solução ótima; o número de combinações cresce exponencialmente.
- O limite técnico é 63 itens porque a quantidade total de combinações (`2^n`) também precisa ser representada em um inteiro sem sinal de 64 bits.
- O fato de usar MPI em um notebook demonstra comunicação entre processos com espaços de memória separados, mas não simula a latência de uma rede entre computadores físicos.
- A implementação não usa heurísticas nem interrompe a busca antecipadamente: todas as combinações atribuídas a cada processo são examinadas.
