// Structured rewrites of functions from 08BCCDE4 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/globals/08CC4.hpp"
#include "gt/globals/08CC5.hpp"
#include "gt/globals/08CD7.hpp"
#include "gt/types/08B1.hpp"
#include "gt/types/08BC.hpp"
#include "gt/types/08BD.hpp"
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
        GT_FRAME(0x10u);
        put(game, self, methods_08CC4310);
        RecursiveLock_acquire(game, owner);
        if (word(game, owner + 0x2Cu) != 0u && u8_at(game, owner + 0x30u) == 0u) {
            put8(game, owner + 0x30u, 1u);
            wait_releasing_lock(game, owner);
            put8(game, owner + 0x30u, 0u);
        }
        RecursiveLock_release(game, owner);
        free_ring_nodes(game, self + 0x540u);
        release_block(game, word(game, self + 0x53Cu));
        const u32 pair = word(game, self + 0x52Cu);
        if (pair != 0u) {
            call_virtual(game, pair, 0u, {pair, word(game, self + 0x528u)});
            put(game, self + 0x52Cu, 0u);
            put(game, self + 0x528u, 0u);
        }
        put(game, self + 0x74u, methods_08CC5454);
        put(game, self + 0x70u, methods_08CC5438);
        put(game, self + 0x74u, methods_08CC4320);
        put(game, self + 0x70u, methods_08CD7118);
        put(game, self + 0x6Cu, methods_08CC4338);
        put(game, self + 0x3Cu, methods_08CC4358);
        release_block(game, word(game, self + 0x38u));
        release_block(game, word(game, self + 0x2Cu));
        release_block(game, word(game, self + 0x1Cu));
        release_block(game, word(game, self + 0x14u));
        release_block(game, word(game, self + 0xCu));
        owner = word(game, self + 4u);  // reloaded: the releases above may have changed it
        RecursiveLock_acquire(game, owner);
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
                if (u8_at(game, owner + 0x30u) != 0u) pulse_first_waiter(game, owner);
            }
            RecursiveLock_release(game, owner);
            if (released != 0u) call_virtual(game, released, 8u, {released});
            if (block == 0u) return;  // the original returns here with the last call's v0
        } else {
            RecursiveLock_release(game, owner);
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
        operator_delete(game, owner);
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
        GT_FRAME(0x20u);
        set_current_track(game, word(game, word(game, self + 4u)), 0u);
        table = word(game, self + 4u);
        const u32 value = static_cast<u32>(s8_at(game, self + value_offset));
        inner = word(game, table);
        answer = func_08BD2DC4(game, first, value);
    }
    run_one_or_all_track_entries(game, inner, second, table, answer);
}

// The same destructor as 0x08BCCDE4, a second copy of the same code: self is the composite object (see destroy_composite_436).
GT_FUNCTION(0x08BCD6A8u, Class_08CC4300_destroy, Void, (Game &game, Ptr<Object_08BCD6A8> self)) {
    destroy_composite_436(game, self);
}

// Builds a temporary in the frame with 0x08BBD250, then returns 0x08BCE37C(word at a0, temporary) and destroys the temporary with 0x08B18A98.
GT_FUNCTION(0x08BCF5D8u, deserialize_from_source_2, Void, (Game &game, Ptr<Object_08BCF5D8> self, Ptr<Object_089000BC> source)) {
    GT_FRAME(0x20u);
    GT_LOCAL(Object_08B18A58, slot, 0u);
    construct_from_source_3(game, pointer_cast<Object_08B9BD70>(&slot), source);
    deserialize_value_stream(game, self->record, &slot);
    release_active_handle(game, &slot);
}

// a0 = self. Retains the holder at +0x2C, calls the method at +0x30 (through the table when bit 0 of the flags at +0x34 is set) on
// this = base + (flags >> 1), with base = the word at +0x28, then releases the holder and returns the word at +0x1C.
GT_FUNCTION(0x08BD0364u, invoke_stored_method_2, Word, (Game &game, Ptr<Object_08BD0364> self)) {
    GT_FRAME(0x10u);
    const u32 holder = self->holder;
    retain_block(game, holder);
    const u32 flags = self->flags;
    self->fE = 0u;
    self->f1C = 0u;
    const u32 base = self->base;
    const u32 entry = self->entry;
    const Ptr<Object_08BD0364_this_ptr> this_ptr = base + static_cast<u32>(signed_of(flags) >> 1);
    const u32 target = (flags & 1u) != 0u ? word(game, this_ptr->base + entry) : entry;
    call_address(game, target, {this_ptr, flags, base});
    const u32 result = self->f1C;
    release_block(game, holder);
    return result;
}

// 0x08AF8904(word at *(self+4)) runs, then 0x08BD2DC4(first, the signed byte at self+0x24), and the
// result goes with the table in *(self+4) into the tail call 0x08AFA170(*table, second, table, answer).
GT_FUNCTION(0x08BD3008u, forward_pair_to_table, Void, (Game &game, Ptr<Object_08BD2DF4> self, u32 first, u32 second)) {
    forward_pair_436(game, self, first, second, 0x24u);
}

// The same as 0x08BD3008 with the signed byte at self+0x14 instead of self+0x24.
GT_FUNCTION(0x08BD311Cu, forward_pair_to_table_2, Void, (Game &game, Ptr<Object_08BD2DF4> self, u32 first, u32 second)) {
    forward_pair_436(game, self, first, second, 0x14u);
}

} // namespace gt::game

