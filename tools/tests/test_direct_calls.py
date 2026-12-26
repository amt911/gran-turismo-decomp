"""tools.direct_calls: the structured rewrites get their real parameters."""

import re

import pytest

from tools import direct_calls
from tools.direct_calls import Table, may_not_run
from tools.signatures import Signature

VOID, WORD, FLOAT, PAIR = "void", "u32", "float", "pair"


def signature(address, result, ints=0, floats=0, variadic=False):
    return Signature(address, result, ints, floats, ints, floats, "-", True, variadic=variadic)


TABLE = Table(
    {s.address: s for s in [
        signature(0x08804000, WORD, 1), signature(0x08804010, WORD, 2), signature(0x08804020, VOID, 1), signature(0x08804030, FLOAT, 1),
        signature(0x08804040, PAIR, 1), signature(0x08804050, VOID, 2, 1), signature(0x08804060, WORD), signature(0x08810000, VOID),
        signature(0x08804070, VOID, 2, variadic=True), signature(0x08804090, VOID, 3)]},
    {a: f"func_{a:08X}" for a in (0x08804000, 0x08804010, 0x08804020, 0x08804030, 0x08804040, 0x08804050, 0x08804060, 0x08804070, 0x08804090)} | {0x08810000: "heap_lock"},
    {"lock": 0x08810000})


def source(address, body, kind="Word", before=""):
    return (f'#include "gt/game/structured.hpp"\n\nnamespace gt::game {{\nnamespace st_X {{\n\nusing namespace gt::game::structured;\n\n{before}'
            f"// What it does.\nvoid func_{address:08X}(Runtime &rt, AllegrexContext &ctx) {{\n{body}}}\n\n}} // namespace st_X\n}} // namespace gt::game\n\n"
            f"GT_DECOMP(0x{address:08X}u, gt::game::st_X::func_{address:08X}, gt::ReturnKind::{kind});\n")


def body(address, text, **more):
    """The converted function without its comment and its first line."""
    new, done, left = direct_calls.convert_file(source(address, text, **more), TABLE)
    assert done == [address], left
    return new[new.index("GT_FUNCTION("):new.index("\n} // namespace gt::game")]


def reason(address, text, **more):
    old = source(address, text, **more)
    new, done, left = direct_calls.convert_file(old, TABLE)
    assert not done and new == old
    return left[address]


def test_parameters_calls_and_result():
    assert body(0x08804010, """    const u32 self = argument(ctx, 0);
    const s32 count = signed_of(argument(ctx, 1));
    GuestFrame frame(ctx, 0x10u);
    call(rt, ctx, guest::lock);
    const u32 found = call(rt, ctx, 0x08804000u, {self + 4u});
    put(rt, self, found);
    give(ctx, count > 0 ? found : 0u);
""") == """GT_FUNCTION(0x08804010u, func_08804010, Word, (Game &game, u32 self, s32 count)) {
    Frame frame(game, 0x10u);
    heap_lock(game);
    const u32 found = func_08804000(game, self + 4u);
    put(game, self, found);
    return count > 0 ? found : 0u;
}
"""


def test_the_file_around_the_function():
    new, done, _ = direct_calls.convert_file(source(0x08804060, "    give(ctx, 1u);\n"), TABLE)
    assert new == """#include "gt/functions/0880.hpp"
#include "gt/game/typed.hpp"
#include "gt/game/structured.hpp"

namespace gt::game {

using namespace structured;

// What it does.
GT_FUNCTION(0x08804060u, func_08804060, Word, (Game &)) {
    return 1u;
}

} // namespace gt::game
"""


def test_functions_that_stay_keep_their_place():
    both = source(0x08804060, "    give(ctx, 1u);\n").replace("} // namespace st_X", """void func_08804000(Runtime &rt, AllegrexContext &ctx) {
    ctx.gpr[2] = ctx.gpr[4];
}

} // namespace st_X""") + "GT_DECOMP(0x08804000u, gt::game::st_X::func_08804000, gt::ReturnKind::Word);\n"
    new, done, left = direct_calls.convert_file(both, TABLE)
    assert done == [0x08804060] and left == {0x08804000: "uses ctx.gpr"}
    assert new.index("void func_08804000(") < new.index("using namespace st_X;") < new.index("GT_FUNCTION(") < new.index("GT_DECOMP(0x08804000u")
    assert "GT_DECOMP(0x08804060u" not in new


