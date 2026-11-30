#!/usr/bin/env python3
"""Local judge for Lateral Damage."""

from pathlib import Path
import sys

sys.path.insert(0, str(Path(__file__).resolve().parents[2]))
from _judge import JudgeError, integers, require, run_judge


def lateral_damage(io, case, _rng):
    n, ships = case["size"], case["ships"]
    require(type(n) is int and 5 <= n <= 100 and 1 <= len(ships) <= 10,
            "case must specify grid size 5–100 and 1–10 ships")
    cells = {}
    for i, (x, y, direction) in enumerate(ships):
        require(direction in ("H", "V"), "ship direction must be H or V")
        for j in range(5):
            cell = (x + j * (direction == "V"), y + j * (direction == "H"))
            require(all(1 <= c <= n for c in cell) and cell not in cells,
                    "ship is out of bounds or overlaps another ship")
            cells[cell] = i
    hits = [0] * len(ships)
    io.send(n, len(ships))
    for _ in range(2500):
        shot = tuple(integers(io.receive(), 2, 1, n))
        i = cells.pop(shot, None)
        if i is None:
            io.send("miss")
        else:
            hits[i] += 1
            io.send("sunk" if hits[i] == 5 else "hit")
            if not cells:
                return
    raise JudgeError("shot limit exceeded (2500)")


if __name__ == "__main__":
    sys.exit(run_judge(__file__, lateral_damage, samples=[{"size": 7, "ships": [(1, 3, "V"), (6, 2, "H")]}]))
