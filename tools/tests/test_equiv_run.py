"""tools.equiv.run: running ESBMC on a harness and reading the verdict."""
import os
import re
import sys
import time
from pathlib import Path

from tools.equiv.run import FLAGS, TRACE_LIMIT, check, parse_output

FIXTURES = Path(__file__).parent / "fixtures" / "equiv"
FAKE = FIXTURES / "fake_esbmc.py"


def run_fake(monkeypatch, mode, tmp_path, **kwargs):
    monkeypatch.setenv("FAKE_ESBMC", mode)
    monkeypatch.setenv("FAKE_ESBMC_LOG", str(tmp_path / "calls.log"))
    return check("int main() { return 0; }\n", [FIXTURES], FAKE, workdir=tmp_path, slice_name=None, **kwargs)


def calls(tmp_path):
    return (tmp_path / "calls.log").read_text().splitlines()


def test_success_with_unwinding_assertions_is_complete_proof(monkeypatch, tmp_path):
    verdict = run_fake(monkeypatch, "equal", tmp_path)
    assert verdict.verdict == "PROVEN" and verdict.complete and verdict.unwind == 8
    assert any("--no-unwinding-assertions" not in line and "-DEQUIV_COMPLETE" in line for line in calls(tmp_path))


def test_success_only_without_unwinding_assertions_is_bounded(monkeypatch, tmp_path):
    verdict = run_fake(monkeypatch, "bounded", tmp_path, unwind=4)
    assert verdict.verdict == "PROVEN" and not verdict.complete and verdict.unwind == 4


def test_proof_needs_the_sabotage_and_reach_twins_to_fail(monkeypatch, tmp_path):
    verdict = run_fake(monkeypatch, "vacuous", tmp_path)
    assert verdict.verdict == "UNKNOWN" and "vacuous" in verdict.reason
    lines = calls(tmp_path)
    assert any("-DEQUIV_REACH" in line for line in lines) or any("-DEQUIV_SABOTAGE" in line for line in lines)


def test_unreachable_end_retries_with_more_unwinding(monkeypatch, tmp_path):
    verdict = run_fake(monkeypatch, "loopy", tmp_path)
    assert (verdict.verdict, verdict.unwind) == ("PROVEN", 32)
    assert any("--unwind 32" in line for line in calls(tmp_path))


def test_still_unreachable_after_escalation_is_unknown(monkeypatch, tmp_path):
    verdict = run_fake(monkeypatch, "vacuous", tmp_path)
    assert verdict.verdict == "UNKNOWN" and verdict.unwind == 128
    assert "unwind/calls 8/16, 32/16, 32/64, 128/64" in verdict.reason


def test_unreachable_end_retries_with_more_calls(monkeypatch, tmp_path):
    verdict = run_fake(monkeypatch, "many_calls", tmp_path)
    assert (verdict.verdict, verdict.unwind) == ("PROVEN", 32)
    assert any("-DEQUIV_MAX_CALLS=64" in line for line in calls(tmp_path))


def test_failure_is_different_and_points_to_why(monkeypatch, tmp_path):
    verdict = run_fake(monkeypatch, "different", tmp_path)
    assert verdict.verdict == "DIFFERENT" and verdict.reason == ""
    assert "--why" in verdict.counterexample
    assert len(calls(tmp_path)) == 1  # no diagnosis unless asked


CHECKS = "".join(f'    EQUIV_CHECK({n}, x == y, "equiv: check {n}");\n' for n in range(10))


def test_why_bisects_to_the_failed_equality(monkeypatch, tmp_path):
    monkeypatch.setenv("FAKE_ESBMC", "different")
    monkeypatch.setenv("FAKE_FAILING_ID", "7")
    monkeypatch.setenv("FAKE_ESBMC_LOG", str(tmp_path / "calls.log"))
    verdict = check("int main() {\n" + CHECKS + "}\n", [FIXTURES], FAKE, workdir=tmp_path, slice_name=None,
                    explain=True)
    assert (verdict.verdict, verdict.reason) == ("DIFFERENT", "equiv: check 7")
    bisection = [line for line in calls(tmp_path) if "-DEQUIV_ONLY_LO=" in line]
    assert 1 <= len(bisection) <= 4  # ceil(log2(10))


