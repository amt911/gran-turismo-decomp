"""Tests for tools/shape_names.py: one rule names all the functions of a shape."""

import pytest

from tools.classes import GameClass, Program
from tools.names import Name
from tools.shape_names import by_shape, constructors, members, read_rules, shape

CODE = 0x08804000
JR, NOP = 0x03E00008, 0
ALLOCATE, FIRST, SECOND, THIRD = CODE + 0x800, CODE + 0x100, CODE + 0x200, CODE + 0x300
TABLE = 0x08CB0000


def jump(to: int, link: bool = False) -> int:
    return (3 if link else 2) << 26 | to >> 2 & 0x3FFFFFF


def number(register: int, value: int, base: int = 0) -> int:
    return 9 << 26 | base << 21 | register << 16 | value & 0xFFFF


def program(functions: dict[int, list[int]]) -> Program:
    words = [0] * 0x1000
    for address, code in functions.items():
        words[(address - CODE) // 4:(address - CODE) // 4 + len(code)] = code
    return Program(CODE, words, {}, {a: 4 * len(code) for a, code in functions.items()}, {}.get, {})


def names(*lines: tuple[int, str, str]) -> dict[int, Name]:
    return {a: Name(a, name, owner, "ours", "x") for a, owner, name in lines}


def test_a_shape_leaves_out_where_a_call_goes_and_the_low_half_of_a_number():
    assert shape([jump(FIRST), number(4, 1, 4)]) == shape([jump(SECOND), number(4, 2, 4)])
    assert shape([jump(FIRST), number(4, 1, 4)]) != shape([jump(FIRST), number(5, 1, 4)])
    assert shape([0x2401FFFF]) == shape([0x24010001]) and shape([4 << 26 | 3]) != shape([4 << 26 | 4])


def test_the_object_around_a_part_is_not_a_part_of_the_object():
    assert shape([jump(FIRST), number(4, -0x38, 4)]) != shape([jump(FIRST), number(4, 0x38, 4)])
    upper = 15 << 26 | 4 << 16  # here it is the low half of an address, and its sign says nothing
    assert shape([upper, number(4, -0x38, 4)]) == shape([upper, number(4, 0x38, 4)])


RULES = f"{FIRST:08X}\tthe_class\tholder_class\tgoes on\n{THIRD:08X}\tholder_class\ttake\ttakes\n"
WRAPPERS = {FIRST: [jump(CODE), NOP], SECOND: [jump(CODE + 8), NOP], THIRD: [jump(FIRST, True), NOP, JR, NOP], CODE: [JR, NOP], CODE + 8: [JR, NOP], CODE + 16: [jump(ALLOCATE), NOP]}


def test_the_class_is_the_one_of_the_function_called_and_a_new_name_helps_the_next_rule():
    found = by_shape(program(WRAPPERS), read_rules(RULES), names((CODE, "mA", "the_class"), (CODE + 8, "mB", "the_class")), {})
    assert [(n.address, n.symbol, n.kind, n.evidence) for n in found] == [
        (FIRST, "mA::holder_class", "ours", f"goes on; it calls {CODE:08X}, and has the shape of {FIRST:08X}"),
        (SECOND, "mB::holder_class", "ours", f"goes on; it calls {CODE + 8:08X}, and has the shape of {FIRST:08X}"),
        (THIRD, "mA::take", "ours", f"takes; it calls {FIRST:08X}, and has the shape of {THIRD:08X}")]


def test_the_second_one_of_a_class_has_a_number_and_a_name_that_is_there_stays():
    table = names((CODE, "mA", "the_class"), (CODE + 8, "mA", "the_class"))
    assert [n.name for n in by_shape(program(WRAPPERS), read_rules(RULES.splitlines()[0]), table, {})] == ["holder_class", "holder_class_2"]
    table |= names((SECOND, "mA", "holder_class"))
    assert [(n.address, n.name) for n in by_shape(program(WRAPPERS), read_rules(RULES.splitlines()[0]), table, {})] == [(FIRST, "holder_class_2")]
    assert by_shape(program(WRAPPERS), read_rules(RULES.splitlines()[0]), table, {FIRST: "Old::name"}) == []


def test_two_classes_in_one_function_give_no_name():
    code = {FIRST: [jump(CODE, True), NOP, jump(CODE + 8, True), NOP, JR, NOP], CODE: [JR, NOP], CODE + 8: [JR, NOP]}
    table = names((CODE, "mA", "the_class"), (CODE + 8, "mB", "the_class"))
    assert by_shape(program(code), read_rules(RULES.splitlines()[0]), table, {}) == []


@pytest.mark.parametrize("line", ["08804100\tthe_class\tx", "zz\tthe_class\tx\ty", "08804100\t\tx\ty"])
def test_a_bad_rule_is_refused(line):
    with pytest.raises(ValueError, match="line 1"):
        read_rules(line)


def test_the_example_of_a_rule_has_to_be_a_function():
    with pytest.raises(ValueError, match="08804FF0"):
        by_shape(program(WRAPPERS), read_rules("08804FF0\tthe_class\tx\ty"), {}, {})


CLASSES = {TABLE: GameClass(TABLE, "mA", "-", 0x18, "game", "x")}


@pytest.mark.parametrize(("size", "store", "right"), [
    (0x18, 43 << 26 | 4 << 21 | 3 << 16, True), (0x1C, 43 << 26 | 4 << 21 | 3 << 16, False), (0x18, 43 << 26 | 5 << 21 | 3 << 16, False)])
def test_a_constructor_is_called_with_new_memory_of_the_size_of_the_class(size, store, right):
    code = {FIRST: [number(4, size), jump(ALLOCATE, True), NOP, jump(SECOND, True), NOP, JR, NOP], ALLOCATE: [JR, NOP],
            SECOND: [15 << 26 | 3 << 16 | TABLE >> 16, number(3, 0, 3), store, JR, NOP]}
    assert [(n.address, n.symbol) for n in constructors(program(code), CLASSES, {ALLOCATE}, {})] == ([(SECOND, "mA::construct")] if right else [])


def test_the_members_are_registered_by_what_fill_class_goes_on_in():
    code = {FIRST: [jump(SECOND), NOP], SECOND: [JR, NOP], THIRD: [jump(FIRST), NOP]}
    table = names((FIRST, "mA", "fill_class"), (THIRD, "mB", "fill_class"))
    assert [(n.address, n.symbol) for n in members(program(code), table, {})] == [(SECOND, "mA::register_members")]
