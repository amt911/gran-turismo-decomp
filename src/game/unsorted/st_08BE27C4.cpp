// Structured rewrites of functions from 08BE27C4 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_08BE27C4 {

using namespace gt::game::structured;

// State machine step of the object `self`: makes a shared copy at sp+8 (0x08BE13DC), calls virtual +0xC(self, 0), then by
// the state at +4: 0x4A builds a counted block (0x089624EC, 0x08B62344) and swaps the pair at +0x64, 0x5C calls the
// pointer at +0x54, 0 runs 0x08AC04B4 and the vtable +0xC; the copy is released last. v0 depends on the path taken.
void func_08BE27C4(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    GuestFrame frame(ctx, 0x40u);
    const u32 pair = frame.at(8u);
    call(rt, ctx, 0x08BE13DCu, {pair, self});
    call_virtual(rt, ctx, self, 0xCu, {self, 0u});
    const u32 state = word(rt, self + 4u);
    if (state == 0x4Au) {
        const u32 owner = word(rt, self + 8u);
        if (word(rt, owner + 0xA8u) != 0u) {
            give(ctx, owner + 0xA8u);
        } else {
            const u32 fresh = word(rt, owner + 0xB8u);
            put(rt, self + 0x60u, fresh);
            give(ctx, fresh);
            const u32 found = call(rt, ctx, 0x089624ECu, {self + 0x40u});
            const u32 object = word(rt, found);
            u32 value = word(rt, self + 0x60u);
            const u32 extra = word(rt, self + 0x5Cu);
            if (object == 0u) {
                put(rt, frame.at(0u), 0u);
                put(rt, frame.at(4u), 0u);
            } else {
                const u32 lock = object + 0x6Cu;
                call(rt, ctx, 0x08B34888u, {lock});
                value = call(rt, ctx, 0x08B2CB18u, {object + 8u, value, extra});
                call(rt, ctx, 0x08B34B24u, {lock});
                const u32 counter = word(rt, found + 4u);
                const u32 object_now = word(rt, found);
                if (counter != 0u) count_up(rt, ctx, counter + 4u);
                put(rt, frame.at(0u), value);
                if (counter != 0u) {
                    count_up(rt, ctx, counter + 4u);
                    count_up(rt, ctx, counter + 4u);
                }
                const u32 block = call(rt, ctx, 0x08B62344u, {0x18u});
                put(rt, block + 4u, 1u);
                put(rt, block, 0x08CC2F90u);
                put(rt, block + 8u, 1u);
                put(rt, block + 0xCu, value);
                put(rt, block + 0x10u, object_now);
                put(rt, block + 0x14u, counter);
                if (counter != 0u) count_up(rt, ctx, counter + 4u);
                put(rt, frame.at(4u), block);
                release_block(rt, ctx, counter);
                give(ctx, word(rt, frame.at(4u)));
                if (word(rt, frame.at(4u)) == 0u) {
                    const u32 sync = object_now + 0x6Cu;
                    const u32 inner = object_now + 8u;
                    call(rt, ctx, 0x08B34888u, {sync});
                    call(rt, ctx, 0x08B2CE7Cu, {inner, value});
                    const u32 measured = call(rt, ctx, 0x08B2D1A8u, {inner});
                    if (measured == word(rt, object_now + 0x68u)) call(rt, ctx, 0x08B34CA0u, {sync});
                    call(rt, ctx, 0x08B34B24u, {sync});
                }
                release_block(rt, ctx, counter);
                call(rt, ctx, 0x08B8E380u, {frame.at(4u), value, value});
                release_block(rt, ctx, counter);
            }
            give(ctx, word(rt, frame.at(0u)));
            const u32 current = word(rt, self + 0x68u);
            u32 block_now = word(rt, frame.at(4u));
            put(rt, self + 0x64u, word(rt, frame.at(0u)));
            if (block_now != current) {
                if (block_now != 0u) count_up(rt, ctx, block_now + 4u);
                release_block(rt, ctx, word(rt, self + 0x68u));
                put(rt, self + 0x68u, block_now);
                block_now = word(rt, frame.at(4u));
            }
            release_block(rt, ctx, block_now);
            give(ctx, 0x5Cu);
            put(rt, self + 4u, 0x5Cu);
            call(rt, ctx, 0x08AC0448u, {self, word(rt, self + 0x64u), word(rt, self + 0x60u), pair});
        }
    } else if (state == 0x5Cu) {
        const u32 owner = word(rt, self + 8u);
        give(ctx, owner);
        if (word(rt, owner + 0xA8u) == 0u) {
            const u32 value = word(rt, self + 0x58u);
            call_pointer(rt, ctx, word(rt, self + 0x54u), {self + 0x64u, value});
        }
    } else if (state == 0u) {
        give(ctx, 0x5Cu);
        call(rt, ctx, 0x08AC04B4u, {self, 0u, word(rt, self + 0x50u), 1u, 0u});
        const u32 table = word(rt, self);
        put(rt, self + 4u, 0x4Au);
        call_pointer(rt, ctx, word(rt, table + 0xCu), {self, pair});
        const u32 owner = word(rt, self + 8u);
        call_virtual(rt, ctx, owner, 8u, {owner});
    } else {
        give(ctx, 0x5Cu);
    }
    release_block(rt, ctx, word(rt, frame.at(0xCu)));
}

