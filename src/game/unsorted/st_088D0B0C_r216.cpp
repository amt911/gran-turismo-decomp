// Structured rewrites of functions from 088D0B0C on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_088D0B0C_r216 {

using namespace gt::game::structured;

// Advances an animation clock: `object` (+0 current, +4 rate, +0x28 level, +0xC / +0x14 / +0x18 words, +0x24 / +0x27 bytes),
// `first` (a vector the frame fills), `context` (the animation state). Uses 0x088FAC80, 0x088FB000, 0x088FB144,
// 0x088FB028, 0x088FB17C and 0x088FB100; returns as the asm leaves v0.
void func_088D0B0C(Runtime &rt, AllegrexContext &ctx) {
    const u32 object = argument(ctx, 0);
    const u32 first = argument(ctx, 1);
    const u32 context = argument(ctx, 2);
    GuestFrame frame(ctx, 0x30u);
    call(rt, ctx, 0x088FAC80u, {frame.at(0u), context, first}, {float_at(rt, object)});
    const float value = float_at(rt, frame.at(4u));
    if (value < 0.0f) return;
    put_float(rt, object, value);
    const float clock = call_float(rt, ctx, 0x088FB000u, {context});
    const s32 steps = signed_of(call(rt, ctx, 0x088FB144u, {context}, {clock, float_at(rt, object + 4u), float_at(rt, object)}));
    bool advance = false;
    if (steps > 0) {
        const float rate = float_at(rt, object + 4u);
        const float level = call_float(rt, ctx, 0x088FB028u, {context});
        advance = (level - 10.0f) <= rate;
    } else if (steps < 0) {
        advance = true;
    }
    if (advance) {
        const u32 count = static_cast<u32>(steps) + word(rt, object + 0x18u);
        put(rt, object + 0x18u, count);
        give(ctx, count);
        const float clock_again = call_float(rt, ctx, 0x088FB000u, {context});
        const float level = call_float(rt, ctx, 0x088FB17Cu, {context}, {clock_again, float_at(rt, object + 4u), float_at(rt, object)});
        const u32 current = word(rt, object + 0x18u);
        const u32 stored = word(rt, object + 0x14u);
        put_float(rt, object + 0x28u, level);
        const bool passed = signed_of(stored) < signed_of(current);
        give(ctx, passed ? 1u : 0u);
        if (passed) {
            const u32 held = u8_at(rt, object + 0x27u);
            give(ctx, held);
            if (held == 0u) {
                put(rt, object + 0x14u, current);
                put8(rt, object + 0x24u, 1u);
                give(ctx, 1u);
            }
            put(rt, object + 0xCu, 0u);
        }
    }
    const float limit = float_at(rt, object);
    if (limit <= float_at(rt, object + 0xCu)) return;
    const float reached = call_float(rt, ctx, 0x088FB100u, {context, 0u}, {limit, float_at(rt, object + 4u)});
    if (reached <= 0.0f) return;
    const u32 target = word(rt, object + 0x14u);
    const u32 current = word(rt, object + 0x18u);
    give(ctx, current);
    if (target != current) return;
    put_float(rt, object + 0xCu, float_at(rt, object));
}

