import pytest

from tools.typed_memory import analyse_sources, expand_accessors, rewrite, structs
from tools.types import ELF, ROOT, TABLE, parse_hand, write_table

A, B, C, D = 0x08940000, 0x08940100, 0x08940200, 0x08940300
WHEEL = "for (u32 n = 0u; n < 4u; ++n) {\nconst u32 w = word(game, self + 8u) + n * 0x20u + 0x70u;\nput_float(game, w + 0x14u, 1.0f);\n}\n"
NAMES = f"name\t{A:08X}.0\tCar\ttest\nname\t{A:08X}.0->0x8\tState\ttest\nname\t{A:08X}.w\tWheel\ttest\nfield\t{A:08X}.0\t0x8\tstate\ttest\nfield\t{A:08X}.0->0x8\t0x70\twheels\ttest\n"


def function(address, parameters, body, kind="Void"):
    listed = "".join(f", {p}" if " " in p else f", u32 {p}" for p in parameters)
    return f"GT_FUNCTION(0x{address:08X}u, func_{address:08X}, {kind}, (Game &game{listed})) {{\n{body}\n}}\n"


def rewritten(*functions, hand="", file="src/a.cpp"):
    sources = {file: "".join(functions)}
    return rewrite(sources[file], file, analyse_sources(sources, hand=parse_hand(hand)))


def body(text, address):
    start = text.index(f"GT_FUNCTION(0x{address:08X}u")
    rest = text[text.index("{\n", start) + 2:].partition("GT_FUNCTION(")[0]
    return rest[:rest.rindex("\n}\n")]


def one(line, before="", hand=NAMES, parameters=("self",)):
    """What becomes of one line of a function that gets a car (its state at 8 has four wheels at 0x70)."""
    result = rewritten(function(A, parameters, WHEEL + before + line), hand=hand)
    return body(result.text, A).splitlines()[4 + before.count("\n"):], result


@pytest.mark.parametrize("line, expected", [
    ("put_float(game, self + 0x14u, 2.0f);", "self->f14 = 2.0f;"),
    ("put(game, self + 0x18u, 5u);", "self->f18 = 5u;"),
    ("const float x = -(a * 2.0f);", "const float x = -(a * 2.0f);"),
    ("put8(game, self + 0x1Cu, value);", "self->f1C = value;"),
    ("put16(game, self + 0x1Eu, value & 7u);", "self->f1E = value & 7u;"),
    ("const float x = float_at(game, self + 0x14u) * 2.0f;", "const float x = self->f14 * 2.0f;"),
    ("const u32 x = word(game, self);", "const u32 x = self->f0;"),
    ("const s32 x = s16_at(game, self + 0x20u);", "const s32 x = self->f20;"),
    ("const u32 x = u8_at(game, self + 0x1Cu);", "const u32 x = self->f1C;"),
    ("if (u8_at(game, self + 0x1Cu) == 3u) return;", "if (self->f1C == 3u) return;"),
    ("put(game, self, word(game, self) + 1u);", "self->f0 += 1u;"),
    ("put_float(game, word(game, self + 8u) + 0x10u, float_at(game, word(game, self + 8u) + 0x14u));", "self->state->f10 = self->state->f14;"),
    ("put_float(game, word(game, self + 8u) + 0x70u + 0x20u * i + 0x14u, 0.0f);", "self->state->wheels[i].f14 = 0.0f;"),
    ("const u32 state = word(game, self + 8u);", "const Ptr<State> state = self->state;"),
    ("const u32 wheel = word(game, self + 8u) + 0x70u;", "const Ptr<Wheel> wheel = address_of(self->state->wheels[0u]);"),
])
def test_an_access_becomes_a_field(line, expected):
    assert one(line)[0] == [expected]


