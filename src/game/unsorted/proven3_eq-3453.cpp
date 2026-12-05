// New batch main-3453 (draft-only, for formal proof by tools.equiv). Structured C from tools.disasm.
// Shapes: five "lookup, match, then call" functions (one helper), vtable constructors/destructors with a
// virtual release of a member (one helper), and a few plain field/copy functions.
#include "decomp_registry.hpp"
#include "gt/game/hot_common.hpp"
#include "guest_call.hpp"

#include <cstdint>
#include <initializer_list>

namespace gt::game {
namespace new_batch_main_3453_p3 {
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

// Shape A: s0 = *a1; if s0 == 0 return 0; f = first(a0); if match(s0, f) == 0 return 0; destroy(a0, *a1); return 1.
void lookup_then_match(Runtime &rt, AllegrexContext &ctx, u32 first) {
    GuestFrame frame(ctx, 0x10u);
    const u32 self = ctx.gpr[4];
    const u32 block = ctx.gpr[5];
    const u32 s0 = word(rt, block);
    if (s0 == 0u) {
        ctx.gpr[2] = 0u;
        return;
    }
    const u32 found = call(rt, ctx, first, {self, block});
    if (call(rt, ctx, 0x08A76F20u, {s0, found}) == 0u) {
        ctx.gpr[2] = 0u;
        return;
    }
    call(rt, ctx, 0x08A5BAD8u, {self, word(rt, block)});
    ctx.gpr[2] = 1u;
}

// Shape B: the member at `block` holds a value (word 0) and an object (word 4). The object's destructor
// (the first slot of its vtable) is called with the object and the value; both words are then cleared.
void release_pair(Runtime &rt, AllegrexContext &ctx, u32 block) {
    const u32 object = word(rt, block + 4u);
    if (object == 0u) return;
    const u32 argument = word(rt, block);
    const u32 table = word(rt, object);
    call(rt, ctx, word(rt, table), {object, argument});
    put(rt, block + 4u, 0u);
    put(rt, block, 0u);
}

void func_088180FC(Runtime &rt, AllegrexContext &ctx) { lookup_then_match(rt, ctx, 0x08817A4Cu); }
void func_089B608C(Runtime &rt, AllegrexContext &ctx) { lookup_then_match(rt, ctx, 0x089B57F0u); }
void func_089EE0D4(Runtime &rt, AllegrexContext &ctx) { lookup_then_match(rt, ctx, 0x089ED9F0u); }
void func_08A39078(Runtime &rt, AllegrexContext &ctx) { lookup_then_match(rt, ctx, 0x08A38A38u); }
void func_08A83084(Runtime &rt, AllegrexContext &ctx) { lookup_then_match(rt, ctx, 0x08A82A68u); }

// Vtable store, then release of the member at +0x70 and a tail call with this.
void func_0887E6F0(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    {
        GuestFrame frame(ctx, 0x10u);
        put(rt, self, 0x08CC1058u);
        release_pair(rt, ctx, self + 0x70u);
    }
    tail_call(ctx, 0x0886A858u, {self});
}

// Vtable store, a call with the member's value at +0x14, release of that member, tail call with this.
void func_08A3DB0C(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    {
        GuestFrame frame(ctx, 0x10u);
        put(rt, self, 0x08CD13B0u);
        call(rt, ctx, 0x08A3D718u, {word(rt, self + 0x14u), ctx.gpr[5]});
        release_pair(rt, ctx, self + 0x14u);
    }
    tail_call(ctx, 0x08A780B0u, {self});
}

// Call on the member at +0x368, release of the member at +0x360, tail call with this + 0x248.
void func_08AD075C(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    {
        GuestFrame frame(ctx, 0x10u);
        call(rt, ctx, 0x08B1A3F4u, {self + 0x368u});
        release_pair(rt, ctx, self + 0x360u);
    }
    tail_call(ctx, 0x08B0C808u, {self + 0x248u});
}

// Stores *(a0+0x30) = a1, after releasing the old value through 08B2235C; a non-zero a1 is tail-called.
void func_08B223AC(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    const u32 value = ctx.gpr[5];
    {
        GuestFrame frame(ctx, 0x10u);
        const u32 old = word(rt, self + 0x30u);
        ctx.gpr[2] = old;
        if (old != 0u) call(rt, ctx, 0x08B2235Cu, {old, self});
        put(rt, self + 0x30u, value);
        if (value == 0u) return;
    }
    tail_call(ctx, 0x08B221B4u, {value, self});
}

// Two byte results of 0896716C and 089671B4 (the first called with a0, the second with a0 again), each stored
// through its out pointer when that pointer is not null.
void func_08967324(Runtime &rt, AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x10u);
    const u32 self = ctx.gpr[4];
    const u32 first_out = ctx.gpr[5];
    const u32 second_out = ctx.gpr[6];
    if (first_out != 0u) {
        rt.memory().store8(first_out, static_cast<std::uint8_t>(call(rt, ctx, 0x0896716Cu, {self, first_out})));
    }
    if (second_out != 0u) {
        rt.memory().store8(second_out, static_cast<std::uint8_t>(call(rt, ctx, 0x089671B4u, {self})));
    }
}

// Vtable store, a second vtable store at +0x38, a call with the two members at +0xA8/+0xAC and the frame,
// a call with the member at +0xA8 if it is not null, then a call with this.
void func_08974F00(Runtime &rt, AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x20u);
    const u32 self = ctx.gpr[4];
    const u32 frame_base = ctx.gpr[29];
    const u32 a0 = word(rt, self + 0xA8u);
    const u32 a1 = word(rt, self + 0xACu);
    put(rt, self, 0x08CCCF88u);
    put(rt, self + 0x38u, 0x08CCD174u);
    call(rt, ctx, 0x08BE5BC0u, {a0, a1, frame_base});
    const u32 member = word(rt, self + 0xA8u);
    if (member != 0u) call(rt, ctx, 0x08B35254u, {member});
    call(rt, ctx, 0x089D8D30u, {self});
}

