// Structured rewrites of functions from 088D07F0 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_088D07F0 {

using namespace gt::game::structured;

// Splits the float argument against the period 0x088FB028(source) returns: a count (index, +1 above the period, -1 below zero) goes
// to +0x10..+0x1C of the object (a0) and the wrapped value to the floats at +0 and +4. a1 = index, a2 = source, f12 = value.
void func_088D07F0(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    const u32 index = argument(ctx, 1);
    const u32 source = argument(ctx, 2);
    const float value = float_argument(ctx, 0);
    GuestFrame frame(ctx, 0x30u);
    u32 count = index;
    float wrapped = value;
    if (call_float(rt, ctx, 0x088FB028u, {source}) < value) {
        count = index + 1u;
        wrapped = value - call_float(rt, ctx, 0x088FB028u, {source});
    }
    if (value < 0.0f) {
        count -= 1u;
        wrapped = value + call_float(rt, ctx, 0x088FB028u, {source});
    }
    put(rt, self + 0x10u, count);
    put_float(rt, self, wrapped);
    put_float(rt, self + 4u, wrapped);
    put(rt, self + 0x1Cu, count);
    put(rt, self + 0x18u, count);
    put(rt, self + 0x14u, count);
}

// Sets the byte at +0x25 of the object (a0); when the low byte of the flag (a1) is 1, also +0x27 = 1 and copies +0x78 to +0x74.
void func_088D08B8(Runtime &rt, AllegrexContext &ctx) {
    const u32 object = argument(ctx, 0);
    const u32 flag = argument(ctx, 1) & 0xFFu;
    put8(rt, object + 0x25u, 1u);
    if (flag != 1u) {
        give(ctx, 1u);
        return;
    }
    const u32 field_78 = word(rt, object + 0x78u);
    put8(rt, object + 0x27u, flag);
    put(rt, object + 0x74u, field_78);
    give(ctx, field_78);
}

// Sets the byte at +0x25 of the object (a0) and stores the value (a1) at +0x74; when the low byte of a2 is 1, also stores it at +0x27,
// the value at +0x194, and at +0x7C when it is below what is there (unsigned).
void func_088D08E0(Runtime &rt, AllegrexContext &ctx) {
    const u32 object = argument(ctx, 0);
    const u32 value = argument(ctx, 1);
    put8(rt, object + 0x25u, 1u);
    const u32 flag = argument(ctx, 2) & 0xFFu;
    put(rt, object + 0x74u, value);
    if (flag != 1u) {
        give(ctx, 1u);
        return;
    }
    const u32 lowest = word(rt, object + 0x7Cu);
    put8(rt, object + 0x27u, flag);
    const bool below = value < lowest;
    put(rt, object + 0x194u, value);
    if (below) put(rt, object + 0x7Cu, value);
    give(ctx, below ? 1u : 0u);
}

// Returns 1 when the words at +0x78 and +0x7C of the object (a0) are equal and are not 0x481907FF.
void func_088D09E8(Runtime &rt, AllegrexContext &ctx) {
    const u32 object = argument(ctx, 0);
    const u32 field_7C = word(rt, object + 0x7Cu);
    const u32 field_78 = word(rt, object + 0x78u);
    give(ctx, field_78 == field_7C && field_78 != 0x481907FFu ? 1u : 0u);
}

// Counts down the positive counter at +0x4C of the object (a0); returns 1 on the step that reaches zero.
void func_088D0AB4(Runtime &rt, AllegrexContext &ctx) {
    const u32 object = argument(ctx, 0);
    const s32 count = s32_at(rt, object + 0x4Cu);
    u32 expired = 0u;
    if (count > 0) {
        put(rt, object + 0x4Cu, static_cast<u32>(count - 1));
        if (count == 1) expired = 1u;
    }
    give(ctx, expired);
}

