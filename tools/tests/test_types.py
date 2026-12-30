import struct
import subprocess
import tracemalloc

import pytest

import tools.types as types_tool
from tools.equiv.tables import Rodata
from tools.progress import LOAD_BASE
from tools.types import Hand, load_types, method_tables, one_declaration_each, parse_hand, read_functions, solve, write_table, with_methods


def function(address, parameters, body, kind="Void", name=None):
    listed = "".join(f", {p}" if " " in p else f", u32 {p}" for p in parameters)
    return f"GT_FUNCTION(0x{address:08X}u, {name or f'func_{address:08X}'}, {kind}, (Game &game{listed})) {{\n{body}\n}}\n\n"


def types(*functions, tables=(), hand="", seen=()):
    return solve({"src/a.cpp": "".join(functions)}, dict(tables), parse_hand(hand), dict(seen))


def kinds(result, name):
    return {offset: field.kind for offset, field in result.classes[name].fields.items()}


A, B, C, D = 0x08940000, 0x08940100, 0x08940200, 0x08940300
TABLE = 0x08CC0000


def test_a_field_through_a_parameter():
    t = types(function(A, ["self"], "put_float(game, self + 0x14u, 1.0f); put8(game, self + 0xAu, 1u); const u32 x = word(game, self);"))
    name = t.parameter(A, 0)
    assert kinds(t, name) == {0: "u32", 0xA: "u8", 0x14: "float"}
    assert t.classes[name].bytes == 0x18
    assert name == "Object_08940000"
    assert t.classes[name].fields[0x14].name == "f14"


def test_a_number_is_no_pointer():
    t = types(function(A, ["self", "index"], "put(game, self + 4u, index);"))
    assert t.parameter(A, 1) is None


def test_the_same_object_in_the_caller_and_the_function_it_calls():
    t = types(function(A, ["self"], "put(game, self + 4u, 1u); func_08940100(game, self);"), function(B, ["a0"], "put_float(game, a0 + 8u, 1.0f);"))
    assert t.parameter(A, 0) == t.parameter(B, 0)
    assert kinds(t, t.parameter(B, 0)) == {4: "u32", 8: "float"}


def test_an_object_that_another_function_returns():
    t = types(function(A, ["self"], "const u32 wheel = func_08940100(game, self);\nput_float(game, wheel + 8u, 1.0f);"),
              function(B, ["self"], "return word(game, self + 4u);", "Word"))
    assert kinds(t, t.returned(B)) == {8: "float"}
    assert t.local(A, "wheel") == t.returned(B)
    assert kinds(t, t.parameter(B, 0)) == {4: "*" + t.returned(B)}


def test_a_pointer_field_and_one_read_in_place():
    t = types(function(A, ["self"], "const u32 state = word(game, self + 8u);\nput(game, state + 4u, 1u);\nput_float(game, word(game, self + 8u) + 0x10u, 1.0f);"))
    state = t.local(A, "state")
    assert kinds(t, t.parameter(A, 0)) == {8: f"*{state}"}
    assert kinds(t, state) == {4: "u32", 0x10: "float"}


def test_a_list_points_to_its_own_class():
    t = types(function(A, ["node"], "for (u32 at = node; at != 0u; at = word(game, at + 4u)) put(game, at + 8u, 1u);"))
    name = t.parameter(A, 0)
    assert kinds(t, name) == {4: f"*{name}", 8: "u32"}


def test_a_parameter_used_for_something_else_afterwards_is_two_pointers():
    t = types(function(A, ["self"], "put(game, self + 4u, 1u);\nself = word(game, self + 8u);\nput_float(game, self + 0x20u, 1.0f);"))
    name = t.parameter(A, 0)
    assert set(kinds(t, name)) == {4, 8}
    assert t.local(A, "self") is None  # two classes: the rewrite leaves it alone


def test_a_struct_inside_another():
    t = types(function(A, ["self"], "put(game, self + 4u, 1u); func_08940100(game, self + 0x20u);"), function(B, ["part"], "put_float(game, part + 8u, 1.0f);"))
    part = t.parameter(B, 0)
    assert part != t.parameter(A, 0)
    assert kinds(t, t.parameter(A, 0)) == {4: "u32", 0x20: part}
    assert t.classes[t.parameter(A, 0)].bytes == 0x2C


def test_an_access_inside_the_part_belongs_to_the_part():
    t = types(function(A, ["self"], "put_float(game, self + 0x28u, 1.0f); put(game, self + 0x24u, 1u); func_08940100(game, self + 0x20u);"),
              function(B, ["part"], "put_float(game, part + 8u, 1.0f);"))
    assert kinds(t, t.parameter(A, 0)) == {0x20: t.parameter(B, 0)}
    assert kinds(t, t.parameter(B, 0)) == {4: "u32", 8: "float"}
    assert t.path(t.parameter(A, 0), 0x28) == ("f20.f8", "float")
    assert t.path(t.parameter(A, 0), 0x20) is None


def test_an_array_with_a_variable_index():
    t = types(function(A, ["self"], "for (u32 i = 0u; i < 3u; ++i) put8(game, self + 0x10u + i, 1u);\nput_float(game, self + 0x20u + 4u * i, 1.0f);\nput(game, self + 0x28u, 1u);"))
    assert kinds(t, t.parameter(A, 0)) == {0x10: "u8[3]", 0x20: "float[2]", 0x28: "u32"}
    assert t.path(t.parameter(A, 0), 0x12) == ("f10[2]", "u8")


def test_an_object_that_a_lambda_finds():
    t = types(function(A, ["self"], "const auto wheel_of = [&](u32 index) { return word(game, self + 8u) + index * 0x30u; };\nfor (u32 i = 0u; i < 4u; ++i) {\n"
                                    "const u32 wheel = wheel_of(i);\nput_float(game, wheel + 4u, 1.0f);\nput(game, wheel_of(0u) + 8u, 0u);\n}"))
    assert kinds(t, t.local(A, "wheel")) == {4: "float", 8: "u32"}


def test_an_array_of_objects():
    t = types(function(A, ["self"], "for (u32 i = 0u; i < 4u; ++i) {\nconst u32 lane = self + 0x40u + i * 0x30u;\nput_float(game, lane + 8u, 1.0f);\n}"))
    lane = t.local(A, "lane")
    assert kinds(t, t.parameter(A, 0)) == {0x40: f"{lane}[4]"}
    assert t.classes[lane].bytes == 0x30


CALLS = "".join(function(0x08941000 + 16 * i, ["self"], f"put(game, self + {0x20 + 4 * i}u, 1u); func_08940100(game, self);") for i in range(12))


def test_a_parameter_that_takes_any_object_does_not_join_them():
    t = types(CALLS, function(B, ["out"], "put(game, out + 4u, 0u);"))
    assert len({t.parameter(0x08941000 + 16 * i, 0) for i in range(12)}) == 12
    assert t.any(B, 0) and not t.any(0x08941000, 0)


