"""Tests for tools/registered.py: the names that the game registers its functions with."""

import pytest

from tools.classes import Program
from tools.names import Name
from tools.registered import ATTRIBUTE, LOADS, METHOD, READS, REGISTRARS, WRITES, by_pairs, destructors, handlers, lines, newer, parts, place_names, read_places, roles

CODE = 0x08804000
ADDS_ATTRIBUTE, ADDS_METHOD = (next(a for a, kind in REGISTRARS.items() if kind == wanted) for wanted in (ATTRIBUTE, METHOD))
JR, NOP = 0x03E00008, 0


def lui(register: int, value: int) -> int:
    return 15 << 26 | register << 16 | (value + 0x8000 >> 16)


def low(register: int, value: int) -> int:
    return 9 << 26 | register << 21 | register << 16 | value & 0xFFFF


def jal(to: int) -> int:
    return 3 << 26 | (to >> 2) & 0x3FFFFFF


def give(register: int, value: int) -> list[int]:
    return [lui(register, value), low(register, value)]


def move(to: int, source: int) -> int:
    return source << 21 | to << 11 | 0x21


def program(functions: dict[int, list[int]], texts: dict[int, str]) -> Program:
    words = [0] * 0x1000
    for address, code in functions.items():
        words[(address - CODE) // 4:(address - CODE) // 4 + len(code)] = code
    here = {a: 4 * len(code) for a, code in functions.items()}
    return Program(CODE, words, {}, here, texts.get, {})


GET, SET, FILLS = CODE + 0x100, CODE + 0x140, CODE + 0x200
TEXTS = {0x08C10000: "map", 0x08C10010: "delete", 0x08C10020: "RearSpringRate"}


def registers(*code: list[int]) -> dict[int, list[int]]:
    return {GET: [JR, NOP], SET: [JR, NOP], FILLS: [word for part in code for word in part] + [JR, NOP]}


def test_a_handler_has_the_text_it_is_registered_with():
    made = program(registers(give(5, 0x08C10000), give(6, GET), [jal(ADDS_ATTRIBUTE), NOP]), TEXTS)
    assert [(h.address, h.text, h.kind, h.by) for h in handlers(made)] == [(GET, "map", ATTRIBUTE, FILLS)]


def test_the_instruction_after_the_call_counts_and_a_move_too():
    made = program(registers(give(16, GET), [lui(5, 0x08C10020), low(5, 0x08C10020), jal(ADDS_METHOD), move(6, 16)]), TEXTS)
    assert [(h.address, h.text) for h in handlers(made)] == [(GET, "RearSpringRate")]


@pytest.mark.parametrize("before", [
    [jal(CODE + 0x100), NOP],  # a call may change it
    [35 << 26 | 29 << 21 | 6 << 16],  # lw a2, 0(sp)
    [4 << 21 | 6 << 11 | 5 << 16 | 0x21],  # addu a2, a0, a1
    [4 << 26 | 1, NOP],  # beq to what comes next: two ways lead there
])
def test_a_register_that_something_else_wrote_is_not_known(before):
    made = program(registers(give(6, GET), before, give(5, 0x08C10000), [jal(ADDS_ATTRIBUTE), NOP]), TEXTS)
    assert handlers(made) == []


def test_the_instruction_after_a_call_runs_once():
    made = program(registers(give(16, GET), [jal(CODE + 0x100), move(6, 16)], give(5, 0x08C10000), [jal(ADDS_ATTRIBUTE), NOP]), TEXTS)
    assert handlers(made) == []


def handler(address, text, by, kind=ATTRIBUTE):
    from tools.registered import Handler
    return Handler(address, text, 0x08C10000, kind, by)


PAIR_OF_GET, PAIR_OF_SET, ANOTHER = 0x08C8C2C8, 0x08C8C2C0, CODE + 0x180


def load(register: int, base: int, offset: int = 0) -> int:
    return 35 << 26 | base << 21 | register << 16 | offset & 0xFFFF


def keep(register: int, offset: int) -> int:
    return 43 << 26 | 29 << 21 | register << 16 | offset


def at_the_stack(register: int, offset: int) -> int:
    return 9 << 26 | 29 << 21 | register << 16 | offset


def with_pairs(*code: list[int]) -> Program:
    made = program({ANOTHER: [JR, NOP]} | registers(*code), TEXTS)
    return Program(made.start, made.words, made.segments, made.functions, made.text, {PAIR_OF_GET: GET, PAIR_OF_SET: SET})


def two(text: int = 0x08C10000) -> list[int]:
    """What the game does: the word of each pair to the stack, and where it is there to the one that registers."""
    return [*give(2, PAIR_OF_GET), *give(3, PAIR_OF_SET), load(8, 2, 4), load(9, 3, 4), load(2, 2), load(3, 3), *give(5, text), at_the_stack(6, 0xB8), at_the_stack(7, 0xB0),
            keep(2, 0xB8), keep(8, 0xBC), keep(3, 0xB0), jal(ANOTHER), keep(9, 0xB4)]


def test_an_attribute_may_be_registered_with_the_pairs_of_the_one_that_reads_and_the_one_that_writes():
    found = by_pairs(with_pairs(two()))
    assert [(h.address, h.text, h.kind, h.by) for h in found] == [(GET, "map", READS, FILLS), (SET, "map", WRITES, FILLS)]
    names, left = lines(found, {FILLS: "mBox"}, {})
    assert [(n.identifier, n.kind) for n in names] == [("mBox_get_map", "game"), ("mBox_set_map", "game")] and not left
    assert "the text at 08C10000, an attribute that 08804200 registers for mBox: the function that reads it" in names[0].evidence


def test_a_method_may_be_registered_with_its_pair():
    code = [*give(2, PAIR_OF_GET), load(2, 2), *give(5, 0x08C10010), at_the_stack(6, 0x10), jal(ANOTHER), keep(2, 0x10)]
    found = by_pairs(with_pairs(code))
    assert [(h.address, h.text, h.kind) for h in found] == [(GET, "delete", METHOD)]


def test_what_the_one_that_enlists_a_class_registers_with_a_pair_loads_a_property():
    code = [*give(2, PAIR_OF_GET), load(2, 2), *give(5, 0x08C10020), at_the_stack(6, 0x10), jal(ANOTHER), keep(2, 0x10)]
    (one,) = by_pairs(with_pairs(code), enlist={FILLS})
    assert one.kind == LOADS
    names, _ = lines([one], {FILLS: "mBox"}, {})
    assert [n.identifier for n in names] == ["mBox_load_RearSpringRate"]
    assert "a property that 08804200 registers for mBox: the function that loads it" in names[0].evidence


@pytest.mark.parametrize("code", [
    [at_the_stack(6, 0xB8), *give(5, 0x08C10000), jal(ANOTHER), NOP],  # nobody put a pair there
    [*two()[:-3], keep(16, 0xB8), jal(ANOTHER), keep(9, 0xB4)],  # something else was put over it
    [*give(5, 0x08C10000), *give(2, PAIR_OF_GET), at_the_stack(6, 0xB8), jal(ANOTHER), load(2, 2)],  # it is in a register and not there
    two(0x08C10030),  # no text
])
def test_a_pair_that_the_code_does_not_say_is_left_out(code):
    assert by_pairs(with_pairs(code)) == []


def test_what_an_earlier_call_got_is_not_of_the_next_one():
    again = [*give(5, 0x08C10010), at_the_stack(6, 0xB8), jal(ANOTHER), NOP]
    assert [h.text for h in by_pairs(with_pairs(two(), again))] == ["map", "map"]


def test_a_name_of_the_game_is_better_than_the_one_of_a_model_and_than_no_other():
    names = [Name(GET, "get_map", "mBox", "game", "the text"), Name(SET, "set_map", "mBox", "game", "the text"), Name(FILLS, "fill_class", "mBox", "ours", "a place")]
    table = {GET: Name(GET, "get_bits", "-", "ours", "counts bits (read by a model; sure)"), SET: Name(SET, "keep", "mBox", "ours", "place 08"),
             FILLS: Name(FILLS, "fill", "-", "ours", "fills (read by a model; sure)")}
    assert newer(names, table) == {GET: names[0]}
    assert newer(names, {}) == {n.address: n for n in names}


def test_the_class_is_the_one_that_the_function_fills():
    names, left = lines([handler(1, "map", 50)], {50: "mWidget"}, {})
    assert names == [Name(1, "map", "mWidget", "game", "the text at 08C10000, an attribute that 00000032 registers for mWidget")] and not left


def test_what_is_registered_beside_functions_of_one_owner_is_of_that_owner():
    others = {7: "MRace::start"}
    names, left = lines([handler(7, "start", 60, METHOD), handler(1, "map", 60)], {}, others)
    assert [(n.owner, n.name) for n in names] == [("MRace", "map")] and not left


def test_the_name_of_an_initializer_is_no_class():
    names, left = lines([handler(7, "start", 60, METHOD), handler(1, "map", 60)], {}, {7: "adhoc_init_04B808::start"})
    assert names == [] and [address for address, _ in left] == [1]


def test_the_class_of_a_part_is_the_one_of_the_function_that_calls_it():
    code = {FILLS: [jal(GET), NOP, JR, NOP], GET: [JR, NOP], SET: [jal(GET + 8), NOP, JR, NOP], GET + 8: [JR, NOP], CODE: [jal(GET + 8), NOP]}
    assert parts(program(code, {}), {FILLS: "MRace", SET: "MCar", CODE: "MRace"}, {GET, GET + 8}) == {GET: "MRace"}


def test_nothing_is_guessed():
    # no class at all, and one function that two classes register
    names, left = lines([handler(1, "map", 60), handler(2, "x", 50), handler(2, "x", 51)], {50: "mWidget", 51: "mFace"}, {})
    assert names == [] and [address for address, _ in left] == [1, 2]


def test_the_first_text_is_the_name_and_the_other_is_told():
    (name,), _ = lines([handler(1, "last", 50), handler(1, "last_node", 50)], {50: "mWidget"}, {})
    assert name.name == "last" and name.evidence.endswith("; also last_node")


def test_two_functions_of_a_class_with_one_text_say_what_they_are():
    names, _ = lines([handler(1, "map", 50), handler(2, "map", 50, METHOD)], {50: "mWidget"}, {})
    assert [n.name for n in names] == ["map_attribute", "map_method"]


def test_the_old_tables_win():
    assert lines([handler(1, "map", 50)], {50: "mWidget"}, {1: "MOther::map"}) == ([], [])
    names, _ = lines([handler(1, "map", 50)], {50: "mWidget"}, {9: "mWidget::map"})
    assert [n.name for n in names] == ["map_attribute"]


def test_the_roles_of_a_class():
    record = (0x08D00000, "mWidget", 10, 11, 12, 13)
    names = roles([record], {"mWidget": 14}, {"mWidget": 15}, {})
    assert [(n.address, n.name, n.owner, n.kind) for n in names] == [
        (10, "enlist_class", "mWidget", "ours"), (11, "make_class", "mWidget", "ours"), (12, "fill_class", "mWidget", "ours"),
        (13, "forget_class", "mWidget", "ours"), (14, "the_class", "mWidget", "ours"), (15, "get_class", "mWidget", "ours")]
    assert roles([record], {}, {}, {11: "x"})[1].address == 12


def test_a_place_means_the_same_in_every_class_below_the_base():
    text = "# x\nhObject\t0\tdestroy\tputs the table back\nhObject\t8\tlength\tcounts\n"
    tables = {"hObject": {0: 1, 4: 2, 8: 3}, "mWidget": {0: 4, 4: 5, 8: 3}, "Other": {0: 6}}
    parents = {"hObject": "-", "mWidget": "hObject", "Other": "-"}
    names = place_names(read_places(text), tables, parents, {})
    assert [(n.address, n.symbol, n.kind) for n in names] == [(1, "hObject::destroy", "ours"), (3, "hObject::length", "ours"), (4, "mWidget::destroy", "ours")]
    assert names[2].evidence == "place 00 of the method table: puts the table back"
    assert [n.address for n in place_names(read_places(text), tables, parents, {1: "x"})] == [3, 4]


def test_a_function_in_two_places_or_of_two_children_has_no_name():
    places = read_places("hObject\t0\tdestroy\tx\nhObject\t4\tlength\ty\n")
    parents = {"hObject": "-", "mA": "hObject", "mB": "hObject"}
    assert place_names(places, {"mA": {0: 1, 4: 1}}, parents, {}) == []
    assert place_names(places, {"hObject": {0: 9}, "mA": {0: 1}, "mB": {0: 1}}, parents, {})[0].address == 9
    assert len(place_names(places, {"hObject": {0: 9}, "mA": {0: 1}, "mB": {0: 1}}, parents, {})) == 1


@pytest.mark.parametrize("line", ["hObject\t0\tdestroy", "hObject\t3\tdestroy\tx", "hObject\t0\tdestroy\t"])
def test_a_bad_line_of_the_places_is_refused(line):
    with pytest.raises(ValueError, match="line 1"):
        read_places(line + "\n")


def test_the_same_place_twice_is_refused():
    with pytest.raises(ValueError, match="line 2"):
        read_places("hObject\t0\tdestroy\tx\nhObject\t0\tlength\tx\n")


FREE, TABLE_A, TABLE_B = CODE + 0x800, 0x08CB0000, 0x08CB0100


def store(value: int, at: int = 4) -> list[int]:
    return [*give(3, value), 43 << 26 | at << 21 | 3 << 16]


def destructors_of(first: list[int], second: list[int], more: dict[int, int] | None = None) -> list:
    made = program({GET: first, SET: second, FREE: [JR, NOP]}, {})
    made = Program(made.start, made.words, {}, made.functions, made.text, {TABLE_A: GET, TABLE_A + 4: SET, **(more or {})})
    return [(n.address, n.symbol) for n in destructors(made, [TABLE_A, TABLE_B], {}, {FREE}, {})]


FREES = [*store(TABLE_A), 2 << 26 | FREE >> 2 & 0x3FFFFFF, NOP]


def test_the_first_two_places_that_put_their_own_table_destroy():
    assert destructors_of([*store(TABLE_A), JR, NOP], FREES) == [(GET, "Class_08CB0000::destroy"), (SET, "Class_08CB0000::destroy_and_free")]


def test_the_object_can_be_in_another_register():
    assert destructors_of([move(16, 4), *store(TABLE_A, 16), JR, NOP], FREES)[0][0] == GET


@pytest.mark.parametrize("first", [
    [*store(TABLE_B), JR, NOP],  # the table of the parent: the compiler took the own one out
    [move(4, 5), *store(TABLE_A), JR, NOP],  # another object
    [JR, NOP],
    [jal(FREE), NOP, *store(TABLE_A), JR, NOP],  # what a0 holds after a call is not the object
])
def test_what_does_not_put_its_own_table_first_has_no_name(first):
    assert destructors_of(first, FREES) == [(SET, "Class_08CB0000::destroy_and_free")]


def test_one_that_frees_nothing_or_is_in_two_tables_has_no_name():
    own = [*store(TABLE_A), JR, NOP]
    assert destructors_of(own, own) == [(GET, "Class_08CB0000::destroy")]
    assert destructors_of(own, FREES, {TABLE_B: GET}) == [(SET, "Class_08CB0000::destroy_and_free")]
