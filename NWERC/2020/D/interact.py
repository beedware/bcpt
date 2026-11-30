#!/usr/bin/env python3
"""Local judge for Dragon Balls."""

from pathlib import Path
import sys

sys.path.insert(0, str(Path(__file__).resolve().parents[2]))
from _judge import JudgeError, integers, require, run_judge


def dragon_balls(io, case, _rng):
    points = [tuple(integers(p, 2, 0, 10**6)) for p in case]
    remaining = set(points)
    require(1 <= len(points) <= 7 and len(points) == len(remaining),
            "a case needs 1–7 distinct ball locations")
    io.send(len(points))
    for _ in range(1000):
        x, y = integers(io.receive(), 2, 0, 10**6)
        distance = min((x - a)**2 + (y - b)**2 for a, b in remaining)
        io.send(distance)
        if distance == 0:
            remaining.remove((x, y))
            if not remaining:
                return
    raise JudgeError("query limit exceeded (1000)")


if __name__ == "__main__":
    sys.exit(run_judge(__file__, dragon_balls, samples=[[(4, 3)], [(5, 5), (4, 3)]]))
