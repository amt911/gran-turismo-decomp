// Structured rewrites of functions from 088D0DC4 on, in address order (each was a register-style body before; same address, same behaviour).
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

// Passes the three words of source (a1) as a1-a3 to 0x088D1DCC, keeping a0; v0 is source.
void func_088D26A0(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    const u32 source = argument(ctx, 1);
    const u32 third = word(rt, source + 8u);
    const u32 second = word(rt, source + 4u);
    const u32 first = word(rt, source);
    give(ctx, source);
    tail_call(ctx, 0x088D1DCCu, {self, first, second, third});
}

// Returns self's vtable entry +8 (table at *(self+4)) unless the object 0x088B1330 answers exists and its virtual +8(0) is non-zero;
// then the virtual +8(0) of that object, asked for again, is tail-called.
void func_088D2B34(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    const u32 extra = argument(ctx, 1);
    u32 object = 0u;
    u32 method = 0u;
    {
        GuestFrame frame(ctx, 0x10u);
        const u32 fallback = word(rt, word(rt, word(rt, self + 4u)) + 8u);
        const u32 found = call(rt, ctx, 0x088B1330u, {self, extra});
        give(ctx, fallback);
        if (found == 0u) return;
        const u32 probe = call(rt, ctx, 0x088B1330u, {self, extra});
        const u32 answer = call_virtual(rt, ctx, probe, 8u, {probe, 0u});
        give(ctx, fallback);
        if (answer == 0u) return;
        object = call(rt, ctx, 0x088B1330u);
        method = word(rt, word(rt, object) + 8u);
    }
    give(ctx, method);
    tail_call(ctx, method, {object, 0u});
}

// Calls 0x088FB5D8(self, 0x088DB5C4(*source), pair) with the pair {f13, f12} on the stack; returns self.
void func_088D2D2C(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    const u32 source = argument(ctx, 1);
    const float first = float_argument(ctx, 0);
    const float second = float_argument(ctx, 1);
    GuestFrame frame(ctx, 0x30u);
    const u32 value = call(rt, ctx, 0x088DB5C4u, {word(rt, source)});
    put_float(rt, frame.at(0u), second);
    put_float(rt, frame.at(4u), first);
    call(rt, ctx, 0x088FB5D8u, {self, value, frame.at(0u)});
    give(ctx, self);
}

// Value for self: the answer of 0x088D4E34(settings, -rolling_player_grid) when non-zero, else a byte of the found object
// (+0x1A times 5 for start type 3, +0x24 otherwise), else 0x50.
void func_088D30B0(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    GuestFrame frame(ctx, 0x10u);
    const u32 settings = word(rt, self) + 4u;
    call(rt, ctx, 0x088D2B34u, {self});
    u32 found = word(rt, word(rt, word(rt, self + 4u)) + 8u);
    if (call(rt, ctx, 0x088B1330u, {self}) != 0u) {
        u32 object = call(rt, ctx, 0x088B1330u, {self});
        if (call_virtual(rt, ctx, object, 8u, {object, 0u}) != 0u) {
            object = call(rt, ctx, 0x088B1330u, {self});
            found = call_virtual(rt, ctx, object, 8u, {object, 0u});
        }
    }
    u32 value = 0u;
    if (found != 0u) {
        if (call(rt, ctx, guest::start_type, {settings}) == 3u) {
            value = u8_at(rt, found + 0x1Au) * 5u;
        } else {
            value = u8_at(rt, found + 0x24u);
        }
    }
    u32 offset = 0u;
    if (signed_of(call(rt, ctx, guest::rolling_player_grid, {settings})) >= 0) {
        offset = 0u - call(rt, ctx, guest::rolling_player_grid, {settings});
    }
    const u32 answer = call(rt, ctx, 0x088D4E34u, {settings, offset});
    if (answer != 0u) {
        value = answer;
    } else if (value == 0u) {
        value = 0x50u;
    }
    give(ctx, value);
}

