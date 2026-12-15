#!/usr/bin/env python3
"""Local judge for QC QC."""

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


def quality_control(io, case):
    require(isinstance(case, list) and 1 <= len(case) <= 500, "expected 1–500 batches")
    batches = []
    for batch in case:
        state = batch["working"]
        require(isinstance(state, str) and 1 <= len(state) <= 100 and
                set(state) <= {"0", "1"} and state.count("1") > len(state) // 2,
                "working must be a binary string with a strict majority of ones")
        choices = batch.get("faulty_reports", {})
        require(isinstance(choices, dict), "faulty_reports must be a JSON object")
        for machine, row in choices.items():
            require(machine.isdecimal() and 1 <= int(machine) <= len(state) and
                    state[int(machine) - 1] == "0" and isinstance(row, str) and
                    len(row) == len(state) and set(row) <= {"0", "1"},
                    "each faulty machine's reports must contain one bit per target")
        batches.append((state, choices))
    io.send(len(batches))
    for state, choices in batches:
        n = len(state)
        io.send(n)
        for turn in range(13):
            command = io.receive()
            if command[:1] == ["answer"]:
                require(command[1:] == [state], "incorrect batch classification")
                break
            require(command[:1] == ["test"] and turn < 12,
                    "expected test within the 12-round limit, or answer")
            targets = integers(command[1:], n, 0, n)
            positive = [target for target in targets if target]
            require(len(set(positive)) == len(positive), "a machine cannot be tested twice in a round")
            require(all(machine != target for machine, target in enumerate(targets, 1)),
                    "a machine cannot test itself")
            io.send("".join(choices.get(str(i), state)[target - 1] if target else "-"
                            for i, target in enumerate(targets, 1)))


def main():
    parser = argparse.ArgumentParser(usage="%(prog)s [options] -- command [args ...]")
    cases = parser.add_mutually_exclusive_group()
    cases.add_argument("--sample", type=int, default=1, help="sample number (default: 1)")
    cases.add_argument("--case", type=Path, help="load a custom case: JSON array of batches with working and optional faulty_reports")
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
            samples = [[{'working': '10101', 'faulty_reports': {'2': '00110', '4': '10101'}}], [{'working': '1111'}, {'working': '0101110', 'faulty_reports': {'1': '0001110', '3': '0100110', '7': '0101110'}}]]
            require(1 <= options.sample <= len(samples), f"no sample {options.sample}")
            case = samples[options.sample - 1]
        with subprocess.Popen(command, stdin=subprocess.PIPE, stdout=subprocess.PIPE) as child:
            io = Interaction(child, options.timeout, options.trace)
            try:
                quality_control(io, case)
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
