#include "knapsack.h"

#include <errno.h>
#include <inttypes.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

static int analisar_token_u64(const char *token, uint64_t *valor) {
    if (token[0] == '-' || token[0] == '\0') {
        return 0;
    }
    errno = 0;
    char *fim_token = NULL;
    unsigned long long valor_analisado = strtoull(token, &fim_token, 10);
    if (errno != 0 || fim_token == token || *fim_token != '\0') {
        return 0;
    }
    *valor = (uint64_t)valor_analisado;
    return 1;
}

int carregar_instancia(const char *caminho, uint64_t *capacidade,
                       int *quantidade_itens, Item **itens,
                       char *erro, size_t tamanho_erro) {
    FILE *arquivo = fopen(caminho, "r");
    if (arquivo == NULL) {
        snprintf(erro, tamanho_erro, "não foi possível abrir '%s'", caminho);
        return 0;
    }

    char token_capacidade[64];
    int quantidade_lida = 0;
    if (fscanf(arquivo, "%63s %d", token_capacidade, &quantidade_lida) != 2 ||
        !analisar_token_u64(token_capacidade, capacidade)) {
        snprintf(erro, tamanho_erro,
                 "cabeçalho inválido; esperado: capacidade quantidade_de_itens");
        fclose(arquivo);
        return 0;
    }

    if (quantidade_lida < 1 || quantidade_lida > KNAPSACK_MAX_ITEMS) {
        snprintf(erro, tamanho_erro,
                 "a quantidade de itens deve estar entre 1 e %d",
                 KNAPSACK_MAX_ITEMS);
        fclose(arquivo);
        return 0;
    }

    Item *itens_carregados =
        calloc((size_t)quantidade_lida, sizeof(*itens_carregados));
    if (itens_carregados == NULL) {
        snprintf(erro, tamanho_erro,
                 "memória insuficiente para carregar os itens");
        fclose(arquivo);
        return 0;
    }

    uint64_t peso_total = 0;
    uint64_t valor_total = 0;
    for (int i = 0; i < quantidade_lida; ++i) {
        char token_peso[64];
        char token_valor[64];
        uint64_t peso = 0;
        uint64_t valor = 0;
        if (fscanf(arquivo, "%63s %63s", token_peso, token_valor) != 2 ||
            !analisar_token_u64(token_peso, &peso) ||
            !analisar_token_u64(token_valor, &valor)) {
            snprintf(erro, tamanho_erro,
                     "dados insuficientes ou inválidos no item %d", i + 1);
            free(itens_carregados);
            fclose(arquivo);
            return 0;
        }

        itens_carregados[i].peso = peso;
        itens_carregados[i].valor = valor;

        if (UINT64_MAX - peso_total < peso ||
            UINT64_MAX - valor_total < valor) {
            snprintf(erro, tamanho_erro,
                     "a soma dos pesos ou valores ultrapassa o limite de 64 bits");
            free(itens_carregados);
            fclose(arquivo);
            return 0;
        }
        peso_total += peso;
        valor_total += valor;
    }

    fclose(arquivo);
    *quantidade_itens = quantidade_lida;
    *itens = itens_carregados;
    return 1;
}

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