@pytest.mark.parametrize("line, expected", [  # `self + 0x14` is a float here, `self` a word, `self + 0x1C` a byte
    ("put(game, self + 0x14u, 0u);", "self->f14 = 0.0f;"),
    ("put(game, self + 0x14u, std::bit_cast<u32>(x * 2.0f));", "self->f14 = x * 2.0f;"),
    ("put(game, self + 0x14u, word(game, self + 0x24u));", "bits(self->f14) = self->f24;"),
    ("const u32 raw = word(game, self + 0x14u);", "const u32 raw = bits(self->f14);"),
    ("const u32 raw = std::bit_cast<u32>(float_at(game, self + 0x14u));", "const u32 raw = bits(self->f14);"),
    ("const s32 count = s32_at(game, self);", "const s32 count = signed_of(self->f0);"),
    ("const float y = float_of(word(game, self));", "const float y = float_of(self->f0);"),
])
def test_a_field_used_as_another_kind(line, expected):
    before = "put_float(game, self + 0x14u, 1.0f);\nput(game, self, 1u);\nput(game, self + 0x24u, 1u);\n"
    assert one(line, before)[0] == [expected]


@pytest.mark.parametrize("line, expected", [
    ("const auto x = u8_at(game, self + 0x1Cu);", "const auto x = u32(self->f1C);"),
    ("const float x = i != 0u ? float_at(game, self + 0x14u) : 0.0f;", "const float x = i != 0u ? float(self->f14) : 0.0f;"),
    ("const float x = i != 0u ? 0.0f : float_at(game, self + 0x14u);", "const float x = i != 0u ? 0.0f : float(self->f14);"),
    ("const float x = std::max(float_at(game, self + 0x14u), 0.0f);", "const float x = std::max(float(self->f14), 0.0f);"),
    ("const auto get = [&] { return float_at(game, self + 0x14u); };", "const auto get = [&] { return float(self->f14); };"),
    ("const u32 x = u8_at(game, self + 0x1Cu) << 24;", "const u32 x = u32(self->f1C) << 24;"),
    ("const bool x = u8_at(game, self + 0x1Cu) < count;", "const bool x = u32(self->f1C) < count;"),
    ("const float x = static_cast<float>(u8_at(game, self + 0x1Cu));", "const float x = static_cast<float>(self->f1C);"),
])
def test_a_value_where_a_reference_would_not_do(line, expected):
    assert one(line)[0] == [expected]


def test_the_parameters_and_what_is_passed_on():
    result = rewritten(function(A, ["self"], WHEEL + "func_08940100(game, word(game, self + 8u), word(game, self + 8u) + 0x90u);\nfunc_08940200(game, self);\nfunc_08940100(game, state_of(3u), 0u);"),
                       function(B, ["state", "wheel"], "put_float(game, state + 0x10u, float_at(game, wheel + 0x14u));"),
                       function(C, ["self", "s32 n"], "put(game, self + 4u, 1u);"), hand=NAMES)
    assert "(Game &game, Ptr<State> state, Ptr<Wheel> wheel)) {" in result.text and "(Game &game, Ptr<Car> self, s32 n)) {" in result.text
    assert body(result.text, A).splitlines()[4:] == ["func_08940100(game, self->state, address_of(self->state->wheels[1u]));", "func_08940200(game, self);", "func_08940100(game, state_of(3u), 0u);"]
    assert body(result.text, B) == "state->f10 = wheel->f14;"
    assert "const Ptr<Wheel> w = address_of(self->state->wheels[n]);\nw->f14 = 1.0f;" in body(result.text, A)


def test_a_returned_pointer_and_a_list_of_numbers():
    result = rewritten(function(A, ["self"], WHEEL), function(B, ["self"], "return word(game, self + 8u) + 0x70u;", "Word"),
                       function(C, ["self", "list"], "func_08940000(game, self);\nput(game, func_08940100(game, self) + 8u, 1u);\nfor (u32 i = 0u; i < 3u; ++i) put_float(game, list + i * 4u + 4u, float_at(game, list));"), hand=NAMES)
    assert body(result.text, C).splitlines()[1:] == ["Ptr<Wheel>(func_08940100(game, self))->f8 = 1u;", "for (u32 i = 0u; i < 3u; ++i) list[i + 1u] = *list;"]
    assert "Ptr<Car> self, Ptr<float> list" in result.text