def test_huge_trace_truncated_to_64KiB():
    text = ("State 1 file h.cpp line 1\n  x = 1\n" * 20000 + 'Violated property:\n  file h.cpp line 900\n'
            '  assertion co.gpr[2] == cd.gpr[2] && "equiv: v0"\n\nVERIFICATION FAILED\n')
    verdict = parse_output(text, 1, False)
    assert TRACE_LIMIT == 64 * 1024
    assert len(verdict.counterexample.encode()) <= TRACE_LIMIT
    assert verdict.reason == "equiv: v0" and "equiv: v0" in verdict.counterexample  # the end is kept


def test_parse_error_is_unknown_with_compiler_message(monkeypatch, tmp_path):
    verdict = run_fake(monkeypatch, "parse_error", tmp_path)
    assert verdict.verdict == "UNKNOWN"
    assert "use of undeclared identifier 'call_here'" in verdict.reason


def test_solver_crash_is_unknown(monkeypatch, tmp_path):
    verdict = run_fake(monkeypatch, "crash", tmp_path)
    assert verdict.verdict == "UNKNOWN" and "bitwuzla" in verdict.reason


def test_missing_tool_is_unknown(tmp_path):
    verdict = check("int main() {}\n", [], tmp_path / "no-esbmc", workdir=tmp_path, slice_name=None)
    assert verdict.verdict == "UNKNOWN" and "not found" in verdict.reason


def test_timeout_kills_process_group_and_is_unknown(monkeypatch, tmp_path):
    pidfile = tmp_path / "child.pid"
    monkeypatch.setenv("FAKE_PIDFILE", str(pidfile))
    verdict = run_fake(monkeypatch, "sleep", tmp_path, timeout=2)
    assert verdict.verdict == "UNKNOWN" and "timeout" in verdict.reason
    assert verdict.seconds < 20  # the timeout holds: no child keeps the output pipe open
    child = int(pidfile.read_text())

    def alive():
        try:
            return Path(f"/proc/{child}/stat").read_text().split()[2] != "Z"
        except (FileNotFoundError, ProcessLookupError):
            return False

    deadline = time.monotonic() + 10  # SIGKILL lands asynchronously; a loaded machine takes a moment
    while alive() and time.monotonic() < deadline:
        time.sleep(0.05)
    assert not alive()


def test_timeout_counts_cpu_time_not_waiting(monkeypatch, tmp_path):
    # A run that waits (stopped while a verdict's routes hold the CPU, or starved under SCHED_IDLE) is not timed out
    # by the clock: the timeout is the model checker's CPU time, so a verdict does not depend on the machine's load.
    monkeypatch.setenv("FAKE_NAP", "3")
    verdict = run_fake(monkeypatch, "nap", tmp_path, timeout=1, complete=False)
    assert verdict.verdict == "PROVEN", verdict.reason


def test_cpu_bound_run_times_out(monkeypatch, tmp_path):
    verdict = run_fake(monkeypatch, "spin", tmp_path, timeout=1)
    assert verdict.verdict == "UNKNOWN" and "timeout" in verdict.reason
    assert verdict.seconds < 10


def test_parse_output_kinds():
    assert parse_output("VERIFICATION SUCCESSFUL\n", 0, True).complete
    assert not parse_output("VERIFICATION SUCCESSFUL\n", 0, False).complete
    assert parse_output("VERIFICATION FAILED\n", 1, False).verdict == "DIFFERENT"
    assert parse_output("", -9, False).verdict == "UNKNOWN"


def test_fake_tool_is_executable():
    assert os.access(FAKE, os.X_OK) and sys.executable


