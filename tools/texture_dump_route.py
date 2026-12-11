"""Pad route that opens every car of the garage, for GT_TEXTURE_DUMP (spec
docs/superpowers/specs/2026-12-11-texture-dump-design.md).

With a save that owns every car, the garage's By Manufacturer view shows every maker; the grid goes column by column,
two makers a column (top, then bottom), and a maker's folder lays its cars out the same way (one row up to 4 cars). The route walks every
maker and opens every car's view long enough for its model to be drawn, so the dump writes its textures. The makers and
their car counts are in config/texture_dump_garage.txt, in grid order.

The route is open loop (pad presses at fixed vblanks), so a slow load would put every later press out of step. With
--cars-per-run the tour is split into runs of whole makers, each booting afresh and first walking the grid to its first
maker: a run that goes wrong is run again alone (tools/texture_dump.sh does this, and checks each car's view).

    .venv/bin/python -m tools.texture_dump_route --out DIR --cars-per-run 80     # runNN_makersAA-BB.pad
    .venv/bin/python -m tools.texture_dump_route --out FILE.pad [--from N] [--to M]
"""

from __future__ import annotations

import argparse
import math
import sys
from dataclasses import dataclass
from pathlib import Path

MAKERS_FILE = Path("config/texture_dump_garage.txt")
HOLD = 12  # vblanks each button is held (presses shorter than this were lost under load: save_garage.pad)

# Title screen to the garage, as config/pad_routes/save_garage.pad: START, then the main menu of a save (2458a6c0),
# three LEFTs to Single Player, DOWN to the records menu (1cf24800), CROSS to the garage's car list (1cd6db80), which
# the save leaves in the By Manufacturer view with the cursor on the first maker.
PREFIX = [
    "2989:CROSS:27,",
    "WAIT:seek=0x2458a6c0,269:LEFT:18,500:LEFT:18,731:LEFT:18,1000:DOWN:18,1300:CROSS:22,",
    "WAIT:seek=0x1cf24800,667:CROSS:12,",
]
GARAGE_SEEK = 0x1CD6DB80
GARAGE = f"WAIT:seek=0x{GARAGE_SEEK:x},"
START = 684  # vblanks after the garage's page is read before the first press (as save_garage.pad)
# A maker's folder holds its cars in one row up to this many (UP from that row reaches the folder's header, which put a
# first tour out of step), in two rows filled column by column from 5 on (folders of 4, 5, 7 and 8 cars, 2026-12-11).
ONE_ROW = 4


@dataclass(frozen=True)
class Timing:
    """Vblanks after each kind of press before the next one."""

    # Measured 2026-12-11 (GT_IO_LOG): a car's model is read 45-140 vblanks after CROSS; leaving its view takes over 80
    # (a CIRCLE 80 vblanks after the first was lost, and every later press fell one screen out of step).
    view: int = 260  # CROSS on a car: its view stays open this long
    back: int = 150  # CIRCLE from a car's view back to the folder
    move: int = 30  # a cursor move
    folder: int = 200  # CROSS on a maker (its folder opens) or CIRCLE out of it

    def __post_init__(self) -> None:
        for name in ("view", "back", "move", "folder"):
            if getattr(self, name) <= HOLD:
                raise ValueError(f"{name} = {getattr(self, name)} vblanks: presses must be longer apart than the hold ({HOLD})")


def read_makers(text: str) -> list[tuple[str, int]]:
    """`Name count` per line, in grid order; `#` comments and blank lines skipped."""
    makers = []
    for number, line in enumerate(text.splitlines(), 1):
        line = line.strip()
        if not line or line.startswith("#"):
            continue
        name, _, count = line.rpartition(" ")
        if not name or not count.isdigit():
            raise ValueError(f"line {number}: expected '<maker> <number of cars>', got {line!r}")
        if int(count) == 0:
            raise ValueError(f"line {number}: {name} has no cars")
        makers.append((name, int(count)))
    return makers