// Returns 0x088D201C(a1) plus the float argument, in sixtieths, converted to thousandths (truncated).
void func_088D0C80(Runtime &rt, AllegrexContext &ctx) {
    const float ticks = float_argument(ctx, 0);
    GuestFrame frame(ctx, 0x20u);
    const u32 base = call(rt, ctx, 0x088D201Cu, {argument(ctx, 1)});
    const float thousandths = ticks / 60.0f * 1000.0f;
    give(ctx, base + static_cast<u32>(gt::trunc_word(thousandths)));
}

// When the record (a0) is enabled (+0x34) and has entries (+0x2C): samples the last one of the object a2 (0x088FAE64, 0x088FB17C),
// converts it with 0x088D0C80, runs 0x088D0934 with a3 if the byte at a1 is set, and stores the result at +0x140.
void func_088D1034(Runtime &rt, AllegrexContext &ctx) {
    const u32 record = argument(ctx, 0);
    const u32 pointer = argument(ctx, 1);
    const u32 source = argument(ctx, 2);
    const u32 extra = argument(ctx, 3);
    GuestFrame frame(ctx, 0x20u);
    if (u8_at(rt, record + 0x34u) == 0u) {
        give(ctx, 0u);
        return;
    }
    const u32 count = word(rt, record + 0x2Cu);
    if (count == 0u) {
        give(ctx, 0u);
        return;
    }
    const float sample = call_float(rt, ctx, 0x088FAE64u, {source, count - 1u, 0u});
    const float upper = float_at(rt, record + 4u);
    const float lower = float_at(rt, record);
    const float mapped = call_float(rt, ctx, 0x088FB17Cu, {source}, {sample, upper, lower});
    const u32 converted = call(rt, ctx, 0x088D0C80u, {record, pointer}, {mapped});
    const u32 enabled = u8_at(rt, pointer);
    give(ctx, enabled);
    if (enabled != 0u) call(rt, ctx, 0x088D0934u, {record, extra, converted});
    put(rt, record + 0x140u, converted);
}