def test_an_argument_without_a_variable():
    assert "(Game &game, u32 a0, u32)) {\n    return word(game, a0);" in body(0x08804010, "    give(ctx, word(rt, argument(ctx, 0)));\n")


def test_a_result_of_a_function_that_returns_none_goes_away():
    assert body(0x08804020, """    const u32 self = argument(ctx, 0);
    const u32 flag = word(rt, self);
    give(ctx, flag);
    if (flag != 0u) give(ctx, 2u);
    call(rt, ctx, 0x08804000u, {self});
""", kind="Void").endswith(") {\n    func_08804000(game, self);\n}\n")


def test_every_way_out_returns():
    assert body(0x08804000, """    const u32 self = argument(ctx, 0);
    if (self == 0u) {
        give(ctx, 0u);
        return;
    }
    if (word(rt, self) != 0u) {
        call(rt, ctx, 0x08804060u);
    } else {
        give(ctx, 7u);
    }
""").endswith("""    if (self == 0u) {
        return 0u;
    }
    if (word(game, self) != 0u) {
        return func_08804060(game);
    } else {
        return 7u;
    }
}
""")


def test_a_result_set_before_other_statements():
    text = body(0x08804000, """    const u32 self = argument(ctx, 0);
    if (word(rt, self) != 0u) {
        call(rt, ctx, 0x08804060u);
    } else {
        give(ctx, word(rt, self + 4u));
    }
    put(rt, self, 0u);
""")
    assert "    u32 result = 0u;\n" in text and "result = func_08804060(game);" in text and "result = word(game, self + 4u);" in text
    assert text.endswith("    put(game, self, 0u);\n    return result;\n}\n")


def test_a_result_in_a_loop():
    text = body(0x08804000, """    const u32 self = argument(ctx, 0);
    give(ctx, 0u);
    for (u32 i = 0u; i < 4u; ++i) {
        if (word(rt, self + i) == 0u) break;
        give(ctx, i);
    }
""")
    assert text.count("result = ") == 3 and text.endswith("return result;\n}\n")


def test_a_result_with_a_name_is_returned_by_it():
    assert body(0x08804000, """    const u32 self = argument(ctx, 0);
    const u32 found = call(rt, ctx, 0x08804000u, {self});
    put(rt, self, found);
""").endswith("    put(game, self, found);\n    return found;\n}\n")


@pytest.mark.parametrize(("address", "kind", "text", "wanted"), [
    (0x08804030, "Float", "    tail_call(ctx, 0x08804030u, {argument(ctx, 0)});\n", "    return func_08804030(game, a0);\n"),
    (0x08804030, "Float", "    tail_call(ctx, word(rt, argument(ctx, 0)), {1u});\n", "    return call_address(game, word(game, a0), {1u}).f0;\n"),
    (0x08804040, "DoubleWord", "    give_pair(ctx, argument(ctx, 0), 0u);\n", "    return pair(a0, 0u);\n"),
    (0x08804000, "Word", "    call_virtual(rt, ctx, argument(ctx, 0), 8u, {1u});\n", "    return call_virtual(game, a0, 8u, {1u}).v0;\n"),
    (0x08804000, "Word", "    give(ctx, call(rt, ctx, 0x08C7A988u, {argument(ctx, 0)}));\n", "    return call_address(game, 0x08C7A988u, {a0}).v0;\n"),
])
def test_kinds_of_result(address, kind, text, wanted):
    assert body(address, text, kind=kind).split("{\n", 1)[1] == wanted + "}\n"


def test_a_last_call_runs_on_the_callers_stack():
    scoped = body(0x08804020, """    u32 next;
    {
        GuestFrame frame(ctx, 0x10u);
        next = call(rt, ctx, 0x08804000u, {argument(ctx, 0)});
    }
    tail_call(ctx, 0x08804020u, {next});
""", kind="Void")
    assert scoped.endswith("    }\n    func_08804020(game, next);\n}\n") and "close" not in scoped
    open_ = body(0x08804020, "    const u32 self = argument(ctx, 0);\n    GuestFrame frame(ctx, 0x10u);\n    tail_call(ctx, 0x08804020u, {self});\n", kind="Void")
    assert open_.endswith("    frame.close();\n    func_08804020(game, self);\n}\n")
    assert "frame" in reason(0x08804020, "    GuestFrame frame(ctx, 0x10u);\n    tail_call(ctx, 0x08804020u, {frame.at(0u)});\n", kind="Void")


