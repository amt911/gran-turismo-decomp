// Functions that share the helpers of this file.
#include "gt/functions/0896.hpp"
#include "gt/functions/08AC.hpp"
#include "gt/functions/08B2.hpp"
#include "gt/functions/08B3.hpp"
#include "gt/functions/08B6.hpp"
#include "gt/functions/08B8.hpp"
#include "gt/functions/08BE.hpp"
#include "gt/game/typed.hpp"


namespace gt::game {

using namespace structured;

namespace {

// release_block that also gives what the original leaves in v0: `left` for a null block, 1 after a decrement, or the last method's result.
u32 release_leaving(Game &game, u32 block, u32 left) {
    if (block == 0u) return left;
    if (!count_down(game, block + 4u)) return 1u;
    call_virtual(game, block, 8u, {block});
    if (!count_down(game, block + 8u)) return 1u;
    return call_virtual(game, block, 0xCu, {block}).v0;
}

} // namespace

// State machine step of the object `self`: makes a shared copy at sp+8 (0x08BE13DC), calls virtual +0xC(self, 0), then by
// the state at +4: 0x4A builds a counted block (0x089624EC, 0x08B62344) and swaps the pair at +0x64, 0x5C calls the
// pointer at +0x54, 0 runs 0x08AC04B4 and the vtable +0xC; the copy is released last. v0 depends on the path taken.
GT_FUNCTION(0x08BE27C4u, func_08BE27C4, Word, (Game &game, u32 self)) {
    Frame frame(game, 0x40u);
    const u32 shared = frame.at(8u);
    func_08BE13DC(game, shared, self);
    call_virtual(game, self, 0xCu, {self, 0u});
    const u32 state = word(game, self + 4u);
    u32 left = 0x5Cu;
    if (state == 0x4Au) {
        const u32 owner = word(game, self + 8u);
        if (word(game, owner + 0xA8u) != 0u) {
            left = owner + 0xA8u;
        } else {
            put(game, self + 0x60u, word(game, owner + 0xB8u));
            const u32 found = func_089624EC(game, self + 0x40u);
            const u32 object = word(game, found);
            u32 value = word(game, self + 0x60u);
            const u32 extra = word(game, self + 0x5Cu);
            if (object == 0u) {
                put(game, frame.at(0u), 0u);
                put(game, frame.at(4u), 0u);
            } else {
                const u32 lock = object + 0x6Cu;
                func_08B34888(game, lock);
                value = func_08B2CB18(game, object + 8u, value, extra);
                func_08B34B24(game, lock);
                const u32 counter = word(game, found + 4u);
                const u32 object_now = word(game, found);
                if (counter != 0u) count_up(game, counter + 4u);
                put(game, frame.at(0u), value);
                if (counter != 0u) {
                    count_up(game, counter + 4u);
                    count_up(game, counter + 4u);
                }
                const u32 block = static_cast<u32>(func_08B62344(game, 0x18u));
                put(game, block + 4u, 1u);
                put(game, block, 0x08CC2F90u);
                put(game, block + 8u, 1u);
                put(game, block + 0xCu, value);
                put(game, block + 0x10u, object_now);
                put(game, block + 0x14u, counter);
                if (counter != 0u) count_up(game, counter + 4u);
                put(game, frame.at(4u), block);
                release_block(game, counter);
                if (word(game, frame.at(4u)) == 0u) {
                    const u32 sync = object_now + 0x6Cu;
                    const u32 inner = object_now + 8u;
                    func_08B34888(game, sync);
                    func_08B2CE7C(game, inner, value);
                    const u32 measured = func_08B2D1A8(game, inner);
                    if (measured == word(game, object_now + 0x68u)) func_08B34CA0(game, sync);
                    func_08B34B24(game, sync);
                }
                release_block(game, counter);
                func_08B8E380(game, frame.at(4u), value, value);
                release_block(game, counter);
            }
            const u32 current = word(game, self + 0x68u);
            u32 block_now = word(game, frame.at(4u));
            put(game, self + 0x64u, word(game, frame.at(0u)));
            if (block_now != current) {
                if (block_now != 0u) count_up(game, block_now + 4u);
                release_block(game, word(game, self + 0x68u));
                put(game, self + 0x68u, block_now);
                block_now = word(game, frame.at(4u));
            }
            release_block(game, block_now);
            put(game, self + 4u, 0x5Cu);
            left = func_08AC0448(game, self, word(game, self + 0x64u), word(game, self + 0x60u), shared);
        }
    } else if (state == 0x5Cu) {
        const u32 owner = word(game, self + 8u);
        left = owner;
        if (word(game, owner + 0xA8u) == 0u) {
            const u32 value = word(game, self + 0x58u);
            left = call_pointer(game, word(game, self + 0x54u), {self + 0x64u, value}).v0;
        }
    } else if (state == 0u) {
        func_08AC04B4(game, self, 0u, word(game, self + 0x50u), 1u, 0u);
        const u32 table = word(game, self);
        put(game, self + 4u, 0x4Au);
        call_pointer(game, word(game, table + 0xCu), {self, shared});
        const u32 owner = word(game, self + 8u);
        left = call_virtual(game, owner, 8u, {owner}).v0;
    }
    return release_leaving(game, word(game, frame.at(0xCu)), left);
}

} // namespace gt::game
