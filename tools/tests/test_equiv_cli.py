"""python -m tools.equiv: locating a decompiled function, reducing its file, verdict files and exit codes."""
import json
import re
import shutil
import subprocess
from pathlib import Path

import pytest

import tools.equiv.__main__ as cli
from tools import equiv
from tools.equiv.__main__ import locate, main, reduce_source
from tools.equiv.run import Verdict
from tools.tests.test_import_stubs import _elf_with_sections

FIXTURES = Path(__file__).parent / "fixtures" / "equiv"
LOAD_BASE = 0x08804000


@pytest.fixture
def repo(tmp_path):
    """A synthetic checkout: one decompiled file, one generated unit, functions.tsv."""
    (tmp_path / "src" / "game" / "fixture").mkdir(parents=True)
    shutil.copy(FIXTURES / "decomp_reduce.cpp", tmp_path / "src" / "game" / "fixture" / "reduce.cpp")
    pair = (FIXTURES / "decomp_pair.cpp").read_text() + (
        "#define FIXP(address, name, kind) GT_DECOMP(address, gt::game::fixture_pair::name, gt::ReturnKind::kind)\n"
        "FIXP(0x0B002000u, func_0B002000, DoubleWord);\n")
    (tmp_path / "src" / "game" / "fixture" / "pair.cpp").write_text(pair)
    (tmp_path / "recomp" / "generated").mkdir(parents=True)
    shutil.copy(FIXTURES / "unit_idioms.cpp", tmp_path / "recomp" / "generated" / "generated_unit_0001.cpp")
    (tmp_path / "recomp" / "analysis").mkdir()
    (tmp_path / "recomp" / "analysis" / "functions.tsv").write_text(
        "".join(f"{start - LOAD_BASE:x}\t{size}\n" for start, size in
                ((0x0B001000, 16), (0x0B002000, 64), (0x0B005000, 16), (0x0B00A000, 16))))
    return tmp_path


def test_locate_reads_registration_kind(repo):
    path = repo / "src" / "game" / "fixture" / "pair.cpp"
    assert locate(0x0B002000, repo) == (path, "func_0B002000", "gt::game::fixture_pair", "DoubleWord")
    reduce = repo / "src" / "game" / "fixture" / "reduce.cpp"
    assert locate(0x0B00B000, repo) == (reduce, "func_0B00B000", "gt::game::fixture_reduce", "Word")
    assert locate(0x0B00C000, repo) == (reduce, "named_thing", "gt::core", "Void")


def test_locate_in_a_given_file(repo):
    other = repo / "draft.cpp"
    other.write_text("GT_DECOMP(0x0B002000u, gt::draft::func_0B002000, gt::ReturnKind::Word);\n")
    assert locate(0x0B002000, repo, other) == (other, "func_0B002000", "gt::draft", "Word")


def test_unregistered_address_raises(repo):
    with pytest.raises(LookupError):
        locate(0x0B00F000, repo)


def test_reduce_source_stubs_other_registered_functions():
    text = (FIXTURES / "decomp_reduce.cpp").read_text()
    reduced = reduce_source(text, "func_0B00A000")
    assert "B body marker" not in reduced
    assert "equiv_decomp_call(rt, ctx, 0x0B00B000u)" in reduced
    assert "helper body: kept" in reduced
    assert "A calls B directly" in reduced
    assert reduced.count("void func_0B00B000(") == 1
    assert reduced.startswith('#include "equiv_oracle.hpp"')


def test_reduce_source_keeps_the_target():
    text = (FIXTURES / "decomp_reduce.cpp").read_text()
    reduced = reduce_source(text, "func_0B00B000")
    assert "B body marker" in reduced
    assert "A calls B directly" not in reduced
    assert "equiv_decomp_call(rt, ctx, 0x0B00A000u)" in reduced


