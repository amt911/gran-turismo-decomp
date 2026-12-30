"""The table of names (config/names.tsv) and what it does to the sources."""

import pytest

from tools import render_names
from tools.names import Name, changes_of, declared, problems, read_table, rename, symbols, table_text

TEXT = "08B64654\trelease\tStringStream\tours\tgives its two blocks back\n08C00000\tcopy_words\t-\tlibrary\tnewlib: bcopy\n"


def table(text: str = TEXT):
    return read_table(text)


def said(text: str = TEXT, defined=None, others=None, sources=None) -> list[str]:
    return problems(table(text), {0x08B64654: "func_08B64654", 0x08C00000: "func_08C00000"} if defined is None else defined, others or {}, sources or {})


def test_the_table_is_read_and_written():
    assert table()[0x08B64654] == Name(0x08B64654, "release", "StringStream", "ours", "gives its two blocks back")
    assert table_text(table()).endswith(TEXT) and read_table(table_text(table())) == table()


def test_the_identifier_has_the_class_when_there_is_one():
    assert [n.identifier for n in table().values()] == ["StringStream_release", "copy_words"]


@pytest.mark.parametrize(("line", "what"), [("08B64654\tx\t-\tours", "4 columns"), (TEXT.splitlines()[0], "already"), ("08B64658\tx\t-\tguess\ty", "guess")])
def test_a_bad_line_is_refused_with_its_number(line, what):
    with pytest.raises(ValueError, match=f"line 3: .*{what}"):
        read_table(TEXT + line + "\n")


def test_a_good_table_has_no_problems():
    assert said() == []


@pytest.mark.parametrize(
    ("text", "what"),
    [
        (TEXT.replace("08C00000", "08C00004"), "the game has no such function"),
        (TEXT.replace("newlib: bcopy", ""), "no evidence"),
        (TEXT.replace("release", "Release"), "no name"),
        (TEXT.replace("copy_words", "new"), "no name"),
        (TEXT.replace("StringStream", "stringStream"), "no class"),
        ("08B64654\ta\tX\tours\te\n08C00000\ta\tX\tours\te\n", "two functions are called X_a"),
    ],
)
def test_what_is_wrong_is_said(text, what):
    assert any(what in line for line in said(text)), said(text)


@pytest.mark.parametrize("ending", ["address", "body", "direct", "entry"])
def test_a_name_that_the_declaration_of_another_function_makes_is_refused(ending):
    text = f"08B64654\tget_entry_{ending}\t-\tours\te\n08C00000\tget_entry\t-\tours\te\n"
    assert any(f"08B64654 get_entry_{ending}: the declaration of get_entry makes that name too" in s for s in said(text)), said(text)
    alone = f"08B64654\tget_entry_{ending}\t-\tours\te\n"
    assert not any("makes that name" in s for s in said(alone))
    assert any("makes that name" in s for s in said(alone, others={0x08900000: "get_entry"}))


def test_another_table_has_the_address_or_the_name():
    assert any("another table calls it Old_name" in s for s in said(others={0x08B64654: "Old_name"}))
    assert any("08900000 is called copy_words" in s for s in said(others={0x08900000: "copy_words"}))


@pytest.mark.parametrize("use", ["u32 copy_words = 0u;", "#define copy_words 3", "object->copy_words = 1u;", "auto copy_words = [&] {};"])
def test_a_name_that_a_source_uses_for_something_else_is_refused(use):
    assert any("src/a.cpp:2" in s and "copy_words" in s for s in said(sources={"src/a.cpp": f"// copy_words\n{use}\n"}))


def test_a_name_that_is_there_already_is_no_clash():
    text = "GT_FUNCTION(0x08C00000u, copy_words, Void, (Game &game)) {}\n"
    assert said(defined={0x08B64654: "func_08B64654", 0x08C00000: "copy_words"}, sources={"src/a.cpp": text}) == []