def test_an_argument_that_the_register_still_holds():
    # 08804010 takes two: the second is still the one this function came with
    assert body(0x08804010, """    call(rt, ctx, 0x08804000u, {5u});
    call(rt, ctx, 0x08804010u, {6u});
""") == """GT_FUNCTION(0x08804010u, func_08804010, Word, (Game &game, u32, u32 a1)) {
    func_08804000(game, 5u);
    return func_08804010(game, 6u, a1);
}
"""
    # after a call with two it is what that call passed
    assert "return func_08804010(game, 6u, 9u);" in body(0x08804010, """    call(rt, ctx, 0x08804010u, {5u, 9u});
    call(rt, ctx, 0x08804010u, {6u});
""")
    assert "does not pass a1" in reason(0x08804010, """    call(rt, ctx, 0x08804010u, {5u, word(rt, 0x08D00000u)});
    call(rt, ctx, 0x08804010u, {6u});
""")
    assert "holds different things" in reason(0x08804010, """    if (argument(ctx, 0) != 0u) call(rt, ctx, 0x08804010u, {5u, 9u});
    call(rt, ctx, 0x08804010u, {6u});
""")


def test_a_float_argument_that_the_register_still_holds():
    assert "func_08804050(game, 1u, 2u, 0.5f);\n    func_08804050(game, 1u, 3u, 0.5f);" in body(0x08804020, """    call(rt, ctx, 0x08804050u, {1u, 2u}, {0.5f});
    call(rt, ctx, 0x08804050u, {1u, 3u});
""", kind="Void")


def test_an_argument_read_after_a_call_that_replaced_it():
    assert "func_08804000(game, 5u);\n    return word(game, 5u);" in body(0x08804000, """    call(rt, ctx, 0x08804000u, {5u});
    give(ctx, word(rt, argument(ctx, 0)));
""")


def test_an_extra_argument_goes():
    assert "return func_08804000(game, 1u);" in body(0x08804000, "    call(rt, ctx, 0x08804000u, {1u, argument(ctx, 3)});\n")
    assert "does something" in reason(0x08804000, "    call(rt, ctx, 0x08804000u, {1u, call(rt, ctx, 0x08804060u)});\n")


def test_the_last_result_read_from_its_register():
    assert body(0x08804000, """    call(rt, ctx, 0x08804060u);
    put(rt, argument(ctx, 0), given(ctx));
    give(ctx, 0u);
""").endswith("    const u32 answer = func_08804060(game);\n    put(game, a0, answer);\n    return 0u;\n}\n")


def test_both_words_of_a_result():
    text = body(0x08804020, """    const GuestResult both = call_full(rt, ctx, 0x08804040u, {argument(ctx, 0)});
    put(rt, both.v0, both.v1);
""", kind="Void")
    assert "const u64 both = func_08804040(game, a0);\n    put(game, static_cast<u32>(both), static_cast<u32>(both >> 32));" in text


def test_a_result_taken_inside_an_expression():
    text = body(0x08804000, """    const u32 self = argument(ctx, 0);
    if (call(rt, ctx, 0x08804060u) == 0u) return;
    put(rt, self, 0u);
""")
    assert "    if ((result = func_08804060(game)) == 0u) return result;\n    put(game, self, 0u);\n    return result;\n}" in text


def test_a_frame_ended_by_hand():
    text = body(0x08804020, """    const u32 self = argument(ctx, 0);
    GuestFrame frame(ctx, 0x10u);
    (void)call(rt, ctx, 0x08804060u);
    frame.~GuestFrame();
    tail_call(ctx, 0x08804020u, {self});
""", kind="Void")
    assert text.endswith("    func_08804060(game);\n    frame.close();\n    func_08804020(game, self);\n}\n") and "~" not in text


def test_a_result_nobody_takes_any_more():
    assert body(0x08804020, """    const u32 self = argument(ctx, 0);
    const u32 first = call(rt, ctx, 0x08804060u);
    u32 second = word(rt, first);
    second = call_float(rt, ctx, word(rt, self), {1u}) > 0.0f ? 1u : 0u;
    const float third = call_float(rt, ctx, word(rt, self), {2u});
    give(ctx, third > 1.0f ? 1u : 0u);
    constexpr u32 kLock = 0x08D00000u;
""", kind="Void").split("{\n", 1)[1] == """    const u32 first = func_08804060(game);
    u32 second = word(game, first);
    second = call_address(game, word(game, self), {1u}).f0 > 0.0f ? 1u : 0u;
    call_address(game, word(game, self), {2u});
}
"""


