from pathlib import Path
from tools import progress

import pytest

from tools.progress import (LOAD_BASE, decompiled_functions, import_stub_entries, load_functions, load_proven, main,
                            report)
from tools.tests.test_import_stubs import _elf_with_sections

FUNCTIONS_TSV = "28\t132\nac\t96\n331f60\t120\n332018\t344\n400000\t1000\n"


def write_src(root: Path, relative: str, text: str) -> None:
    path = root / relative
    path.parent.mkdir(parents=True, exist_ok=True)
    path.write_text(text)


def test_load_functions_reads_hex_entries_and_decimal_sizes(tmp_path: Path):
    tsv = tmp_path / "functions.tsv"
    tsv.write_text(FUNCTIONS_TSV)
    assert load_functions(tsv) == {0x28: 132, 0xAC: 96, 0x331F60: 120, 0x332018: 344, 0x400000: 1000}


def test_decompiled_functions_finds_registrations_and_classifies_by_directory(tmp_path: Path):
    write_src(tmp_path, "libc/memset.cpp", "GT_DECOMP(0x08B36018u, gt::libc::memset, gt::ReturnKind::Word);\n")
    write_src(tmp_path, "libc/strlen.cpp", "GT_DECOMP(0x08B35F60u, gt::libc::strlen, gt::ReturnKind::Word);\n")
    write_src(tmp_path, "game/race.cpp", "GT_DECOMP(0x08804028u, gt::race::tick, gt::ReturnKind::None);\n")
    found = decompiled_functions(tmp_path)
    assert found == {0x332018: "sdk", 0x331F60: "sdk", 0x28: "game"}


def test_report_counts_functions_and_bytes_per_kind(tmp_path: Path):
    functions = {0x28: 132, 0xAC: 96, 0x331F60: 120, 0x332018: 344, 0x400000: 1000}
    lines = report(functions, {0x332018: "sdk", 0x331F60: "sdk", 0x28: "game"})
    text = "\n".join(lines)
    assert "functions: 3 / 5 decompiled" in text
    assert "bytes: 596 / 1692" in text
    assert "game: 1 functions, 132 bytes" in text
    assert "sdk: 2 functions, 464 bytes" in text


def test_report_flags_a_registration_that_is_not_a_function_entry():
    lines = report({0x28: 132}, {0x30: "game"})
    assert any("not a known function entry" in line and "0x08804030" in line for line in lines)


def test_load_base_matches_the_runtime_base():
    assert LOAD_BASE == 0x08804000


def test_decompiled_functions_rejects_an_address_below_the_load_base(tmp_path: Path):
    write_src(tmp_path, "libc/bad.cpp", "GT_DECOMP(0x00001000u, gt::libc::bad, gt::ReturnKind::Word);\n")
    with pytest.raises(ValueError):
        decompiled_functions(tmp_path)


def test_decompiled_functions_skips_a_commented_out_registration(tmp_path: Path):
    write_src(
        tmp_path,
        "game/race.cpp",
        "GT_DECOMP(0x08804028u, gt::race::tick, gt::ReturnKind::Void);\n"
        "// Not comparable yet (reads files inside a case), so not swapped in: "
        "GT_DECOMP(0x088040ACu, gt::race::load, gt::ReturnKind::Void);\n",
    )
    assert decompiled_functions(tmp_path) == {0x28: "game"}


def test_decompiled_functions_counts_template_registrations(tmp_path: Path):
    write_src(
        tmp_path,
        "game/as_class.cpp",
        "GT_DECOMP_AS_CLASS(0x08804028u, 0x08A76AB4u, 0x08804100u);\n"
        "// GT_DECOMP_AS_CLASS(0x088040ACu, 0x08A76AB4u, 0x08804100u);\n",
    )
    assert decompiled_functions(tmp_path) == {0x28: "game"}