def fake_check(verdict):
    def check(program, include_dirs, tool, unwind=8, timeout=300, workdir=None, **kwargs):
        fake_check.program = program
        fake_check.include_dirs = include_dirs
        return Verdict(verdict, complete=verdict == "PROVEN", unwind=unwind, seconds=1.5, calls=16,
                       reason="" if verdict == "PROVEN" else "equiv: v0")
    return check


@pytest.mark.parametrize("verdict,code", [("PROVEN", 0), ("DIFFERENT", 1), ("UNKNOWN", 2)])
def test_exit_codes_follow_verdict(repo, monkeypatch, verdict, code):
    monkeypatch.setattr(cli, "check", fake_check(verdict))
    assert main(["0B002000", "--repo", str(repo)]) == code


def test_program_holds_decompiled_original_and_harness(repo, monkeypatch):
    monkeypatch.setattr(cli, "check", fake_check("PROVEN"))
    main(["0x0B002000", "--repo", str(repo), "--sabotage"])
    program = fake_check.program
    assert "decomp.cpp" in program.splitlines()[0]
    assert "inline void original_0B002000(" in program
    assert "gt::game::fixture_pair::func_0B002000(rd, cd);" in program
    assert "#define EQUIV_SABOTAGE" in program
    assert "r_vfpu" not in program  # neither side touches the VFPU
    assert repo / "src" / "game" / "fixture" in fake_check.include_dirs


def test_verdict_json_written_with_all_keys(repo, monkeypatch):
    monkeypatch.setattr(cli, "check", fake_check("PROVEN"))
    main(["0B002000", "--repo", str(repo), "--unwind", "5"])
    data = json.loads((repo / "recomp" / "analysis" / "equiv" / "0B002000.json").read_text())
    assert set(data) == {"address", "verdict", "complete", "unwind", "unwindset", "calls", "tool", "tool_version",
                         "seconds", "reason", "counterexample", "digest"}
    assert (data["address"], data["verdict"], data["complete"], data["unwind"]) == ("0B002000", "PROVEN", True, 5)


def test_unregistered_address_is_unknown(repo, monkeypatch):
    monkeypatch.setattr(cli, "check", fake_check("PROVEN"))
    assert main(["0B00F000", "--repo", str(repo)]) == 2
    data = json.loads((repo / "recomp" / "analysis" / "equiv" / "0B00F000.json").read_text())
    assert data["verdict"] == "UNKNOWN" and "registered" in data["reason"]


def test_unsupported_original_is_unknown_without_running_the_checker(repo, monkeypatch):
    (repo / "src" / "game" / "fixture" / "jump.cpp").write_text(
        "GT_DECOMP(0x0B005000u, gt::x::func_0B005000, gt::ReturnKind::Word);\n")
    monkeypatch.setattr(cli, "check", lambda *a, **k: pytest.fail("checker run on an unsupported function"))
    assert main(["0B005000", "--repo", str(repo)]) == 2
    data = json.loads((repo / "recomp" / "analysis" / "equiv" / "0B005000.json").read_text())
    assert "register jump" in data["reason"]


def test_an_import_stub_is_unknown_without_running_the_checker(repo, monkeypatch):
    # .sceStub.text holds `jr $ra; nop` on disk but the HLE import at run time: a "proof" against the empty leaf proves
    # a no-op that would replace the import (PR #1391 hung its boot that way; docs/FINDINGS.md)
    (repo / "extracted").mkdir()
    (repo / "extracted" / "EBOOT.elf").write_bytes(
        _elf_with_sections([(".sceStub.text", 0x0B002000 - LOAD_BASE, 0x40)]))
    monkeypatch.setattr(cli, "check", lambda *a, **k: pytest.fail("checker run on an import stub"))
    assert main(["0B002000", "--repo", str(repo)]) == 2
    data = json.loads((repo / "recomp" / "analysis" / "equiv" / "0B002000.json").read_text())
    assert data["verdict"] == "UNKNOWN"
    assert data["reason"].startswith("unsupported: import stub (.sceStub.text)")