def test_objects_that_share_fields_are_one_although_they_only_meet_in_a_small_function():
    callers = "".join(function(0x08941000 + 16 * i, ["self"], f"put_float(game, self + 0x20u, 1.0f); put(game, self + 0x24u, 1u); put8(game, self + 0x28u, 1u); put(game, self + {0x2C + 4 * i}u, 1u); func_08940100(game, self);")
                      for i in range(4))
    small = function(B, ["out"], "put(game, out + 4u, 0u);")
    t = types(callers, small)
    assert not t.generic and len({t.parameter(0x08941000 + 16 * i, 0) for i in range(4)}) == 1
    t = types(callers.replace("put8(game, self + 0x28u, 1u); ", ""), small)  # two fields are not enough
    assert t.generic == {(B, 0)} and len({t.parameter(0x08941000 + 16 * i, 0) for i in range(4)}) == 4


def test_a_function_that_knows_enough_of_its_object_takes_that_class():
    callers = "".join(function(0x08941000 + 16 * i, ["self"], f"put(game, self + {0x2C + 4 * i}u, 1u); func_08940100(game, self);") for i in range(4))
    t = types(callers, function(B, ["out"], "put(game, out + 0x10u, 0u);"))
    assert not t.generic and len({t.parameter(0x08941000 + 16 * i, 0) for i in range(4)}) == 1


def test_what_an_allocator_gives_is_not_one_class():
    make = function(B, ["size"], "return word(game, 0x08D00000u + size);", kind="Word")
    users = "".join(function(0x08941000 + 16 * i, [], f"const u32 made = func_08940100(game, 0x40u); put(game, made + {8 + 4 * i}u, 1u); func_{0x08942000 + 16 * i:08X}(game, made);") +
                    function(0x08942000 + 16 * i, ["self"], f"put_float(game, self + {0x20 + 4 * i}u, 1.0f);") for i in range(3))
    t = types(make, users)
    assert [kinds(t, t.parameter(0x08942000 + 16 * i, 0)) for i in range(3)] == [{8 + 4 * i: "u32", 0x20 + 4 * i: "float"} for i in range(3)]


def test_objects_of_two_tables_are_never_joined():
    code = [function(A, ["self"], f"put(game, self, 0x{TABLE:08X}u); put(game, self + 4u, 1u); func_{C:08X}(game, self);"),
            function(B, ["self"], f"put(game, self, 0x{TABLE + 0x40:08X}u); put(game, self + 4u, 1u); func_{C:08X}(game, self);"),
            function(C, ["self"], "put(game, self + 0x20u, 1u); put(game, self + 0x24u, 1u); put(game, self + 0x28u, 1u);")]
    t = types(*code, tables={TABLE: [D], TABLE + 0x40: [D + 0x100]})
    assert len({t.parameter(A, 0), t.parameter(B, 0), t.parameter(C, 0)}) == 3
    assert t.report == [f"{C:08X}.0 takes any object: it gets objects of 2 tables"]


def test_two_structs_never_share_a_name():
    t = types(function(A, [], "u32 one = word(game, 0x08D00000u); put(game, one + 4u, 1u); one = word(game, 0x08D00004u); put_float(game, one + 0x20u, 1.0f);"))
    assert sorted(tuple(c.fields) for c in t.classes.values()) == [(4,), (0x20,)]


def test_three_floats_are_a_vector_and_so_is_the_part_that_goes_to_it():
    t = types(function(A, ["self"], "put(game, self + 4u, 1u); func_08940100(game, self + 0x20u); put(game, self + 0x24u, 0u);"),
              function(B, ["out"], "put_float(game, out, 1.0f); put_float(game, out + 4u, 1.0f); put_float(game, out + 8u, 1.0f);"),
              function(C, ["out"], "put(game, out, 0u); put_float(game, out + 4u, 1.0f); put_float(game, out + 8u, 1.0f); put_float(game, out + 0xCu, 1.0f);"))
    assert t.parameter(B, 0) == "Vector3" and t.parameter(C, 0) == "Vector4"
    assert kinds(t, t.parameter(A, 0)) == {4: "u32", 0x20: "Vector3"}
    assert t.path(t.parameter(A, 0), 0x24) == ("f20.y", "float")


def test_a_pointer_to_one_number_or_to_a_list_of_them_needs_no_struct():
    t = types(function(A, ["self", "speed", "text"], "put_float(game, speed, 1.0f); put(game, self + 4u, 1u); func_08940100(game, self + 0x20u);\n"
                                                    "for (u32 i = 0u; i != 9u; ++i) put8(game, text + i, 0u);\nput(game, self + 0x30u, text);"),
              function(B, ["out"], "put_float(game, out, 1.0f);"))
    assert t.parameter(A, 1) == "float" and t.parameter(A, 2) == "u8" and t.parameter(B, 0) == "float"
    assert kinds(t, t.parameter(A, 0)) == {4: "u32", 0x20: "float", 0x30: "*u8"}
    assert set(t.classes) == {t.parameter(A, 0)}


def test_the_element_of_an_array_whatever_the_order_of_the_terms():
    for text in ("state + i * 0x30u + 0x40u", "(state + 0x40u) + 48u * i", "state + (0x40u + i * 0x30u)", "state + 0x40u + static_cast<u32>(i) * 0x30u"):
        t = types(function(A, ["self"], f"const u32 state = word(game, self + 4u);\nconst u32 lane = {text};\nput_float(game, lane + 8u, 1.0f);"))
        assert kinds(t, t.local(A, "state")) == {0x40: t.local(A, "lane") + "[1]"}, text


def test_the_methods_of_a_table_share_the_object():
    first, second, both = function(A, ["self"], "put(game, self + 4u, 1u);"), function(B, ["self"], "put(game, self + 8u, 1u);"), function(C, ["self"], "put(game, self + 0xCu, 1u);")
    other = function(D, ["self"], "put(game, self + 0x10u, 1u);")
    t = types(first, second, both, other, tables={0x08C90000: [A, B, C], 0x08C90040: [C, D]})
    assert t.parameter(A, 0) == t.parameter(B, 0) != t.parameter(C, 0) != t.parameter(D, 0)
    assert "a method of 2 tables" in "\n".join(t.report)


def test_a_constructor_makes_an_object_of_its_table():
    t = types(function(A, ["self"], "put(game, self, 0x08C90000u);"), function(B, ["self"], "put(game, self + 8u, 1u);"), tables={0x08C90000: [B]})
    assert t.parameter(A, 0) == t.parameter(B, 0)


def test_two_widths_at_one_offset_take_the_usual_one_and_are_reported():
    t = types(function(A, ["self"], "put(game, self + 4u, 1u); put(game, self + 4u, 2u); const u32 x = u8_at(game, self + 4u);"))
    assert kinds(t, t.parameter(A, 0)) == {4: "u32"}
    assert any("Object_08940000 +0x4: two widths" in line for line in t.report)


def test_a_float_also_moved_as_a_word_is_a_float():
    t = types(function(A, ["self"], "put(game, self + 4u, 0u); const u32 x = word(game, self + 4u); put_float(game, self + 4u, 1.0f);"))
    assert kinds(t, t.parameter(A, 0)) == {4: "float"} and not t.report


def test_a_field_that_overlaps_another_is_reported():
    t = types(function(A, ["self"], "put(game, self + 4u, 1u); put(game, self + 4u, 1u); put16(game, self + 6u, 1u);"))
    assert kinds(t, t.parameter(A, 0)) == {4: "u32"}
    assert any("+0x6 is inside +0x4" in line for line in t.report)


