from pathlib import Path

from tools import unused_code
from tools.unused_code import clean_tree, is_empty, without_unused

FILE = """// What the file is.
#include "a.hpp"

namespace gt::game {
namespace {

constexpr u32 kUsed = 4u;
constexpr u32 kAlone = 8u;  // nobody reads it
constexpr std::array<u32, 2> kTable = {
    1u, 2u,
};

// Only for the old body.
u32 inner(Runtime &rt, u32 a) { return word(rt, a + kUsed); }
u32 helper(Runtime &rt, u32 a) {
    return inner(rt, a);
}

} // namespace

// An old body.
void func_08804010(Runtime &rt, AllegrexContext &ctx) {
    ctx.gpr[2] = helper(rt, ctx.gpr[4]);
}

%s
} // namespace gt::game
"""


def test_a_chain_of_helpers_goes_with_the_last_one_that_uses_it():
    text, gone = without_unused(FILE % "", {})
    assert {"func_08804010", "helper", "inner", "kUsed", "kAlone", "kTable"} == set(gone) and is_empty(text) and "Only for" not in text


def test_what_is_registered_stays_with_all_it_needs():
    text, gone = without_unused(FILE % "HOT(0x08804010u, func_08804010, Word);", {})
    assert set(gone) == {"kAlone", "kTable"} and not is_empty(text) and "inner(rt, a)" in text and "nobody reads" not in text


def test_a_body_that_another_file_calls_stays_but_not_a_hidden_helper_with_a_known_name():
    text, gone = without_unused(FILE % "", {"func_08804010": 1, "kAlone": 3})
    assert set(gone) == {"kAlone", "kTable"} and "func_08804010" in text
    text, gone = without_unused("static u32 word(u32 a) { return a; }\n", {"word": 9})
    assert gone == ["word"]


def test_a_function_that_only_calls_itself_goes():
    assert without_unused("u32 again(u32 n) { return n == 0u ? 0u : again(n - 1u); }\n", {})[1] == ["again"]


def test_the_files_that_go_and_the_ones_that_depended_on_them(tmp_path, capsys):
    (tmp_path / "src").mkdir()
    (tmp_path / "src/old.cpp").write_text("void func_08804010(Runtime &rt, AllegrexContext &ctx) { shared(rt); }\n")
    (tmp_path / "src/shared.cpp").write_text("void shared(Runtime &rt) { put(rt, 1u); }\n")
    (tmp_path / "src/new.cpp").write_text("GT_FUNCTION(0x08804010u, func_08804010, Void, (Game &game)) { }\n")
    (tmp_path / "src/kept.cpp").write_text("void run(Runtime &rt) { put(rt, 2u); }\nHOT(0x08804020u, run, Void);\n")
    assert unused_code.main([str(tmp_path / "src"), "--headers"]) == 0
    assert sorted(path.name for path in (tmp_path / "src").iterdir()) == ["kept.cpp", "new.cpp"] and "2 files go" in capsys.readouterr().out


def test_a_name_in_a_header_or_in_a_test_counts():
    files = {Path("a.cpp"): "u32 to_int(u32 a) { return a; }\n"}
    assert clean_tree(files, ["u32 to_int(u32 a);\n"]) == {} and clean_tree(files, []) == {Path("a.cpp"): None}


def test_a_template_goes_with_its_first_line():
    text = "// What it does.\ntemplate <unsigned Shift>\nvoid moved(Runtime &rt) {\n    put(rt, Shift);\n}\n\nvoid run(Runtime &rt) { put(rt, 1u); }\nHOT(0x08804020u, run, Void);\n"
    left, gone = without_unused(text, {})
    assert gone == ["moved"] and left.startswith("void run(")