def test_batch_writes_summary_tsv_and_counts(repo, monkeypatch, capsys):
    monkeypatch.setattr(cli, "check", fake_check("PROVEN"))
    batch = repo / "list.txt"
    batch.write_text("0B002000\n0B00F000\n")
    summary = repo / "summary.tsv"
    assert main(["--batch", str(batch), "--summary", str(summary), "--repo", str(repo)]) == 0
    rows = [line.split("\t") for line in summary.read_text().splitlines()]
    assert rows[0] == ["address", "verdict", "complete", "seconds", "reason", "resumed"]
    assert [row[:2] for row in rows[1:]] == [["0B002000", "PROVEN"], ["0B00F000", "UNKNOWN"]]
    assert "PROVEN 1 (complete 1), DIFFERENT 0, UNKNOWN 1" in capsys.readouterr().out


def test_why_asks_the_checker_to_name_the_failed_equality(repo, monkeypatch):
    seen = {}

    def check(program, include_dirs, tool, unwind=8, timeout=300, workdir=None, explain=False, **kwargs):
        seen["explain"] = explain
        return Verdict("DIFFERENT", reason="equiv: v0" if explain else "")
    monkeypatch.setattr(cli, "check", check)
    assert main(["0B002000", "--repo", str(repo), "--why"]) == 1
    assert seen["explain"] is True


def test_slice_option_picks_the_memory_slice(repo, monkeypatch):
    # On a helper the batches run in their own slice: in gt-heavy.slice they throttled a verdict's routes at MemoryHigh.
    seen = []

    def check(program, include_dirs, tool, slice_name="gt-heavy.slice", **kwargs):
        seen.append(slice_name)
        return Verdict("PROVEN", complete=True)
    monkeypatch.setattr(cli, "check", check)
    main(["0B002000", "--repo", str(repo)])
    main(["0B002000", "--repo", str(repo), "--slice", "gt-equiv.slice"])
    assert seen == ["gt-heavy.slice", "gt-equiv.slice"]


def test_locate_reads_a_two_argument_shorthand_with_a_fixed_kind(tmp_path):
    source = tmp_path / "two.cpp"
    source.write_text("#define NEW9(address, name) GT_DECOMP(address, gt::game::batch_9::name, gt::ReturnKind::DoubleWord)\n"
                      "NEW9(0x0B00A000u, func_0B00A000);\n")
    assert locate(0x0B00A000, tmp_path, source) == (source, "func_0B00A000", "gt::game::batch_9", "DoubleWord")


def test_skip_complete_reaches_the_checker(repo, monkeypatch):
    seen = {}

    def check(program, include_dirs, tool, unwind=8, timeout=300, workdir=None, complete=True, **kwargs):
        seen["complete"] = complete
        return Verdict("PROVEN", unwind=unwind)
    monkeypatch.setattr(cli, "check", check)
    main(["0B002000", "--repo", str(repo), "--skip-complete"])
    assert seen["complete"] is False


def test_resume_skips_decided_functions_and_reruns_unknown_ones(repo, monkeypatch, capsys):
    ran = []

    def check(program, include_dirs, tool, unwind=8, timeout=300, workdir=None, **kwargs):
        ran.append(program)
        return Verdict("PROVEN", unwind=unwind)
    monkeypatch.setattr(cli, "check", check)
    monkeypatch.setattr(cli, "check", fake_check("DIFFERENT"))
    main(["0B002000", "--repo", str(repo)])  # recorded, with the digest of what it decided
    monkeypatch.setattr(cli, "check", check)
    folder = repo / "recomp" / "analysis" / "equiv"
    (folder / "0B00D000.json").write_text(json.dumps({"verdict": "UNKNOWN"}))
    (repo / "src" / "game" / "fixture" / "d.cpp").write_text(
        "GT_DECOMP(0x0B00D000u, gt::game::fixture_pair::func_0B00D000, gt::ReturnKind::Word);\n")
    (repo / "recomp" / "analysis" / "functions.tsv").write_text(
        (repo / "recomp" / "analysis" / "functions.tsv").read_text() + f"{0x0B00D000 - LOAD_BASE:x}\t64\n")
    batch = repo / "list.txt"
    batch.write_text("0B002000\n0B00D000\n")
    main(["--batch", str(batch), "--repo", str(repo), "--resume"])
    out = capsys.readouterr().out
    assert "0B002000 skipped (DIFFERENT already)" in out
    assert len(ran) == 1


