// Structured rewrites of functions from 08875DB0 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_08875DB0 {

using namespace gt::game::structured;

// Advances the stream of `self` (a0) with the owner held by `holder` (a1): notifies 0x0886B30C, then while
// 0x0886BAEC says 0 either walks the owner's cursor (0x08875AD8 then +0x28 until the end or a zero byte) or releases
// the owner's slot item (counts +4/+8, virtual slots 8 and 0xC) and drops self's counter at +0x82C; v0 = counter - 1.
void func_08875DB0(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    const u32 holder = argument(ctx, 1);
    GuestFrame frame(ctx, 0x10u);
    const Saved saved(rt, ctx, frame, {{18u, 0x8u}, {17u, 0x4u}, {16u, 0x0u}, {31u, 0xCu}});
    call(rt, ctx, 0x0886B30Cu, {word(rt, self), word(rt, word(rt, holder) + 0x30u)});
    for (;;) {
        if (call(rt, ctx, 0x0886BAECu, {word(rt, self)}) != 0u) return;
        const u32 owner = word(rt, holder);
        if (word(rt, owner + 0x28u) != word(rt, owner + 0x2Cu)) {
            call(rt, ctx, 0x08875AD8u, {self, word(rt, owner + 0x28u)});
            const u32 stream = word(rt, holder);
            put(rt, stream + 0x28u, word(rt, stream + 0x28u) + 1u);
            if (s8_at(rt, word(rt, stream + 0x28u)) != 0) {
                while (word(rt, stream + 0x28u) != word(rt, stream + 0x2Cu)) {
                    put(rt, stream + 0x28u, word(rt, stream + 0x28u) + 1u);
                    if (s8_at(rt, word(rt, stream + 0x28u)) == 0) break;
                }
            }
            continue;
        }
        const u32 slot = owner + u8_at(rt, owner + 0x25u) * 8u + 0x10u;
        const u32 item = word(rt, slot + 8u);
        put(rt, slot + 4u, 0u);
        put(rt, slot + 8u, 0u);
        if (item != 0u && count_down(rt, ctx, item + 4u)) {
            call_virtual(rt, ctx, item, 8u, {item});
            if (count_down(rt, ctx, item + 8u)) call_virtual(rt, ctx, item, 0xCu, {item});
        }
        call(rt, ctx, 0x0886BB1Cu, {word(rt, self)});
        const s32 pending = signed_of(word(rt, self + 0x82Cu));
        give(ctx, static_cast<u32>(pending - 1));
        if (pending > 0) put(rt, self + 0x82Cu, static_cast<u32>(pending - 1));
        return;
    }
}

// Object method (a0 = holder): calls the virtual +0x14 and +0x18 (with f12 = 0x3C888889) of holder->field_0, then for
// each index below holder->+0xC whose bit in the mask at +0x28 is set calls holder->field_0's virtual +0x50 and the
// picked object's virtual +0xD8. Leaves v0 = 0.
void func_0887AB44(Runtime &rt, AllegrexContext &ctx) {
    const u32 holder = argument(ctx, 0);
    GuestFrame frame(ctx, 0x10u);
    const u32 object = word(rt, holder);
    if (object == 0u) return;
    call_virtual(rt, ctx, object, 0x14u, {object, argument(ctx, 1), 0u, 0u});
    const u32 again = word(rt, holder);
    call_virtual(rt, ctx, again, 0x18u, {again, 0u, 0u, 0u}, {float_of(0x3C888889u)});
    if (signed_of(word(rt, holder + 0xCu)) <= 0) return;
    for (s32 index = 0; index < signed_of(word(rt, holder + 0xCu)); ++index) {
        bool set = false;
        if (index >= 0 && index < 0x18) {
            const u32 slot = holder + 0x28u + (static_cast<u32>(index) >> 5u) * 4u;
            set = ((word(rt, slot) >> (static_cast<u32>(index) & 31u)) & 1u) != 0u;
        }
        if (set) {
            const u32 owner = word(rt, holder);
            const u32 pick = call_virtual(rt, ctx, owner, 0x50u, {owner, static_cast<u32>(index)});
            if (pick != 0u) call_virtual(rt, ctx, pick, 0xD8u, {pick});
        }
    }
    give(ctx, 0u);
}

