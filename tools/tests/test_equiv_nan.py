"""tools.equiv and NaNs: pass-through is exact, a float operation that can see a NaN is never PROVEN.

Spec docs/superpowers/specs/2026-12-03-formal-equivalence-design.md § Floats and NaN payloads; FINDINGS "tools.equiv:
free NaN bits". The fake-ESBMC tests check the procedure; the real-ESBMC ones (skipped without it) check the model.
"""
from pathlib import Path

import pytest

from tools import equiv
from tools.equiv import run as runmod
from tools.equiv.run import check

FIXTURES = Path(__file__).parent / "fixtures" / "equiv"
FAKE = FIXTURES / "fake_esbmc.py"
needs_esbmc = pytest.mark.skipif(not (equiv.ESBMC.exists() and equiv.RECOMP_INCLUDE_DIR.is_dir()),
                                 reason="ESBMC or lcs-recomp missing (tools/setup.sh --with-equiv)")


def run_fake(monkeypatch, mode, tmp_path, **kwargs):
    monkeypatch.setenv("FAKE_ESBMC", mode)
    monkeypatch.setenv("FAKE_ESBMC_LOG", str(tmp_path / "calls.log"))
    return check("int main() { float x = 0; return x; }\n", [FIXTURES], FAKE, workdir=tmp_path, slice_name=None,
                 complete=False, **kwargs)


def calls(tmp_path):
    return (tmp_path / "calls.log").read_text().splitlines()


def test_every_run_encodes_floats_as_bit_vectors(monkeypatch, tmp_path):
    # The SMT float theory has one NaN: the bits of a NaN are free per evaluation, so two copies of one NaN differ
    # (m = bit_cast(x); n = bit_cast(copy of x)). As bit vectors, a NaN keeps its bits through every copy.
    assert "--fp2bv" in runmod.FLAGS
    run_fake(monkeypatch, "equal", tmp_path)
    assert calls(tmp_path) and all("--fp2bv" in line for line in calls(tmp_path))


def test_float_program_gets_the_nan_hazard_run_after_the_twins(monkeypatch, tmp_path):
    verdict = run_fake(monkeypatch, "equal", tmp_path)
    assert verdict.verdict == "PROVEN"
    hazard = [line for line in calls(tmp_path) if "--nan-check" in line]
    assert len(hazard) == 1 and "-DEQUIV_NAN_HAZARD" in hazard[0]
    assert not any(("-DEQUIV_REACH" in line or "-DEQUIV_SABOTAGE" in line) and "--nan-check" in line
                   for line in calls(tmp_path))


def test_a_nan_reaching_a_float_operation_is_unknown_not_proven(monkeypatch, tmp_path):
    verdict = run_fake(monkeypatch, "nan_hazard", tmp_path)
    assert verdict.verdict == "UNKNOWN" and "NaN" in verdict.reason and "payload" in verdict.reason


def test_integer_only_program_skips_the_hazard_run(monkeypatch, tmp_path):
    verdict = run_fake(monkeypatch, "equal", tmp_path, float_operations=False)
    assert verdict.verdict == "PROVEN"
    assert not any("--nan-check" in line for line in calls(tmp_path))


def test_hazard_run_timeout_is_unknown(monkeypatch, tmp_path):
    monkeypatch.setenv("FAKE_ESBMC", "equal")
    monkeypatch.setattr(runmod, "_run", lambda command, timeout: ("", -9, "--nan-check" in command))
    verdict = check("float x;\n", [FIXTURES], FAKE, workdir=tmp_path, slice_name=None, complete=False)
    assert verdict.verdict == "UNKNOWN"


# ---- the real model checker on small programs (no game data) ----
PREFIX = """#include <bit>
#include <cassert>
#include <cmath>
#include <cstdint>
extern "C" unsigned __VERIFIER_nondet_uint();
extern "C" float __VERIFIER_nondet_float();
#ifdef EQUIV_REACH
#define REACH assert(0)
#else
#define REACH (void)0
#endif
#ifdef EQUIV_SABOTAGE
#define SABOTAGE assert(0)
#else
#define SABOTAGE (void)0
#endif
"""
HAZARD_HEADER = '#include "psprecomp/runtime.hpp"\n'


def real(tmp_path, body, **kwargs):
    program = PREFIX + HAZARD_HEADER + "int main() {\n" + body + "\n    REACH;\n    SABOTAGE;\n    return 0;\n}\n"
    includes = [equiv.INCLUDE_DIR, equiv.REPO / "include", equiv.RECOMP_INCLUDE_DIR]
    return check(program, includes, equiv.ESBMC, workdir=tmp_path, slice_name=None, timeout=240,
                 defines=["-DEQUIV_RAM_BITS=20"], complete=False, **kwargs)


@needs_esbmc
def test_a_nan_copied_through_a_function_keeps_its_bits(tmp_path):
    # The failure behind the "unchanged" repair sessions: the same NaN, cast to bits through two copies.
    body = """    float copy_of(float);
    const unsigned u = __VERIFIER_nondet_uint();
    const float x = std::bit_cast<float>(u);
    float y = x;
    assert(std::bit_cast<std::uint32_t>(y) == u);
    assert(std::bit_cast<std::uint32_t>(-y) == (u ^ 0x80000000u));"""
    verdict = real(tmp_path, body.replace("    float copy_of(float);\n", ""), float_operations=False)
    assert verdict.verdict == "PROVEN", verdict.reason


@needs_esbmc
def test_a_float_operation_swapped_is_different(tmp_path):
    body = """    const float x = __VERIFIER_nondet_float(), y = __VERIFIER_nondet_float();
    assert(std::bit_cast<std::uint32_t>(x + y) == std::bit_cast<std::uint32_t>(x - y));"""
    verdict = real(tmp_path, body)
    assert verdict.verdict == "DIFFERENT", verdict.reason


@needs_esbmc
def test_operands_swapped_on_a_nan_are_not_proven(tmp_path):
    # x + y and y + x are equal except in the payload of a NaN (x86: the first NaN operand's): the model has one NaN
    # per operation, so it cannot tell; a NaN that can reach the operation makes the proof UNKNOWN.
    body = """    const std::uint32_t u = __VERIFIER_nondet_uint(), v = __VERIFIER_nondet_uint();
    const float x = std::bit_cast<float>(u), y = std::bit_cast<float>(v);
    assert(std::bit_cast<std::uint32_t>(x + y) == std::bit_cast<std::uint32_t>(y + x));"""
    verdict = real(tmp_path, body)
    assert verdict.verdict == "UNKNOWN" and "NaN" in verdict.reason, (verdict.verdict, verdict.reason)


@needs_esbmc
def test_operations_the_checker_does_not_flag_are_flagged_by_the_header(tmp_path):
    body = """    const std::uint32_t u = __VERIFIER_nondet_uint();
    const float x = std::bit_cast<float>(u);
    assert(std::bit_cast<std::uint32_t>(std::sqrt(x)) == std::bit_cast<std::uint32_t>(std::sqrt(x)));"""
    verdict = real(tmp_path, body)
    assert verdict.verdict == "UNKNOWN" and "NaN" in verdict.reason, (verdict.verdict, verdict.reason)
