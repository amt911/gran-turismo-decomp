"""tools.native_frames: which stack frames can be this program's own, and the rewriting of them."""

from __future__ import annotations

from tools.native_frames import convert, stack_readers, variadics

A = 0x08900000


def function(body: str, address: int = A, name: str = "func_08900000") -> str:
    return f"GT_FUNCTION(0x{address:08X}u, {name}, Word, (Game &game, u32 self)) {{\n{body}\n}}\n"


def test_a_frame_of_known_size_whose_places_are_named_by_their_offset():
    source = function("    Frame frame(game, 0x20u);\n    put(game, frame.at(4u), self);\n    frame.close();\n    return word(game, frame.at(4u));")
    done = convert(source, set())
    assert "    GT_FRAME(0x20u);\n    put(game, frame.at(4u), self);" in done.text and done.converted == 1 and done.left == []


def test_const_and_the_full_name_of_the_class():
    assert "    GT_FRAME(0x10u);\n" in convert(function("    const Frame frame(game, 0x10u);\n    return 0u;"), set()).text
    assert "    GT_FRAME(0x10u);\n" in convert(function("    gt::Frame frame(game, 0x10u);\n    return 0u;"), set()).text


def test_another_name_becomes_frame_unless_there_is_one():
    done = convert(function("    const Frame original_frame(game, 0x20u);\n    return fill(game, original_frame.at(8u));"), set())
    assert "GT_FRAME(0x20u);\n    return fill(game, frame.at(8u));" in done.text
    two = function("    Frame frame(game, 0x20u);\n    {\n        Frame scratch(game, 0x10u);\n        fill(game, scratch.at(0u), frame.at(0u));\n    }\n    return 0u;")
    done = convert(two, set())
    assert "GT_FRAME(0x20u)" in done.text and "Frame scratch(game, 0x10u);" in done.text
    assert done.left == [(A, "the name frame is taken: scratch")]


def test_a_function_that_reads_its_callers_frame_keeps_its_own_and_so_do_its_callers():
    source = function("    Frame frame(game, 0x20u);\n    put(game, frame.at(0u), 9u);\n    return func_08900100(game, 1u, 2u, 3u, 4u, 5u, 6u, 7u, 8u);")
    assert convert(source, {0x08900100}).left == [(A, "func_08900100 takes arguments from this frame")]
    assert convert(source, {A}).left == [(A, "it takes arguments from its caller's frame")]
    by_address = function("    Frame frame(game, 0x20u);\n    return call_address(game, 0x08900100u, {1u});")
    assert convert(by_address, {0x08900100}).left == [(A, "func_08900100 takes arguments from this frame")]


def test_a_call_through_a_pointer_with_every_register_taken_may_pass_more_in_the_frame():
    eight = "{self, 1u, 2u, 3u, 4u, 5u, 6u, word(game, self + 4u)}"
    source = function(f"    Frame frame(game, 0x20u);\n    put(game, frame.at(0u), 9u);\n    call_virtual(game, self, 0x10u, {eight});\n    return 0u;")
    assert convert(source, set()).left == [(A, "a call through a pointer may take arguments from this frame")]
    nothing_there = function(f"    Frame frame(game, 0x20u);\n    put(game, frame.at(8u), 9u);\n    call_virtual(game, self, 0x10u, {eight});\n    return 0u;")
    assert convert(nothing_there, set()).left == []


def test_a_place_past_the_end_of_the_frame():
    source = function("    Frame frame(game, 0x20u);\n    return word(game, frame.at(0x20u));")
    assert convert(source, set()).left == [(A, "it names a place past its end: 0x20")]


def test_a_size_that_is_not_a_number_or_a_frame_that_is_passed_on():
    assert convert(function("    Frame frame(game, bytes);\n    return 0u;"), set()).left == [(A, "its size is worked out: bytes")]
    passed = function("    Frame frame(game, 0x20u);\n    gt::throw_call(frame, game.ctx, 0x08B5AEDCu, 0x08C76978u, {0u});\n    return 0u;")
    assert convert(passed, set()).left == [(A, "the frame itself is passed on: gt::throw_call(frame")]
    assert "(void)" not in convert(function("    Frame frame(game, 0x20u);\n    (void)frame;\n    return 0u;"), set()).text


def test_a_frame_below_one_that_is_left_open():
    source = function("    ::new (storage) Frame(game, 0x30u);  // never closed\n    {\n        Frame scratch(game, 0x10u);\n        put(game, scratch.at(0u), 1u);\n    }\n    return 0u;")
    assert convert(source, set()).left == [(A, "it is below a frame that is left open")]


def test_saved_registers_take_any_frame():
    source = function("    Frame frame(game, 0x20u);\n    const Saved saved(game, frame, {{16u, 0x0u}, {31u, 0x4u}});\n    return 0u;")
    assert convert(source, set()).left == []


