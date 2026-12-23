// Structured rewrites of functions from 088D9DD0 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_088D9DD0 {

using namespace gt::game::structured;

// Forwards to the sub-object at self+0x5C8: while that word is set, 0x08917918(obj, 1) runs; it returns early when that
// result is 7, and again after a second call (on the same word) when the result is 6. Otherwise the object's vtable slot
// +0x30 is tail-called with (obj, self, a1); v0 is 0 when the word is unset, else the last call's result.
void func_088D9DD0(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    const u32 extra = argument(ctx, 1);
    u32 target = 0u;
    u32 object = 0u;
    {
        GuestFrame frame(ctx, 0x10u);
        const u32 first = word(rt, self + 0x5C8u);
        give(ctx, first);
        if (first == 0u) return;
        const u32 state = call(rt, ctx, 0x08917918u, {first, 1u});
        if (state == 7u) return;
        const u32 again = call(rt, ctx, 0x08917918u, {word(rt, self + 0x5C8u), 1u});
        if (again == 6u) return;
        object = word(rt, self + 0x5C8u);
        target = word(rt, word(rt, object) + 0x30u);
        give(ctx, target);
    }
    tail_call(ctx, target, {object, self, extra});
}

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

// Forwards to the member at self+0x5C8: its virtual slot +0x18 with (member, 0), or 0 without a member.
void func_088DA820(Runtime &rt, AllegrexContext &ctx) {
    const u32 member = word(rt, argument(ctx, 0) + 0x5C8u);
    give(ctx, 0u);
    if (member == 0u) return;
    const u32 table = word(rt, member);
    const u32 method = word(rt, table + 0x18u);
    give(ctx, method);
    tail_call(ctx, method, {member, 0u});
}

// Forwards to the member at self+0x5C8: its virtual slot +0x3C with (member, 0), or 0 without a member.
void func_088DA850(Runtime &rt, AllegrexContext &ctx) {
    const u32 member = word(rt, argument(ctx, 0) + 0x5C8u);
    give(ctx, 0u);
    if (member == 0u) return;
    const u32 table = word(rt, member);
    const u32 method = word(rt, table + 0x3Cu);
    give(ctx, method);
    tail_call(ctx, method, {member, 0u});
}

// 0x088D9F80(self, index) first; when it answers non-zero, v0 is the signed maximum of -1 and the word at
// word(self + 0xC0) + index * 760 + 0x1FC, else -1.
void func_088DA9E0(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    const u32 index = argument(ctx, 1);
    GuestFrame frame(ctx, 0x10u);
    const u32 offset = index * 760u;
    u32 best = 0xFFFFFFFFu;
    if (call(rt, ctx, 0x088D9F80u, {self, index}) != 0u) {
        const u32 entry = word(rt, self + 0xC0u) + offset;
        const u32 value = word(rt, entry + 0x1FCu);
        best = signed_of(value) > signed_of(best) ? value : best;
    }
    give(ctx, best);
}

// The 64-bit time left until the deadline at word(self + 0x130) + 0x38 (v1:v0, capped at 60000); 0 once reached or when
// 0x088DAA84(self) answers non-zero; 60000 with no deadline.
void func_088DAC34(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    GuestFrame frame(ctx, 0x10u);
    u32 left = 0u;
    if (call(rt, ctx, 0x088DAA84u, {self}) == 0u) {
        const GuestResult now = call_full(rt, ctx, 0x088D9C70u, {self});
        const u32 record = word(rt, self + 0x130u);
        const u32 low = word(rt, record + 0x38u);
        const u32 high = word(rt, record + 0x3Cu);
        if ((low | high) == 0u) {
            left = 60000u;
        } else if (now.v1 < high || (now.v1 == high && now.v0 < low)) {
            const u32 difference = low - now.v0;
            const u32 borrow = low < difference ? 1u : 0u;
            const u32 difference_high = high - now.v1 - borrow;
            left = (difference_high != 0u || 60000u < difference) ? 60000u : difference;
        }
    }
    give_pair(ctx, left, 0u);
}

// Searches the indices below the count 0x088D9F80(self) returns (asked again each step) for the first one
// 0x088DB2C8(self, index) accepts; returns that index, or -1 when the count runs out first.
void func_088DB2E4(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    GuestFrame frame(ctx, 0x10u);
    for (u32 index = 0u;; ++index) {
        const u32 count = call(rt, ctx, 0x088D9F80u, {self});
        if (index >= count) {
            give(ctx, 0xFFFFFFFFu);
            return;
        }
        if (call(rt, ctx, 0x088DB2C8u, {self, index}) != 0u) {
            give(ctx, index);
            return;
        }
    }
}

