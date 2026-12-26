// Structured rewrites of functions from 08BCCDE4 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/functions/08AF.hpp"
#include "gt/functions/08B1.hpp"
#include "gt/functions/08B2.hpp"
#include "gt/functions/08B3.hpp"
#include "gt/functions/08B6.hpp"
#include "gt/functions/08BB.hpp"
#include "gt/functions/08BC.hpp"
#include "gt/functions/08BD.hpp"
#include "gt/game/typed.hpp"
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_08BCCDE4 {

using namespace gt::game::structured;

namespace {

} // namespace

// Forwards to 0x08BBD0E4 with the eight argument registers a0-t3, after storing a2-t3 in the frame's outgoing slots (a2 is then 0).
void func_08BD2B14(Runtime &rt, AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x30u);
    for (unsigned n = 2u; n < 8u; ++n) put(rt, frame.at(0x18u + 4u * (n - 2u)), argument(ctx, n));
    call(rt, ctx, 0x08BBD0E4u,
         {argument(ctx, 0), argument(ctx, 1), 0u, argument(ctx, 3), argument(ctx, 4), argument(ctx, 5), argument(ctx, 6), argument(ctx, 7)});
}

} // namespace st_08BCCDE4
} // namespace gt::game

namespace gt::game {

using namespace structured;
using namespace st_08BCCDE4;

// The destructor of the composite object at `self`, shared by 0x08BCCDE4 and 0x08BCD6A8 (the two copies are the same code).
// It sets the object's vtable, releases its members and the owner at +4, and ends in a tail call as the original does.
static void destroy_composite_436(Game &game, u32 self) {
    u32 owner = word(game, self + 4u);
    u32 released = 0u;  // the owner's held value, taken when the owner's count reaches zero
    u32 block = 0u;     // the block tail-called with (block, released)
    bool to_owner_destructor = false;
    {
        Frame frame(game, 0x10u);
        put(game, self, 0x08CC4310u);
        func_08B34888(game, owner);
        if (word(game, owner + 0x2Cu) != 0u && u8_at(game, owner + 0x30u) == 0u) {
            put8(game, owner + 0x30u, 1u);
            func_08B34B2C(game, owner);
            put8(game, owner + 0x30u, 0u);
        }
        func_08B34B24(game, owner);
        func_08BBC0A0(game, self + 0x540u);
        release_block(game, word(game, self + 0x53Cu));
        const u32 pair = word(game, self + 0x52Cu);
        if (pair != 0u) {
            call_virtual(game, pair, 0u, {pair, word(game, self + 0x528u)});
            put(game, self + 0x52Cu, 0u);
            put(game, self + 0x528u, 0u);
        }
        put(game, self + 0x74u, 0x08CC5454u);
        put(game, self + 0x70u, 0x08CC5438u);
        put(game, self + 0x74u, 0x08CC4320u);
        put(game, self + 0x70u, 0x08CD7118u);
        put(game, self + 0x6Cu, 0x08CC4338u);
        put(game, self + 0x3Cu, 0x08CC4358u);
        release_block(game, word(game, self + 0x38u));
        release_block(game, word(game, self + 0x2Cu));
        release_block(game, word(game, self + 0x1Cu));
        release_block(game, word(game, self + 0x14u));
        release_block(game, word(game, self + 0xCu));
        owner = word(game, self + 4u);  // reloaded: the releases above may have changed it
        func_08B34888(game, owner);
        if (word(game, owner + 0x2Cu) != 0u) {
            put(game, owner + 0x2Cu, word(game, owner + 0x2Cu) - 1u);
            if (word(game, owner + 0x2Cu) == 0u) {
                const u32 held = word(game, owner + 0x34u);
                if (held != 0u) {
                    block = word(game, owner + 0x38u);
                    released = held;
                    put(game, owner + 0x34u, 0u);
                    put(game, owner + 0x38u, 0u);
                }
                if (u8_at(game, owner + 0x30u) != 0u) func_08B34C1C(game, owner);
            }
            func_08B34B24(game, owner);
            if (released != 0u) call_virtual(game, released, 8u, {released});
            if (block == 0u) return;  // the original returns here with the last call's v0
        } else {
            func_08B34B24(game, owner);
            const u32 held = word(game, owner + 0x38u);
            if (held != 0u) {
                call_virtual(game, held, 0u, {held, word(game, owner + 0x34u)});
                put(game, owner + 0x38u, 0u);
                put(game, owner + 0x34u, 0u);
            }
            func_08B28BE0(game);
            to_owner_destructor = true;
        }
    }
    // The frame is closed here, so the tail jumps leave the stack as the original does.
    if (to_owner_destructor) {
        func_08B64654(game, owner);
        return;
    }
    const u32 table = word(game, block);
      // v0 holds the table at the jump
    call_address(game, word(game, table), {block, released});
}

// Shared by 0x08BD3008 and 0x08BD311C, which differ only in where the signed byte is read.
static void forward_pair_436(Game &game, u32 self, u32 first, u32 second, u32 value_offset) {
    u32 table = 0u;
    u32 inner = 0u;
    u32 answer = 0u;
    {
        Frame frame(game, 0x20u);
        func_08AF8904(game, word(game, word(game, self + 4u)), 0u);
        table = word(game, self + 4u);
        const u32 value = static_cast<u32>(s8_at(game, self + value_offset));
        inner = word(game, table);
        answer = func_08BD2DC4(game, first, value);
    }
    func_08AFA170(game, inner, second, table, answer);
}

// The same destructor as 0x08BCCDE4, a second copy of the same code: a0 is the composite object (see destroy_composite_436).
GT_FUNCTION(0x08BCD6A8u, func_08BCD6A8, Void, (Game &game, u32 a0)) {
    destroy_composite_436(game, a0);
}

// Builds a temporary in the frame with 0x08BBD250, then returns 0x08BCE37C(word at a0, temporary) and destroys the temporary with 0x08B18A98.
GT_FUNCTION(0x08BCF5D8u, func_08BCF5D8, Void, (Game &game, u32 self, u32 a1)) {
    Frame frame(game, 0x20u);
    const u32 slot = frame.at(0u);
    func_08BBD250(game, slot, a1);
    func_08BCE37C(game, word(game, self), slot);
    func_08B18A98(game, slot);
}

// a0 = self. Retains the holder at +0x2C, calls the method at +0x30 (through the table when bit 0 of the flags at +0x34 is set) on
// this = base + (flags >> 1), with base = the word at +0x28, then releases the holder and returns the word at +0x1C.
GT_FUNCTION(0x08BD0364u, func_08BD0364, Word, (Game &game, u32 self)) {
    Frame frame(game, 0x10u);
    const u32 holder = word(game, self + 0x2Cu);
    retain_block(game, holder);
    const u32 flags = word(game, self + 0x34u);
    put8(game, self + 0xEu, 0u);
    put(game, self + 0x1Cu, 0u);
    const u32 base = word(game, self + 0x28u);
    const u32 entry = word(game, self + 0x30u);
    const u32 this_ptr = base + static_cast<u32>(signed_of(flags) >> 1);
    const u32 target = (flags & 1u) != 0u ? word(game, word(game, this_ptr) + entry) : entry;
    call_address(game, target, {this_ptr, flags, base});
    const u32 result = word(game, self + 0x1Cu);
    release_block(game, holder);
    return result;
}

// a0 = self, a1 / a2 = two values. 0x08AF8904(word at *(self+4)) runs, then 0x08BD2DC4(a1, the signed byte at self+0x24), and the
// result goes with the table in *(self+4) into the tail call 0x08AFA170(*table, a2, table, answer).
GT_FUNCTION(0x08BD3008u, func_08BD3008, Void, (Game &game, u32 a0, u32 a1, u32 a2)) {
    forward_pair_436(game, a0, a1, a2, 0x24u);
}

// The same as 0x08BD3008 with the signed byte at self+0x14 instead of self+0x24.
GT_FUNCTION(0x08BD311Cu, func_08BD311C, Void, (Game &game, u32 a0, u32 a1, u32 a2)) {
    forward_pair_436(game, a0, a1, a2, 0x14u);
}

} // namespace gt::game

GT_DECOMP(0x08BD2B14u, gt::game::st_08BCCDE4::func_08BD2B14, gt::ReturnKind::Word);
