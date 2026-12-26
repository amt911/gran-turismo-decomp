// Functions that share the helpers of this file.
#include "gt/functions/0886.hpp"
#include "gt/functions/0887.hpp"
#include "gt/functions/0888.hpp"
#include "gt/functions/088F.hpp"
#include "gt/functions/0896.hpp"
#include "gt/functions/08B6.hpp"
#include "gt/functions/08B8.hpp"
#include "gt/game/typed.hpp"

namespace gt::game {

using namespace structured;

namespace {

bool own_count_down(Game &game, u32 address) {
    const u32 old = word(game, address);
    put(game, address, old - 1u);
    return old == 1u;
}

void release_shared(Game &game, u32 object) {
    if (object == 0u) return;
    if (!own_count_down(game, object + 4u)) return;
    call_virtual(game, object, 8u, {object});
    if (own_count_down(game, object + 8u)) (void)call_virtual(game, object, 0xCu, {object});
}

void assign_block(Game &game, u32 slot, u32 block) {
    const u32 previous = word(game, slot + 4u);
    if (block == previous) return;
    if (block != 0u) {
                         u32 address = block + 4u;
                         put(game, address, word(game, address) + 1u);
                     }
    release_shared(game, previous);
    put(game, slot + 4u, block);
}

} // namespace

// 0x08880D70 (self = a0, arg = a1): the refcounted reset of the holder at self. self[0] is its state: 2 runs the whole
// pass (state becomes 1), 1 runs the shorter one, anything else answers 0. The short one releases and rebuilds the
// object at self[0x30] through func_088FC080 / func_088FC1B4, drops the slot at self[0x38]'s bit 0 and answers 1.
// The long one builds two {pointer, control block} pairs in the frame with func_08963418 (from {0x00800000, 0x000F0000}),
// assigns them into self+0xC..+0x18 with the shared-pointer semantics (use count up, old block released), releases the
// two temporaries, allocates a 0x18-byte object (vtable 0x08CC4200, its two members 0x08CC4250 / 0x08CC4264) and a
// 0x10-byte control block (vtable 0x08CC13A8, counts 1/1, the object at +0xC) linked by func_08B8E380, moves the pair into
// self+0x30/+0x34 (releasing the previous block) and calls func_088FD508(self[0x30], self+0xC, self+0x20); a non-zero
// answer leaves v0 = 0 and clears self[0], otherwise func_0886BAF8(arg) runs. v0 = 0 on every path but the short one's 1.
GT_FUNCTION(0x08880D70u, func_08880D70, Word, (Game &game, u32 self, u32 arg, float)) {
    Frame frame(game, 0x40u);
    const s32 state = static_cast<s32>(word(game, self));
    if (state <= 0) {
        return 0u;
    }
    if (state < 2) {
        const u32 owner = word(game, self + 0x30u);
        if (owner == 0u) {
            return 0u;
        }
        if (func_088FC080(game, owner) == 0u) {
            return 0u;
        }
        const u32 found = func_0886AFA8(game, arg);
        const u32 level = func_088FC1B4(game, word(game, self + 0x30u));
        func_0887CC34(game, found, level);
        const u32 flags = word(game, self + 0x38u) | 1u;
        put(game, self, 0u);
        put(game, self + 0x38u, flags);
        func_0886BAF8(game, arg);
        return 1u;
    }
    // 0x08880DB4: `sw v1, 0(a0)` sits in the delay slot of the `bne`, so self[0] = state - 1 is stored on both paths.
    put(game, self, static_cast<u32>(state - 1));
    if (state != 2) {
        return 0u;
    }
    put(game, frame.at(8u), 0x00800000u);
    put(game, frame.at(0xCu), 0x000F0000u);
    func_08963418(game, frame.at(0x10u), frame.at(8u));
    const u32 pair_value = self + 0xCu;
    const u32 first_block = word(game, frame.at(0x14u));
    put(game, pair_value, word(game, frame.at(0x10u)));
    assign_block(game, pair_value, first_block);
    const u32 second_block = word(game, frame.at(0x1Cu));
    put(game, pair_value + 8u, word(game, frame.at(0x18u)));
    assign_block(game, pair_value + 8u, second_block);
    // The two temporaries' own references go away.
    release_shared(game, word(game, frame.at(0x1Cu)));
    release_shared(game, word(game, frame.at(0x14u)));
    const u32 object = static_cast<u32>(func_08B62344(game, 0x18u));
    put(game, object, 0x08CC4200u);
    put(game, object + 0xCu, 0x08CC4264u);
    put(game, object + 8u, 0x08CC4250u);
    put(game, object + 4u, 0u);
    put(game, object + 0x10u, 0u);
    put(game, object + 0x14u, 0u);
    put(game, frame.at(0u), object);
    const u32 control = static_cast<u32>(func_08B62344(game, 0x10u));
    put(game, control, 0x08CC13A8u);
    put(game, control + 4u, 1u);
    put(game, control + 0xCu, object);
    put(game, control + 8u, 1u);
    put(game, frame.at(4u), control);
    func_08B8E380(game, frame.at(4u), object, object, 1u);
    // Through the frame slots the callee of 0x08B8E380 filled in (0x08881064..0x08881088).
    const u32 previous_object = word(game, self + 0x30u);
    const u32 previous_other = word(game, self + 0x34u);
    const u32 built_object = word(game, frame.at(0u));
    const u32 built_control = word(game, frame.at(4u));
    put(game, frame.at(0u), previous_object);
    put(game, self + 0x34u, built_control);
    put(game, self + 0x30u, built_object);
    put(game, frame.at(4u), previous_other);
    release_shared(game, previous_other);
    if (func_088FD508(game, word(game, self + 0x30u), pair_value, self + 0x20u) != 0u) {
        return 0u;
    }
    put(game, self, 0u);
    func_0886BAF8(game, arg);
    return 0u;
}

} // namespace gt::game
