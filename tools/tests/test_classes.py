"""The classes that the game names itself (tools/classes.py), read from a small program made by hand and from the real one."""

from pathlib import Path

import pytest

from tools import classes
from tools.classes import GameClass, Program, builders, changed_by, joined, joins, lines_by_hand, methods, of_the_game, owners, read_table, registered_for, renamed, starts_of_tables, table_text, with_lines
from tools.names import Name
from tools.types import Class, Field, Types

TEXT = "08CB97A8\tmFace\tmWidget\t0xf0\tgame\tthe text at 08C98650\n08CC0000\tThing\t-\t-\tours\twhat it does\n"
ENLIST, CODE = classes.ENLIST, 0x08804000
RECORD, TABLES, TEXTS = 0x08CE0000, 0x08CB0000, 0x08C90000
NOP, RETURN = 0, 0x03E00008


def lui(register: int, value: int) -> int:
    return 0x3C000000 | register << 16 | (value + 0x8000) >> 16 & 0xFFFF


def low(operation: int, register: int, base: int, value: int) -> int:
    return operation << 26 | base << 21 | register << 16 | value & 0xFFFF


def jump(address: int, link: bool = False) -> int:
    return (3 if link else 2) << 26 | address >> 2 & 0x3FFFFFF


class Made:
    """A program with one class after another: how the game registers them."""

    def __init__(self):
        self.words, self.functions, self.texts, self.pointers = [], {}, {}, {}

    def function(self, *words: int) -> int:
        at = CODE + 4 * len(self.words)
        self.functions[at] = 4 * len(words)
        self.words += words
        return at

    def add(self, name: str, *parents: int, size: int = 0x20) -> int:
        """Gives the function that says which class it is, for the children."""
        n = len(self.texts)
        record, text, table = RECORD + 0x40 * n, TEXTS + 0x40 * n, TABLES + 0x100 * n
        self.texts[text] = name
        getter = self.function(lui(3, record + 0x14), RETURN, low(35, 2, 3, record + 0x14))
        fills = self.function(*(word for parent in parents for word in (jump(parent, link=True), NOP, low(43, 2, 18, 0x38))), RETURN, NOP)
        starts = self.function(lui(4, record + 0x14), jump(fills), low(35, 4, 4, record + 0x14))
        self.function(lui(4, record), low(9, 4, 4, record), lui(5, text), low(9, 5, 5, text), low(9, 6, 0, size), low(9, 7, 0, 0), lui(8, starts), low(9, 8, 8, starts), jump(ENLIST), low(9, 9, 0, 0))
        self.pointers[table + 0x24] = self.function(0x8C82000C, 0x14400003, NOP, jump(getter), NOP, RETURN, NOP)
        return getter

    def program(self) -> Program:
        return Program(CODE, self.words, {}, self.functions, self.texts.get, self.pointers)


def test_the_table_is_read_and_written():
    table = read_table(TEXT)
    assert table[0x08CB97A8] == GameClass(0x08CB97A8, "mFace", "mWidget", 0xF0, "game", "the text at 08C98650")
    assert table[0x08CC0000].size == 0 and table_text(table).endswith(TEXT) and read_table(table_text(table)) == table


@pytest.mark.parametrize(("line", "what"), [
    ("08CB97A8\tmOther\t-\t-\tours\tx", "08CB97A8 is there already"), ("08CB97AC\tmFace\t-\t-\tours\tx", "mFace is there already"),
    ("08CB97AC\tmOther\t-\t-\tguess\tx", "guess"), ("08CB97AC\tmOther\t-\t-\tours", "5 columns"), ("08CB97AC\tmOther\t-\t-\tours\t", "evidence")])
def test_a_bad_line_is_refused_with_its_number(line, what):
    with pytest.raises(ValueError, match=f"line 3: .*{what}"):
        read_table(TEXT + line + "\n")


def test_the_classes_come_from_the_program():
    made = Made()
    base = made.add("hObject", size=0x1C)
    made.add("mWidget", base, size=0xF0)
    found = of_the_game(made.program())
    assert [(c.table, c.name, c.parent, c.size, c.kind) for c in found.values()] == [(TABLES, "hObject", "-", 0x1C, "game"), (TABLES + 0x100, "mWidget", "hObject", 0xF0, "game")]
    assert f"{TEXTS + 0x40:08X}" in found[TABLES + 0x100].evidence


