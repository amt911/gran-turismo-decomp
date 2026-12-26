// Structured rewrites of functions from 08937918 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/functions/0893.hpp"
#include "gt/functions/0895.hpp"
#include "gt/functions/08B3.hpp"
#include "gt/functions/08B7.hpp"
#include "gt/game/typed.hpp"
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_08937918 {

using namespace gt::game::structured;

// Opens the file named from this+0xC plus a suffix and, for the record picked in this+0x1F4, reads it into a new buffer and
// stores the record's +8 word in *slot (t0). Arguments: this, a1 (passed through), a2, a3, slot. Gives 0x08937AF4's buffer or 0.
void func_08937918(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    const u32 second = argument(ctx, 2);
    const u32 third = argument(ctx, 3);
    const u32 slot = argument(ctx, 4);
    GuestFrame frame(ctx, 0x240u);
    const u32 records = self + 0x1F4u;
    const GuestResult busy = call_full(rt, ctx, 0x0893656Cu, {self});
    const u32 prepared = call(rt, ctx, 0x08936578u, {self, busy.a1, second, third});
    if (busy.v0 != 0u) {
        give(ctx, 0u);
        return;
    }
    const u32 choice = call(rt, ctx, 0x08939920u, {records, prepared});
    if (choice == 0xFFFFFFFFu) {
        give(ctx, 0u);
        return;
    }
    const u32 record = call(rt, ctx, 0x08938EF0u, {records, choice});
    const u32 file = frame.at(0x108u);
    const u32 path = frame.at(8u);
    call(rt, ctx, 0x08B0CC04u, {file});
    call(rt, ctx, 0x08B7BB6Cu, {path, self + 0xCu});
    call(rt, ctx, 0x08B7B9ACu, {path, 0x08CA2220u});
    u32 buffer = 0u;
    if (signed_of(call(rt, ctx, 0x08B0C99Cu, {file, path, 0u, 0u})) >= 0) {
        call(rt, ctx, 0x08B0C5C0u, {file, 0u, word(rt, record + 4u), 0u});
        buffer = call(rt, ctx, 0x08937AF4u, {word(rt, record + 8u)});
        const u32 request = frame.at(0u);  // {buffer, size}
        put(rt, request + 4u, word(rt, record + 8u));
        put(rt, request, buffer);
        call(rt, ctx, 0x08B0C650u, {file, request});
        call(rt, ctx, 0x08B0C778u, {file});
        put(rt, slot, word(rt, record + 8u));
    }
    call(rt, ctx, 0x08B0C808u, {file});
    give(ctx, buffer);
}

} // namespace st_08937918
} // namespace gt::game