def test_a_pointer_that_walks_several_arrays_at_once_is_no_object():
    t = types(function(A, ["self"], "for (u32 i = 0u; i < 4u; ++i) {\nconst u32 row = self + i * 4u;\nput_float(game, row + 0x10u, 1.0f);\nput(game, row + 0x20u, 1u);\n}"))
    assert kinds(t, t.parameter(A, 0)) == {0x10: "float[4]", 0x20: "u32[4]"}
    assert t.local(A, "row") is None


VECTOR = function(B, ["v"], "put_float(game, v, 1.0f); put_float(game, v + 4u, 1.0f); put_float(game, v + 8u, 1.0f);")
FLOAT = function(C, ["out"], "put_float(game, out, 1.0f);")


def test_objects_are_not_joined_by_a_vector_they_have_inside():
    t = types(function(A, ["self"], "put(game, self + 0x10u, 1u); func_08940100(game, self);"), function(D, ["other"], "put_float(game, other + 0x10u, 1.0f); func_08940100(game, other); func_08940100(game, other + 0x20u);"), VECTOR)
    assert t.parameter(A, 0) != t.parameter(D, 0) and t.parameter(B, 0) == "Vector3"
    assert kinds(t, t.parameter(A, 0)) == {0: "Vector3", 0x10: "u32"} and kinds(t, t.parameter(D, 0)) == {0: "Vector3", 0x10: "float", 0x20: "Vector3"}


def test_a_list_of_numbers_that_is_kept_as_a_pointer_is_not_the_object_it_starts():
    t = types(function(A, ["self"], "put_float(game, self + 0x10u, 1.0f); put(game, self + 0x14u, 1u); func_08940100(game, self + 0x20u, self);"),
              function(B, ["curve", "list"], "put(game, curve + 4u, list);"),
              function(C, ["curve"], "for (u32 i = 0u; i < u8_at(game, curve); ++i) put_float(game, word(game, curve + 4u) + i * 4u, 1.0f);"),
              function(D, ["owner"], "func_08940200(game, owner + 0x40u); func_08940100(game, owner + 0x40u, owner + 0x80u);"))
    curve = t.parameter(B, 0)
    assert kinds(t, curve) == {0: "u8", 4: "*float"} and t.parameter(B, 1) == "float"
    assert kinds(t, t.parameter(A, 0)) == {0: "float", 0x10: "float", 0x14: "u32", 0x20: curve}


def test_an_object_that_starts_with_a_small_one_is_not_the_small_one():
    small = function(B, ["curve"], "put8(game, curve, 1u); put(game, curve + 8u, 0u);")
    t = types(small, function(A, ["self"], "func_08940100(game, self + 0x20u); func_08940100(game, self + 0x2Cu);"),
              function(C, ["engine"], "func_08940100(game, engine); put_float(game, engine + 0x40u, 1.0f);"),
              function(D, ["curve"], "func_08940100(game, curve);"))
    curve = t.parameter(B, 0)
    assert curve == t.parameter(D, 0) and kinds(t, curve) == {0: "u8", 8: "u32"}
    assert kinds(t, t.parameter(C, 0)) == {0: curve, 0x40: "float"}
    assert kinds(t, t.parameter(A, 0)) == {0x20: curve, 0x2C: curve} and not t.report


def test_a_pointer_that_moves_along_stays_a_pointer_to_the_same():
    t = types(function(A, ["text"], "u32 at = text;\nwhile (u8_at(game, at) != 0u) {\nat = at + 1u;\n}\nat = at + 1u;\nput8(game, at, 1u);"))
    assert t.parameter(A, 0) == t.local(A, "at") == "u8" and not t.report


def test_a_struct_of_bytes_is_as_big_as_its_bytes():
    t = types(function(A, ["self"], "for (u32 i = 0u; i < 4u; ++i) {\nconst u32 entry = word(game, self + 4u) + (i << 1);\nput8(game, entry, 0u);\nput(game, self + 8u, s8_at(game, entry + 1u));\n}"))
    assert t.classes[t.local(A, "entry")].bytes == 2 and not t.report


def test_a_number_is_no_object():
    t = types(function(A, ["self"], "const u32 count = word(game, self + 4u);\nu32 next = count + 1u;\nput(game, self + 4u, next);"))
    assert kinds(t, t.parameter(A, 0)) == {4: "u32"} and len(t.classes) == 1 and not t.report


def test_a_named_element_belongs_to_the_array():
    use = function(B, ["axle"], "put_float(game, axle + 4u, 1.0f);")
    loop = "for (u32 i = 0u; i < 2u; ++i) {\nput_float(game, self + 0x60u + i * 0x18u + 8u, 1.0f);\n}\n"
    t = types(function(A, ["self"], loop + "func_08940100(game, self + 0x60u); func_08940100(game, self + 0x78u);"), use)
    assert kinds(t, t.parameter(A, 0)) == {0x60: t.parameter(B, 0) + "[2]"} and kinds(t, t.parameter(B, 0)) == {4: "float", 8: "float"}
    walk = "for (u32 i = 0u; i < 2u; ++i) func_08940100(game, self + 0x60u + i * 0x18u);\n"
    t = types(function(A, ["self"], walk + "func_08940100(game, self + 0x90u); put_float(game, self + 0x7Cu, 0.0f);"), use)
    assert kinds(t, t.parameter(A, 0)) == {0x60: t.parameter(B, 0) + "[3]"} and not t.report


def test_a_kind_by_hand_makes_room_for_what_follows():
    source = function(A, ["self", "n"], "for (u32 i = 0u; i < 10u; ++i) put_float(game, self + 8u + i * 4u, 1.0f);\nput(game, self + 0x40u, 1u);")
    t = types(source, hand="kind\t08940000.0\t0x8\tfloat[2]\tthe loop has a break after two\n")
    assert kinds(t, t.parameter(A, 0)) == {8: "float[2]", 0x40: "u32"}


def test_a_pointer_to_the_first_element_is_a_pointer_to_an_element():
    t = types(function(A, ["self"], "const u32 all = word(game, self + 4u);\nfor (u32 i = 0u; i < 4u; ++i) {\nconst u32 one = all + i * 0x38u;\nput_float(game, one + 8u, 1.0f);\nfunc_08940100(game, all);\n}"),
              function(B, ["all"], "for (u32 i = 0u; i < 4u; ++i) put(game, all + i * 0x38u + 0x10u, 0u);"))
    one = t.local(A, "one")
    assert t.local(A, "all") == t.parameter(B, 0) == one and kinds(t, one) == {8: "float", 0x10: "u32"}
    assert kinds(t, t.parameter(A, 0)) == {4: "*" + one} and t.classes[one].bytes == 0x38


def test_an_unnamed_element_takes_the_fields_that_are_used_by_name():
    t = types(function(A, ["self"], "for (u32 i = 0u; i < 2u; ++i) put(game, self + i * 0x20u + 0x10u, 0u);\nput_float(game, self + 0x14u, 1.0f);\nput_float(game, self + 0x34u, 1.0f);"))
    name = t.parameter(A, 0)
    assert kinds(t, name) == {0x10: name + "_10[2]"} and kinds(t, name + "_10") == {0: "u32", 4: "float"}


def test_an_array_is_as_long_as_the_loop_around_it():
    t = types(function(A, ["self"], "for (u32 i = 0u; i < 10u; ++i) put(game, self + 0x40u + i * 4u, 0u);\nfor (u32 i = 0u; i < 2u; ++i) put_float(game, self + 0x10u + i * 4u, 1.0f);"))
    assert kinds(t, t.parameter(A, 0)) == {0x10: "float[2]", 0x40: "u32[10]"}