def test_real_checker_on_the_synthetic_pair(tmp_path):
    import pytest

    from tools import equiv
    from tools.equiv.extract import extract_function, registers_as_locals
    from tools.equiv.harness import make_harness
    if not (equiv.ESBMC.exists() and equiv.RECOMP_INCLUDE_DIR.is_dir()):
        pytest.skip("ESBMC or lcs-recomp missing")
    unit = (FIXTURES / "unit_idioms.cpp").read_text()
    original = extract_function(unit, 0x0B002000, 0x0B002040)
    includes = [equiv.INCLUDE_DIR, equiv.REPO / "include", equiv.RECOMP_INCLUDE_DIR]

    def verdict(sabotage):
        program = (f'#include "{FIXTURES / "decomp_pair.cpp"}"\n' + registers_as_locals(original.code) +
                   make_harness(original, "func_0B002000", "gt::game::fixture_pair", "Word", 0x0B002000, 0x0B002040,
                                sabotage=sabotage))
        work = tmp_path / str(sabotage)
        work.mkdir()
        return check(program, includes, equiv.ESBMC, workdir=work, slice_name=None, defines=["-DEQUIV_RAM_BITS=20"],
                     explain=True)

    proven = verdict(False)
    assert (proven.verdict, proven.complete, proven.reason) == ("PROVEN", True, "")
    different = verdict(True)
    assert (different.verdict, different.reason) == ("DIFFERENT", "equiv: gpr 16")




def test_skip_complete_leaves_out_the_complete_run(monkeypatch, tmp_path):
    verdict = run_fake(monkeypatch, "equal", tmp_path, complete=False)
    assert verdict.verdict == "PROVEN" and not verdict.complete
    assert not any("-DEQUIV_COMPLETE" in line for line in calls(tmp_path))


def test_a_tool_that_is_not_executable_is_unknown(tmp_path):
    # Review I7 (and Review Focus 3): a present but not executable tool is UNKNOWN, not an exception.
    tool = tmp_path / "esbmc"
    tool.write_text("#!/bin/sh\n")
    tool.chmod(0o644)
    verdict = check("int main() {}\n", [], tool, workdir=tmp_path, slice_name=None)
    assert verdict.verdict == "UNKNOWN" and "not executable" in verdict.reason


def test_an_interrupted_run_leaves_no_process_behind(monkeypatch, tmp_path):
    # Review I7: the run has its own session, so Ctrl-C or SIGTERM of tools.equiv must kill its group itself.
    import subprocess as sp
    from tools.equiv import run as runmod
    started = []
    real_popen = sp.Popen

    def popen(*args, **kwargs):
        process = real_popen(*args, **kwargs)
        started.append(process)
        return process
    monkeypatch.setattr(runmod.subprocess, "Popen", popen)
    monkeypatch.setattr(real_popen, "communicate", lambda self, timeout=None: (_ for _ in ()).throw(KeyboardInterrupt))
    try:
        runmod._run(["sleep", "60"], 5)
    except KeyboardInterrupt:
        pass
    else:
        raise AssertionError("the interrupt was swallowed")
    deadline = time.monotonic() + 10
    while started[0].poll() is None and time.monotonic() < deadline:
        time.sleep(0.05)
    assert started[0].poll() is not None


TABLE_PROGRAM = 'int main() { assert(0 && "equiv: jump table"); return 0; }\n'


def run_table(monkeypatch, mode, tmp_path, **kwargs):
    monkeypatch.setenv("FAKE_ESBMC", mode)
    monkeypatch.setenv("FAKE_ESBMC_LOG", str(tmp_path / "calls.log"))
    return check(TABLE_PROGRAM, [FIXTURES], FAKE, workdir=tmp_path, slice_name=None, **kwargs)


def test_a_difference_only_at_an_index_outside_the_jump_table_is_unknown(monkeypatch, tmp_path):
    verdict = run_table(monkeypatch, "table_only", tmp_path)
    assert verdict.verdict == "UNKNOWN" and "leave the table" in verdict.reason
    assert any("-DEQUIV_NO_TABLE_FAIL" in line for line in calls(tmp_path))