namespace gt::game {

using namespace structured;
using namespace st_08937918;

// Address of string `index` in the table at this+4 (count at +4, offsets from +0x10, each string after a 2-byte header), or 0 when
// the index is out of range.
GT_FUNCTION(0x08937D90u, func_08937D90, Word, (Game &game, u32 a0, u32 index)) {
    const u32 table = word(game, a0 + 4u);
    const u32 count = word(game, table + 4u);
    const u32 strings = table + 0x10u + count * 4u;
    u32 result = 0u;
    if (index < count) result = strings + word(game, table + index * 4u + 0x10u) + 2u;
    return result;
}

// Looks `key` up in the table at this+4 (count at +4, 8-byte entries {offset, key} from +0x10) and gives the address of its string
// (after the entries, past a 2-byte header), or 0 when the key is not there.
GT_FUNCTION(0x08938018u, func_08938018, Word, (Game &game, u32 a0, u32 key)) {
    const u32 table = word(game, a0 + 4u);
    const s32 count = s32_at(game, table + 4u);
    for (s32 index = 0; index < count; ++index) {
        const u32 entry = table + static_cast<u32>(index) * 8u;
        if (word(game, entry + 0x14u) == key) {
            const u32 offset = word(game, entry + 0x10u);
            return table + 0x10u + static_cast<u32>(count) * 8u + offset + 2u;
        }
    }
    return 0u;
}

// Loads the resource `key` of this (a1) into `destination` (a2) under the lock at this+0x3C, using the cache at this+0x28: a cached
// entry gives the cache's +4 word; otherwise the element is copied or unpacked, recorded in the cache, and its table's +0xC given.
GT_FUNCTION(0x08938CB4u, func_08938CB4, Word, (Game &game, u32 self, u32 key, u32 destination)) {
    Frame frame(game, 0x20u);
    const u32 lock = self + 0x3Cu;
    const u32 cache = self + 0x28u;
    u32 size = 0u;
    gt_libc_page_heap_heap_lock(game, lock);
    if (func_0893A414(game, cache, key, destination) != 0u) {
        size = word(game, cache + 4u);
    } else {
        const u32 index = func_08938684(game, self, key);
        const u32 table = word(game, self + 4u);
        if (index < word(game, table + 8u)) {
            const u32 offset = word(game, table + index * 8u + 0x14u);
            const u32 flags = u16_at(game, table + 4u);
            const u32 source = word(game, self + 0x24u) + offset;
            size = word(game, table + 0xCu);
            if ((flags & 1u) != 0u) {
                func_08938940(game, self, source, destination);
            } else {
                gt_libc_memcpy(game, destination, source, size);
            }
            func_0893A4AC(game, cache, key, index, destination);
        }
    }
    gt_libc_page_heap_heap_unlock(game, lock);
    return size;
}

// Counts the consecutive entries of this that answer `wanted` (a1), starting at the one 0x089399B8 finds; -1 when it finds none.
GT_FUNCTION(0x08939A50u, func_08939A50, Word, (Game &game, u32 self, u32 wanted)) {
    Frame frame(game, 0x20u);
    u32 index = func_089399B8(game, self, wanted);
    if (index == 0xFFFFFFFFu) {
        return 0xFFFFFFFFu;
    }
    u32 length = 1u;
    for (;;) {
        const u32 next = index + 1u;
        if (func_089398DC(game, self, next) != wanted) break;
        if (!(index < word(game, word(game, self + 4u) + 0x14u))) break;
        index = next;
        ++length;
    }
    return length;
}

// When this has no block at +4, takes one from 0x08939178 and, if it starts with the 'GTST' tag, sets it up. Gives 1 when set up.
GT_FUNCTION(0x08939D50u, func_08939D50, Void, (Game &game, u32 self, u32 a1)) {
    Frame frame(game, 0x10u);
    if (word(game, self + 4u) == 0u) {
        const u32 block = func_08939178(game, self, a1);
        put(game, self + 4u, block);
        if (block != 0u && word(game, block) == 0x54535447u) {
            func_08939AE8(game, self);
            func_08939BC0(game, self);
            return;
        }
    }
}

// Loads entry `index` (a1) of this into `destination` (a2): kind 1 (low nibble of header+0xC) goes through 0x08939828 and the cache
// at this+0xA0, the others are copied. Gives the size loaded, or 0 when the index is out of range.
GT_FUNCTION(0x08939DB8u, func_08939DB8, Word, (Game &game, u32 self, u32 index, u32 destination)) {
    Frame frame(game, 0x30u);
    const u32 header = word(game, self + 4u);
    if (!(index < word(game, header + 0x14u))) {
        return 0u;
    }
    const u32 offset = func_08939898(game, self, index);
    const u32 kind = word(game, header + 0xCu) & 0xFu;
    const u32 source = word(game, self + 0x1Cu) + offset;
    u32 size = word(game, header + 0x18u);
    if (kind == 1u) {
        const u32 key = func_089398DC(game, self, index);
        const bool cached = word(game, header + 8u) == 1u &&
                            func_0893A61C(game, self + 0xA0u, key, index, destination) != 0u;
        if (!cached) {
            func_08939828(game, self, source, destination);
            const u32 current = word(game, self + 4u);
            if (word(game, current + 8u) == 1u && (word(game, current + 0xCu) & 0xFu) == 1u) {
                func_0893A4AC(game, self + 0xA0u, key, index, destination);
            }
        }
    } else {
        if (word(game, header + 8u) == 2u) size = word(game, func_08938EF0(game, self, index) + 8u);
        gt_libc_memcpy(game, destination, source, size);
    }
    return size;
}

// Sets to -1 the word 0x0893A104 gives for each of the this+8 entries, between 0x08939F4C(this) and 0x08939F54(this).
GT_FUNCTION(0x0893A2ACu, func_0893A2AC, Void, (Game &game, u32 self)) {
    s32 count = 0;
    u32 index = 0u;
    {
        Frame frame(game, 0x10u);
        func_08939F4C(game, self);
        count = s32_at(game, self + 8u);
        if (count > 0) {
            do {
                const u32 entry = func_0893A104(game, self, index);
                put(game, entry, 0xFFFFFFFFu);
                ++index;
            } while (signed_of(index) < s32_at(game, self + 8u));
        }
    }
    if (index == 0u) {
        func_08939F54(game, self);
    } else {
        func_08939F54(game, self);
    }
}

// Ratio of the state's (this+8) +0x5AC value to its +0x57C limit (+0x580 when negative), the limit floored at 9.8. a1, a2, a3, t0
// and t1 are optional outputs for +0x5AC, +0x5A8, +0x57C, -(+0x580) and +0x594 scaled.
GT_FUNCTION(0x0893AD80u, func_0893AD80, Float,
            (Game &game, u32 a0, u32 out_value, u32 out_second, u32 out_upper, u32 out_lower, u32 out_scaled)) {
    const u32 state = word(game, a0 + 8u);
    const float value = float_at(game, state + 0x5ACu);
    if (out_value != 0u) put_float(game, out_value, value);
    if (out_second != 0u) put(game, out_second, word(game, state + 0x5A8u));
    if (out_upper != 0u) put(game, out_upper, word(game, state + 0x57Cu));
    if (out_lower != 0u) put_float(game, out_lower, -float_at(game, state + 0x580u));
    if (out_scaled != 0u) put_float(game, out_scaled, float_at(game, state + 0x594u) * float_of(0x3915656Cu));
    float limit = 0.0f <= value ? float_at(game, state + 0x57Cu) : float_at(game, state + 0x580u);
    const float floor_limit = float_of(0x411CCCCDu);
    if (limit <= floor_limit) limit = floor_limit;
    return value / limit;
}

// Wraps the angle at *a0 (radians) into the range -pi..pi by taking whole turns off it.
GT_FUNCTION(0x0893C4F0u, func_0893C4F0, Float, (Game &game, u32 a0)) {
    const float angle = float_at(game, a0);
    const float pi = float_of(0x40490FDBu);
    const float two_pi = float_of(0x40C90FDBu);
    const float turns = static_cast<float>(signed_of(gt::trunc_word((std::fabs(angle) + pi) / two_pi)));
    const float step = angle < 0.0f ? two_pi : float_of(0xC0C90FDBu);
    return angle + step * turns;
}

// Sets bit i of `mask` (a1), i = 0..3, when the +0xC8 value of part i (0x08955300(this, i)) is below the +0x364 value of
// entry i/2 (0x74 bytes each) of the table at this+0xC. Gives the mask.
GT_FUNCTION(0x0893C870u, func_0893C870, Word, (Game &game, u32 self, u32 mask)) {
    Frame frame(game, 0x20u);
    const u32 table = word(game, self + 0xCu);
    for (u32 index = 0u; index != 4u; ++index) {
        const u32 part = func_08955300(game, self, index);
        const u32 entry = table + (index / 2u) * 0x74u;
        if (float_at(game, part + 0xC8u) < float_at(game, entry + 0x364u)) mask |= 1u << index;
    }
    return mask;
}

} // namespace gt::game

GT_DECOMP(0x08937918u, gt::game::st_08937918::func_08937918, gt::ReturnKind::Word);