def test_an_array_of_unknown_length_reaches_the_next_field():
    t = types(function(A, ["self", "i"], "const u32 wheel = self + 0x10u + i * 0x20u;\nput_float(game, wheel + 4u, 1.0f);\nput(game, self + 0x90u, 1u);"))
    assert kinds(t, t.parameter(A, 0)) == {0x10: t.local(A, "wheel") + "[4]", 0x90: "u32"}


def test_a_length_by_hand_takes_the_fields_inside():
    source = function(A, ["self", "i"], "const u32 wheel = self + 0x10u + i * 0x20u;\nput_float(game, wheel + 4u, 1.0f);\nput(game, self + 0x58u, 1u);\n"
                                        "put_float(game, self + 0xA0u, 1.0f);\nput_float(game, self + 0xA4u, 1.0f);")
    t = types(source, hand="kind\t08940000.0\t0x10\t[4]\tfour wheels\nkind\t08940000.0\t0xA0\tfloat[3]\ta position\n")
    assert kinds(t, t.parameter(A, 0)) == {0x10: t.local(A, "wheel") + "[4]", 0xA0: "float[3]"}
    assert kinds(t, t.local(A, "wheel")) == {4: "float", 8: "u32"} and t.path(t.parameter(A, 0), 0xA4) == ("fA0[1]", "float")


def test_a_pointer_that_steps_over_elements():
    t = types(function(A, ["self", "list", "bytes"], "u32 tyre = self + 0x40u;\nfor (s32 n = 0; n != 6; ++n, tyre += 0x28u) {\nput_float(game, tyre + 8u, 1.0f);\nfunc_08940100(game, tyre);\n}\n"
                                                     "for (s32 n = 0; n != 6; ++n) {\nput_float(game, list, 1.0f);\nlist += 4u;\n}\nput(game, bytes + 8u, 1u);\nbytes += n;\nput(game, bytes + 4u, 1u);"),
              function(B, ["tyre"], "put(game, tyre + 0x10u, 1u);"))
    tyre = t.parameter(B, 0)
    assert t.local(A, "tyre") == tyre and kinds(t, tyre) == {8: "float", 0x10: "u32"} and t.classes[tyre].bytes == 0x28
    assert t.parameter(A, 1) == "float" and t.parameter(A, 2) is None


def test_a_read_through_a_short_name_counts():
    t = types(function(A, ["self"], "const auto f = [&](u32 address) { return float_at(game, address); };\nif (f(self + 8u) < f(word(game, self + 4u) + 0x10u)) return;"))
    name = t.parameter(A, 0)
    assert kinds(t, name) == {4: f"*{name}_4", 8: "float"} and kinds(t, name + "_4") == {0x10: "float"}


def test_an_object_inside_each_element():
    curve = function(B, ["curve"], "put(game, curve + 4u, 1u);")
    t = types(function(A, ["self"], "u32 tyre = self + 0x40u;\nfor (s32 n = 0; n != 6; ++n, tyre += 0x28u) {\nput_float(game, tyre + 8u, 1.0f);\nfunc_08940100(game, tyre + 0x10u);\n}"), curve)
    assert kinds(t, t.local(A, "tyre")) == {8: "float", 0x10: t.parameter(B, 0)} and t.classes[t.parameter(B, 0)].bytes == 8
    t = types(function(A, ["self"], "for (u32 n = 0u; n != 6u; ++n) {\nconst u32 tyre = self + 0x40u + n * 0x28u;\nput_float(game, tyre + 8u, 1.0f);\nfunc_08940100(game, self + 0x50u + n * 0x28u);\n}"), curve)
    assert kinds(t, t.local(A, "tyre")) == {8: "float", 0x10: t.parameter(B, 0)} and t.classes[t.parameter(B, 0)].bytes == 8 and not t.report


def test_an_element_with_a_list_inside():
    t = types(function(A, ["tyre"], "for (s32 n = 0; n != 6; ++n) {\nput_float(game, tyre, 1.0f);\nfor (u32 i = 0u; i < 3u; ++i) put_float(game, tyre + 8u + i * 4u, 1.0f);\ntyre += 0x28u;\n}"))
    tyre = t.parameter(A, 0)
    assert kinds(t, tyre) == {0: "float", 8: "float[3]"} and t.classes[tyre].bytes == 0x28


def test_the_start_of_an_array_is_its_first_element():
    t = types(function(A, ["self"], "for (u32 n = 0u; n < 4u; ++n) {\nconst u32 wheel = self + 0x70u + n * 0x20u;\nput_float(game, wheel + 4u, 1.0f);\n}\nconst u32 first = self + 0x70u;\nput(game, first + 8u, 1u);\nconst u32 last = self + 0xD0u;"))
    assert t.local(A, "first") == t.local(A, "wheel") == t.local(A, "last") and kinds(t, t.local(A, "first")) == {4: "float", 8: "u32"}


def test_an_index_in_a_table_is_no_pointer():
    t = types(function(A, ["self", "kind"], "constexpr u32 kTable = 0x08CDE130u;\nput8(game, self, u8_at(game, kTable + kind));\nput8(game, self, u8_at(game, 0x08CDE130u + word(game, self + 4u)));"))
    assert t.parameter(A, 0) and t.parameter(A, 1) is None and kinds(t, t.parameter(A, 0)) == {0: "u8", 4: "u32"}


def test_a_parameter_of_a_lambda_is_a_variable_of_its_own():
    t = types(function(A, ["self", "base"], "const u32 state = word(game, self + 8u);\nput(game, base + 0x10u, 1u);\nconst auto low = [&](u32 base, u32 n) {\nreturn float_at(game, base + n * 4u) + u8_at(game, base + 0x30u);\n};\n"
                                              "put_float(game, self, low(state, 3u));"))
    car = t.classes[t.parameter(A, 0)]
    assert kinds(t, t.parameter(A, 1)) == {0x10: "u32"} and car.fields[8].kind == "*" + t.local(A, "state")
    assert kinds(t, t.local(A, "state")) == {0: "float[12]", 0x30: "u8"} and t.local(A, "base@low") == t.local(A, "state")
    t = types(function(A, ["self"], "const auto low = [&](u32 at) { put8(game, at, 1u); return u8_at(game, at + 2u); };\nput(game, 0x08CF0000u, low(entry_of(1u)));"))
    assert t.local(A, "at@low") == f"Object_{A:08X}_at_low"


def test_a_pointer_that_walks_over_an_array_of_the_object():
    t = types(function(A, ["self"], "for (u32 n = 0u; n < 4u; ++n) {\nconst u32 w = self + 0x70u + n * 0x20u;\nput_float(game, w + 0x14u, 1.0f);\n}\nu32 wheel = self + 0x70u;\n"
                                    "for (u32 k = 0u; k < 4u; ++k, wheel += 0x20u) put_float(game, wheel + 0x10u, 1.0f);"))
    assert t.local(A, "wheel") == t.local(A, "w") and kinds(t, t.local(A, "w")) == {0x10: "float", 0x14: "float"}