def test_calls_whose_order_matters_stay():
    assert "among arguments" in reason(0x08804010, "    call(rt, ctx, 0x08804010u, {call(rt, ctx, 0x08804060u), word(rt, argument(ctx, 0))});\n")
    assert "func_08804010(game, func_08804060(game), 3u)" in body(0x08804010, "    call(rt, ctx, 0x08804010u, {call(rt, ctx, 0x08804060u), 3u});\n")


@pytest.mark.parametrize(("text", "why"), [
    ("    if (argument(ctx, 0) != 0u) give(ctx, 1u);\n", "nothing sets the result"),
    ("    helper(rt, ctx, 1u);\n", "only the register holds"),
    ("    ctx.gpr[2] = 1u;\n", "uses ctx.gpr"),
    ("    give(ctx, argument(ctx, 2));\n", "the table gives it 1"),
    ("    const float f = call_float(rt, ctx, 0x08804000u, {1u});\n    give(ctx, bits_of(f));\n", "returns Word"),
])
def test_what_it_leaves(text, why):
    assert why in reason(0x08804000, text)


def test_another_registration_stays():
    old = source(0x08804060, "    give(ctx, 1u);\n").replace("GT_DECOMP(", "GT_DECOMP_NESTED(")
    assert direct_calls.convert_file(old, TABLE) == (old, [], {0x08804060: "is registered in another way"})


HELPER = """static void both_of(Runtime &rt, AllegrexContext &ctx, u32 setter) {
    const u32 self = argument(ctx, 0);
    put(rt, self, setter);
    call(rt, ctx, 0x08804000u, {self});
}

"""


def test_a_body_that_functions_share():
    new, done, left = direct_calls.convert_file(source(0x08804000, "    both_of(rt, ctx, 0x08804060u);\n", before=HELPER), TABLE)
    assert done == [0x08804000], left
    assert "static u32 both_of(Game &game, u32 self, u32 setter) {\n    put(game, self, setter);\n    return func_08804000(game, self);\n}\n" in new
    assert "(Game &game, u32 self)) {\n    return both_of(game, self, 0x08804060u);\n}\n" in new and "AllegrexContext" not in new


def test_what_a_function_passes_to_a_shared_body():
    new, done, left = direct_calls.convert_file(source(0x08804010, "    both_of(rt, ctx, word(rt, argument(ctx, 1)));\n", before=HELPER), TABLE)
    assert done == [0x08804010], left
    assert "(Game &game, u32 self, u32 a1)) {\n    return both_of(game, self, word(game, a1));\n}\n" in new
    for own, why in (("argument(ctx, 5)", "the table gives it 1"), ("call(rt, ctx, 0x08804060u)", "passes, call(rt, ctx")):
        assert why in reason(0x08804000, f"    both_of(rt, ctx, {own});\n", before=HELPER)


def test_what_a_lambda_takes_along():
    assert "[&game, &self](u32 at) { return word(game, self + at); }" in body(0x08804000, """    const u32 self = argument(ctx, 0);
    const auto field = [&rt, &ctx, &self](u32 at) { return word(rt, self + at); };
    give(ctx, field(4u));
""")


def test_a_helper_that_reads_arguments_in_the_middle_of_a_body_stays():
    old = source(0x08804000, "    both_of(rt, ctx, 1u);\n    give(ctx, 1u);\n", before=HELPER)
    assert direct_calls.convert_file(old, TABLE) == (old, [], {0x08804000: "the helper both_of reads or sets registers"})


