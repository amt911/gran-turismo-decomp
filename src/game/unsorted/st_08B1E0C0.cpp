// Structured rewrites of functions from 08B1E0C0 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_08B1E0C0 {

using namespace gt::game::structured;

// Initialises the object at `self` (vtable 0x08CD9360), records `value` at +0xC and pushes its node at +4 onto the global
// list at 0x08D773E4. Returns the old list head in v0.
void func_08B1E0C0(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    const u32 value = argument(ctx, 1);
    const u32 node = self + 4u;
    put(rt, self, 0x08CD9360u);
    const u32 head = word(rt, 0x08D773E4u);
    put(rt, node + 4u, self);
    put(rt, self + 4u, head);
    put(rt, 0x08D773E4u, node);
    put(rt, self + 0xCu, value);
    give(ctx, head);
}

// Initialises the object at `self` (vtable 0x08CD9370), records `value` at +0xC, pushes its node at +4 onto the global
// list at 0x08D773E8, clears the byte at +0x10 and tail-calls 0x08B1E1C0.
void func_08B1E2D4(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    const u32 value = argument(ctx, 1);
    const u32 node = self + 4u;
    put(rt, self, 0x08CD9370u);
    const u32 head = word(rt, 0x08D773E8u);
    put(rt, node + 4u, self);
    put(rt, self + 4u, head);
    put(rt, 0x08D773E8u, node);
    put(rt, self + 0xCu, value);
    put8(rt, self + 0x10u, 0u);
    tail_call(ctx, 0x08B1E1C0u, {self, value});
}

// Same as 08B1E2D4: initialises `self` with vtable 0x08CD9370, links it into the list at 0x08D773E8, clears +0x10 and
// tail-calls 0x08B1E1C0.
void func_08B1E304(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    const u32 value = argument(ctx, 1);
    const u32 node = self + 4u;
    put(rt, self, 0x08CD9370u);
    const u32 head = word(rt, 0x08D773E8u);
    put(rt, node + 4u, self);
    put(rt, self + 4u, head);
    put(rt, 0x08D773E8u, node);
    put(rt, self + 0xCu, value);
    put8(rt, self + 0x10u, 0u);
    tail_call(ctx, 0x08B1E1C0u, {self, value});
}

// Initialises the object at `self` (vtable 0x08CD9360), records `value` at +0xC and pushes its node at +4 onto the global
// list at 0x08D773E4. Returns the old list head in v0.
void func_08B1E364(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    const u32 value = argument(ctx, 1);
    const u32 node = self + 4u;
    put(rt, self, 0x08CD9360u);
    const u32 head = word(rt, 0x08D773E4u);
    put(rt, node + 4u, self);
    put(rt, self + 4u, head);
    put(rt, 0x08D773E4u, node);
    put(rt, self + 0xCu, value);
    give(ctx, head);
}

// Tail-calls 0x08B1E484 with arguments (0, 0xFFFF).
void func_08B1E510(Runtime &rt, AllegrexContext &ctx) {
    tail_call(ctx, 0x08B1E484u, {0u, 0xFFFFu});
}

// Tail-calls 0x08B1E484 with arguments (1, 0xFFFF).
void func_08B1E51C(Runtime &rt, AllegrexContext &ctx) {
    tail_call(ctx, 0x08B1E484u, {1u, 0xFFFFu});
}

// Calls 0x08B61FC0 on the word at self+8 when set; then, when the object pointer at self is set, tail-calls its virtual
// at +4 with the object as argument, otherwise returns with the object pointer in v0.
void func_08B1E9F0(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    u32 target = 0u;
    u32 object = 0u;
    {
        GuestFrame frame(ctx, 0x10u);
        const u32 buffer = word(rt, self + 8u);
        give(ctx, buffer);
        if (buffer != 0u) call(rt, ctx, 0x08B61FC0u, {buffer});
        object = word(rt, self);
        give(ctx, object);
        if (object != 0u) target = word(rt, word(rt, object) + 4u);
    }
    if (object != 0u) tail_call(ctx, target, {object});
}

// Tail-calls 0x08B1ED2C with arguments (1, 0xFFFF).
void func_08B1ED54(Runtime &rt, AllegrexContext &ctx) {
    tail_call(ctx, 0x08B1ED2Cu, {1u, 0xFFFFu});
}