def test_resume_on_one_decided_address_answers_its_verdict(repo, monkeypatch):
    monkeypatch.setattr(cli, "check", fake_check("DIFFERENT"))
    main(["0B002000", "--repo", str(repo)])
    monkeypatch.setattr(cli, "check", lambda *a, **k: pytest.fail("checker run on a decided function"))
    assert main(["0B002000", "--repo", str(repo), "--resume"]) == 1


def test_a_verdict_records_the_digest_of_what_it_proved_and_its_call_bound(repo, monkeypatch):
    monkeypatch.setattr(cli, "check", fake_check("PROVEN"))
    main(["0B002000", "--repo", str(repo)])
    data = json.loads((repo / "recomp" / "analysis" / "equiv" / "0B002000.json").read_text())
    assert len(data["digest"]) == 64 and data["calls"] == 16


def test_resume_reruns_a_function_whose_source_changed(repo, monkeypatch):
    # Review I2: a recorded PROVEN is tied to the sources it proved; an edited body is proved again.
    ran = []
    monkeypatch.setattr(cli, "check", lambda *a, **k: ran.append(1) or Verdict("PROVEN", complete=True, calls=16))
    assert main(["0B002000", "--repo", str(repo), "--resume"]) == 0
    assert main(["0B002000", "--repo", str(repo), "--resume"]) == 0
    assert len(ran) == 1
    pair = repo / "src" / "game" / "fixture" / "pair.cpp"
    pair.write_text(pair.read_text().replace("result.v0 + self", "result.v0 + self + 0u"))
    assert main(["0B002000", "--repo", str(repo), "--resume"]) == 0
    assert len(ran) == 2


def test_a_sabotage_run_keeps_the_recorded_verdict(repo, monkeypatch):
    # Review I2: --sabotage writes its own file; the function's verdict stays.
    monkeypatch.setattr(cli, "check", fake_check("PROVEN"))
    main(["0B002000", "--repo", str(repo)])
    monkeypatch.setattr(cli, "check", fake_check("DIFFERENT"))
    assert main(["0B002000", "--repo", str(repo), "--sabotage"]) == 1
    folder = repo / "recomp" / "analysis" / "equiv"
    assert json.loads((folder / "0B002000.json").read_text())["verdict"] == "PROVEN"
    assert json.loads((folder / "0B002000.sabotage.json").read_text())["verdict"] == "DIFFERENT"


def test_a_resumed_batch_summary_keeps_the_functions_it_skipped(repo, monkeypatch, capsys):
    # Review I3: the summary and the totals count the verdicts recorded before a restart too.
    monkeypatch.setattr(cli, "check", fake_check("PROVEN"))
    batch = repo / "list.txt"
    batch.write_text("0B002000\n")
    summary = repo / "summary.tsv"
    main(["--batch", str(batch), "--summary", str(summary), "--repo", str(repo), "--resume"])
    main(["--batch", str(batch), "--summary", str(summary), "--repo", str(repo), "--resume"])
    rows = [line.split("\t") for line in summary.read_text().splitlines()]
    assert [row[:2] for row in rows[1:]] == [["0B002000", "PROVEN"]]
    assert "PROVEN 1 (complete 1)" in capsys.readouterr().out.splitlines()[-1]


