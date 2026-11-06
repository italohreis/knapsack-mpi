#!/usr/bin/env python3
"""Gera instâncias reproduzíveis para o Problema da Mochila 0/1."""

import argparse
import random
from pathlib import Path


def main() -> None:
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("--items", type=int, default=20,
                        help="quantidade de itens (1 a 63; padrão: 20)")
    parser.add_argument("--capacity-percent", type=int, default=35,
                        help="capacidade como %% da soma dos pesos (padrão: 35)")
    parser.add_argument("--seed", type=int, default=42,
                        help="semente aleatória para reproduzir a instância")
    parser.add_argument("--output", type=Path, default=Path("instances/generated.txt"),
                        help="arquivo de saída")
    args = parser.parse_args()

    if not 1 <= args.items <= 63:
        parser.error("--items deve estar entre 1 e 63")
    if not 1 <= args.capacity_percent <= 100:
        parser.error("--capacity-percent deve estar entre 1 e 100")

    rng = random.Random(args.seed)
    itens = [(rng.randint(1, 100), rng.randint(1, 150))
             for _ in range(args.items)]
    capacidade = max(1, sum(peso for peso, _ in itens)
                     * args.capacity_percent // 100)

    args.output.parent.mkdir(parents=True, exist_ok=True)
    with args.output.open("w", encoding="utf-8") as output:
        output.write(f"{capacidade} {args.items}\n")
        for peso, valor in itens:
            output.write(f"{peso} {valor}\n")

    print(f"Instância criada: {args.output}")
    print(f"Itens: {args.items} | Capacidade: {capacidade} | Semente: {args.seed}")


if __name__ == "__main__":
    main()