def test_a_getter_that_only_jumps_to_the_real_one_gives_the_same_parent():
    made = Made()
    base = made.add("hObject")
    made.add("mWidget", made.function(jump(base), NOP))
    assert of_the_game(made.program())[TABLES + 0x100].parent == "hObject"


def test_a_class_without_a_table_or_with_two_is_an_error():
    made = Made()
    made.add("hObject")
    one = made.pointers.pop(TABLES + 0x24)
    with pytest.raises(ValueError, match="hObject: 0 method tables"):
        of_the_game(made.program())
    made.pointers |= {TABLES + 0x24: one, TABLES + 0x524: one}
    with pytest.raises(ValueError, match="hObject: 2 method tables"):
        of_the_game(made.program())


def test_a_program_that_registers_nothing_is_an_error():
    with pytest.raises(ValueError, match="no class"):
        of_the_game(Made().program())


def test_two_parents_are_an_error():
    made = Made()
    made.add("mWidget", made.add("hObject"), made.add("hOther"))
    with pytest.raises(ValueError, match="mWidget: 2 parents"):
        of_the_game(made.program())


def test_the_methods_of_a_table_end_where_another_one_starts():
    pointers = {0x100: 1, 0x104: 2, 0x108: 3, 0x10C: 4, 0x204: 5, 0x208: 6, 0x210: 7}
    program = Program(0, [], {}, {}, {}.get, pointers)
    # the first word of a table can be an offset and not a function
    assert methods(program, [0x100, 0x108, 0x200]) == {0x100: [1, 2], 0x108: [3, 4], 0x200: [5, 6]}


def test_the_tables_of_the_globals():
    assert starts_of_tables("# x\n08C89D9C\ttable\tu32\tmethods_08C89D9C\n08CE29CC\tu32\tu32\tg_08CE29CC\n") == [0x08C89D9C]


def family(*lines: str) -> dict[int, GameClass]:
    """`table name parent`"""
    return {int(t): GameClass(int(t), name, parent, 0, "game", "x") for t, name, parent in (line.split() for line in lines)}


FAMILY = family("1 hObject -", "2 mNode hObject", "3 mWidget mNode", "4 mActor mNode", "5 hInt hObject")


@pytest.mark.parametrize(("tables", "owner"), [
    ({3: [70]}, "mWidget"),  # its own
    ({1: [70], 2: [70], 3: [70]}, "hObject"),  # inherited: of the highest one that has it
    ({2: [70], 3: [71], 4: [70]}, "mNode"),  # another one instead in a child
    ({3: [70], 4: [70]}, None),  # two children have it and the parent does not
    ({3: [70], 5: [70]}, None),  # not related
    ({3: [70], 9: [70]}, "mWidget"),  # also in a table that nobody knows
    ({9: [70]}, None)])
def test_whose_is_a_function(tables, owner):
    assert owners(tables, FAMILY).get(70) == owner


def test_a_method_table_with_the_name_of_its_class():
    assert built("    self->f0 = methods_of_mWidget;") == built("    self->f0 = methods_08CB1000;") == {0x08800010: "mWidget"}
    assert built("    self->f0 = methods_of_nobody;") == {}


def built(body: str, parameters: str = "Ptr<Object_1> self") -> dict[int, str]:
    return builders([f"GT_FUNCTION(0x08800010u, func_08800010, Void, (Game &game, {parameters})) {{\n{body}\n}}\n"], family(f"{0x08CB0000} mNode -", f"{0x08CB1000} mWidget mNode", f"{0x08CB2000} hInt -"))


@pytest.mark.parametrize(("body", "owner"), [
    ("    self->f0 = methods_08CB0000;\n    self->f0 = methods_08CB1000;", "mWidget"),  # a constructor: the one of the parent first
    ("    self->f0 = pointer_cast<Table>(methods_08CB1000);\n    self->f0 = methods_08CB0000;", "mWidget"),  # a destructor: the other way round
    ("    const Ptr<Object_2> object = self;\n    object->f0 = methods_08CB0000;", "mNode"),
    ("    return release_then(game, self, methods_08CB1000, 0x118u, methods_08CB9ED0);", "mWidget"),
    ("    self->f38 = methods_08CB0000;", None),  # a member
    ("    const Ptr<Object_2> made = allocate(game);\n    made->f0 = methods_08CB0000;", None),  # it makes another object
    ("    self->f0 = methods_08CB0000;\n    self->f0 = methods_08CB2000;", None)])  # not related
def test_who_builds_an_object_is_of_its_class(body, owner):
    assert built(body).get(0x08800010) == owner


