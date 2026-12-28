"""tools.platform_names: the PSP's system functions by name (config/platform.tsv), their headers and the calls to them."""

from __future__ import annotations

from dataclasses import replace

import pytest

from tools.platform_names import HEADER_OF, cxx_name, header, problems, rewrite, signed_results
from tools.platform_table import Import, number_of, read_table, table_text

CLOSE = Import(0x08C7A840, "IoFileMgrForUser", 0x810C4BC3, "sceIoClose", "sha1", "files", "s32", (("s32", "file"),), "close")
SEEK = Import(0x08C7A880, "IoFileMgrForUser", 0x27EB27B8, "sceIoLseek", "sha1", "files", "s64",
              (("s32", "file"), ("s64", "offset"), ("s32", "whence")), "lseek")
RESUME = Import(0x08C7A8A8, "Kernel_Library", number_of("sceKernelCpuResumeIntr"), "sceKernelCpuResumeIntr", "sha1", "threads", "void",
                (("u32", "state"),), "cpu_resume_intr")
FREE = Import(0x08C7A928, "SysMemUserForUser", number_of("sceKernelTotalFreeMemSize"), "sceKernelTotalFreeMemSize", "sha1", "memory", "u32", (),
              "total_free_mem_size")
UNKNOWN = Import(0x08C7B220, "scesupPreAcc", 0x86DEBD66, "", "nobody published it", "modules", "u32", None, "preacc_86debd66")
OPEN = Import(0x08C7A870, "IoFileMgrForUser", number_of("sceIoOpen"), "sceIoOpen", "sha1", "files", "s32",
              (("u32", "path"), ("s32", "flags"), ("s32", "mode")), "open")
TABLE = {i.stub: i for i in (CLOSE, SEEK, RESUME, FREE, UNKNOWN, OPEN)}
PROGRAM = [(i.stub, i.library, i.number) for i in TABLE.values()]


def test_the_number_of_a_function_is_the_start_of_the_hash_of_its_name():
    assert number_of("sceIoClose") == 0x810C4BC3


@pytest.mark.parametrize(("sony", "cxx"), [
    ("sceIoClose", "close"), ("sceKernelCpuSuspendIntr", "cpu_suspend_intr"), ("__sceSasSetPitch", "sas_set_pitch"), ("sceMp3InitResource", "mp3_init_resource"),
    ("sceFontGetCharGlyphImage_Clip", "font_get_char_glyph_image_clip"), ("scePsmfGetEPWithTimestamp", "psmf_get_ep_with_timestamp"),
    ("sceKernelCreateLwMutex", "create_lw_mutex"), ("sceUmdUnRegisterUMDCallBack", "umd_un_register_umd_call_back")])
def test_the_name_in_the_code_follows_from_sonys(sony: str, cxx: str):
    assert cxx_name(sony) == cxx


def test_the_table_is_read_as_it_is_written():
    assert read_table(table_text(TABLE)) == TABLE


def test_the_registers_of_the_arguments():
    assert OPEN.registers() == [0, 1, 2] and FREE.registers() == [] and UNKNOWN.registers() == []
    assert SEEK.registers() == [0, 2, 3, 4]  # a1 stays empty
    assert replace(OPEN, arguments=tuple(("u32", f"a{n}") for n in range(9))).registers() == list(range(8))  # the ninth is on the stack


def test_a_table_that_is_right_has_no_problems():
    assert problems(TABLE, PROGRAM) == []


@pytest.mark.parametrize(("wrong", "said"), [
    (replace(CLOSE, name="sceIoOpen"), "sceIoOpen does not give the number 810C4BC3"),
    (replace(CLOSE, number=1), "the program imports 810C4BC3 from IoFileMgrForUser"),
    (replace(CLOSE, cxx="open"), "two functions are called open"),
    (replace(CLOSE, area="kitchen"), "no area kitchen"),
    (replace(CLOSE, result="int"), "no type int")])
def test_what_is_wrong_in_a_line_is_said(wrong: Import, said: str):
    assert any(said in p for p in problems({**TABLE, wrong.stub: wrong}, PROGRAM)), problems({**TABLE, wrong.stub: wrong}, PROGRAM)


