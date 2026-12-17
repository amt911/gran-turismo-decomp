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
import math
import os
import re
import shutil
import subprocess
import sys
import tempfile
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
        if anchors and vblank == anchors[-1][0]:
            continue  # a WAIT counts seeks from the tick after the previous WAIT: a second page in the same vblank never would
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


# --- check: does the route replay the same in every mode the gates use? (spec § 3) ---

MODES = (("rt_off", {}, "off"), ("uncapped_off", {"LCS_UNCAPPED": "1"}, "off"),
         ("rt_diff", {}, "diff"), ("rt_off_2", {}, "off"))
_SATISFIED = re.compile(r"^\[pad\] WAIT seek=(\d+) satisfied", re.MULTILINE)


def compare_run(log: str, exit_code: int, anchors: list[int]) -> str | None:
    """None when the run reached every anchor in order and ran the script to its end, else the first divergence."""
    if exit_code == 97:
        return "a WAIT timed out (exit 97)"
    seen = [int(m.group(1)) for m in _SATISFIED.finditer(log)]
    for index, anchor in enumerate(anchors):
        if index >= len(seen) or seen[index] != anchor:
            return f"anchor {index + 1} (0x{anchor:08x}) not reached"
    if "[pad] script done" not in log:
        return "the script did not finish"
    return None


def route_header(text: str) -> tuple[int | None, list[int]]:
    """The clock and anchors convert wrote into a route's `# pad-record` comment."""
    m = re.search(r"^# pad-record clock=(\S+) anchors=(\S*)", text, re.MULTILINE)
    if not m:
        raise ValueError("not a recorded route (no '# pad-record' line)")
    clock = None if m.group(1) == "none" else int(m.group(1))
    return clock, [int(a, 16) for a in m.group(2).split(",") if a]


def run_route(route: str, env: dict[str, str], decomp: str) -> tuple[str, int]:  # pragma: no cover - runs the game
    out = Path(tempfile.mkdtemp(prefix=f"padrec_{route}_", dir="recomp/analysis"))
    save = out / "sd"
    save.mkdir()
    if route.startswith("save_"):
        shutil.copytree("game_files/UCES01245-GAMEDAT", save / "UCES01245-GAMEDAT")
    seconds = os.environ.get("PAD_RECORD_SECONDS", "1800")
    run_env = dict(os.environ, GT_SAVEDATA_DIR=str(save), GT_FRAME_DUMP="", GT_PAD_EXIT_AFTER="600", **env)
    subprocess.run(["tools/pad_route.sh", route, seconds, str(out / "run"), "--decomp", decomp], env=run_env,
                   stdout=subprocess.DEVNULL, stderr=subprocess.DEVNULL)
    code = (out / "run" / "run.exit").read_text().strip() if (out / "run" / "run.exit").exists() else "?"
    log = (out / "run" / "run.log").read_text(errors="replace") if (out / "run" / "run.log").exists() else ""
    return log, int(code) if code.isdigit() else -1


def check(route: str, anchors: list[int], fixed_clock: int | None, save: bool,
          runner=run_route) -> list[tuple[str, str | None]]:
    results = []
    for mode, env, decomp in MODES:
        run_env = dict(env, GT_PAD_LOG="1")
        if fixed_clock is not None:
            run_env["GT_FIXED_CLOCK"] = str(fixed_clock)
        log, code = runner(route, run_env, decomp)
        results.append((mode, compare_run(log, code, anchors)))
    return results


# --- reach: what the route adds against every gate route (FINDINGS rule: wire it at >= 20 new functions) ---

WIRE_AT = 20
_REGISTRATION = re.compile(r"^[A-Z0-9_]+\(0x([0-9A-Fa-f]{8})u?,", re.MULTILINE)


def undecompiled(functions_tsv: Path, src: Path) -> list[int]:
    from tools.progress import LOAD_BASE, load_functions
    registered = set()
    for path in src.rglob("*.cpp"):
        registered |= {int(m.group(1), 16) for m in _REGISTRATION.finditer(path.read_text(errors="replace"))}
    return sorted(v + LOAD_BASE for v in load_functions(functions_tsv) if v + LOAD_BASE not in registered)


def symbols_text(addresses: list[int]) -> str:
    return "".join(f"c_{a:08X} = 0x{a:08X};\n" for a in addresses)


def wiring(new_functions: int) -> str:
    return "WIRE" if new_functions >= WIRE_AT else "DO NOT WIRE"


