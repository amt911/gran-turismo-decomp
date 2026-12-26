"""tools.direct_calls_older: the bodies of the older files, in the vocabulary and with parameters."""

import re

import pytest

from tools import direct_calls_older as older
from tools.direct_calls import Table
from tools.signatures import Signature


def signature(address, result, ints, floats=0):
    return Signature(address, result, ints, floats, ints, floats, "v0", False)


SIGNATURES = {one.address: one for one in [
    signature(0x08804000, "u32", 1), signature(0x08804010, "u32", 2), signature(0x08804020, "void", 1), signature(0x08804030, "float", 1),
    signature(0x08804040, "pair", 1), signature(0x08804050, "u32", 1), signature(0x08804060, "u32", 1), signature(0x08804070, "float", 0, 1)]}
TABLE = Table(SIGNATURES, {address: f"func_{address:08X}" for address in SIGNATURES}, {})
KNOWN = older.known_helpers([path.read_text() for path in older.STRUCTURED])
VOCABULARY = frozenset(KNOWN.values()) | {name for path in older.STRUCTURED for name in older.definitions(older.masked(path.read_text()))}
CALL_SET = """u32 call_set(Runtime &rt, AllegrexContext &ctx, u32 target, std::initializer_list<u32> arguments = {}) {
    unsigned reg = 4u;
    for (const u32 argument : arguments) {
        if (reg <= 11u) ctx.gpr[reg++] = argument;
    }
    ctx.gpr[2] = call_guest(rt, ctx, target, arguments);
    return ctx.gpr[2];
}
"""


def source(bodies, helpers=""):
    functions = "".join(f"// 0x{address:08X}: what it does.\nvoid func_{address:08X}(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {body}\n\n" for address, body in bodies.items())
    lines = "".join(f"HOT1(0x{address:08X}u, func_{address:08X}, Word);\n" for address in bodies)
    return f'#include "decomp_registry.hpp"\n\nnamespace gt::game {{\nnamespace {{\n\n{helpers}\n}} // namespace\n\n{functions}}} // namespace gt::game\n\n{lines}'


def convert(bodies, helpers="", only=None):
    return older.convert_file(source(bodies, helpers), KNOWN, TABLE, only, VOCABULARY)


def one(body, helpers="", address=0x08804000):
    _, alone, local, left = convert({address: body}, helpers)
    assert not left, left
    text = (alone or local.functions)[0].text
    return re.sub(r"\s+", " ", text[text.index(") {") + 2:]).strip()


def why(body, helpers="", address=0x08804000):
    text, alone, local, left = convert({address: body}, helpers)
    assert not alone and not local.functions and text == source({address: body}, helpers)
    return left[address]


@pytest.mark.parametrize(("body", "new"), [
    ("{ ctx.gpr[2] = rt.memory().load32(ctx.gpr[4] + 0x8u); }", "{ return word(game, a0 + 0x8u); }"),
    ("{\n    const std::uint32_t self = ctx.gpr[4];\n    ctx.gpr[2] = rt.memory().load8(self);\n}", "{ return u8_at(game, self); }"),
    ("{ G[2] = word(rt, G[4]); G[3] = 0u; if (G[2] != 0u) G[3] = word(rt, G[2] + 0x10u); G[2] = G[3]; }",
     "{ u32 answer = 0u; u32 kept_v1 = 0u; answer = word(game, a0); kept_v1 = 0u; if (answer != 0u) kept_v1 = word(game, answer + 0x10u); return kept_v1; }"),
    ("{\n    ctx.gpr[4] += 4u;\n    ctx.gpr[2] = word(rt, ctx.gpr[4]);\n}", "{ const u32 next_a0 = a0 + (4u); return word(game, next_a0); }"),
    ("{\n    const u32 self = ctx.gpr[4];\n    GuestFrame frame(ctx, 0x10u);\n    put(rt, frame.at(0xCu), ctx.gpr[31]);\n    ctx.gpr[2] = word(rt, ctx.gpr[29] + self);\n}",
     "{ Frame frame(game, 0x10u); return word(game, frame.at(0u) + self); }"),
    ("{\n    ctx.gpr[4] = 0u;\n    call_guest(rt, ctx, 0x08804050u, {});\n    ctx.gpr[2] = 1u;\n}", "{ func_08804050(game, 0u); return 1u; }"),
])
def test_registers(body, new):
    assert one(body) == new


