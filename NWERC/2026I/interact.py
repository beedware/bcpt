#!/usr/bin/env python3
"""Local judge for Involuted Interference."""

import argparse
import json
import math
import random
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


def involuted_interference(passes, case, seed):
    require(isinstance(case, list) and len(case) == 2 and
            all(isinstance(s, str) and re.fullmatch(r"[01]{1,250}", s) for s in case),
            "case must be a JSON list of two bitstrings of length 1–250")
    rng = random.Random(seed)
    signals = []
    for role, message in zip(("Alice", "Bob"), case):
        output = passes.run(f"{role}\n{message}\n")
        require(len(output) == 1 and re.fullmatch(r"[01]{1,2026}", output[0]),
                f"{role}: expected one bitstring of length 1–2026")
        signal = output[0]
        offset = rng.randrange(len(signal)) if seed is not None else 0
        signals.append([signal[(offset + i) % len(signal)] for i in range(2026)])
    merged = "".join("1" if "1" in pair else "0" for pair in zip(*signals))
    require(passes.run(f"Carol\n{merged}\n") == case,
            "Carol: decoded messages do not match Alice's and Bob's originals")


def main():
    parser = argparse.ArgumentParser(usage="%(prog)s [options] -- command [args ...]")
    cases = parser.add_mutually_exclusive_group()
    cases.add_argument("--sample", type=int, default=1, help="sample number (default: 1)")
    cases.add_argument("--case", type=Path, help="load a custom case from JSON")
    parser.add_argument("--seed", type=int, help="control the signal shifts")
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
            sample = Path(__file__).resolve().with_name(f"{options.sample}.inp")
            require(options.sample >= 1 and sample.is_file(), f"no sample {options.sample}")
            case = str.split(sample.read_text())
        involuted_interference(Passes(command, options.timeout, options.trace), case, seed)
        print("PASS")
        return 0
    except (JudgeError, ValueError, TypeError, KeyError, OSError, subprocess.TimeoutExpired) as error:
        print(f"FAIL: {error}", file=sys.stderr)
        return 1


if __name__ == "__main__":
    sys.exit(main())
