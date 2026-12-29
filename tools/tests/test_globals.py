"""tools.globals: the addresses of variables, texts and tables become names."""

import struct

from tools.globals import Global, contents, convert, declare, evidence, headers, read_table, table_text
from tools.native_locals import read_known

TYPES = """
GT_STRUCT(Object_Pair, 0x8) {
    GT_STRUCT_BEGIN(Object_Pair, 0x8)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(float, f4, 0x4);
};
GT_STRUCT(Object_Big, 0x20) {
    GT_STRUCT_BEGIN(Object_Big, 0x20)
    GT_MEMBER(Object_Pair, f0, 0x0);
    GT_MEMBER(u8, f10, 0x10);
    GT_MEMBER(Ptr<Object_Pair>, f14, 0x14);
    GT_MEMBER(Ptr<Object_Big>[2], f18, 0x18);
};
"""
CALLS = """
GT_DECLARE(0x08900000u, takes_pair, Void, (Game &game, Ptr<Object_Pair> pair, u32 value), (game, pair, value))
GT_DECLARE(0x08900004u, takes_big, Void, (Game &game, Ptr<Object_Big> big), (game, big))
GT_DECLARE_VARIADIC(0x0890000Cu, prints, Word, (Game &game, u32 text, auto... more), (game, text, more...), (Game &game, u32 text), (game, text))
GT_DECLARE(0x08900008u, takes_number, Word, (Game &game, u32 value), (game, value))
"""
KNOWN = read_known([TYPES], [CALLS])


def run(*lines: str, content: dict[int, str] | None = None) -> tuple[list[str], dict[int, Global]]:
    source = '#include "a.hpp"\n\nGT_FUNCTION(0x08901000u, f, Word, (Game &game, u32 self, u32 i)) {\n' + "".join(f"    {line}\n" for line in lines) + "}\n"
    table = declare(evidence(source, KNOWN), KNOWN, content or {})
    text = convert(source, table, KNOWN)
    start = text.index("{\n") + 2
    return [line.strip() for line in text[start:text.rindex("}")].strip().split("\n")], table


def test_a_variable_of_one_width():
    lines, table = run("put(game, 0x08D69174u, word(game, 0x08D69174u) + 1u);", "put8(game, 0x08D69178u, 1u);", "return u8_at(game, 0x08D69178u);")
    assert lines == ["g_08D69174 = g_08D69174 + 1u;", "g_08D69178 = 1u;", "return g_08D69178;"]
    assert table[0x08D69174] == Global(0x08D69174, "global", "u32", "g_08D69174") and table[0x08D69178].kind == "u8"


def test_a_float_that_is_copied_as_a_word():
    lines, _ = run("put_float(game, 0x08D69174u, 1.0f);", "return word(game, 0x08D69174u);")
    assert lines == ["g_08D69174 = 1.0f;", "return bits(g_08D69174);"]


def test_a_source_with_a_variable_called_bits():
    lines, _ = run("put_float(game, 0x08D69174u, 1.0f);", "const u32 bits = word(game, 0x08D69174u);", "return bits;")
    assert lines == ["g_08D69174 = 1.0f;", "const u32 bits = gt::bits(g_08D69174);", "return bits;"]


def test_two_widths_are_the_wider_one_and_the_address():
    lines, table = run("put(game, 0x08D69174u, 0u);", "return u8_at(game, 0x08D69174u);")
    assert table[0x08D69174].kind == "u32" and lines == ["g_08D69174 = 0u;", "return u8_at(game, &g_08D69174);"]


def test_a_struct_is_what_the_function_takes():
    lines, table = run("takes_pair(game, 0x08D69174u, 0x08D69174u);", "put(game, 0x08D69174u, 5u);", "return 0u;")
    assert table[0x08D69174].kind == "Object_Pair" and lines[:2] == ["takes_pair(game, &g_08D69174, &g_08D69174);", "g_08D69174->f0 = 5u;"]


def test_the_larger_of_two_structs_and_the_other_seen_through_a_cast():
    lines, table = run("takes_pair(game, 0x08D69174u, 1u);", "takes_big(game, 0x08D69174u);", "return word(game, 0x08D69174u);")
    assert table[0x08D69174].kind == "Object_Big"
    assert lines == ["takes_pair(game, pointer_cast<Object_Pair>(&g_08D69174), 1u);", "takes_big(game, &g_08D69174);", "return g_08D69174->f0.f0;"]


def test_a_sum_of_two_numbers_is_one_address():
    lines, _ = run("put(game, 0x08D69174u + 8u, 1u);", "return word(game, 0x08D69174u + i);")
    assert lines == ["g_08D6917C = 1u;", "return word(game, data_08D69174 + i);"]