def test_an_error_on_one_function_does_not_stop_the_batch(repo, monkeypatch, capsys):
    # Review I7: one function the tool cannot handle is UNKNOWN; the other 2,000 of the batch still run.
    real = cli.prove

    def prove(address, *args, **kwargs):
        if address == 0x0B002000:
            raise RuntimeError("regex failure")
        return real(address, *args, **kwargs)
    monkeypatch.setattr(cli, "prove", prove)
    monkeypatch.setattr(cli, "check", fake_check("PROVEN"))
    batch = repo / "list.txt"
    batch.write_text("0B002000\n0B00F000\n")
    assert main(["--batch", str(batch), "--repo", str(repo)]) == 0
    out = capsys.readouterr().out
    assert "0B002000 UNKNOWN" in out and "internal error: RuntimeError: regex failure" in out


TAIL = """#include "decomp_registry.hpp"
namespace gt::game::fixture_tail {
void func_0B005000(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { (void)rt; (void)ctx; }
}  // namespace gt::game::fixture_tail
GT_DECOMP(0x0B005000u, gt::game::fixture_tail::func_0B005000, gt::ReturnKind::Word);
"""


def test_a_register_tail_jump_the_asm_clears_becomes_a_dynamic_tail_call(repo, monkeypatch):
    (repo / "src" / "game" / "fixture" / "tail.cpp").write_text(TAIL)
    monkeypatch.setattr(cli, "register_tail_calls_of", lambda repo, address, size: address == 0x0B005000)
    monkeypatch.setattr(cli, "check", fake_check("PROVEN"))
    assert main(["0x0B005000", "--repo", str(repo)]) == 0
    # after the alignment assumption
    assert "equiv_orig_call(rt, ctx, jump_target); { return; }" in without_register_copies(fake_check.program)


def test_without_the_asm_a_register_jump_stays_unknown(repo, monkeypatch):
    (repo / "src" / "game" / "fixture" / "tail.cpp").write_text(TAIL)  # the fixture repo has no extracted/EBOOT.elf
    monkeypatch.setattr(cli, "check", lambda *a, **k: pytest.fail("checker run on an unsupported function"))
    assert main(["0x0B005000", "--repo", str(repo)]) == 2
    record = json.loads((repo / "recomp" / "analysis" / "equiv" / "0B005000.json").read_text())
    assert "register jump" in record["reason"]


def test_a_relative_recomp_path_still_includes_the_decompiled_file(repo, monkeypatch):
    # the harness includes decomp.cpp by its path, which the checker resolves from the harness's own folder
    monkeypatch.chdir(repo)
    monkeypatch.setattr(cli, "check", fake_check("PROVEN"))
    main(["0x0B002000", "--repo", ".", "--recomp", "recomp"])
    included = Path(fake_check.program.splitlines()[0].split('"')[1])
    assert included.is_absolute() and included.is_file()


@pytest.mark.parametrize("original, decompiled, expected", [
    ("ctx.fpr[0] = ctx.fpr[1] + ctx.fpr[2];", "", True),
    ("", "const float x = float_at(rt, a);", True),
    ("", "put_float(rt, a, psp_mul(x, y));", True),
    ("ctx.vfpu[3] = 0.0f;", "", True),
    ("ctx.gpr[2] = ctx.gpr[4] + 1u;", "ctx.gpr[2] = ctx.gpr[4] + 1u;", False),
])
def test_float_operations_are_told_from_both_sources(original, decompiled, expected):
    # An integer-only pair never reaches a float operation: its proof needs no NaN hazard run.
    assert cli.uses_float_operations(original, decompiled) is expected


def test_prove_passes_the_float_flag_to_the_checker(repo, monkeypatch):
    seen = []

    def check(*args, **kwargs):
        seen.append(kwargs.get("float_operations"))
        return Verdict("PROVEN", complete=True, calls=16)
    monkeypatch.setattr(cli, "check", check)
    main(["0B002000", "--repo", str(repo)])
    assert seen == [False]  # the synthetic fixture pair is integer-only


