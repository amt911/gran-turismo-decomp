"""Whether the threads of the game took the same turns in two runs.

Usage: .venv/bin/python -m tools.turns_compare BEFORE.log AFTER.log [--shorter-by N]

Each log is what a run with GT_SCHED_LOG=1 wrote: a line for each change of thread, with who had the turn, who has it now, why, its priority and
the virtual time. The address where the thread goes on, which the runs before December 30 of 2026 wrote too, is left out. A run that is stopped by its clock and not by its
script may end some turns before the other one: `--shorter-by` says how many. Exit 0 when they are the same, 1 when not, 2 when a log has no turns.
"""

from __future__ import annotations

import argparse
import re
import sys
from collections.abc import Sequence
from pathlib import Path

_TURN = re.compile(r"\[sched\] (.*\))(?: pc=\S+)? (prio=\d+ t=\d+)$")
_BEFORE = 3  # turns shown before the one that is not the same


def turns(path: Path) -> list[str]:
    with path.open(errors="replace") as lines:
        return [f"{found[1]} {found[2]}" for line in lines if (found := _TURN.search(line.rstrip("\n")))]


def difference(before: Sequence[str], after: Sequence[str], shorter_by: int = 0) -> str | None:
    """What is not the same, in words, or None."""
    for at, (one, other) in enumerate(zip(before, after)):
        if one != other:
            same = "".join(f"    {turn}\n" for turn in before[max(0, at - _BEFORE):at])
            return f"turn {at + 1} of {len(before)} and {len(after)} is not the same:\n{same}  - {one}\n  + {other}"
    if abs(len(before) - len(after)) > shorter_by:
        return f"one of them ends after {min(len(before), len(after))} turns, and the other one after {max(len(before), len(after))}"
    return None


def main(argv: Sequence[str] | None = None) -> int:
    parser = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    parser.add_argument("before", type=Path)
    parser.add_argument("after", type=Path)
    parser.add_argument("--shorter-by", type=int, default=0, metavar="N")
    args = parser.parse_args(argv)
    before, after = turns(args.before), turns(args.after)
    if not before or not after:
        print("a log has no turns: was it run with GT_SCHED_LOG=1?", file=sys.stderr)
        return 2
    if (what := difference(before, after, args.shorter_by)) is not None:
        print(what)
        return 1
    print(f"{min(len(before), len(after))} turns, all the same")
    return 0


if __name__ == "__main__":
    raise SystemExit(main())
