// Functions that share the helpers of this file.
#include "gt/functions/0896.hpp"
#include "gt/functions/089D.hpp"
#include "gt/functions/08A5.hpp"
#include "gt/functions/08B5.hpp"
#include "gt/functions/08BE.hpp"
#include "gt/functions/08C1.hpp"
#include "gt/game/typed.hpp"

namespace gt::game {

using namespace structured;

namespace {

void copy_element_head(Runtime &rt, u32 target, u32 source) {
    const u32 first = word(rt, source + 4u), second = word(rt, source + 8u);
    float values[5];
    for (u32 index = 0u; index < 5u; ++index) values[index] = float_at(rt, source + 0xCu + 4u * index);
    put(rt, target + 4u, first);
    put(rt, target + 8u, second);
    for (u32 index = 0u; index < 5u; ++index) put_float(rt, target + 0xCu + 4u * index, values[index]);
}

} // namespace

// 0x08C11600 (self = a0, position = a1, value = a2): the libstdc++ vector<0x60-byte element>::insert of a copy of
// *value before `position`. With room left the last element is constructed again at the end, a temporary element is
// built from *value in the frame, the elements after `position` are moved one slot up (func_089641C4 for the parts),
// the temporary is assigned into *position and destroyed (func_089D6684). Without room the length check reports through
// func_08B5ADDC(0x08CA8F14) at the maximum size, func_08A5BC20 allocates 1 / twice the size / the overflow marker
// elements' bytes, func_08BE7BDC copies the prefix (the answer is where the new element goes, constructed from *value)
// and the suffix, func_08BE59D4 destroys the old range and func_08A5BC54 frees it. v0 is the last callee's.
GT_FUNCTION(0x08C11600u, func_08C11600, Void, (Game &game, u32 self, u32 position, u32 value)) {
    Frame frame(game, 0xB0u);
    const auto at = [&](u32 offset) { return frame.at(offset); };
    const u32 temporary = at(0x10u);
    if (word(game, self + 4u) != word(game, self + 8u)) {
        const u32 end = word(game, self + 4u);
        if (end != 0u) {
                           u32 source = end - 0x60u;
                           copy_element_head(game, end, source);
                           put(game, end, 0x08CCFF88u);
                           func_0896418C(game, end + 0x20u, source + 0x20u);
                           put(game, end + 0x30u, word(game, source + 0x30u));
                           func_0896418C(game, end + 0x40u, source + 0x40u);
                           put(game, end + 0x50u, word(game, source + 0x50u));
                       }
        put(game, self + 4u, (end != 0u ? word(game, self + 4u) : 0u) + 0x60u);
        {
            copy_element_head(game, temporary, value);
            put(game, temporary, 0x08CCFF88u);
            func_0896418C(game, temporary + 0x20u, value + 0x20u);
            put(game, temporary + 0x30u, word(game, value + 0x30u));
            func_0896418C(game, temporary + 0x40u, value + 0x40u);
            put(game, temporary + 0x50u, word(game, value + 0x50u));
        }
        const u32 grown = word(game, self + 4u);
        // The elements from `position` up to the one before the constructed copy move up one slot: the original's
        // (grown - 0xC0 - position) / 0x60.
        const s32 moved = static_cast<s32>(static_cast<u32>(static_cast<s32>((grown - 0xC0u - position)) >> 5) * 0xAAAAAAABu);
        if (moved > 0) {
            u32 to = grown - 0x60u;
            u32 from = grown - 0xC0u - 0x60u;
            for (s32 done = 0; done != moved; ++done) {
                to -= 0x60u;
                {
                    copy_element_head(game, to, from);
                    if (to + 0x20u != from + 0x20u) {
                        func_089641C4(game, to + 0x20u, from + 0x20u);
                        put(game, to + 0x30u, word(game, from + 0x30u));
                    }
                    if (to + 0x40u != from + 0x40u) {
                        func_089641C4(game, to + 0x40u, from + 0x40u);
                        put(game, to + 0x50u, word(game, from + 0x50u));
                    }
                }
                from -= 0x60u;
            }
        }
        {
            copy_element_head(game, position, temporary);
            if (position + 0x20u != temporary + 0x20u) {
                func_089641C4(game, position + 0x20u, temporary + 0x20u);
                put(game, position + 0x30u, word(game, temporary + 0x30u));
            }
            if (position + 0x40u != temporary + 0x40u) {
                func_089641C4(game, position + 0x40u, temporary + 0x40u);
                put(game, position + 0x50u, word(game, temporary + 0x50u));
            }
        }
        put(game, temporary, 0x08CCFF88u);
        func_089D6684(game, temporary);
        return;
    }
    const u32 begin = word(game, self);
    const u32 end = word(game, self + 4u);
    const s32 size = static_cast<s32>(static_cast<u32>(static_cast<s32>((end - begin)) >> 5) * 0xAAAAAAABu);
    if (size == 0x02AAAAAA) (void)func_08B5ADDC(game, 0x08CA8F14u);
    const u32 grown = size == 0 ? 1u : static_cast<u32>(size) << 1;
    const u32 bytes = grown < static_cast<u32>(size) ? 0xFFFFFFC0u : (grown << 7) - (grown << 5);
    put(game, at(0x70u), bytes);
    const u32 block = func_08A5BC20(game, bytes, 4u);
    const u32 fresh = func_08BE7BDC(game, word(game, self), position, block);
    if (fresh != 0u) {
                         copy_element_head(game, fresh, value);
                         put(game, fresh, 0x08CCFF88u);
                         func_0896418C(game, fresh + 0x20u, value + 0x20u);
                         put(game, fresh + 0x30u, word(game, value + 0x30u));
                         func_0896418C(game, fresh + 0x40u, value + 0x40u);
                         put(game, fresh + 0x50u, word(game, value + 0x50u));
                     }
    // The new end is where the second copy stopped, not what the destructor loop leaves in v0.
    const u32 new_end = func_08BE7BDC(game, position, word(game, self + 4u), fresh + 0x60u);
    func_08BE59D4(game, word(game, self), word(game, self + 4u), at(0u));
    const u32 old = word(game, self);
    if (old != 0u) (void)func_08A5BC54(game, old);
    put(game, self + 4u, new_end);
    const u32 capacity_end = block + word(game, at(0x70u));
    put(game, self + 8u, capacity_end);
    put(game, self, block);
}

} // namespace gt::game