// Per-object state machine on holder->+0x54 (a0 = holder, a1 = passed on to 0x088D0F38, a2 = context, a3 = object used by the
// angle helpers): counts the scene's active indices, turns three values of the list into angles and moves to the next state.
void func_088D13E0(Runtime &rt, AllegrexContext &ctx) {
    const u32 holder = argument(ctx, 0);
    const u32 param = argument(ctx, 1);
    const u32 context = argument(ctx, 2);
    const u32 object = argument(ctx, 3);
    GuestFrame frame(ctx, 0x80u);

    const u32 scene = call(rt, ctx, 0x088DCD28u, {context, param});
    const s32 count = signed_of(call_virtual(rt, ctx, scene, 0x8Cu, {scene}));
    const u32 inner = word(rt, context + 0x14Cu);
    put(rt, frame.at(0u), 0u);
    put(rt, frame.at(4u), 0u);
    put(rt, frame.at(8u), 0u);
    const u32 list = call_virtual(rt, ctx, inner, 0x2Cu, {inner});
    put(rt, frame.at(0x30u), word(rt, context + 0x61Cu));

    s32 inside = 0;
    for (s32 index = 0; index < count; ++index) {
        if (call_virtual(rt, ctx, scene, 0x94u, {scene, static_cast<u32>(index)}) != 0u) ++inside;
    }

    call_virtual(rt, ctx, list, 0x34u, {list, frame.at(0u)});
    call_virtual(rt, ctx, list, 0x3Cu, {list, frame.at(4u)});
    call_virtual(rt, ctx, list, 0x40u, {list, frame.at(8u)});

    const float raw0 = float_at(rt, frame.at(0u));
    const float angle0 = call_float(rt, ctx, 0x088FB0C8u, {object}, {raw0});
    const float raw1 = float_at(rt, frame.at(4u));
    put_float(rt, frame.at(0u), angle0);
    const float angle1 = call_float(rt, ctx, 0x088FB0C8u, {object}, {raw1});
    const float raw2 = float_at(rt, frame.at(8u));
    put_float(rt, frame.at(4u), angle1);
    const float angle2 = call_float(rt, ctx, 0x088FB0C8u, {object}, {raw2});
    const float start = float_at(rt, frame.at(0u));
    const float heading = float_at(rt, holder);
    put_float(rt, frame.at(8u), angle2);
    const float first_delta = call_float(rt, ctx, 0x088FB100u, {object, 0u}, {start, heading});
    const float second_delta =
        call_float(rt, ctx, 0x088FB100u, {object, 0u}, {float_at(rt, frame.at(8u)), float_at(rt, holder)});

    const u32 state = word(rt, holder + 0x54u);
    // What the jump through the table at 0x08C89E94 leaves as the return value: the entry's address.
    give(ctx, state < 7u ? 0x08C89E94u + state * 4u : 0u);

    switch (state) {
    case 1u:
        put(rt, holder + 0x54u, 2u);
        give(ctx, 2u);
        return;
    case 2u: {
        if (call(rt, ctx, 0x088D0F38u, {holder, param, context}) != 0u) {
            give(ctx, 3u);
            put(rt, holder + 0x54u, 3u);
        }
        const u32 crossed = call(rt, ctx, 0x088FB144u, {object},
                                 {float_at(rt, frame.at(8u)), float_at(rt, holder + 4u), float_at(rt, holder)});
        give(ctx, 5u);
        if (crossed != 0u) {
            put(rt, holder + 0x54u, 5u);
            return;
        }
        if (inside != 0) return;
        put(rt, holder + 0x54u, 5u);
        if (std::fabs(first_delta) < std::fabs(second_delta)) {
            give(ctx, 6u);
            put(rt, holder + 0x54u, 6u);
        }
        return;
    }
    case 3u:
        give(ctx, 4u);
        put(rt, holder + 0x54u, 4u);
        return;
    case 4u:
        if (call(rt, ctx, 0x088D0F38u, {holder, param, context}) != 0u) return;
        give(ctx, 2u);
        put(rt, holder + 0x54u, 2u);
        return;
    case 5u:
    case 6u:
        put(rt, holder + 0x54u, 0u);
        return;
    default:
        break;
    }

    // State 0, and any state above 6.
    if (inside == 0) return;
    const s32 past_first = signed_of(call(rt, ctx, 0x088FB144u, {object},
                                          {float_at(rt, frame.at(0u)), float_at(rt, holder + 4u), float_at(rt, holder)}));
    give(ctx, 1u);
    if (past_first > 0) {
        put(rt, holder + 0x54u, 1u);
        return;
    }
    const s32 past_second = signed_of(call(rt, ctx, 0x088FB144u, {object},
                                           {float_at(rt, frame.at(4u)), float_at(rt, holder + 4u), float_at(rt, holder)}));
    give(ctx, 1u);
    if (past_second < 0) {
        put(rt, holder + 0x54u, 1u);
        return;
    }
    if (count == inside) {
        const float range =
            call_float(rt, ctx, 0x088FB100u, {object, 0u}, {float_at(rt, frame.at(4u)), float_at(rt, frame.at(0u))});
        const float offset =
            call_float(rt, ctx, 0x088FB100u, {object, 0u}, {float_at(rt, holder), float_at(rt, frame.at(0u))});
        if (offset < range) {
            give(ctx, 1u);
            if (0.0f < offset) {
                put(rt, holder + 0x54u, 1u);
                return;
            }
        }
    }

    if (inside <= 0) return;
    call(rt, ctx, 0x088D390Cu, {word(rt, frame.at(0x30u)), frame.at(0xCu), frame.at(0x18u), 6u},
         {float_at(rt, holder), 0.0f});
    const u32 vtable = word(rt, scene);
    const u32 method = word(rt, vtable + 0x3Cu);
    give_pair(ctx, method, vtable);
    const GuestResult bounds = call_full(rt, ctx, method, {scene});
    const float span = float_at(rt, bounds.v0 + 4u) - float_at(rt, frame.at(0x1Cu));
    // a1 goes on to 0x088D2DE0 as the virtual call left it.
    const float movement = call_float(rt, ctx, 0x088D2DE0u, {word(rt, frame.at(0x30u)), bounds.a1}, {span});
    if (!(std::fabs(first_delta) < std::fabs(second_delta))) return;
    give(ctx, 1u);
    if (float_of(0x3FB2B8C3u) < std::fabs(movement)) put(rt, holder + 0x54u, 1u);
}