def test_a_table_is_read_with_an_index():
    lines, table = run("const u32 a = word(game, 0x08C89898u + i * 4u);", "const float b = float_at(game, 0x08C89900u + (i << 2));",
                       "return u8_at(game, 0x08CDE0C8u + i) + word(game, 0x08C89898u);")
    assert table[0x08C89898] == Global(0x08C89898, "table", "u32", "table_08C89898") and table[0x08C89900].kind == "float"
    assert lines == ["const u32 a = table_08C89898[i];", "const float b = table_08C89900[i];", "return table_08CDE0C8[i] + table_08C89898[0u];"]


def test_an_index_of_another_width_leaves_the_address():
    lines, table = run("return word(game, 0x08C89898u + i * 8u);")
    assert table[0x08C89898].kind == "u8" and lines == ["return word(game, data_08C89898 + i * 8u);"]


def test_what_the_game_file_has_there_says_text_and_methods():
    lines, table = run("takes_number(game, 0x08C87C78u);", "put(game, self, 0x08CC1860u);", "return 0x08CDC600u;", content={0x08C87C78: "text", 0x08CC1860: "methods"})
    assert lines == ["takes_number(game, text_08C87C78);", "put(game, self, methods_08CC1860);", "return data_08CDC600;"]
    assert [table[a].kind for a in sorted(table)] == ["u8", "u32", "u8"]


def test_a_named_address_keeps_its_name_and_says_what_it_is():
    lines, table = run("constexpr u32 kCount = 0x08D69510u;", "const Ptr<Object_Pair> pair = 0x08D69520u;", "return word(game, kCount) + pair->f0;")
    assert table[0x08D69510].kind == "u32" and table[0x08D69520].kind == "Object_Pair"
    assert lines == ["constexpr u32 kCount = &g_08D69510;", "const Ptr<Object_Pair> pair = &g_08D69520;", "return word(game, kCount) + pair->f0;"]


def test_a_pointer_made_from_the_number():
    lines, _ = run("takes_big(game, 0x08D69174u);", "Ptr<Object_Pair>(0x08D69174u)->f0 = 1u;", "const Ptr<Object_Pair> pair = 0x08D69174u;", "return 0u;")
    assert lines[1:3] == ["pointer_cast<Object_Pair>(&g_08D69174)->f0 = 1u;", "const Ptr<Object_Pair> pair = pointer_cast<Object_Pair>(&g_08D69174);"]


def test_numbers_outside_the_data_and_comments_stay():
    lines, table = run("return takes_number(game, 0x08804000u) + 0x09000000u;  // see 0x08D69174u")
    assert not table and lines == ["return takes_number(game, 0x08804000u) + 0x09000000u;  // see 0x08D69174u"]


def test_the_source_includes_the_headers_of_its_variables():
    source = '#include "a.hpp"\n\nGT_FUNCTION(0x08901000u, f, Word, (Game &game)) { return word(game, 0x08D69174u) + word(game, 0x08C89898u); }\n'
    text = convert(source, declare(evidence(source, KNOWN), KNOWN, {}), KNOWN)
    assert text.startswith('#include "gt/globals/08C89.hpp"\n#include "gt/globals/08D69.hpp"\n#include "a.hpp"\n')
    assert convert(text, declare(evidence(source, KNOWN), KNOWN, {}), KNOWN) == text


def test_the_table_and_the_headers():
    table = {g.address: g for g in (Global(0x08D69174, "global", "Object_Pair", "g_08D69174"), Global(0x08D69180, "table", "u8", "text_08D69180"))}
    assert read_table(table_text(table)) == table
    made = headers(table, {"Object_Pair": "0890.hpp"})
    assert list(made) == ["08D69.hpp"]
    assert '#include "gt/types/0890.hpp"' in made["08D69.hpp"]
    assert "GT_GLOBAL(Object_Pair, g_08D69174, 0x08D69174u);\nGT_TABLE(u8, text_08D69180, 0x08D69180u);\n" in made["08D69.hpp"]


def test_the_header_of_a_struct_that_a_person_writes():
    made = headers({0x08D6CE00: Global(0x08D6CE00, "global", "render::State", "render_state")}, {})["08D6C.hpp"]
    assert '#include "gt/render/state.hpp"' in made and "GT_GLOBAL(render::State, render_state, 0x08D6CE00u);\n" in made


def test_a_name_with_evidence_is_kept():
    source = "GT_FUNCTION(0x08901000u, f, Word, (Game &game)) { return word(game, 0x08D69174u); }"
    old = {0x08D69174: Global(0x08D69174, "global", "u32", "g_money")}
    table = declare(evidence(source, KNOWN), KNOWN, {}, old)
    assert table == old and "return g_money;" in convert('#include "a.hpp"\n' + source, table, KNOWN)


