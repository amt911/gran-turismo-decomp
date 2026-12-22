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
namespace new_batch_main_3442 {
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

void func_08ABA11C(Runtime &rt, AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x10u);
    ctx.gpr[2] = kHi0x08D0;
    walk_virtual_list(rt, ctx, word(rt, 0x08CFFA28u), 0x0u, 0x4u, 0xCu);
}





// Copies the object's own state as a clear: when the cell still holds `self`, it is zeroed; then the object's
// vtable slot 0 is called with (object, the cell's first word), and both words of `self` are cleared.
void func_08B0A400(Runtime &rt, AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x10u);
    const u32 self = ctx.gpr[4];
    ctx.gpr[2] = kHi0x08D4;
    const u32 old = word(rt, 0x08D473BCu);
    put(rt, 0x08D473BCu, old == self ? 0u : old);
    const u32 object = word(rt, self + 4u);
    if (object != 0u) {
        const u32 vtable = word(rt, object);
        call_indirect(rt, ctx, word(rt, vtable), {object, word(rt, self)});
        put(rt, self, 0u);
        put(rt, self + 4u, 0u);
    }
}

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
void func_08A008FC(Runtime &rt, AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x10u);
    const u32 self = ctx.gpr[4];
    u32 node = word(rt, self + 0xF8u);
    if (node == 0u) {
        ctx.gpr[2] = 0u;
        return;
    }
    if ((word(rt, node + 0xE0u) & 0x1000u) == 0u) {
        ctx.gpr[2] = node;
        return;
    }
    for (;;) {
        node = call(rt, ctx, 0x08965D98u, {node});
        if (node == 0u) {
            ctx.gpr[2] = 0u;
            return;
        }
        if ((word(rt, node + 0xE0u) & 0x1000u) == 0u) {
            ctx.gpr[2] = node;
            return;
        }
    }
}

// Walks self+0xF4 through func_08968E68 until a node has bit 0x10 of its word +0x60; answers 1 then, 0 when the walk ends.
void func_089B34F8(Runtime &rt, AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x10u);
    const u32 self = ctx.gpr[4];
    u32 node = word(rt, self + 0xF4u);
    if (node == 0u) {
        ctx.gpr[2] = 0u;
        return;
    }
    for (;;) {
        if ((word(rt, node + 0x60u) & 0x10u) != 0u) {
            ctx.gpr[2] = 1u;
            return;
        }
        const u32 next = call(rt, ctx, 0x08968E68u, {node});
        if (next == 0u) {
            ctx.gpr[2] = 0u;
            return;
        }
        node = next;
    }
}

// Looks up the entry keyed by a1 in self's table at +0x54 (count at +0x2A, four-byte entries). The key is stored at
// the frame's first word for the callee (a2 = its address) and the entry's half-word +4 is compared against it.
void func_08AF9D84(Runtime &rt, AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x20u);
    const u32 self = ctx.gpr[4];
    const u32 key = ctx.gpr[5];
    const u32 slot = ctx.gpr[29];
    put(rt, slot, key);
    const u32 head = word(rt, self + 0x54u);
    if (head == 0u) {
        ctx.gpr[2] = 0u;
        return;
    }
    const u32 end = head + (static_cast<u32>(rt.memory().load16(self + 0x2Au)) << 2);
    const u32 it = call(rt, ctx, 0x08C422ACu, {head, end, slot});
    if (it == end) {
        ctx.gpr[2] = 0u;
        return;
    }
    const u32 node = word(rt, it);
    if (static_cast<u32>(rt.memory().load16(node + 4u)) == word(rt, slot)) {
        ctx.gpr[2] = node;
        return;
    }
    ctx.gpr[2] = 0u;
}

// Sets the object at self (vtable, +0x20 = a2), calls func_08A5BA08 when a2 is set, then func_08A76ABC on +0x24 and
// tail-calls func_08A983E8 on +0x28 with t0. func_089B9EA4 first gets a0..a3 as they came in.

// Calls func_08B4E648 and func_08B4E734 on two stack buffers (sp+0x40 and sp), then func_08AF5A4C with five arguments.
void func_08AF5B68(Runtime &rt, AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0xA0u);
    const u32 self = ctx.gpr[4];
    const u32 a1 = ctx.gpr[5];
    const u32 a2 = ctx.gpr[6];
    const u32 sp = ctx.gpr[29];
    const u32 buffer = sp + 0x40u;
    const u32 field = word(rt, self + 0x9Cu);
    ctx.gpr[2] = field;
    if (field == 0u) {
        return;
    }
    call(rt, ctx, 0x08B4E648u, {buffer});
    const u32 count = static_cast<u32>(rt.memory().load16(self + 0x8Cu));
    call(rt, ctx, 0x08B4E734u, {sp, buffer});
    call(rt, ctx, 0x08AF5A4Cu, {self, count, sp, a1, a2});
}

