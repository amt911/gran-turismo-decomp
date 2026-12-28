from pathlib import Path

import pytest

from tools.host_answers import LCS_HOST, answered, compiled_sources, main, missing

REPO = Path(__file__).resolve().parents[2]
ELF = REPO / "extracted/EBOOT.elf"

CMAKE = """\
add_library(gt_host_objs OBJECT
    host/main.cpp
    host/gt_kernel.cpp
    "${GT_LCS_HOST_DIR}/lcs_sas.cpp"
)
add_library(other OBJECT host/unused.cpp)
"""
KERNEL = """\
    runtime.register_hle("IoFileMgrForUser", 0x109F50BCu,
        [](Runtime &, Context &ctx) { set_success(ctx); });
    // runtime.register_hle("IoFileMgrForUser", 0x06A70004u, succeed);
    runtime.register_hle("sceNet", 0x39AF39A6u, succeed);           // sceNetInit
"""
MIXER = '    runtime.register_hle("sceSasCore", 0x42778A9Fu, start);\n'
TABLE = '    {"sceMp3", 0x07EC321Au, "sceMp3ReserveMp3Handle", 0x80671201u, "sceMp3.cpp:254"},\n'
PROGRAM = [(0x08C7A810, "IoFileMgrForUser", 0x06A70004), (0x08C7A830, "IoFileMgrForUser", 0x109F50BC),
           (0x08C7A838, "IoFileMgrForUser", 0x779103A0), (0x08C7ACC0, "sceMp3", 0x07EC321A), (0x08C7B048, "sceSasCore", 0x42778A9F)]
NAMES = {0x08C7A810: "sceIoMkdir", 0x08C7A838: "sceIoRename"}


def test_the_sources_are_the_ones_that_the_program_is_built_from():
    assert compiled_sources(CMAKE, Path("lcs/host")) == [Path("host/main.cpp"), Path("host/gt_kernel.cpp"), Path("lcs/host/lcs_sas.cpp")]


def test_a_list_with_a_name_is_looked_up():
    cmake = "set(OURS\n    host/a.cpp\n    host/b.cpp\n)\nadd_library(gt_host_objs OBJECT\n    ${OURS}\n    host/c.cpp\n)\n"
    assert compiled_sources(cmake, Path("lcs")) == [Path("host/a.cpp"), Path("host/b.cpp"), Path("host/c.cpp")]
    with pytest.raises(ValueError, match="THEIRS"):
        compiled_sources(cmake.replace("${OURS}", "${THEIRS}"), Path("lcs"))


def test_a_build_without_the_list_of_sources_is_refused():
    with pytest.raises(ValueError, match="gt_host_objs"):
        compiled_sources("add_executable(gt_native main.cpp)", Path("lcs/host"))


def test_an_import_without_an_answer_is_said():
    have = answered(KERNEL) | answered(MIXER) | answered(TABLE)
    assert missing(PROGRAM, have, NAMES) == ["08C7A810 sceIoMkdir: the host does not answer it",
                                             "08C7A838 sceIoRename: the host does not answer it"]


def test_an_answer_is_a_call_or_a_line_of_the_table_and_not_a_comment():
    assert answered(KERNEL) == {("IoFileMgrForUser", 0x109F50BC), ("sceNet", 0x39AF39A6)}
    assert answered(TABLE) == {("sceMp3", 0x07EC321A)}


def test_the_call_that_goes_through_the_table_needs_the_table():
    call = "        runtime.register_hle(answer.library, answer.number, say);\n"
    assert answered(TABLE + call) == {("sceMp3", 0x07EC321A)}
    with pytest.raises(ValueError, match="register_hle"):
        answered(call)


def test_an_answer_whose_library_cannot_be_read_is_refused():
    with pytest.raises(ValueError, match="register_hle"):
        answered("    runtime.register_hle(library, number, function);\n")


def test_an_import_without_a_published_name_is_said_by_its_library_and_number():
    assert missing([(0x08C7B200, "scesupPreAcc", 0x049D3ECE)], set(), {}) == [
        "08C7B200 scesupPreAcc 049D3ECE: the host does not answer it"]


@pytest.mark.skipif(not ELF.exists() or not (REPO / LCS_HOST).exists(), reason="needs extracted/EBOOT.elf (tools.extract) and lcs-recomp (tools/setup.sh)")
def test_the_host_answers_everything_that_the_game_asks_for(monkeypatch, capsys):
    monkeypatch.chdir(REPO)
    assert main([]) == 0, capsys.readouterr().out
    assert "329 imports, 0 without an answer" in capsys.readouterr().out


@pytest.mark.skipif(not ELF.exists() or not (REPO / LCS_HOST).exists(), reason="needs extracted/EBOOT.elf (tools.extract) and lcs-recomp (tools/setup.sh)")
def test_an_answer_taken_away_is_noticed(monkeypatch, capsys, tmp_path):
    monkeypatch.chdir(REPO)
    cmake = tmp_path / "CMakeLists.txt"
    cmake.write_text((REPO / "CMakeLists.txt").read_text().replace("    host/", f"    {REPO}/host/").replace(f"    {REPO}/host/absent_answers.cpp\n", "", 1))
    assert main(["--cmake", str(cmake), "--lcs-host", str(REPO / LCS_HOST)]) == 1
    assert "sceUsbStart: the host does not answer it" in capsys.readouterr().out
