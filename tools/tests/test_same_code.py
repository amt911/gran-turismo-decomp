import shutil
import subprocess
from pathlib import Path

import pytest

from tools import same_code
from tools.same_code import compare, main, overlay, parse, registered

pytestmark = pytest.mark.skipif(shutil.which("clang++") is None, reason="needs clang++")


def assembly(tmp_path, source, name="a"):
    path = tmp_path / f"{name}.cpp"
    path.write_text("extern void out(int); extern int in();\n" + source)
    subprocess.run(["clang++", "-std=c++20", "-O2", "-S", "-g0", str(path), "-o", str(path) + ".s"], check=True)
    return Path(str(path) + ".s").read_text()


def verdict(tmp_path, old, new, names=("f",)):
    return compare(parse(assembly(tmp_path, old, "old")), parse(assembly(tmp_path, new, "new")), names)


BODY = "void f(int *p, int n) { for (int i = 0; i < n; ++i) { p[i] = p[i] * 3 + %s; if (p[i] > 7) out(p[i]); } }"


def test_a_renamed_variable_is_the_same_code(tmp_path):
    assert verdict(tmp_path, BODY % "1", (BODY % "1").replace("p[", "q[").replace("*p", "*q")) == {"f": "same"}


def test_another_constant_is_different(tmp_path):
    assert verdict(tmp_path, BODY % "1", BODY % "2") == {"f": "different"}


def test_another_float_constant_is_different_although_it_lives_outside_the_function(tmp_path):
    assert verdict(tmp_path, "float f(float x) { return x * 1.3f; }", "float f(float x) { return x * 1.7f; }") == {"f": "different"}


def test_another_text_is_different(tmp_path):
    old = "extern void say(const char *); void f() { say(\"%s\"); }"
    assert verdict(tmp_path, old % "one", old % "two") == {"f": "different"}
    assert verdict(tmp_path, old % "one", old % "one") == {"f": "same"}


def test_another_order_of_the_cases_of_a_table_is_different(tmp_path):
    old = "void f(int n) { switch (n) { case 0: out(5); break; case 1: out(9); out(1); break; case 2: in(); break; case 3: out(7); out(2); break; case 4: in(); in(); break; } }"
    new = old.replace("case 0:", "case X:").replace("case 1:", "case 0:").replace("case X:", "case 1:")
    assert verdict(tmp_path, old, old) == {"f": "same"}
    assert verdict(tmp_path, old, new) == {"f": "different"}


def test_swapped_stores_are_different(tmp_path):
    assert verdict(tmp_path, "void f(volatile int *p) { p[0] = 1; p[1] = 2; }", "void f(volatile int *p) { p[1] = 2; p[0] = 1; }") == {"f": "different"}


def test_a_swapped_branch_is_different_although_the_blocks_are_the_same():
    old = "f:\n\ttestl\t%edi, %edi\n\tje\t.LBB0_1\n\tjg\t.LBB0_2\n\tretq\n.LBB0_1:\n\tjmp\ta\n.LBB0_2:\n\tjmp\tb\n"
    new = old.replace("je\t.LBB0_1", "je\t.LBB0_X").replace("jg\t.LBB0_2", "jg\t.LBB0_1").replace("LBB0_X", "LBB0_2")
    assert compare(parse(old), parse(new), ["f"]) == {"f": "different"}


def test_the_same_blocks_in_another_place_are_reported_as_moved():
    old = "f:\n\ttestl\t%edi, %edi\n\tje\t.LBB0_1\n\tjg\t.LBB0_2\n\tretq\n.LBB0_1:\n\tjmp\ta\n.LBB0_2:\n\tjmp\tb\n"
    new = "f:\n\ttestl\t%edi, %edi\n\tje\t.LBB0_4\n\tjg\t.LBB0_3\n\tretq\n.LBB0_3:\n\tjmp\tb\n.LBB0_4:\n\tjmp\ta\n"
    assert compare(parse(old), parse(new), ["f"]) == {"f": "moved"}