def without_register_copies(program: str) -> str:
    """The program without the copies between ctx and the original's register locals (extract.registers_as_locals)."""
    return re.sub(r"(?:ctx\.gpr\[\d+\] = gpr_\d+;|gpr_\d+ = ctx\.gpr\[\d+\];) ?", "", program)

FALL = """#include "decomp_registry.hpp"
namespace gt::game::fixture_fall {
void func_0B00F000(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { (void)rt; (void)ctx; }
}  // namespace gt::game::fixture_fall
GT_DECOMP(0x0B00F000u, gt::game::fixture_fall::func_0B00F000, gt::ReturnKind::Word);
"""


def _falling_repo(repo):
    (repo / "src" / "game" / "fixture" / "fall.cpp").write_text(FALL)
    tsv = repo / "recomp" / "analysis" / "functions.tsv"
    tsv.write_text(tsv.read_text() + f"{0x0B00F000 - LOAD_BASE:x}\t8\n")


def test_a_call_into_the_next_function_is_a_call_then_a_tail_call(repo, monkeypatch):
    _falling_repo(repo)
    monkeypatch.setattr(cli, "check", fake_check("PROVEN"))
    assert main(["0x0B00F000", "--repo", str(repo)]) == 0
    assert ("equiv_orig_call(rt, ctx, 0x0B000100u); equiv_orig_call(rt, ctx, 0x0B00F008u); { return; }"
            in without_register_copies(fake_check.program))


def test_a_difference_where_the_original_falls_into_the_next_function_is_not_reported_as_one(repo, monkeypatch):
    # the callee may never return (a throw): the model's second call then never happens in the original either
    _falling_repo(repo)
    monkeypatch.setattr(cli, "check", fake_check("DIFFERENT"))
    assert main(["0x0B00F000", "--repo", str(repo)]) == 2
    record = json.loads((repo / "recomp" / "analysis" / "equiv" / "0B00F000.json").read_text())
    assert record["verdict"] == "UNKNOWN" and "0B00F008" in record["reason"] and "equiv: v0" in record["reason"]


def test_function_end_stops_at_a_function_that_starts_inside_it():
    functions = {0x08864A74: 128, 0x08864AC8: 152, 0x08865000: 8}
    assert cli.function_end(functions, 0x08864A74) == 0x08864AC8
    assert cli.function_end(functions, 0x08864AC8) == 0x08864AC8 + 152
    assert cli.function_end({0x1000: 8}, 0x1000) == 0x1008


def test_later_units_are_the_following_generated_files(tmp_path):
    for number in (1, 2, 3):
        (tmp_path / f"generated_unit_{number:04d}.cpp").write_text(f"unit {number}")
    assert cli.later_units(tmp_path, tmp_path / "generated_unit_0001.cpp") == ["unit 2", "unit 3"]
    assert cli.later_units(tmp_path, tmp_path / "generated_unit_0003.cpp") == []
    assert cli.later_units(tmp_path, tmp_path / "other.cpp") == []


def test_without_the_elf_there_are_no_jump_tables(tmp_path):
    assert cli.jump_tables_of(tmp_path, 0x08900000, 16) == {}


def test_a_resumed_verdict_keeps_the_loops_unwound_past_the_bound(repo, monkeypatch):
    monkeypatch.setattr(cli, "check", lambda *a, **k: Verdict("PROVEN", unwind=8, unwindset="7:32", calls=16))
    main(["0B002000", "--repo", str(repo)])
    record = repo / "recomp" / "analysis" / "equiv" / "0B002000.json"
    assert json.loads(record.read_text())["unwindset"] == "7:32"
    monkeypatch.setattr(cli, "check", lambda *a, **k: pytest.fail("checker run on a decided function"))
    main(["0B002000", "--repo", str(repo), "--resume"])
    assert json.loads(record.read_text())["unwindset"] == "7:32"


