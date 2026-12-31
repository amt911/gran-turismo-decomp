// Structured rewrites of functions from 08BBD79C on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/types/08BF.hpp"
#include "gt/functions/08B8.hpp"
#include "gt/functions/08BB.hpp"
#include "gt/functions/08BD.hpp"
#include "gt/functions/08BE.hpp"
#include "gt/functions/08BF.hpp"
#include "gt/game/typed.hpp"
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_08BBD79C {

using namespace gt::game::structured;

namespace {

// Calls the pointer-to-member callback of `object` (flags +0x34, this base +0x28, function or slot +0x30) while holding
// the shared block at +0x2C, then, if the byte at +0xE is clear, calls 0x08AC05F4 and clears +8.
static void run_callback_r515(Runtime &rt, AllegrexContext &ctx) {
    const u32 object = argument(ctx, 0);
    u32 dying = 0u;
    {
        GuestFrame frame(ctx, 0x10u);
        const u32 block = word(rt, object + 0x2Cu);
        retain_block(rt, ctx, block);
        const u32 flags = word(rt, object + 0x34u);
        const u32 base = word(rt, object + 0x28u);
        const u32 adjusted = base + static_cast<u32>(signed_of(flags) >> 1);
        u32 function = word(rt, object + 0x30u);
        if ((flags & 1u) != 0u) {
            function = word(rt, word(rt, adjusted) + function);
            give(ctx, adjusted);
        } else {
            give(ctx, 0u);
        }
        call(rt, ctx, function, {adjusted, flags, base});
        const u32 keep = u8_at(rt, object + 0xEu);
        give(ctx, keep);
        if (keep == 0u) {
            call(rt, ctx, 0x08AC05F4u, {object});
            put(rt, object + 8u, 0u);
        }
        if (block != 0u && count_down(rt, ctx, block + 4u)) {
            call_virtual(rt, ctx, block, 8u, {block});
            if (count_down(rt, ctx, block + 8u)) dying = block;
        }
    }
    if (dying != 0u) {
        const u32 table = word(rt, dying);
        give(ctx, table);  // v0 holds the table, not the target, at this jump
        tail_call(ctx, word(rt, table + 0xCu), {dying});
    }
}

} // namespace

} // namespace st_08BBD79C
} // namespace gt::game

namespace gt::game {

using namespace structured;
using namespace st_08BBD79C;

// Assigns a weak pointer {value, block} at `target`: the value is given, the block is the one `source` points to.
// v0 is 1 after any count change, or what the destroy function of the old block returns.
static void assign_weak_r515(Game &game, u32 source, u32 target, u32 value) {
    GT_FRAME(0x10u);
    if (target == 0u) return;
    put(game, target, value);
    const u32 block = word(game, source);
    if (block != 0u) count_up(game, block + 8u);
    const u32 old = word(game, target + 4u);
    if (old != 0u && count_down(game, old + 8u)) call_virtual(game, old, 0xCu, {old, 1u});
    put(game, target + 4u, block);
}

// Weak pointer assignment: a0 = where the source block is read, a1 = destination {value, block} (may be null), a2 = value.
GT_FUNCTION(0x08BBD79Cu, assign_weak_pointer, Void, (Game &game, u32 source, u32 target, u32 value)) {
    assign_weak_r515(game, source, target, value);
}

// Weak pointer assignment: a0 = where the source block is read, a1 = destination {value, block} (may be null), a2 = value.
GT_FUNCTION(0x08BD668Cu, assign_weak_pointer_2, Void, (Game &game, u32 source, u32 target, Ptr<Object_08BD668C_2> value)) {
    assign_weak_r515(game, source, target, value);
}

// Weak pointer assignment: a0 = where the source block is read, a1 = destination {value, block} (may be null), a2 = value.
GT_FUNCTION(0x08BE079Cu, assign_weak_pointer_3, Void, (Game &game, u32 source, u32 target, Ptr<Object_08BE079C_2> value)) {
    assign_weak_r515(game, source, target, value);
}

// Calls the member function at +0x14/+0x18 of a0 on *a1, then tail-calls the one at +0x24/+0x28 on its result with the float
// that 0x08B8C5D4 returns for a2.
GT_FUNCTION(0x08BF2650u, Class_08CCE408_call_member_chain_with_float, Word, (Game &game, Ptr<Object_08BF2650> object, Ptr<Object_08BF2650_1> holder, u32 argument2)) {
    Ptr<Object_08BF2650_target> target = 0u;
    u32 function = 0u;
    float value = 0.0f;
    {
        GT_FRAME(0x10u);
        const u32 flags = object->flags;
        const u32 base = holder->f0;
        const u32 entry = object->entry;
        const Ptr<Object_08BF2650_adjusted> adjusted = base + static_cast<u32>(signed_of(flags) >> 1);
        u32 getter = entry;
        if ((flags & 1u) != 0u) getter = word(game, adjusted->method_table + entry);
        const u32 result = call_pointer(game, getter, {adjusted, base, entry, flags}).v0;
        const u32 next_flags = object->next_flags;
        target = result + static_cast<u32>(signed_of(next_flags) >> 1);
        function = object->function;
        if ((next_flags & 1u) != 0u) {
            const Ptr<Object_08BF2650_slot_address> slot_address = target->slot_base + function;
            function = slot_address->function;
        }
        value = func_08B8C5D4(game, argument2);
    }
    return call_address(game, function, {target}, {value}).v0;  // the tail jump, with the float
}

} // namespace gt::game