def test_an_array_has_at_least_two():
    t = types(function(A, ["self", "i"], "put_float(game, self + i * 4u + 0x10u, 1.0f);\nput_float(game, self + 0x14u, 2.0f);\nput_float(game, self + 0x18u, 2.0f);\n"
                                         "put_float(game, self + i * 4u + 0x20u, 1.0f);\nput_float(game, self + i * 4u + 0x24u, 1.0f);\nput(game, self + 0x30u, 1u);\nput_float(game, self + i * 4u + 0x34u, 1.0f);\nput(game, self + 0x38u, 1u);"))
    assert kinds(t, t.parameter(A, 0)) == {0x10: "float[2]", 0x18: "float", 0x20: "float[4]", 0x30: "u32", 0x34: "float[1]", 0x38: "u32"}


def test_each_life_of_a_variable_is_judged_alone():
    t = types(function(A, ["self"], "for (u32 i = 0u; i < 2u; ++i) {\nconst u32 axle = self + 0x60u + i * 0x20u;\nput_float(game, axle + 8u, 1.0f);\nput(game, axle + 0xCu, 1u);\n}\n"
                                    "for (u32 i = 0u; i < 2u; ++i) {\nconst u32 axle = self + i * 0x20u;\nput(game, axle + 0x70u, 1u);\n}"))
    element = t.classes[t.parameter(A, 0)].fields[0x60].kind.removesuffix("[2]")
    assert kinds(t, element) == {8: "float", 0xC: "u32", 0x10: "u32"} and t.lives[A, "axle"] == {0: element, 1: None}


def test_a_function_written_inside_a_return():
    t = types(function(A, ["self"], "return kept(game, self, [&](u32 made) { put(game, made + 4u, 1u); });", "Word"), function(B, ["self"], "put(game, self + 8u, 1u);"))
    assert kinds(t, t.parameter(B, 0)) == {8: "u32"}


def test_objects_that_contain_each_other():
    t = types(function(A, ["self"], "const u32 a = self + 4u;\nput(game, self + 8u, a);\nfunc_08940100(game, a + 4u);"), function(B, ["self"], "const u32 b = self + 4u;\nput(game, b, 1u);\nfunc_08940200(game, b + 4u);"),
              function(C, ["self"], "const u32 c = self + 4u;\nput(game, c, 1u);\nfunc_08940100(game, c + 4u);"))
    assert t.parameter(B, 0) is not None


def test_a_function_inside_another_that_takes_any_object():
    names = [f"a{i}" for i in range(12)]
    body = "const auto clear = [&](u32 at) { put(game, at + 4u, 0u); };\n" + "".join(f"put(game, {name} + {0x20 + 4 * i}u, 1u);\nclear({name});\n" for i, name in enumerate(names))
    t = types(function(A, names, body))
    assert len({t.parameter(A, i) for i in range(12)}) == 12 and not t.generic


@pytest.mark.parametrize("line, expected", [
    ("    const u32 a = word(game, self + 4u), b = next(game, 1u, 2u);", "    const u32 a = word(game, self + 4u);\n    const u32 b = next(game, 1u, 2u);"),
    ("    constexpr u32 a = 1u, b = 2u, c = 3u;  // why", "    constexpr u32 a = 1u;\n    constexpr u32 b = 2u;\n    constexpr u32 c = 3u;  // why"),
    ("    u32 a = 1u, b;", "    u32 a = 1u;\n    u32 b;"),
    ("    for (u32 i = 0u, j = 1u; i < j; ++i) {", None),
    ("    float a = 1.0f, b = 2.0f;", None),
    ("void f(Game &game,\n       u32 a, u32 b) {\n    next(a);\n}", None),
    ("void f(Game &game,\n       u32 a, u32 b)", None),
    ("    if (x) u32 a = 1u, b = 2u;", None),
])
def test_one_declaration_for_each_variable(line, expected):
    assert one_declaration_each(line) == (line if expected is None else expected)


def test_arrays_that_start_inside_another():
    loop = "for (u32 i = 0u; i < 5u; ++i) put_float(game, self + 0x58u + i * 4u, 1.0f);\n"
    t = types(function(A, ["self", "n"], loop + "put_float(game, self + n * 4u + 0x5Cu, 1.0f);\nput_float(game, self + n * 4u + 0x60u, 1.0f);\nput_float(game, self + 0x5Cu, 1.0f);\nput(game, self + 0x80u, 1u);"))
    assert kinds(t, t.parameter(A, 0)) == {0x58: "float[10]", 0x80: "u32"}


def test_a_counted_array_stays_as_long_as_counted():
    loop = "for (u32 i = 0u; i < 3u; ++i) put_float(game, self + 0x58u + i * 4u, 1.0f);\n"
    t = types(function(A, ["self"], loop + "put_float(game, self + 0x5Cu, 1.0f);\nput_float(game, self + 0x64u, 1.0f);\nput(game, self + 0x80u, 1u);"))
    assert kinds(t, t.parameter(A, 0)) == {0x58: "float[3]", 0x64: "float", 0x80: "u32"}


def test_a_pointer_to_a_number_takes_no_more_than_the_number():
    t = types(function(A, ["self", "i"], "put(game, self + 0x40u, 1u);\nconst u32 slot = self + 0x10u + i * 4u;\nput_float(game, slot, 1.0f);\nput_float(game, self + 0x14u, 2.0f);\nput(game, self + 0x18u, 1u);\n"
                                         "const u32 kind = self + 0x27u;\nput8(game, kind, 1u);\nput8(game, self + 0x28u, 1u);\nput8(game, self + 0x29u, 1u);\n"))
    assert kinds(t, t.parameter(A, 0)) == {0x10: "float[2]", 0x18: "u32", 0x27: "u8", 0x28: "u8", 0x29: "u8", 0x40: "u32"}


def test_elements_that_no_pointer_names_get_a_struct():
    t = types(function(A, ["self"], "for (u32 i = 0u; i < 4u; ++i) {\nput(game, self + i * 8u + 0x10u, 0u);\nput_float(game, self + i * 8u + 0x14u, 1.0f);\n}\nput(game, self + 0x30u, 1u);"))
    name = t.parameter(A, 0)
    assert kinds(t, name) == {0x10: name + "_10[4]", 0x30: "u32"} and kinds(t, name + "_10") == {0: "u32", 4: "float"}
    assert t.path(name, 0x1C) == ("f10[1].f4", "float") and not t.report


def test_each_number_of_a_vector_goes_to_a_function_that_writes_one():
    t = types(function(A, ["self", "v"], "func_08940200(game, v); func_08940200(game, v + 4u); func_08940100(game, v); func_08940100(game, word(game, self + 4u));"), VECTOR, FLOAT)
    assert t.parameter(C, 0) == "float" and t.parameter(A, 1) == "Vector3"
    assert kinds(t, t.parameter(A, 0)) == {4: "*Vector3"}


def test_a_helper_of_the_file_passes_the_object_on():
    helper = "namespace {\nfloat half(Game &game, u32 object) {\n    return float_at(game, object + 8u) * 0.5f;\n}\n}  // namespace\n"
    t = types(helper, function(A, ["self"], "put_float(game, self + 4u, half(game, self));"))
    assert kinds(t, t.parameter(A, 0)) == {4: "float", 8: "float"}


