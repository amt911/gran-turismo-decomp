"""tools.host_names: the host's answers as C++ functions, and the code that takes their arguments from the registers."""

from __future__ import annotations

from dataclasses import replace
from pathlib import Path

import pytest

from tools.host_names import adapter, answers_header, by_name, by_number, declaration, main
from tools.platform_table import Import, number_of
from tools.tests.test_platform_names import CLOSE, FREE, OPEN, RESUME, SEEK, TABLE, UNKNOWN

REPO = Path(__file__).resolve().parents[2]
READ = Import(0x08C7A830, "IoFileMgrForUser", number_of("sceIoRead"), "sceIoRead", "sha1", "files", "s32",
              (("s32", "file"), ("u32", "data"), ("s32", "bytes")), "read")
DEVCTL = Import(0x08C7A820, "IoFileMgrForUser", number_of("sceIoDevctl"), "sceIoDevctl", "sha1", "files", "s32",
                (("u32", "device"), ("u32", "command"), ("u32", "in"), ("s32", "in_bytes"), ("u32", "out"), ("s32", "out_bytes")), "devctl")


def test_the_adapter_takes_the_arguments_from_their_registers():
    assert adapter(CLOSE) == (
        '    runtime.register_hle("IoFileMgrForUser", 0x810C4BC3u,  // sceIoClose\n'
        "        [](Runtime &, Registers &registers) { give(registers, host::close(number(registers, 4))); });\n")
    assert "host::lseek(number(registers, 4), wide(registers, 6), number(registers, 8))" in adapter(SEEK)
    assert ("host::devctl(word(registers, 4), word(registers, 5), word(registers, 6), number(registers, 7), word(registers, 8), number(registers, 9))"
            in " ".join(adapter(DEVCTL).split()).replace("( ", "("))


def test_an_answer_without_a_result_leaves_the_register_as_it_is():
    assert "{ host::cpu_resume_intr(word(registers, 4)); }" in adapter(RESUME)
    assert "[](Runtime &, Registers &) { host::cpu_resume_intr(); }" in adapter(replace(RESUME, arguments=()))


def test_a_number_of_64_bits_without_a_sign():
    assert "wide_bits(registers, 4)" in adapter(replace(FREE, arguments=(("u64", "ticks"),)))


def test_the_functions_that_a_person_reads():
    assert declaration(CLOSE) == "s32 close(s32 file);  // sceIoClose"
    assert declaration(SEEK) == "s64 lseek(s32 file, s64 offset, s32 whence);  // sceIoLseek"
    assert declaration(FREE) == "u32 total_free_mem_size();  // sceKernelTotalFreeMemSize"


def test_only_the_areas_that_moved_are_written():
    text = answers_header(TABLE, ["files"])
    assert "// Files, directories and the disc.\ns32 close(s32 file);" in text
    assert "resume" not in text
    assert "0x810C4BC3u" in by_number(TABLE, ["files"], {}) and "cpu_resume_intr" not in by_number(TABLE, ["files"], {})


def test_an_adapter_written_by_hand_is_not_written_here_and_says_where_it_is():
    text = by_number({**TABLE, READ.stub: READ}, ["files"], {"read": "it can give the turn to another thread: gt_kernel.cpp"})
    assert "    // sceIoRead: it can give the turn to another thread: gt_kernel.cpp\n" in text
    assert "host::read(" not in text


def test_what_is_not_a_function_here_is_not_declared_and_says_where_it_is():
    elsewhere = {"close": "it waits (gt_kernel.cpp)"}
    assert " close(" not in answers_header(TABLE, ["files"], elsewhere) and " lseek(" in answers_header(TABLE, ["files"], elsewhere)
    text = by_number(TABLE, ["files"], {}, elsewhere)
    assert "    // sceIoClose: it waits (gt_kernel.cpp)\n" in text and "host::close(" not in text


@pytest.mark.parametrize("where", [({"reed": "a mistake"}, {}), ({}, {"reed": "a mistake"})])
def test_a_reason_for_a_function_that_is_not_there_is_refused(where):
    with pytest.raises(ValueError, match="reed"):
        by_number(TABLE, ["files"], *where)


def test_a_function_whose_arguments_nobody_published_is_refused():
    with pytest.raises(ValueError, match="86DEBD66"):
        adapter(UNKNOWN)


def test_no_long_lines():
    long = replace(OPEN, arguments=tuple(("s32", f"argument_number_{n}") for n in range(8)))
    for text in (adapter(long), declaration(long), adapter(DEVCTL)):
        assert max(map(len, text.splitlines())) <= 160


def test_the_files_are_the_ones_that_the_table_gives(monkeypatch):
    monkeypatch.chdir(REPO)
    assert main(["--check"]) == 0


def test_what_the_game_may_call_straight(monkeypatch):
    monkeypatch.chdir(REPO)
    names = by_name({**TABLE, READ.stub: READ})
    assert {"close", "lseek", "cpu_resume_intr"} <= names
    assert "read" not in names, "it gives the turn to another thread after its answer"
    assert UNKNOWN.cxx not in names