// Returns 1 when the object's slot at +0x640 is already set. Otherwise the slot is refilled from +0x63C under the heap lock
// (0x088E412C, heap_lock, heap_unlock, 0x088E4160); when it is then set, 0x088E58DC(slot) decides: 0 releases the slot
// (virtual +0x70 of +0x148, then 0x088E49D0, slot cleared; result 0), else it finishes it (0x088E4B08, 0x088E4B34, the same
// virtual, 0x088E49C8, 0x088E5148, 0x088E4718; result 1).
void func_088DC1F0(Runtime &rt, AllegrexContext &ctx) {
    const u32 object = argument(ctx, 0);
    const u32 pending = object + 0xC8u;
    u32 result = 1u;
    GuestFrame frame(ctx, 0x10u);
    if (word(rt, object + 0x640u) == 0u) {
        put8(rt, object + 0x5BCu, 1u);
        call(rt, ctx, 0x088E412Cu, {1u});
        put(rt, object + 0x5B0u, 0u);
        call(rt, ctx, guest::heap_lock, {pending});
        put(rt, object + 0x640u, word(rt, object + 0x63Cu));
        call(rt, ctx, guest::heap_unlock, {pending});
        call(rt, ctx, 0x088E4160u, {});
        const u32 slot = word(rt, object + 0x640u);
        result = 0u;
        if (slot != 0u) {
            if (call(rt, ctx, 0x088E58DCu, {slot}) == 0u) {
                const u32 owner = word(rt, object + 0x148u);
                const u32 value = call_virtual(rt, ctx, owner, 0x70u, {owner});
                call(rt, ctx, 0x088E49D0u, {word(rt, object + 0x640u), value});
                put(rt, object + 0x640u, 0u);
            } else {
                call(rt, ctx, 0x088E4B08u,
                     {word(rt, object + 0x640u), 0x088DE6F8u, 0x088DB990u, 0x088E15BCu, object, word(rt, object + 0x124u)});
                call(rt, ctx, 0x088E4B34u, {word(rt, object + 0x640u), 0x088DC128u, object});
                const u32 owner = word(rt, object + 0x148u);
                const u32 value = call_virtual(rt, ctx, owner, 0x70u, {owner});
                call(rt, ctx, 0x088E49C8u, {word(rt, object + 0x640u), value});
                call(rt, ctx, 0x088E5148u, {word(rt, object + 0x640u), 0u, 0u});
                call(rt, ctx, 0x088E4718u, {word(rt, object + 0x640u), 0x088DCBD4u, object});
                result = 1u;
            }
        }
    }
    give(ctx, result);
}

// 0x088E4AA8(word(self + 0x640)) decides: the halfword at word(self + 0x130) + 0x10 is copied to its +0xA, or +0xA is
// cleared; then word(self + 0x640), when present, is tail-called as 0x088E4360(object, 0xB, 1, 0), else v0 = 0.
void func_088DC718(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    GuestFrame frame(ctx, 0x10u);
    if (call(rt, ctx, 0x088E4AA8u, {word(rt, self + 0x640u)}) != 0u) {
        const u32 record = word(rt, self + 0x130u);
        put16(rt, record + 0xAu, u16_at(rt, record + 0x10u));
    } else {
        put16(rt, word(rt, self + 0x130u) + 0xAu, 0u);
    }
    const u32 object = word(rt, self + 0x640u);
    if (object == 0u) {
        give(ctx, object);
        return;
    }
    tail_call(ctx, 0x088E4360u, {object, 0xBu, 1u, 0u});
}

// Message dispatch (self, kind, -, first, second, sixth, ...): kind 0 goes to the listener at self+0x134's virtual +0xC0
// with (listener, a1, first, second) (a1 = the fourth argument register), kind 1 tail-calls 0x088DA964(self, first, sixth,
// second), anything else answers 1.
void func_088DC804(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    const u32 kind = argument(ctx, 1);
    const u32 sixth = argument(ctx, 2);
    const u32 first = argument(ctx, 3);
    const u32 second = argument(ctx, 4);
    if (kind == 0u) {
        const u32 listener = word(rt, self + 0x134u);
        give(ctx, listener);
        if (listener == 0u) return;
        const u32 table = word(rt, listener);
        give(ctx, table);
        const u32 method = word(rt, table + 0xC0u);
        tail_call(ctx, method, {listener, argument(ctx, 1), first, second});
        return;
    }
    give(ctx, 1u);
    if (kind == 1u) tail_call(ctx, 0x088DA964u, {self, first, sixth, second});
}

