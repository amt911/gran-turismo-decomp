// New batch main-3460 (draft for the formal proof, tools.equiv). Structured C from tools.disasm.
// Functions: 08A0A12C, 08B01A9C, 08A94758, 08B21F48, 08A9C014, 08A9BE40, and seven function-local
// singletons (08893990, 08AC4260, 088AB2F0, 08865DB8, 08ACB604, 08912EA4, 08910F04): each allocates its
// object, runs its initialiser, stores it, then runs a guard byte (static-init style) before filling the slot.
// Every path of the asm is kept, including the early returns; v0/v1 are set as the asm leaves them.
#include "decomp_registry.hpp"
#include "gt/game/hot_common.hpp"
#include "guest_call.hpp"

#include <cstdint>
#include <initializer_list>

namespace gt::game {
namespace new_batch_main_3460_p3 {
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
s32 signed_byte(Runtime &rt, u32 a) { return static_cast<std::int8_t>(rt.memory().load8(a)); }
s32 signed_half(Runtime &rt, u32 a) { return static_cast<std::int16_t>(rt.memory().load16(a)); }
void put16(Runtime &rt, u32 address, u32 value) { rt.memory().store16(address, static_cast<std::uint16_t>(value)); }

// 08A0A12C: four sub-objects; the first two calls are guarded by equality, the third path returns or tail-calls.
void func_08A0A12C(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    const u32 a1 = ctx.gpr[5];
    const u32 a2 = ctx.gpr[6];
    const u32 a3 = ctx.gpr[7];
    {
        GuestFrame frame(ctx, 0x10u);
        if (self + 0xE8u != a1) {
            call(rt, ctx, 0x08BEF574u, {self + 0xE8u, a1});
        }
        if (self + 0xF4u != a2) {
            call(rt, ctx, 0x08BEF574u, {self + 0xF4u, a2});
        }
        if (self + 0x100u == a3) {
            ctx.gpr[2] = self + 0x100u;
            return;
        }
    }
    tail_call(ctx, 0x08C12E58u, {self + 0x100u, a3});
}

// 08B01A9C: a lookup; when it answers nothing, a second lookup and a store of the half-word fields of the record.
void func_08B01A9C(Runtime &rt, AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x10u);
    const u32 self = ctx.gpr[4];
    const u32 key = ctx.gpr[5];
    const u32 index = ctx.gpr[6];
    u32 record = call(rt, ctx, 0x08B01804u, {self, key, index});
    if (record == 0u) {
        record = call(rt, ctx, 0x08B01934u, {self, key, index});
        if (record != 0u) {
            const u32 base = word(rt, self) + ((key << 8u) - (key << 4u));
            put16(rt, record + 6u, static_cast<u32>(signed_half(rt, base + 0xECu)));
            const s32 delta = static_cast<s32>(record - word(rt, self + 0x44u));
            put16(rt, base + 0xECu, static_cast<u32>(delta >> 3));
        }
    }
    ctx.gpr[2] = record;
}

// 08A94758: copies the bound pair of `other` into `self`; returns self (no copy when they are the same object).

// 08B21F48: two lookups through the same helper; returns the bits both pointers keep (two-word result, v0/v1).
void func_08B21F48(Runtime &rt, AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x20u);
    const u32 self = ctx.gpr[4];
    const u32 a1 = ctx.gpr[5];
    u32 keep_low = 0u;
    u32 keep_high = 0u;
    const u32 owner = word(rt, self + 0x60u);
    const u32 record = word(rt, owner + 0xF4u);
    if ((rt.memory().load16(record + 2u) & 1u) != 0u) {
        const auto first = call_guest(rt, ctx, 0x08B2152Cu, {record}, {});
        const u32 first_low = first.v0;
        const u32 first_high = first.v1;
        const u32 other = word(rt, word(rt, self + 0x5Cu) + 0xF4u);
        const auto second = call_guest(rt, ctx, 0x08B2152Cu, {other, a1}, {});
        keep_low = first_low & (first_low ^ second.v0);
        keep_high = first_high & (first_high ^ second.v1);
    }
    ctx.gpr[2] = keep_low;
    ctx.gpr[3] = keep_high;
}

// 08A9C014 / 08A9BE40: a sub-object's method table; calls slot `index` of the table at `field` (virtual call), then a
// cleanup. A null slot goes through the assert-like helper at 0x08A5BB7C (its answer is not used, as in the asm).
void dispatch_slot(Runtime &rt, AllegrexContext &ctx, u32 field) {
    const u32 self = ctx.gpr[4];
    const u32 obj = ctx.gpr[5];
    const u32 index = ctx.gpr[6];
    const u32 sub = obj + 0x4Cu;
    call(rt, ctx, 0x08B344E0u, {sub});
    const u32 entry = word(rt, word(rt, obj + field) + 0x14u) + (index << 2u);
    u32 object = word(rt, entry);
    if (object == 0u) {
        call(rt, ctx, 0x08A5BB7Cu, {0x08CB2568u});
    }
    const u32 vtable = word(rt, object);
    call_indirect(rt, ctx, word(rt, vtable + 0xCu), {self, object});
    call(rt, ctx, 0x08B3457Cu, {sub});
    ctx.gpr[2] = self;
}

void func_08A9C014(Runtime &rt, AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x20u);
    dispatch_slot(rt, ctx, 0x74u);
}

void func_08A9BE40(Runtime &rt, AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x20u);
    dispatch_slot(rt, ctx, 0x78u);
}

// Function-local singleton: the object is allocated and initialised, then stored at `self`; a guard byte decides
// whether the vtable slot is filled (once) and the guard released. `self + 4` receives the slot address.
// v0 is the last value the asm leaves: 0x000A0000 when the guard is already set, else the guard call's answer.
void guarded_singleton(Runtime &rt, AllegrexContext &ctx, u32 self, u32 size, u32 init, u32 guard, u32 slot,
                       u32 vtable) {
    const u32 obj = call(rt, ctx, 0x08B62344u, {size});
    call(rt, ctx, init, {obj});
    put(rt, self, obj);
    ctx.gpr[2] = 0x000A0000u;
    if (signed_byte(rt, guard) == 0) {
        ctx.gpr[2] = call(rt, ctx, 0x08B6441Cu, {guard});
        if (ctx.gpr[2] != 0u) {
            put(rt, slot, vtable);
            ctx.gpr[2] = call(rt, ctx, 0x08B64494u, {guard});
        }
    }
    put(rt, self + 4u, slot);
}








} // namespace
} // namespace new_batch_main_3460_p3
} // namespace gt::game

#define NEWM(address, name, kind) GT_DECOMP(address, gt::game::new_batch_main_3460_p3::name, gt::ReturnKind::kind)
NEWM(0x08A0A12Cu, func_08A0A12C, Word);
NEWM(0x08B01A9Cu, func_08B01A9C, Word);
NEWM(0x08B21F48u, func_08B21F48, Word);
NEWM(0x08A9C014u, func_08A9C014, Word);
NEWM(0x08A9BE40u, func_08A9BE40, Word);