@pytest.mark.parametrize(("address", "body", "new"), [
    (0x08804040, "{\n    ctx.gpr[3] = 1u;\n    ctx.gpr[2] = word(rt, ctx.gpr[4]);\n}", "{ return pair(word(game, a0), 1u); }"),
    (0x08804030, "{ ctx.fpr[1] = 2.0f; ctx.fpr[0] = float_at(rt, ctx.gpr[4]) * ctx.fpr[1]; }", "{ float kept_f1 = 0.0f; kept_f1 = 2.0f; return float_at(game, a0) * kept_f1; }"),
    (0x08804070, "{ ctx.fpr[0] = ctx.fpr[12] * 2.0f; }", "{ return f0 * 2.0f; }"),
    (0x08804020, "{ ctx.gpr[2] = 1u; put(rt, ctx.gpr[4], 1u); }", "{ put(game, a0, 1u); }"),
    (0x08804000, "{ ctx.gpr[2] = ctx.fpu_float_to_word(float_at(rt, ctx.gpr[4]), 1u); }", "{ return truncated_word(float_at(game, a0)); }"),
])
def test_results(address, body, new):
    assert one(body, address=address) == new


def test_calls_by_what_the_helper_does():
    assert one("{\n    call_set(rt, ctx, 0x08804050u, {ctx.gpr[4]});\n}", CALL_SET) == "{ return func_08804050(game, a0); }"
    through = "u32 through(Runtime &rt, AllegrexContext &ctx, u32 target, std::initializer_list<u32> arguments = {}) { return call_set(rt, ctx, target, arguments); }\n"
    assert one("{\n    through(rt, ctx, word(rt, ctx.gpr[4]), {1u});\n}", CALL_SET + through) == "{ return call_address(game, word(game, a0), {1u}).v0; }"
    method = ("u32 method(Runtime &rt, AllegrexContext &ctx, u32 object, u32 slot, std::initializer_list<u32> arguments) {\n    const u32 table = word(rt, object);\n"
              "    return call_set(rt, ctx, word(rt, table + slot), arguments);\n}\n")
    assert one("{\n    method(rt, ctx, ctx.gpr[4], 8u, {ctx.gpr[4]});\n}", CALL_SET + method) == "{ return call_virtual(game, a0, 8u, {a0}).v0; }"


def test_call_guest_leaves_nothing_in_the_registers():
    assert one("{\n    ctx.gpr[2] = 5u;\n    call_guest(rt, ctx, 0x08804050u, {ctx.gpr[4]});\n}") == "{ func_08804050(game, a0); return 5u; }"


def test_whole_results():
    text = "{\n    const GuestResult result = call_guest(rt, ctx, word(rt, ctx.gpr[4]), {}, {});\n    ctx.gpr[2] = result.v0;\n    ctx.gpr[3] = result.v1;\n    ctx.fpr[0] = result.f0;\n}"
    assert one(text) == "{ const u32 result = call_address(game, word(game, a0), {a0}).v0; return result; }"
    text = "{\n    GuestResult result;\n    {\n        GuestFrame frame(ctx, 0x10u);\n        result = call_guest(rt, ctx, 0x08804050u, {ctx.gpr[4]}, {});\n    }\n    ctx.gpr[2] = result.v0 + 1u;\n}"
    assert one(text) == "{ u32 result = 0u; { Frame frame(game, 0x10u); result = func_08804050(game, a0); } return result + 1u; }"


def test_saved_registers_are_variables():
    saved = "struct SavedS0 {\n    AllegrexContext &ctx;\n    u32 value;\n    explicit SavedS0(AllegrexContext &c) : ctx(c), value(c.gpr[16]) {}\n    ~SavedS0() { ctx.gpr[16] = value; }\n};\n"
    text = "{\n    SavedS0 saved(ctx);\n    ctx.gpr[16] = word(rt, ctx.gpr[4]);\n    call_set(rt, ctx, 0x08804050u, {1u});\n    ctx.gpr[2] = ctx.gpr[16];\n}"
    assert one(text, saved + CALL_SET) == "{ u32 kept_s0 = 0u; kept_s0 = word(game, a0); func_08804050(game, 1u); return kept_s0; }"


def test_short_bodies_that_functions_share_are_written_out():
    shared = "constexpr std::uint32_t kThing = 0x08D00000u;\nvoid getter(Runtime &rt, AllegrexContext &ctx, u32 offset, u32 more = 1u) {\n    ctx.gpr[2] = word(rt, kThing + offset) + more;\n}\n"
    assert one("{ getter(rt, ctx, 0x18u); }", shared) == "{ constexpr u32 kThing = 0x08D00000u; return word(game, kThing + 0x18u) + 1u; }"


def test_a_value_does_not_become_a_variable_of_the_helper():
    shared = "void store(Runtime &rt, AllegrexContext &ctx, u32 value) {\n    const u32 object = word(rt, 0x08D00000u);\n    put(rt, object, value);\n}\n"
    text = one("{\n    const u32 object = ctx.gpr[4];\n    store(rt, ctx, object);\n    ctx.gpr[2] = 0u;\n}", shared)
    assert "u32 value = object; const u32 object = word(game, 0x08D00000u); put(game, object, value);" in text