def test_a_difference_that_remains_without_the_table_assertion_is_different(monkeypatch, tmp_path):
    assert run_table(monkeypatch, "table_and_more", tmp_path).verdict == "DIFFERENT"


def test_a_twin_without_a_verdict_leaves_the_table_difference_unknown(monkeypatch, tmp_path):
    verdict = run_table(monkeypatch, "table_unclear", tmp_path, timeout=1)
    assert verdict.verdict == "UNKNOWN" and "no verdict" in verdict.reason


def test_a_program_without_a_jump_table_runs_no_table_twin(monkeypatch, tmp_path):
    monkeypatch.setenv("FAKE_ESBMC", "different")
    monkeypatch.setenv("FAKE_ESBMC_LOG", str(tmp_path / "calls.log"))
    assert check("int main() { return 0; }\n", [FIXTURES], FAKE, workdir=tmp_path, slice_name=None).verdict == "DIFFERENT"
    assert not any("EQUIV_NO_TABLE_FAIL" in line for line in calls(tmp_path))


def _loop_program(transform, sabotage=False):
    from tools import equiv
    from tools.equiv.extract import extract_function
    from tools.equiv.harness import make_harness
    original = extract_function((FIXTURES / "unit_loop.cpp").read_text(), 0x0B030000, 0x0B030028)
    assert original.unsupported == []
    return (f'#include "{FIXTURES / "decomp_loop.cpp"}"\n' + transform(original.code) +
            make_harness(original, "func_0B030000", "gt::game::fixture_loop", "Word", 0x0B030000, 0x0B030028,
                         sabotage=sabotage)), [equiv.INCLUDE_DIR, equiv.REPO / "include", equiv.RECOMP_INCLUDE_DIR]


def test_the_original_loop_unwinds_to_its_trip_count_with_registers_as_locals(tmp_path):
    # ESBMC's symbolic execution folds a loop exit only on plain variables: through ctx.gpr[] (an array) or through the
    # `branch_taken` temporary it cannot tell the exit, so every loop of the original ran to the unwind bound, each
    # iteration a path the solver had to rule out (08C4AD04: past 30 min and 5 GB; as locals 42 s, docs/FINDINGS.md)
    import subprocess

    import pytest

    from tools import equiv
    from tools.equiv.extract import registers_as_locals
    if not (equiv.ESBMC.exists() and equiv.RECOMP_INCLUDE_DIR.is_dir()):
        pytest.skip("ESBMC or lcs-recomp missing")

    def unwinding(transform):
        program, includes = _loop_program(transform)
        source = tmp_path / f"loop_{transform.__name__}.cpp"
        source.write_text(program)
        result = subprocess.run([str(equiv.ESBMC), str(source), *FLAGS, "-DEQUIV_RAM_BITS=20",
                                 *[f"-I{path}" for path in includes], "--unwind", "8", "--no-unwinding-assertions",
                                 "--result-only"],
                                capture_output=True, text=True, timeout=600)
        output = result.stdout + result.stderr  # the unwinding messages go to stderr
        return [line for line in output.splitlines() if "nwinding loop" in line and "original_0B030000" in line]

    def unchanged(code):
        return code

    assert any(line.startswith("Not unwinding") for line in unwinding(unchanged))  # without: to the bound
    assert unwinding(registers_as_locals) and not any(line.startswith("Not unwinding")
                                                      for line in unwinding(registers_as_locals))


