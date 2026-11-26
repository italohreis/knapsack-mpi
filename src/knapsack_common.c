#include "knapsack.h"

#include <inttypes.h>
#include <stdio.h>

int solucao_eh_melhor(const Solucao *candidata, const Solucao *atual) {
    if (candidata->valor != atual->valor) {
        return candidata->valor > atual->valor;
    }
    if (candidata->peso != atual->peso) {
        return candidata->peso < atual->peso;
    }
    return candidata->mascara < atual->mascara;
}

static void considerar_solucao(uint64_t mascara, uint64_t peso,
                               uint64_t valor, uint64_t capacidade,
                               Solucao *melhor) {
    if (peso > capacidade) {
        return;
    }

    Solucao candidata = { .valor = valor, .peso = peso, .mascara = mascara };
    if (solucao_eh_melhor(&candidata, melhor)) {
        *melhor = candidata;
    }
}

Solucao resolver_mochila(const Item *itens, int quantidade_itens,
                         uint64_t capacidade, uint64_t primeiro_indice,
                         uint64_t passo) {
    Solucao melhor = { .valor = 0, .peso = 0, .mascara = 0 };
    uint64_t total_combinacoes = UINT64_C(1) << quantidade_itens;

    /*
     * Cada bit da máscara representa um item:
     * bit 0 = item 1, bit 1 = item 2, e assim por diante.
     */
    for (uint64_t mascara = primeiro_indice; mascara < total_combinacoes; mascara += passo) {
        uint64_t peso = 0;
        uint64_t valor = 0; 

        for (int i = 0; i < quantidade_itens; ++i) {
            if ((mascara & (UINT64_C(1) << i)) != 0) {
                peso += itens[i].peso;
                valor += itens[i].valor;
            }
        }

        considerar_solucao(mascara, peso, valor, capacidade, &melhor);
    }

    return melhor;
}

void imprimir_solucao(const Solucao *solucao, const Item *itens,
                      int quantidade_itens, uint64_t capacidade,
                      double tempo_decorrido, const char *rotulo_tempo) {
    printf("Melhor valor: %" PRIu64 "\n", solucao->valor);
    printf("Peso total:  %" PRIu64 " / %" PRIu64 "\n",
           solucao->peso, capacidade);
    printf("Itens escolhidos:");

    int selecionados = 0;
    for (int i = 0; i < quantidade_itens; ++i) {
        if ((solucao->mascara & (UINT64_C(1) << i)) != 0) {
            printf("\n  Item %d (peso=%" PRIu64 ", valor=%" PRIu64 ")",
                   i + 1, itens[i].peso, itens[i].valor);
            selecionados++;
        }
    }
    if (selecionados == 0) {
        printf(" nenhum (mochila vazia)");
    }

    printf("\nQuantidade de itens escolhidos: %d\n", selecionados);
    printf("%s: %.6f segundos\n", rotulo_tempo, tempo_decorrido);
}
