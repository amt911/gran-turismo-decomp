// Functions that share the helpers of this file.
#include "gt/types/08AC.hpp"
#include "gt/types/08B1.hpp"
#include "gt/types/08BA.hpp"
#include "gt/types/08BB.hpp"
#include "gt/types/08BE.hpp"
#include "gt/types/shared.hpp"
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
GT_FUNCTION(0x08BE27C4u, func_08BE27C4, Word, (Game &game, Ptr<Object_08AC032C> self)) {
    Frame frame(game, 0x40u);
    const u32 shared = frame.at(8u);
    func_08BE13DC(game, shared, self);
    call_virtual(game, self, 0xCu, {self, 0u});
    const u32 state = self->f4;
    Ptr<Object_08B159BC> left = 0x5Cu;
    if (state == 0x4Au) {
        const Ptr<Object_08B159BC> owner = pointer_cast<Object_08B159BC>(self->f8);
        if (owner->fA8 != 0u) {
            left = owner + 0xA8u;
        } else {
            self->f54.fC = owner->fB8;
            const Ptr<Object_08BE27C4_found> found = func_089624EC(game, self + 0x40u);
            const Ptr<Object_08BBD3B4> object = found->f0;
            u32 value = self->f54.fC;
            const u32 extra = self->f54.f8;
            if (object == 0u) {
                put(game, frame.at(0u), 0u);
                put(game, frame.at(4u), 0u);
            } else {
                const Ptr<Object_08ACD404_1> lock = address_of(object->f6C);
                func_08B34888(game, lock);
                value = func_08B2CB18(game, address_of(object->f8), value, extra);
                func_08B34B24(game, lock);
                const Ptr<Object_088AFBA4_owner_v2> counter = found->f4;
                const Ptr<Object_08BBD3B4> object_now = found->f0;
                if (counter != 0u) count_up(game, counter + 4u);
                put(game, frame.at(0u), value);
                if (counter != 0u) {
                    count_up(game, counter + 4u);
                    count_up(game, counter + 4u);
                }
                const Ptr<Object_08BAEEBC> block = static_cast<u32>(func_08B62344(game, 0x18u));
                block->f4 = 1u;
                block->f0 = 0x08CC2F90u;
                block->f8 = 1u;
                block->fC = value;
                block->f10 = object_now;
                block->f14 = counter;
                if (counter != 0u) count_up(game, counter + 4u);
                put(game, frame.at(4u), block);
                release_block(game, counter);
                if (word(game, frame.at(4u)) == 0u) {
                    const Ptr<Object_08ACD404_1> sync = address_of(object_now->f6C);
                    const Ptr<Object_08B2C2E0> inner = address_of(object_now->f8);
                    func_08B34888(game, sync);
                    func_08B2CE7C(game, inner, value);
                    const u32 measured = func_08B2D1A8(game, inner);
                    if (measured == object_now->f68) func_08B34CA0(game, sync);
                    func_08B34B24(game, sync);
                }
                release_block(game, counter);
                func_08B8E380(game, frame.at(4u), value, value);
                release_block(game, counter);
            }
            const u32 current = self->f54.f14;
            u32 block_now = word(game, frame.at(4u));
            self->f54.f10 = word(game, frame.at(0u));
            if (block_now != current) {
                if (block_now != 0u) count_up(game, block_now + 4u);
                release_block(game, self->f54.f14);
                self->f54.f14 = block_now;
                block_now = word(game, frame.at(4u));
            }
            release_block(game, block_now);
            self->f4 = 0x5Cu;
            left = func_08AC0448(game, self, self->f54.f10, self->f54.fC, shared);
        }
    } else if (state == 0x5Cu) {
        const Ptr<Object_08B159BC> owner = pointer_cast<Object_08B159BC>(self->f8);
        left = owner;
        if (owner->fA8 == 0u) {
            const u32 value = self->f54.f4;
            left = call_pointer(game, self->f54.f0, {self + 0x64u, value}).v0;
        }
    } else if (state == 0u) {
        func_08AC04B4(game, self, 0u, self->f50, 1u, 0u);
        const Ptr<Object_08AC0448_vtable> table = self->f0;
        self->f4 = 0x4Au;
        call_pointer(game, table->fC, {self, shared});
        const Ptr<Object_08B159BC> owner = pointer_cast<Object_08B159BC>(self->f8);
        left = call_virtual(game, owner, 8u, {owner}).v0;
    }
    return release_leaving(game, word(game, frame.at(0xCu)), left);
}

} // namespace gt::game
