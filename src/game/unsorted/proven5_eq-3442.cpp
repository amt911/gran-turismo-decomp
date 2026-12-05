// Batch main-3442: 19 functions drafted for the formal proof (tools.equiv). Structured C from tools.disasm.
// Every path is kept, error and early-return paths included; v0 is set as the asm leaves it on each exit
// (a `lui` that is not overwritten leaves its high half in v0). Calls keep the asm's targets and argument registers.
// Skipped: 08AE10E8 (alloca of a runtime-sized frame, float argument and result).
#include "decomp_registry.hpp"
#include "gt/game/hot_common.hpp"
#include "guest_call.hpp"

#include <cstdint>
#include <initializer_list>

namespace gt::game {
namespace new_batch_main_3442_p5 {
namespace {

using namespace gt::game::hot;
using psprecomp::AllegrexContext;
using psprecomp::Runtime;
using u32 = std::uint32_t;
using s32 = std::int32_t;

u32 call(Runtime &rt, AllegrexContext &ctx, u32 target, std::initializer_list<u32> arguments = {}) {
    ctx.gpr[2] = call_guest(rt, ctx, target, arguments);
    return ctx.gpr[2];
}

// Walks a singly linked list of objects: each node's `object_offset` word is the object, `next_offset` the next node.
// The object's vtable slot `slot_offset` is called with the object as a0.
void walk_virtual_list(Runtime &rt, AllegrexContext &ctx, u32 head, u32 object_offset, u32 next_offset, u32 slot_offset) {
    for (u32 node = head; node != 0u; node = word(rt, node + next_offset)) {
        const u32 object = word(rt, node + object_offset);
        call_indirect(rt, ctx, word(rt, word(rt, object) + slot_offset), {object});
    }
}

// The asm's `lui` for the list heads: the high half of the address, as v0 keeps it on the empty-list path.
constexpr u32 kHi0x08D0 = 0x08D00000u;
constexpr u32 kHi0x08D7 = 0x08D70000u;
constexpr u32 kHi0x08D4 = 0x08D40000u;



void func_08B0D210(Runtime &rt, AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x10u);
    ctx.gpr[2] = kHi0x08D7;
    walk_virtual_list(rt, ctx, word(rt, 0x08D7734Cu), 0x4u, 0x0u, 0x10u);
}

void func_08ABCCCC(Runtime &rt, AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x10u);
    ctx.gpr[2] = kHi0x08D7;
    walk_virtual_list(rt, ctx, word(rt, 0x08D77190u), 0x4u, 0x0u, 0x8u);
}


// Copies the object's own state as a clear: when the cell still holds `self`, it is zeroed; then the object's
// vtable slot 0 is called with (object, the cell's first word), and both words of `self` are cleared.

// Forwards to the object returned by func_08B2B118(self, a1): a tail call through its vtable slot with
// (object, self, a1). An empty answer returns 0.
void forward_to_object(Runtime &rt, AllegrexContext &ctx, u32 slot_offset) {
    GuestFrame frame(ctx, 0x10u);
    const u32 self = ctx.gpr[4];
    const u32 arg1 = ctx.gpr[5];
    const u32 object = call(rt, ctx, 0x08B2B118u, {self, arg1});
    if (object == 0u) {
        return;
    }
    const u32 vtable = word(rt, object);
    ctx.gpr[2] = vtable;
    const GuestResult result = call_guest(rt, ctx, word(rt, vtable + slot_offset), {object, self, arg1}, {});
    ctx.gpr[2] = result.v0;
    ctx.gpr[3] = result.v1;
    ctx.fpr[0] = result.f0;
}


// Follows a chain at self+0xF8 through func_08965D98 while the node's word +0xE0 has bit 0x1000 set; answers the node.

// Walks self+0xF4 through func_08968E68 until a node has bit 0x10 of its word +0x60; answers 1 then, 0 when the walk ends.

// Looks up the entry keyed by a1 in self's table at +0x54 (count at +0x2A, four-byte entries). The key is stored at
// the frame's first word for the callee (a2 = its address) and the entry's half-word +4 is compared against it.

// Sets the object at self (vtable, +0x20 = a2), calls func_08A5BA08 when a2 is set, then func_08A76ABC on +0x24 and
// tail-calls func_08A983E8 on +0x28 with t0. func_089B9EA4 first gets a0..a3 as they came in.

// Calls func_08B4E648 and func_08B4E734 on two stack buffers (sp+0x40 and sp), then func_08AF5A4C with five arguments.

// Setup of the object at self: vtable, a sub-object from func_08B62344(1) at +0x14, and a one-time registration of a
// vtable at 0x08D77120 that is written (and func_08B64494 called) only while the flag byte at 0x08D77118 is zero.

// The same shape as func_08A1C8A8, with another flag (0x08D751C0), vtable and sub-object size 8.

// Allocates an object of 0x20 bytes, sets its words (+0x1C = -1, +0x18 = -1), stores it at self and sets the flag
// logic of the vtable at 0x08D75E84 as func_08A1C8A8 does.

// Resets the object at self: vtable, releases the two owned sub-objects (+0xDC, +0xD4) through func_08B61FC0, releases
// the handler at +0xCC through its vtable slot 0, finishes with func_088AFB14(self + 0xBC) and the final vtable.
void func_088F0A20(Runtime &rt, AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x10u);
    const u32 self = ctx.gpr[4];
    put(rt, self, 0x08CC3A50u);
    const u32 first = word(rt, self + 0xDCu);
    if (first != 0u) {
        call(rt, ctx, 0x08B61FC0u, {first});
    }
    put(rt, self + 0xE0u, 0u);
    const u32 second = word(rt, self + 0xD4u);
    put(rt, self + 0xDCu, 0u);
    if (second != 0u) {
        call(rt, ctx, 0x08B61FC0u, {second});
    }
    put(rt, self + 0xD8u, 0u);
    put(rt, self + 0xD4u, 0u);
    const u32 handler = word(rt, self + 0xD0u);
    if (handler != 0u) {
        const u32 vtable = word(rt, handler);
        call_indirect(rt, ctx, word(rt, vtable), {handler, word(rt, self + 0xCCu)});
        put(rt, self + 0xD0u, 0u);
        put(rt, self + 0xCCu, 0u);
    }
    call(rt, ctx, 0x088AFB14u, {self + 0xBCu});
    put(rt, self, 0x08CC3AA8u);
    ctx.gpr[2] = 0x08CC3AA8u;
}