def events(makers: list[tuple[str, int]], timing: Timing, start: int = START, first: int = 0,
           last: int | None = None) -> list[tuple[int, str]]:
    """(vblank, button) presses that open every car of makers[first:last], the cursor starting on the grid's first
    maker. Makers go column by column, so maker i is in column i // 2, at the top when i is even."""
    out: list[tuple[int, str]] = []
    t = start
    last = len(makers) if last is None else last

    def press(button: str, wait: int) -> None:
        nonlocal t
        out.append((t, button))
        t += wait

    def open_car() -> None:
        press("CROSS", timing.view)
        press("CIRCLE", timing.back)

    for _ in range(first // 2):
        press("RIGHT", timing.move)
    if first % 2 == 1:
        press("DOWN", timing.move)
    for index in range(first, last):
        count = makers[index][1]
        press("CROSS", timing.folder)
        rows = 1 if count <= ONE_ROW else 2
        columns = math.ceil(count / rows)
        for column in range(columns):
            open_car()
            if rows == 2 and 2 * column + 1 < count:
                press("DOWN", timing.move)
                open_car()
                press("UP", timing.move)
            if column + 1 < columns:
                press("RIGHT", timing.move)
        press("CIRCLE", timing.folder)
        if index + 1 < last:
            if index % 2 == 0:
                press("DOWN", timing.move)
            else:
                press("UP", timing.move)
                press("RIGHT", timing.move)
    return out


def car_views(presses: list[tuple[int, str]]) -> list[tuple[int, int]]:
    """(CROSS, CIRCLE) vblanks of every car's view in `presses` (a CROSS answered by CIRCLE: a maker's CROSS is
    followed by a car's CROSS, and leaving a folder is a second CIRCLE)."""
    return [(time, presses[i + 1][0]) for i, (time, button) in enumerate(presses[:-1])
            if button == "CROSS" and presses[i + 1][1] == "CIRCLE"]


def presses_of(route_text: str) -> list[tuple[int, str]]:
    """The presses after the garage WAIT of a route this module wrote."""
    for line in route_text.splitlines():
        if line.startswith(GARAGE):
            return [(int(t), button) for t, button, _ in (item.split(":") for item in line[len(GARAGE):].split(","))]
    return []


def is_car_view(frame: Path) -> bool:
    """A car's view has a black background, a folder or the maker grid a coloured one: the mean of the right edge
    (x 440-479, y 120-199) is about 7 in a car's view and 23 or more elsewhere (frames of 2026-12-11)."""
    data = frame.read_bytes()
    magic, size, _, pixels = data.split(b"\n", 3)
    width, _ = (int(v) for v in size.split())
    total = sum(sum(pixels[(y * width + 440) * 3:(y * width + 480) * 3]) for y in range(120, 200))
    return total / (40 * 80 * 3) < 15


def check(run: Path, route_file: Path, frame_every: int = 30) -> tuple[bool, str]:
    """Whether every car's view of a run was on screen near its end (tools/pad_route.sh frames every `frame_every`
    vblanks): an open-loop route that fell out of step shows a folder or the grid there instead."""
    garage_at = None
    for line in (run / "run.log").read_text(errors="replace").splitlines():
        if line.startswith(f"[pad] WAIT seek={GARAGE_SEEK} satisfied at vblank "):
            garage_at = int(line.split("vblank ")[1].split()[0])
    if garage_at is None:
        return False, f"{run}: never reached the garage (no WAIT seek={GARAGE_SEEK} in run.log)"
    views = car_views(presses_of(route_file.read_text()))
    for index, (_, end) in enumerate(views):
        frame = run / "frames" / f"frame_{(garage_at + end - 20) // frame_every:06d}.ppm"
        if not frame.exists() or not is_car_view(frame):
            return False, (f"{run}: {index} of {len(views)} car views on screen; first out of step: car view {index + 1} "
                           f"({frame.name})")
    return True, f"{run}: {len(views)} of {len(views)} car views on screen"


def runs(makers: list[tuple[str, int]], cars_per_run: int) -> list[tuple[int, int]]:
    """[first, last) maker ranges: whole makers, each run closed once it holds at least `cars_per_run` cars."""
    out, first, cars = [], 0, 0
    for index, (_, count) in enumerate(makers):
        cars += count
        if cars >= cars_per_run or index + 1 == len(makers):
            out.append((first, index + 1))
            first, cars = index + 1, 0
    return out


def route(makers: list[tuple[str, int]], timing: Timing, first: int = 0, last: int | None = None) -> str:
    last = len(makers) if last is None else last
    cars = sum(count for _, count in makers[first:last])
    header = [
        f"# Garage tour for GT_TEXTURE_DUMP: {cars} cars of {last - first} makers ({makers[first][0]} to "
        f"{makers[last - 1][0]}), generated by tools/texture_dump_route.py",
        f"# (view {timing.view}, back {timing.back}, move {timing.move}, folder {timing.folder} vblanks). Needs a save that",
        "# owns every car, in the By Manufacturer view. Times after the last WAIT are vblanks.",
    ]
    walk = GARAGE + ",".join(f"{t}:{button}:{HOLD}" for t, button in events(makers, timing, first=first, last=last))
    return "\n".join(header + PREFIX + [walk]) + "\n"


def main(argv: list[str] | None = None) -> int:
    parser = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    parser.add_argument("--makers", type=Path, default=MAKERS_FILE)
    parser.add_argument("--out", type=Path, help="the route file, or a directory with --cars-per-run")
    parser.add_argument("--check", type=Path, help="a run directory of tools/pad_route.sh to check against --route")
    parser.add_argument("--route", type=Path, help="the route that run played (with --check)")
    parser.add_argument("--from", dest="first", type=int, default=0, help="first maker (0-based index)")
    parser.add_argument("--to", dest="last", type=int, default=None, help="stop before this maker")
    parser.add_argument("--cars-per-run", type=int, default=0, help="split the tour into runs of whole makers")
    for name, value in vars(Timing()).items():
        parser.add_argument(f"--{name}", type=int, default=value)
    args = parser.parse_args(argv)
    if args.check is not None:
        if args.route is None:
            parser.error("--check needs --route")
        ok, message = check(args.check, args.route)
        print(message)
        return 0 if ok else 1
    if args.out is None:
        parser.error("--out is needed (or --check)")
    makers = read_makers(args.makers.read_text())
    timing = Timing(view=args.view, back=args.back, move=args.move, folder=args.folder)
    if args.cars_per_run > 0:
        args.out.mkdir(parents=True, exist_ok=True)
        ranges = runs(makers, args.cars_per_run)
        for number, (first, last) in enumerate(ranges):
            (args.out / f"run{number:02d}_makers{first:02d}-{last - 1:02d}.pad").write_text(
                route(makers, timing, first, last))
        print(f"{args.out}: {len(ranges)} runs, {sum(c for _, c in makers)} cars of {len(makers)} makers")
        return 0
    last = len(makers) if args.last is None else args.last
    args.out.parent.mkdir(parents=True, exist_ok=True)
    args.out.write_text(route(makers, timing, args.first, last))
    end_vblank = events(makers, timing, first=args.first, last=last)[-1][0]
    print(f"{args.out}: {sum(c for _, c in makers[args.first:last])} cars of {last - args.first} makers, "
          f"last press {end_vblank} vblanks after the garage opens (~{end_vblank / 60 / 60:.0f} min of game time)")
    return 0


if __name__ == "__main__":
    sys.exit(main())