def test_a_long_shared_body_is_a_helper_with_parameters():
    lines = "".join(f"    put(rt, self + {4 * n}u, value);\n" for n in range(16))
    shared = f"// Fills it.\nvoid fill(Runtime &rt, AllegrexContext &ctx, u32 value) {{\n    const u32 self = ctx.gpr[4];\n{lines}    ctx.gpr[2] = self;\n}}\n"
    text, alone, local, left = convert({0x08804000: "{ fill(rt, ctx, 1u); }", 0x08804050: "{ fill(rt, ctx, 2u); }"}, shared)
    assert not alone and not left and "func_" not in text
    new = older.local_file(local)
    assert "// Fills it.\nu32 fill(Game &game, u32 self, u32 value) {" in new
    assert "GT_FUNCTION(0x08804050u, func_08804050, Word, (Game &game, u32 self)) {\n    return fill(game, self, 2u);\n}" in new


def test_helpers_structures_and_tables_go_along():
    helpers = ("struct Pair {\n    u32 low;\n    u32 high;\n};\nconstexpr u32 kTable[] = {1u, 2u};\n"
               "Pair read(Runtime &rt, u32 at) {\n    Pair both{word(rt, at), kTable[1]};\n    return both;\n}\n")
    _, alone, local, left = convert({0x08804000: "{\n    const Pair both = read(rt, ctx.gpr[4]);\n    ctx.gpr[2] = both.low + both.high;\n}"}, helpers)
    assert not alone and not left
    new = older.local_file(local)
    assert new.index("struct Pair") < new.index("constexpr u32 kTable") < new.index("Pair read(Runtime &rt, u32 at)") < new.index("GT_FUNCTION(")
    assert "const Pair both = read(game, a0);" in new


def test_a_helper_that_calls_takes_the_game_and_the_registers_it_reads():
    helper = ("void check(Runtime &rt, AllegrexContext &ctx, u32 message) {\n    u32 count = 0u;\n    while (count < 3u) {\n        call_set(rt, ctx, 0x08804050u, {ctx.gpr[4] + message});\n        ++count;\n    }\n"
              "    if (count == 9u) return;\n    put(rt, 4u, count);\n}\n")
    _, _, local, left = convert({0x08804010: "{\n    const u32 other = ctx.gpr[5];\n    check(rt, ctx, 7u);\n    ctx.gpr[2] = other;\n}"}, CALL_SET + helper)
    assert not left or "holds different things" in left[0x08804010]
    helper = helper.replace("ctx.gpr[4] + message", "message")
    _, _, local, left = convert({0x08804010: "{\n    const u32 other = ctx.gpr[5];\n    check(rt, ctx, 7u);\n    ctx.gpr[2] = other;\n}"}, CALL_SET + helper)
    assert not left
    new = older.local_file(local)
    assert "void check(Game &game, u32 message) {" in new and "check(game, 7u);" in new and "func_08804050(game, message);" in new


def test_a_helper_that_leaves_its_result_returns_it():
    helper = "void make(Runtime &rt, AllegrexContext &ctx, u32 at) {\n    { u32 n = 0u; while (n < 2u) { put(rt, at + n, 0u); ++n; } }\n    put(rt, 1u, 1u);\n    if (at == 9u) return;\n    call_set(rt, ctx, 0x08804050u, {at});\n}\n"
    helper = helper.replace("    if (at == 9u) return;\n", "")
    assert one("{\n    if (ctx.gpr[4] != 0u) put(rt, 0u, 1u);\n    make(rt, ctx, ctx.gpr[4]);\n}", CALL_SET + helper).endswith("return func_08804050(game, at); } }")


def test_a_helper_called_as_one_of_the_vocabulary():
    helper = "u32 signed_of(Runtime &rt, u32 value) {\n    u32 total = value;\n    total += word(rt, value);\n    return total;\n}\n"
    _, _, local, left = convert({0x08804000: "{ ctx.gpr[2] = signed_of(rt, ctx.gpr[4]); }"}, helper)
    assert not left and "return own_signed_of(game, a0);" in older.local_file(local)


@pytest.mark.parametrize(("body", "reason"), [
    ("{ ctx.gpr[2] = ctx.gpr[3]; }", "high word"),
    ("{ ctx.gpr[2] = strange(rt, ctx.gpr[4]); }", "uses strange"),
    ("{ ctx.gpr[2] = ctx.gpr[6]; }", "the table gives it 1"),
])
def test_what_it_leaves(body, reason):
    assert reason in why(body)


def test_only_what_is_registered_here():
    text = source({0x08804000: "{ ctx.gpr[2] = 1u; }"}).replace("HOT1(", "// HOT1(")
    new, alone, _, left = older.convert_file(text, KNOWN, TABLE, None, VOCABULARY)
    assert new == text and not alone and "not registered here" in left[0x08804000]
    _, alone, _, left = convert({0x08804000: "{ ctx.gpr[2] = 1u; }", 0x08804050: "{ ctx.gpr[2] = 1u; }"}, only={0x08804050})
    assert [done.address for done in alone] == [0x08804050] and not left