def test_what_is_in_a_comment_or_a_string_is_not_code():
    source = function('    // Frame frame(game, 0x20u); as before\n    Frame frame(game, 0x20u);  // the frame, func_08900100\n    return 0u;')
    done = convert(source, {0x08900100})
    assert done.converted == 1 and "// Frame frame(game, 0x20u); as before" in done.text


def test_functions_of_the_old_kind_and_helpers_are_left():
    source = "static u32 helper(Runtime &rt, AllegrexContext &ctx) {\n    GuestFrame frame(ctx, 0x20u);\n    return 0u;\n}\n"
    assert convert(source, set()).text == source
    helper = "static u32 helper(Game &game) {\n    Frame frame(game, 0x20u);\n    return func_08900100(game);\n}\n"
    assert convert(helper, {0x08900100}).left == [(0, "func_08900100 takes arguments from this frame")] and "GT_FRAME" in convert(helper, set()).text


def test_stack_readers_of_the_original():
    addiu, lw = 0x27BD0000, 0x8FA00000
    reader = [addiu | 0xFFE0, lw | (2 << 16) | 0x20, 0x03E00008, addiu | 0x20]
    own = [addiu | 0xFFE0, lw | (2 << 16) | 0x1C, 0x03E00008, addiu | 0x20]
    leaf = [lw | (2 << 16) | 0x4, 0x03E00008, 0]
    address_of = [addiu | 0xFFE0, 0x27A40000 | 0x24, 0x03E00008, addiu | 0x20]
    words = {1: reader, 2: own, 3: leaf, 4: address_of}
    assert stack_readers(words, words.get) == {1, 3, 4}


def test_variadic_functions_of_the_original():
    addiu, sw = 0x27BD0000, 0xAFA00000
    list_at_the_end = [addiu | 0xFFC0, sw | (11 << 16) | 0x3C, 0x03E00008, addiu | 0x40]
    another_place = [addiu | 0xFFC0, sw | (11 << 16) | 0x38, 0x03E00008, addiu | 0x40]
    another_register = [addiu | 0xFFC0, sw | (10 << 16) | 0x3C, 0x03E00008, addiu | 0x40]
    assert variadics([1, 2, 3], {1: list_at_the_end, 2: another_place, 3: another_register}.get) == {1}


def test_a_variadic_function_shares_its_frame_and_so_do_the_callers_that_fill_every_register():
    itself = function("    GT_FRAME(0x40u);\n    GT_LOCAL(u32, local_0, 0u);")
    assert "GT_SHARED_FRAME(0x40u);" in convert(itself, set(), {A: "gt_print"}).text
    full = function("    GT_FRAME(0x40u);\n    GT_LOCAL(u32, local_0, 0u);\n    gt_print(game, a, 0x08CB4780u, f(1u, 2u), 3u, 4u, 5u, 6u, 7u);", A + 4)
    done = convert(full, set(), {A: "gt_print"})
    assert "    GT_SHARED_FRAME(0x40u);\n    GT_LOCAL" in done.text and done.left == [(A + 4, "gt_print may take arguments from this frame")]
    fewer = full.replace(", 7u)", ")")
    assert convert(fewer, set(), {A: "gt_print"}).text == fewer
    old = full.replace("GT_FRAME(0x40u)", "Frame frame(game, 0x40u)")
    assert convert(old, set(), {A: "gt_print"}).text == old


def test_a_named_function_that_reads_its_callers_frame():
    source = function("    GT_FRAME(0x40u);\n    gt_reader(game, 1u);", A + 4)
    assert "GT_SHARED_FRAME" in convert(source, {A}, {}, {"gt_reader": A}).text
    assert convert(source, {A + 8}, {}, {"gt_reader": A}).text == source


def test_a_function_that_asks_which_thread_owns_its_stack():
    source = function("    GT_FRAME(0x10u);\n    const u32 index = func_08B2E13C(game, frame.at(0u));")
    done = convert(source, set())
    assert "GT_SHARED_FRAME" in done.text and done.left == [(A, "func_08B2E13C looks for the thread that owns this frame")]
    other = function("    GT_FRAME(0x10u);\n    const u32 index = func_08B2E13C(game, self);")
    assert convert(other, set()).text == other


def test_the_frame_that_the_camera_of_the_mods_looks_into():
    source = function("    GT_FRAME(0x140u);", 0x08AF1524)
    assert "GT_SHARED_FRAME(0x140u)" in convert(source, set()).text


def test_a_shared_frame_is_not_changed_again():
    source = function("    GT_SHARED_FRAME(0x40u);")
    assert convert(source, {A}, {}).text == source