def test_what_is_left_and_why():
    lines, result = one("put_float(game, self + where, 1.0f);\nput(game, 0x08CF2A40u, 1u);\nput(game, frame.at(0x10u), 1u);\nput8(game, self + 0x15u, 1u);", "Frame frame(game, 0x20u);\nput(game, self + 0x14u, 1u);\n")
    assert lines == ["put_float(game, self + where, 1.0f);", "put(game, 0x08CF2A40u, 1u);", "put(game, frame.at(0x10u), 1u);", "put8(game, self + 0x15u, 1u);"]
    assert [(why, text) for _, why, text in result.left] == [("an offset computed at run time", "self + where"), ("a global", "0x08CF2A40u"), ("the stack", "frame.at(0x10u)"), ("no field there", "self + 0x15u")]
    assert result.fields == 3 and result.functions == [A]


def test_the_short_names_for_a_read_go_away():
    source = function(A, ["self"], "const auto f = [&](u32 address) { return float_at(game, address); };\nput_float(game, self + 4u, f(self + 8u) * f(word(game, self) + 4u));")
    assert expand_accessors(source) == function(A, ["self"], "put_float(game, self + 4u, float_at(game, self + 8u) * float_at(game, word(game, self) + 4u));")
    said = source.replace("const auto f", "// f of the car\nconst auto f")
    assert expand_accessors(said) == expand_accessors(source).replace("put_float", "// f of the car\nput_float", 1)
    passed_on = function(A, ["self"], "const auto f = [&](u32 address) { return float_at(game, address); };\nstd::for_each(a, b, f);\nput_float(game, self, f(self));")
    assert expand_accessors(passed_on) == passed_on


def test_a_pointer_that_steps():
    lines, _ = one("Ptr = 1;\nu32 wheel = word(game, self + 8u) + 0x70u;\nfor (u32 k = 0u; k < 4u; ++k, wheel += 0x20u) put_float(game, wheel + 0x14u, 1.0f);\nu32 at = list;\nput_float(game, at, 0.0f);\nat += 4u;", parameters=("self", "list"))
    assert lines[1:] == ["Ptr<Wheel> wheel = address_of(self->state->wheels[0u]);", "for (u32 k = 0u; k < 4u; ++k, ++wheel) wheel->f14 = 1.0f;", "Ptr<float> at = list;", "*at = 0.0f;", "++at;"]


def test_a_variable_that_gets_another_object():
    lines, _ = one("u32 wheel = word(game, self + 8u) + 0x70u;\nput(game, wheel + 8u, 1u);\nif (n != 0u) wheel = word(game, self + 8u) + 0x90u;\nput(game, wheel + 8u, 2u);")
    assert lines[2:] == ["if (n != 0u) wheel = address_of(self->state->wheels[1u]);", "wheel->f8 = 2u;"]


def test_a_number_that_the_text_could_take_for_a_declaration():
    lines, _ = one("u32 a = list;\na -= 4u;\nfor (u32 k = 0u; k < 4u; ++k) {\nput_float(game, a + k * 4u, 1.0f);\n}\nput(game, self + 0x18u, std::bit_cast<u32>(1.0f));", parameters=("self", "list"))
    assert lines[3:] == ["Ptr<float>{a}[k] = 1.0f;", "}", "self->f18 = std::bit_cast<u32>(1.0f);"]


def test_a_parameter_without_a_name_and_one_of_a_lambda():
    result = rewritten(function(A, ["self"], WHEEL + "func_08940100(game, self, 3u, self);"), "GT_FUNCTION(0x08940100u, func_08940100, Void, (Game &game, u32, u32 count, u32 car)) {\nput(game, car + 4u, count);\n}\n",
                       function(C, ["self"], "const u32 base = word(game, self + 8u);\nconst auto low = [&](u32 base) { return word(game, base + 4u) + 1u; };\nput(game, base + 0x20u, low(self));\nfunc_08940000(game, self);"), hand=NAMES)
    assert "(Game &game, Ptr<Car>, u32 count, Ptr<Car> car)) {" in result.text
    assert body(result.text, C).splitlines()[:3] == ["const Ptr<State> base = self->state;", "const auto low = [&](Ptr<Car> base) { return base->f4 + 1u; };", "base->f20 = low(self);"]