def test_the_type_of_a_parameter_is_not_part_of_the_code(tmp_path):
    old = "void g(unsigned p) { out(p); } void f(unsigned p) { g(p); g(p + 1); }"
    new = "namespace gt { template <class T> struct Ptr { unsigned a; }; } using P = gt::Ptr<gt::Ptr<int>>; void g(P p) { out(p.a); } void f(P p) { g(p); g({p.a + 1}); }"
    assert verdict(tmp_path, old.replace("void g", "[[gnu::noinline]] void g"), new.replace("void g", "[[gnu::noinline]] void g"), ["f", "g"]) == {"f": "same", "g": "same"}


PIECES = """namespace gt { template <class T> struct Ptr { unsigned a; }; } struct A; struct B;
void f(gt::Ptr<%s> p, int n) {
    static constexpr int kTable[5] = {3, 1, 4, 1, %s};
    const auto shown = [&](int x) __attribute__((noinline)) { out(x + kTable[n] + int(p.a)); };
    shown(1); shown(in());
}"""


def test_the_type_of_a_parameter_is_not_part_of_the_pieces_inside_the_function_either(tmp_path):
    """A lambda and a table of the function have its parameters in their symbols."""
    assert verdict(tmp_path, PIECES % ("A", 5), PIECES % ("B", 5)) == {"f": "same"}
    assert verdict(tmp_path, PIECES % ("A", 5), PIECES % ("B", 6)) == {"f": "different"}


def test_the_name_of_a_function_is_not_part_of_the_pieces_inside_it(tmp_path):
    def code(name: str, last: int) -> dict:
        text = (PIECES % ("A", last)).replace("void f(", f"void {name}_body(")
        return parse(assembly(tmp_path, text, name), {"mBox_enlist": 0x0899AAD0} if name == "mBox_enlist" else {})
    old = code("func_0899AAD0", 5)
    assert compare(old, code("mBox_enlist", 5), ["func_0899AAD0"]) == {"func_0899AAD0": "same"}
    assert compare(old, code("mBox_enlist", 6), ["func_0899AAD0"]) == {"func_0899AAD0": "different"}


def test_the_name_of_a_function_is_not_part_of_its_own_types_nor_of_its_forms_with_more_arguments(tmp_path):
    def code(say: str, box: str, last: int, kind: str = "int") -> dict:
        text = ("template <class... A> void %s(int, A...);\nnamespace { template <class F> [[gnu::noinline]] void each(int n, F f) { out(n); f(n); } }\n"
                "void %s_body(int n) { struct Field { int a; }; auto put = [] [[gnu::noinline]] (Field f, int b) { out(f.a + b); out(%d); };"
                "each(n, [&](int m) { put(Field{m}, n); put(Field{n}, m); }); %s(n, %s(3)); }" % (say, box, last, say, kind))
        return parse(assembly(tmp_path, text, box), {"say": 0x08AD8464, "mBox_open": 0x0892F0A8} if say == "say" else {})
    old = code("func_08AD8464", "func_0892F0A8", 5)
    assert compare(old, code("say", "mBox_open", 5), ["func_0892F0A8"]) == {"func_0892F0A8": "same"}
    assert compare(old, code("say", "mBox_open", 6), ["func_0892F0A8"]) == {"func_0892F0A8": "different"}
    assert compare(old, code("say", "mBox_open", 5, "unsigned"), ["func_0892F0A8"]) == {"func_0892F0A8": "different"}
    assert compare(old, code("func_08AD8465", "func_0892F0A8", 5), ["func_0892F0A8"]) == {"func_0892F0A8": "different"}


def test_a_name_may_end_as_the_parts_that_the_macro_makes(tmp_path):
    text = "extern void %s(int); void f() { %s(1); }"
    old = parse(assembly(tmp_path, text % (("func_08AF8BB4",) * 2), "old"))
    new = parse(assembly(tmp_path, text % (("draw_entry",) * 2), "new"), {"draw_entry": 0x08AF8BB4})
    assert compare(old, new, ["f"]) == {"f": "same"}


