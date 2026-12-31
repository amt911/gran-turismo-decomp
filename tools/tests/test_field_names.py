"""Tests for tools/field_names.py: the words that the game gives to the fields of its classes."""

import pytest

from tools.field_names import Said, class_words, field_lines, model_lines, places_of, renames, said, struct_at, struct_classes, touched
from tools.names import Name
from tools.types import Class, Field, Types


def of(kind, word="visible", owner="mWidget"):
    return Said(owner, word, kind)


def test_the_word_and_what_the_function_does_come_from_the_table_of_names():
    text = "the text at 08C10000, an attribute that 08804200 registers for mWidget: the function that {} it"
    names = {1: Name(1, "get_visible", "mWidget", "game", text.format("reads")), 2: Name(2, "set_visible_2", "mWidget", "game", text.format("writes")),
             3: Name(3, "visible", "mWidget", "game", "the text at 08C10000, an attribute that 08804200 registers for mWidget"), 4: Name(4, "get_x", "mWidget", "ours", "it reads x"),
             5: Name(5, "load_visible", "mWidget", "game", "the text at 08C10000, a property that 08804200 registers for mWidget: the function that loads it; also seen")}
    assert said(names) == {1: of("get"), 2: of("set"), 5: of("load")}


@pytest.mark.parametrize(("kind", "head", "body", "field"), [
    ("get", "Ptr<mWidget> self", "return self->f80;", "f80"),
    ("get", "Ptr<mWidget> self", "return self->f80 != 0u ? 1u : 0u;", "f80"),
    ("get", "Ptr<mWidget> self", "const u32 value = self->f80; return value;", "f80"),
    ("get", "Ptr<mWidget> self", "if (self->f10 == 0u) return 0u; return self->f80;", "f80"),
    ("get", "u32 self", "return self + 204u;", "fCC"),
    ("set", "Ptr<mWidget> self, float value", "self->f80 = value;", "f80"),
    ("set", "Ptr<mWidget> self, u32 value", "self->f80 = value != 0u ? 1u : 0u; self->fE0 = 1u;", "f80"),
    ("load", "Ptr<mWidget> self, u32 stream", "const u32 value = read_property(game, stream, 5u); self->f80 = value;", "f80"),
    ("get", "Ptr<mWidget> self", "return self->f80->f30;", None),  # a field of a part
    ("get", "Ptr<mWidget> self", "return (self->fE0 >> 4u) & 15u;", None),  # a flag in a word
    ("get", "Ptr<mWidget> self", "const u32 flags = self->fE0; return (flags & 8u) != 0u;", None),
    ("get", "Ptr<mWidget> self", "return self->f80 + self->f84;", None),
    ("get", "Ptr<mWidget> self", "return 1u;", None),
    ("get", "Ptr<mWidget> self", "return other(game, self->f80);", None),  # what another function makes of it
    ("set", "Ptr<mWidget> self, u32 value", "self->fE0 = (self->fE0 & ~8u) | value;", None),
    ("set", "Ptr<mWidget> self, u32 value", "self->fE0 = 1u; keep(game, self, value);", None),  # it does not go there
    ("set", "Ptr<mWidget> self, u32 value", "self->f80 = value; self->f84 = value;", None),
    ("set", "Ptr<mWidget> self, u32 value", "self->f80->f30 = value;", None),
    ("set", "Ptr<mWidget> self, u32 name", "const u32 found = look_up(game, name); self->f80 = found;", None),  # what it finds with the value, not the value
    ("set", "Ptr<mWidget> self, float value", "self->f80 = std::bit_cast<u32>(value);", "f80"),
    ("set", "Ptr<mWidget> self, u32 value", "self->f80 = static_cast<u16>(value);", "f80"),
    ("load", "Ptr<mWidget> self, u32 stream", "self->f80 = 3u;", None)])
def test_the_field_that_a_function_reads_or_writes(kind, head, body, field):
    assert touched(kind, f"(Game &game, {head})", body) == field


A, B, C = 0x08804010, 0x08804020, 0x08804030
PARENTS = {"mWidget": "mNode", "mNode": "-", "mBox": "mWidget"}