def test_the_table_has_the_programs_functions_and_no_more():
    assert problems({**TABLE}, PROGRAM[1:]) == ["08C7A840 sceIoClose: the program does not import it"]
    assert problems({s: i for s, i in TABLE.items() if s != CLOSE.stub}, PROGRAM) == ["08C7A840: imported by the program and not in the table"]


def test_a_header():
    text = header("files", TABLE)
    assert "// sceIoClose\ninline s32 close(Game &game, s32 file) { return signed_of(call_address(game, stub::close, {static_cast<u32>(file)}).v0); }\n" in text
    assert "inline constexpr u32 close = 0x08C7A840u;" in text
    assert "resume" not in text


def test_a_header_has_no_long_lines():
    long = replace(OPEN, arguments=tuple(("s32", f"argument_{n}") for n in range(6)))
    text = header("files", {OPEN.stub: long})
    assert max(map(len, text.splitlines())) <= 160
    assert "\n    return signed_of(call_address(game, stub::open, {static_cast<u32>(argument_0)," in text


def test_what_the_host_answers_by_name_can_be_called_straight():
    text = header("files", TABLE, {"close", "lseek"})
    assert '#include "gt/game/typed.hpp"\n#include "platform/answers.hpp"\n' in text
    assert ("inline s32 close(Game &game, s32 file) {\n"
            "    if (system_calls_direct) [[likely]] return system_call(game, stub::close, &host::close, file);\n"
            "    return signed_of(call_address(game, stub::close, {static_cast<u32>(file)}).v0);\n}\n") in text
    assert "return system_call(game, stub::lseek, &host::lseek, file, offset, whence);\n    const GuestResult result" in text
    assert "&host::open" not in text
    assert "    if (system_calls_direct) [[likely]] return system_call(game, stub::cpu_resume_intr, &host::cpu_resume_intr, state);\n    call_address(" in header(
        "threads", TABLE, {"cpu_resume_intr"})
    assert "answers.hpp" not in header("files", TABLE, {"cpu_resume_intr"})


def test_a_number_of_64_bits_starts_in_an_even_register():
    assert ("inline s64 lseek(Game &game, s32 file, s64 offset, s32 whence) {\n"
            "    const GuestResult result = call_address(game, stub::lseek, {static_cast<u32>(file), 0u, static_cast<u32>(offset), "
            "static_cast<u32>(offset >> 32),\n        static_cast<u32>(whence)});\n"
            "    return static_cast<s64>(pair(result.v0, result.v1));\n}\n") in header("files", TABLE)


def test_results_and_arguments_of_the_other_kinds():
    assert "inline void cpu_resume_intr(Game &game, u32 state) { call_address(game, stub::cpu_resume_intr, {state}); }\n" in header("threads", TABLE)
    assert "inline u32 total_free_mem_size(Game &game) { return call_address(game, stub::total_free_mem_size, {}).v0; }\n" in header("memory", TABLE)
    text = header("modules", TABLE)
    assert "// scesupPreAcc 86DEBD66: nobody published it\n" in text
    assert "inline u32 preacc_86debd66(Game &game, std::initializer_list<u32> arguments) { return call_address(game, stub::preacc_86debd66, arguments).v0; }\n" in text


def test_a_ninth_argument_is_refused():
    with pytest.raises(ValueError, match="stack"):
        header("files", {0: replace(OPEN, arguments=tuple(("u32", f"a{n}") for n in range(9)))})


HEAD = '#include "gt/game/typed.hpp"\n\nnamespace gt::game {\n'


def changed(line: str) -> str:
    text, left = rewrite(HEAD + line + "\n}\n", TABLE)
    assert left == [], left
    return text


def one(line: str) -> str:
    return changed(line).split("namespace gt::game {\n")[1].removesuffix("\n}\n")


def test_a_call_and_its_header():
    assert changed("    call_address(game, 0x08C7A840u, {handle});") == (
        '#include "gt/game/typed.hpp"\n#include "gt/platform/files.hpp"\n\nnamespace gt::game {\n    platform::close(game, handle);\n}\n')
    assert HEADER_OF("files") == "gt/platform/files.hpp"


