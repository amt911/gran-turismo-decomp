"""tools.equiv.fuzz: coverage, verdicts, records and the batch CLI (spec 2026-12-14). The fuzzing itself is in
test_equiv_fuzz_runtime.py; these tests need no compiler."""
import json
import shutil
from pathlib import Path

import pytest

from tools.equiv import fuzz
from tools.equiv.fuzz import FuzzVerdict, branch_counts, decide

HARNESS = "/work/08911B80/fuzz/harness_fuzz.cpp"


def export(name="_Z17original_08911B80RN9psprecomp7RuntimeERNS_15AllegrexContextE", branches=None):
    branches = branches if branches is not None else [[66, 11, 66, 23, 730, 807, 0, 0, 4],
                                                      [78, 11, 78, 23, 0, 807, 0, 0, 4]]
    return {"data": [{"functions": [
        {"name": "_ZN12_GLOBAL__N_19new_epochERN9psprecomp7RuntimeEj", "filenames": [HARNESS],
         "branches": [[10, 1, 10, 5, 0, 0, 0, 0, 4]]},
        {"name": name, "filenames": [HARNESS, "/x/runtime.hpp"], "branches": branches},
    ]}]}


def test_branch_counts_by_substring():
    assert branch_counts(export(), 0x08911B80, HARNESS) == [(66, 730, 807), (78, 0, 807)]


def test_branch_counts_only_in_the_harness_file():
    branches = [[66, 11, 66, 23, 730, 807, 0, 0, 4], [120, 3, 120, 9, 0, 0, 1, 1, 4]]
    assert branch_counts(export(branches=branches), 0x08911B80, HARNESS) == [(66, 730, 807)]


def test_branch_counts_missing_function():
    with pytest.raises(LookupError):
        branch_counts(export(name="_Z17original_08800000Rv"), 0x08911B80, HARNESS)


def test_decide_fuzzed_with_the_sc_retry_exempt():
    verdict = decide(None, False, [(66, 730, 807), (78, 0, 807)], {78}, True)
    assert verdict.verdict == "FUZZED"
    assert (verdict.branches, verdict.covered) == (3, 3)


def test_decide_missed_branch_unknown():
    verdict = decide(None, False, [(66, 730, 0), (78, 0, 807)], {78}, True)
    assert verdict.verdict == "UNKNOWN"
    assert "branches 2/3" in verdict.reason and "66" in verdict.reason
    assert verdict.missed_lines == [66]


def test_decide_infeasible_only_exempts_the_retry_side():
    verdict = decide(None, False, [(78, 0, 0)], {78}, True)
    assert verdict.verdict == "UNKNOWN" and verdict.missed_lines == [78]


def test_decide_sabotage_not_caught():
    verdict = decide(None, False, [(66, 1, 1)], set(), False)
    assert verdict.verdict == "UNKNOWN" and "sabotage not caught" in verdict.reason


def test_decide_no_branches_needs_the_sabotage():
    assert decide(None, False, [], set(), True).verdict == "FUZZED"
    assert decide(None, False, [], set(), False).verdict == "UNKNOWN"


def test_unreproduced_crash_is_unknown():
    verdict = decide("equiv: v0", False, [], set(), True)
    assert verdict.verdict == "UNKNOWN" and "did not reproduce" in verdict.reason


def test_decide_different():
    verdict = decide("equiv: memory at call 2 (word 088201C4)", True, [], set(), False)
    assert verdict.verdict == "DIFFERENT" and verdict.reason == "equiv: memory at call 2 (word 088201C4)"


def test_mismatch_message_from_output():
    output = ("INFO: x\nfuzz: harness_fuzz.cpp:312: f: Assertion `(target == o_target[k]) && \"equiv: call target\"' "
              "failed.\nMISMATCH (target == o_target[k]) && \"equiv: call target\"\n==1== ERROR: libFuzzer: deadly signal\n")
    assert fuzz.mismatch_message(output) == "equiv: call target"
    assert fuzz.mismatch_message("MISMATCH decompiled run does not end\n") == "decompiled run does not end"
    assert fuzz.mismatch_message("MISMATCH equiv: memory at exit (word 08800010)\n") == \
        "equiv: memory at exit (word 08800010)"
    assert fuzz.mismatch_message("Done 100 runs\n") is None


