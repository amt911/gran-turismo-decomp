"""Tests for tools/library_names.py: the classes of the C++ library that the program keeps the type name of."""

import struct

import pytest

from tools.classes import Program
from tools.library_names import known_classes, names_of, read_library, tables_of
from tools.names import Name

BASE = 0x08804000
TEXT, INFO, TABLE, OTHER = 0x100, 0x200, 0x300, 0x400
ONE, TWO, THREE = BASE + 0x10, BASE + 0x20, BASE + 0x30


def image(words: dict[int, int], name: bytes = b"St9exception") -> bytes:
    made = bytearray(0x800)
    made[TEXT:TEXT + len(name)] = name
    for at, value in words.items():
        struct.pack_into("<I", made, at, value & 0xFFFFFFFF)
    return bytes(made)


WORDS = {INFO: OTHER, INFO + 4: TEXT, TABLE - 8: 0, TABLE - 4: INFO, TABLE: 0x10, TABLE + 4: 0x20}
POINTERS = {INFO: 0, INFO + 4: 0, TABLE - 4: 0, TABLE: 0, TABLE + 4: 0}


def test_a_table_belongs_to_the_type_that_the_word_before_it_names():
    assert tables_of(image(WORDS), POINTERS, {ONE - BASE, TWO - BASE}) == {TABLE + BASE: "St9exception"}


@pytest.mark.parametrize("change", [
    {TABLE - 8: -8},  # the table of a second base
    {TABLE: 0x18},  # no function
    {INFO + 4: TEXT + 0x40},  # an empty text
])
def test_what_is_not_the_first_table_of_a_type_is_left_out(change):
    assert tables_of(image({**WORDS, **change}), POINTERS, {ONE - BASE, TWO - BASE}) == {}


LIBRARY = "# x\nSt9exception\t00\tException\tdestroy\nSt9exception\t08\tException\twhat\nSt9bad_alloc\t08\tException\twhat\n"


def made(pointers: dict[int, int]) -> Program:
    return Program(BASE, [], {}, {ONE: 8, TWO: 8, THREE: 8}, {}.get, pointers)


def test_the_methods_have_the_names_of_the_library():
    found = names_of(made({0x100: ONE, 0x108: TWO}), {0x100: "St9exception"}, read_library(LIBRARY), {})
    assert [(n.address, n.symbol) for n in found] == [(ONE, "Exception::destroy"), (TWO, "Exception::what")]
    assert all(n.kind == "library" and "St9exception" in n.evidence for n in found)


def test_an_inherited_method_is_named_once_and_one_with_two_names_not_at_all():
    tables = {0x100: "St9exception", 0x200: "St9bad_alloc"}
    assert [n.symbol for n in names_of(made({0x108: TWO, 0x208: TWO}), tables, read_library(LIBRARY), {})] == ["Exception::what"]
    assert names_of(made({0x100: TWO, 0x208: TWO}), tables, read_library(LIBRARY), {}) == []
    # two functions for one name: the second gets a number, an old name stays
    assert [n.name for n in names_of(made({0x108: TWO, 0x208: THREE}), tables, read_library(LIBRARY), {})] == ["what", "what_2"]
    assert names_of(made({0x108: TWO}), tables, read_library(LIBRARY), {TWO: "x"}) == []


@pytest.mark.parametrize("line", ["St9exception\t00\tException", "St9exception\t03\tException\twhat", "St9exception\t00\tException\t"])
def test_a_bad_line_is_refused(line):
    with pytest.raises(ValueError, match="line 1"):
        read_library(line)


def test_what_was_called_after_the_table_gets_the_class():
    table = {ONE: Name(ONE, "destroy_from_part", "Class_00000100", "ours", "x"), TWO: Name(TWO, "destroy", "Class_00000300", "ours", "x")}
    found = known_classes(table, {0x100: "St9exception"}, read_library(LIBRARY))
    assert [(a, n.symbol, n.kind) for a, n in found.items()] == [(ONE, "Exception::destroy_from_part", "ours")]