@pytest.mark.parametrize(("line", "new"), [
    ("GT_DECOMP_EMPTY(0x08804020u);", "{ }"),
    ("GT_DECOMP_FIELD(0x08804000u, 0x18);  // the count", "{ return word(game, self + 0x18u); }"),
    ("GT_DECOMP_FIELD(0x08804000u, -8);", "{ return word(game, self + 0xFFFFFFF8u); }"),
    ("GT_DECOMP_FIELD(0x08804000u, 0x0);", "{ return word(game, self); }"),
    ("GT_DECOMP_THUNK(0x08804010u, 0x08804050u);", "{ return func_08804050(game, a0); }"),
    ("GT_DECOMP_DESTROY(0x08804000u, 0x08C00000u, 0x08804020u, 0x08804050u);",
     "{ put(game, self, 0x08C00000u); { Frame frame(game, 0x10u); func_08804020(game, self); } return func_08804050(game, self); }"),
])
def test_macros_and_their_tables(line, new):
    text, alone, _, left = older.convert_file(f'#include "x.hpp"\n\n{line}\n', KNOWN, TABLE, None, VOCABULARY)
    assert not left, left
    assert "GT_DECOMP" not in text
    made = alone[0].text
    assert re.sub(r"\s+", " ", made[made.index(") {") + 2:]).strip().replace("{}", "{ }") == new
    assert made.startswith("// the count\n") == ("the count" in line)


def test_files_by_address():
    _, alone, _, _ = convert({0x08804010: "{ ctx.gpr[2] = std::min(ctx.gpr[4], ctx.gpr[5]); }", 0x08804000: "{ ctx.gpr[2] = 1u; }"})
    new = older.new_file(0x08804000, alone)
    assert new.index("GT_FUNCTION(0x08804000u") < new.index("GT_FUNCTION(0x08804010u") and "#include <algorithm>" in new
    _, more, _, _ = convert({0x08804050: "{ ctx.gpr[2] = 2u; }"})
    again = older.new_file(0x08804000, more, new)
    assert [int(a, 16) for a in re.findall(r"GT_FUNCTION\(0x(\w+)u", again)] == [0x08804000, 0x08804010, 0x08804050]


def test_main(tmp_path, monkeypatch, capsys):
    path = tmp_path / "hot.cpp"
    path.write_text(source({0x08804000: "{ ctx.gpr[2] = 1u; }", 0x08804050: "{ ctx.gpr[2] = ctx.gpr[7]; }"}))
    monkeypatch.setattr(older, "load_table", lambda: TABLE)
    before = path.read_text()
    assert older.main(["--dry-run", str(path)]) == 0 and path.read_text() == before
    assert older.main(["--out", str(tmp_path), str(path)]) == 0
    assert "GT_FUNCTION(0x08804000u" in (tmp_path / "fn_08804000.cpp").read_text() and "func_08804000" not in path.read_text()
    assert "1 converted (0 in 0 files with helpers of their own), 1 left" in capsys.readouterr().out


def test_a_return_with_a_call_keeps_the_call():
    lambda_ = "    const auto give_up = [&](u32 record) {\n        call_set(rt, ctx, 0x08804050u, {record});\n    };\n"
    assert "way out where nothing" not in one("{\n    if (ctx.gpr[4] == 0u) return void(call_set(rt, ctx, 0x08804050u, {1u}));\n    call_set(rt, ctx, 0x08804050u, {2u});\n}", CALL_SET)
    assert "set by an earlier call" in why("{\n" + lambda_ + "    if (ctx.gpr[4] == 0u) return give_up(1u);\n    give_up(2u);\n}", CALL_SET)
    void = Signature(0x08804050, "void", 1, 0, 1, 0, "-", True)
    table = Table({**SIGNATURES, 0x08804050: void}, TABLE.names, {})
    source_ = source({0x08804020: "{\n" + lambda_ + "    if (ctx.gpr[4] == 0u) return give_up(1u);\n    give_up(ctx.gpr[4]);\n}"}, CALL_SET.replace("ctx.gpr[2] = call_guest", "ctx.gpr[2] = call_guest"))
    _, alone, local, left = older.convert_file(source_, KNOWN, table, None, VOCABULARY)
    assert not left or "set by an earlier call" in left[0x08804020]


def test_a_quiet_call_whose_result_nobody_takes_stays():
    assert one("{\n    ctx.gpr[2] = call_guest(rt, ctx, 0x08804050u, {ctx.gpr[4]});\n}", address=0x08804020) == "{ func_08804050(game, a0); }"
    text = "{\n    ctx.gpr[2] = call_guest(rt, ctx, 0x08804050u, {ctx.gpr[4]});\n    ctx.gpr[2] = call_guest(rt, ctx, 0x08804060u, {1u});\n    ctx.gpr[2] = 4u;\n}"
    assert one(text) == "{ func_08804050(game, a0); func_08804060(game, 1u); return 4u; }"