// Sets up the object 0x088DA588(*self) from row `row` of the 24-byte table at 0x08CDD244: two virtual switches chosen by the row's
// word +4, and, unless the row's word +0xC or the race type is set, the value 0x088D30B0(self) at object +0x10.
void func_088D31B0(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    const u32 row = argument(ctx, 2);
    GuestFrame frame(ctx, 0x20u);
    const u32 object = call(rt, ctx, 0x088DA588u, {word(rt, self)});
    if (object == 0u) return;
    const u32 entry = 0x08CDD244u + row * 24u;
    put(rt, object + 0x10u, 0u);
    const u32 kind = word(rt, entry + 4u);
    if (kind == 1u) {
        call_virtual(rt, ctx, object, 0x10u, {object, 0u});
        call_virtual(rt, ctx, object, 0x1Cu, {object, 1u});
    } else if (kind == 2u) {
        call_virtual(rt, ctx, object, 0x10u, {object, 0u});
        call_virtual(rt, ctx, object, 0x1Cu, {object, 0u});
    } else if (kind == 0u) {
        call_virtual(rt, ctx, object, 0x10u, {object, 1u});
        call_virtual(rt, ctx, object, 0x1Cu, {object, 0u});
    }
    give(ctx, entry);
    if (word(rt, entry + 0xCu) != 0u) return;
    if (call(rt, ctx, guest::race_type, {word(rt, self) + 4u}) != 0u) return;
    const u32 value = call(rt, ctx, 0x088D30B0u, {self});
    put(rt, object + 0x10u, value);
}