// Wraps two queries on self+8 (0x08B34D40 then 0x08B34D80); returns 1 when the words at self match `expect_first` and
// `expect_second`, else 0.
void func_08B1F4F4(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    const u32 expect_first = argument(ctx, 1);
    const u32 expect_second = argument(ctx, 2);
    const u32 member = self + 8u;
    GuestFrame frame(ctx, 0x20u);
    call(rt, ctx, 0x08B34D40u, {member});
    u32 same = 1u;
    if (word(rt, self) != expect_first) {
        same = 0u;
    } else if (word(rt, self + 4u) != expect_second) {
        same = 0u;
    }
    call(rt, ctx, 0x08B34D80u, {member});
    give(ctx, same);
}

// Calls 0x08B34D40 on self+8, stores `first` at self and `second` at self+4, then tail-calls 0x08B34D80 on self+8.
void func_08B1F6D8(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    const u32 first = argument(ctx, 1);
    const u32 second = argument(ctx, 2);
    const u32 member = self + 8u;
    {
        GuestFrame frame(ctx, 0x20u);
        call(rt, ctx, 0x08B34D40u, {member});
        put(rt, self, first);
        put(rt, self + 4u, second);
    }
    tail_call(ctx, 0x08B34D80u, {member});
}

// Inserts `node` before `before` in the list at `list`; with `before` null it tail-calls 0x08B1FBEC(list, node) instead.
// Returns the predecessor of the node.
void func_08B1FC10(Runtime &rt, AllegrexContext &ctx) {
    const u32 list = argument(ctx, 0);
    const u32 before = argument(ctx, 1);
    const u32 node = argument(ctx, 2);
    if (before == 0u) {
        tail_call(ctx, 0x08B1FBECu, {list, node});
        return;
    }
    const u32 prev = word(rt, before + 4u);
    put(rt, node + 8u, before);
    put(rt, node + 4u, prev);
    if (prev != 0u) put(rt, prev + 8u, node);
    else put(rt, list + 4u, node);
    put(rt, before + 4u, node);
    give(ctx, prev);
}

// Unless the byte at self+0xC is set, asks 0x08B20824(self, index+1) when index+1 is below the limit at self+8; returns
// the negated answer as a byte (1 when the call is not made or the flag is set).
void func_08B20878(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    GuestFrame frame(ctx, 0x10u);
    u32 result = 0u;
    if (u8_at(rt, self + 0xCu) == 0u) {
        const u32 next = word(rt, self) + 1u;
        result = 1u;
        if (signed_of(next) < signed_of(word(rt, self + 8u))) {
            const u32 answer = call(rt, ctx, 0x08B20824u, {self, next});
            result = (answer ^ 1u) & 0xFFu;
        }
    }
    give(ctx, result);
}

} // namespace st_08B1E0C0
} // namespace gt::game

GT_DECOMP(0x08B1E0C0u, gt::game::st_08B1E0C0::func_08B1E0C0, gt::ReturnKind::Word);
GT_DECOMP(0x08B1E2D4u, gt::game::st_08B1E0C0::func_08B1E2D4, gt::ReturnKind::Word);
GT_DECOMP(0x08B1E304u, gt::game::st_08B1E0C0::func_08B1E304, gt::ReturnKind::Word);
GT_DECOMP(0x08B1E364u, gt::game::st_08B1E0C0::func_08B1E364, gt::ReturnKind::Word);
GT_DECOMP(0x08B1E510u, gt::game::st_08B1E0C0::func_08B1E510, gt::ReturnKind::Word);
GT_DECOMP(0x08B1E51Cu, gt::game::st_08B1E0C0::func_08B1E51C, gt::ReturnKind::Word);
GT_DECOMP(0x08B1E9F0u, gt::game::st_08B1E0C0::func_08B1E9F0, gt::ReturnKind::Word);
GT_DECOMP(0x08B1ED54u, gt::game::st_08B1E0C0::func_08B1ED54, gt::ReturnKind::Word);
GT_DECOMP(0x08B1F4F4u, gt::game::st_08B1E0C0::func_08B1F4F4, gt::ReturnKind::Word);
GT_DECOMP(0x08B1F6D8u, gt::game::st_08B1E0C0::func_08B1F6D8, gt::ReturnKind::Word);
GT_DECOMP(0x08B1FC10u, gt::game::st_08B1E0C0::func_08B1FC10, gt::ReturnKind::Word);
GT_DECOMP(0x08B20878u, gt::game::st_08B1E0C0::func_08B20878, gt::ReturnKind::Word);
