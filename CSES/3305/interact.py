#!/usr/bin/env python3
"""Local judge for K-th Highest Score."""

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


def queries(io, allowed, limit, reply):
    for count in range(limit + 1):
        tokens = io.receive()
        require(tokens, "expected a query or final answer")
        op, *args = tokens
        require(op == "!" or op in tuple(allowed), "unrecognized query")
        require(op == "!" or count < limit, f"query limit exceeded ({limit})")
        reply(op, args)
        if op == "!":
            return


def kth_score(io, case):
    require(isinstance(case, dict) and set(case) == {"finland", "sweden", "k"},
            'case must be {"finland": [...], "sweden": [...], "k": ...}')
    finland, sweden, k = case["finland"], case["sweden"], case["k"]
    require(isinstance(finland, list) and isinstance(sweden, list) and
            1 <= len(finland) == len(sweden) <= 100_000,
            "countries must have the same number of scores (1 through 100000)")
    scores = finland + sweden
    require(all(type(score) is int and 1 <= score <= 10**9 for score in scores) and
            len(set(scores)) == len(scores), "scores must be distinct integers in [1, 10^9]")
    n = len(finland)
    require(type(k) is int and 1 <= k <= 2 * n, "k must be in [1, 2n]")
    tables = {"F": sorted(finland, reverse=True), "S": sorted(sweden, reverse=True)}
    expected = sorted(scores, reverse=True)[k - 1]
    io.send(n, k)
    def reply(op, args):
        if op == "!":
            require(integers(args, 1, 1, 10**9) == [expected], "incorrect k-th score")
        else:
            i, = integers(args, 1, 1, n)
            io.send(tables[op][i - 1])
    queries(io, "FS", 100, reply)


def main():
    parser = argparse.ArgumentParser(usage="%(prog)s [options] -- command [args ...]")
    cases = parser.add_mutually_exclusive_group()
    cases.add_argument("--sample", type=int, default=1, help="sample number (default: 1)")
    cases.add_argument("--case", type=Path, help="load a custom case: JSON object with finland, sweden, and k")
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
            samples = [{'finland': [9, 4, 3], 'sweden': [8, 6, 1], 'k': 1}]
            require(1 <= options.sample <= len(samples), f"no sample {options.sample}")
            case = samples[options.sample - 1]
        with subprocess.Popen(command, stdin=subprocess.PIPE, stdout=subprocess.PIPE) as child:
            io = Interaction(child, options.timeout, options.trace)
            try:
                kth_score(io, case)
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