// (object, vector, context, source, t0 = mode, f12 = step): adds 3.0 to vector[1], evaluates 0x088FBA1C(source, vector, pair
// {0, -1}) and, when the answer is not negative, stores it (clamped to 0) in object[0] and [4] and marks object[0x10..0x1C]
// with 1 when 0x088FB100(source, 0, object[0], 0x088FAFD8(source)) is above zero; a non-zero step writes a count there, mode 1
// zeroes them; then 0x088FB1B4 goes to object[0x30] and [0x2C], 0x088D201C(context) to [0x70], 0x481907FF to [0x184..0x190].
void func_088D1BD0(Runtime &rt, AllegrexContext &ctx) {
    const u32 object = argument(ctx, 0);
    const u32 vector = argument(ctx, 1);
    const u32 context = argument(ctx, 2);
    const u32 source = argument(ctx, 3);
    const u32 mode = argument(ctx, 4) & 0xFFu;
    const float step = float_argument(ctx, 0);
    GuestFrame frame(ctx, 0x50u);
    put_float(rt, vector + 4u, float_at(rt, vector + 4u) + 3.0f);
    put(rt, frame.at(0x10u), 0xFFFFFFFFu);
    put(rt, frame.at(0xCu), 0u);
    const float answer = call_float(rt, ctx, 0x088FBA1Cu, {source, vector, frame.at(0xCu)});
    put_float(rt, frame.at(8u), answer);
    if (0.0f <= answer) {
        const float clipped = 0.0f < answer ? answer : 0.0f;
        put_float(rt, frame.at(4u), 0.0f);
        put(rt, frame.at(0u), 0u);
        put_float(rt, object, clipped);
        const float stored = float_at(rt, object);
        put_float(rt, object + 4u, clipped);
        const float second = call_float(rt, ctx, 0x088FAFD8u, {source});
        const float reached = call_float(rt, ctx, 0x088FB100u, {source, 0u}, {stored, second});
        if (0.0f < reached) {
            put(rt, object + 0x10u, 1u);
            put(rt, object + 0x14u, 1u);
            put(rt, object + 0x18u, 1u);
            put(rt, object + 0x1Cu, 1u);
        }
    }
    if (!(step == 0.0f)) {
        const float scale = call_float(rt, ctx, 0x088FB028u, {source});
        u32 count = static_cast<u32>(gt::trunc_word(step / scale));
        if (0.0f < step) ++count;
        put(rt, object + 0x10u, count);
        put(rt, object + 0x14u, count);
        put(rt, object + 0x18u, count);
        put(rt, object + 0x1Cu, count);
    }
    if (mode == 1u) {
        put(rt, object + 0x10u, 0u);
        put(rt, object + 0x14u, 0u);
        put(rt, object + 0x18u, 0u);
        put(rt, object + 0x1Cu, 0u);
    }
    const u32 made = call(rt, ctx, 0x088FB1B4u, {source}, {float_at(rt, object)});
    put(rt, object + 0x30u, made);
    put(rt, object + 0x2Cu, made);
    const u32 third = call(rt, ctx, 0x088D201Cu, {context});
    put(rt, object + 0x70u, third);
    for (u32 i = 0u; i < 4u; ++i) put(rt, object + 0x184u + i * 4u, 0x481907FFu);
    give(ctx, 0x481907FFu);
}

// Starts slot `index` of `self`: prepares it when needed, runs 0x088E84B0 and, when 0x088E8A84 accepts `arg`, runs the slot
// with `flag` (low byte). Returns 1 when it ran, else 0.
void func_088D7B04(Runtime &rt, AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x20u);
    const u32 self = argument(ctx, 0);
    const u32 index = argument(ctx, 1);
    const u32 arg = argument(ctx, 2);
    const u32 flag = argument(ctx, 3) & 0xFFu;
    if (signed_of(index) < 0) {
        give(ctx, 0u);
        return;
    }
    if (!(signed_of(index) < signed_of(call(rt, ctx, 0x088D9F80u, {self})))) {
        give(ctx, 0u);
        return;
    }
    const u32 slot = word(rt, self + 0xC0u) + index * 0x2F8u;
    if (word(rt, slot + 0x1Cu) == 0u) {
        if (call(rt, ctx, 0x088DA4C8u, {self, 1u}) == 0u) {
            give(ctx, 0u);
            return;
        }
        const s32 limit = signed_of(call(rt, ctx, 0x088D9F80u, {self}));
        const bool below = signed_of(call(rt, ctx, 0x088DAA8Cu, {self})) < limit;
        if (below) {
            const u32 pair = self + index * 8u;
            const s32 state = s32_at(rt, pair + 0x5Cu);
            if (state < 0) {
                give(ctx, 0u);
                return;
            }
            if (state == 0 && word(rt, pair + 0x58u) == 0u) {
                give(ctx, 0u);
                return;
            }
        } else {
            call(rt, ctx, 0x088E7EBCu, {slot, index});
        }
        call(rt, ctx, 0x088CB3A4u, {call(rt, ctx, 0x088CBFD4u)});
    } else {
        const s32 limit = signed_of(call(rt, ctx, 0x088D9F80u, {self}));
        const bool below = signed_of(call(rt, ctx, 0x088DAA8Cu, {self})) < limit;
        if (!below) {
            call(rt, ctx, guest::heap_lock, {self + 0xC8u});
            call(rt, ctx, 0x088E7EBCu, {slot, index});
            call(rt, ctx, guest::heap_unlock, {self + 0xC8u});
        }
    }
    call(rt, ctx, 0x088E84B0u, {slot, 0u});
    if (word(rt, slot + 4u) == 1u) {
        give(ctx, 0u);
        return;
    }
    call(rt, ctx, 0x088DE24Cu, {self, 1u, 0u});
    u32 ran = 0u;
    if (call(rt, ctx, 0x088E8A84u, {slot, arg}) != 0u) {
        const s32 limit = signed_of(call(rt, ctx, 0x088D9F80u, {self}));
        const bool below = signed_of(call(rt, ctx, 0x088DAA8Cu, {self})) < limit;
        if (below) call(rt, ctx, 0x088E89A4u, {slot});
        call(rt, ctx, 0x088D1FBCu, {word(rt, self + 0x618u), index, flag});
        ran = 1u;
    }
    call(rt, ctx, 0x088D9BBCu, {self, 0u, 0u});
    give(ctx, ran);
}

