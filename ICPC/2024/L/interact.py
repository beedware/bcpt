#!/usr/bin/env python3
"""Local judge for Where Am I Now?."""

import argparse
import json
import math
import os
import selectors
import subprocess
import sys
import time
from pathlib import Path


class JudgeError(Exception):
    pass


def require(condition, message):
    if not condition:
        raise JudgeError(message)


class Interaction:
    def __init__(self, child, timeout, trace):
        self.child = child
        self.timeout = timeout
        self.trace = trace
        self.pending = bytearray()
        self.selector = selectors.DefaultSelector()
        self.selector.register(child.stdout, selectors.EVENT_READ)

    def send(self, *values):
        line = " ".join(map(str, values))
        if self.trace:
            print(f"judge > {line}", file=sys.stderr)
        try:
            self.child.stdin.write((line + "\n").encode())
            self.child.stdin.flush()
        except BrokenPipeError:
            raise JudgeError("solution exited before receiving a reply") from None

    def read(self, deadline):
        if not self.selector.select(max(0, deadline - time.monotonic())):
            raise JudgeError("timed out waiting for the solution; flush its stdout")
        return os.read(self.child.stdout.fileno(), 65536)

    def receive(self):
        deadline = time.monotonic() + self.timeout
        while True:
            end = self.pending.find(b"\n")
            if end >= 0:
                break
            require(len(self.pending) <= 2_000_000, "solution line is too long")
            chunk = self.read(deadline)
            require(chunk, "solution exited before the interaction was complete")
            self.pending.extend(chunk)
        require(end <= 2_000_000, "solution line is too long")
        line = self.pending[:end].decode("ascii")
        del self.pending[:end + 1]
        if self.trace:
            print(f"solution > {line}", file=sys.stderr)
        return line.split()

    def finish(self):
        self.child.stdin.close()
        deadline = time.monotonic() + self.timeout
        require(not self.pending and not self.read(deadline),
                "solution printed extra output after the interaction")
        require(self.child.wait(timeout=max(0, deadline - time.monotonic())) == 0,
                "solution did not exit successfully")


def integers(tokens, count, lo, hi):
    require(len(tokens) == count, f"expected {count} integer(s)")
    values = list(map(int, tokens))
    require(all(lo <= n <= hi for n in values), f"integers must be in [{lo}, {hi}]")
    return values


def components(cells):
    remaining = set(cells)
    while remaining:
        start = remaining.pop()
        stack, component = [start], {start}
        while stack:
            r, c = stack.pop()
            for neighbor in ((r-1,c), (r+1,c), (r,c-1), (r,c+1)):
                if neighbor in remaining:
                    remaining.remove(neighbor)
                    component.add(neighbor)
                    stack.append(neighbor)
        yield component


def shape(points):
    top, left = min(r for r, _ in points), min(c for _, c in points)
    return frozenset((r-top,c-left) for r,c in points), top, left


def can_be_elsewhere(parts, current):
    # Rotated copies of the reachable component give identical observations.
    local = next(component for component in parts if current in component)
    origin = current
    shapes = [shape(component) for component in parts if len(component) == len(local)]
    for _ in range(4):
        normalized, top, left = shape(local)
        if any(candidate == normalized and
               (origin[0] - top + r, origin[1] - left + c) != current
               for candidate, r, c in shapes):
            return True
        local = {(-c,r) for r,c in local}
        origin = (-origin[1], origin[0])
    return False


def where_am_i(io, case):
    grid, start, facing = case["map"], case["start"], case["facing"]
    require(isinstance(grid, list) and 1 <= len(grid) <= 100 and
            isinstance(grid[0], str) and 1 <= len(grid[0]) <= 100 and
            all(isinstance(row, str) and len(row) == len(grid[0]) and set(row) <= {".", "#"}
                for row in grid), "expected a rectangular map of dots and hashes, up to 100×100")
    cells = {(r, c) for r, row in enumerate(grid, 1) for c, cell in enumerate(row, 1) if cell == "."}
    pos = tuple(start)
    require(pos in cells and facing in ("N", "E", "S", "W"), "invalid start or facing")
    direction = "NESW".index(facing)
    vectors = ((-1,0), (0,1), (1,0), (0,-1))
    io.send(len(grid), len(grid[0]))
    for row in grid:
        io.send(row)
    for _ in range(100_000):
        dr, dc = vectors[direction]
        r, c = pos
        distance = 0
        while (r + dr, c + dc) in cells:
            r, c = r + dr, c + dc
            distance += 1
        io.send(distance)
        command = io.receive()
        if command == ["left"]:
            direction = (direction - 1) % 4
        elif command == ["right"]:
            direction = (direction + 1) % 4
        elif command == ["step"]:
            require(distance > 0, "cannot step into a wall")
            pos = (pos[0] + dr, pos[1] + dc)
        elif command[:1] == ["yes"]:
            require(tuple(integers(command[1:], 2, 1, 100)) == pos, "incorrect position")
            return
        elif command == ["no"]:
            require(can_be_elsewhere(list(components(cells)), pos), "the position can be determined")
            return
        else:
            raise JudgeError("expected left, right, step, yes row col, or no")
    raise JudgeError("round limit exceeded (100000)")


def main():
    parser = argparse.ArgumentParser(usage="%(prog)s [options] -- command [args ...]")
    cases = parser.add_mutually_exclusive_group()
    cases.add_argument("--sample", type=int, default=1, help="sample number (default: 1)")
    cases.add_argument("--case", type=Path, help="load a custom case: JSON object with map, 1-based start, and facing (N/E/S/W)")
    parser.add_argument("--timeout", type=float, default=5,
                        help="seconds per reply (default: 5)")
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
            samples = [{'map': ['##.', '#..', '...'], 'start': [3, 2], 'facing': 'W'}, {'map': ['##.##', '###.#', '.#.##'], 'start': [1, 3], 'facing': 'N'}, {'map': ['#', '.'], 'start': [2, 1], 'facing': 'N'}]
            require(1 <= options.sample <= len(samples), f"no sample {options.sample}")
            case = samples[options.sample - 1]
        with subprocess.Popen(command, stdin=subprocess.PIPE, stdout=subprocess.PIPE) as child:
            io = Interaction(child, options.timeout, options.trace)
            try:
                where_am_i(io, case)
                io.finish()
            finally:
                io.selector.close()
                if child.poll() is None:
                    child.kill()
        print("PASS")
        return 0
    except (JudgeError, ValueError, TypeError, KeyError, OSError, subprocess.TimeoutExpired) as error:
        print(f"FAIL: {error}", file=sys.stderr)
        return 1


if __name__ == "__main__":
    sys.exit(main())
