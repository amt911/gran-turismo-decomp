"""Every active registration names a function start of the recompiled table (spec 2026-11-19-synthetic-pointer-graphs-design.md, item 6):
a registration for an address the recomp has no function at is "not installed" in every gate run and sits silently.

An address that is an entry inside a larger function needs its reason in ALLOWED."""

from pathlib import Path

import pytest

from tools.progress import LOAD_BASE, decompiled_functions, load_functions

ROOT = Path(__file__).resolve().parents[2]
FUNCTIONS = ROOT / "recomp" / "analysis" / "functions.tsv"

ALLOWED: dict[int, str] = {}  # address -> the reason; config/function_list.txt (tools.function_list) has the starts Ghidra missed


@pytest.mark.skipif(not FUNCTIONS.exists(), reason="needs the recompiled function table (recomp/analysis/functions.tsv)")
def test_active_registrations_are_function_starts():
    starts = load_functions(FUNCTIONS)
    missing = sorted(a + LOAD_BASE for a in decompiled_functions(ROOT / "src") if a not in starts)
    unexplained = [f"{a:#010x}" for a in missing if a not in ALLOWED]
    assert not unexplained, f"registered at addresses with no recompiled function and no allow-list reason: {unexplained}"


@pytest.mark.skipif(not FUNCTIONS.exists(), reason="needs the recompiled function table (recomp/analysis/functions.tsv)")
def test_the_allow_list_has_no_stale_entries():
    starts = load_functions(FUNCTIONS)
    registered = {a + LOAD_BASE for a in decompiled_functions(ROOT / "src")}
    stale = [f"{a:#010x}" for a in ALLOWED if a not in registered or (a - LOAD_BASE) in starts]
    assert not stale, f"allow-listed addresses that are not registered or are function starts now: {stale}"
