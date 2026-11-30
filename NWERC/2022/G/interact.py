#!/usr/bin/env python3
"""Local judge for Going in Circles."""

from pathlib import Path
import sys

sys.path.insert(0, str(Path(__file__).resolve().parents[2]))
from _judge import JudgeError, integers, require, run_judge


def going_in_circles(io, case, _rng):
    lights = list(case)
    n = len(lights)
    require(3 <= n <= 5000 and all(type(bit) is int and bit in (0, 1) for bit in lights),
            "case must contain 3–5000 light states (0 or 1)")
    pos = 0
    io.send(lights[pos])
    for moves in range(3 * n + 501):
        tokens = io.receive()
        if tokens[:1] == ["!"]:
            require(integers(tokens[1:], 1, 3, 5000) == [n],
                    "incorrect number of carriages")
            return
        require(moves < 3 * n + 500, "move limit exceeded (3n + 500)")
        require(len(tokens) == 2 and tokens[0] == "?",
                "expected ? left, ? right, ? flip, or ! n")
        action = tokens[1]
        if action == "left":
            pos = (pos - 1) % n
        elif action == "right":
            pos = (pos + 1) % n
        elif action == "flip":
            lights[pos] ^= 1
        else:
            raise JudgeError(f"unknown move: {action}")
        io.send(lights[pos])


if __name__ == "__main__":
    sys.exit(run_judge(__file__, going_in_circles, samples=[[0, 1, 1]]))