// Vtable stores at 0 and +0x38; a call on the member at +0x130 and one on the member at +0x12C, each only when non-null; tail call with this.
void func_089930F8(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    {
        GuestFrame frame(ctx, 0x10u);
        const u32 first = word(rt, self + 0x130u);
        put(rt, self, 0x08CCC098u);
        put(rt, self + 0x38u, 0x08CCC2F0u);
        if (first != 0u) call(rt, ctx, 0x08A5B930u, {first});
        const u32 second = word(rt, self + 0x12Cu);
        if (second != 0u) call(rt, ctx, 0x08A5B930u, {second});
    }
    tail_call(ctx, 0x08A0DD40u, {self});
}

// Vtable stores at 0 and +0x38, four calls on the members at +0x160..+0x16C, tail call with this.
void func_0899E24C(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    {
        GuestFrame frame(ctx, 0x10u);
        put(rt, self, 0x08CCB5F8u);
        put(rt, self + 0x38u, 0x08CCB850u);
        call(rt, ctx, 0x08A5B9ECu, {self + 0x16Cu});
        call(rt, ctx, 0x08A5B9ECu, {self + 0x168u});
        call(rt, ctx, 0x08A5B9ECu, {self + 0x164u});
        call(rt, ctx, 0x08A5B9ECu, {self + 0x160u});
    }
    tail_call(ctx, 0x089A29E4u, {self});
}

// A virtual call on this (slot +0x1C8) when the flag byte at +0x8C is set: the count becomes result - count - 1.
// Then the call through slot +0x1D0 with this and the count; v0 = word 4 of its result.
void func_089DA284(Runtime &rt, AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x10u);
    const u32 self = ctx.gpr[4];
    u32 count = ctx.gpr[5];
    const u32 table = word(rt, self);
    const u32 final_fn = word(rt, table + 0x1D0u);
    if (rt.memory().load8(self + 0x8Cu) != 0u) {
        const u32 pre = word(rt, table + 0x1C8u);
        const u32 n = call(rt, ctx, pre, {self});
        count = n - count - 1u;
    }
    const u32 result = call(rt, ctx, final_fn, {self, count});
    ctx.gpr[2] = word(rt, result + 4u);
}

