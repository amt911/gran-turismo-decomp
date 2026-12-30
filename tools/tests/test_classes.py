"""The classes that the game names itself (tools/classes.py), read from a small program made by hand and from the real one."""

from pathlib import Path

import pytest

from tools import classes
from tools.classes import GameClass, Program, of_the_game, read_table, table_text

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


@pytest.mark.skipif(not (ELF.is_file() and FUNCTIONS.is_file()), reason="needs the game of the user")
def test_the_real_table_is_what_the_program_says():
    found = of_the_game(classes.load_program(ELF, FUNCTIONS))
    assert len(found) == 199 and [c.name for c in found.values() if c.parent == "-"] == ["hObject"]
    assert {t: c for t, c in read_table(classes.TABLE.read_text()).items() if c.kind == "game"} == found