// Copies three words from the source (a1) to the destination (a0) and returns the destination.
void func_088D1DAC(Runtime &rt, AllegrexContext &ctx) {
    const u32 destination = argument(ctx, 0);
    const u32 source = argument(ctx, 1);
    const u32 first = word(rt, source);
    const u32 third = word(rt, source + 8u);
    const u32 second = word(rt, source + 4u);
    put(rt, destination, first);
    put(rt, destination + 4u, second);
    put(rt, destination + 8u, third);
    give(ctx, destination);
}

// Gathers the first word of the sixteen 12-byte entries at +0x23C of the object (a0) into the array at a1.
void func_088D2674(Runtime &rt, AllegrexContext &ctx) {
    const u32 entries = argument(ctx, 0) + 0x23Cu;
    const u32 out = argument(ctx, 1);
    u32 value = 0u;
    for (u32 i = 0u; i < 16u; ++i) {
        value = word(rt, entries + i * 0xCu);
        put(rt, out + i * 4u, value);
    }
    give(ctx, value);
}

// Clears the four bytes at +0x58 of the block the holder (a0) points to.
void func_088D4D24(Runtime &rt, AllegrexContext &ctx) {
    const u32 holder = argument(ctx, 0);
    u32 address = 0u;
    for (u32 i = 0u; i < 4u; ++i) {
        address = word(rt, holder) + i;
        put8(rt, address + 0x58u, 0u);
    }
    give(ctx, address);
}

// Sets the byte at +0x4E of the table the holder (a0) points to and copies four halfwords from a1 to its +0x40.
void func_088D4D48(Runtime &rt, AllegrexContext &ctx) {
    const u32 holder = argument(ctx, 0);
    const u32 source = argument(ctx, 1);
    put8(rt, word(rt, holder) + 0x4Eu, 1u);
    u32 table = 0u;
    for (u32 i = 0u; i < 4u; ++i) {
        table = word(rt, holder);
        const u32 value = u16_at(rt, source + i * 2u);
        put16(rt, table + 0x40u + i * 2u, value);
    }
    give(ctx, table);
}

} // namespace st_088D07F0
} // namespace gt::game

GT_DECOMP(0x088D07F0u, gt::game::st_088D07F0::func_088D07F0, gt::ReturnKind::Word);
GT_DECOMP(0x088D08B8u, gt::game::st_088D07F0::func_088D08B8, gt::ReturnKind::Word);
GT_DECOMP(0x088D08E0u, gt::game::st_088D07F0::func_088D08E0, gt::ReturnKind::Word);
GT_DECOMP(0x088D09E8u, gt::game::st_088D07F0::func_088D09E8, gt::ReturnKind::Word);
GT_DECOMP(0x088D0AB4u, gt::game::st_088D07F0::func_088D0AB4, gt::ReturnKind::Word);
GT_DECOMP(0x088D0C80u, gt::game::st_088D07F0::func_088D0C80, gt::ReturnKind::Word);
GT_DECOMP(0x088D1034u, gt::game::st_088D07F0::func_088D1034, gt::ReturnKind::Word);
GT_DECOMP(0x088D13E0u, gt::game::st_088D07F0::func_088D13E0, gt::ReturnKind::Word);
GT_DECOMP(0x088D1DACu, gt::game::st_088D07F0::func_088D1DAC, gt::ReturnKind::Word);
GT_DECOMP(0x088D2674u, gt::game::st_088D07F0::func_088D2674, gt::ReturnKind::Word);
GT_DECOMP(0x088D4D24u, gt::game::st_088D07F0::func_088D4D24, gt::ReturnKind::Word);
GT_DECOMP(0x088D4D48u, gt::game::st_088D07F0::func_088D4D48, gt::ReturnKind::Word);