def test_a_call_to_another_overload_is_different(tmp_path):
    old = "extern void say(int); extern void say(unsigned); void f() { say(%s); }"
    assert verdict(tmp_path, old % "1", old % "1u") == {"f": "different"}


def test_a_function_that_uses_a_changed_helper_is_different(tmp_path):
    old = "namespace { [[gnu::noinline]] void help(int n) { out(n + %s); out(n); } } void f() { help(in()); } void g() { out(1); }"
    assert verdict(tmp_path, old % "1", old % "2", ["f", "g"]) == {"f": "different", "g": "same"}


def test_a_function_whose_name_ends_like_another_is_not_that_other(tmp_path):
    old = "namespace gt { void engine_tick_body(int n) { out(n); } void tick_body(int n) { out(n + %s); } }"
    assert verdict(tmp_path, old % "1", old % "2", ["tick"]) == {"tick": "different"}


def test_a_changed_helper_that_is_called_through_a_table_is_different(tmp_path):
    old = "namespace { void one(int n) { out(n + %s); } void two(int n) { out(n); in(); } void (*table[])(int) = {one, two}; } void swap() { table[0] = two; } void f(int i) { table[i](i); } void g() { out(1); }"
    assert verdict(tmp_path, old % "1", old % "2", ["f", "g"]) == {"f": "different", "g": "same"}


def test_a_function_that_is_only_in_one_side_is_missing(tmp_path):
    assert verdict(tmp_path, "void f() { out(1); } void g() { out(2); }", "void f() { out(1); }", ["f", "g"]) == {"f": "same", "g": "missing"}


def test_the_registered_functions_of_a_source():
    text = "GT_FUNCTION(0x088ED560u, func_088ED560, Void, (Game &game, u32 self)) {\n}\nGT_FUNCTION(0x08B36018u, gt_libc_memset, Integer,\n (Game &game)) {\n}\n"
    assert registered(text) == {"func_088ED560": 0x088ED560, "gt_libc_memset": 0x08B36018}


RUNTIME = "class Runtime {\n    [[nodiscard]] GuestMemory &memory() noexcept { return memory_; }\n};\n"


def test_the_overlay_reaches_the_memory_through_one_pointer(tmp_path):
    (tmp_path / "fw/psprecomp").mkdir(parents=True)
    (tmp_path / "fw/psprecomp/runtime.hpp").write_text("#pragma once\n" + RUNTIME)
    overlay(tmp_path / "fw", tmp_path / "out")
    text = (tmp_path / "out/psprecomp/runtime.hpp").read_text()
    assert "return *::gt::detail::memory;" in text and '#include "gt/game_memory.hpp"' in text


def test_an_overlay_that_finds_no_accessor_is_an_error(tmp_path):
    (tmp_path / "fw/psprecomp").mkdir(parents=True)
    (tmp_path / "fw/psprecomp/runtime.hpp").write_text("class Runtime {};\n")
    with pytest.raises(ValueError, match="memory"):
        overlay(tmp_path / "fw", tmp_path / "out")