def test_a_function_without_an_object_builds_nothing():
    assert built("    g_08CE0000 = methods_08CB0000;", "u32 value") == {} and built("    self->f0 = 0u;") == {}


def test_the_table_says_more_than_the_code():
    """The compiler took the first of two writes out of some destructors: only the table of the parent is left in them."""
    in_tables = {1: "mWidget", 2: "mNode"}
    assert joined(in_tables, {1: "mNode", 3: "hInt", 4: "mNode"}) == {1: "mWidget", 2: "mNode", 3: "hInt"}  # 4: of mNode or of a child, nobody can tell
    assert joined(in_tables, {1: "mWidget", 4: "mNode"}) == {1: "mWidget", 2: "mNode", 4: "mNode"}


def known(structs: dict[str, dict[int, str]], parameters: dict[int, str]) -> Types:
    return Types(classes={n: Class(n, 0, {o: Field(o, k, f"f{o:X}") for o, k in fields.items()}) for n, fields in structs.items()}, parameters={(a, 0): n for a, n in parameters.items()})


SIZED = {t: GameClass(t, c.name, c.parent, {"mNode": 0x20, "mWidget": 0x40}.get(c.name, 0x10), "game", "x") for t, c in FAMILY.items()}


def test_the_struct_that_most_methods_of_a_class_receive_gets_its_name():
    types = known({"Object_1": {0: "u32", 0x3C: "u32"}, "Object_2": {0: "u32"}}, {0x70: "Object_1", 0x71: "Object_1", 0x72: "Object_2"})
    lines, left = lines_by_hand(SIZED, dict.fromkeys((0x70, 0x71, 0x72), "mWidget"), types)
    assert lines == ["class\t00000070.0\tmWidget\t0x40\tthe class of the table 00000003 (config/classes.tsv)"]
    assert left == ["Object_2: another struct of mWidget (1 methods)"]


def test_a_struct_of_a_class_and_its_children_is_of_the_highest_one():
    types = known({"Object_1": {0: "u32"}}, {0x70: "Object_1", 0x71: "Object_1"})
    assert "\tmNode\t0x20\t" in lines_by_hand(SIZED, {0x70: "mWidget", 0x71: "mNode"}, types)[0][0]


@pytest.mark.parametrize(("structs", "whose", "why"), [
    ({"Object_1": {0x1E: "u32"}}, {0x70: "mNode"}, "Object_1: 0x22 bytes, and mNode has 0x20"),
    ({"Object_1": {0: "u32"}}, {0x70: "mWidget", 0x71: "hInt"}, "Object_1: of hInt, mWidget"),
    ({"Object_1": {0: "u32"}}, {0x70: "mWidget", 0x71: "mActor"}, "Object_1: of mActor, mWidget")])
def test_a_struct_that_does_not_fit_is_listed_and_not_named(structs, whose, why):
    assert lines_by_hand(SIZED, whose, known(structs, dict.fromkeys(whose, "Object_1"))) == ([], [why])


def test_one_that_has_a_name_already_or_is_no_struct_stays():
    assert lines_by_hand(SIZED, {0x70: "mNode", 0x71: "mNode"}, known({"Car": {0: "u32"}}, {0x70: "Car", 0x71: "u32"})) == ([], [])


def test_a_class_that_has_its_struct_gets_no_other_one():
    types = known({"mNode": {0: "u32"}, "Object_2": {0: "u32"}}, {0x70: "mNode", 0x71: "Object_2"})
    assert lines_by_hand(SIZED, {0x70: "mNode", 0x71: "mNode"}, types) == ([], ["Object_2: another struct of mNode (1 methods)"])


def test_the_lines_of_before_go_and_the_others_stay():
    text = "# comment\nname\t08940000.0\tCar\twhy\nclass\t08940100.0\tmOld\t0x10\twhy\n"
    assert with_lines(text, ["class\t08940200.0\tmNew\t0x10\twhy"]) == "# comment\nname\t08940000.0\tCar\twhy\nclass\t08940200.0\tmNew\t0x10\twhy\n"


def test_the_names_of_the_structs_before_and_after():
    before = known({"Object_1": {0: "*Object_1_4", 8: "u32"}, "Object_1_4": {0: "u32"}, "Object_2": {0: "*Object_1"}}, {0x70: "Object_1", 0x71: "Object_2"})
    after = known({"mNode": {0: "*mNode_4", 8: "u32"}, "mNode_4": {0: "u32"}, "Object_2": {0: "*mNode"}}, {0x70: "mNode", 0x71: "Object_2"})
    assert renamed(before, after, {"mNode"}) == {"Object_1": "mNode", "Object_1_4": "mNode_4"}


