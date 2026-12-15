#!/usr/bin/env python3
"""Local judge for Hasty Haul."""

import argparse
import json
import math
import re
import subprocess
import sys
from pathlib import Path


class JudgeError(Exception):
    pass


def require(condition, message):
    if not condition:
        raise JudgeError(message)


class Passes:
    def __init__(self, command, timeout, trace):
        self.command = command
        self.timeout = timeout
        self.trace = trace
        self.number = 0

    def run(self, data):
        self.number += 1
        if self.trace:
            print(f"Pass {self.number} input:\n{data}", end="", file=sys.stderr)
        try:
            result = subprocess.run(
                self.command, input=data, text=True, stdout=subprocess.PIPE,
                timeout=self.timeout,
            )
        except subprocess.TimeoutExpired:
            raise JudgeError(f"pass {self.number} timed out") from None
        require(result.returncode == 0,
                f"pass {self.number}: solution exited with status {result.returncode}")
        if self.trace:
            print(f"Pass {self.number} output:\n{result.stdout.rstrip()}", file=sys.stderr)
        return result.stdout.split()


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


def main():
    parser = argparse.ArgumentParser(usage="%(prog)s [options] -- command [args ...]")
    cases = parser.add_mutually_exclusive_group()
    cases.add_argument("--sample", type=int, default=1, help="sample number (default: 1)")
    cases.add_argument("--case", type=Path, help="load a custom case from JSON")
    parser.add_argument("--timeout", type=float, default=5,
                        help="seconds per reply or pass (default: 5)")
    parser.add_argument("--trace", action="store_true", help="print judge and solution I/O")

    args = sys.argv[1:]
    split = args.index("--") if "--" in args else len(args)
    options = parser.parse_args(args[:split])
    command = args[split + 1:]
    if not command:
        parser.error("provide the solution command after --")
    if not math.isfinite(options.timeout) or options.timeout <= 0:
        parser.error("--timeout must be positive and finite")

    try:
        if options.case:
            case = json.loads(options.case.read_text())
        else:
            sample = Path(__file__).resolve().with_name(f"{options.sample}.inp")
            require(options.sample >= 1 and sample.is_file(), f"no sample {options.sample}")
            case = hasty_haul_sample(sample.read_text())
        hasty_haul(Passes(command, options.timeout, options.trace), case, None)
        print("PASS")
        return 0
    except (JudgeError, ValueError, TypeError, KeyError, OSError, subprocess.TimeoutExpired) as error:
        print(f"FAIL: {error}", file=sys.stderr)
        return 1


if __name__ == "__main__":
    sys.exit(main())
