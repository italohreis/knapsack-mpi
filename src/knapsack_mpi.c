#include "knapsack.h"

#include <inttypes.h>
#include <mpi.h>
#include <stdio.h>
#include <stdlib.h>

int main(int argc, char **argv) {
    MPI_Init(&argc, &argv);

    int classificacao = 0;
    int quantidade_processos = 0;
    MPI_Comm_rank(MPI_COMM_WORLD, &classificacao);
    MPI_Comm_size(MPI_COMM_WORLD, &quantidade_processos);

    double inicio_mpi = 0.0;
    int carregamento_ok = 1;
    uint64_t capacidade = 0;
    int quantidade_itens = 0;
    Item *itens = NULL;
    char erro[KNAPSACK_ERROR_SIZE] = {0};

    if (argc != 2) {
        carregamento_ok = 0;
        if (classificacao == 0) {
            snprintf(erro, sizeof(erro), "uso: %s <arquivo_de_instancia>", argv[0]);
        }
    } else if (classificacao == 0) {
        carregamento_ok = carregar_instancia(argv[1], &capacidade,&quantidade_itens, &itens, erro, sizeof(erro));
    }

    inicio_mpi = MPI_Wtime();
    MPI_Bcast(&carregamento_ok, 1, MPI_INT, 0, MPI_COMM_WORLD);
    if (!carregamento_ok) {
        if (classificacao == 0) {
            fprintf(stderr, "Erro: %s\n", erro);
        }
        free(itens);
        MPI_Finalize();
        return EXIT_FAILURE;
    }

    MPI_Bcast(&quantidade_itens, 1, MPI_INT, 0, MPI_COMM_WORLD);
    MPI_Bcast(&capacidade, 1, MPI_UINT64_T, 0, MPI_COMM_WORLD);

    if (classificacao != 0) {
        itens = calloc((size_t)quantidade_itens, sizeof(*itens));
    }
    int alocacao_ok = (itens != NULL);
    int todas_alocacoes_ok = 0;
    MPI_Allreduce(&alocacao_ok, &todas_alocacoes_ok, 1, MPI_INT, MPI_MIN, MPI_COMM_WORLD);
    if (!todas_alocacoes_ok) {
        if (classificacao == 0) {
            fprintf(stderr, "Erro: algum processo não conseguiu alocar memória.\n");
        }
        free(itens);
        MPI_Finalize();
        return EXIT_FAILURE;
    }

    /*
     * Item possui apenas dois inteiros de 64 bits. Como todos os processos
     * executam na mesma máquina, podemos enviar o bloco de memória diretamente.
     */
    MPI_Bcast(itens, quantidade_itens * (int)sizeof(Item), MPI_BYTE, 0, MPI_COMM_WORLD);

    const uint64_t total_combinacoes = UINT64_C(1) << quantidade_itens;
    /*
     * A divisão é simples: cada processo pega uma combinação e pula as
     * combinações dos outros processos.
     */
    Solucao melhor_local = resolver_mochila(itens, quantidade_itens, capacidade, (uint64_t)classificacao, (uint64_t)quantidade_processos);

    uint64_t resultado_local[3] = {melhor_local.valor, melhor_local.peso, melhor_local.mascara};
    uint64_t *todos_resultados = NULL;
    if (classificacao == 0) {
        todos_resultados = calloc((size_t)quantidade_processos * 3, sizeof(*todos_resultados));
        if (todos_resultados == NULL) {
            fprintf(stderr, "Erro: memória insuficiente para reunir os resultados.\n");
            MPI_Abort(MPI_COMM_WORLD, EXIT_FAILURE);
        }
    }

    MPI_Gather(resultado_local, 3, MPI_UINT64_T, todos_resultados, 3, MPI_UINT64_T, 0, MPI_COMM_WORLD);

    if (classificacao == 0) {
        Solucao melhor_global = {
            .valor = todos_resultados[0],
            .peso = todos_resultados[1],
            .mascara = todos_resultados[2]
        };

        for (int processo = 1; processo < quantidade_processos; ++process) {
            Solucao candidata = {
                .valor = todos_resultados[(size_t)processo * 3],
                .peso = todos_resultados[(size_t)processo * 3 + 1],
                .mascara = todos_resultados[(size_t)processo * 3 + 2]
            };
            if (solucao_eh_melhor(&candidata, &melhor_global)) {
                melhor_global = candidata;
            }
        }

        double tempo_decorrido = MPI_Wtime() - inicio_mpi;
        printf("=== Mochila 0/1 — versão MPI ===\n");
        printf("Itens: %d | Combinações: %" PRIu64 " | Processos: %d\n", quantidade_itens, total_combinacoes, quantidade_processos);
        imprimir_solucao(&melhor_global, itens, quantidade_itens, capacidade, tempo_decorrido, "Tempo MPI (busca + comunicação)");
    }

    free(todos_resultados);
    free(itens);
    MPI_Finalize();
    return EXIT_SUCCESS;
}