def test_what_the_file_has_at_an_address():
    data = bytes(8) + struct.pack("<2I", 0x100, 0) + b"wheel\0\0\0" + b"a\0\0\0" + struct.pack("<I", 0x20)
    relocations = struct.pack("<4I", 8, 2, 28, 2)
    header, program = 52, 32
    at_data, at_rel = header + program, header + program + len(data)
    elf = bytearray(at_rel + len(relocations))
    elf[28:36] = struct.pack("<2I", header, len(elf))
    elf[44:46], elf[48:50] = struct.pack("<H", 1), struct.pack("<H", 2)
    elf[at_data:at_rel], elf[at_rel:] = data, relocations
    sections = struct.pack("<10I", 0, 1, 2, 0, at_data, len(data), 0, 0, 0, 0) + struct.pack("<10I", 0, 9, 0, 0, at_rel, len(relocations), 0, 0, 0, 0)
    base = 0x08804000
    assert contents(bytes(elf) + sections, [base + o for o in (0, 8, 16, 18, 24, 28, 0x1000)]) == {base + 8: "method", base + 16: "text", base + 18: "text", base + 28: "methods"}


def test_a_number_that_looks_like_a_text_and_is_read_is_a_number():
    lines, table = run("const u32 level = u8_at(game, 0x08CDE66Fu);", "takes_number(game, 0x08CDE700u);", "return u8_at(game, 0x08CDE700u);", content={0x08CDE66F: "text", 0x08CDE700: "text"})
    assert lines == ["const u32 level = g_08CDE66F;", "takes_number(game, text_08CDE700);", "return text_08CDE700[0u];"]


def test_the_upper_half_of_an_address_is_no_address():
    lines, table = run("if (i == 0u) return 0x08D40000u;", "if (i == 1u) return 0x08D50000u;", "return word(game, 0x08D50000u);")
    assert lines == ["if (i == 0u) return 0x08D40000u;", "if (i == 1u) return 0x08D50000u;", "return g_08D50000;"] and list(table) == [0x08D50000]


def test_a_field_that_is_a_pointer_gets_one():
    lines, _ = run("const Ptr<Object_Big> big = self;", "big->f14 = 0x08CC1860u;", "big->f18[1u]->f14 = 0x08D69174u;", "big->f0.f0 = 0x08D69178u;", "return 0u;", content={0x08CC1860: "methods"})
    assert lines[1:4] == ["big->f14 = pointer_cast<Object_Pair>(methods_08CC1860);", "big->f18[1u]->f14 = &g_08D69174;", "big->f0.f0 = data_08D69178;"]


def test_a_pointer_field_of_an_address_that_is_cast_where_it_is_used():
    lines, _ = run("Ptr<Object_Big>(self)->f14 = 0x08CC1860u;", "Ptr<Object_Big>(self + 0x20u)->f14 = 0x08CC1860u;", "return 0u;", content={0x08CC1860: "methods"})
    assert lines[:2] == ["Ptr<Object_Big>(self)->f14 = pointer_cast<Object_Pair>(methods_08CC1860);",
                         "Ptr<Object_Big>(self + 0x20u)->f14 = pointer_cast<Object_Pair>(methods_08CC1860);"]


def test_one_of_two_values():
    lines, _ = run("put(game, 0x08D69180u, 1u);", "return i != 0u ? 0x08D69174u : 0x08D69180u;")
    assert lines[1] == "return i != 0u ? data_08D69174.address : (&g_08D69180).address;"


def test_a_function_that_takes_any_number_of_things_gets_values():
    lines, _ = run("prints(game, 0x08C87C78u, word(game, 0x08D69174u), 0x08C87C80u);", "return 0u;", content={0x08C87C78: "text", 0x08C87C80: "text"})
    assert lines[0] == "prints(game, text_08C87C78, static_cast<u32>(g_08D69174), text_08C87C80.address);"


def test_a_list_of_addresses_is_one_of_numbers():
    lines, _ = run("for (const u32 one : {self, 0x08D69174u}) takes_number(game, one);", "return 0u;")
    assert lines[0] == "for (const u32 one : {self, data_08D69174.address}) takes_number(game, one);"


def test_a_pointer_that_gets_its_value_later():
    lines, _ = run("Ptr<Object_Pair> pair = 0u;", "if (i != 0u) pair = 0x08CC1860u;", "return pair->f0;", content={0x08CC1860: "methods"})
    assert lines[1] == "if (i != 0u) pair = pointer_cast<Object_Pair>(methods_08CC1860);"


def test_a_source_of_another_part_says_where_the_names_are():
    source = '#include "a.hpp"\nnamespace gt::adhoc {\nconstexpr u32 kEmpty = 0x08CF6ED8u;\nu32 count(Game &game) { return word(game, 0x08D69174u); }\n}\n'
    text = convert(source, declare(evidence(source, KNOWN), KNOWN, {}), KNOWN)
    assert "kEmpty = game::data_08CF6ED8;" in text and "return game::g_08D69174;" in text