def test_a_field_gets_the_word_and_who_says_it():
    words, left = class_words({A: of("get"), B: of("set")}, {A: 0x80, B: 0x80})
    assert words == {("mWidget", 0x80): ("visible", "the attribute of mWidget that 08804010 reads and 08804020 writes (config/names.tsv)")} and not left


@pytest.mark.parametrize(("other", "place", "why"), [
    (of("set", "shown"), 0x80, "mWidget 0x80: visible, shown"),
    (of("set"), 0x84, "mWidget: visible is at 0x80, 0x84"),
    (of("get", "default", "mBox"), 0x90, "mBox 0x90: default is a word of C++")])
def test_two_words_or_two_places_or_a_word_of_the_language_give_nothing(other, place, why):
    words, left = class_words({A: of("get"), B: other}, {A: 0x80, B: place})
    assert left == [why] and ("mBox", 0x90) not in words and len(words) == (other.owner == "mBox")


def test_what_starts_with_its_x_is_the_x():
    words, left = class_words({A: of("load", "scale"), B: of("get", "scale_x")}, {A: 0xB4, B: 0xB4})
    assert [word for word, _ in words.values()] == ["scale_x"] and not left


WORDS = {("mWidget", 0x80): ("visible", "why"), ("mBox", 0x90): ("gap", "because")}


def test_every_struct_of_the_class_and_of_its_children_gets_the_word():
    structs = {"mWidget": ("mWidget", A), "mBox": ("mBox", B), "Object_1": ("mWidget", C), "mNode": ("mNode", 0x40)}
    has = {"mWidget": {0x80: "f80", 0x90: "f90"}, "mBox": {0x80: "f80", 0x90: "f90"}, "Object_1": {0x84: "f84"}, "mNode": {0x80: "f80"}}
    lines, left = field_lines(WORDS, structs, has, PARENTS)
    assert lines == ["field\t08804020.0\t0x80\tvisible\twhy", "field\t08804020.0\t0x90\tgap\tbecause", "field\t08804010.0\t0x80\tvisible\twhy"] and not left


def test_the_word_of_the_child_wins_and_a_name_that_is_there_stays():
    words = WORDS | {("mBox", 0x80): ("shown", "the child")}
    assert field_lines(words, {"mBox": ("mBox", B)}, {"mBox": {0x80: "f80"}}, PARENTS)[0] == ["field\t08804020.0\t0x80\tshown\tthe child"]
    assert field_lines(words, {"mBox": ("mBox", B)}, {"mBox": {0x80: "lit"}}, PARENTS) == ([], [])
    assert field_lines(words, {"mBox": ("mBox", B)}, {"mBox": {0x80: "f80", 0x84: "shown"}}, PARENTS) == ([], ["mBox 0x80: it has a shown already"])


def test_the_class_of_a_struct_is_the_one_of_all_who_receive_it():
    types = {(A, 0): "Object_1", (B, 0): "Object_1", (C, 0): "Object_2", (C, 1): "Object_3", (0x40, 0): "Object_2"}
    assert struct_classes(types, {A: "mWidget", B: "mBox", C: "mWidget", 0x40: "hInt"}, PARENTS | {"hInt": "-"}) == {"Object_1": ("mWidget", A)}
    assert struct_classes({(A, 0): "Object_1", (B, 0): "Object_1"}, {A: "mWidget"}, PARENTS) == {"Object_1": ("mWidget", A)}
    shared = {(A, 0): "Object_1", (B, 1): "Object_1", (C, 0): "Object_1"}  # most of those who receive it are of nobody knows what: it may be any object
    assert struct_classes(shared, {A: "mWidget"}, PARENTS) == {}
    assert struct_classes({(A, 0): "mBox"}, {A: "mWidget"}, PARENTS) == {"mBox": ("mBox", A)}  # it has the name of its class


PLACES = {"Object_1": "08804010.0", "Object_2": "08804020.result"}
HAS = {"Object_1": {0x10: "f10", 0x14: "f14", 0x18: "count"}, "Object_2": {0x0: "f0"}, "Object_3": {0x0: "f0"}}