def test_the_changes_go_from_what_the_source_says_to_what_the_table_says():
    defined = {0x08B64654: "func_08B64654", 0x08C00000: "old", 0x08900000: "gone", 0x08A00000: "func_08A00000", 0x08D00000: "Other_name"}
    assert changes_of(table(), defined, {0x08D00000: "Other_name"}) == {
        "func_08B64654": "StringStream_release", "func_08C00000": "copy_words", "func_08D00000": "Other_name", "old": "copy_words", "gone": "func_08900000"}


def test_whole_identifiers_change_in_the_code_and_in_the_comments():
    text = ("// func_08B64654(record) releases it\nGT_FUNCTION(0x08B64654u, func_08B64654, Void, (Game &game)) {\n    use(&func_08B64654);\n"
            "    func_08B64654(game);\n    func_08B64654_r04(game);\n}\n")
    new = rename(text, {"func_08B64654": "release"})
    assert new == ("// release(record) releases it\nGT_FUNCTION(0x08B64654u, release, Void, (Game &game)) {\n    use(&release);\n    release(game);\n"
                   "    func_08B64654_r04(game);\n}\n")
    assert rename(new, {}) == new and rename(new, {"func_08B64654": "release"}) == new


def test_two_names_can_change_places():
    assert rename("a b", {"a": "b", "b": "a"}) == "b a"


def test_the_symbols_of_the_table_replace_the_ones_it_wrote_before():
    before = "gt::kept = 0x08800000; // by hand\nGone::x = 0x08800004; // config/names.tsv\n"
    after = symbols(before, table())
    assert after == ("gt::kept = 0x08800000; // by hand\nStringStream::release = 0x08B64654; // config/names.tsv\ncopy_words = 0x08C00000; // config/names.tsv\n")
    assert symbols(after, table()) == after


def test_the_tables_leave_each_other_s_symbols_where_they_are():
    libraries = [(render_names.read_table(of.table.read_text()), of) for of in (render_names.RENDER, render_names.SOUND)]
    all_of_them = symbols("// head\n", table())
    for functions, of in libraries:
        all_of_them = render_names.symbols(all_of_them, functions, of)
    assert symbols(all_of_them, table()) == all_of_them
    for functions, of in libraries:
        assert render_names.symbols(all_of_them, functions, of) == all_of_them


def test_a_function_that_is_only_declared_can_have_a_name_too():
    header = "GT_DECLARE_GUEST(0x08B62344u, func_08B62344, Word, (Game &game, u32 a0), (game, a0))\nGT_DECLARE(0x08B62348u, String_copy, Void, (Game &game))\n"
    assert declared(header) == {0x08B62344: "func_08B62344", 0x08B62348: "String_copy"}


def test_the_constant_with_the_address_changes_with_the_function():
    text = "call_address(game, func_08B64654_address, {}); func_08B64654_addresses = 1;"
    assert rename(text, {"func_08B64654": "StringStream_release"}) == "call_address(game, StringStream_release_address, {}); func_08B64654_addresses = 1;"


def test_a_call_by_the_address_changes_although_the_function_has_its_name_already():
    """After a conflict: the source that was taken calls func_ADDRESS, and the function is defined with its name in another one."""
    changes = changes_of(table(), {0x08B64654: "StringStream_release", 0x08C00000: "copy_words", 0x08C00010: "func_08C00010", 0x08C00020: "Old_name"}, {0x08C00020: "Old_name"})
    assert rename("func_08B64654(game); func_08C00010(game); func_08C00020(game);", changes) == "StringStream_release(game); func_08C00010(game); Old_name(game);"


def test_a_name_of_the_game_is_written_as_the_game_writes_it():
    def said(kind: str) -> list[str]:
        name = Name(0x08851C74, "RearSpringRate", "mCarParameter", kind, "its text")
        return problems({name.address: name}, {name.address: "func_08851C74"}, {}, {})
    assert said("game") == []
    assert said("ours") == ["08851C74 mCarParameter_RearSpringRate: RearSpringRate is no name"]