// Places a view from two points around `source` at parameters (ahead + 2 + extra) and (ahead - 2): self (a1) gets the first point,
// out (a2) three angles; both are cleared first and left so when 0x088DB5C4(*source) fails. `mode` goes to 0x088D32E0.
void func_088D390C(Runtime &rt, AllegrexContext &ctx) {
    const u32 source = argument(ctx, 0);
    const u32 position = argument(ctx, 1);
    const u32 angles = argument(ctx, 2);
    const u32 mode = argument(ctx, 3);
    const float ahead = float_argument(ctx, 0);
    const float extra = float_argument(ctx, 1);
    GuestFrame frame(ctx, 0x140u);
    for (u32 offset = 0u; offset < 12u; offset += 4u) put(rt, position + offset, 0u);
    for (u32 offset = 0u; offset < 12u; offset += 4u) put(rt, angles + offset, 0u);
    if (call(rt, ctx, 0x088DB5C4u, {word(rt, source)}) == 0u) return;

    const float front_at = call_float(rt, ctx, 0x088D2BC8u, {source}, {(ahead + 2.0f) + extra});
    const float back_at = call_float(rt, ctx, 0x088D2BC8u, {source}, {ahead - 2.0f});
    call(rt, ctx, 0x088D32E0u, {frame.at(0x54u), source, mode}, {front_at});
    copy_vector_322(rt, frame.at(0x90u), frame.at(0x54u));
    call(rt, ctx, 0x088D32E0u, {frame.at(0x48u), source, mode}, {back_at});
    copy_vector_322(rt, frame.at(0x3Cu), frame.at(0x48u));
    copy_vector_322(rt, frame.at(0x9Cu), frame.at(0x48u));

    // direction between the two points, normalised
    const u32 direction = frame.at(0x84u);
    call(rt, ctx, 0x08B4AA68u, {frame.at(0x3Cu), frame.at(0x3Cu), frame.at(0x90u)});
    copy_vector_322(rt, direction, frame.at(0x3Cu));
    const float direction_length = std::sqrt(call_float(rt, ctx, 0x08B4A720u, {direction}));
    call(rt, ctx, 0x08B4A5E8u, {direction}, {1.0f / direction_length});
    const float first_angle = call_float(rt, ctx, 0x08B66E88u, {}, {-float_at(rt, direction + 4u)});
    const float heading_x = float_at(rt, direction);
    const float heading_z = float_at(rt, direction + 8u);
    put_float(rt, angles, first_angle);
    const float second_angle = call_float(rt, ctx, 0x08B66FBCu, {}, {heading_x, heading_z});
    put_float(rt, angles + 4u, second_angle);

    const u32 up = frame.at(0x6Cu);
    const u32 side = frame.at(0x60u);
    put(rt, up, 0u);
    put_float(rt, up + 4u, 1.0f);
    put(rt, up + 8u, 0u);
    call(rt, ctx, 0x08B4A9D0u, {side, up, direction});
    copy_vector_322(rt, frame.at(0x24u), side);
    copy_vector_322(rt, up, side);
    call(rt, ctx, 0x08B4A5E8u, {frame.at(0x24u)}, {1.0f});

    copy_vector_322(rt, frame.at(0x30u), frame.at(0x90u));
    call(rt, ctx, 0x08B4AA68u, {frame.at(0x30u), frame.at(0x30u), frame.at(0x24u)});
    const u32 left = frame.at(0xA8u);
    copy_vector_322(rt, left, frame.at(0x30u));
    put_float(rt, left + 4u, float_at(rt, frame.at(0x34u)) + 5.0f);
    copy_vector_322(rt, frame.at(0x0Cu), up);
    call(rt, ctx, 0x08B4A5E8u, {frame.at(0x0Cu)}, {1.0f});

    copy_vector_322(rt, frame.at(0x18u), frame.at(0x90u));
    call(rt, ctx, 0x08B4AA34u, {frame.at(0x18u), frame.at(0x18u), frame.at(0x0Cu)});
    const u32 right = frame.at(0xB4u);
    copy_vector_322(rt, right, frame.at(0x18u));
    put_float(rt, right + 4u, float_at(rt, frame.at(0x1Cu)) + 5.0f);

    const u32 projected = frame.at(0xC0u);
    put(rt, frame.at(0xF4u), 0xFFFFFFFFu);
    put(rt, frame.at(0xF0u), 0u);
    const u32 left_course = call(rt, ctx, 0x088DB5C4u, {word(rt, source)});
    call(rt, ctx, 0x088FAB84u, {left_course, projected, left});
    copy_vector_322(rt, left, projected);
    const u32 right_course = call(rt, ctx, 0x088DB5C4u, {word(rt, source)});
    call(rt, ctx, 0x088FAB84u, {right_course, projected, right});
    copy_vector_322(rt, frame.at(0u), projected);
    copy_vector_322(rt, right, projected);

    call(rt, ctx, 0x08B4AA68u, {frame.at(0u), frame.at(0u), left});
    copy_vector_322(rt, up, frame.at(0u));
    const float across_length = std::sqrt(call_float(rt, ctx, 0x08B4A720u, {up}));
    call(rt, ctx, 0x08B4A5E8u, {up}, {1.0f / across_length});
    call(rt, ctx, 0x08B4A9D0u, {side, direction, up});

    const float x = float_at(rt, side);
    const float y = float_at(rt, side + 4u);
    const float z = float_at(rt, side + 8u);
    put_float(rt, frame.at(0x7Cu), y);
    put_float(rt, frame.at(0x80u), z);
    put_float(rt, frame.at(0x78u), x);
    const float third_angle = call_float(rt, ctx, 0x08B66FBCu, {}, {std::sqrt(x * x + z * z), y});

    const u32 point_y = word(rt, frame.at(0x94u));
    const u32 point_z = word(rt, frame.at(0x98u));
    const u32 point_x = word(rt, frame.at(0x90u));
    put_float(rt, angles + 8u, third_angle);
    put(rt, position + 8u, point_z);
    put(rt, position, point_x);
    put(rt, position + 4u, point_y);
}

// Updates self from *holder for `second`, unless `kind` is not 10/13/14 and 0x088D4E08 rejects it: +0x18 the value of 0x088D61E0,
// the view (self, self+0xC) from 0x088D390C, +0x1C the word of 0x088D4E34 and the flag +0x20. Returns self.
void func_088D3DA0(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    const u32 holder = argument(ctx, 1);
    const u32 second = argument(ctx, 2);
    const u32 kind = argument(ctx, 3);
    GuestFrame frame(ctx, 0x20u);
    call(rt, ctx, 0x088D2F9Cu, {self});
    const u32 object = word(rt, holder);
    const u32 course = word(rt, object + 0x61Cu);
    const u32 settings = object + 4u;
    if (kind != 10u && kind != 13u && kind != 14u && call(rt, ctx, 0x088D4E08u, {settings}) == 0u) {
        give(ctx, self);
        return;
    }
    const float distance = call_float(rt, ctx, 0x088D61E0u, {settings, second});
    put_float(rt, self + 0x18u, distance);
    const float along = call_float(rt, ctx, 0x088D2BC8u, {course}, {distance});
    u32 mode = 6u;
    if (kind == 13u) {
        mode = 2u;
    } else if (kind == 14u) {
        mode = 1u;
    }
    call(rt, ctx, 0x088D390Cu, {course, self, self + 0xCu, mode}, {along, 0.0f});
    const u32 value = call(rt, ctx, 0x088D4E34u, {settings, second});
    put8(rt, self + 0x20u, 1u);
    put(rt, self + 0x1Cu, value);
    give(ctx, self);
}