// Counts the records (0x2F8 bytes each, from word(self + 0xC0)) among the 0x088D9F80(self) entries whose word at +4 is 1
// and whose signed word at +0x1FC is at least -1; returns that count.
void func_088DD870(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    GuestFrame frame(ctx, 0x10u);
    const u32 count = call(rt, ctx, 0x088D9F80u, {self});
    u32 matched = 0u;
    for (u32 index = 0u; index < count; ++index) {
        const u32 entry = word(rt, self + 0xC0u) + index * 0x2F8u;
        if (word(rt, entry + 4u) == 1u && s32_at(rt, entry + 0x1FCu) >= -1) ++matched;
    }
    give(ctx, matched);
}

// Tallies the records (0x2F8 bytes each, from word(block + 0xC0)) among the 0x088D9F80(block) entries by kind (+4) and
// zero flag (+0x1C): kind 1 adds to +0x5A4 and, with flag 0, to +0x5AC; every kind but 3 adds to +0x5A0 and, with flag 0,
// to +0x5A8. v0 is 0.
void func_088DD8E0(Runtime &rt, AllegrexContext &ctx) {
    const u32 block = argument(ctx, 0);
    GuestFrame frame(ctx, 0x10u);
    const u32 count = call(rt, ctx, 0x088D9F80u, {block});
    u32 kind_one = 0u, kind_one_zero = 0u, not_three = 0u, not_three_zero = 0u;
    for (u32 index = 0u; index < count; ++index) {
        const u32 entry = word(rt, block + 0xC0u) + index * 0x2F8u;
        const u32 kind = word(rt, entry + 4u);
        const bool zero_flag = word(rt, entry + 0x1Cu) == 0u;
        if (kind == 1u) {
            kind_one += 1u;
            if (zero_flag) kind_one_zero += 1u;
        }
        if (kind != 3u) {
            not_three += 1u;
            if (zero_flag) not_three_zero += 1u;
        }
    }
    put(rt, block + 0x5ACu, kind_one_zero);
    put(rt, block + 0x5A0u, not_three);
    put(rt, block + 0x5A4u, kind_one);
    put(rt, block + 0x5A8u, not_three_zero);
    give(ctx, 0u);
}

} // namespace st_088D9DD0
} // namespace gt::game

GT_DECOMP(0x088D9DD0u, gt::game::st_088D9DD0::func_088D9DD0, gt::ReturnKind::Word);
GT_DECOMP(0x088DA5F4u, gt::game::st_088D9DD0::func_088DA5F4, gt::ReturnKind::Word);
GT_DECOMP(0x088DA820u, gt::game::st_088D9DD0::func_088DA820, gt::ReturnKind::Word);
GT_DECOMP(0x088DA850u, gt::game::st_088D9DD0::func_088DA850, gt::ReturnKind::Word);
GT_DECOMP(0x088DA9E0u, gt::game::st_088D9DD0::func_088DA9E0, gt::ReturnKind::Word);
GT_DECOMP(0x088DAC34u, gt::game::st_088D9DD0::func_088DAC34, gt::ReturnKind::DoubleWord);
GT_DECOMP(0x088DB2E4u, gt::game::st_088D9DD0::func_088DB2E4, gt::ReturnKind::Word);
GT_DECOMP(0x088DC1F0u, gt::game::st_088D9DD0::func_088DC1F0, gt::ReturnKind::Word);
GT_DECOMP(0x088DC718u, gt::game::st_088D9DD0::func_088DC718, gt::ReturnKind::Word);
GT_DECOMP(0x088DC804u, gt::game::st_088D9DD0::func_088DC804, gt::ReturnKind::Word);
GT_DECOMP(0x088DD870u, gt::game::st_088D9DD0::func_088DD870, gt::ReturnKind::Word);
GT_DECOMP(0x088DD8E0u, gt::game::st_088D9DD0::func_088DD8E0, gt::ReturnKind::Word);