// Walks the object at self through func_089AA658 / func_089A717C / func_089A7120 and finishes with func_089A6A7C or
// func_089A6A68, then func_08A5B9EC on the stack buffer; answers self.
void func_089AB6D8(Runtime &rt, AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x20u);
    const u32 self = ctx.gpr[4];
    const u32 sp = ctx.gpr[29];
    const u32 key = 0x08CA50ACu;
    call(rt, ctx, 0x089AA658u, {sp});
    u32 object = word(rt, sp);
    if (object == 0u) {
        call(rt, ctx, 0x08A5BB7Cu, {key});
    }
    const u32 first = call(rt, ctx, 0x089A717Cu, {object});
    object = word(rt, sp);
    bool second_ok = false;
    if (first != 0u) {
        if (object == 0u) {
            call(rt, ctx, 0x08A5BB7Cu, {key});
        }
        const u32 second = call(rt, ctx, 0x089A7120u, {object});
        second_ok = (second != 0u);
    }
    if (second_ok) {
        call(rt, ctx, 0x089A6A68u, {self, sp});
    } else {
        call(rt, ctx, 0x089A6A7Cu, {self});
    }
    call(rt, ctx, 0x08A5B9ECu, {sp});
    ctx.gpr[2] = self;
}

}  // namespace
}  // namespace new_batch_main_3442_p5
}  // namespace gt::game

#define NEWM(address, name, kind) GT_DECOMP(address, gt::game::new_batch_main_3442_p5::name, gt::ReturnKind::kind)
NEWM(0x08B0D210u, func_08B0D210, Word);
NEWM(0x08ABCCCCu, func_08ABCCCC, Word);
NEWM(0x088F0A20u, func_088F0A20, Word);
NEWM(0x089AB6D8u, func_089AB6D8, Word);