// Runs 0x08B09F98 on the three 0x28-byte blocks of object and 0x088D43E4 on it, then tail-calls 0x088D44BC(object, second).
void func_088D4508(Runtime &rt, AllegrexContext &ctx) {
    const u32 object = argument(ctx, 0);
    const u32 second = argument(ctx, 1);
    {
        GuestFrame frame(ctx, 0x20u);
        for (u32 index = 0u; index < 3u; ++index) call(rt, ctx, 0x08B09F98u, {object + index * 0x28u});
        call(rt, ctx, 0x088D43E4u, {object});
    }
    tail_call(ctx, 0x088D44BCu, {object, second});
}

// Clears the byte +0x4E of the object *self and sets its four halfwords from +0x40 to 0xFFFF; v0 is the last one's address.
void func_088D59B8(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    put8(rt, word(rt, self) + 0x4Eu, 0u);
    u32 address = 0u;
    for (u32 index = 0u; index < 4u; ++index) {
        address = word(rt, self) + 0x40u + index * 2u;
        put16(rt, address, 0xFFFFu);
    }
    give(ctx, address);
}

// Tail-calls 0x088D5ED0(object, -, value, 0) with the 64-bit value 0x08931014 makes of `text`.
void func_088D5FA4(Runtime &rt, AllegrexContext &ctx) {
    const u32 object = argument(ctx, 0);
    const u32 text = argument(ctx, 1);
    u64 value = 0u;
    {
        GuestFrame frame(ctx, 0x10u);
        value = call_wide(rt, ctx, 0x08931014u, {text});
    }
    tail_call(ctx, 0x088D5ED0u, {object, text, static_cast<u32>(value), static_cast<u32>(value >> 32), 0u});
}

// Stores the low byte of a2 at +0xC of what 0x088F8D58 finds from self's word +0x14C, if anything.
void func_088D6928(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    const u32 byte = argument(ctx, 2) & 0xFFu;
    GuestFrame frame(ctx, 0x10u);
    const u32 found = call(rt, ctx, 0x088F8D58u, {word(rt, self + 0x14Cu)});
    if (found != 0u) put8(rt, found + 0xCu, byte);
}

} // namespace st_088D0DC4
} // namespace gt::game

GT_DECOMP(0x088D0DC4u, gt::game::st_088D0DC4::func_088D0DC4, gt::ReturnKind::Word);
GT_DECOMP(0x088D26A0u, gt::game::st_088D0DC4::func_088D26A0, gt::ReturnKind::Word);
GT_DECOMP(0x088D2B34u, gt::game::st_088D0DC4::func_088D2B34, gt::ReturnKind::Word);
GT_DECOMP(0x088D2D2Cu, gt::game::st_088D0DC4::func_088D2D2C, gt::ReturnKind::Word);
GT_DECOMP(0x088D30B0u, gt::game::st_088D0DC4::func_088D30B0, gt::ReturnKind::Word);
GT_DECOMP(0x088D31B0u, gt::game::st_088D0DC4::func_088D31B0, gt::ReturnKind::Word);
GT_DECOMP(0x088D390Cu, gt::game::st_088D0DC4::func_088D390C, gt::ReturnKind::Word);
GT_DECOMP(0x088D3DA0u, gt::game::st_088D0DC4::func_088D3DA0, gt::ReturnKind::Word);
GT_DECOMP(0x088D4508u, gt::game::st_088D0DC4::func_088D4508, gt::ReturnKind::Word);
GT_DECOMP(0x088D59B8u, gt::game::st_088D0DC4::func_088D59B8, gt::ReturnKind::Word);
GT_DECOMP(0x088D5FA4u, gt::game::st_088D0DC4::func_088D5FA4, gt::ReturnKind::Word);
GT_DECOMP(0x088D6928u, gt::game::st_088D0DC4::func_088D6928, gt::ReturnKind::Word);