// Object method (a0 = self): unless bit 30 of +0x24 is set, copies +0x18/+0x1C/+0x20 to +0xC/+0x10/+0x14 and, for a
// positive count at +0xC, fills each 0x38-byte record at +0x2C with 0x0887B980 and sets the bit. With a positive
// count and no object at +0, builds one (0x08B62344(0x64), 0x088A31B4) and calls its virtual +8 and +0x68. Without
// an object at +4, builds one (0x08B62344(0x44), 0x088982C4, 0x08898664) and tail-calls its virtual +0x14.
void func_0887BB3C(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    GuestFrame frame(ctx, 0x10u);
    u32 count;
    if (((word(rt, self + 0x24u) >> 30) & 1u) == 0u) {
        const u32 low = word(rt, self + 0x1Cu);
        const u32 high = word(rt, self + 0x20u);
        count = word(rt, self + 0x18u);
        put(rt, self + 0x10u, low);
        put(rt, self + 0x14u, high);
        put(rt, self + 0xCu, count);
        if (signed_of(count) > 0) {
            u32 slot = self + 0x2Cu;
            for (s32 index = 0; index < signed_of(count); ++index) {
                call(rt, ctx, 0x0887B980u, {slot, word(rt, self + 0x10u), word(rt, self + 0x14u)});
                slot += 0x38u;
            }
            put(rt, self + 0x24u, word(rt, self + 0x24u) | 0x40000000u);
            count = word(rt, self + 0xCu);
        }
    } else {
        count = word(rt, self + 0xCu);
    }
    if (signed_of(count) > 0 && word(rt, self) == 0u) {
        const u32 made = call(rt, ctx, 0x08B62344u, {0x64u});
        call(rt, ctx, 0x088A31B4u, {made, word(rt, self + 0xCu)});
        put(rt, self, made);
        call_virtual(rt, ctx, made, 8u, {made});
        const u32 owner = word(rt, self);
        call_virtual(rt, ctx, owner, 0x68u, {owner, 0u, 0u});
    }
    const u32 pending = word(rt, self + 4u);
    if (pending != 0u) {
        give(ctx, pending);
        return;
    }
    const u32 made = call(rt, ctx, 0x08B62344u, {0x44u});
    call(rt, ctx, 0x088982C4u, {made});
    const u32 owner = word(rt, self);
    put(rt, self + 4u, made);
    call(rt, ctx, 0x08898664u, {made, word(rt, owner + 0x54u)});
    const u32 last = word(rt, self + 4u);
    const u32 target = word(rt, word(rt, last) + 0x14u);
    give(ctx, target);
    tail_call(ctx, target, {last, 0u, 0u, 0u});
}

// Constructor of a shared pointer: a new 0x60-byte block at +0 and its control block at +4, then stores in the block
// (+0x50) the 64-bit value 0x088854A8 gives for `value` on the owner's list. Returns the object.
void func_0887FA54(Runtime &rt, AllegrexContext &ctx) {
    const u32 object = argument(ctx, 0);
    const u32 owner = argument(ctx, 1);
    const u32 value = argument(ctx, 2);
    GuestFrame frame(ctx, 0x40u);
    const u32 created = call(rt, ctx, 0x08B62344u, {0x60u});
    put(rt, created, 0x08CC1218u);
    put(rt, object, created);
    const u32 control = call(rt, ctx, 0x08B62344u, {0x10u});
    put(rt, control + 0x4u, 1u);
    put(rt, control + 0x8u, 1u);
    put(rt, control + 0xCu, created);
    put(rt, control, 0x08CC1258u);
    put(rt, object + 0x4u, control);
    call(rt, ctx, 0x08B8E380u, {object + 0x4u, created, created, 1u});
    const u32 block = word(rt, object);
    const u64 entry = call_wide(rt, ctx, 0x088854A8u, {word(rt, owner + 0x74u) + 0x4u, value});
    const u32 low = static_cast<u32>(entry);
    const u32 high = static_cast<u32>(entry >> 32);
    put(rt, frame.at(0x0u), low);
    put(rt, frame.at(0x4u), high);
    put(rt, frame.at(0x10u), low);
    put(rt, frame.at(0x14u), high);
    put(rt, block + 0x50u, low);
    put(rt, block + 0x54u, high);
    call(rt, ctx, 0x08B4E648u, {block + 0x10u});
    give(ctx, object);
}

// self = a0: stores vtable 0x08CC1460, runs 0x08882854(word(self+0xC), word(self+8)), releases the helper at self+0x10 through its slot 0 (the table
// and word(self+0xC)), clears both fields, stores vtable 0x08CBF428 and tail-calls 0x08B64654(self).
void func_08882928(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    GuestFrame frame(ctx, 0x10u);
    const u32 table = 0x08CC1460u;
    give(ctx, table);
    call(rt, ctx, 0x08882854u, {word(rt, self + 0xCu), word(rt, self + 8u)});
    put(rt, self, table);
    give(ctx, table);
    const u32 helper = word(rt, self + 0x10u);
    if (helper != 0u) {
        const u32 vtable = word(rt, helper);
        call_pointer(rt, ctx, word(rt, vtable), {helper, word(rt, self + 0xCu)});
        put(rt, self + 0x10u, 0u);
        put(rt, self + 0xCu, 0u);
    }
    put(rt, self, 0x08CBF428u);
    give(ctx, 0x08CBF428u);
    tail_call(ctx, 0x08B64654u, {self});
}

} // namespace st_08875DB0
} // namespace gt::game

GT_DECOMP(0x08875DB0u, gt::game::st_08875DB0::func_08875DB0, gt::ReturnKind::Word);
GT_DECOMP(0x0887AB44u, gt::game::st_08875DB0::func_0887AB44, gt::ReturnKind::Word);
GT_DECOMP(0x0887BB3Cu, gt::game::st_08875DB0::func_0887BB3C, gt::ReturnKind::Word);
GT_DECOMP(0x0887FA54u, gt::game::st_08875DB0::func_0887FA54, gt::ReturnKind::Word);
GT_DECOMP(0x08882928u, gt::game::st_08875DB0::func_08882928, gt::ReturnKind::Word);