def test_a_result_out_of_its_block_is_kept():
    here = "void call_here(Runtime &rt, AllegrexContext &ctx, u32 target) {\n    const GuestResult result = call_guest(rt, ctx, target, {}, {});\n    ctx.gpr[2] = result.v0;\n    ctx.gpr[3] = result.v1;\n    ctx.fpr[0] = result.f0;\n}\n"
    text = one("{\n    call_here(rt, ctx, 0x08C7AEF8u);\n    if (ctx.gpr[2] == 0u) put(rt, 0u, 1u);\n    ctx.gpr[2] = 1u;\n}", here)
    assert "result.v0;" in text or ".v0;" in text
    assert not re.search(r"\} if \(\(?result", text)


def test_two_blocks_with_a_result_of_the_same_name():
    block = "    {{\n        const GuestResult result = call_guest(rt, ctx, 0x{}u, {{ctx.gpr[4]}}, {{}});\n        put(rt, {}u, result.v0);\n    }}\n"
    text = one("{\n" + block.format("08804050", 0) + block.format("08804060", 4) + "    ctx.gpr[2] = 1u;\n}")
    assert text.count("const u32 result = func_") == 2 and text.count("result);") == 2


def test_an_old_body_with_the_vector_unit():
    text = "{\n    namespace v = gt::vfpu;\n    v::load_quad(rt, ctx, 1u, ctx.gpr[4]);\n    v::prefix(ctx, 2u, 3u);\n    ctx.gpr[2] = ctx.gpr[4];\n}"
    assert one(text) == "{ vfpu::load_quad(game.rt, game.ctx, 1u, a0); vfpu::prefix(game.ctx, 2u, 3u); return a0; }"


def test_what_the_callee_does_not_give_goes_nowhere():
    text = "{\n    const GuestResult result = call_guest(rt, ctx, 0x08804050u, {1u}, {});\n    ctx.gpr[2] = result.v0;\n    ctx.gpr[5] = result.v0;\n    ctx.fpr[0] = result.f0;\n    put(rt, 4u, result.v0);\n}"
    assert "f0" not in one(text)


HEAD = "void func_{}(Runtime &rt, AllegrexContext &ctx) {{ {} }}\n"


def test_a_body_that_serves_two_addresses():
    text = HEAD.format("08804010", "ctx.gpr[2] = word(rt, ctx.gpr[4]);") + "HOT1(0x08804010u, func_08804010, Word);\nHOT1(0x08804050u, func_08804010, Word);\n"
    left, alone, _, stays = older.convert_file(text, KNOWN, TABLE, None, VOCABULARY)
    assert sorted(one.address for one in alone) == [0x08804010, 0x08804050] and not stays and "HOT1" not in left


def test_what_stays_is_as_it_was():
    text = "static u32 call(Runtime &rt, u32 a) { return a; }\n" + HEAD.format("08804010", "ctx.gpr[2] = word(rt, ctx.gpr[4]);") \
        + HEAD.format("08804050", "ctx.vfpu = 1; ctx.gpr[2] = call(rt, 1u);") + "HOT1(0x08804010u, func_08804010, Word);\nHOT1(0x08804050u, func_08804050, Word);\n"
    left, alone, _, stays = older.convert_file(text, KNOWN, TABLE, None, VOCABULARY)
    assert [one.address for one in alone] == [0x08804010] and list(stays) == [0x08804050] and "own_call" not in left and "static u32 call(" in left


def test_the_high_word_that_a_method_may_leave_alone():
    text = one("{\n    ctx.gpr[3] = word(rt, ctx.gpr[4]);\n    const GuestResult result = call_virtual_whole(rt, ctx, ctx.gpr[4], 0x10u, {ctx.gpr[4]});\n    ctx.gpr[2] = result.v0 + result.v1;\n}")
    assert "high_word_before(game, word(game, a0));" in text and "result.v1" in text


def test_what_v0_holds_at_a_call_through_a_pointer():
    text = one("{\n    const u32 table = word(rt, ctx.gpr[4]);\n    ctx.gpr[2] = word(rt, table + 0x50u);\n    const u32 answer = call_guest(rt, ctx, word(rt, table + 0x50u), {ctx.gpr[4]});\n    ctx.gpr[2] = answer + 1u;\n}")
    assert "call_pointer(game, word(game, table + 0x50u), {a0}).v0" in text and "low_word_before" not in text
    text = one("{\n    const u32 table = word(rt, ctx.gpr[4]);\n    ctx.gpr[2] = table;\n    const u32 answer = call_guest(rt, ctx, word(rt, table + 0x50u), {ctx.gpr[4]});\n    ctx.gpr[2] = answer + 1u;\n}")
    assert "low_word_before(game, table);" in text


def test_a_helper_with_the_name_of_the_function_it_ends_with():
    assert older.plain_types("s32 trunc_word(float value) { return gt::trunc_word(value); }").endswith("return gt::trunc_word(value); }")
    assert older.plain_types("gt::GuestFrame frame(ctx, 16u); psprecomp::Runtime &rt") == "GuestFrame frame(ctx, 16u); Runtime &rt"


