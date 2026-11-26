#define _POSIX_C_SOURCE 200809L

#include "knapsack.h"
#include "knapsack_instance.h"

#include <inttypes.h>
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

static double segundos_atuais(void) {
    struct timespec valor_tempo;
    if (clock_gettime(CLOCK_MONOTONIC, &valor_tempo) != 0) {
        perror("clock_gettime");
        exit(EXIT_FAILURE);
    }
    return (double)valor_tempo.tv_sec + (double)valor_tempo.tv_nsec / 1e9;
}

int main(void) {
    const uint64_t capacidade = KNAPSACK_CAPACITY;
    const Item *itens = KNAPSACK_ITEMS;
    const int quantidade_itens = KNAPSACK_ITEM_COUNT;

    uint64_t combinacoes = UINT64_C(1) << quantidade_itens;
    double inicio = segundos_atuais();
    Solucao melhor = resolver_mochila(itens, quantidade_itens, capacidade, 0, 1);
    double tempo_decorrido = segundos_atuais() - inicio;

    printf("=== Mochila 0/1 — versão sequencial ===\n");
    printf("Itens: %d | Combinações avaliadas: %" PRIu64 "\n", quantidade_itens, combinacoes);
    imprimir_solucao(&melhor, itens, quantidade_itens, capacidade, tempo_decorrido, "Tempo de busca");

    return EXIT_SUCCESS;
}
