// Structured rewrites of functions from 0887894C on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_0887894C {

using namespace gt::game::structured;

// Object method (a0 = object, a1 = argument): when the child found for the object's field passes the type check
// 0x08CA008C, runs its setup 0x0886AB7C; then tail-calls 0x08879E14(object, argument).
void func_08879FC8(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    const u32 value = argument(ctx, 1);
    {
        GuestFrame frame(ctx, 0x10u);
        const u32 found = call(rt, ctx, 0x0886B2F4u, {word(rt, self)});
        if (found != 0u && call(rt, ctx, 0x0886A950u, {found, 0x08CA008Cu}) != 0u) {
            call(rt, ctx, 0x0886AB7Cu, {found});
        }
    }
    tail_call(ctx, 0x08879E14u, {self, value});
}

// Object method (a0 = holder): calls the virtual +0x14 and +0x18 (with f12 = 0x3C888889) of holder->field_0, then for
// each index below holder->+0xC whose bit in the mask at +0x28 is set calls holder->field_0's virtual +0x50 and the
// picked object's virtual +0xD8. Leaves v0 = 0.
void func_0887AB44(Runtime &rt, AllegrexContext &ctx) {
    const u32 holder = argument(ctx, 0);
    GuestFrame frame(ctx, 0x10u);
    const u32 object = word(rt, holder);
    if (object == 0u) return;
    call_virtual(rt, ctx, object, 0x14u, {object, 0u, 0u, 0u});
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

// Object method (a0 = object): builds a pair of shared pointers and a temporary, converts the pair into the frame,
// frees the pair's first word when non-null, then runs 0x0896275C(object) and clears +0x30 and +0x2C.
void func_0887B060(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    GuestFrame frame(ctx, 0x30u);
    const u32 pair = frame.at(4u);
    call(rt, ctx, 0x08B9AB4Cu, {pair});
    call(rt, ctx, 0x08B9A958u, {self + 0x10u, pair});
    call(rt, ctx, 0x08B8ED98u, {frame.at(0x10u)});
    call(rt, ctx, 0x08B8FE44u, {word(rt, frame.at(4u)), word(rt, frame.at(8u)), frame.at(0u)});
    const u32 pending = word(rt, frame.at(4u));
    give(ctx, pending);
    if (pending != 0u) call(rt, ctx, 0x08B35254u, {pending});
    call(rt, ctx, 0x0896275Cu, {self});
    put(rt, self + 0x30u, 0u);
    put(rt, self + 0x2Cu, 0u);
}

// Object method (a0 = self, a1 = source, a2 = second): stores source and second at +0x2C/+0x30, builds two shared
// pointers through 0x08963418 and assigns them to self->+0/+4 and +8/+0xC (retain new block, release old), then
// releases the temporary and finishes with 0x0887B40C(self, 0, 0).
void func_0887B980(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    const u32 source = argument(ctx, 1);
    const u32 second = argument(ctx, 2);
    GuestFrame frame(ctx, 0x40u);
    put(rt, self + 0x2Cu, source);
    put(rt, self + 0x30u, second);
    put(rt, frame.at(0u), source);
    put(rt, frame.at(4u), second);
    call(rt, ctx, 0x08963418u, {frame.at(8u), frame.at(0u)});
    const auto assign_slot = [&](u32 slot, u32 block) {
        if (block != word(rt, slot)) {
            retain_block(rt, ctx, block);
            release_block(rt, ctx, word(rt, slot));
            put(rt, slot, block);
        }
    };
    put(rt, self, word(rt, frame.at(8u)));
    assign_slot(self + 4u, word(rt, frame.at(0xCu)));
    put(rt, self + 8u, word(rt, frame.at(0x10u)));
    assign_slot(self + 0xCu, word(rt, frame.at(0x14u)));
    call(rt, ctx, 0x08B8ED98u, {frame.at(8u)});
    call(rt, ctx, 0x0887B40Cu, {self, 0u, 0u});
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

// Object method (a0 = self, a1 = value): runs 0x0887BB3C(self->+4) and tail-calls 0x0887B768(self->+4, value).
void func_0887BC90(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    const u32 value = argument(ctx, 1);
    {
        GuestFrame frame(ctx, 0x10u);
        call(rt, ctx, 0x0887BB3Cu, {word(rt, self + 4u)});
    }
    tail_call(ctx, 0x0887B768u, {word(rt, self + 4u), value});
}

// Object method (a0 = object) returning float: the virtual +0x3C of object->+0x50 (tail call), or 0.0f when null.
void func_0887D310(Runtime &rt, AllegrexContext &ctx) {
    const u32 object = word(rt, argument(ctx, 0) + 0x50u);
    give_float(ctx, 0.0f);
    if (object == 0u) return;
    const u32 target = word(rt, word(rt, object) + 0x3Cu);
    give(ctx, target);
    tail_call(ctx, target, {object});
}

// Object method (a0 = object): the virtual +0x20 of object->+0x50 (tail call); nothing when it is null.
void func_0887D33C(Runtime &rt, AllegrexContext &ctx) {
    const u32 child = word(rt, argument(ctx, 0) + 0x50u);
    if (child == 0u) return;
    const u32 target = word(rt, word(rt, child) + 0x20u);
    give(ctx, target);
    tail_call(ctx, target, {child});
}

} // namespace st_0887894C
} // namespace gt::game

GT_DECOMP(0x08879FC8u, gt::game::st_0887894C::func_08879FC8, gt::ReturnKind::Word);
GT_DECOMP(0x0887AB44u, gt::game::st_0887894C::func_0887AB44, gt::ReturnKind::Word);
GT_DECOMP(0x0887B060u, gt::game::st_0887894C::func_0887B060, gt::ReturnKind::Word);
GT_DECOMP(0x0887B980u, gt::game::st_0887894C::func_0887B980, gt::ReturnKind::Word);
GT_DECOMP(0x0887BB3Cu, gt::game::st_0887894C::func_0887BB3C, gt::ReturnKind::Word);
GT_DECOMP(0x0887BC90u, gt::game::st_0887894C::func_0887BC90, gt::ReturnKind::Word);
GT_DECOMP(0x0887D310u, gt::game::st_0887894C::func_0887D310, gt::ReturnKind::Float);
GT_DECOMP(0x0887D33Cu, gt::game::st_0887894C::func_0887D33C, gt::ReturnKind::Word);
