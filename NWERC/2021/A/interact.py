#!/usr/bin/env python3
"""Local judge for Access Denied."""

from pathlib import Path
import re
import sys

sys.path.insert(0, str(Path(__file__).resolve().parents[2]))
from _judge import JudgeError, require, run_judge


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


if __name__ == "__main__":
    sys.exit(run_judge(__file__, access_denied, samples=["Hunter2"]))