def test_a_helper_nobody_here_calls_says_nothing():
    helper = "namespace {\nvoid other(Game &game, u32 object) {\n    func_08940000(game, object);\n    put(game, object + 8u, 1u);\n}\n}  // namespace\n"
    t = types(helper, function(A, ["self"], "put(game, self + 4u, 1u);"))
    assert kinds(t, t.parameter(A, 0)) == {4: "u32"}


def test_the_stack_is_no_object():
    t = types(function(A, ["self"], "Frame frame(game, 0x10u);\nconst u32 at = frame.at(4u);\nput(game, at, 1u); put(game, frame.at(8u), word(game, self + 4u));"))
    assert t.local(A, "at") is None and kinds(t, t.parameter(A, 0)) == {4: "u32"}


HAND = """# comment
name\t08940000.0\tCar\tits string says so
field\t08940000.0\t0x14\tspeed\tthe HUD shows it
kind\t08940000.0\t0x18\tbe16\tswapped on read
size\t08940000.0\t0x40\tthe allocation asks for it
"""


def test_names_and_sizes_by_hand():
    t = types(function(A, ["self"], "put_float(game, self + 0x14u, 1.0f); put16(game, self + 0x18u, 1u);"), hand=HAND)
    assert t.parameter(A, 0) == "Car" and t.classes["Car"].bytes == 0x40
    assert t.classes["Car"].fields[0x14].name == "speed" and t.classes["Car"].fields[0x18].kind == "be16"


def test_a_class_has_a_name_and_a_size_and_the_others_stay_as_they_were():
    code = [function(A, ["self"], "put(game, self + 4u, 1u); func_08940100(game, self + 0x10u);"), function(B, ["part"], "put(game, part, 1u); put(game, part + 4u, 1u);"),
            function(C, ["other"], "put(game, other + 0x10u, 1u); func_08940100(game, other + 0x20u);")]
    before, t = types(*code), types(*code, hand="class\t08940200.0\taThing\t0x40\tthe game registers it\n")
    assert t.parameter(C, 0) == "aThing" and t.classes["aThing"].bytes == 0x40
    assert t.classes["aThing"].fields == before.classes["Object_08940200"].fields
    assert {n: c for n, c in t.classes.items() if n != "aThing"} == {n: c for n, c in before.classes.items() if n != "Object_08940200"}


def test_a_size_by_hand_can_be_less_than_what_was_computed_when_the_fields_fit():
    code = function(A, ["self"], "put(game, self + 0x14u, 1u);")
    line = "size\t08940000.0\t{}\tthe game registers it\n"
    assert types(code, hand=line.format("0x24") + line.format("0x18")).classes["Object_08940000"].bytes == 0x18
    with pytest.raises(ValueError, match="its fields already take 0x18"):
        types(code, hand=line.format("0x24") + line.format("0x14"))


def test_an_object_that_is_only_words_by_hand():
    code = [function(A, ["self"], "put(game, self, 1u); put(game, self + 4u, 1u); put(game, self + 8u, 2u);", "Word"),
            function(B, ["other"], "func_08940000(game, word(game, other + 0x10u)); func_08940000(game, other + 0x20u); put(game, other + 0x30u, 1u);")]
    assert types(*code).parameter(A, 0) != "u32"
    t = types(*code, hand="words\t08940000.0\tone word per object in the frames\n")
    other = t.classes[t.parameter(B, 0)]
    assert t.parameter(A, 0) == "u32" and len(t.classes) == 1
    assert other.fields[0x10].kind == "*u32" and other.fields[0x20].kind == "u32"


def test_a_size_by_hand_counts_a_struct_that_became_one_word_as_one_word():
    code = [function(A, ["self"], "put(game, self, 1u); put(game, self + 0xCu, 1u);"), function(B, ["other"], "func_08940000(game, other + 0x14u);")]
    t = types(*code, hand="words\t08940000.0\tone word per object\nsize\t08940100.0\t0x18\tthe game registers it\n")
    assert t.classes[t.parameter(B, 0)].bytes == 0x18


def test_the_words_of_an_object_that_is_no_struct_are_fields_of_what_it_was_in():
    code = [function(A, ["self"], "put(game, self, 1u); put(game, self + 4u, 1u); put(game, self + 8u, 2u);", "Word"),
            function(B, ["other"], "func_08940000(game, other + 0x20u); put(game, other + 0x24u, 1u); put(game, other + 0x30u, 1u);")]
    t = types(*code, hand="words\t08940000.0\tone word per object in the frames\n")
    assert {f.name: f.kind for f in t.classes[t.parameter(B, 0)].fields.values()} == {"f20": "u32", "f24": "u32", "f30": "u32"}


def test_a_struct_that_is_written_by_hand():
    code = [function(A, ["self"], "put(game, self + 4u, 1u); put(game, self + 8u, 1u);"),
            function(B, ["other"], "const u32 state = word(game, other + 0x10u); func_08940000(game, state); put(game, other + 0x30u, 1u);"),
            function(C, ["one"], "put(game, one + 0x40u, 1u); return one;", "Word")]
    line = "written\t{}\trender::State\tinclude/gt/render/state.hpp\n"
    t = types(*code, hand=line.format("08940000.0") + line.format("08940200.0"))
    assert t.parameter(A, 0) == t.local(B, "state") == t.parameter(C, 0) == t.returned(C) == "render::State"
    assert list(t.classes) == [t.parameter(B, 0)]
    assert kinds(t, t.parameter(B, 0)) == {0x10: "*render::State", 0x30: "u32"}


def test_a_struct_written_by_hand_cannot_be_inside_a_computed_one():
    with pytest.raises(ValueError, match="render::State is inside Object_08940100"):
        types(function(A, ["self"], "put(game, self + 4u, 1u);"), function(B, ["other"], "func_08940000(game, other + 0x10u); put(game, other + 0x30u, 1u);"),
              hand="written\t08940000.0\trender::State\tinclude/gt/render/state.hpp\n")


def test_a_join_and_a_split_by_hand():
    source = [function(A, ["self"], "put(game, self + 4u, 1u); func_08940100(game, self);"), function(B, ["self"], "put(game, self + 8u, 1u);"), function(C, ["self"], "put(game, self + 0xCu, 1u);")]
    t = types(*source, hand="split\t08940100.0\tother\njoin\t08940000.0\t08940200.0\tsame\n")
    assert t.parameter(A, 0) == t.parameter(C, 0) != t.parameter(B, 0)


@pytest.mark.parametrize(("line", "error"), [
    ("name\t08940000.0\tCar", "reason"),
    ("paint\t08940000.0\tCar\tred", "paint"),
    ("join\t08940000.0\t08940100.0\tsame", "already"),
    ("split\t08940000.0\tcalled by nobody", "nothing"),
    ("name\t08940500.0\tCar\tits string", "08940500"),
    ("field\t08940000.0\t0x40\tspeed\tthe HUD", "0x40"),
    ("size\t08940000.0\t0x4\ttoo small", "0x4"),
])
def test_a_wrong_line_by_hand_is_an_error(line, error):
    with pytest.raises(ValueError, match=error):
        types(function(A, ["self"], "put(game, self + 4u, 1u); func_08940100(game, self);"), function(B, ["self"], "put(game, self + 8u, 1u);"), hand=line + "\n")