def test_a_call_with_the_registers_as_they_are():
    here = ("void call_here(Runtime &rt, AllegrexContext &ctx, std::uint32_t target) {\n    const GuestResult result = call_guest(rt, ctx, target, {}, {});\n"
            "    ctx.gpr[2] = result.v0;\n    ctx.gpr[3] = result.v1;\n    ctx.fpr[0] = result.f0;\n}\n")
    text = one("{\n    const u32 table = word(rt, ctx.gpr[4]);\n    ctx.gpr[4] = table + 8u;\n    call_here(rt, ctx, word(rt, table));\n    ctx.gpr[2] = 0u;\n}", here)
    assert re.search(r"\{(?:table \+ 8u|next_a0)\}", text)


def test_a_function_that_has_no_name_for_the_runtime():
    text = HEAD.format("08804010", "ctx.gpr[2] = ctx.gpr[4] + 8u;").replace("Runtime &rt", "Runtime &") + "HOT1(0x08804010u, func_08804010, Word);\n"
    assert "Runtime &," in text
    left, alone, _, stays = older.convert_file(text, KNOWN, TABLE, None, VOCABULARY)
    assert [one.address for one in alone] == [0x08804010] and not stays and "return a0 + 8u;" in alone[0].text and "func_" not in left


def test_a_function_with_a_name_of_its_own_leaves_with_its_registration() -> None:
    text = """namespace gt::adhoc::ui {

// Focuses argv[0].
void MRootWindow_setFocus(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    if (ctx.gpr[6] == 0u) return;
    func_08800010(rt, ctx);
}

void MNode_doCopy(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    MRootWindow_setFocus(rt, ctx);
}

} // namespace gt::adhoc::ui

GT_DECOMP(0x089A358Cu, gt::adhoc::ui::MRootWindow_setFocus, gt::ReturnKind::Void);
GT_DECOMP(0x089BBE38u, gt::adhoc::ui::MNode_doCopy, gt::ReturnKind::Void);
"""
    left = older.without(text, {0x089BBE38})
    assert "void MNode_doCopy" not in left and "0x089BBE38" not in left
    assert "// Focuses argv[0].\nvoid MRootWindow_setFocus" in left and "0x089A358Cu" in left
    assert "GT_DECOMP" not in older.without(text, {0x089A358C, 0x089BBE38}) and "void M" not in older.without(text, {0x089A358C, 0x089BBE38})


def test_a_body_that_another_one_still_calls_stays_without_its_registration() -> None:
    text = """void first(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    ctx.gpr[2] = 1u;
}
void second(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    first(rt, ctx);
}
GT_DECOMP(0x08800000u, first, gt::ReturnKind::Word);
GT_DECOMP(0x08800010u, second, gt::ReturnKind::Word);
"""
    left = older.without(text, {0x08800000})
    assert "void first" in left and "0x08800000" not in left and "0x08800010" in left


def test_a_function_made_by_a_macro_leaves_alone() -> None:
    text = """GT_DECOMP_CALL_RETURN_SELF(0x08A52720u, 0x08A76AA0u);
// GT_DECOMP_CALL_RETURN_SELF(0x08A52780u, 0x08A76AA0u);  // not verified
GT_DECOMP_CALL_RETURN_SELF(0x08A52750u, 0x08A76AA0u);
"""
    assert older.without(text, {0x08A52720}) == text.split("\n", 1)[1]


def test_a_new_name_is_one_that_the_body_does_not_have():
    text = one("{\n    const u32 pair = ctx.gpr[4];\n    {\n        const u32 pair_value = word(rt, pair);\n        ctx.gpr[2] = pair_value + pair;\n    }\n}")
    assert "const u32 pair_value = word(game, pair_value);" not in text and "pair_value_2" in text


def test_what_f0_holds_at_a_last_call_through_a_pointer():
    text = one("{\n    const u32 inner = word(rt, ctx.gpr[4]);\n    ctx.fpr[0] = 10000.0f;\n    if (inner == 0u) return;\n    tail_call(ctx, word(rt, inner), {inner});\n}", address=0x08804030)
    assert "return 10000.0f;" in text and " float_before(game, 10000.0f); return call_address(" in text


def test_a_register_beside_a_list_that_a_helper_hands_on():
    helper = ("u32 call_with_t0(Runtime &rt, AllegrexContext &ctx, u32 target, std::initializer_list<u32> arguments, u32 t0) {\n"
              "    ctx.gpr[8] = t0;\n    return call(rt, ctx, target, arguments);\n}\n")
    assert "beside a list" in why("{ call_with_t0(rt, ctx, 0x08804010u, {ctx.gpr[4], 2u}, 1u); }", helper)


