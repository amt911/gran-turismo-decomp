// Structured rewrites of functions from 08961928 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_08961928 {

using namespace gt::game::structured;

// Destructor body: drops the member at self+0x40, the list at self+8, then the shared block at self+4 (the last destroy
// is a tail call). a0 = self.
void func_08962980(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    u32 block = 0u;
    u32 destroy = 0u;
    {
        GuestFrame frame(ctx, 0x10u);
        Saved saved(rt, ctx, frame, {{16u, 0x0u}, {31u, 0x4u}});
        call(rt, ctx, 0x08B28BE0u, {self + 0x40u});
        call(rt, ctx, 0x08BE4084u, {self + 8u});
        block = word(rt, self + 4u);
        if (block == 0u || !count_down(rt, ctx, block + 4u)) return;
        call_virtual(rt, ctx, block, 8u, {block});
        if (!count_down(rt, ctx, block + 8u)) return;
        const u32 table = word(rt, block);
        destroy = word(rt, table + 0xCu);
        give(ctx, table);
    }
    tail_call(ctx, destroy, {block});
}

// Sets the vtable 0x08CC6970 at self, destroys the object at self+0x20 (0x08A5B930) when there is one, then tail-calls
// 0x089BA380 with self.
void func_08965A80(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    {
        GuestFrame frame(ctx, 0x10u);
        Saved saved(rt, ctx, frame, {{16u, 0x0u}, {31u, 0x4u}});
        put(rt, self, 0x08CC6970u);
        const u32 member = word(rt, self + 0x20u);
        if (member != 0u) call(rt, ctx, guest::object_release_weak, {member});
    }
    tail_call(ctx, 0x089BA380u, {self});
}

// Tail-calls the virtual +0x20C of `self`; v0 holds the vtable on entry to the callee, as the original leaves it.
void func_089660A0(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    const u32 table = word(rt, self);
    give(ctx, table);
    tail_call(ctx, word(rt, table + 0x20Cu), {self});
}

// Tail-calls the virtual +0x214 of `self`; v0 holds the vtable on entry to the callee, as the original leaves it.
void func_089660C0(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    const u32 table = word(rt, self);
    give(ctx, table);
    tail_call(ctx, word(rt, table + 0x214u), {self});
}

// Returns 1 (in v0 and v1) when 0x08966168(self) is nonzero, else 1 when 0x08965CE8(self) is nonzero, else 0.
void func_08966174(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    GuestFrame frame(ctx, 0x10u);
    Saved saved(rt, ctx, frame, {{16u, 0x0u}, {31u, 0x4u}});
    u32 found = 1u;
    if (call(rt, ctx, 0x08966168u, {self}) == 0u) found = call(rt, ctx, 0x08965CE8u, {self}) != 0u ? 1u : 0u;
    give_pair(ctx, found, found);
}

// (self, out0, out1, out2, out3): when 0x08966174(self) allows, stores the transform block's four signed halfwords
// (+0x28..+0x2E) in the non-null outputs, else stores 0 in each.
void func_08966B20(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    const u32 out0 = argument(ctx, 1);
    const u32 out1 = argument(ctx, 2);
    const u32 out2 = argument(ctx, 3);
    const u32 out3 = argument(ctx, 4);
    GuestFrame frame(ctx, 0x20u);
    const Saved saved(rt, ctx, frame, {{20u, 0x10u}, {19u, 0xCu}, {18u, 0x8u}, {17u, 0x4u}, {16u, 0x0u}, {31u, 0x14u}});
    if (call(rt, ctx, 0x08966174u, {self}) != 0u) {
        if (out0 != 0u) put(rt, out0, static_cast<u32>(s16_at(rt, word(rt, self + 0x80u) + 0x28u)));
        if (out1 != 0u) put(rt, out1, static_cast<u32>(s16_at(rt, word(rt, self + 0x80u) + 0x2Au)));
        if (out2 != 0u) put(rt, out2, static_cast<u32>(s16_at(rt, word(rt, self + 0x80u) + 0x2Cu)));
        if (out3 != 0u) put(rt, out3, static_cast<u32>(s16_at(rt, word(rt, self + 0x80u) + 0x2Eu)));
    } else {
        if (out0 != 0u) put(rt, out0, 0u);
        if (out1 != 0u) put(rt, out1, 0u);
        if (out2 != 0u) put(rt, out2, 0u);
        if (out3 != 0u) put(rt, out3, 0u);
    }
}

// Tail-calls the virtual +0x1B4 of `self`; v0 holds the vtable on entry to the callee, as the original leaves it.
void func_089674D8(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    const u32 table = word(rt, self);
    give(ctx, table);
    tail_call(ctx, word(rt, table + 0x1B4u), {self});
}

// When self (a0) is not null, destroys the holder at self+0x24 (0x08A5B9EC) and tail-calls 0x08A5BC54(self, 0x2C, 4);
// a null self returns.
void func_08968F98(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    if (self == 0u) return;
    {
        GuestFrame frame(ctx, 0x10u);
        Saved saved(rt, ctx, frame, {{16u, 0x0u}, {31u, 0x4u}});
        call(rt, ctx, guest::holder_destroy, {self + 0x24u});
    }
    tail_call(ctx, 0x08A5BC54u, {self, 0x2Cu, 4u});
}

} // namespace st_08961928
} // namespace gt::game

GT_DECOMP(0x08962980u, gt::game::st_08961928::func_08962980, gt::ReturnKind::Word);
GT_DECOMP(0x08965A80u, gt::game::st_08961928::func_08965A80, gt::ReturnKind::Word);
GT_DECOMP(0x089660A0u, gt::game::st_08961928::func_089660A0, gt::ReturnKind::Word);
GT_DECOMP(0x089660C0u, gt::game::st_08961928::func_089660C0, gt::ReturnKind::Word);
GT_DECOMP(0x08966174u, gt::game::st_08961928::func_08966174, gt::ReturnKind::Word);
GT_DECOMP(0x08966B20u, gt::game::st_08961928::func_08966B20, gt::ReturnKind::Void);
GT_DECOMP(0x089674D8u, gt::game::st_08961928::func_089674D8, gt::ReturnKind::Word);
GT_DECOMP(0x08968F98u, gt::game::st_08961928::func_08968F98, gt::ReturnKind::Word);
