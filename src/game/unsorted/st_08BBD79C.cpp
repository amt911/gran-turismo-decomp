// Structured rewrites of functions from 08BBD79C on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_08BBD79C {

using namespace gt::game::structured;

namespace {

// Assigns a weak pointer {value, block} at `target`: the value is given, the block is the one `source` points to.
// v0 is 1 after any count change, or what the destroy function of the old block returns.
static void assign_weak_r515(Runtime &rt, AllegrexContext &ctx) {
    const u32 source = argument(ctx, 0);
    const u32 target = argument(ctx, 1);
    const u32 value = argument(ctx, 2);
    GuestFrame frame(ctx, 0x10u);
    if (target == 0u) return;
    put(rt, target, value);
    const u32 block = word(rt, source);
    if (block != 0u) count_up(rt, ctx, block + 8u);
    const u32 old = word(rt, target + 4u);
    if (old != 0u && count_down(rt, ctx, old + 8u)) call_virtual(rt, ctx, old, 0xCu, {old, 1u});
    put(rt, target + 4u, block);
}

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

// Weak pointer assignment: a0 = where the source block is read, a1 = destination {value, block} (may be null), a2 = value.
void func_08BBD79C(Runtime &rt, AllegrexContext &ctx) {
    assign_weak_r515(rt, ctx);
}

// Weak pointer assignment: a0 = where the source block is read, a1 = destination {value, block} (may be null), a2 = value.
void func_08BD668C(Runtime &rt, AllegrexContext &ctx) {
    assign_weak_r515(rt, ctx);
}

// Weak pointer assignment: a0 = where the source block is read, a1 = destination {value, block} (may be null), a2 = value.
void func_08BE079C(Runtime &rt, AllegrexContext &ctx) {
    assign_weak_r515(rt, ctx);
}

// a0 = object: runs its member-function callback under a hold of its shared block (+0x2C), then finishes it unless +0xE is set.
void func_08BBFF84(Runtime &rt, AllegrexContext &ctx) {
    run_callback_r515(rt, ctx);
}

// a0 = object: runs its member-function callback under a hold of its shared block (+0x2C), then finishes it unless +0xE is set.
void func_08BE0EB8(Runtime &rt, AllegrexContext &ctx) {
    run_callback_r515(rt, ctx);
}

// Calls the member function at +0x14/+0x18 of a0 on *a1, then tail-calls the one at +0x24/+0x28 on its result with the float
// that 0x08B8C5D4 returns for a2.
void func_08BF2650(Runtime &rt, AllegrexContext &ctx) {
    const u32 object = argument(ctx, 0);
    const u32 holder = argument(ctx, 1);
    const u32 argument2 = argument(ctx, 2);
    u32 target = 0u;
    u32 function = 0u;
    float value = 0.0f;
    {
        GuestFrame frame(ctx, 0x10u);
        const u32 flags = word(rt, object + 0x18u);
        const u32 base = word(rt, holder);
        const u32 entry = word(rt, object + 0x14u);
        const u32 adjusted = base + static_cast<u32>(signed_of(flags) >> 1);
        u32 getter = entry;
        if ((flags & 1u) != 0u) getter = word(rt, word(rt, adjusted) + entry);
        const u32 result = call_pointer(rt, ctx, getter, {adjusted, base, entry, flags});
        const u32 next_flags = word(rt, object + 0x28u);
        target = result + static_cast<u32>(signed_of(next_flags) >> 1);
        function = word(rt, object + 0x24u);
        if ((next_flags & 1u) != 0u) {
            const u32 slot_address = word(rt, target) + function;
            function = word(rt, slot_address);
            give(ctx, slot_address);
        } else {
            give(ctx, 0u);
        }
        value = call_float(rt, ctx, 0x08B8C5D4u, {argument2});
    }
    call(rt, ctx, function, {target}, {value});  // the tail jump, with the float
}

} // namespace st_08BBD79C
} // namespace gt::game

GT_DECOMP(0x08BBD79Cu, gt::game::st_08BBD79C::func_08BBD79C, gt::ReturnKind::Word);
GT_DECOMP(0x08BD668Cu, gt::game::st_08BBD79C::func_08BD668C, gt::ReturnKind::Word);
GT_DECOMP(0x08BE079Cu, gt::game::st_08BBD79C::func_08BE079C, gt::ReturnKind::Word);
GT_DECOMP(0x08BBFF84u, gt::game::st_08BBD79C::func_08BBFF84, gt::ReturnKind::Word);
GT_DECOMP(0x08BE0EB8u, gt::game::st_08BBD79C::func_08BE0EB8, gt::ReturnKind::Word);
GT_DECOMP(0x08BF2650u, gt::game::st_08BBD79C::func_08BF2650, gt::ReturnKind::Word);