@pytest.fixture
def repo(tmp_path, monkeypatch):
    root = tmp_path / "repo"
    (root / "src").mkdir(parents=True)
    (root / "include/gt").mkdir(parents=True)
    (root / "host").mkdir()
    (root / "fw/psprecomp").mkdir(parents=True)
    (root / "fw/psprecomp/runtime.hpp").write_text("#pragma once\nstruct GuestMemory { int cells[9]; };\n" + '#include "gt/game_memory.hpp"\nstruct Runtime {\n' + RUNTIME.splitlines()[1] + "\n GuestMemory memory_; };\n")
    (root / "include/gt/game_memory.hpp").write_text("#pragma once\nstruct GuestMemory;\nnamespace gt::detail { inline GuestMemory *memory = nullptr; }\n")
    (root / "host/f.hpp").write_text("#define GT_FUNCTION(address, name, kind, parameters) void name parameters\n")
    (root / "src/a.cpp").write_text('#include "psprecomp/runtime.hpp"\n#include "f.hpp"\nGT_FUNCTION(0x08000010u, func_08000010, Void, (Runtime &r)) { r.memory().cells[3] = 4; }\n')
    (root / "src/b.cpp").write_text('#include "psprecomp/runtime.hpp"\n#include "f.hpp"\nGT_FUNCTION(0x08000020u, func_08000020, Void, (Runtime &r)) { r.memory().cells[5] = 4; }\n')
    git = lambda *a: subprocess.run(["git", "-C", str(root), "-c", "user.name=t", "-c", "user.email=t@t", *a], check=True, capture_output=True)
    git("init", "-q")
    git("add", ".")
    git("commit", "-qm", "one")
    monkeypatch.setattr(same_code, "ROOT", root)
    monkeypatch.setattr(same_code, "FRAMEWORK", root / "fw")
    monkeypatch.setattr(same_code, "CACHE", tmp_path / "cache")
    return root


def test_a_file_against_a_commit(repo, capsys):
    path = repo / "src/a.cpp"
    path.write_text(path.read_text().replace("{ r.memory()", "{ GuestMemory &m = *gt::detail::memory; m"))
    assert main(["--base", "HEAD"]) == 0  # the files that changed since the commit
    assert capsys.readouterr().out.splitlines() == ["08000010 same src/a.cpp", "1 functions: 1 same, 0 moved, 0 different, 0 missing"]


def test_an_offset_changed_by_one_word_comes_out(repo, capsys):
    path = repo / "src/a.cpp"
    path.write_text(path.read_text().replace("cells[3]", "cells[4]"))
    assert main(["--base", "HEAD", "src/a.cpp", "src/b.cpp"]) == 0
    assert capsys.readouterr().out.splitlines()[:2] == ["08000010 different src/a.cpp", "08000020 same src/b.cpp"]


def test_a_missing_function_and_a_source_that_does_not_compile_fail(repo, capsys):
    path = repo / "src/a.cpp"
    old = path.read_text()
    path.write_text(old.replace("0x08000010u, func_08000010", "0x08000014u, func_08000014"))
    assert main(["--base", "HEAD"]) == 1
    assert "08000010 missing src/a.cpp" in capsys.readouterr().out
    path.write_text(old + "nonsense\n")
    assert main(["--base", "HEAD"]) == 1
    said = capsys.readouterr()
    assert "does not compile" in said.err
    assert said.out.splitlines()[-1].endswith(", 1 sources DO NOT COMPILE")  # whoever reads only the last line has to see it


def test_a_function_that_moved_to_another_source_is_compared(repo, capsys):
    old = repo / "src/a.cpp"
    (repo / "src/new").mkdir()
    (repo / "src/new/c.cpp").write_text(old.read_text())
    old.unlink()
    subprocess.run(["git", "-C", str(repo), "add", "-A"], check=True)
    assert main(["--base", "HEAD"]) == 0
    assert capsys.readouterr().out.splitlines() == ["08000010 same src/new/c.cpp", "1 functions: 1 same, 0 moved, 0 different, 0 missing"]
    (repo / "src/new/c.cpp").write_text((repo / "src/new/c.cpp").read_text().replace("cells[3]", "cells[4]"))
    assert main(["--base", "HEAD"]) == 0
    assert "08000010 different src/new/c.cpp" in capsys.readouterr().out


def test_a_function_that_disappears_with_its_source_is_missing(repo, capsys):
    (repo / "src/a.cpp").unlink()
    assert main(["--base", "HEAD"]) == 1
    assert "08000010 missing src/a.cpp" in capsys.readouterr().out


