"""tools.signature_header: one C++ declaration per function, from the table of signatures and the converted definitions."""

from pathlib import Path

import pytest

from tools.signature_header import Definition, definitions, identifiers, main, pages, parameters
from tools.signatures import Signature


def signature(address: int, result: str = "u32", ints: int = 0, floats: int = 0) -> Signature:
    return Signature(address, result, ints, floats, ints, floats, "-", True)


SOURCE = """
// GT_FUNCTION(0x08850000u, commented_out, Word, (Game &game)) {
GT_FUNCTION(0x08850854u, func_08850854, Void, (Game &game, u32 output, s32 count, float scale)) {
GT_FUNCTION(0x08850900u, func_08850900, DoubleWord,
            (Game &)) {
"""


def test_the_definitions_of_a_source():
    assert definitions(SOURCE) == {
        0x08850854: Definition(0x08850854, "func_08850854", "Void", (("u32", "output"), ("s32", "count"), ("float", "scale"))),
        0x08850900: Definition(0x08850900, "func_08850900", "DoubleWord", ()),
    }


@pytest.mark.parametrize("text, what", [
    ("(u32 a0)", "starts with"), ("(Game &game, u16 a0)", "u16 a0"), ("(Game &game, u32 *a0)", "a0"),
])
def test_parameters_that_no_register_holds(text, what):
    with pytest.raises(ValueError, match=what):
        parameters(text)


def test_a_pointer_to_a_struct_is_an_integer():
    found = definitions("GT_FUNCTION(0x08850854u, func_08850854, Void, (Game &game, Ptr<Car> self, float x, Ptr<float> list, u32)) {\n")
    assert found[0x08850854].parameters == (("Ptr<Car>", "self"), ("float", "x"), ("Ptr<float>", "list"), ("u32", "a2"))
    outside = definitions("GT_FUNCTION(0x08850854u, func_08850854, Void, (Game &game, Ptr<render::State> state)) {\n")
    assert outside[0x08850854].parameters == (("Ptr<render::State>", "state"),)
    table = {0x08850854: signature(0x08850854, "void", 3, 1), 0x08860000: signature(0x08860000)}
    out = pages(table, {a: f"func_{a:08X}" for a in table}, found)
    assert "(Game &game, Ptr<Car> self, float x, Ptr<float> list, u32 a2), (game, self, x, list, a2))" in out["0885.hpp"]
    assert '#include "gt/types/declared.hpp"\n' in out["0885.hpp"] and "declared" not in out["0886.hpp"]


def test_vectors_are_not_counted_with_the_integers_nor_the_floats():
    found = definitions("GT_FUNCTION(0x08850854u, func_08850854, Void, (Game &game, math::Vector from, u32, math::Matrix by, float)) {\n")
    assert found[0x08850854].parameters == (("math::Vector", "from"), ("u32", "a0"), ("math::Matrix", "by"), ("float", "f0"))
    page = pages({0x08850854: signature(0x08850854, "void", ints=1, floats=1)}, {0x08850854: "func_08850854"}, found)["0885.hpp"]
    assert "(Game &game, math::Vector from, u32 a0, math::Matrix by, float f0), (game, from, a0, by, f0)" in page
    with pytest.raises(ValueError, match="has a name"):
        parameters("(Game &game, math::Vector)")


def test_a_parameter_that_the_body_does_not_use_has_the_name_of_its_register():
    assert parameters("(Game &game, u32, u32 x, float, float y, s32)") == (
        ("u32", "a0"), ("u32", "x"), ("float", "f0"), ("float", "y"), ("s32", "a2"))


def test_names_come_from_the_symbols_and_stay_apart():
    symbols = "// a comment\nCarParameter::torque = 0x08850000; // adhoc native\nA::b = 0x08850010;\nA_b = 0x08850020;\n"
    names = identifiers(symbols, [0x08850000, 0x08850010, 0x08850020, 0x08850030])
    assert names == {0x08850000: "CarParameter_torque", 0x08850010: "A_b_08850010", 0x08850020: "A_b_08850020",
                     0x08850030: "func_08850030"}