// (self, index): tail-calls 0x088E845C with slot `index` (0x2F8 bytes each) of the array at self + 0xC0.
void func_088DAA64(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    const u32 index = argument(ctx, 1);
    const u32 offset = index * 0x2F8u;
    give(ctx, offset);
    tail_call(ctx, 0x088E845Cu, {word(rt, self + 0xC0u) + offset});
}

// Walks the 0x2F8-byte slots of `object` (count from 0x088D9F80, asked every step) and sets up the trackers:
// kind 4 with a clear flag byte at word(object + 0x598) + index * 8 takes the slot over (0x088E8A44, virtual +0x98 on
// the 0x134 object, virtual +0x64 on the 0x148 object, tracker virtual +0x10 with 1); kind 3 with bytes slot + 0x2A2 and
// tracker + 9 set calls the tracker's virtual +0x10 with 0. Returns 0.
void func_088DF63C(Runtime &rt, AllegrexContext &ctx) {
    const u32 object = argument(ctx, 0);
    GuestFrame frame(ctx, 0x20u);
    if (call(rt, ctx, 0x088D9E58u, {object}) == 0u) {
        give(ctx, 0u);
        return;
    }
    if (word(rt, object + 0x134u) == 0u) {
        give(ctx, 0u);
        return;
    }
    for (u32 index = 0u; signed_of(index) < signed_of(call(rt, ctx, 0x088D9F80u, {object})); ++index) {
        const u32 slots = word(rt, object + 0xC0u);
        const u32 slot = slots + index * 0x2F8u;
        give(ctx, slots);
        const u32 tracker = call(rt, ctx, 0x088F8D58u, {word(rt, object + 0x14Cu), index});
        const u32 kind = call(rt, ctx, 0x088E85C4u, {slot});
        if (kind == 4u) {
            const u32 flag = word(rt, object + 0x598u) + index * 8u;
            if (u8_at(rt, flag) == 0u) {
                call(rt, ctx, 0x088E8A44u, {slot, 5u, index * 8u});
                const u32 first = word(rt, object + 0x134u);
                call_virtual(rt, ctx, first, 0x98u, {first, index, flag});
                put8(rt, flag, 1u);
                const u32 second = word(rt, object + 0x148u);
                call_virtual(rt, ctx, second, 0x64u, {second, index, flag});
                call_virtual(rt, ctx, tracker, 0x10u, {tracker, 1u});
            }
        } else if (kind == 3u) {
            if (u8_at(rt, slot + 0x2A2u) != 0u && u8_at(rt, tracker + 9u) != 0u)
                call_virtual(rt, ctx, tracker, 0x10u, {tracker, 0u, index * 8u});
        }
    }
    give(ctx, 0u);
}

// Forwards to the virtual at +0x84 of the object the holder a0 points at, with the fourth argument masked to a byte; v0 holds
// the object's table when the target starts.
void func_088E46F0(Runtime &rt, AllegrexContext &ctx) {
    const u32 object = word(rt, argument(ctx, 0));
    const u32 table = word(rt, object);
    const u32 target = word(rt, table + 0x84u);
    give(ctx, table);
    tail_call(ctx, target, {object, argument(ctx, 1), argument(ctx, 2), argument(ctx, 3) & 0xFFu});
}

} // namespace st_088D0B0C_r216
} // namespace gt::game

GT_DECOMP(0x088D0B0Cu, gt::game::st_088D0B0C_r216::func_088D0B0C, gt::ReturnKind::Word);
GT_DECOMP(0x088D1BD0u, gt::game::st_088D0B0C_r216::func_088D1BD0, gt::ReturnKind::Word);
GT_DECOMP(0x088D7B04u, gt::game::st_088D0B0C_r216::func_088D7B04, gt::ReturnKind::Word);
GT_DECOMP(0x088DAA64u, gt::game::st_088D0B0C_r216::func_088DAA64, gt::ReturnKind::Word);
GT_DECOMP(0x088DF63Cu, gt::game::st_088D0B0C_r216::func_088DF63C, gt::ReturnKind::Word);
GT_DECOMP(0x088E46F0u, gt::game::st_088D0B0C_r216::func_088E46F0, gt::ReturnKind::Word);
