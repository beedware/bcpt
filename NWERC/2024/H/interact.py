#!/usr/bin/env python3
"""Local judge for Hash Collision."""

from pathlib import Path
import sys

sys.path.insert(0, str(Path(__file__).resolve().parents[2]))
from _judge import integers, require, run_judge


def hash_collision(io, case, _rng):
    n = len(case)
    require(1 <= n <= 200_000, "function domain must be size 1–200000")
    jumps = [[0] + integers(case, n, 1, n)]
    for _ in range(n.bit_length() - 1):
        previous = jumps[-1]
        jumps.append([previous[i] for i in previous])
    io.send(n)
    for queries in range(1001):
        tokens = io.receive()
        require(tokens[:1] in (["?"], ["!"]), "expected ? c r or ! c r")
        final = tokens[0] == "!"
        require(final or queries < 1000, "query limit exceeded (1000)")
        c, r = integers(tokens[1:], 2, 1, n)
        for bit, jump in enumerate(jumps):
            if c & (1 << bit):
                r = jump[r]
        if final:
            require(r == c, "final answer must satisfy f^c(r) = c")
            return
        io.send(r)


if __name__ == "__main__":
    sys.exit(run_judge(__file__, hash_collision, samples=[[4, 3, 5, 2, 4, 6], [2, 4, 2, 2]]))