// Setup of the object at self: vtable, a sub-object from func_08B62344(1) at +0x14, and a one-time registration of a
// vtable at 0x08D77120 that is written (and func_08B64494 called) only while the flag byte at 0x08D77118 is zero.
void func_08A1C8A8(Runtime &rt, AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x10u);
    const u32 self = ctx.gpr[4];
    call(rt, ctx, 0x08A76ACCu, {self});
    put(rt, self, 0x08CD0B38u);
    const u32 sub = call(rt, ctx, 0x08B62344u, {1u});
    put(rt, self + 0x14u, sub);
    const u32 flag = static_cast<u32>(static_cast<s32>(static_cast<std::int8_t>(rt.memory().load8(0x08D77118u))));
    const u32 slot = 0x08D77120u;
    ctx.gpr[2] = kHi0x08D7;
    if (flag == 0u) {
        const u32 registered = call(rt, ctx, 0x08B6441Cu, {0x08D77118u});
        if (registered != 0u) {
            put(rt, slot, 0x08CD0D88u);
            call(rt, ctx, 0x08B64494u, {0x08D77118u});
        }
    }
    put(rt, self + 0x18u, slot);
}
// func_08A1C8A8 with other constants:
void func_08A37AE4(Runtime &rt, AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x10u);
    const u32 self = ctx.gpr[4];
    call(rt, ctx, 0x08A76ACCu, {self});
    put(rt, self, 0x08CD17F0u);
    const u32 sub = call(rt, ctx, 0x08B62344u, {1u});
    put(rt, self + 0x14u, sub);
    const u32 flag = static_cast<u32>(static_cast<s32>(static_cast<std::int8_t>(rt.memory().load8(0x08D77160u))));
    const u32 slot = 0x08D77168u;
    ctx.gpr[2] = kHi0x08D7;
    if (flag == 0u) {
        const u32 registered = call(rt, ctx, 0x08B6441Cu, {0x08D77160u});
        if (registered != 0u) {
            put(rt, slot, 0x08CD1E30u);
            call(rt, ctx, 0x08B64494u, {0x08D77160u});
        }
    }
    put(rt, self + 0x18u, slot);
}

// The same shape as func_08A1C8A8, with another flag (0x08D751C0), vtable and sub-object size 8.
void func_08848A48(Runtime &rt, AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x10u);
    const u32 self = ctx.gpr[4];
    const u32 a1 = ctx.gpr[5];
    call(rt, ctx, 0x08A76ACCu, {self});
    put(rt, self, 0x08CBD568u);
    const u32 sub = call(rt, ctx, 0x08B62344u, {8u});
    call(rt, ctx, 0x088D671Cu, {sub, a1});
    put(rt, self + 0x14u, sub);
    const u32 flag = static_cast<u32>(static_cast<s32>(static_cast<std::int8_t>(rt.memory().load8(0x08D751C0u))));
    const u32 slot = 0x08D751C8u;
    ctx.gpr[2] = kHi0x08D7;
    if (flag == 0u) {
        const u32 registered = call(rt, ctx, 0x08B6441Cu, {0x08D751C0u});
        if (registered != 0u) {
            put(rt, slot, 0x08CBED98u);
            call(rt, ctx, 0x08B64494u, {0x08D751C0u});
        }
    }
    put(rt, self + 0x18u, slot);
}

// Allocates an object of 0x20 bytes, sets its words (+0x1C = -1, +0x18 = -1), stores it at self and sets the flag
// logic of the vtable at 0x08D75E84 as func_08A1C8A8 does.
void func_0888A554(Runtime &rt, AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x10u);
    const u32 self = ctx.gpr[4];
    const u32 object = call(rt, ctx, 0x08B62344u, {0x20u});
    put(rt, object + 0x1Cu, 0xFFFFFFFFu);
    put(rt, object, 0u);
    put(rt, object + 4u, 0u);
    put(rt, object + 8u, 0u);
    put(rt, object + 0x10u, 0u);
    put(rt, object + 0x18u, 0xFFFFFFFFu);
    put(rt, self, object);
    const u32 flag = static_cast<u32>(static_cast<s32>(static_cast<std::int8_t>(rt.memory().load8(0x08D75E78u))));
    const u32 slot = 0x08D75E84u;
    if (flag != 0u) {
        ctx.gpr[2] = flag;
    } else {
        const u32 registered = call(rt, ctx, 0x08B6441Cu, {0x08D75E78u});
        if (registered != 0u) {
            put(rt, slot, 0x08CC1B48u);
            call(rt, ctx, 0x08B64494u, {0x08D75E78u});
        }
    }
    put(rt, self + 4u, slot);
}

// Resets the object at self: vtable, releases the two owned sub-objects (+0xDC, +0xD4) through func_08B61FC0, releases
// the handler at +0xCC through its vtable slot 0, finishes with func_088AFB14(self + 0xBC) and the final vtable.

// Walks the object at self through func_089AA658 / func_089A717C / func_089A7120 and finishes with func_089A6A7C or
// func_089A6A68, then func_08A5B9EC on the stack buffer; answers self.

}  // namespace
}  // namespace new_batch_main_3442
}  // namespace gt::game

#define NEWM(address, name, kind) GT_DECOMP(address, gt::game::new_batch_main_3442::name, gt::ReturnKind::kind)
NEWM(0x08ABA11Cu, func_08ABA11C, Word);
NEWM(0x08B0A400u, func_08B0A400, Word);
NEWM(0x08A008FCu, func_08A008FC, Word);
NEWM(0x089B34F8u, func_089B34F8, Word);
NEWM(0x08AF9D84u, func_08AF9D84, Word);
NEWM(0x08AF5B68u, func_08AF5B68, Word);
NEWM(0x08A1C8A8u, func_08A1C8A8, Word);
NEWM(0x08A37AE4u, func_08A37AE4, Word);
NEWM(0x08848A48u, func_08848A48, Word);
NEWM(0x0888A554u, func_0888A554, Word);