def test_only_and_dry_run(tmp_path, capsys, monkeypatch):
    path = tmp_path / "st.cpp"
    path.write_text(source(0x08804060, "    give(ctx, 1u);\n"))
    monkeypatch.setattr(direct_calls, "load_table", lambda: TABLE)
    assert direct_calls.main(["--only", "08804000", str(path)]) == 0 and "0 converted, 0 left" in capsys.readouterr().out
    assert direct_calls.main(["--dry-run", str(path)]) == 0 and "1 converted" in capsys.readouterr().out
    assert "GT_FUNCTION" not in path.read_text()
    (tmp_path / "only").write_text("08804060\n")
    assert direct_calls.main(["--quiet", "--only", f"@{tmp_path}/only", str(path)]) == 0 and "GT_FUNCTION" in path.read_text()
    path.write_text(source(0x08804000, "    ctx.gpr[2] = 1u;\n"))
    assert direct_calls.main([str(path)]) == 0 and "func_08804000 left: uses ctx.gpr" in capsys.readouterr().out
    assert direct_calls.main(["--quiet", str(path)]) == 0 and "     1  uses ctx.gpr" in capsys.readouterr().out


def test_the_real_table_loads():
    table = direct_calls.load_table()
    assert len(table.signatures) > 36000 and table.names.keys() == table.signatures.keys() and table.symbols


def test_a_name_the_body_uses_already():
    assert "const u32 a0 = 1u;\n    return a0 + a0_given;" in body(0x08804000, "    const u32 a0 = 1u;\n    give(ctx, a0 + argument(ctx, 0));\n")


def test_what_v0_holds_at_a_last_call_through_a_pointer():
    table = """    const u32 self = argument(ctx, 0);
    const u32 table = word(rt, self);
    give(ctx, table);
    tail_call(ctx, word(rt, table + 0x14u), {self});
"""
    assert body(0x08804000, table).endswith("    low_word_before(game, table);\n    return call_address(game, word(game, table + 0x14u), {self}).v0;\n}\n")
    itself = """    const u32 target = word(rt, argument(ctx, 0));
    give(ctx, target);
    tail_call(ctx, target, {1u});
"""
    assert body(0x08804000, itself).endswith("    return call_pointer(game, target, {1u}).v0;\n}\n")


def test_an_inner_name_for_the_value_of_the_same_name():
    text = body(0x08804020, """    const u32 self = argument(ctx, 0);
    {
        const u32 self = argument(ctx, 0);
        put(rt, self, 1u);
    }
    put(rt, self, 2u);
""", kind="Void")
    assert "self = self" not in text and "        put(game, self, 1u);" in text


def test_the_float_of_a_method_is_not_the_word_it_leaves():
    assert "result" in reason(0x08804000, """    const u32 self = argument(ctx, 0);
    const float size = call_float(rt, ctx, word(rt, self), {self});
    put_float(rt, self, size);
""")


def test_a_function_with_a_variable_number_of_arguments():
    text = body(0x08804020, """    const u32 self = argument(ctx, 0);
    call(rt, ctx, 0x08804070u, {self, 0x08C9E518u, word(rt, self), 7u});
    call(rt, ctx, 0x08804070u, {self, 0x08C9E518u});
""", kind="Void")
    assert "    func_08804070(game, self, 0x08C9E518u, word(game, self), 7u);\n    func_08804070(game, self, 0x08C9E518u);\n" in text
    assert "..." in reason(0x08804070, "    put(rt, argument(ctx, 0), argument(ctx, 2));\n", kind="Void")


def test_the_high_word_of_a_result_that_is_kept():
    text = body(0x08804000, """    const u32 self = argument(ctx, 0);
    const u64 both = call_wide(rt, ctx, 0x08804040u, {self});
    if ((both >> 32) != 0u) return;
    put(rt, self, 0u);
""")
    assert "(result = " not in text and text.count("return static_cast<u32>(both);") == 2


def test_a_float_variable_does_not_hold_the_word_of_a_call():
    assert "result" in reason(0x08804000, """    const u32 self = argument(ctx, 0);
    const float step = call_pointer(rt, ctx, word(rt, self), {self}).f0;
    put_float(rt, self, step);
""")


def test_a_call_through_a_pointer_passes_what_the_registers_hold():
    text = body(0x08804000, """    const u32 self = argument(ctx, 0);
    pass_a(ctx, 0, self + 4u);
    call_pointer(rt, ctx, word(rt, self), {});
""")
    assert "call_pointer(game, word(game, self), {self + 4u})" in text


def test_nothing_is_left_in_the_registers_after_a_call():
    text = body(0x08804000, """    const u32 self = argument(ctx, 0);
    pass_a(ctx, 0, self + 4u);
    call(rt, ctx, 0x08804040u, {self});
    call_pointer(rt, ctx, word(rt, self), {});
""")
    assert "call_pointer(game, word(game, self), {})" in text