def test_what_f0_holds_at_a_call_whose_helper_hands_back_the_float():
    helper = ("static float call_virtual_float(Runtime &rt, AllegrexContext &ctx, u32 object, u32 slot, float value) {\n"
              "    return call_guest(rt, ctx, word(rt, word(rt, object) + slot), {object}, {value}).f0;\n}\n")
    text = one("{\n    ctx.fpr[0] = 0.5f;\n    put_float(rt, ctx.gpr[4], call_virtual_float(rt, ctx, ctx.gpr[4], 0x14u, 2.0f));\n    ctx.gpr[2] = 1u;\n}", helper)
    assert "float_before(game, 0.5f);" in text


def test_saved_registers_that_a_callee_reads():
    text = "{{\n{}    const u32 saved = ctx.gpr[18];\n    ctx.gpr[18] = ctx.gpr[4];\n    call(rt, ctx, 0x08804010u, {{ctx.gpr[4], 2u}});\n    ctx.gpr[18] = saved;\n}}"
    assert "for a callee" in why(text.format("    // The callees of the original see this function's saved registers as it sets them (s2 = a0).\n"))
    assert "func_08804010(game, a0, 2u);" in one(text.format(""))


def test_what_f0_holds_at_a_call_through_a_pointer_in_the_middle():
    text = one("{\n    ctx.fpr[0] = 1.0f;\n    const GuestResult value = call_virtual_whole(rt, ctx, ctx.gpr[4], 0x54u, {ctx.gpr[4]});\n    put_float(rt, ctx.gpr[4], value.f0);\n    ctx.gpr[2] = 1u;\n}")
    assert "float_before(game, 1.0f);" in text


def test_what_v0_holds_at_a_call_that_ends_the_body():
    helper = ("u32 call_set(Runtime &rt, AllegrexContext &ctx, u32 target, std::initializer_list<u32> arguments) {\n    const GuestResult result = call_guest(rt, ctx, target, arguments);\n"
              "    ctx.gpr[2] = result.v0;\n    ctx.gpr[3] = result.v1;\n    return result.v0;\n}\n")
    text = one("{\n    const u32 store = word(rt, ctx.gpr[4]);\n    ctx.gpr[2] = 7u;\n    call_set(rt, ctx, store, {ctx.gpr[4]});\n}", helper)
    assert "low_word_before(game, 7u); return call_address(game, store, {a0}).v0;" in text


def test_a_registration_on_a_last_line_without_an_end():
    text = HEAD.format("08804010", "ctx.gpr[2] = word(rt, ctx.gpr[4]);") + "HOT1(0x08804010u, func_08804010, Word);"
    left, alone, _, stays = older.convert_file(text, KNOWN, TABLE, None, VOCABULARY)
    assert [one.address for one in alone] == [0x08804010] and not stays and "HOT1" not in left
    assert "HOT1" not in older.without(text, {0x08804010})


def test_a_helper_that_calls_itself_through_the_registers():
    helper = ("u32 depth(Runtime &rt, AllegrexContext &ctx) {\n    const u32 node = ctx.gpr[4];\n    if (node == 0u) return 0u;\n"
              "    ctx.gpr[4] = word(rt, node);\n    return depth(rt, ctx) + 1u;\n}\n")
    assert "calls itself" in why("{ ctx.gpr[2] = depth(rt, ctx); }", helper)


def test_what_v0_holds_is_written_once_for_each_call():
    helper = ("u32 call_set(Runtime &rt, AllegrexContext &ctx, u32 target, std::initializer_list<u32> arguments) {\n    const GuestResult result = call_guest(rt, ctx, target, arguments);\n"
              "    ctx.gpr[2] = result.v0;\n    ctx.gpr[3] = result.v1;\n    return result.v0;\n}\n")
    text = one("{\n    const u32 store = word(rt, ctx.gpr[4]);\n    ctx.gpr[2] = word(rt, store);\n    call_set(rt, ctx, word(rt, store + 8u), {ctx.gpr[4]});\n"
               "    ctx.gpr[2] = 7u;\n    call_set(rt, ctx, store, {ctx.gpr[4]});\n}", helper)
    assert text.count("low_word_before(game, word(game, store));") == 1 and text.count("low_word_before(game, 7u);") == 1


SET = ("u32 call_set(Runtime &rt, AllegrexContext &ctx, u32 target, std::initializer_list<u32> arguments) {\n    const GuestResult result = call_guest(rt, ctx, target, arguments);\n"
       "    ctx.gpr[2] = result.v0;\n    ctx.gpr[3] = result.v1;\n    return result.v0;\n}\n")


HERE = ("void call_here(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx, std::uint32_t target) {\n    const GuestResult result = call_guest(rt, ctx, target, {}, {});\n"
        "    ctx.gpr[2] = result.v0;\n    ctx.gpr[3] = result.v1;\n    ctx.fpr[0] = result.f0;\n}\n")


def test_a_pointer_in_v0_that_a_test_reads_before_the_call():
    text = one("{\n    ctx.gpr[2] = word(rt, ctx.gpr[4]);\n    if (ctx.gpr[2] != 0u) {\n        ctx.gpr[2] = word(rt, ctx.gpr[2] + 4u);\n        if (ctx.gpr[2] != 0u) call_set(rt, ctx, ctx.gpr[2], {ctx.gpr[4]});\n    }\n"
               "    ctx.gpr[2] = 1u;\n}", SET)
    assert re.search(r"(\w+) = word\(game, \w+ \+ 4u\); if \(\1 != 0u\) call_pointer\(game, \1, \{a0\}\);", text), text