ROW = "for (u32 i = 0u; i < 4u; ++i) {\n%s\nput_float(game, row + 0x13A0u, float_at(game, row + 0x100u) + float_at(game, row + 0x104u));\n}"


@pytest.mark.parametrize("line, index", [
    ("const u32 row = self + i * 4u;", "i"), ("const u32 row = self + (i >> 1u) * 4u;", "i >> 1u"), ("const u32 row = row_of(i >> 1);", "i >> 1"),
])
def test_a_row_of_several_arrays_goes_away(line, index):
    lines, _ = one("const auto row_of = [&](u32 n) { return self + n * 4u; };\n" + ROW % line)
    term = index if index == "i" else f"({index})"
    assert lines[-3:] == ["for (u32 i = 0u; i < 4u; ++i) {", f"self->f13A0[{index}] = self->f100[{index}] + self->f100[{term} + 1u];", "}"]


@pytest.mark.parametrize("line", ["const u32 row = self + i * 4u; i += step(game);", "u32 row = self + i * 4u;", "const u32 row = word(game, self + 8u) + i * 4u;"])
def test_a_row_that_could_be_another_later_stays(line):
    lines, _ = one(ROW % line)
    assert any("row = " in x for x in lines) and any("row + 0x13A0u" in x for x in lines)


def test_a_name_declared_twice():
    loop = "for (u32 i = 0u; i < 4u; ++i) {\nconst u32 wheel = wheel_of(i);\nput_float(game, wheel + 0x14u, 1.0f);\n}\n"
    lines, _ = one("const auto wheel_of = [&](u32 i) { return word(game, self + 8u) + 0x70u + i * 0x20u; };\n" + loop + loop)
    assert lines[2:4] == ["const Ptr<Wheel> wheel = wheel_of(i);", "wheel->f14 = 1.0f;"] and lines[2:4] == lines[6:8]


def test_a_row_function_goes_away_with_its_last_use():
    lines, _ = one("const auto row_of = [&](u32 n) { return self + n * 4u; };\n" + ROW % "const u32 row = row_of(i);")
    assert lines[0].startswith("for (") and "row" not in "".join(lines)


@pytest.mark.parametrize("line, expected", [
    ("put8(game, self + 0x1Cu, u8_at(game, self + 0x1Du));", "self->f1C = self->f1D;"),
    ("put8(game, self + 0x1Cu, u8_at(game, self + 0x1Cu) + u8_at(game, self + 0x1Du));", "self->f1C += self->f1D;"),
    ("put_float(game, self + 0x14u, float_at(game, self + 0x14u) + x * y);", "self->f14 += x * y;"),
    ("put_float(game, self + 0x14u, float_at(game, self + 0x14u) + x - y);", "self->f14 = self->f14 + x - y;"),
    ("put_float(game, self + 0x14u, float_at(game, self + 0x14u) - x * y);", "self->f14 -= x * y;"),
    ("put_float(game, self + 0x14u, float_at(game, self + 0x14u) - x + y);", "self->f14 = self->f14 - x + y;"),
    ("put_float(game, self + 0x14u, float_at(game, self + 0x14u) * (x + y));", "self->f14 *= (x + y);"),
    ("put_float(game, self + 0x14u, float_at(game, self + 0x14u) * x * y);", "self->f14 = self->f14 * x * y;"),
    ("put(game, self + 0x18u, word(game, self + 0x18u) & 0xFFu);", "self->f18 &= 0xFFu;"),
    ("put(game, self + 0x18u, word(game, self + 0x18u) | 1u << n);", "self->f18 |= 1u << n;"),
    ("put(game, self + 0x18u, word(game, self + 0x18u) + next(game));", "self->f18 = self->f18 + next(game);"),
    ("put(game, self + 0x18u, u8_at(game, self + 0x1Cu) - u8_at(game, self + 0x1Du));", "self->f18 = u32(self->f1C) - self->f1D;"),
])
def test_a_field_changed_in_place(line, expected):
    assert one(line, "put_float(game, self + 0x14u, 1.0f);\nput(game, self + 0x18u, 1u);\nput8(game, self + 0x1Cu, 1u);\nput8(game, self + 0x1Du, 1u);\n")[0] == [expected]