def test_a_register_that_only_the_path_to_the_call_sets():
    text = body(0x08804000, """    const u32 self = argument(ctx, 0);
    bool last = false;
    call(rt, ctx, 0x08804040u, {self});
    if (word(rt, self) != 0u) {
        pass_a(ctx, 0, self);
        last = true;
    }
    if (last) call_pointer(rt, ctx, word(rt, self), {});
    put(rt, self, 0u);
""")
    assert "call_pointer(game, word(game, self), {self})" in text


def test_what_may_not_run():
    text = "if (a == 0 && call(x) != 0) call(y);"
    assert may_not_run(text, 0, text.index(") != 0")) and not may_not_run("call(a ? b : c)", 0, 14)
    assert not may_not_run("(a && b) + call(x)", 0, 17) and may_not_run("x = a ? call(b) : call(c)", 0, 24)


def test_a_result_before_a_call_that_may_not_run():
    text = body(0x08804000, """    const u32 self = argument(ctx, 0);
    const u32 ready = word(rt, self);
    give(ctx, ready);
    if (ready == 0u && call(rt, ctx, 0x08804040u, {self}) != 0u) put(rt, self, 1u);
""")
    assert "result = ready;" in text and "(result = static_cast<u32>(func_08804040(game, self))) != 0u" in text


def test_the_middle_of_a_function_is_no_callee():
    assert "middle of a function" in reason(0x08804000, "    call(rt, ctx, 0x08804044u, {argument(ctx, 0)});\n")


def test_a_value_does_not_move_past_a_change_of_what_it_reads():
    text = body(0x08804010, """    give(ctx, (argument(ctx, 1) << 2) + argument(ctx, 0));
    pass_a(ctx, 1, argument(ctx, 1) + argument(ctx, 0));
    put(rt, given(ctx) + 0x44u, 1u);
    put(rt, argument(ctx, 1) + 0x40u, 0u);
""")
    assert re.search(r"(\w+) = \(a1 << 2\) \+ a0;", text), text


def test_the_float_of_a_call_through_a_pointer_that_the_register_held():
    text = body(0x08804030, """    const u32 self = argument(ctx, 0);
    call_virtual(rt, ctx, self, 0x14u, {self});
    const float period = given_float(ctx);
    give_float(ctx, period + 1.0f);
""", kind="Float")
    assert "call_virtual(game, self, 0x14u, {self}).f0;" in text and ".v0" not in text


def test_the_float_of_one_of_two_calls_through_pointers():
    text = body(0x08804030, """    const u32 self = argument(ctx, 0);
    if (self != 0u) {
        call_virtual(rt, ctx, self, 0x14u, {self});
    } else {
        call_pointer(rt, ctx, word(rt, 0x08C00000u), {self});
    }
    give_float(ctx, given_float(ctx) + 1.0f);
""", kind="Float")
    assert text.count(".f0;") == 2 and ".v0" not in text


def test_what_the_registers_hold_at_a_call_through_a_pointer_in_the_middle():
    text = """    const u32 self = argument(ctx, 0);
    const u32 table = word(rt, self);
    const u32 method = word(rt, table + 0x14u);
    {}
    const u32 low = call(rt, ctx, method, {{self}});
    give(ctx, low + {});
"""
    assert "low_word_before(game, table);\n    const u32 low = call_address(game, method, {self}).v0;" in body(0x08804000, text.format("give(ctx, table);", "1u"))
    itself = body(0x08804000, text.format("give(ctx, method);", "1u"))
    assert "call_pointer(game, method, {self}).v0" in itself and "word_before" not in itself
    both = body(0x08804000, text.format("give_pair(ctx, method, table);", "given_high(ctx)"))
    assert "high_word_before(game, table);" in both and "call_pointer(game, method, {self})" in both
    assert "high_word_before" not in body(0x08804000, text.format("give_pair(ctx, method, table);", "1u"))


def test_a_pair_of_words_before_a_last_call_through_a_pointer():
    text = """    const u32 self = argument(ctx, 0);
    const u32 table = word(rt, self);
    const u32 method = word(rt, table + 0x14u);
    give_pair(ctx, method, table);
    tail_call(ctx, method, {self});
"""
    assert body(0x08804000, text).endswith("    return call_pointer(game, method, {self}).v0;\n}\n")


