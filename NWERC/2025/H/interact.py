#!/usr/bin/env python3
"""Local judge for Hasty Haul."""

from pathlib import Path
import math
import re
import sys

sys.path.insert(0, str(Path(__file__).resolve().parents[2]))
from _judge import JudgeError, require, run_judge


def hasty_haul_sample(text):
    lines = iter(text.splitlines())
    rooms = []
    for _ in range(int(next(lines))):
        height, _, _ = map(int, next(lines).split())
        rooms.append([next(lines) for _ in range(height)])
    return rooms


def hasty_haul(passes, case, _seed):
    require(isinstance(case, list) and 1 <= len(case) <= 10_000,
            "case must contain 1–10000 room layouts")
    rooms = []
    for i, room in enumerate(case, 1):
        require(isinstance(room, list) and 1 <= len(room) <= 8 and
                all(isinstance(row, str) and re.fullmatch(r"[.#]{1,8}", row)
                    and len(row) == len(room[0]) for row in room),
                f"room {i}: expected a rectangular board of '.' and '#'")
        board = tuple(room)
        k = sum(row.count("#") for row in board)
        require(0 < k < len(board) * len(board[0]), f"room {i}: need a piece and an empty cell")
        rooms.append(board)

    seen = {}

    def moves(boards):
        lines = [str(len(boards))]
        for board in boards:
            lines.append(f"{len(board)} {len(board[0])} {sum(row.count('#') for row in board)}")
            lines.extend(board)
        tokens = iter(passes.run("\n".join(lines) + "\n"))
        results = []
        for i, board in enumerate(boards, 1):
            label = f"pass {passes.number}, room {i}"
            h, w = len(board), len(board[0])
            k = sum(row.count("#") for row in board)
            # The room states form a connected vertex-transitive Johnson graph:
            # a perfect matching exists exactly when its number of vertices is even.
            risky = math.comb(h * w, k) % 2 == 1
            first = next(tokens, None)
            require(first is not None, f"{label}: missing output")
            if first == "risky":
                require(risky, f"{label}: a valid strategy exists")
                updated = None
            else:
                require(not risky, f"{label}: expected risky")
                try:
                    source_row, source_col, dest_row, dest_col = (
                        int(token) for token in [first] + [next(tokens, "") for _ in range(3)]
                    )
                except ValueError:
                    raise JudgeError(f"{label}: expected four integer coordinates") from None
                require(1 <= source_row <= h and 1 <= dest_row <= h and
                        1 <= source_col <= w and 1 <= dest_col <= w,
                        f"{label}: move is outside the room")
                sr, sc, dr, dc = source_row - 1, source_col - 1, dest_row - 1, dest_col - 1
                require(board[sr][sc] == "#" and board[dr][dc] == ".",
                        f"{label}: move must take a piece to an empty cell")
                update = [list(row) for row in board]
                update[sr][sc], update[dr][dc] = ".", "#"
                updated = tuple("".join(row) for row in update)
            require(seen.setdefault(board, updated) == updated,
                    f"{label}: inconsistent result for the same board")
            results.append(updated)
        require(next(tokens, None) is None, f"pass {passes.number}: extra output")
        return results

    moved = [(i, original, updated) for i, (original, updated)
             in enumerate(zip(rooms, moves(rooms)), 1) if updated is not None]
    if moved:
        restored = moves([updated for _, _, updated in moved])
        for (i, original, _), result in zip(moved, restored):
            require(result == original, f"pass 2: did not restore room {i} from pass 1")


if __name__ == "__main__":
    sys.exit(run_judge(__file__, hasty_haul, sample_parser=hasty_haul_sample))
