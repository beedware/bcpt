#!/usr/bin/env python3
"""Local judge for Boredom Buster."""

from pathlib import Path
import sys

sys.path.insert(0, str(Path(__file__).resolve().parents[2]))
from _judge import integers, require, run_judge


def boredom_buster(io, case, rng):
    if type(case) is int:
        require(2 <= case <= 100_000 and case % 2 == 0, "invalid deck size")
        deck = [i // 2 + 1 for i in range(case)]
        rng.shuffle(deck)
    else:
        deck = list(case)
    n = len(deck)
    require(2 <= n <= 100_000 and n % 2 == 0, "invalid deck size")
    require(sorted(deck) == [i // 2 + 1 for i in range(n)],
            "deck must contain two of each card")
    io.send(n)
    for moves in range(92_001):
        tokens = io.receive()
        if tokens[:1] == ["!"]:
            require(integers(tokens[1:], n, 1, n // 2) == deck,
                    "incorrect final card order")
            return
        require(tokens[:1] == ["?"], "expected ? x y or ! followed by the deck")
        require(moves < 92_000, "move limit exceeded (92000)")
        x, y = integers(tokens[1:], 2, 1, n)
        require(x != y, "card positions must differ")
        x, y = x - 1, y - 1
        a, b = deck[x], deck[y]
        io.send(*(a, b) if rng.randrange(2) else (b, a))
        if rng.randrange(2):
            deck[x], deck[y] = b, a


if __name__ == "__main__":
    sys.exit(run_judge(__file__, boredom_buster, samples=[6, 100_000], seed_help="control the shuffle"))