def test_a_page_declares_converted_functions_and_the_rest_apart():
    table = {0x08850854: signature(0x08850854, "void", 2, 1), 0x08850900: signature(0x08850900, "pair"),
             0x08851000: signature(0x08851000, "float", 1, 2), 0x08860000: signature(0x08860000)}
    out = pages(table, {a: f"func_{a:08X}" for a in table}, definitions(SOURCE))
    assert sorted(out) == ["0885.hpp", "0886.hpp"]
    lines = out["0885.hpp"].splitlines()
    assert "GT_DECLARE(0x08850854u, func_08850854, Void, (Game &game, u32 output, s32 count, float scale), (game, output, count, scale))" in lines
    assert "GT_DECLARE(0x08850900u, func_08850900, DoubleWord, (Game &game), (game))" in lines
    assert "GT_DECLARE_GUEST(0x08851000u, func_08851000, Float, (Game &game, u32 a0, float f0, float f1), (game, a0, f0, f1))" in lines
    assert "GT_DECLARE_GUEST(0x08860000u, func_08860000, Word, (Game &game), (game))" in out["0886.hpp"]


@pytest.mark.parametrize("found, what", [
    (signature(0x08850854, "u32", 2, 1), "returns Void, the table says Word"),
    (signature(0x08850854, "void", 3, 1), "2 integers and 1 float, the table says 3 and 1"),
    (signature(0x08850854, "void", 2, 0), "2 integers and 1 float, the table says 2 and 0"),
])
def test_a_definition_that_is_not_what_the_table_says(found, what):
    with pytest.raises(ValueError, match=what):
        pages({0x08850854: found}, {0x08850854: "func_08850854"}, {0x08850854: definitions(SOURCE)[0x08850854]})


def test_a_definition_under_another_name_or_of_no_function():
    one = {0x08850854: definitions(SOURCE)[0x08850854]}
    with pytest.raises(ValueError, match="is called func_08850854, config/symbol_addrs.txt says draw_car"):
        pages({0x08850854: signature(0x08850854, "void", 2, 1)}, {0x08850854: "draw_car"}, one)
    with pytest.raises(ValueError, match="08850854 is in no line of the table"):
        pages({0x08850900: signature(0x08850900)}, {0x08850900: "func_08850900"}, one)


def test_two_definitions_of_one_address():
    with pytest.raises(ValueError, match="08850900 is defined twice"):
        definitions(SOURCE + "GT_FUNCTION(0x08850900u, other, Word, (Game &game)) {\n")


def test_the_command_writes_checks_and_removes(tmp_path: Path, capsys, monkeypatch):
    monkeypatch.chdir(tmp_path)
    (tmp_path / "config").mkdir()
    (tmp_path / "src").mkdir()
    (tmp_path / "config/signatures.tsv").write_text("# table\n" + signature(0x08850854, "void", 2, 1).line() + "\n" + signature(0x08850900, "pair").line() + "\n")
    (tmp_path / "config/symbol_addrs.txt").write_text("")
    (tmp_path / "src/a.cpp").write_text(SOURCE)
    old = tmp_path / "include/gt/functions/0999.hpp"
    old.parent.mkdir(parents=True)
    old.write_text("")
    assert main(["--check"]) == 1 and "out of date" in capsys.readouterr().out
    assert main([]) == 0 and "2 functions, 2 converted" in capsys.readouterr().out
    assert not old.exists() and [p.name for p in old.parent.iterdir()] == ["0885.hpp"]
    assert main(["--check"]) == 0 and "up to date" in capsys.readouterr().out
    (tmp_path / "src/b.cpp").write_text("GT_FUNCTION(0x08850854u, func_08850854, Void, (Game &game)) {\n")
    assert main([]) == 1 and "08850854 is defined twice" in capsys.readouterr().err


def test_a_function_with_more_arguments_after_its_parameters():
    printf = Signature(0x08850000, "void", 2, 0, 8, 0, "-", True, variadic=True)
    page = pages({0x08850000: printf}, {0x08850000: "print_it"}, {})["0885.hpp"]
    assert "GT_DECLARE_GUEST(0x08850000u, print_it, Void, (Game &game, u32 a0, u32 a1, auto... more), (game, a0, a1, more...))" in page
    page = pages({0x08850000: printf}, {0x08850000: "print_it"},
                 {0x08850000: Definition(0x08850000, "print_it", "Void", (("u32", "out"), ("u32", "format")))})["0885.hpp"]
    assert ("GT_DECLARE_VARIADIC(0x08850000u, print_it, Void, (Game &game, u32 out, u32 format, auto... more), (game, out, format, more...), "
            "(Game &game, u32 out, u32 format), (game, out, format))") in page
