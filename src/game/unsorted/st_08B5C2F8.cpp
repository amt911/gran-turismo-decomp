// Structured rewrites of functions from 08B5C2F8 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_08B5C2F8 {

using namespace gt::game::structured;

// Reference-counted pointer assignment: retains *other through 0x08B6085C(*other, 1), drops the old *self with
// 0x08B60804(old, -1) and, when that answers 1 and old is non-null, releases it with 0x08B5CC1C/0x08B64654; then
// *self = *other and returns self.
void func_08B5D1E0(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0), other = argument(ctx, 1);
    GuestFrame frame(ctx, 0x10u);
    const Saved callers(rt, ctx, frame, {{16u, 0x0u}, {17u, 0x4u}, {18u, 0x8u}, {31u, 0xCu}});
    call(rt, ctx, 0x08B6085Cu, {word(rt, other), 1u});
    const u32 old = word(rt, self);
    if (call(rt, ctx, 0x08B60804u, {old, 0xFFFFFFFFu}) == 1u && old != 0u) {
        call(rt, ctx, 0x08B5CC1Cu, {old});
        call(rt, ctx, 0x08B64654u, {old});
    }
    put(rt, self, word(rt, other));
    give(ctx, self);
}

// Drops a reference on the word *a0 with 0x08B60804(*a0, -1); when that answers 1 and the word is non-null, calls
// 0x08B5CC1C and tail-calls 0x08B64654 with it.
void func_08B5D2BC(Runtime &rt, AllegrexContext &ctx) {
    const u32 pointer = word(rt, argument(ctx, 0));
    {
        GuestFrame frame(ctx, 0x10u);
        const Saved callers(rt, ctx, frame, {{16u, 0x0u}, {31u, 0x4u}});
        if (call(rt, ctx, 0x08B60804u, {pointer, 0xFFFFFFFFu}) != 1u || pointer == 0u) return;
        call(rt, ctx, 0x08B5CC1Cu, {pointer});
    }
    tail_call(ctx, 0x08B64654u, {pointer});
}

// Calls 0x08B5D6B0(a0, a1, element) for every word of the zero-terminated list at a2.
void func_08B5D72C(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0), value = argument(ctx, 1), list = argument(ctx, 2);
    GuestFrame frame(ctx, 0x10u);
    const Saved callers(rt, ctx, frame, {{16u, 0x0u}, {17u, 0x4u}, {18u, 0x8u}, {31u, 0xCu}});
    u32 element = word(rt, list);
    if (element == 0u) return;
    u32 cursor = list + 4u;
    do {
        call(rt, ctx, 0x08B5D6B0u, {self, value, element});
        element = word(rt, cursor);
        cursor += 4u;
    } while (element != 0u);
}

// Initialises self with 0x08B5DE48(self, pointer), stores 0x08C7A888's answer at 0x08D6E134, retains *pointer and
// replaces the word at 0x08D6E120 with it; builds a smart pointer at sp+4 with 0x08B5C4B0, runs 0x08B79794(0) when
// 0x08C73E84 finds it unequal to 0x08CB57CC, releases the pointed block, then 0x08C7A8A8 and 0x08B5C14C close and
// returns self.
void func_08B5DF40(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0), pointer = argument(ctx, 1);
    GuestFrame frame(ctx, 0x30u);
    const Saved callers(rt, ctx, frame, {{16u, 0x10u}, {17u, 0x14u}, {18u, 0x18u}, {19u, 0x1Cu}, {20u, 0x20u}, {21u, 0x24u}, {31u, 0x28u}});
    call(rt, ctx, 0x08B5DE48u, {self, pointer});
    put(rt, 0x08D6E134u, call(rt, ctx, 0x08C7A888u));
    const u32 previous = word(rt, 0x08D6E120u);
    call(rt, ctx, 0x08B6085Cu, {word(rt, pointer), 1u});
    put(rt, 0x08D6E120u, word(rt, pointer));
    call(rt, ctx, 0x08B5C4B0u, {frame.at(4u), pointer});
    if (call(rt, ctx, 0x08C73E84u, {frame.at(4u), 0x08CB57CCu}) != 0u) {
        call(rt, ctx, 0x08B79794u, {0u, word(rt, frame.at(4u))});
    }
    const u32 object = word(rt, frame.at(4u));
    if (object - 0xCu != 0x08D77498u) {
        if (static_cast<s32>(call(rt, ctx, 0x08B60804u, {object - 4u, 0xFFFFFFFFu})) <= 0) {
            call(rt, ctx, 0x08C74884u, {object - 0xCu, frame.at(0u)});
        }
    }
    call(rt, ctx, 0x08C7A8A8u, {word(rt, 0x08D6E134u)});
    call(rt, ctx, 0x08B5C14Cu, {self, previous});
    give(ctx, self);
}