def test_two_functions_that_come_from_two_sources_call_each_other(repo, capsys):
    """What the compiler sees in the second when both are in one source does not change the first."""
    (repo / "host/direct_call.hpp").write_text("#pragma once\n#define GT_FUNCTION(address, name, kind, parameters) \\\n    static_assert(address != 0u);\\\n"
                                               "    bool name##_direct = false;\\\n    void name##_body parameters\n")
    a, b = repo / "src/a.cpp", repo / "src/b.cpp"
    for path in (a, b):
        path.write_text(path.read_text().replace("f.hpp", "direct_call.hpp"))
    a.write_text(a.read_text().replace("GT_FUNCTION", "extern bool func_08000020_direct;\nvoid func_08000020_body(Runtime &r);\nGT_FUNCTION").replace(
        "{ r.memory()", "{ if (func_08000020_direct) func_08000020_body(r); r.memory()"))
    git = lambda *x: subprocess.run(["git", "-C", str(repo), "-c", "user.name=t", "-c", "user.email=t@t", *x], check=True)
    git("add", ".")
    git("commit", "-qm", "calls")
    b.write_text(b.read_text().replace("cells[5]", "cells[6]") + "\n".join(a.read_text().splitlines()[-3:]) + "\n")
    a.unlink()
    assert main(["--base", "HEAD"]) == 0
    assert capsys.readouterr().out.splitlines()[:2] == ["08000010 same src/b.cpp", "08000020 different src/b.cpp"]
    (repo / "host/direct_call.hpp").write_text("#pragma once\n#define GT_FUNCTION(address, name, kind, parameters) void name parameters\n")
    assert main(["--base", "HEAD"]) == 1
    assert "no GT_FUNCTION that ends in the body" in capsys.readouterr().err


def test_a_function_with_another_name_is_the_same(repo, capsys):
    a, b = repo / "src/a.cpp", repo / "src/b.cpp"
    b.write_text(b.read_text().replace("{ r.memory()", "{ extern void func_08000010(Runtime &r); func_08000010(r); r.memory()"))
    subprocess.run(["git", "-C", str(repo), "-c", "user.name=t", "-c", "user.email=t@t", "commit", "-qam", "calls"], check=True)
    for path in (a, b):
        path.write_text(path.read_text().replace("func_08000010", "Lists_draw"))
    assert main(["--base", "HEAD"]) == 0
    assert capsys.readouterr().out.splitlines()[:2] == ["08000010 same src/a.cpp", "08000020 same src/b.cpp"]


@pytest.mark.parametrize(("called", "said"), [("Lists_draw", "same"), ("func_08000010", "different")])
def test_a_function_that_a_template_gets_is_known_by_its_address_too(repo, capsys, called, said):
    a, b = repo / "src/a.cpp", repo / "src/b.cpp"
    old = b.read_text()
    template = "extern void func_08000010(Runtime &r); extern void other(Runtime &r); extern void out(int n); template <void (*f)(Runtime &)> [[gnu::noinline]] void with(Runtime &r) { f(r); out(1); }\n"
    b.write_text(old.replace("GT_FUNCTION", template + "GT_FUNCTION").replace("{ r.memory()", "{ with<func_08000010>(r); r.memory()"))
    subprocess.run(["git", "-C", str(repo), "-c", "user.name=t", "-c", "user.email=t@t", "commit", "-qam", "calls"], check=True)
    for path in (a, b):
        path.write_text(path.read_text().replace("func_08000010", "Lists_draw"))
    if said == "different":
        b.write_text(b.read_text().replace("with<Lists_draw>", "with<other>"))
    main(["--base", "HEAD"])
    assert f"08000020 {said} src/b.cpp" in capsys.readouterr().out