TYPED = """#include "gt/functions/0B00.hpp"
#include "gt/game/typed.hpp"

namespace gt::game {

// What it does.
GT_FUNCTION(0x0B00A000u, func_0B00A000, Word, (Game &game, u32 a0)) {
    return a0 == 0u ? 0u : func_0B00B000(game, a0, 1.0f);
}

GT_FUNCTION(0x0B00B000u, func_0B00B000, Word, (Game &game, u32 a0, float f12)) {
    func_0B00C000(game);
    return a0;
}

} // namespace gt::game
"""


@pytest.fixture
def typed(tmp_path):
    (tmp_path / "include/gt/functions").mkdir(parents=True)
    (tmp_path / "include/gt/functions/0B00.hpp").write_text(
        "#pragma once\n#include \"direct_call.hpp\"\nnamespace gt::game {\n"
        "GT_DECLARE(0x0B00A000u, func_0B00A000, Word, (Game &game, u32 a0), (game, a0))\n"
        "GT_DECLARE(0x0B00B000u, func_0B00B000, Word, (Game &game, u32 a0, float f12), (game, a0, f12))\n"
        "GT_DECLARE_GUEST(0x0B00C000u, func_0B00C000, Void, (Game &game), (game))\n}\n")
    (tmp_path / "src").mkdir()
    (tmp_path / "src/fn.cpp").write_text(TYPED)
    return tmp_path


def test_locate_a_function_with_real_parameters(typed):
    assert locate(0x0B00B000, typed) == (typed / "src/fn.cpp", "func_0B00B000_entry", "gt::game", "Word")


def test_reduce_keeps_one_function_and_the_declarations_it_uses(typed):
    text = reduce_source(TYPED, "func_0B00A000_entry", typed / "include")
    assert "return a0 == 0u" in text and "func_0B00C000" not in text and text.count("GT_DECLARE") == 2
    assert "gt/functions" not in text and '#include "direct_call.hpp"' in text


def test_a_function_that_gets_a_pointer_to_a_struct(typed):
    """The declarations bring the names of the structs; the parameter comes from its register and its fields from the memory of the run."""
    page = typed / "include/gt/functions/0B00.hpp"
    page.write_text(page.read_text().replace("(Game &game, u32 a0, float f12)", "(Game &game, Ptr<Thing> a0, float f12)"))
    source = TYPED.replace("u32 a0, float f12)) {", "Ptr<Thing> a0, float f12)) {").replace("    return a0;", "    return a0->count;")
    source = '#include "gt/types/things.hpp"\n' + source.replace('#include "gt/game/typed.hpp"\n', "")
    (typed / "include/gt/types").mkdir()
    (typed / "include/gt/types/declared.hpp").write_text('#pragma once\n#include "gt/memory.hpp"\nnamespace gt::game { GT_STRUCT_DECLARE(Thing); }\n')
    (typed / "include/gt/types/things.hpp").write_text('#pragma once\n#include "gt/types/declared.hpp"\nnamespace gt::game {\nGT_STRUCT(Thing, 0x8) {\n'
                                                       "    GT_STRUCT_BEGIN(Thing, 0x8)\n    GT_MEMBER(u32, count, 0x4);\n};\n}\n")
    caller = reduce_source(source, "func_0B00A000_entry", typed / "include")
    assert '#include "gt/types/declared.hpp"\nnamespace gt::game {\nusing u32' in caller
    program = typed / "program.cpp"
    program.write_text(reduce_source(source, "func_0B00B000_entry", typed / "include"))
    done = subprocess.run(["clang++", "-std=c++20", "-fsyntax-only", *(f"-I{x}" for x in (equiv.INCLUDE_DIR, typed / "include", equiv.REPO / "include", equiv.RECOMP_INCLUDE_DIR)),
                           str(program)], capture_output=True, text=True)
    assert done.returncode == 0, done.stderr[:2000]
    assert "gt::detail::memory = &rt.memory();" in (equiv.INCLUDE_DIR / "direct_call.hpp").read_text()