// Calls 08A69654 on the local slot, 08A74F00 on the slot copy, 08A7C5C8 on this, 08A5B9EC and 08A69D68 on the copy and the slot.
void func_08A7C8A4(Runtime &rt, AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x20u);
    const u32 self = ctx.gpr[4];
    const u32 extra = ctx.gpr[6];
    const u32 frame_base = ctx.gpr[29];
    const u32 buffer = frame_base + 4u;
    call(rt, ctx, 0x08A69654u, {frame_base});
    call(rt, ctx, 0x08A74F00u, {buffer, frame_base, extra});
    call(rt, ctx, 0x08A7C5C8u, {self, buffer});
    call(rt, ctx, 0x08A5B9ECu, {buffer});
    call(rt, ctx, 0x08A69D68u, {frame_base});
}

// Copy of this from a source object (a1) unless they are the same: a call, a member copy, and the flag byte at +0x20 cleared.
void func_08A9A6A8(Runtime &rt, AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x10u);
    const u32 self = ctx.gpr[4];
    const u32 source = ctx.gpr[5];
    if (self != source) {
        call(rt, ctx, 0x08A781D4u, {self, source});
        if (self + 0x14u != source + 0x14u) call(rt, ctx, 0x08C2F130u, {self + 0x14u, source + 0x14u});
        rt.memory().store8(self + 0x20u, static_cast<std::uint8_t>(0u));
    }
    ctx.gpr[2] = self;
}

// After a call, v0 = 0x8000; a non-null this walks 0x800 steps down from this + 0x8000 - 0x10: a call at +0xC and one at +8 per step.
void func_08AADA3C(Runtime &rt, AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x10u);
    const u32 self = ctx.gpr[4];
    call(rt, ctx, 0x08AAD7A0u, {self, ctx.gpr[5]});
    ctx.gpr[2] = 0x8000u;
    if (self != 0u) {
        u32 p = self + 0x8000u - 0x10u;
        u32 remaining = 0x800u;
        do {
            call(rt, ctx, 0x08A5B9ECu, {p + 0xCu});
            remaining -= 1u;
            call(rt, ctx, 0x08A69D68u, {p + 0x8u});
            p -= 0x10u;
        } while (remaining != 0u);
    }
}

}  // namespace
}  // namespace new_batch_main_3453_p3
}  // namespace gt::game

#define NEW3(address, name, kind) GT_DECOMP(address, gt::game::new_batch_main_3453_p3::name, gt::ReturnKind::kind)
NEW3(0x088180FCu, func_088180FC, Word);
NEW3(0x089B608Cu, func_089B608C, Word);
NEW3(0x089EE0D4u, func_089EE0D4, Word);
NEW3(0x08A39078u, func_08A39078, Word);
NEW3(0x08A83084u, func_08A83084, Word);
NEW3(0x0887E6F0u, func_0887E6F0, Word);
NEW3(0x08A3DB0Cu, func_08A3DB0C, Word);
NEW3(0x08AD075Cu, func_08AD075C, Word);
NEW3(0x08B223ACu, func_08B223AC, Word);
NEW3(0x08967324u, func_08967324, Word);
NEW3(0x08974F00u, func_08974F00, Word);
NEW3(0x089930F8u, func_089930F8, Word);
NEW3(0x0899E24Cu, func_0899E24C, Word);
NEW3(0x089DA284u, func_089DA284, Word);
NEW3(0x08A7C8A4u, func_08A7C8A4, Word);
NEW3(0x08A9A6A8u, func_08A9A6A8, Word);
NEW3(0x08AADA3Cu, func_08AADA3C, Word);
