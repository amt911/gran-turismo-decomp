"""tools.equiv on real functions: proofs of gate-verified functions, the sabotage, a known bug, an unsupported one.

Minutes per function, and it needs the user's recompiled output, so it runs only when asked:
    GT_EQUIV_REAL=1 [GT_EQUIV_RECOMP=/path/to/recomp] .venv/bin/pytest -q tools/tests/test_equiv_real.py
(inside gt-heavy.slice: each model-checker run is ~1 GB).
"""
import json
import os
import subprocess
import sys
from pathlib import Path

import pytest

from tools import equiv

REPO = Path(__file__).resolve().parents[2]
RECOMP = Path(os.environ.get("GT_EQUIV_RECOMP", REPO / "recomp"))
pytestmark = pytest.mark.skipif(
    os.environ.get("GT_EQUIV_REAL") != "1" or not (RECOMP / "generated").is_dir() or not equiv.ESBMC.exists(),
    reason="set GT_EQUIV_REAL=1, with recomp/generated and ESBMC (tools/setup.sh --with-equiv)")

# Registered functions the differential gate passed, proven by the tool on 2026-12-03: a loop needing more than 8
# trips (08908098), calls through a vtable (08975FDC), SavedRegisters and five calls (0883A244), the #1361 fix
# (08873194), seven calls with scratch argument registers and a spill in a delay slot (089CC4C0).
# A virtual tail call through a register (`lw $t9, 0x24($v0); jr $t9`, 0885E764), proven on 2026-12-04.
PROVEN = ["08908098", "08975FDC", "0883A244", "08873194", "089CC4C0", "0885E764"]
PROOF_TIMEOUT = "1800"  # CPU seconds per run: 089CC4C0's proof takes ~20 min, more than the CLI's default 300
# Registered as Word, but on the path where the string is the static sentinel it leaves another v0 than the
# original (0x08D74FD0); no route takes that path, so the gate never saw it.
CONTRACT_DIFFERENCE = "08A29268"
KNOWN_BUG_COMMIT = "4e91c917^1"  # #1361 fixed func_08873194's reload of the string after the call
UNSUPPORTED = "088040AC"  # jr $t9 to a computed (lui/addiu) address: not shown to be a tail call, so unsupported


def verdict(address, *args, tmp_path=None):
    command = [sys.executable, "-m", "tools.equiv", address, "--recomp", str(RECOMP), *args]
    result = subprocess.run(command, cwd=REPO, capture_output=True, text=True, timeout=7200)
    name = f"{address}.sabotage.json" if "--sabotage" in args else f"{address}.json"  # a sabotage run has its own file
    data = json.loads((RECOMP / "analysis" / "equiv" / name).read_text())
    assert result.returncode == {"PROVEN": 0, "DIFFERENT": 1, "UNKNOWN": 2}[data["verdict"]], result.stdout
    return data


@pytest.mark.parametrize("address", PROVEN)
def test_gate_verified_functions_are_proven(address):
    data = verdict(address, "--timeout", PROOF_TIMEOUT)
    assert data["verdict"] == "PROVEN", data["reason"]


@pytest.mark.parametrize("address", PROVEN)
def test_sabotage_is_different(address):
    data = verdict(address, "--sabotage", "--why")
    assert (data["verdict"], data["reason"]) == ("DIFFERENT", "equiv: gpr 16")


def test_old_08873194_body_is_different(tmp_path):
    old = subprocess.run(["git", "show", f"{KNOWN_BUG_COMMIT}:src/game/unsorted/hot_batch_216.cpp"], cwd=REPO,
                         capture_output=True, text=True, check=True).stdout
    source = tmp_path / "hot_batch_216.cpp"  # its includes resolve through include/ and the verification headers
    source.write_text(old)
    assert verdict("08873194", "--file", str(source))["verdict"] == "DIFFERENT"


def test_v0_difference_no_route_reaches_is_found():
    assert verdict(CONTRACT_DIFFERENCE)["verdict"] == "DIFFERENT"


def test_unsupported_function_is_unknown():
    data = verdict(UNSUPPORTED)
    assert data["verdict"] == "UNKNOWN" and "register jump" in data["reason"]