def script_end_vblank(log: str) -> int | None:
    """The vblank the route's pad script ended at (GT_PAD_LOG=1), or None."""
    match = re.search(r"\[pad\] script done at vblank (\d+)", log)
    return int(match.group(1)) if match else None


def extra_route_text(route: str, end_vblank: int, functions: set[int]) -> str:
    """config/extra_routes/<route>.txt (tools.decomp_gate.load_extra_routes): the route's length, its script's end plus
    10 % as the gate's ROUTES, then the functions it reaches that no gate route does (runtime addresses)."""
    seconds = math.ceil(end_vblank / 60 * 1.1)
    return (f"# extra route {route}: seconds={seconds} (script done at vblank {end_vblank}); the functions it reaches "
            "that no gate route does (tools.pad_record reach --write)\n" + "".join(f"{a:08X}\n" for a in sorted(functions)))


def reach(route: str, write: bool = False) -> int:  # pragma: no cover - runs the game
    from tools import route_reach
    analysis = Path("recomp/analysis")
    symbols = analysis / "probe_undecompiled.txt"
    symbols.write_text(symbols_text(undecompiled(analysis / "functions.tsv", Path("src"))))
    if not list(analysis.glob("probe_recbase_*.log")):  # the gate routes' reach, made once
        subprocess.run([sys.executable, "-m", "tools.decomp_gate", "probe", "recbase", "--symbols", str(symbols), "--full"])
    baseline = route_reach.union(set(), (route_reach.load(p) for p in analysis.glob("probe_recbase_*.log")))
    clock, _ = route_header(Path(f"config/pad_routes/{route}.pad").read_text())
    env = {"GT_PROBE_SYMBOLS": str(symbols.resolve()), "LCS_UNCAPPED": "1"}
    if clock is not None:
        env["GT_FIXED_CLOCK"] = str(clock)
    log, code = run_route(route, env, "off")
    if code != 0:
        print(f"{route}: the probe run failed (exit {code}); its hit counts are partial")
        return 1
    row = route_reach.additions(baseline, [(route, route_reach.reached(log))])[0]
    print(f"{route}: reaches {row.reached} undecompiled functions, {row.new_vs_baseline} that no gate route reaches")
    print(wiring(row.new_vs_baseline))
    end = script_end_vblank(log)
    if write and end is not None and row.new_vs_baseline:
        out = Path(f"config/extra_routes/{route}.txt")
        out.parent.mkdir(parents=True, exist_ok=True)
        out.write_text(extra_route_text(route, end, route_reach.reached(log) - baseline))
        print(f"wrote {out}: an extra route, run by the gates that install one of its functions")
    return 0


def main(argv: list[str] | None = None) -> int:
    parser = argparse.ArgumentParser(prog="tools.pad_record", description=__doc__.splitlines()[0])
    sub = parser.add_subparsers(dest="command", required=True)
    c = sub.add_parser("convert", help="recording -> config/pad_routes/<name>.pad")
    c.add_argument("recording", type=Path)
    c.add_argument("--name", required=True)
    c.add_argument("--save", action="store_true", help="the session started from the user's save (route save_<name>)")
    c.add_argument("--pages", type=Path, default=Path("config/pad_pages.txt"))
    c.add_argument("--out-dir", type=Path, default=Path("config/pad_routes"))
    k = sub.add_parser("check", help="replay a recorded route in every gate mode and compare with the recording")
    k.add_argument("name")
    r = sub.add_parser("reach", help="what the route reaches that no gate route does (wire it at >= 20)")
    r.add_argument("name")
    r.add_argument("--write", action="store_true",
                   help="keep it as an extra route (config/extra_routes/NAME.txt), run only by the gates it reaches")
    args = parser.parse_args(argv)
    if args.command == "check":  # pragma: no cover - runs the game
        clock, anchors = route_header(Path(f"config/pad_routes/{args.name}.pad").read_text())
        results = check(args.name, anchors, clock, args.name.startswith("save_"))
        for mode, problem in results:
            print(f"{mode}: {problem or 'OK'}")
        bad = [m for m, p in results if p]
        if bad and len(bad) < len(results):
            print("FLAKE: some modes replay the recording and others do not")
        return 1 if bad else 0
    if args.command == "reach":  # pragma: no cover - runs the game
        return reach(args.name, args.write)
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