def test_what_sources_take_from_the_direct_calls_is_in_the_replacement_too():
    """`with_words<func_…>` stands in the tables and helpers of the game: a unit that uses it must compile against the replacement."""
    assert "with_words = " in (equiv.INCLUDE_DIR / "direct_call.hpp").read_text()


def test_reduce_without_the_headers_keeps_the_includes(tmp_path):
    assert '#include "gt/functions/0B00.hpp"' in reduce_source(TYPED, "func_0B00A000_entry", tmp_path)


def test_reduce_does_not_declare_again_what_another_header_brings(typed):
    (typed / "include/gt/game").mkdir(parents=True)
    (typed / "include/gt/game/outer.hpp").write_text('#include "gt/game/inner.hpp"\n')
    (typed / "include/gt/game/inner.hpp").write_text('#include "gt/game/outer.hpp"\n#include "gt/functions/0B00.hpp"\n')
    source = TYPED.replace("typed.hpp", "outer.hpp")
    text = reduce_source(source, "func_0B00A000_entry", typed / "include")
    assert "GT_DECLARE" not in text and '#include "gt/game/outer.hpp"' in text


def test_reduce_still_declares_the_pages_no_other_header_brings(typed):
    (typed / "include/gt/functions/0C00.hpp").write_text("GT_DECLARE(0x0C00A000u, func_0C00A000, Void, (Game &game), (game))\n")
    (typed / "include/gt/game").mkdir(parents=True)
    (typed / "include/gt/game/typed.hpp").write_text('#include "gt/functions/0C00.hpp"\n')
    source = '#include "gt/functions/0C00.hpp"\n' + TYPED.replace("func_0B00C000(game);", "func_0C00A000(game);")
    text = reduce_source(source, "func_0B00B000_entry", typed / "include")
    assert text.count("GT_DECLARE") == 1 and "func_0B00B000, Word" in text


@pytest.mark.skipif(shutil.which("clang++") is None or not equiv.RECOMP_INCLUDE_DIR.is_dir(), reason="clang++ or lcs-recomp missing")
def test_a_file_that_includes_the_natives_header_compiles_with_the_prover(typed):
    root = Path(__file__).parents[2]
    source = typed / "reduced.cpp"
    text = '#include "gt/functions/08A5.hpp"\n#include "gt/game/typed.hpp"\n#include "gt/game/natives.hpp"\n#include "gt/guest.hpp"\n'
    text += "namespace gt::game {\nGT_FUNCTION(0x08A5B9ECu, gt_core_holder_destroy, Word, (Game &game, u32 holder)) {\n"
    text += "    return structured::word(game, holder);\n}\n}\n"
    source.write_text(reduce_source(text, "gt_core_holder_destroy_entry", root / "include"))
    result = subprocess.run(["clang++", "-std=c++20", "-fsyntax-only", f"-I{equiv.INCLUDE_DIR}", f"-I{root / 'include'}",
                             f"-I{equiv.RECOMP_INCLUDE_DIR}", str(source)], capture_output=True, text=True, timeout=60)
    assert result.returncode == 0, result.stderr


@pytest.mark.skipif(shutil.which("clang++") is None or not equiv.RECOMP_INCLUDE_DIR.is_dir(), reason="clang++ or lcs-recomp missing")
def test_the_calls_of_the_real_headers_compile_with_those_of_the_prover(typed):
    root = Path(__file__).parents[2]
    source = typed / "reduced.cpp"
    source.write_text(reduce_source(TYPED.replace("func_0B00C000(game);", "structured::call_virtual(game, a0, 8u, {a0}, {f12});"),
                                    "func_0B00B000_entry", typed / "include"))
    result = subprocess.run(["clang++", "-std=c++20", "-fsyntax-only", f"-I{equiv.INCLUDE_DIR}", f"-I{root / 'include'}",
                             f"-I{equiv.RECOMP_INCLUDE_DIR}", str(source)], capture_output=True, text=True, timeout=60)
    assert result.returncode == 0, result.stderr