@pytest.mark.parametrize(("address", "said"), [("0x08D7729C", "same"), ("0x08D772A0", "different")])
def test_a_variable_of_the_game_is_known_by_its_address(repo, capsys, address, said):
    a, page = repo / "src/a.cpp", repo / "include/gt/globals/08D77.hpp"
    page.parent.mkdir()
    page.write_text("#define GT_GLOBAL(type, name, address) namespace gt { extern type name; } using gt::name\nGT_GLOBAL(int, g_08D7729C, 0x08D7729Cu);\n")
    a.write_text(a.read_text().replace("GT_FUNCTION", '#include "gt/globals/08D77.hpp"\nGT_FUNCTION', 1).replace("= 4;", "= 4; seen(&g_08D7729C);").replace("GT_FUNCTION(", "void seen(int *);\nGT_FUNCTION(", 1))
    subprocess.run(["git", "-C", str(repo), "add", "-A"], check=True)
    subprocess.run(["git", "-C", str(repo), "-c", "user.name=t", "-c", "user.email=t@t", "commit", "-qm", "a variable"], check=True)
    page.write_text(page.read_text().replace("GT_GLOBAL(int, g_08D7729C, 0x08D7729Cu)", f"GT_GLOBAL(int, g_leaf, {address}u)"))
    a.write_text(a.read_text().replace("g_08D7729C", "g_leaf"))
    main(["--base", "HEAD", "src/a.cpp"])
    assert f"08000010 {said} src/a.cpp" in capsys.readouterr().out


def test_a_changed_header_is_said(repo, capsys):
    path = repo / "host/f.hpp"
    path.write_text(path.read_text() + "// more\n")
    assert main(["--base", "HEAD"]) == 2
    assert "1 header changed" in capsys.readouterr().err
    assert main(["--base", "HEAD", "src/a.cpp"]) == 0
    assert "header" not in capsys.readouterr().err


def test_nothing_to_compare_is_an_error(repo, capsys):
    assert main(["--base", "HEAD"]) == 2
    assert "nothing" in capsys.readouterr().err


@pytest.fixture
def game(repo):
    """The same with the headers of the game, which every source needs."""
    (repo / "include/gt/game").mkdir()
    (repo / "include/gt/types").mkdir()
    (repo / "include/gt/game/typed.hpp").write_text('#pragma once\n#include "psprecomp/runtime.hpp"\n#include "f.hpp"\n')
    (repo / "include/gt/vector_math.hpp").write_text("#pragma once\n")
    (repo / "include/gt/types/0800.hpp").write_text('#pragma once\n#include "gt/game/typed.hpp"\ntemplate <int At> int &cell(Runtime &r) { return r.memory().cells[At]; }\n')
    (repo / "src/a.cpp").write_text('#include "gt/types/0800.hpp"\nGT_FUNCTION(0x08000010u, func_08000010, Void, (Runtime &r)) { cell<3>(r) = 4; }\n')
    git = lambda *a: subprocess.run(["git", "-C", str(repo), "-c", "user.name=t", "-c", "user.email=t@t", *a], check=True, capture_output=True)
    git("add", ".")
    git("commit", "-qm", "two")
    return repo


def test_the_headers_of_the_game_are_compiled_once_for_each_side(game, tmp_path, capsys):
    assert main(["--base", "HEAD", "src/a.cpp", "src/b.cpp"]) == 0
    assert "2 functions: 2 same" in capsys.readouterr().out
    kept = {p: p.stat().st_mtime_ns for p in (tmp_path / "cache").rglob("*.pch")}
    assert len(kept) == 2
    assert main(["--base", "HEAD", "src/a.cpp"]) == 0
    assert {p: p.stat().st_mtime_ns for p in (tmp_path / "cache").rglob("*.pch")} == kept


def test_a_changed_header_replaces_the_one_that_was_kept(game, tmp_path, capsys):
    assert main(["--base", "HEAD", "src/a.cpp"]) == 0
    path = game / "include/gt/types/0800.hpp"
    path.write_text(path.read_text().replace("cells[At]", "cells[At + 1]"))
    assert main(["--base", "HEAD", "src/a.cpp"]) == 0
    assert "08000010 different src/a.cpp" in capsys.readouterr().out
    assert len(list((tmp_path / "cache").rglob("*.pch"))) == 2


def test_a_header_that_does_not_compile_is_said(game, capsys):
    (game / "include/gt/types/0801.hpp").write_text("nonsense\n")
    assert main(["--base", "HEAD", "src/a.cpp"]) == 1
    assert "0801.hpp" in capsys.readouterr().err