BUMP = "const auto bump = [&] { put(game, self + 8u, 0u); return 1.0f; };\nconst auto twice = [&](float x) { return x * 2.0f; };\ns32 i = -1;\nput(game, self + 0x18u, 1u);\nput8(game, self + 0x1Cu, 1u);\nput16(game, self + 0x20u, 1u);\n"


@pytest.mark.parametrize("line, expected", [  # a call on the right would run before the pointer on the left is read
    ("put_float(game, word(game, self + 8u) + 0x10u, next(game, self));", "put_float(game, self->state + 0x10u, next(game, self));"),
    ("put_float(game, word(game, self + 8u) + 0x10u, bump());", "put_float(game, self->state + 0x10u, bump());"),
    ("put_float(game, word(game, self + 8u) + 0x10u, twice(x));", "self->state->f10 = twice(x);"),
    ("put_float(game, self + 0x14u, next(game, self));", "self->f14 = next(game, self);"),
    ("put_float(game, self + 0x14u, float_at(game, self + 0x14u) + bump());", "self->f14 = self->f14 + bump();"),
    ("put_float(game, self + 0x14u, float_at(game, self + 0x14u) + twice(x));", "self->f14 += twice(x);"),
])
def test_what_a_call_could_change_is_read_before_it(line, expected):
    assert one(line, "put_float(game, self + 0x14u, 1.0f);\n" + BUMP)[0] == [expected]


@pytest.mark.parametrize("line, expected", [  # a byte is an `int` beside a signed number, and `u8_at` gave a `u32`
    ("const float x = i - u8_at(game, self + 0x1Cu);", "const float x = i - u32(self->f1C);"),
    ("const float x = static_cast<float>(u8_at(game, self + 0x1Cu) + i);", "const float x = static_cast<float>(u32(self->f1C) + i);"),
    ("const u32 x = 5u - u8_at(game, self + 0x1Cu);", "const u32 x = 5u - self->f1C;"),
    ("const u32 x = u8_at(game, self + 0x1Cu) + 5u;", "const u32 x = self->f1C + 5u;"),
    ("const float x = u16_at(game, self + 0x22u) - 1;", "const float x = u32(u16(self->f22)) - 1;"),
    ("const u32 x = u16_at(game, self + 0x22u);", "const u32 x = u16(self->f22);"),
])
def test_a_narrow_number_keeps_its_sign(line, expected):
    assert one(line, BUMP + "const s32 y = s16_at(game, self + 0x22u), z = s16_at(game, self + 0x22u);\n")[0][-1:] == [expected]


@pytest.mark.parametrize("line, expected", [
    ("put(game, self + 0x14u, std::bit_cast<u32>(i));", "bits(self->f14) = std::bit_cast<u32>(i);"),
    ("put(game, self + 0x14u, std::bit_cast<u32>(y));", "self->f14 = y;"),
])
def test_the_bits_of_a_whole_number_are_not_the_number(line, expected):
    assert one(line, "put_float(game, self + 0x14u, 1.0f);\nconst float y = 2.0f;\n" + BUMP)[0] == [expected]