def test_decompiled_functions_counts_single_argument_template_registrations(tmp_path: Path):
    write_src(tmp_path, "core/trivial.cpp", "GT_DECOMP_EMPTY(0x08804028u);\nGT_DECOMP_ZERO(0x088040ACu);\n")
    assert decompiled_functions(tmp_path) == {0x28: "game", 0xAC: "game"}


def test_decompiled_functions_counts_template_names_with_digits(tmp_path: Path):
    write_src(tmp_path, "core/leaves.cpp", "GT_DECOMP_RETURN_ARG0(0x08804028u);\n")
    assert decompiled_functions(tmp_path) == {0x28: "game"}


def test_decompiled_functions_counts_a_subsystems_shorthand_registrations(tmp_path: Path):
    # src/game/race/race_operator.cpp: #define RACE_OPERATOR(address, name, kind) GT_DECOMP(address, ...)
    write_src(
        tmp_path,
        "game/race/race_operator.cpp",
        "#define RACE_OPERATOR(address, name, kind) GT_DECOMP(address, gt::game::race_operator::name, kind)\n"
        "RACE_OPERATOR(0x08804028u, window_max, Word);\n"
        "// RACE_OPERATOR(0x088040ACu, set_window_max, Void);\n"
        "    GT_FIELD(guest::be16, race_type, 0x04);\n",
    )
    assert set(decompiled_functions(tmp_path)) == {0x08804028 - LOAD_BASE}


def test_decompiled_functions_counts_a_one_argument_instance_macro(tmp_path: Path):
    # src/game/unsorted/hot_batch_63.cpp: #define HOT63_CONTAINER(address) HOT63(address, get_empty_container, Word)
    write_src(
        tmp_path,
        "game/unsorted/hot_batch_63.cpp",
        "#define HOT63_CONTAINER(address) HOT63(address, get_empty_container, Word)\n"
        "HOT63_CONTAINER(0x08BF0630u);\n"
        "// HOT63_CONTAINER(0x08C0919Cu);\n"
        "    SOME_TABLE(0x08C12FF8u)\n",
    )
    assert set(decompiled_functions(tmp_path)) == {0x08BF0630 - LOAD_BASE}


def test_a_one_argument_macro_that_is_not_a_registration_is_not_counted(tmp_path: Path):
    # FOO(0x10); is a plain macro call with a small constant: not a runtime function address, so not a registration
    write_src(tmp_path, "game/unsorted/x.cpp", "FOO(0x10);\nBAR(0x1234u);\nHOT63_CONTAINER(0x08BF0630u);\n")
    assert set(decompiled_functions(tmp_path)) == {0x08BF0630 - LOAD_BASE}


PROVEN_TXT = ("# address\tbound\ttool\tdate\n"
              "08804028\tcomplete\tesbmc 8.8.0\t2026-12-04\n"
              "088040AC\tcomplete\tesbmc 8.8.0\t2026-12-04\n"
              "08B35F60\tbounded:8\tesbmc 8.8.0\t2026-12-04\n")


def test_progress_reports_proven_apart(tmp_path: Path):
    path = tmp_path / "proven.txt"
    path.write_text(PROVEN_TXT)
    functions = {0x28: 132, 0xAC: 96, 0x331F60: 120, 0x332018: 344}
    lines = report(functions, {0x28: "game", 0xAC: "game", 0x331F60: "game"}, load_proven(path))
    assert "verified by proof: 3 (complete 2, bounded 1)" in lines


def test_a_proof_of_a_function_not_decompiled_is_not_counted(tmp_path: Path):
    path = tmp_path / "proven.txt"
    path.write_text(PROVEN_TXT)
    lines = report({0x28: 132, 0xAC: 96, 0x331F60: 120}, {0x28: "game"}, load_proven(path))
    assert "verified by proof: 1 (complete 1, bounded 0)" in lines


def test_no_proven_file_prints_no_proof_line():
    assert not any(line.startswith("verified by proof") for line in report({0x28: 132}, {0x28: "game"}))


# Sony import stubs (.sceStub.text, ELF 0x4767F8, 0xA48 bytes): HLE imports at run time, never decompilation targets.
STUB_A, STUB_B = 0x4767F8, 0x477238


