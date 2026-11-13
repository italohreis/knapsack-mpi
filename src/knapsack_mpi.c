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

    const uint64_t capacidade = 50;
    const Item itens[] = {
        { .peso = 10, .valor = 60 },
        { .peso = 20, .valor = 100 },
        { .peso = 30, .valor = 120 },
        { .peso = 15, .valor = 80 },
        { .peso = 5, .valor = 30 }
    };
    const int quantidade_itens = (int)(sizeof(itens) / sizeof(itens[0]));
    const double inicio_mpi = MPI_Wtime();
    const uint64_t total_combinacoes = UINT64_C(1) << quantidade_itens;

    if (classificacao == 0) {
        /*
         * O mestre envia a cada trabalhador sua tarefa. A tarefa é definida
         * por um índice inicial e pelo passo usado na busca.
         */
        uint64_t tarefa[2] = {0, (uint64_t)quantidade_processos};
        for (int processo = 1; processo < quantidade_processos; ++processo) {
            tarefa[0] = (uint64_t)processo;
            MPI_Send(tarefa, 2, MPI_UINT64_T, processo, 0, MPI_COMM_WORLD);
        }

        Solucao melhor_global = resolver_mochila(itens, quantidade_itens, capacidade, 0, tarefa[1]);

        for (int processo = 1; processo < quantidade_processos; ++processo) {
            uint64_t resultado[3];
            MPI_Recv(resultado, 3, MPI_UINT64_T, processo, 1, MPI_COMM_WORLD, MPI_STATUS_IGNORE);

            Solucao candidata = {
                .valor = resultado[0],
                .peso = resultado[1],
                .mascara = resultado[2]
            };
            if (solucao_eh_melhor(&candidata, &melhor_global)) {
                melhor_global = candidata;
            }
        }

        double tempo_decorrido = MPI_Wtime() - inicio_mpi;
        printf("=== Mochila 0/1 — versão MPI ===\n");
        printf("Itens: %d | Combinações: %" PRIu64 " | Processos: %d\n", quantidade_itens, total_combinacoes, quantidade_processos);
        imprimir_solucao(&melhor_global, itens, quantidade_itens, capacidade, tempo_decorrido, "Tempo MPI (busca + comunicação)");
    } else {
        uint64_t tarefa[2];
        MPI_Recv(tarefa, 2, MPI_UINT64_T, 0, 0, MPI_COMM_WORLD, MPI_STATUS_IGNORE);

        Solucao melhor_local = resolver_mochila(itens, quantidade_itens, capacidade, tarefa[0], tarefa[1]);
        uint64_t resultado_local[3] = {
            melhor_local.valor,
            melhor_local.peso,
            melhor_local.mascara
        };

        MPI_Send(resultado_local, 3, MPI_UINT64_T, 0, 1, MPI_COMM_WORLD);
    }

    MPI_Finalize();
    return EXIT_SUCCESS;
}
