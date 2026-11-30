"""Turn a pad recording (GT_PAD_RECORD, host/pad_record.hpp) into a pad route, check it, and measure what it reaches.

Spec: docs/superpowers/specs/2026-11-30-pad-route-recorder-design.md. Usage:

  .venv/bin/python -m tools.pad_record convert RECORDING --name NAME [--save]   # writes config/pad_routes/[save_]NAME.pad

A route is anchored on the page loads listed in config/pad_pages.txt (`WAIT:seek=<offset>`): the presses after an anchor
count from it, so load times that differ between machines do not shift them. A press held through a page load is split at
the anchor and carries `+` (host/pad_sequence.hpp: the next WAIT looks for its signal while it is held).
"""

from __future__ import annotations

import argparse
import bisect
import sys
from dataclasses import dataclass, field
from pathlib import Path

CENTRE = 128
DUPLICATE_WINDOW = 30      # two seeks of one page closer than this are one load
UNKNOWN_IDLE = 120         # an unlisted seek followed by this many vblanks without input looks like a page
PAGE_RANGE = 0x400000     # an unlisted seek this close to a listed page is suggested as a page
DEFAULT_TIMEOUT = 12000    # host/pad_sequence.hpp's WAIT default
BUTTONS = (("SELECT", 0x0001), ("START", 0x0008), ("UP", 0x0010), ("RIGHT", 0x0020), ("DOWN", 0x0040),
           ("LEFT", 0x0080), ("L", 0x0100), ("R", 0x0200), ("TRIANGLE", 0x1000), ("CIRCLE", 0x2000),
           ("CROSS", 0x4000), ("SQUARE", 0x8000))


@dataclass
class Recording:
    header: dict[str, str] = field(default_factory=dict)
    pads: list[tuple[int, int, int, int]] = field(default_factory=list)   # vblank, buttons, x, y
    seeks: list[tuple[int, int]] = field(default_factory=list)            # vblank, offset
    truncated: bool = False

    def last_vblank(self) -> int:
        return max([p[0] for p in self.pads] + [s[0] for s in self.seeks] + [0])


@dataclass
class ConvertResult:
    route_name: str
    text: str
    anchors: list[int]
    unknown_pages: list[int]


def parse_recording(text: str) -> Recording:
    """Reads a recording. The writer ends every line with a newline, so a last line without one was cut short (the game
    closed while writing it): it is dropped and the recording flagged `truncated`."""
    rec = Recording()
    rows = text.split("\n")
    if rows and rows[-1] != "":
        rec.truncated = True
    rows = rows[:-1]
    for number, line in enumerate(rows, start=1):
        if not line:
            continue
        if line.startswith("# gt-pad-record"):
            rec.header = dict(word.split("=", 1) for word in line.split()[3:] if "=" in word)
            continue
        kind, *values = line.split()
        try:
            if kind == "P" and len(values) == 4:
                rec.pads.append((int(values[0]), int(values[1], 16), int(values[2]), int(values[3])))
                continue
            if kind == "S" and len(values) == 2 and values[1].startswith("0x"):
                rec.seeks.append((int(values[0]), int(values[1], 16)))
                continue
        except ValueError:
            pass
        raise ValueError(f"recording line {number} is not a P or S line: {line!r}")
    return rec


def load_pages(text: str) -> dict[int, str]:
    pages = {}
    for line in text.splitlines():
        line = line.strip()
        if line and not line.startswith("#"):
            offset, _, name = line.partition(" ")
            pages[int(offset, 16)] = name.strip()
    return pages


@dataclass
class _Piece:
    start: int
    end: int
    label: str      # "CROSS" or "ANALOG=x/y"
    through: bool   # held into the next anchor (`+`)


def _intervals(rec: Recording) -> list[tuple[int, int, str]]:
    """(start, end, label) of every button press and every off-centre stick position."""
    end_of_all = rec.last_vblank()
    out: list[tuple[int, int, str]] = []
    down: dict[str, int] = {}
    stick: tuple[int, int, int] | None = None   # start, x, y
    for vblank, buttons, x, y in rec.pads:
        for name, bit in BUTTONS:
            if buttons & bit and name not in down:
                down[name] = vblank
            elif not buttons & bit and name in down:
                out.append((down.pop(name), vblank, name))
        if stick is not None and (stick[1], stick[2]) != (x, y):
            out.append((stick[0], vblank, f"ANALOG={stick[1]}/{stick[2]}"))
            stick = None
        if stick is None and (x, y) != (CENTRE, CENTRE):
            stick = (vblank, x, y)
    out += [(start, end_of_all, name) for name, start in down.items()]
    if stick is not None:
        out.append((stick[0], end_of_all, f"ANALOG={stick[1]}/{stick[2]}"))
    return [i for i in out if i[1] > i[0]]