def test_a_register_that_only_passes_through_is_left_alone():
    """The function has one parameter; a1 and a2 hold what its caller left there, which the method may read, and a3 is a word it only stored."""
    assert "call_pointer(game, word(game, self), {self});" in body(0x08804020, """    const u32 self = argument(ctx, 0);
    pass_a(ctx, 3, word(rt, self + 8u));
    call_pointer(rt, ctx, word(rt, self), {self});
""", kind="Void")
    assert "call_address(game, word(game, method), {self});" in body(0x08804020, """    const u32 self = argument(ctx, 0);
    const u32 method = word(rt, self);
    call(rt, ctx, word(rt, method), {self, argument(ctx, 1), argument(ctx, 2), word(rt, self + 8u)});
""", kind="Void")
    after = body(0x08804020, """    const u32 self = argument(ctx, 0);
    call(rt, ctx, 0x08804040u, {self});
    pass_a(ctx, 0, self);
    pass_a(ctx, 2, 5u);
    call_pointer(rt, ctx, word(rt, self), {});
""", kind="Void")
    assert "{self, 0u, 5u}" in after  # after a call a1 holds nothing that anybody can use


def test_a_register_nobody_reads_before_one_that_the_callee_reads():
    assert "func_08804090(game, self, 0u, 7u);" in body(0x08804020, """    const u32 self = argument(ctx, 0);
    call(rt, ctx, 0x08804090u, {self, argument(ctx, 1), 7u});
""", kind="Void")


def test_an_own_argument_before_one_that_is_handed_on():
    text = """    const u32 object = word(rt, argument(ctx, 1));
    call(rt, ctx, word(rt, object + 0xCu), {object});
"""
    assert "{object, a1, a2}" in body(0x08804090, text, kind="Void")


def test_what_v0_holds_when_a_declaration_stands_between():
    text = """    const u32 self = argument(ctx, 0);
    const u32 table = word(rt, self);
    give(ctx, table);
    const u32 method = word(rt, table + 0x14u);
    tail_call(ctx, method, {self});
"""
    assert body(0x08804000, text).endswith("    low_word_before(game, table);\n    return call_address(game, method, {self}).v0;\n}\n")


def test_what_v0_holds_is_still_there_for_a_test():
    text = body(0x08804000, """    const u32 self = argument(ctx, 0);
    give(ctx, word(rt, self + 4u));
    if (given(ctx) != 0u) call(rt, ctx, given(ctx), {self});
    give(ctx, 1u);
""")
    assert re.search(r"(\w+) = word\(game, self \+ 4u\);\n    if \(\1 != 0u\) call_pointer\(game, \1, \{self\}\);", text), text


def test_what_v0_holds_at_a_float_call_through_its_own_pointer():
    text = body(0x08804030, """    const u32 self = argument(ctx, 0);
    const u32 method = word(rt, self + 4u);
    give(ctx, method);
    const float one = call_float(rt, ctx, method, {self});
    give_float(ctx, one + 1.0f);
""", kind="Float")
    assert "low_word_before(game, method);" in text or "call_pointer(game, method" in text


def test_what_v0_holds_on_each_way_to_a_last_call():
    text = body(0x08804000, """    const u32 self = argument(ctx, 0);
    u32 target = 0u;
    if (self != 0u) {
        const u32 entry = word(rt, self) + 4u;
        target = word(rt, entry);
        give(ctx, entry);
    } else {
        target = word(rt, 0x08C00000u);
        give(ctx, 0u);
    }
    tail_call(ctx, target, {self});
""")
    assert "low_word_before(game, entry);" in text and "low_word_before(game, 0u);" in text


def test_what_a_function_leaves_in_the_registers_for_a_callee():
    text = """    const u32 self = argument(ctx, 0);{}
    give(ctx, call(rt, ctx, 0x08804000u, {{self, self + 4u}}));
"""
    assert "leaves registers" in reason(0x08804000, text.format("  // a callee of the original sees this function's registers"))


def test_a_pointer_that_is_the_result_when_it_is_null():
    text = body(0x08804000, """    const u32 self = argument(ctx, 0);
    call(rt, ctx, 0x08804000u, {self});
    const u32 method = word(rt, self + 4u);
    give(ctx, method);
    if (method != 0u) call_pointer(rt, ctx, method, {self});
""")
    assert "return method;" in text or "result = method;" in text, text
