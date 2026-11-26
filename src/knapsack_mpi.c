#include "knapsack.h"
#include "knapsack_instance.h"

#include <inttypes.h>
#include <mpi.h>
#include <stdio.h>
#include <stdlib.h>

int main(int argc, char **argv) {
    MPI_Init(&argc, &argv);

    int id_processo = 0;
    int quantidade_processos = 0;
    MPI_Comm_rank(MPI_COMM_WORLD, &id_processo);
    MPI_Comm_size(MPI_COMM_WORLD, &quantidade_processos);

    const uint64_t capacidade = KNAPSACK_CAPACITY;
    const Item *itens = KNAPSACK_ITEMS;
    const int quantidade_itens = KNAPSACK_ITEM_COUNT;
    const double inicio_mpi = MPI_Wtime();
    const uint64_t total_combinacoes = UINT64_C(1) << quantidade_itens;

    if (id_processo == 0) {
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

        printf("Processo 0 retornou: valor=%" PRIu64 ", peso=%" PRIu64 ", mascara=%" PRIu64 "\n", melhor_global.valor, melhor_global.peso, melhor_global.mascara);

        for (int processo = 1; processo < quantidade_processos; ++processo) {
            uint64_t resultado[3];
            MPI_Recv(resultado, 3, MPI_UINT64_T, processo, 1, MPI_COMM_WORLD, MPI_STATUS_IGNORE);

            printf("Processo %d retornou: valor=%" PRIu64 ", peso=%" PRIu64 ", mascara=%" PRIu64 "\n", processo, resultado[0], resultado[1], resultado[2]);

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
        printf("\n=== Mochila 0/1 — versão MPI ===\n");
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