def _anchors(rec: Recording, pages: dict[int, str]) -> list[tuple[int, int]]:
    anchors: list[tuple[int, int]] = []
    for vblank, offset in rec.seeks:
        if offset not in pages:
            continue
        if anchors and anchors[-1][1] == offset and vblank - anchors[-1][0] < DUPLICATE_WINDOW:
            continue
        anchors.append((vblank, offset))
    return anchors


def _unknown_pages(rec: Recording, pages: dict[int, str]) -> list[int]:
    found: list[int] = []
    inputs = [p[0] for p in rec.pads]
    near = [(o - PAGE_RANGE, o + PAGE_RANGE) for o in pages]
    for vblank, offset in rec.seeks:
        if offset in pages or offset in found or not any(lo <= offset <= hi for lo, hi in near):
            continue
        nxt = bisect.bisect_right(inputs, vblank)
        if nxt == len(inputs) or inputs[nxt] - vblank >= UNKNOWN_IDLE:
            found.append(offset)
    return found


def convert(rec: Recording, pages: dict[int, str], name: str, save: bool) -> ConvertResult:
    started_from_save = rec.header.get("save") == "user"
    if save != started_from_save:
        raise ValueError("--save needs a recording that started from the user's save (header save=user), and only it does")
    anchors = _anchors(rec, pages)
    if not anchors:
        raise ValueError("no listed page reached: nothing to anchor a route on (config/pad_pages.txt)")
    vblanks = [a[0] for a in anchors]

    # split every interval at the anchors it spans (nothing is trimmed: the route ends at the session's last input)
    segments: dict[int, list[_Piece]] = {}
    for start, end, label in _intervals(rec):
        while True:
            seg = bisect.bisect_right(vblanks, start) - 1
            nxt = vblanks[seg + 1] if seg + 1 < len(vblanks) else None
            if nxt is not None and start < nxt < end:
                segments.setdefault(seg, []).append(_Piece(start, nxt, label, True))
                start = nxt
                continue
            segments.setdefault(seg, []).append(_Piece(start, end, label, False))
            break

    def items(seg: int) -> str:
        base = vblanks[seg] if seg >= 0 else 0
        pieces = sorted(segments.get(seg, []), key=lambda p: (p.start, p.label))
        return "".join(f"{p.start - base}:{p.label}:{p.end - p.start}{'+' if p.through else ''}," for p in pieces)

    def wait(k: int) -> str:
        previous = segments.get(k - 1, [])
        held_until = max([p.end for p in previous if not p.through] + [vblanks[k - 1] if k > 0 else 0])
        gap = vblanks[k] - held_until
        timeout = max(DEFAULT_TIMEOUT, 2 * gap + 1200)
        suffix = f":{timeout}" if timeout > DEFAULT_TIMEOUT else ""
        return f"WAIT:seek=0x{anchors[k][1]:08x}{suffix},"

    route_name = f"save_{name}" if save else name
    clock = rec.header.get("clock", "none")
    lines = [f"# Recorded route {route_name} (tools.pad_record convert): pages "
             + ", ".join(f"0x{o:08x} {pages[o]}" for _, o in anchors),
             f"# pad-record clock={clock} anchors=" + ",".join(f"0x{o:08x}" for _, o in anchors)]
    if segments.get(-1):
        lines.append(items(-1))
    for k in range(len(anchors)):
        lines.append(wait(k) + items(k))
    return ConvertResult(route_name, "\n".join(lines) + "\n", [o for _, o in anchors], _unknown_pages(rec, pages))


def main(argv: list[str] | None = None) -> int:
    parser = argparse.ArgumentParser(prog="tools.pad_record", description=__doc__.splitlines()[0])
    sub = parser.add_subparsers(dest="command", required=True)
    c = sub.add_parser("convert", help="recording -> config/pad_routes/<name>.pad")
    c.add_argument("recording", type=Path)
    c.add_argument("--name", required=True)
    c.add_argument("--save", action="store_true", help="the session started from the user's save (route save_<name>)")
    c.add_argument("--pages", type=Path, default=Path("config/pad_pages.txt"))
    c.add_argument("--out-dir", type=Path, default=Path("config/pad_routes"))
    args = parser.parse_args(argv)
    rec = parse_recording(args.recording.read_text())
    if rec.truncated:
        print("note: the recording's last line was incomplete and was dropped", file=sys.stderr)
    try:
        result = convert(rec, load_pages(args.pages.read_text()), args.name, args.save)
    except ValueError as error:
        print(f"error: {error}", file=sys.stderr)
        return 1
    out = args.out_dir / f"{result.route_name}.pad"
    out.write_text(result.text)
    print(f"wrote {out}: {len(result.anchors)} anchors")
    for offset in result.unknown_pages:
        print(f"unknown page? 0x{offset:08x} (a seek followed by >= {UNKNOWN_IDLE} vblanks without input)")
    return 0


if __name__ == "__main__":
    sys.exit(main())