def test_executed_units_from_output():
    assert fuzz.executed_units("stat::number_of_executed_units: 7276826\nstat::x: 1\n") == 7276826
    assert fuzz.executed_units("nothing\n") == 0


def test_seeds_are_deterministic(tmp_path):
    fuzz.write_seeds(tmp_path / "a", 0x08911B80, count=3, size=16)
    fuzz.write_seeds(tmp_path / "b", 0x08911B80, count=3, size=16)
    a = sorted(p.read_bytes() for p in (tmp_path / "a").iterdir())
    b = sorted(p.read_bytes() for p in (tmp_path / "b").iterdir())
    assert a == b and len(a) == 3 and all(len(seed) == 16 for seed in a)


def test_record_written(tmp_path):
    verdict = FuzzVerdict("FUZZED", execs=10, seconds=1.5, branches=4, covered=4, sabotage_caught=True)
    draft = tmp_path / "draft.cpp"
    path = fuzz.record(tmp_path, 0x08911B80, verdict, "clang version 23.1.5", draft)
    data = json.loads(path.read_text())
    assert data["source"] == str(draft.resolve())
    assert path.name == "08911B80.fuzz.json"
    assert data["verdict"] == "FUZZED" and data["execs"] == 10 and data["tool"] == "clang version 23.1.5"


def test_cli_batch_summary_and_resume(tmp_path, monkeypatch):
    calls = []

    def fake(address, repo, recomp, file, seconds, slice_name):
        calls.append((address, file))
        return FuzzVerdict("DIFFERENT" if address == 0x08805578 else "FUZZED", reason="r", execs=5, seconds=2.0)

    monkeypatch.setattr(fuzz, "fuzz_function", fake)
    monkeypatch.setattr(fuzz, "clang_version", lambda: "clang test")
    batch = tmp_path / "list.txt"
    batch.write_text("08805578 drafts/a.cpp\n08911B80\n08805578 drafts/b.cpp\n08911B80 drafts/c.cpp\n")
    summary = tmp_path / "sum.tsv"
    recomp = tmp_path / "recomp"
    argv = ["--batch", str(batch), "--summary", str(summary), "--recomp", str(recomp), "--repo", str(tmp_path)]
    assert fuzz.main(argv) == 0
    rows = [line.split("\t") for line in summary.read_text().splitlines()]
    # one line per draft; a FUZZED address skips its other drafts, a DIFFERENT one tries the next draft
    assert [row[:2] for row in rows] == [["08805578", "DIFFERENT"], ["08911B80", "FUZZED"], ["08805578", "DIFFERENT"]]
    assert [row[4] for row in rows] == ["drafts/a.cpp", "", "drafts/b.cpp"]
    assert [file for _, file in calls] == [Path("drafts/a.cpp"), None, Path("drafts/b.cpp")]
    calls.clear()
    batch.write_text(batch.read_text() + "08805578 drafts/d.cpp\n")
    assert fuzz.main(argv + ["--resume"]) == 0
    assert calls == [(0x08805578, Path("drafts/d.cpp"))]


def test_cli_batch_stops_on_the_stop_file(tmp_path, monkeypatch):
    calls = []
    stop = tmp_path / "stop"

    def fake(address, repo, recomp, file, seconds, slice_name):
        calls.append(address)
        stop.touch()
        return FuzzVerdict("UNKNOWN", reason="r")

    monkeypatch.setattr(fuzz, "fuzz_function", fake)
    monkeypatch.setattr(fuzz, "clang_version", lambda: "clang test")
    batch = tmp_path / "list.txt"
    batch.write_text("08805578\n08911B80\n")
    assert fuzz.main(["--batch", str(batch), "--recomp", str(tmp_path / "r"), "--repo", str(tmp_path),
                      "--stop", str(stop)]) == 0
    assert calls == [0x08805578]


