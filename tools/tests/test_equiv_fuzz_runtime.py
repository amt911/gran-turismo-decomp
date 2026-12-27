"""tools/equiv/fuzz_include: the native libFuzzer runtime around a transformed harness, on synthetic fixtures (made up,
not game code). Each case fuzzes for seconds; a difference must be found, an equal pair must never fail."""
import shutil
import subprocess
from pathlib import Path

import pytest

from tools import equiv
from tools.equiv import fuzz
from tools.equiv.extract import extract_function
from tools.equiv.harness import make_harness

FIXTURES = Path(__file__).parent / "fixtures" / "equiv"
REPO = Path(__file__).resolve().parents[2]


def _libfuzzer() -> bool:
    if not shutil.which(fuzz.CLANG) or not equiv.RECOMP_INCLUDE_DIR.is_dir():
        return False
    return True


pytestmark = pytest.mark.skipif(not _libfuzzer(), reason="clang++ with libFuzzer or lcs-recomp missing")


def pair_program():
    original = extract_function((FIXTURES / "unit_idioms.cpp").read_text(), 0x0B002000, 0x0B002040)
    return (f'#include "{FIXTURES / "decomp_pair.cpp"}"\n' + original.code +
            make_harness(original, "func_0B002000", "gt::game::fixture_pair", "Word", 0x0B002000, 0x0B002040))


def spin_program():
    original = extract_function((FIXTURES / "unit_spin.cpp").read_text(), 0x0B040000, 0x0B04000C)
    return (f'#include "{FIXTURES / "decomp_spin.cpp"}"\n' + original.code +
            make_harness(original, "func_0B040000", "gt::game::fixture_spin", "Word", 0x0B040000, 0x0B04000C))


def fuzz_for(tmp_path, program, seconds, kind="plain", defines=()):
    includes = [equiv.INCLUDE_DIR, REPO / "include", equiv.RECOMP_INCLUDE_DIR]
    harness, includes = fuzz.prepare(program, includes, tmp_path)
    binary = fuzz.build(harness, includes, kind, defines=defines)
    corpus = tmp_path / "corpus"
    corpus.mkdir(exist_ok=True)
    result = subprocess.run([str(binary), str(corpus), f"-max_total_time={seconds}", "-timeout=5", "-len_control=0",
                             "-max_len=4096", f"-artifact_prefix={tmp_path}/"],
                            capture_output=True, text=True, timeout=seconds + 120)
    crashed = any(tmp_path.glob("crash-*"))
    return crashed, result.stderr


def test_equal_pair_no_mismatch(tmp_path):
    crashed, output = fuzz_for(tmp_path, pair_program(), 10)
    assert not crashed, output[-2000:]
    assert "Done" in output


def test_wrong_argument_is_found(tmp_path):
    crashed, output = fuzz_for(tmp_path, pair_program(), 30, defines=("-DFIXTURE_WRONG_ARGUMENT",))
    assert crashed and "equiv: a0 at call" in output, output[-2000:]


def test_store_before_call_is_found(tmp_path):
    crashed, output = fuzz_for(tmp_path, pair_program(), 30, defines=("-DFIXTURE_STORE_BEFORE_CALL",))
    # the first difference found may be the store itself (a0 outside RAM on the decompiled side) or the memory compare
    assert crashed and "MISMATCH equiv:" in output, output[-2000:]


def test_sabotage_caught(tmp_path):
    crashed, output = fuzz_for(tmp_path, pair_program(), 30, kind="sabotage")
    assert crashed and "equiv: gpr 16" in output, output[-2000:]


def test_decompiled_hang_is_different(tmp_path):
    crashed, output = fuzz_for(tmp_path, pair_program(), 60, defines=("-DFIXTURE_HANG",))
    assert crashed and "MISMATCH decompiled run does not end" in output, output[-2000:]


def test_original_long_loop_is_rejected(tmp_path):
    crashed, output = fuzz_for(tmp_path, spin_program(), 10)
    assert not crashed, output[-2000:]


def test_a_signed_sum_wraps_as_in_the_games_build(tmp_path):
    """The game is built with -fwrapv; without it clang takes `n < n + 1` as true and a right function differs."""
    original = extract_function((FIXTURES / "unit_wrap.cpp").read_text(), 0x0B060000, 0x0B060010)
    program = (f'#include "{FIXTURES / "decomp_wrap.cpp"}"\n' + original.code +
               make_harness(original, "func_0B060000", "gt::game::fixture_wrap", "Word", 0x0B060000, 0x0B060010))
    crashed, output = fuzz_for(tmp_path, program, 10)
    assert not crashed, output[-2000:]


def test_a_branch_only_rejected_inputs_take_is_not_covered(tmp_path):
    """Coverage counts only inputs that ran both sides to the end: a seed rejected after a branch (here the original
    loads from address 0 when a0 is 5) must leave that branch side uncovered."""
    original = extract_function((FIXTURES / "unit_reject.cpp").read_text(), 0x0B050000, 0x0B050014)
    program = (f'#include "{FIXTURES / "decomp_reject.cpp"}"\n' + original.code +
               make_harness(original, "func_0B050000", "gt::game::fixture_reject", "Word", 0x0B050000, 0x0B050014))
    includes = [equiv.INCLUDE_DIR, REPO / "include", equiv.RECOMP_INCLUDE_DIR]
    harness, includes = fuzz.prepare(program, includes, tmp_path)
    binary = fuzz.build(harness, includes, "coverage")
    corpus = tmp_path / "corpus"
    corpus.mkdir()
    (corpus / "a0_is_5").write_bytes(bytes([40, 0, 40, 0, 40, 0, 40, 5]))  # gpr1..gpr3 = 0, a0 = 5
    (corpus / "a0_is_6").write_bytes(bytes([40, 0, 40, 0, 40, 0, 40, 6]))
    counts = fuzz._coverage(binary, corpus, harness, tmp_path, 0x0B050000, None)
    assert counts and all(taken == 0 for _, taken, _ in counts), counts
    assert any(not_taken > 0 for _, _, not_taken in counts), counts
