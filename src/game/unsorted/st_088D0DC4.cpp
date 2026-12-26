// Structured rewrites of functions from 088D0DC4 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/functions/088B.hpp"
#include "gt/functions/088D.hpp"
#include "gt/functions/088F.hpp"
#include "gt/functions/0893.hpp"
#include "gt/functions/08B0.hpp"
#include "gt/functions/08B4.hpp"
#include "gt/functions/08B6.hpp"
#include "gt/game/typed.hpp"
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_088D0DC4 {

using namespace gt::game::structured;

namespace {

// Copies the three words of a vector.
static void copy_vector_322(Runtime &rt, u32 to, u32 from) {
    for (u32 offset = 0u; offset < 12u; offset += 4u) put(rt, to + offset, word(rt, from + offset));
}

} // namespace

// When *gate is set and self's measured value (+0x18, +0) reaches its limit (+0x1C, +0x20), converts up to four fixed-point values of
// source and marks self (+0x5A) and re-fills the slot (+0x184) for each one that hits while the slot holds 0x481907FF.
void func_088D0DC4(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    const u32 source = argument(ctx, 2);
    const u32 gate = argument(ctx, 3);
    const u32 converter = argument(ctx, 4);
    const u32 enabled = u8_at(rt, gate);
    GuestFrame frame(ctx, 0x40u);
    give(ctx, enabled);
    if (enabled == 0u) return;

    float limit = static_cast<float>(s32_at(rt, self + 0x1Cu));
    const float limit_scale = call_float(rt, ctx, 0x088FB028u, {converter});
    limit = psp_mul(limit, limit_scale);
    float measure = static_cast<float>(s32_at(rt, self + 0x18u));
    limit = limit + float_at(rt, self + 0x20u);
    const float measure_scale = call_float(rt, ctx, 0x088FB028u, {converter});
    measure = psp_mul(measure, measure_scale);
    measure = measure + float_at(rt, self);
    if (measure < limit) return;

    give(ctx, 0x48190000u);
    for (u32 index = 0u; index != 4u; ++index) {
        const u32 raw = call(rt, ctx, 0x088D6218u, {source + 4u, index});
        const float value = static_cast<float>(signed_of(raw));
        if (value < 0.0f) continue;
        const float scaled = call_float(rt, ctx, 0x088FB0C8u, {converter}, {value});
        const u32 hit = call_full(rt, ctx, 0x088FB144u, {converter}, {scaled, float_at(rt, self + 4u), float_at(rt, self)}).v0;
        if (signed_of(hit) <= 0) continue;
        const u32 slot = self + 0x184u + index * 4u;
        const u32 current = word(rt, slot);
        give(ctx, current);
        if (current != 0x481907FFu) continue;
        const float second = float_at(rt, self + 4u);
        const float first = float_at(rt, self);
        put8(rt, self + 0x5Au, 1u);
        const float rescaled = call_float(rt, ctx, 0x088FB17Cu, {converter}, {scaled, second, first});
        const u32 next = call(rt, ctx, 0x088D0C80u, {self, gate}, {rescaled});
        put(rt, slot, next);
    }
}

} // namespace st_088D0DC4
} // namespace gt::game