def test_real_checker_on_the_synthetic_loop(tmp_path):
    import pytest

    from tools import equiv
    from tools.equiv.extract import registers_as_locals
    if not (equiv.ESBMC.exists() and equiv.RECOMP_INCLUDE_DIR.is_dir()):
        pytest.skip("ESBMC or lcs-recomp missing")

    def verdict(sabotage):
        program, includes = _loop_program(registers_as_locals, sabotage)
        work = tmp_path / str(sabotage)
        work.mkdir()
        return check(program, includes, equiv.ESBMC, workdir=work, slice_name=None, defines=["-DEQUIV_RAM_BITS=20"],
                     explain=True)

    proven = verdict(False)
    assert (proven.verdict, proven.complete, proven.reason) == ("PROVEN", True, "")
    assert verdict(True).verdict == "DIFFERENT"


def test_only_the_loops_that_block_the_end_get_more_unwinding(monkeypatch, tmp_path):
    # A helper's fixed 8-trip loop needs 9 passes and blocks the end at --unwind 8. Raising every loop to 32 for it
    # also raised the data loops, whose calls per trip took the solver past its time and memory: most UNKNOWN verdicts
    # of the drafts (docs/FINDINGS.md, "a helper's fixed loop raised every loop"). Only the blocking loops go up.
    verdict = run_fake(monkeypatch, "helper_loops", tmp_path)
    assert (verdict.verdict, verdict.unwind, verdict.unwindset) == ("PROVEN", 8, "7:9,8:9")
    lines = calls(tmp_path)
    assert not any("--unwind 32" in line or ":32" in line for line in lines)
    proofs = [line for line in lines if "-DEQUIV_" not in line.replace("-DEQUIV_MAX_CALLS", "")]
    assert proofs[-1].split("--unwindset ")[1].split()[0] == "7:9,8:9"


def test_a_raised_loop_the_end_does_not_need_goes_back_to_the_bound(monkeypatch, tmp_path):
    verdict = run_fake(monkeypatch, "helper_loops", tmp_path)
    assert "3:" not in verdict.unwindset
    assert any("3:9" in line for line in calls(tmp_path))  # raised while the end was searched, then lowered


def test_a_loop_cut_again_one_pass_past_the_bound_goes_to_four_times_it(monkeypatch, tmp_path):
    # one pass first: raising 08C30DAC's data loop to 32 for its REACH run alone took 5 GB in 114 s
    monkeypatch.setenv("FAKE_TRIPS", "20")
    verdict = run_fake(monkeypatch, "helper_loops", tmp_path)
    assert (verdict.verdict, verdict.unwind, verdict.unwindset) == ("PROVEN", 8, "7:32,8:32")


FIXED_LOOP_PROGRAM = """#include <cassert>
extern "C" unsigned __VERIFIER_nondet_uint();
static unsigned sum_below(unsigned n) { unsigned s = 0; for (unsigned i = 0; i < n; ++i) s += i; return s; }
// a helper's fixed loop, as the drafts' SavedRegisters: ESBMC cuts 8 trips in a called function at --unwind 8
static void save(unsigned *saved) { for (unsigned i = 0; i < 8u; ++i) saved[i] = i; }
int main() {
    unsigned saved[8];
    save(saved);
    const unsigned n = __VERIFIER_nondet_uint() % 64u;
    unsigned b = 0;
    for (unsigned i = 0; i < n; ++i) b += i;  // a data loop: its paths past 8 trips are only pruned
#ifdef EQUIV_SABOTAGE
    b ^= 1u;
#endif
#ifdef EQUIV_REACH
    assert(0 && "equiv: end reached");
#endif
    assert(sum_below(n) == b + saved[0]);
    return 0;
}
"""


def test_real_checker_unwinds_only_the_fixed_loop(tmp_path):
    import pytest

    from tools import equiv
    if not equiv.ESBMC.exists():
        pytest.skip("ESBMC missing")
    verdict = check(FIXED_LOOP_PROGRAM, [], equiv.ESBMC, workdir=tmp_path, slice_name=None, complete=False,
                    float_operations=False)
    assert (verdict.verdict, verdict.unwind, verdict.reason) == ("PROVEN", 8, "")
    assert re.fullmatch(r"\d+:9", verdict.unwindset)  # the fixed loop, one pass more; data loops stay
