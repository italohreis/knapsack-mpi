#ifndef KNAPSACK_H
#define KNAPSACK_H

#include <stddef.h>
#include <stdint.h>

#define KNAPSACK_MAX_ITEMS 63
#define KNAPSACK_ERROR_SIZE 256

typedef struct {
    uint64_t peso;
    uint64_t valor;
} Item;

typedef struct {
    uint64_t valor;
    uint64_t peso;
    uint64_t mascara;
} Solucao;

int carregar_instancia(const char *caminho, uint64_t *capacidade,
                       int *quantidade_itens, Item **itens,
                       char *erro, size_t tamanho_erro);

Solucao resolver_mochila(const Item *itens, int quantidade_itens,
                         uint64_t capacidade, uint64_t primeiro_indice,
                         uint64_t passo);

int solucao_eh_melhor(const Solucao *candidata, const Solucao *atual);

void imprimir_solucao(const Solucao *solucao, const Item *itens,
                      int quantidade_itens, uint64_t capacidade,
                      double tempo_decorrido, const char *rotulo_tempo);

#endif