@pytest.mark.parametrize(("before", "after"), [
    ("const u32 id = call_address(game, 0x08C7A870u, {path, 1u, 0x1FFu}).v0;", "const u32 id = platform::open(game, path, 1, 0x1FF);"),
    ("self->f4 = call_address(game, 0x08C7A870u, {path, flags, 0u}).v0;", "self->f4 = platform::open(game, path, flags, 0);"),
    ("return call_address(game, 0x08C7A840u, {file}).v0;", "return platform::close(game, file);"),
    ("if (signed_of(call_address(game, 0x08C7A840u, {file}).v0) < 0) {", "if (platform::close(game, file) < 0) {"),
    ("const s32 id = static_cast<s32>(call_address(game, 0x08C7A840u, {file}).v0);", "const s32 id = platform::close(game, file);"),
    ("if (call_address(game, 0x08C7A840u, {file}).v0 != 0u) return;", "if (platform::close(game, file) != 0) return;"),
    ("put(game, self, call_address(game, 0x08C7A840u, {file}).v0);", "put(game, self, static_cast<u32>(platform::close(game, file)));"),
    ("const auto got = call_address(game, 0x08C7A840u, {file}).v0;", "const auto got = static_cast<u32>(platform::close(game, file));"),
    ("(void)call_address(game, 0x08C7A840u, {file});", "platform::close(game, file);"),
    ("const u32 free = call_address(game, 0x08C7A928u, {}).v0 & 7u;", "const u32 free = platform::total_free_mem_size(game) & 7u;"),
    ("}  // a note\n    call_address(game, 0x08C7A840u, {file});", "}  // a note\n    platform::close(game, file);"),
    ("for (;;) (void)call_address(game, 0x08C7A840u, {file});", "for (;;) platform::close(game, file);"),
    ("if (f(g) < 0) call_address(game, 0x08C7A840u, {file});", "if (f(g) < 0) platform::close(game, file);"),
    ("call_address(game, 0x08C7A840u, {static_cast<u32>(file)});", "platform::close(game, file);"),
    ("call_address(game, 0x08C7A870u, {address_of(self->f0), 0xFFFFFFFFu, 0u});", "platform::open(game, address_of(self->f0), -1, 0);"),
    ("call_address(game, 0x08C7B220u, {selected, 1u});", "platform::preacc_86debd66(game, {selected, 1u});"),
    ("call_address(game, 0x08C7A8A8u, {\n        state});", "platform::cpu_resume_intr(game, state);"),
    ("f(g, 0x08C7A8A9u);", "f(g, 0x08C7A8A9u);")])
def test_how_a_call_is_written(before: str, after: str):
    assert one("    " + before) == "    " + after


def test_arguments_that_nobody_reads_go():
    assert one("    call_address(game, 0x08C7A840u, {file, 0u, word(game, self), later_argument(game, 3u)});") == "    platform::close(game, file);"


def test_a_distance_of_64_bits():
    assert one("    call_address(game, 0x08C7A880u, {file, 0u, at, 0u, 2u});") == "    platform::lseek(game, file, at, 2);"
    assert one("    call_address(game, 0x08C7A880u, {file, 0u, static_cast<u32>(at), static_cast<u32>(at >> 32), 0u});") == (
        "    platform::lseek(game, file, at, 0);")
    assert one("    call_address(game, 0x08C7A880u, {file, 0u, low, high, 0u});") == "    platform::lseek(game, file, pair(low, high), 0);"


@pytest.mark.parametrize(("line", "why"), [
    ("call_address(game, 0x08C7A840u, {file, func_08900000(game)});", "an argument that nobody reads has a call"),
    ("call_address(game, 0x08C7A870u, {path});", "1 arguments of 3"),
    ("const u32 high = call_address(game, 0x08C7A840u, {file}).v1;", "reads .v1"),
    ("const GuestResult both = call_address(game, 0x08C7A840u, {file});", "the whole result is used"),
    ("g(call_address(game, 0x08C7A840u, {file}));", "the whole result is used"),
    ("const u32 none = call_address(game, 0x08C7A8A8u, {s}).v0;", "the result of a function without one"),
    ("constexpr u32 kClose = 0x08C7A840u;", "a number that is not a call")])
def test_what_is_left_and_why(line: str, why: str):
    source = HEAD + "    " + line + "\n}\n"
    text, left = rewrite(source, TABLE)
    assert text == source
    assert len(left) == 1 and why in left[0] and left[0].startswith("4: "), left


