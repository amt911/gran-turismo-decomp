// Structured rewrites of functions from 088D9DD0 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/functions/088D.hpp"
#include "gt/functions/088E.hpp"
#include "gt/functions/0891.hpp"
#include "gt/game/typed.hpp"
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_088D9DD0 {

using namespace gt::game::structured;

// When a1 >= 0 and 0x088D9F80 answers above a1 (signed) and the word at a0 + 0x14C is nonzero, tail-calls
// 0x088F8D58(that word, a1); otherwise v0 = 0.
void func_088DA5F4(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    const u32 limit = argument(ctx, 1);
    u32 target = 0u;
    {
        GuestFrame frame(ctx, 0x10u);
        if (signed_of(limit) >= 0) {
            const u32 result = call(rt, ctx, 0x088D9F80u, {self, limit});
            give(ctx, result);
            if (signed_of(limit) < signed_of(result)) {
                target = word(rt, self + 0x14Cu);
                give(ctx, target);
                if (target != 0u) tail_call(ctx, 0x088F8D58u, {target, limit});
            }
        }
        give(ctx, 0u);
    }
}

} // namespace st_088D9DD0
} // namespace gt::game

namespace gt::game {

using namespace structured;
using namespace st_088D9DD0;

// Forwards to the sub-object at self+0x5C8: while that word is set, 0x08917918(obj, 1) runs; it returns early when that
// result is 7, and again after a second call (on the same word) when the result is 6. Otherwise the object's vtable slot
// +0x30 is tail-called with (obj, self, a1); v0 is 0 when the word is unset, else the last call's result.
GT_FUNCTION(0x088D9DD0u, func_088D9DD0, Void, (Game &game, u32 self, u32 extra)) {
    u32 target = 0u;
    u32 object = 0u;
    {
        Frame frame(game, 0x10u);
        const u32 first = word(game, self + 0x5C8u);
        if (first == 0u) return;
        const u32 state = func_08917918(game, first);
        if (state == 7u) return;
        const u32 again = func_08917918(game, word(game, self + 0x5C8u));
        if (again == 6u) return;
        object = word(game, self + 0x5C8u);
        target = word(game, word(game, object) + 0x30u);
    }
    call_address(game, target, {object, self, extra});
}

// Forwards to the member at self+0x5C8: its virtual slot +0x18 with (member, 0), or 0 without a member.
GT_FUNCTION(0x088DA820u, func_088DA820, Word, (Game &game, u32 a0)) {
    const u32 member = word(game, a0 + 0x5C8u);
    if (member == 0u) return 0u;
    const u32 table = word(game, member);
    const u32 method = word(game, table + 0x18u);
    return call_pointer(game, method, {member, 0u}).v0;
}

// Forwards to the member at self+0x5C8: its virtual slot +0x3C with (member, 0), or 0 without a member.
GT_FUNCTION(0x088DA850u, func_088DA850, Word, (Game &game, u32 a0)) {
    const u32 member = word(game, a0 + 0x5C8u);
    if (member == 0u) return 0u;
    const u32 table = word(game, member);
    const u32 method = word(game, table + 0x3Cu);
    return call_pointer(game, method, {member, 0u}).v0;
}

// 0x088D9F80(self, index) first; when it answers non-zero, v0 is the signed maximum of -1 and the word at
// word(self + 0xC0) + index * 760 + 0x1FC, else -1.
GT_FUNCTION(0x088DA9E0u, func_088DA9E0, Word, (Game &game, u32 self, u32 index)) {
    Frame frame(game, 0x10u);
    const u32 offset = index * 760u;
    u32 best = 0xFFFFFFFFu;
    if (func_088D9F80(game, self) != 0u) {
        const u32 entry = word(game, self + 0xC0u) + offset;
        const u32 value = word(game, entry + 0x1FCu);
        best = signed_of(value) > signed_of(best) ? value : best;
    }
    return best;
}

// The 64-bit time left until the deadline at word(self + 0x130) + 0x38 (v1:v0, capped at 60000); 0 once reached or when
// 0x088DAA84(self) answers non-zero; 60000 with no deadline.
GT_FUNCTION(0x088DAC34u, func_088DAC34, DoubleWord, (Game &game, u32 self)) {
    Frame frame(game, 0x10u);
    u32 left = 0u;
    if (func_088DAA84(game, self) == 0u) {
        const u64 now = func_088D9C70(game, self);
        const u32 record = word(game, self + 0x130u);
        const u32 low = word(game, record + 0x38u);
        const u32 high = word(game, record + 0x3Cu);
        if ((low | high) == 0u) {
            left = 60000u;
        } else if (static_cast<u32>(now >> 32) < high || (static_cast<u32>(now >> 32) == high && static_cast<u32>(now) < low)) {
            const u32 difference = low - static_cast<u32>(now);
            const u32 borrow = low < difference ? 1u : 0u;
            const u32 difference_high = high - static_cast<u32>(now >> 32) - borrow;
            left = (difference_high != 0u || 60000u < difference) ? 60000u : difference;
        }
    }
    return pair(left, 0u);
}

// 0x088E4AA8(word(self + 0x640)) decides: the halfword at word(self + 0x130) + 0x10 is copied to its +0xA, or +0xA is
// cleared; then word(self + 0x640), when present, is tail-called as 0x088E4360(object, 0xB, 1, 0), else v0 = 0.
GT_FUNCTION(0x088DC718u, func_088DC718, Void, (Game &game, u32 self)) {
    Frame frame(game, 0x10u);
    if (func_088E4AA8(game, word(game, self + 0x640u)) != 0u) {
        const u32 record = word(game, self + 0x130u);
        put16(game, record + 0xAu, u16_at(game, record + 0x10u));
    } else {
        put16(game, word(game, self + 0x130u) + 0xAu, 0u);
    }
    const u32 object = word(game, self + 0x640u);
    if (object == 0u) {
        return;
    }
    frame.close();
    func_088E4360(game, object);
}

// Message dispatch (self, kind, -, first, second, sixth, ...): kind 0 goes to the listener at self+0x134's virtual +0xC0
// with (listener, a1, first, second) (a1 = the fourth argument register), kind 1 tail-calls 0x088DA964(self, first, sixth,
// second), anything else answers 1.
GT_FUNCTION(0x088DC804u, func_088DC804, Word, (Game &game, u32 self, u32 kind, u32 sixth, u32 first, u32 second, u32 a5)) {
    if (kind == 0u) {
        const u32 listener = word(game, self + 0x134u);
        if (listener == 0u) return listener;
        const u32 table = word(game, listener);
        const u32 method = word(game, table + 0xC0u);
        low_word_before(game, table);
        return call_address(game, method, {listener, kind, first, second, second, a5}).v0;
    }
    if (kind == 1u) return func_088DA964(game, self, first);
    return 1u;
}

} // namespace gt::game

GT_DECOMP(0x088DA5F4u, gt::game::st_088D9DD0::func_088DA5F4, gt::ReturnKind::Word);