def test_the_table_goes_to_a_file_and_back(tmp_path):
    t = types(function(A, ["self"], "const u32 state = word(game, self + 8u);\nput(game, state + 4u, 1u); func_08940100(game, self + 0x20u);"), function(B, ["part"], "put_float(game, part + 8u, 1.0f);", "Word"))
    path = tmp_path / "types.tsv"
    path.write_text(write_table(t))
    again = load_types(path)
    assert again.classes == t.classes and again.parameter(A, 0) == t.parameter(A, 0) and again.returned(A) is None
    assert write_table(again) == write_table(t)


def test_nothing_by_hand():
    assert parse_hand("") == Hand()


def test_the_running_game_joins_functions_that_get_the_same_objects():
    code = [function(A, ["self"], "put(game, self + 4u, 1u);"), function(B, ["self"], "put(game, self + 8u, 1u);"), function(C, ["other"], "put(game, other + 0xCu, 1u);")]
    t = types(*code, seen={(A, 0): {TABLE: 3}, (B, 0): {TABLE: 9}, (C, 0): {TABLE: 1, TABLE + 0x40: 1}})
    assert t.parameter(A, 0) == t.parameter(B, 0) != t.parameter(C, 0) and kinds(t, t.parameter(A, 0)) == {4: "u32", 8: "u32"}
    assert t.report == [f"{C:08X}.0 gets objects of 2 tables: it is of a base class"]


def test_the_running_game_keeps_apart_what_a_shared_helper_would_join():
    helper = "void clear(Game &game, u32 self) {\n    put(game, self + 4u, 0u);\n}\n"
    code = [function(A, ["self"], "put(game, self + 8u, 1u); put(game, self + 0x10u, 1u); put(game, self + 0x14u, 1u);\nclear(game, self);"),
            function(B, ["self"], "put(game, self + 8u, 1u); put(game, self + 0x10u, 1u); put(game, self + 0x14u, 1u); put_float(game, self + 0xCu, 1.0f);\nclear(game, self);")]
    assert (t := types(helper, *code)).parameter(A, 0) == t.parameter(B, 0)
    t = types(helper, *code, seen={(A, 0): {TABLE: 3}, (B, 0): {TABLE + 0x40: 2}})
    assert t.parameter(A, 0) != t.parameter(B, 0) and kinds(t, t.parameter(A, 0)) == {8: "u32", 0x10: "u32", 0x14: "u32"}
    assert t.report == ["src/a.cpp:clear.0 takes any object: it gets objects of 2 tables"]


def test_a_function_seen_with_one_table_is_not_joined_with_another():
    code = [function(C, ["self"], "put(game, self + 4u, 0u);"), function(A, ["self"], f"put(game, self + 8u, 1u);\nfunc_{C:08X}(game, self);")]
    t = types(*code, seen={(C, 0): {TABLE: 3}, (A, 0): {TABLE + 0x40: 2}})
    assert t.parameter(A, 0) != t.parameter(C, 0)
    assert t.report == [f"{C:08X}.0 gets objects of table {TABLE:08X}, but {A:08X}.self of another is passed to it"]


def test_clearing_byte_by_byte_says_nothing_of_the_fields():
    clear = function(B, ["self"], "for (u32 i = 0u; i < 0xCu; ++i) put8(game, self + i, 0u);")
    use = function(A, ["self"], f"func_{B:08X}(game, self);\nput_float(game, self, 1.0f); put_float(game, self + 4u, 1.0f); put(game, self + 8u, 1u);")
    t = types(clear, use)
    assert kinds(t, t.parameter(A, 0)) == {0: "float", 4: "float", 8: "u32"}
    assert types(clear).parameter(B, 0) == "u8"


def test_the_notes_of_several_runs_are_added_up(tmp_path, monkeypatch):
    monkeypatch.setattr(types_tool, "ROOT", tmp_path)
    (tmp_path / "config").mkdir()
    (tmp_path / "one").write_text("08940100 0 08CC0000 2\n08940000 1 08CC0040 1\n")
    (tmp_path / "two").write_text("08940100 0 08CC0000 3\n")
    assert types_tool.main(["--seen", str(tmp_path / "one"), str(tmp_path / "two")]) == 0
    lines = (tmp_path / types_tool.SEEN).read_text().splitlines()
    assert lines[0].startswith("#") and lines[1:] == ["08940000 1 08CC0040 1", "08940100 0 08CC0000 5"]


def test_only_a_table_of_code_is_a_method_table():
    methods, second, names = TABLE, TABLE + 0x100, TABLE + 0x200  # the table of `second` starts with a word that is no pointer
    rodata = pointer_section(TABLE, *([A, B] + [0] * 62 + [0, C] + [0] * 62 + [0x08CB5000, 0x08CB5010]))
    seen = {(A, 0): {methods: 3, names: 1}, (B, 0): {second: 2}, (C, 1): {names: 5}, (D, 0): {TABLE + 0x4000: 1}}
    assert with_methods(seen, rodata) == {(A, 0): {methods: 3}, (B, 0): {second: 2}}


def test_two_objects_that_only_share_a_helper_stay_apart():
    helper = function(C, ["self"], "put(game, self + 4u, 0u);")
    car = function(A, ["self"], f"put(game, self + 8u, 1u);\nfunc_{C:08X}(game, self);")
    hud = function(B, ["self"], f"put_float(game, self + 0xCu, 1.0f);\nfunc_{C:08X}(game, self);")
    assert types(helper, car, hud).report == [f"{C:08X}.0 takes any object: it gets 2 different ones"]
    both = "put(game, self + 8u, 1u);", "put(game, self + 8u, 1u); put(game, self + 0x10u, 1u); put(game, self + 0x14u, 1u);"
    assert types(helper, car.replace(*both), hud.replace("put_float", both[1] + " put_float")).report == []


def test_the_running_game_does_not_agree_with_a_struct():
    code = [function(A, ["self"], f"put(game, self, 0x{TABLE:08X}u); put(game, self + 4u, 1u);"), function(B, ["self"], f"put(game, self, 0x{TABLE + 0x40:08X}u); put(game, self + 8u, 1u);")]
    t = types(*code, tables={TABLE: [C], TABLE + 0x40: [D]}, seen={(B, 0): {TABLE: 2}})
    assert t.parameter(A, 0) != t.parameter(B, 0)
    assert t.report == [f"{B:08X}.0 puts the table {TABLE + 0x40:08X} in its object, but it gets objects of table {TABLE:08X}: one derives from the other"]


def pointer_section(at: int, *words: int) -> Rodata:
    """A read-only section of runtime code addresses (0 = no pointer) at a runtime address."""
    start = at - LOAD_BASE
    image = b"".join(struct.pack("<I", word - LOAD_BASE if word else 0) for word in words)
    return Rodata([(start, len(image), 0)], {start + 4 * i: 2 for i, word in enumerate(words) if word}, [0], image)


def test_the_method_tables_that_the_sources_store():
    rodata = pointer_section(0x08CC0000, 0, A, B, 0, C, A)
    source = function(D, ["self"], "put(game, self, 0x08CC0000u);\nput(game, self + 4u, 0x08CC0010u);")
    assert method_tables({"a.cpp": source}, rodata) == {0x08CC0000: [A, B], 0x08CC0010: [C, A]}
    assert method_tables({"a.cpp": function(D, ["self"], "put(game, self, 0x08CC0000u);\nput(game, self, 0x08CC0008u);")}, rodata) == {0x08CC0000: [A], 0x08CC0008: [B]}