@pytest.mark.parametrize("after", [
    known({"mNode": {0: "u32"}, "Object_3": {0: "u32"}}, {0x70: "mNode", 0x71: "Object_3"}),  # another name that nobody asked for
    known({"mNode": {0: "u32"}, "Object_2": {0: "float"}}, {0x70: "mNode", 0x71: "Object_2"}),  # another kind
    known({"mNode": {0: "u32"}}, {0x70: "mNode", 0x71: "mNode"})])  # two that are one now
def test_what_nobody_asked_for_is_an_error(after):
    before = known({"Object_1": {0: "u32"}, "Object_2": {0: "u32"}}, {0x70: "Object_1", 0x71: "Object_2"})
    with pytest.raises(ValueError, match="Object_2"):
        renamed(before, after, {"mNode"})


MINE = {"mNode": {0: "u32", 0x10: "float"}, "mWidget": {0: "u32", 0x38: "*Object_9"}, "Object_9": {0: "u32"}}


def other(fields, whose="mNode", **more):
    types = known({**MINE, "Object_2": fields, **more}, {0x70: "mNode", 0x71: "mWidget", 0x72: "Object_2"})
    return joins(SIZED, {0x70: "mNode", 0x71: "mWidget", 0x72: whose}, types)


def test_another_struct_of_a_class_that_says_nothing_else_is_the_same_one():
    line = "join\t00000070.0\t00000072.0\tboth receive an object of mNode, and no field of one says something else of the other"
    assert other({0x10: "float", 0x18: "u32"}) == ([line], [])
    assert other({0x18: "u32"}) == ([line], [])


@pytest.mark.parametrize(("fields", "why"), [
    ({0x10: "u32"}, "Object_2: u32 at 0x10, where mNode has float"),
    ({0x12: "u16"}, "Object_2: u16 at 0x12, where mNode has float"),
    ({0x1E: "u32"}, "Object_2: 0x22 bytes, and mNode has 0x20")])
def test_another_struct_that_says_something_else_stays(fields, why):
    assert other(fields) == ([], [why])


def test_what_a_struct_that_joins_says_counts_for_the_next_one():
    types = known({**MINE, "Object_2": {0x18: "u32"}, "Object_3": {0x18: "float"}}, {0x70: "mNode", 0x71: "mWidget", 0x72: "Object_2", 0x73: "Object_3"})
    lines, left = joins(SIZED, {0x70: "mNode", 0x71: "mWidget", 0x72: "mNode", 0x73: "mNode"}, types)
    assert len(lines) == 1 and left == ["Object_3: float at 0x18, where mNode has u32"]


def test_one_that_a_child_receives_is_of_the_child():
    assert other({0x3C: "u32"}, "mWidget")[0][0].startswith("join\t00000071.0\t00000072.0\t")


def test_a_class_without_a_struct_joins_nothing():
    assert other({0x18: "u32"}, "hInt") == ([], ["Object_2: hInt has no struct"])


def test_a_struct_that_joins_another_has_its_name():
    before = known({"mNode": {0: "u32"}, "Object_2": {8: "float"}}, {0x70: "mNode", 0x71: "Object_2"})
    after = known({"mNode": {0: "u32", 8: "float"}}, {0x70: "mNode", 0x71: "mNode"})
    assert renamed(before, after, {"mNode"}, {"mNode", "Object_2"}) == {"Object_2": "mNode"}
    with pytest.raises(ValueError, match="Object_2 at 0x8"):
        renamed(before, known({"mNode": {0: "u32", 8: "u32"}}, {0x70: "mNode", 0x71: "mNode"}), {"mNode"}, {"mNode", "Object_2"})
    with pytest.raises(ValueError, match="nobody"):  # a field that none of them had
        renamed(before, known({"mNode": {0: "u32", 4: "u32", 8: "float"}}, {0x70: "mNode", 0x71: "mNode"}), {"mNode"}, {"mNode", "Object_2"})


