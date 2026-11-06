#define _POSIX_C_SOURCE 200809L

#include "knapsack.h"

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

int main(int argc, char **argv) {
    if (argc != 2) {
        fprintf(stderr, "Uso: %s <arquivo_de_instancia>\n", argv[0]);
        return EXIT_FAILURE;
    }

    uint64_t capacidade = 0;
    int quantidade_itens = 0;
    Item *itens = NULL;
    char erro[KNAPSACK_ERROR_SIZE];

    if (!carregar_instancia(argv[1], &capacidade, &quantidade_itens, &itens, erro, sizeof(erro))) {
        fprintf(stderr, "Erro: %s\n", erro);
        return EXIT_FAILURE;
    }

    uint64_t combinacoes = UINT64_C(1) << quantidade_itens;
    double inicio = segundos_atuais();
    Solucao melhor = resolver_mochila(itens, quantidade_itens, capacidade, 0, 1);
    double tempo_decorrido = segundos_atuais() - inicio;

    printf("=== Mochila 0/1 — versão sequencial ===\n");
    printf("Itens: %d | Combinações avaliadas: %" PRIu64 "\n", quantidade_itens, combinacoes);
    imprimir_solucao(&melhor, itens, quantidade_itens, capacidade, tempo_decorrido, "Tempo de busca");

    free(itens);
    return EXIT_SUCCESS;
}