@pytest.fixture
def repository(tmp_path, monkeypatch):
    def git(*arguments):
        return subprocess.run(["git", "-C", str(tmp_path), "-c", "user.name=t", "-c", "user.email=t@t", *arguments], check=True, capture_output=True, text=True).stdout.strip()

    (tmp_path / "src/game").mkdir(parents=True)
    (tmp_path / "config").mkdir()
    (tmp_path / "src/game/a.cpp").write_text(function(A, ["self"], "put(game, self + 4u, 1u);") + function(D, ["other"], "put(game, other, 1u);"))
    (tmp_path / "src/game/b.cpp").write_text(function(0x08990000, ["self"], "put(game, self + 8u, 1u);"))
    git("init", "-q")
    git("add", ".")
    git("commit", "-qm", "sources")
    (tmp_path / "config/types_by_hand.tsv").write_text(f"block\t{A:08X}\t{D:08X}\t{git('rev-parse', 'HEAD')}\tthe pilot\nname\t{A:08X}.0\tThing\tits string\n")
    monkeypatch.setattr(types_tool, "ROOT", tmp_path)
    return tmp_path


def test_the_table_of_a_block_at_its_commit(repository, capsys):
    table = repository / "config/types.tsv"
    assert types_tool.main(["--check"]) == 1 and "out of date" in capsys.readouterr().err
    (repository / "src/game/a.cpp").write_text("// rewritten since\n")
    assert types_tool.main([]) == 0 and types_tool.main(["--check"]) == 0
    assert set(load_types(table).classes) == {"Thing"} and "1 structs, 1 fields" in capsys.readouterr().out
    assert types_tool.main(["--report"]) == 0
    table.write_text(table.read_text().replace("u32", "s32"))
    assert types_tool.main(["--check"]) == 1


def test_the_table_of_this_repository_is_up_to_date():
    if not (types_tool.ROOT / "extracted/EBOOT.elf").exists():
        pytest.skip("needs extracted/EBOOT.elf (tools.extract)")
    assert types_tool.main(["--check"]) == 0


def test_a_whole_game_of_functions_fits_in_memory():
    """Each function had a copy of the names of all the others: 36,000 functions asked for 100 GB."""
    source = "".join(f"GT_FUNCTION(0x{0x08804000 + 16 * n:08X}u, f{n}, Word, (Game &game, u32 self)) {{\n    return word(game, self + 4u);\n}}\n" for n in range(3000))
    tracemalloc.start()
    functions = read_functions({"a.cpp": source})
    _, most = tracemalloc.get_traced_memory()
    tracemalloc.stop()
    assert len(functions) == 3000 and functions[0].calls["f2999"] == "0880FB70"
    assert most < 60e6


def test_a_field_that_is_not_aligned_is_left_out():
    t = types(function(A, ["self"], "put(game, self, 1u); put(game, self + 6u, 1u); put(game, self + 0xCu, 1u);"))
    assert kinds(t, t.parameter(A, 0)) == {0: "u32", 0xC: "u32"}
    assert t.report == ["Object_08940000 +0x6 is left out: u32 not aligned"]


def test_a_name_does_not_end_as_those_of_the_header():
    t = types(function(A, [], "const u32 at = word(game, 0x08D00000u); put(game, at + 4u, 1u);"))
    assert list(t.classes) == ["Object_08940000_at_"]


def test_a_function_that_knows_what_a_field_points_to_does_not_take_any_object():
    getter = function(C, ["a0"], "put(game, word(game, a0 + 8u) + 0x70u, 1u);")
    car = function(A, ["self"], f"put(game, self + 0x10u, 1u); func_{C:08X}(game, self);")
    hud = function(B, ["self"], f"put(game, self + 0x14u, 1u); func_{C:08X}(game, self);")
    t = types(getter, car, hud)
    assert t.report == []
    assert t.parameter(A, 0) == t.parameter(B, 0) == t.parameter(C, 0)
    near = types(getter.replace("0x70u", "0x10u"), car, hud)
    assert near.report == [f"{C:08X}.0 takes any object: it gets 2 different ones"]


def test_what_a_function_returns_when_it_has_nothing_is_not_what_it_returns():
    vector = function(C, ["a0"], "const u32 v = word(game, a0 + 0x20u); put_float(game, v + 4u, 1.0f); return v;", "Word")
    passes = function(B, ["a0", "a1"], f"const u32 owner = word(game, a0 + 0xCu); if (owner != 0u) return func_{C:08X}(game, owner); return owner;", "Word")
    t = types(vector, passes)
    assert kinds(t, t.parameter(C, 0)) == {0x20: "*Object_08940200_result"}
    assert kinds(t, "Object_08940200_result") == {4: "float"}


def test_an_element_that_is_bigger_than_a_vector_does_not_change_the_vectors():
    body = "for (u32 i = 0u; i < 4u; ++i) {\nconst u32 row = self + 0x40u + i * 0x24u;\nput_float(game, row, 0.0f); put_float(game, row + 4u, 0.0f); put_float(game, row + 8u, 0.0f);\n}"
    t = types(function(A, ["self"], body), function(B, ["v"], "put_float(game, v, 0.0f); put_float(game, v + 4u, 0.0f); put_float(game, v + 8u, 0.0f);"))
    assert kinds(t, t.parameter(A, 0)) == {0x40: "Object_08940000_40[4]"}
    assert t.classes["Object_08940000_40"].bytes == 0x24
    assert types_tool.VECTORS["Vector3"].bytes == 12


def test_two_variables_of_one_name_in_their_blocks():
    body = "const u32 at = word(game, self + 4u);\nif (n != 0u) {\nconst u32 at = word(game, self + 8u);\nput(game, at + 0x10u, 1u);\n}\nput(game, at + 0x20u, 1u);\n{\nconst s32 at = 5;\ncount(game, at);\n}"
    t = types(function(A, ["self", "n"], body))
    first, second = (t.classes[A_AT] for A_AT in (kinds(t, t.parameter(A, 0))[4][1:], kinds(t, t.parameter(A, 0))[8][1:]))
    assert (list(first.fields), list(second.fields)) == ([0x20], [0x10])


def test_a_variable_declared_before_it_has_a_value():
    body = "u32 one;\nif (n != 0u) {\none = word(game, self + 4u);\nput(game, one + 0x10u, 1u);\n}\n{\nconst u32 one = word(game, self + 8u);\nput(game, one + 0x20u, 1u);\n}"
    t = types(function(A, ["self", "n"], body))
    first, second = (t.classes[kinds(t, t.parameter(A, 0))[at][1:]] for at in (4, 8))
    assert (list(first.fields), list(second.fields)) == ([0x10], [0x20])


def test_a_variable_of_an_if_is_known_in_its_else_too():
    body = ("{\nconst u32 one = word(game, self + 8u);\nput(game, one + 0x20u, 1u);\n}\n"
            "if (const u32 one = word(game, self + 4u); n != 0u) {\nput(game, one + 0x10u, 1u);\n} else if (n == 2u) {\nput(game, one + 0x14u, 1u);\n} else {\nput(game, one + 0x18u, 1u);\n}")
    t = types(function(A, ["self", "n"], body))
    first, second = (t.classes[kinds(t, t.parameter(A, 0))[at][1:]] for at in (4, 8))
    assert (list(first.fields), list(second.fields)) == ([0x10, 0x14, 0x18], [0x20])