def test_report_leaves_import_stubs_out_of_the_totals():
    functions = {0x28: 132, 0xAC: 96, STUB_A: 8, STUB_B: 8}
    lines = report(functions, {0x28: "game"}, imports={STUB_A, STUB_B})
    assert "functions: 1 / 2 decompiled (50.000 %)" in lines
    assert "bytes: 132 / 228 (57.895 %)" in lines
    assert "imports: 2 Sony import stubs (.sceStub.text), not decompilation targets" in lines


def test_report_without_imports_prints_no_imports_line():
    assert not any(line.startswith("imports:") for line in report({0x28: 132}, {0x28: "game"}))


def test_report_flags_a_registration_over_an_import_stub_and_does_not_count_it():
    lines = report({0x28: 132, STUB_A: 8}, {0x28: "game", STUB_A: "game"}, imports={STUB_A})
    assert "functions: 1 / 1 decompiled (100.000 %)" in lines
    assert "warning: 0x08c7a7f8 is an import stub (.sceStub.text), not a decompilation target" in lines
    assert not any("not a known function entry" in line for line in lines)


def test_import_stub_entries_are_the_functions_inside_scestub_text():
    elf = _elf_with_sections([(".text", 0x28, 0x100), (".sceStub.text", 0x4767F8, 0xA48)])
    functions = {0x28: 132, 0x4767F0: 8, STUB_A: 8, STUB_B: 8, 0x477240: 8}
    assert import_stub_entries(functions, elf) == {STUB_A, STUB_B}


def _tree(tmp_path: Path) -> tuple[Path, Path]:
    tsv = tmp_path / "functions.tsv"
    tsv.write_text(f"28\t132\nac\t96\n{STUB_A:x}\t8\n{STUB_B:x}\t8\n")
    write_src(tmp_path, "src/game/a.cpp", "GT_DECOMP(0x08804028u, gt::f, gt::ReturnKind::Word);\n")
    return tsv, tmp_path / "src"


def test_main_counts_import_stubs_apart_when_the_elf_is_there(tmp_path: Path, capsys):
    tsv, src = _tree(tmp_path)
    elf = tmp_path / "EBOOT.elf"
    elf.write_bytes(_elf_with_sections([(".sceStub.text", 0x4767F8, 0xA48)]))
    assert main(["--functions", str(tsv), "--src", str(src), "--elf", str(elf),
                 "--proven", str(tmp_path / "none.txt"), "--classes", str(tmp_path / "none.tsv")]) == 0
    out = capsys.readouterr().out
    assert "functions: 1 / 2 decompiled" in out
    assert "imports: 2 Sony import stubs" in out


def test_main_without_the_elf_counts_every_function_and_says_so(tmp_path: Path, capsys):
    tsv, src = _tree(tmp_path)
    assert main(["--functions", str(tsv), "--src", str(src), "--elf", str(tmp_path / "missing.elf"),
                 "--proven", str(tmp_path / "none.txt")]) == 0
    captured = capsys.readouterr()
    assert "functions: 1 / 4 decompiled" in captured.out
    assert "import stubs counted as functions" in captured.err


REPO = Path(__file__).resolve().parents[2]


@pytest.mark.skipif(not (REPO / "extracted" / "EBOOT.elf").exists()
                    or not (REPO / "recomp" / "analysis" / "functions.tsv").exists(),
                    reason="needs extracted/EBOOT.elf (tools.extract) and recomp/analysis/functions.tsv")
def test_the_dump_has_306_import_stubs_among_its_functions():
    functions = load_functions(REPO / "recomp" / "analysis" / "functions.tsv")
    stubs = import_stub_entries(functions, (REPO / "extracted" / "EBOOT.elf").read_bytes())
    assert len(stubs) == 306
    assert all(0x4767F8 <= entry < 0x477240 for entry in stubs)


