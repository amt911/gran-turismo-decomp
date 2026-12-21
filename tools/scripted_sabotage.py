"""Feature sabotages of the scripted-import tier (docs/superpowers/specs/2026-12-21-synth-blocking-imports-design.md, "Verification").

`tools.decomp_gate sabotage --synth` proves the gate sees *a* change in a function. These prove it sees the changes that matter to a
scripted import: a body that drops, reorders, repeats or changes the arguments of a call the harness answers must mismatch, and without
the feature (`GT_SYNTH_SCRIPTED=off`) the pilots are not compared at all.

  .venv/bin/python -m tools.scripted_sabotage list
  .venv/bin/python -m tools.scripted_sabotage run [NAME ...]     # builds and runs the synthetic gate per variant, restores the file
"""

from __future__ import annotations

import argparse
import os
import subprocess
import sys
from collections.abc import Sequence
from dataclasses import dataclass
from pathlib import Path

from tools import decomp_gate as gate

PILOTS = Path("src/game/unsorted/scripted_pilots.cpp")
WAIT_A = "    (void)call_full(rt, ctx, kWaitSema, {word(rt, kGlobal + 0x4F4u), 1u, 0u});\n"
WAIT_B = "    (void)call_full(rt, ctx, kWaitSema, {word(rt, kGlobal + 0x4F8u), 1u, 0u});\n"
SIGNAL_B = "    (void)call_full(rt, ctx, kSignalSema, {word(rt, kGlobal + 0x4F0u), 1u});\n"
TAIL = "        tail_call(ctx, 0x08B2E064u, {});\n"


@dataclass(frozen=True)
class Variant:
    name: str
    address: int
    edits: tuple[tuple[str, str], ...]  # (old, new): each `old` occurs exactly once in the pilots file
    what: str


VARIANTS = (
    Variant("swap_waits", 0x08AEED10, ((WAIT_A + WAIT_B, WAIT_B + WAIT_A),), "the two WaitSema calls in the other order"),
    Variant("drop_wait", 0x08AEED10, ((WAIT_B, ""),), "the second WaitSema call removed"),
    Variant("change_count", 0x08AEED10, ((WAIT_A, WAIT_A.replace("1u, 0u", "2u, 0u")),), "WaitSema asked for 2 instead of 1"),
    Variant("double_signal", 0x08AEED10, ((SIGNAL_B, SIGNAL_B + SIGNAL_B),), "the last SignalSema made twice"),
    Variant("drop_tail", 0x08B10EF0, ((TAIL, ""),), "the tail jump to the DelayThread path removed"),
)


def apply(source: str, variant: Variant) -> str:
    """`source` with the variant's edits; an edit whose text is not there exactly once is an error (the pilots changed)."""
    for old, new in variant.edits:
        if source.count(old) != 1:
            raise ValueError(f"{variant.name}: expected exactly one occurrence of {old.strip()!r}, found {source.count(old)}")
        source = source.replace(old, new)
    return source


def verdict(report_text: str, address: int, expect: str) -> str | None:
    """None when the run came out as `expect` ("mismatch": compared with a mismatch; "uncompared": never compared), else why not."""
    stats = gate.parse_report(report_text).get(address)
    if stats is None:
        return f"0x{address:08X} is not in the report"
    if expect == "mismatch":
        return None if stats.mismatched > 0 else f"expected a mismatch, got compared {stats.compared}, mismatched {stats.mismatched}"
    return None if stats.compared == 0 else f"expected no comparison, got compared {stats.compared}"


def _run_gate(tag: str, address: int, env: dict[str, str]) -> str:  # pragma: no cover - builds and runs the game
    subprocess.run([sys.executable, "-m", "tools.decomp_gate", "synth", tag, "--only", f"0x{address:08X}"],
                   env={**os.environ, **env}, check=False, capture_output=True, text=True)
    log = Path(f"recomp/analysis/gt_diff_{tag}_dealer.log")
    return log.read_text(errors="replace") if log.exists() else ""


def main(argv: Sequence[str] | None = None) -> int:  # pragma: no cover - CLI wiring
    parser = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    parser.add_argument("command", choices=("list", "run"))
    parser.add_argument("names", nargs="*")
    args = parser.parse_args(argv)
    if args.command == "list":
        for variant in VARIANTS:
            print(f"{variant.name}: 0x{variant.address:08X} {variant.what}")
        return 0
    original = PILOTS.read_text()
    failed = 0
    try:
        for variant in VARIANTS:
            if args.names and variant.name not in args.names:
                continue
            PILOTS.write_text(apply(original, variant))
            problem = verdict(_run_gate(f"scr_{variant.name}", variant.address, {}), variant.address, "mismatch")
            print(f"{variant.name}: {'PINNED' if problem is None else 'NOT PINNED: ' + problem}")
            failed += problem is not None
    finally:
        PILOTS.write_text(original)
    if not args.names or "feature_off" in args.names:
        for pilot in (0x08B10EF0, 0x08AEED10):
            problem = verdict(_run_gate("scr_off", pilot, {"GT_SYNTH_SCRIPTED": "off"}), pilot, "uncompared")
            print(f"feature_off 0x{pilot:08X}: {'NOT COMPARED' if problem is None else 'STILL COMPARED: ' + problem}")
            failed += problem is not None
    return 1 if failed else 0


if __name__ == "__main__":  # pragma: no cover
    raise SystemExit(main())