def test_what_a_model_says_of_a_field_is_a_line_with_its_reason():
    lines, left = model_lines([("Object_1", "f10", "capacity", "grow_list compares with it"), ("Object_2", "f0", "next", "the loops follow it")], PLACES, HAS)
    assert lines == ["field\t08804010.0\t0x10\tcapacity\tread by a model: grow_list compares with it", "field\t08804020.result\t0x0\tnext\tread by a model: the loops follow it"]
    assert not left


@pytest.mark.parametrize(("rows", "why"), [
    ([("Object_1", "f10", "size", ""), ("Object_1", "f14", "size", "")], "two fields with one name"),
    ([("Object_1", "f10", "count", "")], "it has a field with that name"),
    ([("Object_1", "f10", "default", "")], "a word of C++"),
    ([("Object_1", "f10", "errno", "")], "a word of C++"),
    ([("Object_1", "f10", "value", "")], "says nothing"),
    ([("Object_1", "f10", "second_word", "")], "says nothing"),
    ([("Object_1", "f10", "Speed", "")], "no name"),
    ([("Object_1", "f10", "f14", "")], "no name"),
    ([("Object_1", "f1C", "speed", "")], "no such field now"),
    ([("Object_3", "f0", "speed", "")], "no function has a pointer to it"),
    ([("Object_9", "f0", "speed", "")], "no such field now")])
def test_what_gives_no_name(rows, why):
    lines, left = model_lines(rows, PLACES, HAS)
    assert not lines and left == {why: len(rows)}


def test_where_the_compiler_misses_a_field_its_new_name_goes():
    text = "a = self->f80;\nb = self->f80 + part.f80;\n"
    said_by_clang = ("src/x.cpp:1:11: error: no member named 'f80' in 'gt::game::mWidget'\n"
                     "src/x.cpp:2:11: error: no member named 'f80' in 'gt::game::mWidget_at<0>'; did you mean 'f8'?\nsrc/x.cpp:2:24: error: no member named 'f80' in 'gt::game::mBox'\n")
    assert renames({"src/x.cpp": text}, said_by_clang, {("mWidget", "f80"): "visible"}) == {"src/x.cpp": "a = self->visible;\nb = self->visible + part.f80;\n"}


def test_what_is_not_there_is_an_error():
    with pytest.raises(ValueError, match="x.cpp:1:3"):
        renames({"x.cpp": "a = self->f80;\n"}, "x.cpp:1:3: error: no member named 'f80' in 'gt::game::mWidget'\n", {("mWidget", "f80"): "visible"})


def seen_types():
    classes = {name: Class(name, 8, {at: Field(at, kind, f"f{at:X}") for at, kind in fields.items()}) for name, fields in {
        "Taken": {0: "*Inside", 4: "u32"}, "Given": {0: "u32"}, "Held": {4: "*Inside_4"}, "Inside": {0: "u32", 4: "*Taken"}, "Inside_4": {0: "u32"}, "Alone": {0: "u32"}}.items()}
    return Types(classes=classes, parameters={(0x08804010, 1): "Taken", (0x08804020, 0): "Taken"}, results={0x08804030: "Given"},
                 lives={(0x08804040, "holder"): {0: "Held", 1: "Alone"}, (0x08804040, "taken"): {0: "Taken"}, (0x08804040, "two"): {0: None, 1: "Alone"}, (0x08804040, "in@8"): {0: "Alone"},
                        (0x08804040, "later"): {1: "Alone"}})


def test_a_struct_is_reached_by_a_parameter_a_result_a_variable_or_a_field_of_another():
    """A variable stands for the first object that it holds: a line by hand means that one."""
    places = places_of(seen_types())
    assert places == {"Taken": "08804020.0", "Given": "08804030.result", "Held": "08804040.holder", "Inside": "08804020.0->0x0", "Inside_4": "08804040.holder->0x4"}
    assert {struct_at(seen_types(), of) for of in places.values()} == set(places)


def test_a_place_that_leads_nowhere_has_no_struct():
    assert [struct_at(seen_types(), of) for of in ("08804010.0", "08804040.two", "08804040.later", "08804040.gone", "08804020.0->0x4", "08804020.0->0x8", "08804099.result")] == [None] * 7
