"""tools.equiv.fuzz on the real dump (skipped without it): a proven function is never DIFFERENT, and a known-bad draft
is (spec 2026-12-14). Needs recomp/ and extracted/; the bad draft needs GT_EQUIV_DRAFTS."""
import os
import shutil
from pathlib import Path

import pytest

from tools import equiv
from tools.equiv import fuzz

REPO = equiv.REPO
RECOMP = REPO / "recomp"
DRAFTS = Path(os.environ.get("GT_EQUIV_DRAFTS", REPO / "equiv_drafts"))
pytestmark = pytest.mark.skipif(
    not ((RECOMP / "generated").is_dir() and (RECOMP / "analysis" / "functions.tsv").is_file()
         and shutil.which(fuzz.CLANG) and equiv.RECOMP_INCLUDE_DIR.is_dir()),
    reason="needs the recompiled dump (recomp/), clang++ with libFuzzer and lcs-recomp")


def scratch_recomp(tmp_path: Path) -> Path:
    """A recomp view with its own analysis/equiv: the fuzz work files never touch a running proof's."""
    view = tmp_path / "recomp"
    (view / "analysis").mkdir(parents=True)
    (view / "generated").symlink_to((RECOMP / "generated").resolve())
    (view / "analysis" / "functions.tsv").symlink_to((RECOMP / "analysis" / "functions.tsv").resolve())
    return view


def test_a_proven_function_is_fuzzed(tmp_path):
    verdict = fuzz.fuzz_function(0x08911B80, REPO, scratch_recomp(tmp_path), None, 60, None)
    assert verdict.verdict == "FUZZED", verdict
    assert verdict.sabotage_caught and verdict.covered == verdict.branches
    assert len(verdict.digest) == 64


@pytest.mark.skipif(not (DRAFTS / "draft-5f772d90__new_batch_19.cpp").is_file(), reason="set GT_EQUIV_DRAFTS")
def test_a_draft_comparing_a_u32_with_blez_is_different(tmp_path):
    verdict = fuzz.fuzz_function(0x08805578, REPO, scratch_recomp(tmp_path),
                                 DRAFTS / "draft-5f772d90__new_batch_19.cpp", 60, None)
    assert verdict.verdict == "DIFFERENT" and verdict.reason.startswith("equiv:"), verdict


@pytest.mark.skipif(not (DRAFTS / "eq-3472.cpp").is_file(), reason="set GT_EQUIV_DRAFTS")
def test_words_read_by_the_comparison_are_not_the_run_s_draws(tmp_path):
    """08BA9498 (draft eq-3472): the exit comparison read words neither run had read, each a fresh draw; they counted
    against the decompiled run's budget and the input was reported as a hang (fuzzer bytes, not game data)."""
    import subprocess
    from tools.equiv.__main__ import Verdict, build_program
    built = build_program(0x08BA9498, REPO, scratch_recomp(tmp_path), DRAFTS / "eq-3472.cpp", sabotage=False)
    assert not isinstance(built, Verdict), built
    harness, includes = fuzz.prepare(built.program, built.includes, tmp_path / "fuzz")
    binary = fuzz.build(harness, includes, "plain")
    case = Path(__file__).parent / "fixtures" / "equiv" / "fuzz_compare_draws_08BA9498.bin"
    output = subprocess.run([str(binary), str(case)], capture_output=True, text=True, timeout=120).stderr
    assert "does not end" not in output, output[-2000:]