// Calls 0x0896A9C4 on a0 with a pointer to a stack copy of the float f12 in a2; the other arguments up to t0 are 0.
void func_08BE94E4(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    GuestFrame frame(ctx, 0x20u);
    put_float(rt, frame.at(0u), float_argument(ctx, 0));
    call(rt, ctx, 0x0896A9C4u, {self, 0u, frame.at(0u), 0u, 0u});
}

// Calls 0x0896A9C4 on a0 with a pointer to a stack copy of the float f12 in a1; the other arguments up to t0 are 0.
void func_08BE9510(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    GuestFrame frame(ctx, 0x20u);
    put_float(rt, frame.at(0u), float_argument(ctx, 0));
    call(rt, ctx, 0x0896A9C4u, {self, frame.at(0u), 0u, 0u, 0u});
}

// Copies the float pair at a1 to the stack and calls 0x0896A9C4(a0, 0, 0, &first, &second).
void func_08BE953C(Runtime &rt, AllegrexContext &ctx) {
    const u32 pair = argument(ctx, 1);
    const u32 self = argument(ctx, 0);
    GuestFrame frame(ctx, 0x20u);
    const float first = float_at(rt, pair);
    const float second = float_at(rt, pair + 4u);
    put_float(rt, frame.at(4u), first);
    put_float(rt, frame.at(0u), second);
    call(rt, ctx, 0x0896A9C4u, {self, 0u, 0u, frame.at(4u), frame.at(0u)});
}

// Copies the float pair at a1 to the stack and calls 0x0896A9C4(a0, &first, &second, 0, 0).
void func_08BE9574(Runtime &rt, AllegrexContext &ctx) {
    const u32 pair = argument(ctx, 1);
    const u32 self = argument(ctx, 0);
    GuestFrame frame(ctx, 0x20u);
    const float first = float_at(rt, pair);
    const float second = float_at(rt, pair + 4u);
    put_float(rt, frame.at(4u), first);
    put_float(rt, frame.at(0u), second);
    call(rt, ctx, 0x0896A9C4u, {self, frame.at(4u), frame.at(0u), 0u, 0u});
}

// Calls 0x0896A9C4 on a0 with a pointer to a stack copy of the float f12 in t0; the other arguments up to t0 are 0.
void func_08BE9684(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    GuestFrame frame(ctx, 0x20u);
    put_float(rt, frame.at(0u), float_argument(ctx, 0));
    call(rt, ctx, 0x0896A9C4u, {self, 0u, 0u, 0u, frame.at(0u)});
}

} // namespace st_08BE27C4
} // namespace gt::game

GT_DECOMP(0x08BE27C4u, gt::game::st_08BE27C4::func_08BE27C4, gt::ReturnKind::Word);
GT_DECOMP(0x08BE94E4u, gt::game::st_08BE27C4::func_08BE94E4, gt::ReturnKind::Word);
GT_DECOMP(0x08BE9510u, gt::game::st_08BE27C4::func_08BE9510, gt::ReturnKind::Word);
GT_DECOMP(0x08BE953Cu, gt::game::st_08BE27C4::func_08BE953C, gt::ReturnKind::Word);
GT_DECOMP(0x08BE9574u, gt::game::st_08BE27C4::func_08BE9574, gt::ReturnKind::Word);
GT_DECOMP(0x08BE9684u, gt::game::st_08BE27C4::func_08BE9684, gt::ReturnKind::Word);