def test_a_pointer_in_v0_after_a_constant():
    helper = SET + ("void release(Runtime &rt, AllegrexContext &ctx, u32 record) {\n    ctx.gpr[2] = 1u;\n    if (word(rt, record) != 1u) return;\n    ctx.gpr[2] = word(rt, record + 8u);\n"
                    "    call_set(rt, ctx, ctx.gpr[2], {record});\n}\n")
    _, alone, local, left = convert({0x08804020: "{ const u32 self = ctx.gpr[4]; release(rt, ctx, self); release(rt, ctx, word(rt, self)); }"}, helper)
    assert not left, left
    text = "".join(re.findall(r"void release\(.*?\n\}", str(local), re.S)) or str(alone) + str(local)
    assert "1u, {record}" not in text and "word(game, record + 8u)" in text


def test_a_float_that_a_register_gives_and_takes():
    text = one("{\n    ctx.fpr[12] = float_at(rt, ctx.gpr[4]);\n    call_here(rt, ctx, 0x08804070u);\n    ctx.fpr[1] = 2.0f;\n    ctx.fpr[0] = psp_mul(ctx.fpr[0], ctx.fpr[1]);\n"
               "    ctx.gpr[2] = std::bit_cast<u32>(ctx.fpr[0]);\n}", HERE)
    assert re.search(r"= func_08804070\(game, ", text), text


def test_what_f0_holds_on_one_of_the_ways_to_a_last_call():
    text = one("{\n    u32 child = word(rt, ctx.gpr[4]);\n    if (child == 0u) {\n        child = word(rt, ctx.gpr[4] + 8u);\n        ctx.fpr[0] = 1.0f;\n        if (child == 0u) return;\n    }\n"
               "    gt::tail_call(ctx, word(rt, child), {child});\n}", address=0x08804030)
    assert text.index("float_before(game, 1.0f);") < text.index("if (child == 0u) return") < text.index("call_address(game, word(game, child), {child}).f0")


def test_what_v0_holds_on_both_ways_to_a_last_call():
    text = one("{\n    const u32 self = ctx.gpr[4];\n    const u32 next = word(rt, self);\n    if ((next & 1u) != 0u) {\n        ctx.gpr[3] = 4u;\n        ctx.gpr[2] = word(rt, self) + 4u;\n    } else {\n        ctx.gpr[3] = 5u;\n        ctx.gpr[2] = 0u;\n    }\n"
               "    gt::tail_call(ctx, next, {self});\n}")
    assert "low_word_before(game, word(game, self) + 4u);" in text and "low_word_before(game, 0u);" in text


def test_a_pointer_that_a_register_holds_at_its_call():
    text = one("{ G[3] = word(rt, G[4]); G[2] = word(rt, G[3] + 0x20u); call_here(rt, ctx, G[2]); G[2] += 1u; }", HERE)
    assert "call_pointer(" in text or "low_word_before(" in text


def test_a_virtual_call_that_leaves_the_table_in_v0():
    helper = SET + ("GuestResult call_virtual(Runtime &rt, AllegrexContext &ctx, u32 object, u32 offset, std::initializer_list<u32> arguments) {\n    const u32 table = word(rt, object);\n"
                    "    const u32 function = word(rt, table + offset);\n    ctx.gpr[2] = table;\n    return call_whole_here(rt, ctx, function, arguments);\n}\n")
    helper = helper.replace("GuestResult call_virtual", "GuestResult call_whole_here(Runtime &rt, AllegrexContext &ctx, u32 target, std::initializer_list<u32> arguments) {\n"
                            "    const GuestResult result = call_guest(rt, ctx, target, arguments, {});\n    ctx.gpr[2] = result.v0;\n    ctx.gpr[3] = result.v1;\n    ctx.fpr[0] = result.f0;\n    return result;\n}\nGuestResult call_virtual")
    _, alone, local, left = convert({0x08804000: "{ const u32 self = ctx.gpr[4]; ctx.gpr[2] = call_virtual(rt, ctx, self, 0x14u, {self}).v0 + 1u; }"}, helper)
    assert not left, left
    assert "low_word_before(game, table);" in str(alone) + str(local)


def test_a_registration_on_two_lines_goes_with_its_function():
    text = "void func_08C32AFC(Runtime &rt, AllegrexContext &ctx) {\n    ctx.gpr[2] = 0u;\n}\n\nGT_DECOMP(0x08C32AFCu, gt::game::big_08C32AFC::func_08C32AFC,\n          gt::ReturnKind::Word);\n"
    assert older.without(text, {0x08C32AFC}) == ""
    assert older.without(text, {0x08C32B00}) == text