def test_a_join_that_changes_what_a_struct_says_is_found():
    before = known({"mNode": {0: "u32"}, "Object_2": {8: "u32"}, "Object_3": {4: "*Object_4"}, "Object_4": {0: "u32"}}, {0x70: "mNode", 0x71: "Object_2", 0x72: "Object_3"})
    after = known({"mNode": {0: "u32", 4: "*Object_5"}, "Object_5": {0: "u32"}}, {0x70: "mNode", 0x71: "mNode", 0x72: "mNode"})
    lines = ["join\t00000070.0\t00000071.0\twhy", "join\t00000070.0\t00000072.0\twhy"]
    assert changed_by(lines, before, after) == [lines[0]]  # 8 is nowhere; the other points to the same, that has another name
    lost = known({"mNode": {4: "*Object_5", 8: "u32"}, "Object_5": {0: "u32"}}, {0x70: "mNode", 0x71: "mNode", 0x72: "mNode"})
    assert changed_by(lines, before, lost) == lines  # the struct of the class lost its first field, and nothing says by which


def test_the_parts_of_what_joins_may_join_too():
    before = known({"mNode": {0: "Object_7"}, "Object_7": {0: "float"}, "Object_2": {0: "Object_8"}, "Object_8": {4: "float"}}, {0x70: "mNode", 0x71: "Object_2"})
    after = known({"mNode": {0: "Object_9"}, "Object_9": {0: "float", 4: "float"}}, {0x70: "mNode", 0x71: "mNode"})
    assert renamed(before, after, {"mNode"}, {"mNode", "Object_2"}) == {"Object_2": "mNode", "Object_7": "Object_9", "Object_8": "Object_9"}
    with pytest.raises(ValueError, match="nobody asked"):  # not a part of them
        renamed(known({**{n: {o: f.kind for o, f in c.fields.items()} for n, c in before.classes.items()}, "Object_5": {0: "u32"}}, {0x70: "mNode", 0x71: "Object_2", 0x72: "Object_5"}),
                known({**{n: {o: f.kind for o, f in c.fields.items()} for n, c in after.classes.items()}, "Object_6": {0: "u32"}}, {0x70: "mNode", 0x71: "mNode", 0x72: "Object_6"}),
                {"mNode"}, {"mNode", "Object_2"})


def test_check_and_write(tmp_path, capsys, monkeypatch):
    made = Made()
    made.add("hObject")
    monkeypatch.setattr(classes, "load_program", lambda elf, functions: made.program())
    table = tmp_path / "classes.tsv"
    table.write_text("08CC0000\tThing\t-\t-\tours\twhat it does\n")
    options = ["--table", str(table)]
    assert classes.main(["--check", *options]) == 1 and "hObject" in capsys.readouterr().out
    assert classes.main(["--write", *options]) == 0 and classes.main(["--check", *options]) == 0
    assert [c.name for c in read_table(table.read_text()).values()] == ["hObject", "Thing"]
    before = table.read_text()
    assert classes.main(["--write", *options]) == 0 and table.read_text() == before


ELF, FUNCTIONS = Path("extracted/EBOOT.elf"), Path("recomp/analysis/functions.tsv")


def test_what_the_game_registers_for_a_class_is_of_that_class():
    classes = {0x10: GameClass(0x10, "mNode", "-", 8, "game", "x")}
    names = {1: Name(1, "get_name", "mNode", "game", "the text"), 2: Name(2, "get_page", "adhoc_init_x", "game", "the text"),
             3: Name(3, "keep", "mNode", "ours", "the text"), 4: Name(4, "map", "-", "game", "the text")}
    assert registered_for(names, classes) == {1: "mNode"}


@pytest.mark.skipif(not (ELF.is_file() and FUNCTIONS.is_file()), reason="needs the game of the user")
def test_the_real_table_is_what_the_program_says():
    found = of_the_game(classes.load_program(ELF, FUNCTIONS))
    assert len(found) == 199 and [c.name for c in found.values() if c.parent == "-"] == ["hObject"]
    assert {t: c for t, c in read_table(classes.TABLE.read_text()).items() if c.kind == "game"} == found


@pytest.mark.skipif(not (ELF.is_file() and FUNCTIONS.is_file()), reason="needs the game of the user")
def test_the_real_functions_have_a_class():
    program = classes.load_program(ELF, FUNCTIONS)
    table = read_table(classes.TABLE.read_text())
    whose = owners(methods(program, {*starts_of_tables(Path("config/globals.tsv").read_text()), *table}), table)
    of_the_highest = [f for f, name in whose.items() if name == "hObject"]
    assert len(whose) > 2200 and len(of_the_highest) == 66  # the 66 places that every class of the scripts has