namespace gt::game {

using namespace structured;
using namespace st_088D0DC4;

// Passes the three words of source (a1) as a1-a3 to 0x088D1DCC, keeping a0; v0 is source.
GT_FUNCTION(0x088D26A0u, func_088D26A0, Word, (Game &game, u32 self, u32 source)) {
    const u32 third = word(game, source + 8u);
    const u32 second = word(game, source + 4u);
    const u32 first = word(game, source);
    return func_088D1DCC(game, self, first, second, third);
}

// Returns self's vtable entry +8 (table at *(self+4)) unless the object 0x088B1330 answers exists and its virtual +8(0) is non-zero;
// then the virtual +8(0) of that object, asked for again, is tail-called.
GT_FUNCTION(0x088D2B34u, func_088D2B34, Word, (Game &game, u32 self)) {
    u32 object = 0u;
    u32 method = 0u;
    {
        Frame frame(game, 0x10u);
        const u32 fallback = word(game, word(game, word(game, self + 4u)) + 8u);
        const u32 found = func_088B1330(game);
        if (found == 0u) return fallback;
        const u32 probe = func_088B1330(game);
        const u32 answer = call_virtual(game, probe, 8u, {probe, 0u}).v0;
        if (answer == 0u) return fallback;
        object = func_088B1330(game);
        method = word(game, word(game, object) + 8u);
    }
    return call_pointer(game, method, {object, 0u}).v0;
}

// Calls 0x088FB5D8(self, 0x088DB5C4(*source), pair) with the pair {f13, f12} on the stack; returns self.
GT_FUNCTION(0x088D2D2Cu, func_088D2D2C, Word, (Game &game, u32 self, u32 source, float first, float second)) {
    Frame frame(game, 0x30u);
    const u32 value = func_088DB5C4(game, word(game, source));
    put_float(game, frame.at(0u), second);
    put_float(game, frame.at(4u), first);
    func_088FB5D8(game, self, value, frame.at(0u));
    return self;
}

// Value for self: the answer of 0x088D4E34(settings, -rolling_player_grid) when non-zero, else a byte of the found object
// (+0x1A times 5 for start type 3, +0x24 otherwise), else 0x50.
GT_FUNCTION(0x088D30B0u, func_088D30B0, Word, (Game &game, u32 self)) {
    Frame frame(game, 0x10u);
    const u32 settings = word(game, self) + 4u;
    func_088D2B34(game, self);
    u32 found = word(game, word(game, word(game, self + 4u)) + 8u);
    if (func_088B1330(game) != 0u) {
        u32 object = func_088B1330(game);
        if (call_virtual(game, object, 8u, {object, 0u}).v0 != 0u) {
            object = func_088B1330(game);
            found = call_virtual(game, object, 8u, {object, 0u}).v0;
        }
    }
    u32 value = 0u;
    if (found != 0u) {
        if (RaceParameter_start_type(game, settings) == 3u) {
            value = u8_at(game, found + 0x1Au) * 5u;
        } else {
            value = u8_at(game, found + 0x24u);
        }
    }
    u32 offset = 0u;
    if (signed_of(RaceParameter_rolling_player_grid(game, settings)) >= 0) {
        offset = 0u - RaceParameter_rolling_player_grid(game, settings);
    }
    const u32 answer = func_088D4E34(game, settings, offset);
    if (answer != 0u) {
        value = answer;
    } else if (value == 0u) {
        value = 0x50u;
    }
    return value;
}

// Sets up the object 0x088DA588(*self) from row `row` of the 24-byte table at 0x08CDD244: two virtual switches chosen by the row's
// word +4, and, unless the row's word +0xC or the race type is set, the value 0x088D30B0(self) at object +0x10.
GT_FUNCTION(0x088D31B0u, func_088D31B0, Void, (Game &game, u32 self, u32 a1, u32 row)) {
    Frame frame(game, 0x20u);
    const u32 object = func_088DA588(game, word(game, self), a1);
    if (object == 0u) return;
    const u32 entry = 0x08CDD244u + row * 24u;
    put(game, object + 0x10u, 0u);
    const u32 kind = word(game, entry + 4u);
    if (kind == 1u) {
        call_virtual(game, object, 0x10u, {object, 0u});
        call_virtual(game, object, 0x1Cu, {object, 1u});
    } else if (kind == 2u) {
        call_virtual(game, object, 0x10u, {object, 0u});
        call_virtual(game, object, 0x1Cu, {object, 0u});
    } else if (kind == 0u) {
        call_virtual(game, object, 0x10u, {object, 1u});
        call_virtual(game, object, 0x1Cu, {object, 0u});
    }
    if (word(game, entry + 0xCu) != 0u) return;
    if (RaceParameter_race_type(game, word(game, self) + 4u) != 0u) return;
    const u32 value = func_088D30B0(game, self);
    put(game, object + 0x10u, value);
}

// Places a view from two points around `source` at parameters (ahead + 2 + extra) and (ahead - 2): self (a1) gets the first point,
// out (a2) three angles; both are cleared first and left so when 0x088DB5C4(*source) fails. `mode` goes to 0x088D32E0.
GT_FUNCTION(0x088D390Cu, func_088D390C, Void, (Game &game, u32 source, u32 position, u32 angles, u32 mode, float ahead, float extra)) {
    Frame frame(game, 0x140u);
    for (u32 offset = 0u; offset < 12u; offset += 4u) put(game, position + offset, 0u);
    for (u32 offset = 0u; offset < 12u; offset += 4u) put(game, angles + offset, 0u);
    if (func_088DB5C4(game, word(game, source)) == 0u) return;

    const float front_at = func_088D2BC8(game, source, (ahead + 2.0f) + extra);
    const float back_at = func_088D2BC8(game, source, ahead - 2.0f);
    func_088D32E0(game, frame.at(0x54u), source, mode, front_at);
    copy_vector_322(game, frame.at(0x90u), frame.at(0x54u));
    func_088D32E0(game, frame.at(0x48u), source, mode, back_at);
    copy_vector_322(game, frame.at(0x3Cu), frame.at(0x48u));
    copy_vector_322(game, frame.at(0x9Cu), frame.at(0x48u));

    // direction between the two points, normalised
    const u32 direction = frame.at(0x84u);
    func_08B4AA68(game, frame.at(0x3Cu), frame.at(0x3Cu), frame.at(0x90u));
    copy_vector_322(game, direction, frame.at(0x3Cu));
    const float direction_length = std::sqrt(func_08B4A720(game, direction));
    func_08B4A5E8(game, direction, 1.0f / direction_length);
    const float first_angle = func_08B66E88(game, -float_at(game, direction + 4u));
    const float heading_x = float_at(game, direction);
    const float heading_z = float_at(game, direction + 8u);
    put_float(game, angles, first_angle);
    const float second_angle = func_08B66FBC(game, heading_x, heading_z);
    put_float(game, angles + 4u, second_angle);

    const u32 up = frame.at(0x6Cu);
    const u32 side = frame.at(0x60u);
    put(game, up, 0u);
    put_float(game, up + 4u, 1.0f);
    put(game, up + 8u, 0u);
    func_08B4A9D0(game, side, up, direction);
    copy_vector_322(game, frame.at(0x24u), side);
    copy_vector_322(game, up, side);
    func_08B4A5E8(game, frame.at(0x24u), 1.0f);

    copy_vector_322(game, frame.at(0x30u), frame.at(0x90u));
    func_08B4AA68(game, frame.at(0x30u), frame.at(0x30u), frame.at(0x24u));
    const u32 left = frame.at(0xA8u);
    copy_vector_322(game, left, frame.at(0x30u));
    put_float(game, left + 4u, float_at(game, frame.at(0x34u)) + 5.0f);
    copy_vector_322(game, frame.at(0x0Cu), up);
    func_08B4A5E8(game, frame.at(0x0Cu), 1.0f);

    copy_vector_322(game, frame.at(0x18u), frame.at(0x90u));
    func_08B4AA34(game, frame.at(0x18u), frame.at(0x18u), frame.at(0x0Cu));
    const u32 right = frame.at(0xB4u);
    copy_vector_322(game, right, frame.at(0x18u));
    put_float(game, right + 4u, float_at(game, frame.at(0x1Cu)) + 5.0f);

    const u32 projected = frame.at(0xC0u);
    put(game, frame.at(0xF4u), 0xFFFFFFFFu);
    put(game, frame.at(0xF0u), 0u);
    const u32 left_course = func_088DB5C4(game, word(game, source));
    func_088FAB84(game, left_course, projected, left);
    copy_vector_322(game, left, projected);
    const u32 right_course = func_088DB5C4(game, word(game, source));
    func_088FAB84(game, right_course, projected, right);
    copy_vector_322(game, frame.at(0u), projected);
    copy_vector_322(game, right, projected);

    func_08B4AA68(game, frame.at(0u), frame.at(0u), left);
    copy_vector_322(game, up, frame.at(0u));
    const float across_length = std::sqrt(func_08B4A720(game, up));
    func_08B4A5E8(game, up, 1.0f / across_length);
    func_08B4A9D0(game, side, direction, up);

    const float x = float_at(game, side);
    const float y = float_at(game, side + 4u);
    const float z = float_at(game, side + 8u);
    put_float(game, frame.at(0x7Cu), y);
    put_float(game, frame.at(0x80u), z);
    put_float(game, frame.at(0x78u), x);
    const float third_angle = func_08B66FBC(game, std::sqrt(x * x + z * z), y);

    const u32 point_y = word(game, frame.at(0x94u));
    const u32 point_z = word(game, frame.at(0x98u));
    const u32 point_x = word(game, frame.at(0x90u));
    put_float(game, angles + 8u, third_angle);
    put(game, position + 8u, point_z);
    put(game, position, point_x);
    put(game, position + 4u, point_y);
}

// Updates self from *holder for `second`, unless `kind` is not 10/13/14 and 0x088D4E08 rejects it: +0x18 the value of 0x088D61E0,
// the view (self, self+0xC) from 0x088D390C, +0x1C the word of 0x088D4E34 and the flag +0x20. Returns self.
GT_FUNCTION(0x088D3DA0u, func_088D3DA0, Void, (Game &game, u32 self, u32 holder, u32 second, u32 kind)) {
    Frame frame(game, 0x20u);
    func_088D2F9C(game, self);
    const u32 object = word(game, holder);
    const u32 course = word(game, object + 0x61Cu);
    const u32 settings = object + 4u;
    if (kind != 10u && kind != 13u && kind != 14u && func_088D4E08(game, settings) == 0u) {
        return;
    }
    const float distance = func_088D61E0(game, settings, second);
    put_float(game, self + 0x18u, distance);
    const float along = func_088D2BC8(game, course, distance);
    u32 mode = 6u;
    if (kind == 13u) {
        mode = 2u;
    } else if (kind == 14u) {
        mode = 1u;
    }
    func_088D390C(game, course, self, self + 0xCu, mode, along, 0.0f);
    const u32 value = func_088D4E34(game, settings, second);
    put8(game, self + 0x20u, 1u);
    put(game, self + 0x1Cu, value);
}

// Runs 0x08B09F98 on the three 0x28-byte blocks of object and 0x088D43E4 on it, then tail-calls 0x088D44BC(object, second).
GT_FUNCTION(0x088D4508u, func_088D4508, Void, (Game &game, u32 object, u32 second)) {
    {
        Frame frame(game, 0x20u);
        for (u32 index = 0u; index < 3u; ++index) func_08B09F98(game, object + index * 0x28u);
        func_088D43E4(game, object);
    }
    func_088D44BC(game, object, second);
}

// Clears the byte +0x4E of the object *self and sets its four halfwords from +0x40 to 0xFFFF; v0 is the last one's address.
GT_FUNCTION(0x088D59B8u, func_088D59B8, Word, (Game &game, u32 self)) {
    put8(game, word(game, self) + 0x4Eu, 0u);
    u32 address = 0u;
    for (u32 index = 0u; index < 4u; ++index) {
        address = word(game, self) + 0x40u + index * 2u;
        put16(game, address, 0xFFFFu);
    }
    return address;
}

// Tail-calls 0x088D5ED0(object, -, value, 0) with the 64-bit value 0x08931014 makes of `text`.
GT_FUNCTION(0x088D5FA4u, func_088D5FA4, Void, (Game &game, u32 object, u32 text)) {
    u64 value = 0u;
    {
        Frame frame(game, 0x10u);
        value = func_08931014(game, text);
    }
    func_088D5ED0(game, object, text, static_cast<u32>(value), static_cast<u32>(value >> 32), 0u);
}

// Stores the low byte of a2 at +0xC of what 0x088F8D58 finds from self's word +0x14C, if anything.
GT_FUNCTION(0x088D6928u, func_088D6928, Void, (Game &game, u32 self, u32 a1, u32 a2)) {
    const u32 byte = a2 & 0xFFu;
    Frame frame(game, 0x10u);
    const u32 found = func_088F8D58(game, word(game, self + 0x14Cu), a1);
    if (found != 0u) put8(game, found + 0xCu, byte);
}

} // namespace gt::game

GT_DECOMP(0x088D0DC4u, gt::game::st_088D0DC4::func_088D0DC4, gt::ReturnKind::Word);
