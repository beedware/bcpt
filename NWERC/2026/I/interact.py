#!/usr/bin/env python3
"""Local judge for Involuted Interference."""

from pathlib import Path
import random
import re
import sys

sys.path.insert(0, str(Path(__file__).resolve().parents[2]))
from _judge import require, run_judge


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


if __name__ == "__main__":
    sys.exit(run_judge(__file__, involuted_interference, sample_parser=str.split, seed_help="control the signal shifts"))