def test_comments_say_the_name():
    assert one("    f(g);  // 0x08C7A840(file), then 0x08C7A8A8") == "    f(g);  // platform::close(file), then platform::cpu_resume_intr"
    assert "gt/platform" not in changed("    f(g);  // 0x08C7A840(file)")


def test_nothing_to_do_twice():
    text = changed("    call_address(game, 0x08C7A840u, {handle});  // 0x08C7A840")
    assert rewrite(text, TABLE) == (text, [])


def signed(body: str) -> str:
    return signed_results("void f() {\n" + body + "\n}\n", TABLE).removeprefix("void f() {\n").removesuffix("\n}\n")


@pytest.mark.parametrize(("before", "after"), [
    ("const u32 id = platform::open(game, p, 1, 0); if (static_cast<s32>(id) < 0) return;", "const s32 id = platform::open(game, p, 1, 0); if (id < 0) return;"),
    ("u32 id = platform::open(game, p, 1, 0); if (signed_of(id) < 0 || id == 0u) return id;", "s32 id = platform::open(game, p, 1, 0); if (id < 0 || id == 0) return id;"),
    ("const u32 id = platform::open(game, p, 1, 0); if (signed_of(id) < 0) f(game, id, 2u); self->f0 = id;",
     "const s32 id = platform::open(game, p, 1, 0); if (id < 0) f(game, id, 2u); self->f0 = id;"),
    ("const u32 id = platform::open(game, p, 1, 0); if ((signed_of(id) < 0) || id != 0x80410709u) return;",
     "const s32 id = platform::open(game, p, 1, 0); if ((id < 0) || id != 0x80410709u) return;")])
def test_a_result_that_is_read_as_signed_is_signed(before: str, after: str):
    assert signed(before) == after


@pytest.mark.parametrize("body", [
    "const u32 id = platform::open(game, p, 1, 0); if (signed_of(id) < 0 || id < size) return;",  # an order without sign
    "const u32 id = platform::open(game, p, 1, 0); if (signed_of(id) >= 0) x = id >> 2;",
    "const u32 id = platform::open(game, p, 1, 0); if (signed_of(id) >= 0) x = static_cast<float>(id);",
    "const u32 id = platform::open(game, p, 1, 0); if (signed_of(id) >= 0) call_address(game, 0x08900000u, {id});",  # a list of words takes no other type
    "const u32 id = platform::open(game, p, 1, 0); if (signed_of(id) >= 0) x = [&] { return id; };",
    "u32 id = platform::open(game, p, 1, 0); if (signed_of(id) >= 0) id = 7u;",  # another value
    "const u32 id = platform::open(game, p, 1, 0); return id;",  # nobody reads it as signed
    "const u32 id = platform::total_free_mem_size(game); if (signed_of(id) < 0) return;"])
def test_a_result_that_is_used_as_a_word_stays(body: str):
    assert signed(body) == body


def test_the_name_of_another_block_is_another_variable():
    body = "{ const u32 id = platform::open(game, p, 1, 0); if (signed_of(id) < 0) return; } const u32 id = g(); if (signed_of(id) < 0) return;"
    assert signed(body) == "{ const s32 id = platform::open(game, p, 1, 0); if (id < 0) return; } const u32 id = g(); if (signed_of(id) < 0) return;"


@pytest.mark.parametrize(("before", "after"), [
    ("if (signed_of(platform::open(game, p, 1, 0)) < 0) return;", "if (platform::open(game, p, 1, 0) < 0) return;"),
    ("const s32 id = static_cast<s32>(platform::open(game, f(p), 1, 0));", "const s32 id = platform::open(game, f(p), 1, 0);"),
    ("if (platform::open(game, p, 1, 0) != 0u) return;", "if (platform::open(game, p, 1, 0) != 0) return;"),
    ("if (platform::open(game, p, 1, 0) != 0x80010009u) return;", "if (platform::open(game, p, 1, 0) != 0x80010009u) return;"),
    ("if (signed_of(platform::total_free_mem_size(game)) < 0) return;", "if (signed_of(platform::total_free_mem_size(game)) < 0) return;"),
    ("if (platform::total_free_mem_size(game) != 0u) return;", "if (platform::total_free_mem_size(game) != 0u) return;")])
def test_a_result_with_a_sign_needs_no_cast(before: str, after: str):
    assert signed(before) == after