def test_what_a_lambda_gets():
    lines, _ = one("const auto load_of = [&](u32 wheel, float x) { return float_at(game, wheel + 0x14u) * x; };\nconst auto fix = [&](u32 wheel) { put_float(game, wheel + 0x14u, 0.0f); };\n"
                   "put_float(game, self + 0x14u, load_of(word(game, self + 8u) + 0x90u, float_at(game, self + 0x14u)));\nfix(word(game, self + 8u) + 0x70u);")
    assert lines == ["const auto load_of = [&](Ptr<Wheel> wheel, float x) { return wheel->f14 * x; };", "const auto fix = [&](Ptr<Wheel> wheel) { wheel->f14 = 0.0f; };",
                     "self->f14 = load_of(address_of(self->state->wheels[1u]), self->f14);", "fix(address_of(self->state->wheels[0u]));"]


def test_a_variable_called_bits():
    lines, _ = one("const u32 bits = 3u;\nput(game, self + 0x14u, word(game, self + 0x14u) & bits);", "put_float(game, self + 0x14u, 1.0f);\n")
    assert lines[1] == "gt::bits(self->f14) = gt::bits(self->f14) & bits;"


def test_the_single_type_of_the_drive_train():
    lines, _ = one("const Single x = single_at(game, self + 0x14u) + y;\nput_single(game, self + 0x14u, single_at(game, self + 0x14u));\nput_single(game, self + 0x14u, x * y);")
    assert lines == ["const Single x = Single(self->f14) + y;", "self->f14 = self->f14;", "self->f14 = float(x * y);"]


def test_a_variable_that_moves_keeps_its_type_and_one_that_shares_its_line_does_not():
    lines, _ = one("u32 at = word(game, self + 8u);\nat += 4u;\nput_float(game, at + 0x10u, 1.0f);\nconst u32 a = word(game, self + 8u), b = 1u;\nput_float(game, a + 0x20u, 1.0f);")
    assert lines[0] == "u32 at = self->state;" and lines[3:5] == ["const Ptr<State> a = self->state;", "const u32 b = 1u;"]
    assert lines[2] == "put_float(game, at + 0x10u, 1.0f);" and lines[5] == "a->f20 = 1.0f;"


def test_comments_and_other_functions_stay_as_they_are():
    outside = "GT_FUNCTION(0x08990000u, func_08990000, Void, (Game &game, u32 self)) {\n    put(game, self + 4u, 1u);  // word(game, self)\n}\n"
    source = "// word(game, self + 8u) of a car\n" + function(A, ["self"], "put(game, self + 4u, 1u);  // word(game, self + 4u)") + outside
    result = rewrite(source, "src/a.cpp", analyse_sources({"src/a.cpp": source.replace(outside, "")}))
    assert result.text.startswith("// word(game, self + 8u) of a car\n") and result.text.endswith(outside)
    assert "self->f4 = 1u;  // word(game, self + 4u)" in result.text


@pytest.mark.skipif(not (ROOT / ELF).exists(), reason="needs the user's EBOOT")
def test_the_structs_are_the_ones_of_the_table():
    assert write_table(structs()[1].types) == (ROOT / TABLE).read_text()


def test_a_source_includes_the_headers_of_the_structs_it_uses():
    source = '#include "gt/game/typed.hpp"\n' + function(A, ["self"], "put(game, self + 4u, 1u); put_float(game, word(game, self + 8u) + 0x10u, 1.0f);")
    builder = analyse_sources({"src/a.cpp": source})
    page_of = {name: f"{n:04X}.hpp" for n, name in enumerate(sorted(builder.types.classes))}
    assert len(page_of) == 2
    assert rewrite(source, "src/a.cpp", builder, page_of).text.startswith('#include "gt/types/0000.hpp"\n#include "gt/types/0001.hpp"\n#include "gt/game/typed.hpp"\n')


def test_a_character_stays_a_character():
    source = function(A, ["self"], "put8(game, self + 4u, '0'); u32 digit = u8_at(game, self + 5u) - '0', other = 1u; put8(game, self + 6u, ';'); put8(game, self + 7u, '\\n'); // '1' and \"2\"")
    result = rewrite(source, "src/a.cpp", analyse_sources({"src/a.cpp": source}))
    for part in ("self->f4 = '0';", "u32(self->f5) - '0', other", "self->f6 = ';';", "self->f7 = '\\n';", "// '1' and \"2\""):
        assert part in result.text
