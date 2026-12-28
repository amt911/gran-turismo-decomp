// Structured rewrites of functions from 08937918 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/types/088A.hpp"
#include "gt/types/0893.hpp"
#include "gt/types/shared.hpp"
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

} // namespace st_08937918
} // namespace gt::game

namespace gt::game {

using namespace structured;
using namespace st_08937918;

// Address of string `index` in the table at this+4 (count at +4, offsets from +0x10, each string after a 2-byte header), or 0 when
// the index is out of range.
GT_FUNCTION(0x08937D90u, func_08937D90, Word, (Game &game, Ptr<Object_08937B28> a0, u32 index)) {
    const Ptr<Object_08937B60_member> table = a0->f4;
    const u32 count = table->f4;
    const u32 strings = table + 0x10u + count * 4u;
    u32 result = 0u;
    if (index < count) result = strings + table->f10[index] + 2u;
    return result;
}

// Looks `key` up in the table at this+4 (count at +4, 8-byte entries {offset, key} from +0x10) and gives the address of its string
// (after the entries, past a 2-byte header), or 0 when the key is not there.
GT_FUNCTION(0x08938018u, func_08938018, Word, (Game &game, Ptr<Object_08937DE8> a0, u32 key)) {
    const Ptr<Object_08937E20_member> table = a0->f4;
    const s32 count = signed_of(table->f4);
    for (s32 index = 0; index < count; ++index) {
        if (table->f10[index].f4 == key) {
            const u32 offset = table->f10[index].f0;
            return table + 0x10u + static_cast<u32>(count) * 8u + offset + 2u;
        }
    }
    return 0u;
}

// Loads the resource `key` of this (a1) into `destination` (a2) under the lock at this+0x3C, using the cache at this+0x28: a cached
// entry gives the cache's +4 word; otherwise the element is copied or unpacked, recorded in the cache, and its table's +0xC given.
GT_FUNCTION(0x08938CB4u, func_08938CB4, Word, (Game &game, Ptr<Object_089382B0> self, u32 key, Ptr<Object_0880D054_2> destination)) {
    Frame frame(game, 0x20u);
    const u32 lock = self + 0x3Cu;
    const Ptr<Object_08939F4C> cache = address_of(self->f28);
    u32 size = 0u;
    gt_libc_page_heap_heap_lock(game, lock);
    if (func_0893A414(game, cache, key, destination) != 0u) {
        size = cache->f4;
    } else {
        const u32 index = func_08938684(game, self, key);
        const Ptr<Object_08938AA4_1> table = self->f4;
        if (index < table->f8) {
            const u32 offset = table->f10[index].f4;
            const u32 flags = table->f4;
            const Ptr<u8> source = self->f24 + offset;
            size = table->fC;
            if ((flags & 1u) != 0u) {
                func_08938940(game, self, source, destination);
            } else {
                gt_libc_memcpy(game, destination, source, size);
            }
            func_0893A4AC(game, cache, key, index, address_of(destination->f0[0u]));
        }
    }
    gt_libc_page_heap_heap_unlock(game, lock);
    return size;
}

// Counts the consecutive entries of this that answer `wanted` (a1), starting at the one 0x089399B8 finds; -1 when it finds none.
GT_FUNCTION(0x08939A50u, func_08939A50, Word, (Game &game, Ptr<Object_08938E50> self, u32 wanted)) {
    Frame frame(game, 0x20u);
    u32 index = func_089399B8(game, self, wanted);
    if (index == 0xFFFFFFFFu) {
        return 0xFFFFFFFFu;
    }
    u32 length = 1u;
    for (;;) {
        const u32 next = index + 1u;
        if (func_089398DC(game, self, next) != wanted) break;
        if (!(index < self->f4->f14)) break;
        index = next;
        ++length;
    }
    return length;
}

// When this has no block at +4, takes one from 0x08939178 and, if it starts with the 'GTST' tag, sets it up. Gives 1 when set up.
GT_FUNCTION(0x08939D50u, func_08939D50, Void, (Game &game, Ptr<Object_08938E50> self, u32 a1)) {
    Frame frame(game, 0x10u);
    if (self->f4 == 0u) {
        const Ptr<Object_08938F18_member> block = func_08939178(game, self, a1);
        self->f4 = block;
        if (block != 0u && block->f0 == 0x54535447u) {
            func_08939AE8(game, self);
            func_08939BC0(game, self);
            return;
        }
    }
}

// Loads entry `index` (a1) of this into `destination` (a2): kind 1 (low nibble of header+0xC) goes through 0x08939828 and the cache
// at this+0xA0, the others are copied. Gives the size loaded, or 0 when the index is out of range.
GT_FUNCTION(0x08939DB8u, func_08939DB8, Word, (Game &game, Ptr<Object_089382B0> self, u32 index, Ptr<Object_0880D054_2> destination)) {
    Frame frame(game, 0x30u);
    const Ptr<Object_08938AA4_1> header = self->f4;
    if (!(index < header->f10[0u].f4)) {
        return 0u;
    }
    const u32 offset = func_08939898(game, self, index);
    const u32 kind = header->fC & 0xFu;
    const Ptr<u8> source = self->f1C + offset;
    u32 size = word(game, header + 0x18u);
    if (kind == 1u) {
        const u32 key = func_089398DC(game, pointer_cast<Object_08938E50>(self), index);
        const bool cached = header->f8 == 1u &&
                            func_0893A61C(game, self + 0xA0u, key, index, destination) != 0u;
        if (!cached) {
            func_08939828(game, self, source, destination);
            const Ptr<Object_08938AA4_1> current = self->f4;
            if (current->f8 == 1u && (current->fC & 0xFu) == 1u) {
                func_0893A4AC(game, self + 0xA0u, key, index, address_of(destination->f0[0u]));
            }
        }
    } else {
        if (header->f8 == 2u) size = Ptr<Object_08939DB8_given>(func_08938EF0(game, pointer_cast<Object_08938E50>(self), index))->f8;
        gt_libc_memcpy(game, destination, source, size);
    }
    return size;
}

// Sets to -1 the word 0x0893A104 gives for each of the this+8 entries, between 0x08939F4C(this) and 0x08939F54(this).
GT_FUNCTION(0x0893A2ACu, func_0893A2AC, Void, (Game &game, Ptr<Object_08939F4C> self)) {
    s32 count = 0;
    u32 index = 0u;
    {
        Frame frame(game, 0x10u);
        func_08939F4C(game, self);
        count = signed_of(self->f8);
        if (count > 0) {
            do {
                const Ptr<u32> entry = func_0893A104(game, self, index);
                *entry = 0xFFFFFFFFu;
                ++index;
            } while (signed_of(index) < signed_of(self->f8));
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
            (Game &game, Ptr<Object_0893AD80> a0, Ptr<float> out_value, Ptr<Object_0893AD80_2> out_second, Ptr<Object_0893AD80_3> out_upper, Ptr<float> out_lower, Ptr<float> out_scaled)) {
    const Ptr<Object_0893AD80_state> state = a0->f8;
    const float value = state->f5AC;
    if (out_value != 0u) *out_value = value;
    if (out_second != 0u) out_second->f0 = state->f5A8;
    if (out_upper != 0u) out_upper->f0 = bits(state->f57C);
    if (out_lower != 0u) *out_lower = -state->f580;
    if (out_scaled != 0u) *out_scaled = state->f594 * float_of(0x3915656Cu);
    float limit = 0.0f <= value ? float(state->f57C) : float(state->f580);
    const float floor_limit = float_of(0x411CCCCDu);
    if (limit <= floor_limit) limit = floor_limit;
    return value / limit;
}

// Wraps the angle at *a0 (radians) into the range -pi..pi by taking whole turns off it.
GT_FUNCTION(0x0893C4F0u, func_0893C4F0, Float, (Game &game, Ptr<float> a0)) {
    const float angle = *a0;
    const float pi = float_of(0x40490FDBu);
    const float two_pi = float_of(0x40C90FDBu);
    const float turns = static_cast<float>(signed_of(gt::trunc_word((std::fabs(angle) + pi) / two_pi)));
    const float step = angle < 0.0f ? two_pi : float_of(0xC0C90FDBu);
    return angle + step * turns;
}

// Sets bit i of `mask` (a1), i = 0..3, when the +0xC8 value of part i (0x08955300(this, i)) is below the +0x364 value of
// entry i/2 (0x74 bytes each) of the table at this+0xC. Gives the mask.
GT_FUNCTION(0x0893C870u, func_0893C870, Word, (Game &game, Ptr<Car> self, u32 mask)) {
    Frame frame(game, 0x20u);
    const Ptr<CarRecord> table = self->record;
    for (u32 index = 0u; index != 4u; ++index) {
        const Ptr<Object_0893C870_part> part = func_08955300(game, self, index);
        if (part->fC8 < table->f360[index / 2u].f0[1u]) mask |= 1u << index;
    }
    return mask;
}

} // namespace gt::game