// Clears self's first word, calls 0x08B5DE48(self), keeps 0x08C7A888's answer at 0x08D6E134, retains *(0x08D6E120)
// with 0x08B6085C and stores *(0x08D6E120) to self, then calls 0x08C7A8A8 with the kept answer.
void func_08B5E0EC(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    GuestFrame frame(ctx, 0x10u);
    const Saved callers(rt, ctx, frame, {{16u, 0x0u}, {17u, 0x4u}, {18u, 0x8u}, {31u, 0xCu}});
    put(rt, self, 0u);
    call(rt, ctx, 0x08B5DE48u, {self});
    put(rt, 0x08D6E134u, call(rt, ctx, 0x08C7A888u));
    call(rt, ctx, 0x08B6085Cu, {word(rt, 0x08D6E120u), 1u});
    const u32 current = word(rt, 0x08D6E120u);
    give(ctx, current);
    put(rt, self, current);
    call(rt, ctx, 0x08C7A8A8u, {word(rt, 0x08D6E134u)});
}

// Clears self's first word, calls 0x08B5DE48(self), keeps 0x08C7A888's answer at 0x08D6E134, retains *(0x08D6E120)
// with 0x08B6085C and stores *(0x08D6E120) to self, then calls 0x08C7A8A8 with the kept answer.
void func_08B5E1DC(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    GuestFrame frame(ctx, 0x10u);
    const Saved callers(rt, ctx, frame, {{16u, 0x0u}, {17u, 0x4u}, {18u, 0x8u}, {31u, 0xCu}});
    put(rt, self, 0u);
    call(rt, ctx, 0x08B5DE48u, {self});
    put(rt, 0x08D6E134u, call(rt, ctx, 0x08C7A888u));
    call(rt, ctx, 0x08B6085Cu, {word(rt, 0x08D6E120u), 1u});
    const u32 current = word(rt, 0x08D6E120u);
    give(ctx, current);
    put(rt, self, current);
    call(rt, ctx, 0x08C7A8A8u, {word(rt, 0x08D6E134u)});
}

// Sets the vtable word of self to 0x08CDAEE0; unlinks the node behind self (link at +4, less 0xC) unless it is the
// list head 0x08D77498 with 0x08B60804(link - 4, -1) and, on an answer <= 0, 0x08C74884(node, sp); then 0x08B640F4 and
// 0x08B64654 on self.
void func_08B5E950(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    GuestFrame frame(ctx, 0x20u);
    const Saved callers(rt, ctx, frame, {{16u, 0x10u}, {17u, 0x14u}, {31u, 0x18u}});
    const u32 link = word(rt, self + 4u);
    const u32 node = link - 0xCu;
    put(rt, self, 0x08CDAEE0u);
    if (node != 0x08D77498u && static_cast<s32>(call(rt, ctx, 0x08B60804u, {link - 4u, 0xFFFFFFFFu})) <= 0) {
        call(rt, ctx, 0x08C74884u, {node, frame.at(0u)});
    }
    call(rt, ctx, 0x08B640F4u, {self});
    call(rt, ctx, 0x08B64654u, {self});
}

// Sets the vtable word of self to 0x08CDAEC8; unlinks the node behind self (link at +4, less 0xC) unless it is the
// list head 0x08D77498 with 0x08B60804(link - 4, -1) and, on an answer <= 0, 0x08C74884(node, sp); then 0x08B640F4 and
// 0x08B64654 on self.
void func_08B5ED58(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    GuestFrame frame(ctx, 0x20u);
    const Saved callers(rt, ctx, frame, {{16u, 0x10u}, {17u, 0x14u}, {31u, 0x18u}});
    const u32 link = word(rt, self + 4u);
    const u32 node = link - 0xCu;
    put(rt, self, 0x08CDAEC8u);
    if (node != 0x08D77498u && static_cast<s32>(call(rt, ctx, 0x08B60804u, {link - 4u, 0xFFFFFFFFu})) <= 0) {
        call(rt, ctx, 0x08C74884u, {node, frame.at(0u)});
    }
    call(rt, ctx, 0x08B640F4u, {self});
    call(rt, ctx, 0x08B64654u, {self});
}

} // namespace st_08B5C2F8
} // namespace gt::game

GT_DECOMP(0x08B5D1E0u, gt::game::st_08B5C2F8::func_08B5D1E0, gt::ReturnKind::Word);
GT_DECOMP(0x08B5D2BCu, gt::game::st_08B5C2F8::func_08B5D2BC, gt::ReturnKind::Word);
GT_DECOMP(0x08B5D72Cu, gt::game::st_08B5C2F8::func_08B5D72C, gt::ReturnKind::Word);
GT_DECOMP(0x08B5DF40u, gt::game::st_08B5C2F8::func_08B5DF40, gt::ReturnKind::Word);
GT_DECOMP(0x08B5E0ECu, gt::game::st_08B5C2F8::func_08B5E0EC, gt::ReturnKind::Word);
GT_DECOMP(0x08B5E1DCu, gt::game::st_08B5C2F8::func_08B5E1DC, gt::ReturnKind::Word);
GT_DECOMP(0x08B5E950u, gt::game::st_08B5C2F8::func_08B5E950, gt::ReturnKind::Word);
GT_DECOMP(0x08B5ED58u, gt::game::st_08B5C2F8::func_08B5ED58, gt::ReturnKind::Word);
