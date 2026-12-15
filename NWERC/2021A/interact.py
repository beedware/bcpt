#!/usr/bin/env python3
"""Local judge for Access Denied."""

import argparse
import json
import math
import os
import re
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


def access_denied(io, case, _rng):
    """Check the protocol with fixed timing; do not simulate a timing leak."""
    pattern = r"[A-Za-z0-9]{1,20}"
    require(isinstance(case, str) and re.fullmatch(pattern, case),
            "case must be a 1–20 character alphanumeric string")
    for _ in range(2500):
        tokens = io.receive()
        require(len(tokens) == 1 and re.fullmatch(pattern, tokens[0]),
                "expected a 1–20 character alphanumeric guess")
        if tokens[0] == case:
            io.send("ACCESS GRANTED")
            return
        io.send("ACCESS DENIED (5 ms)")
    raise JudgeError("guess limit exceeded (2500)")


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
            samples = ["Hunter2"]
            require(1 <= options.sample <= len(samples), f"no sample {options.sample}")
            case = samples[options.sample - 1]
        with subprocess.Popen(command, stdin=subprocess.PIPE, stdout=subprocess.PIPE) as child:
            io = Interaction(child, options.timeout, options.trace)
            try:
                access_denied(io, case, None)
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
