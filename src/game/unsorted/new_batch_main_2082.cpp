// Main-session batch 2082 (src/game/unsorted/new_batch_main_2082.cpp): structured C from tools.disasm, drafted, unverified.
// Families: the guarded singleton-slot initialisers (base ctor, vtable, owned block, one-time guard at a global), the
// get-or-create singletons, and a handful of one-off constructors and refcount helpers.
// Skipped (not drafted): 0x08AE16EC (dynamic stack alloca), 0x08B40F28 (indirect loop, v1 clobbered by the callee),
// 0x089A8F34 (s0 not restored on one exit), 0x0885EAFC (a0 read after a call), 0x08AE1498 (large float frame).
#include "decomp_registry.hpp"
#include "gt/game/hot_common.hpp"
#include "guest_call.hpp"

#include <cstdint>
#include <initializer_list>

namespace gt::game {
namespace new_batch_main_2082 {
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

// Saves the caller's callee-saved registers selected by `mask` (bit n = s_n) and restores them on scope exit.
class SavedRegisters {
public:
    SavedRegisters(AllegrexContext &ctx, u32 mask) : ctx_(ctx), mask_(mask) {
        for (unsigned i = 0u; i < 8u; ++i) saved_[i] = ctx.gpr[16u + i];
    }
    ~SavedRegisters() {
        for (unsigned i = 0u; i < 8u; ++i)
            if (mask_ & (1u << i)) ctx_.gpr[16u + i] = saved_[i];
    }
    SavedRegisters(const SavedRegisters &) = delete;
    SavedRegisters &operator=(const SavedRegisters &) = delete;

private:
    AllegrexContext &ctx_;
    u32 mask_;
    u32 saved_[8];
};

// The one-time guard: a byte at `guard` (signed, lb) says the slot is set up; otherwise the guard is acquired (0x08B6441C),
// the slot gets its vtable and the guard is released (0x08B64494). `hi` is the lui half v0 keeps when nothing is acquired.
struct GuardedInit {
    u32 base;           // base constructor called with self (0 = none)
    u32 vtable;         // word stored at self
    u32 size;           // allocation size (a0 of the allocator)
    u32 inner;          // call on the block (or block + inner_adjust)
    u32 inner_adjust;
    u32 block_offset;   // the block is stored at self + block_offset, the slot at block_offset + 4
    u32 guard;
    u32 slot;
    u32 slot_vtable;
    bool zero_second;   // self + 4 is cleared before the allocation
};

void guarded_init(Runtime &rt, AllegrexContext &ctx, const GuardedInit &spec) {
    const u32 self = ctx.gpr[4];
    SavedRegisters saved(ctx, 7u);  // s0, s1, s2
    GuestFrame frame(ctx, 0x10u);
    if (spec.base != 0u) call(rt, ctx, spec.base, {self});
    put(rt, self, spec.vtable);
    if (spec.zero_second) put(rt, self + 4u, 0u);
    const u32 block = call(rt, ctx, 0x08B62344u, {spec.size});
    call(rt, ctx, spec.inner, {block + spec.inner_adjust});
    put(rt, self + spec.block_offset, block);
    if (static_cast<std::int8_t>(rt.memory().load8(spec.guard)) != 0) {
        ctx.gpr[2] = spec.slot & 0xFFFF0000u;  // lui half of the slot address, left in v0
    } else if (call(rt, ctx, 0x08B6441Cu, {spec.guard}) != 0u) {
        ctx.gpr[2] = spec.slot_vtable;         // lui + addiu leave the vtable in v0
        put(rt, spec.slot, spec.slot_vtable);
        call(rt, ctx, 0x08B64494u, {spec.guard});
    }
    put(rt, self + spec.block_offset + 4u, spec.slot);
}

// Get-or-create singleton: when the slot at `slot` is empty, a block is allocated, built by `inner`, stored, registered
// (0x08A5BA28), created through 0x08A9DD14 into a local; a null result asserts `assertion`; 0x08A9BACC finishes it with
// `argument`. Then the slot's value goes to 0x08A76AB4 with the caller's object.
struct SingletonSpec {
    u32 slot;
    u32 size;
    u32 inner;
    u32 assertion;
    u32 argument;
};

void singleton_join(Runtime &rt, AllegrexContext &ctx, const SingletonSpec &spec) {
    const u32 self = ctx.gpr[4];
    SavedRegisters saved(ctx, 7u);  // s0, s1, s2
    GuestFrame frame(ctx, 0x20u);
    if (word(rt, spec.slot) == 0u) {
        const u32 block = call(rt, ctx, 0x08A5BC20u, {spec.size, 4u});
        call(rt, ctx, spec.inner, {block});
        put(rt, spec.slot, block);
        call(rt, ctx, 0x08A5BA28u, {block});
        call(rt, ctx, 0x08A9DD14u, {frame.at(0u)});
        const u32 created = word(rt, frame.at(0u));
        if (created == 0u) call(rt, ctx, 0x08A5BB7Cu, {spec.assertion});
        call(rt, ctx, 0x08A9BACCu, {created, spec.argument});
        call(rt, ctx, 0x08A5B9ECu, {frame.at(0u)});
    }
    put(rt, frame.at(4u), word(rt, spec.slot));
    call(rt, ctx, 0x08A76AB4u, {self, frame.at(4u)});
}

}  // namespace

// 0x08AB4950: a key record filled by 0x08B85EB8, a 0x28-byte block built by 0x08AB481C, the object's first word compared
// with 0x08D74FD0; the release through 0x08B8542C runs when 0x08B60804 does not answer positive.

// 0x0886A3A4 (a0 = self, a1 = other pointer pair): the held reference of other is taken on the 0x4238 member, the call
// 0x0886BB40 takes it over, and the old word is released (the vtable's +8, then +0xC when its count also drops).

// 0x08A99AB4 (a0 = self, a1 = other): self's vtable 0x08CB7108, then the byte range of other's [+0x14, +0x18) is copied into
// a block from 0x08A5BC20 (size rounded down to 4) and 0x08C2DC4C(source, end, block, sp) runs; the flag at +0x20 is cleared.

// Registration: one entry per address.
#define NEW2082(address, name, kind) GT_DECOMP(address, gt::game::new_batch_main_2082::name, gt::ReturnKind::kind)

}  // namespace
}  // namespace gt::game
