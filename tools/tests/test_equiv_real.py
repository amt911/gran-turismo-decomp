"""tools.equiv on real functions: proofs of gate-verified functions, the sabotage, a known bug, an unsupported one.

Minutes per function, and it needs the user's recompiled output, so it runs only when asked:
    GT_EQUIV_REAL=1 [GT_EQUIV_RECOMP=/path/to/recomp] .venv/bin/pytest -q tools/tests/test_equiv_real.py
(inside gt-heavy.slice: each model-checker run is ~1 GB; GT_EQUIV_SLICE picks another slice).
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
    if os.environ.get("GT_EQUIV_SLICE"):  # the model checker's systemd slice (default: gt-heavy.slice)
        command += ["--slice", os.environ["GT_EQUIV_SLICE"]]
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


# A float that only passes through (a callee's $f0 stored to memory): the model's NaN bits used to be free per
# evaluation, so two copies of one NaN made this DIFFERENT ("equiv: memory at exit"). Fixture: hand-written C, no game
# bytes (the original is 0889A01C in the user's recompiled output).
FLOAT_PASS_THROUGH = "0889A01C"
FLOAT_FIXTURE = REPO / "tools" / "tests" / "fixtures" / "equiv" / "decomp_float_store.cpp"


def test_float_pass_through_is_proven_and_the_sabotage_is_different(tmp_path):
    assert verdict(FLOAT_PASS_THROUGH, "--file", str(FLOAT_FIXTURE), "--timeout", PROOF_TIMEOUT)["verdict"] == "PROVEN"
    data = verdict(FLOAT_PASS_THROUGH, "--file", str(FLOAT_FIXTURE), "--sabotage", "--why")
    assert (data["verdict"], data["reason"]) == ("DIFFERENT", "equiv: gpr 16")


@pytest.mark.parametrize("stored", ["-ctx.fpr[0]", "ctx.fpr[0] + 0.0f", "std::fabs(ctx.fpr[0])"])
def test_float_changed_on_the_way_is_not_proven(tmp_path, stored):
    # negation and fabs change the sign bit of every value, a NaN included; `+ 0.0f` quiets a signalling NaN and turns
    # -0 into +0. None of them may come out PROVEN.
    changed = tmp_path / "decomp_float_store.cpp"
    changed.write_text(FLOAT_FIXTURE.read_text().replace("put_float(rt, ctx.gpr[16], ctx.fpr[0]);",
                                                         f"put_float(rt, ctx.gpr[16], {stored});"))
    data = verdict(FLOAT_PASS_THROUGH, "--file", str(changed), "--why")
    assert data["verdict"] in ("DIFFERENT", "UNKNOWN"), data


def test_an_operation_a_nan_can_reach_is_never_proven(tmp_path):
    # `f0 * 1.0f` is the identity on every number, but on a NaN the hardware returns the operand quieted (the model's
    # NaN differs from the pass-through's bits: DIFFERENT) and a NaN equal in the model would be UNKNOWN (hazard run).
    changed = tmp_path / "decomp_float_store.cpp"
    changed.write_text(FLOAT_FIXTURE.read_text().replace("put_float(rt, ctx.gpr[16], ctx.fpr[0]);",
                                                         "put_float(rt, ctx.gpr[16], ctx.fpr[0] * 1.0f);"))
    data = verdict(FLOAT_PASS_THROUGH, "--file", str(changed), "--why")
    assert data["verdict"] in ("DIFFERENT", "UNKNOWN"), data


# --- the constructs a recompiled unit does not hand over as one range of labels (2026-12-07) -------------------------------
# Drafts that are not in main yet (the tool's own drafts folder: GT_EQUIV_DRAFTS), one per construct:
#   0880BFC8  runs past the end of its generated unit (the continuation of a call is in the next unit)
#   08864A74  functions.tsv gives it a size that reaches into the next function (08864AC8)
#   08863340  `j` into the middle of another function (a tail call to a non-entry address)
#   08B85948  a virtual tail call whose target is loaded before an `if` and used after the join
DRAFTS = Path(os.environ.get("GT_EQUIV_DRAFTS", "/home/andres/repos/gt-equiv/equiv_drafts"))
NEW_CONSTRUCTS = {
    "0880BFC8": "new-functions-main-1616__new_batch_main_1616.cpp",
    "08864A74": "new-functions-main-177__new_batch_main_177.cpp",
    "08863340": "new-functions-main-220__new_batch_main_220.cpp",
    "08B85948": "draft-a77ff304__new_batch_16.cpp",
}


def _readable_dir(path: Path) -> bool:
    """is_dir() that answers False instead of raising when a parent is unreadable: on a helper machine the default
    drafts path sits under another user's home, and Path.is_dir() raises PermissionError there, which stopped pytest
    collection for the whole suite (verdicts 1481, 1482 and 1484 on the tower ran no tool test)."""
    try:
        return path.is_dir()
    except OSError:
        return False


needs_drafts = pytest.mark.skipif(not _readable_dir(DRAFTS), reason="set GT_EQUIV_DRAFTS to the drafts folder")


@needs_drafts
@pytest.mark.parametrize("address", NEW_CONSTRUCTS)
def test_new_constructs_are_proven(address):
    data = verdict(address, "--file", str(DRAFTS / NEW_CONSTRUCTS[address]), "--timeout", PROOF_TIMEOUT)
    assert data["verdict"] == "PROVEN", data["reason"]


@needs_drafts
@pytest.mark.parametrize("address", NEW_CONSTRUCTS)
def test_new_constructs_are_different_when_the_decompiled_side_differs(address):
    data = verdict(address, "--file", str(DRAFTS / NEW_CONSTRUCTS[address]), "--sabotage", "--why")
    assert (data["verdict"], data["reason"]) == ("DIFFERENT", "equiv: gpr 16")


# A jump table (a main function, 08AD9CD4 in hot_batch_260.cpp: it reads the table from memory, the original jumps
# through it): proven, and different when one case's result changes or s0 is flipped at entry.
JUMP_TABLE = "08AD9CD4"


def test_jump_table_function_is_proven():
    assert verdict(JUMP_TABLE, "--timeout", PROOF_TIMEOUT)["verdict"] == "PROVEN"


def test_jump_table_function_is_different_when_s0_is_flipped():
    data = verdict(JUMP_TABLE, "--sabotage", "--why")
    assert (data["verdict"], data["reason"]) == ("DIFFERENT", "equiv: gpr 16")


def test_jump_table_function_is_different_when_a_case_differs(tmp_path):
    source = tmp_path / "hot_batch_260.cpp"
    text = (REPO / "src" / "game" / "unsorted" / "hot_batch_260.cpp").read_text()
    assert "ctx.gpr[2] = value << 4; break;" in text
    source.write_text(text.replace("ctx.gpr[2] = value << 4; break;", "ctx.gpr[2] = value << 5; break;"))
    assert verdict(JUMP_TABLE, "--file", str(source))["verdict"] == "DIFFERENT"


# --- a callee-saved float kept across calls (2026-12-08) ------------------------------------------------------------------
# 0880BAD8 saves $f20 at sp+0x10, keeps the scale in it over two calls and restores it before its tail call. The original's
# swc1/lwc1 slot is the caller's private spill slot (a call may not replace it): before the fix the oracle gave the reload
# fresh RAM and the exit check on $f20 (#1423) was a false DIFFERENT.
F20_SPILL = "0880BAD8"
F20_FIXTURE = REPO / "tools" / "tests" / "fixtures" / "equiv" / "decomp_f20_spill.cpp"


def test_a_float_saved_and_restored_around_calls_is_proven_and_the_sabotage_is_different():
    assert verdict(F20_SPILL, "--file", str(F20_FIXTURE), "--timeout", PROOF_TIMEOUT)["verdict"] == "PROVEN"
    data = verdict(F20_SPILL, "--file", str(F20_FIXTURE), "--sabotage", "--why")
    assert (data["verdict"], data["reason"]) == ("DIFFERENT", "equiv: gpr 16")


def test_a_float_left_changed_is_different(tmp_path):
    changed = tmp_path / "decomp_f20_spill.cpp"
    changed.write_text(F20_FIXTURE.read_text().replace("SavedFloat saved_f20(ctx, 20u);", ""))
    data = verdict(F20_SPILL, "--file", str(changed), "--why")
    assert (data["verdict"], data["reason"]) == ("DIFFERENT", "equiv: fpr 20"), data
