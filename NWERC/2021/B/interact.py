#!/usr/bin/env python3
"""Local judge for Boredom Buster."""

import argparse
import json
import math
import os
import random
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


def main():
    parser = argparse.ArgumentParser(usage="%(prog)s [options] -- command [args ...]")
    cases = parser.add_mutually_exclusive_group()
    cases.add_argument("--sample", type=int, default=1, help="sample number (default: 1)")
    cases.add_argument("--case", type=Path, help="load a custom case from JSON")
    parser.add_argument("--seed", type=int, help="control the shuffle")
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
    seed = getattr(options, "seed", None)

    try:
        if options.case:
            case = json.loads(options.case.read_text())
        else:
            samples = [6, 100_000]
            require(1 <= options.sample <= len(samples), f"no sample {options.sample}")
            case = samples[options.sample - 1]
        with subprocess.Popen(command, stdin=subprocess.PIPE, stdout=subprocess.PIPE) as child:
            io = Interaction(child, options.timeout, options.trace)
            try:
                boredom_buster(io, case, random.Random(seed or 0))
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
