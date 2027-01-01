"""The pictures of a run that took too long, and that take long again when the run is repeated.

Usage: .venv/bin/python -m tools.slow_pictures LOG... [--limit MS] [--tail VBLANKS] [--reaches VBLANK]

LOG is what GT_FRAME_LOG writes; give one for each run of the same route. What is slow in one run only is the computer's; what is slow at the same vblank in all
of them is the game's. An average, or a count of pictures a second, does not show either. tools/speed_check.sh plays the routes and calls this.

Exit code: 0 nothing over the limit, 1 some picture is, 2 a run has no pictures or ends too early (a game that gets slower and slower does not arrive).
"""

from __future__ import annotations

import argparse
import statistics
import sys
from collections.abc import Sequence
from dataclasses import dataclass
from pathlib import Path


@dataclass(frozen=True)
class Run:
    took: dict[int, float]  # milliseconds since the picture before, by vblank
    last: int


def read(path: Path) -> Run:
    """`P <microseconds> <vblank> ...`: a picture was finished. Some vblanks are written twice; the first line is the picture."""
    took: dict[int, float] = {}
    before: tuple[int, int] | None = None
    with path.open() as lines:
        for line in lines:
            if not line.startswith("P "):
                continue
            fields = line.split()
            when, vblank = int(fields[1]), int(fields[2])
            if before is not None and vblank == before[1]:
                continue
            if before is not None:
                took[vblank] = (when - before[0]) / 1000
            before = (when, vblank)
    return Run(took, before[1] if before else 0)


def slowest(runs: Sequence[Run], tail: int) -> list[tuple[int, float]]:
    """(vblank, the lowest time of the runs), the slowest first, for the last `tail` vblanks that all of them have."""
    common = set(runs[0].took).intersection(*(run.took for run in runs[1:]))
    if not common:
        return []
    first = max(common) - tail
    return sorted(((v, min(run.took[v] for run in runs)) for v in common if v >= first), key=lambda item: (-item[1], -item[0]))


def main(argv: Sequence[str] | None = None) -> int:
    parser = argparse.ArgumentParser(description="pictures that took too long in every run of a route")
    parser.add_argument("logs", nargs="+", type=Path)
    parser.add_argument("--limit", type=float, default=33.4, help="milliseconds (default: two pictures of 60 a second)")
    parser.add_argument("--tail", type=int, default=9600, help="only the last vblanks: the race")
    parser.add_argument("--reaches", type=int, default=0, help="the vblank that every run must get to")
    options = parser.parse_args(argv)
    runs = [read(path) for path in options.logs]
    for path, run in zip(options.logs, runs):
        if not run.took or run.last < options.reaches:
            print(f"{path}: ends at vblank {run.last}, and {options.reaches} was expected")
            return 2
    pictures = slowest(runs, options.tail)
    if not pictures:
        print("the runs have no vblank in common")
        return 2
    over = [item for item in pictures if item[1] > options.limit]
    print(f"{len(pictures)} pictures, median {statistics.median(ms for _, ms in pictures):.1f} ms, slowest "
          + ", ".join(f"{ms:.1f} at {vblank}" for vblank, ms in pictures[:5]) + f"; over {options.limit:g} ms: {len(over)}")
    return 1 if over else 0


if __name__ == "__main__":
    sys.exit(main())