def test_progress_reports_fuzzed_apart(tmp_path: Path):
    path = tmp_path / "fuzzed.txt"
    path.write_text("# header\n08804028\tfuzz:2619656/16\tclang version 23.1.5\t2026-12-14\n"
                    "08B35F60\tfuzz:10/2\tclang version 23.1.5\t2026-12-14\n")
    lines = report({0x28: 132, 0x331F60: 120}, {0x28: "game"}, None, fuzzed=load_proven(path))
    assert "verified by fuzzing: 1 (not proofs)" in lines
    assert not any(line.startswith("verified by proof") for line in lines)


def test_progress_reports_scripted_imports_apart(tmp_path: Path):
    path = tmp_path / "scripted.txt"
    path.write_text("# comment\n08B10EF0\tDelayThread tail\n")
    scripted = progress.load_scripted(path)
    assert scripted == {0x08B10EF0 - progress.LOAD_BASE: "DelayThread tail"}
    done = {0x28: "game", 0x331F60: "game"}
    lines = progress.report({0x28: 132, 0x331F60: 120}, done, None, scripted={0x28: "x", 0x999: "not decompiled"})
    assert "verified through scripted imports: 1 (weaker tier)" in lines
    assert not any("scripted" in line for line in progress.report({0x28: 132}, {0x28: "game"}, None))


def test_progress_says_how_many_are_of_a_class_with_a_name():
    sizes = dict.fromkeys((0x28, 0x100, 0x200, 0x300), 8)
    lines = progress.report(sizes, dict.fromkeys(sizes, "game"), None, classes={0x28: "mWidget", 0x100: "mWidget", 0x200: "hInt", 0x999: "hMap"})
    assert "of a class with a name: 3 / 4 (75.0 %), 2 classes" in lines


def test_progress_says_how_many_have_a_name_and_where_the_names_come_from(tmp_path: Path):
    (tmp_path / "a.cpp").write_text("GT_FUNCTION(0x08804028u, String_copy, Word, (Game &game)) {\n}\nGT_FUNCTION(0x08804100u, func_08804100, Word, (Game &game)) {\n}\n"
                                    "GT_FUNCTION(0x08804200u, start_race, Word, (Game &game)) {\n}\nGT_FUNCTION(0x08804300u, PspLists_draw, Word, (Game &game)) {\n}\n")
    names = progress.names_in(tmp_path)
    assert names == {0x28: "String_copy", 0x200: "start_race", 0x300: "PspLists_draw"}
    sizes = dict.fromkeys((0x28, 0x100, 0x200, 0x300), 8)
    lines = progress.report(sizes, dict.fromkeys(sizes, "game"), None, names=names, kinds={0x28: "library", 0x200: "game"})
    assert "with a name: 3 / 4 (75.0 %): 1 of the game, 1 of a public library, 0 ours, 1 of the tables from before" in lines
    lines = progress.report(sizes, dict.fromkeys(sizes, "game"), None, names={**names, 0x100: "Class_08CB0000_destroy"}, kinds={0x28: "library", 0x200: "game", 0x100: "ours"})
    assert "  1 of them say what they do for a class that has no name yet (Class_ADDRESS)" in lines


def test_progress_counts_replaced_functions_apart(tmp_path: Path):
    path = tmp_path / "replaced.txt"
    path.write_text("# note\n08B7B2E4\tsetjmp: until_jump\n")
    replaced = progress.load_scripted(path)
    vaddr = 0x08B7B2E4 - progress.LOAD_BASE
    assert replaced == {vaddr: "setjmp: until_jump"}
    lines = progress.report({0x28: 132, vaddr: 104}, {0x28: "game"}, None, replaced=replaced)
    assert lines[0].startswith("functions: 1 / 2 decompiled")
    assert "replaced by C++ of our own, not decompiled: 1 functions, 104 bytes" in lines
    # one that somebody decompiled after all counts once, as decompiled
    lines = progress.report({0x28: 132, vaddr: 104}, {0x28: "game", vaddr: "game"}, None, replaced=replaced)
    assert not any(line.startswith("replaced") for line in lines)