def test_runtime_hash_covers_the_fuzz_runtime_and_driver(tmp_path, monkeypatch):
    first = fuzz.runtime_hash()
    assert len(first) == 64 and fuzz.runtime_hash() == first
    copy = tmp_path / "fuzz_include"
    shutil.copytree(fuzz.FUZZ_INCLUDE, copy)
    monkeypatch.setattr(fuzz, "FUZZ_INCLUDE", copy)
    assert fuzz.runtime_hash() == first
    (copy / "equiv_fuzz_main.cpp").write_text((copy / "equiv_fuzz_main.cpp").read_text() + "// changed\n")
    assert fuzz.runtime_hash() != first


class _Built:
    def __init__(self, work):
        self.work, self.program, self.includes, self.digest_parts = work, "", [], ("p",)


def _fake_pipeline(monkeypatch, tmp_path, rounds):
    """fuzz_function with every external step faked: `rounds` gives the branch counts after each plain run."""
    import tools.equiv.__main__ as cli
    state = {"fuzz": 0, "coverage": 0, "sabotage": 0}
    monkeypatch.setattr(cli, "build_program", lambda *a, **k: _Built(tmp_path / "work"))
    monkeypatch.setattr(fuzz, "source_digest", lambda built: "d")

    def prepare(program, includes, work):
        work.mkdir(parents=True, exist_ok=True)
        (work / "harness_fuzz.cpp").write_text("")
        return work / "harness_fuzz.cpp", includes

    monkeypatch.setattr(fuzz, "prepare", prepare)
    monkeypatch.setattr(fuzz, "build", lambda harness, includes, kind: Path(kind))

    def run_fuzz(binary, corpus, artifacts, seconds, slice_name):
        if str(binary) == "sabotage":
            state["sabotage"] += 1
            return "", artifacts / "crash-x"
        state["fuzz"] += 1
        return "stat::number_of_executed_units: 10\n", None

    monkeypatch.setattr(fuzz, "_fuzz", run_fuzz)

    def coverage(*args):
        state["coverage"] += 1
        return rounds[state["coverage"] - 1]

    monkeypatch.setattr(fuzz, "_coverage", coverage)
    return state


def test_a_near_miss_gets_one_more_round(tmp_path, monkeypatch):
    state = _fake_pipeline(monkeypatch, tmp_path, [[(10, 5, 0)], [(10, 5, 1)]])
    verdict = fuzz.fuzz_function(0x08911B80, tmp_path, tmp_path, None, 1, None)
    assert verdict.verdict == "FUZZED" and verdict.execs == 20
    assert state == {"fuzz": 2, "coverage": 2, "sabotage": 1}


def test_a_far_miss_ends_after_one_round(tmp_path, monkeypatch):
    state = _fake_pipeline(monkeypatch, tmp_path, [[(n, 0, 0) for n in range(1, 4)]])
    verdict = fuzz.fuzz_function(0x08911B80, tmp_path, tmp_path, None, 1, None)
    assert verdict.verdict == "UNKNOWN" and verdict.missed_lines == [1, 2, 3]
    assert state["fuzz"] == 1


def test_the_coverage_replay_has_a_per_input_timeout_and_a_bounded_total(tmp_path, monkeypatch):
    """A replay of the corpus hung 20 min in a futex wait (2026-12-16): it carries libFuzzer's per-input timeout and a
    total bound well under the old 1800 s."""
    calls = []

    def run(command, timeout, slice_name, env=None):
        calls.append((command, timeout))
        return ""

    monkeypatch.setattr(fuzz, "_run", run)
    with pytest.raises((ValueError, LookupError)):
        fuzz._coverage(Path("/bin/fuzz_coverage"), tmp_path, Path("/h.cpp"), tmp_path, 0x0B050000, None)
    replay, total = calls[0]
    assert replay[1:3] == ["-runs=0", str(tmp_path)] and "-timeout=120" in replay
    assert total <= 900
