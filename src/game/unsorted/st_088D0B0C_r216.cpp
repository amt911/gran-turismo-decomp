// Structured rewrites of functions from 088D0B0C on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/functions/088D.hpp"
#include "gt/functions/088E.hpp"
#include "gt/functions/088F.hpp"
#include "gt/game/typed.hpp"
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_088D0B0C_r216 {

using namespace gt::game::structured;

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

} // namespace st_088D0B0C_r216
} // namespace gt::game

namespace gt::game {

using namespace structured;
using namespace st_088D0B0C_r216;

// Advances an animation clock: `object` (+0 current, +4 rate, +0x28 level, +0xC / +0x14 / +0x18 words, +0x24 / +0x27 bytes),
// `first` (a vector the frame fills), `context` (the animation state). Uses 0x088FAC80, 0x088FB000, 0x088FB144,
// 0x088FB028, 0x088FB17C and 0x088FB100; returns as the asm leaves v0.
GT_FUNCTION(0x088D0B0Cu, func_088D0B0C, Void, (Game &game, u32 object, u32 first, u32 context)) {
    Frame frame(game, 0x30u);
    func_088FAC80(game, frame.at(0u), context, first, float_at(game, object));
    const float value = float_at(game, frame.at(4u));
    if (value < 0.0f) return;
    put_float(game, object, value);
    const float clock = func_088FB000(game, context);
    const s32 steps = signed_of(func_088FB144(game, context, clock, float_at(game, object + 4u), float_at(game, object)));
    bool advance = false;
    if (steps > 0) {
        const float rate = float_at(game, object + 4u);
        const float level = func_088FB028(game, context);
        advance = (level - 10.0f) <= rate;
    } else if (steps < 0) {
        advance = true;
    }
    if (advance) {
        const u32 count = static_cast<u32>(steps) + word(game, object + 0x18u);
        put(game, object + 0x18u, count);
        const float clock_again = func_088FB000(game, context);
        const float level = func_088FB17C(game, context, clock_again, float_at(game, object + 4u), float_at(game, object));
        const u32 current = word(game, object + 0x18u);
        const u32 stored = word(game, object + 0x14u);
        put_float(game, object + 0x28u, level);
        const bool passed = signed_of(stored) < signed_of(current);
        if (passed) {
            const u32 held = u8_at(game, object + 0x27u);
            if (held == 0u) {
                put(game, object + 0x14u, current);
                put8(game, object + 0x24u, 1u);
            }
            put(game, object + 0xCu, 0u);
        }
    }
    const float limit = float_at(game, object);
    if (limit <= float_at(game, object + 0xCu)) return;
    const float reached = func_088FB100(game, context, 0u, limit, float_at(game, object + 4u));
    if (reached <= 0.0f) return;
    const u32 target = word(game, object + 0x14u);
    const u32 current = word(game, object + 0x18u);
    if (target != current) return;
    put_float(game, object + 0xCu, float_at(game, object));
}

// (self, index): tail-calls 0x088E845C with slot `index` (0x2F8 bytes each) of the array at self + 0xC0.
GT_FUNCTION(0x088DAA64u, func_088DAA64, Word, (Game &game, u32 self, u32 index)) {
    const u32 offset = index * 0x2F8u;
    return func_088E845C(game, word(game, self + 0xC0u) + offset);
}

// Walks the 0x2F8-byte slots of `object` (count from 0x088D9F80, asked every step) and sets up the trackers:
// kind 4 with a clear flag byte at word(object + 0x598) + index * 8 takes the slot over (0x088E8A44, virtual +0x98 on
// the 0x134 object, virtual +0x64 on the 0x148 object, tracker virtual +0x10 with 1); kind 3 with bytes slot + 0x2A2 and
// tracker + 9 set calls the tracker's virtual +0x10 with 0. Returns 0.
GT_FUNCTION(0x088DF63Cu, func_088DF63C, Void, (Game &game, u32 object)) {
    Frame frame(game, 0x20u);
    if (func_088D9E58(game, object) == 0u) {
        return;
    }
    if (word(game, object + 0x134u) == 0u) {
        return;
    }
    for (u32 index = 0u; signed_of(index) < signed_of(func_088D9F80(game, object)); ++index) {
        const u32 slots = word(game, object + 0xC0u);
        const u32 slot = slots + index * 0x2F8u;
        const u32 tracker = func_088F8D58(game, word(game, object + 0x14Cu), index);
        const u32 kind = func_088E85C4(game, slot);
        if (kind == 4u) {
            const u32 flag = word(game, object + 0x598u) + index * 8u;
            if (u8_at(game, flag) == 0u) {
                func_088E8A44(game, slot, 5u);
                const u32 first = word(game, object + 0x134u);
                call_virtual(game, first, 0x98u, {first, index, flag});
                put8(game, flag, 1u);
                const u32 second = word(game, object + 0x148u);
                call_virtual(game, second, 0x64u, {second, index, flag});
                call_virtual(game, tracker, 0x10u, {tracker, 1u});
            }
        } else if (kind == 3u) {
            if (u8_at(game, slot + 0x2A2u) != 0u && u8_at(game, tracker + 9u) != 0u)
                call_virtual(game, tracker, 0x10u, {tracker, 0u, index * 8u});
        }
    }
}

// Forwards to the virtual at +0x84 of the object the holder a0 points at, with the fourth argument masked to a byte; v0 holds
// the object's table when the target starts.
GT_FUNCTION(0x088E46F0u, func_088E46F0, Word, (Game &game, u32 a0, u32 a1, u32 a2, u32 a3)) {
    const u32 object = word(game, a0);
    const u32 table = word(game, object);
    const u32 target = word(game, table + 0x84u);
    low_word_before(game, table);
    return call_address(game, target, {object, a1, a2, a3 & 0xFFu}).v0;
}

} // namespace gt::game

GT_DECOMP(0x088D7B04u, gt::game::st_088D0B0C_r216::func_088D7B04, gt::ReturnKind::Word);
