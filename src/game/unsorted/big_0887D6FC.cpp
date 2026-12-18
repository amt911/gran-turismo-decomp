// 0x0887D6FC: decompiled by hand from tools.disasm, repaired against the asm (see the function comment).
#include "decomp_registry.hpp"
#include "gt/game/hot_common.hpp"
#include "guest_call.hpp"

#include <bit>
#include <cmath>
#include <cstdint>
#include <initializer_list>

namespace gt::game {
namespace big_0887D6FC {
namespace {

using namespace gt::game::hot;
using psprecomp::AllegrexContext;
using psprecomp::Runtime;
using u32 = std::uint32_t;
using s32 = std::int32_t;

inline s32 signed_of(u32 value) { return static_cast<s32>(value); }
inline void put8(Runtime &rt, u32 address, u32 value) { rt.memory().store8(address, static_cast<std::uint8_t>(value)); }
inline void put16(Runtime &rt, u32 address, u32 value) { rt.memory().store16(address, static_cast<std::uint16_t>(value)); }
inline float f32(u32 bits) { return std::bit_cast<float>(bits); }

// A guest call with its argument registers (a0-a3, t0-t3) set as the original sets them before the jal, and
// v0 / v1 / f0 left in the context as the callee leaves them.
u32 call(Runtime &rt, AllegrexContext &ctx, u32 target, std::initializer_list<u32> arguments = {}) {
    unsigned reg = 4u;
    for (const u32 argument : arguments) {
        if (reg <= 11u) ctx.gpr[reg++] = argument;
    }
    const GuestResult result = call_guest(rt, ctx, target, arguments, {});
    ctx.gpr[2] = result.v0;
    ctx.gpr[3] = result.v1;
    ctx.fpr[0] = result.f0;
    return result.v0;
}
// The same with float arguments in $f12-$f19 and a float result in $f0.
u32 call_float(Runtime &rt, AllegrexContext &ctx, u32 target, std::initializer_list<u32> arguments,
               std::initializer_list<float> float_arguments) {
    unsigned reg = 4u;
    for (const u32 argument : arguments) {
        if (reg <= 11u) ctx.gpr[reg++] = argument;
    }
    unsigned freg = 12u;
    for (const float argument : float_arguments) {
        if (freg <= 19u) ctx.fpr[freg++] = argument;
    }
    const GuestResult result = call_guest(rt, ctx, target, arguments, float_arguments);
    ctx.gpr[2] = result.v0;
    ctx.gpr[3] = result.v1;
    ctx.fpr[0] = result.f0;
    return result.v0;
}
// A `lw v0, slot(vtable); jalr v0` call: the callee starts with v0 = its own address (an empty virtual
// returns its target, not the caller's previous v0).
u32 call_slot(Runtime &rt, AllegrexContext &ctx, u32 target, std::initializer_list<u32> arguments) {
    ctx.gpr[2] = target;
    return call(rt, ctx, target, arguments);
}
// The word at `offset` of the object's vtable (the word at object[0]).
u32 slot_of(Runtime &rt, u32 object, u32 offset) { return word(rt, word(rt, object) + offset); }

// s0-s7 and ra are callee-saved: the original saves and restores them.
struct SavedRegisters {
    AllegrexContext &ctx;
    u32 saved[9];
    explicit SavedRegisters(AllegrexContext &c) : ctx(c) {
        for (unsigned i = 0u; i < 8u; ++i) saved[i] = c.gpr[16u + i];
        saved[8] = c.gpr[31];
    }
    ~SavedRegisters() {
        for (unsigned i = 0u; i < 8u; ++i) ctx.gpr[16u + i] = saved[i];
        ctx.gpr[31] = saved[8];
    }
};

// 0x0887D6FC (a0 = object): first counts a1 = 0..func_0886B2E0(a0[0x60]) - 1 and runs func_0886A9E0(
// func_0886BC5C(a0[0x60], i), a0[0x50]) for each (the index is the second argument of the first call; the
// count is re-read on every pass). Then it walks the container a0[0x50] by index (its virtual slot 0xC is
// the count): an element whose virtual slot 0x18 answers 0 is skipped, otherwise the element is matched by
// func_08B7B8C4 against the seven words copied from D_08C8984C (+0x18 down to +0) using the element's
// virtual slots 0x10 and 0x14. The index of the match decides what is built from func_08B62344(0x7C or
// 0x78) and the element's a0[0x60], and the result is released with func_0886ADEC(cell, 1); a match on 1 or
// 3 also runs func_0886A9A0(cell, 3), func_08BA415C, func_08884720 and writes 0x90 at +0xC of the answer.
// No match falls through. v0 is the last call's result (the container's slot-0xC count on exit).
void func_0887D6FC(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    GuestFrame frame(ctx, 0x50u);
    SavedRegisters saved(ctx);
    for (u32 i = 0u; signed_of(i) < signed_of(call(rt, ctx, 0x0886B2E0u, {word(rt, self + 0x60u)})); ++i) {
        const u32 node = call(rt, ctx, 0x0886BC5Cu, {word(rt, self + 0x60u), i});
        (void)call(rt, ctx, 0x0886A9E0u, {node, word(rt, self + 0x50u)});
    }
    // The seven words of D_08C8984C (each +0 is a match key tested from +0x18 down to +0).
    for (u32 i = 0u; i < 7u; ++i) put(rt, frame.at(4u * i), word(rt, 0x08C8984Cu + 4u * i));
    for (u32 index = 0u;;) {
        const u32 container = word(rt, self + 0x50u);
        if (signed_of(index) >= signed_of(call_slot(rt, ctx, slot_of(rt, container, 0xCu), {container}))) {
            ctx.gpr[2] = 0u;  // the loop test's `slt v0, s5, v0` left false
            break;
        }
        const u32 tested = word(rt, self + 0x50u);  // the delay slot of the loop branch loads it again after the count call
        if (call_slot(rt, ctx, slot_of(rt, tested, 0x18u), {tested, index}) == 0u) {
            ++index;
            continue;
        }
        const u32 element = word(rt, self + 0x50u);
        const u32 first = call_slot(rt, ctx, slot_of(rt, element, 0x10u), {element, index});
        const u32 second_owner = word(rt, self + 0x50u);
        const u32 second = call_slot(rt, ctx, slot_of(rt, second_owner, 0x14u), {second_owner, index});
        s32 matched = 6;
        u32 offset = 0x18u;
        bool found = false;
        for (;;) {
            const u32 key = word(rt, frame.at(offset));
            offset -= 4u;
            if (call(rt, ctx, 0x08B7B8C4u, {key, first}) == 0u) {
                found = true;
                break;
            }
            --matched;
            if (matched == -1) break;
        }
        if (!found) {
            ++index;
            continue;
        }
        if (matched == 5 || matched == 6) {
            const u32 size = word(rt, self + 0x60u);  // read before the cell is made, as the original does
            const u32 cell = call(rt, ctx, 0x08B62344u, {0x78u});
            if (matched == 5) {
                (void)call(rt, ctx, 0x0887E750u, {cell, second, size});
            } else {
                (void)call(rt, ctx, 0x0887E4F0u, {cell, second, size});
            }
            (void)call(rt, ctx, 0x0886ADECu, {cell, 1u});
            ++index;
            continue;
        }
        if (matched == 1 || matched == 3) {
            const u32 size = word(rt, self + 0x60u);
            const u32 cell = call(rt, ctx, 0x08B62344u, {0x7Cu});
            if (matched == 1) {
                (void)call(rt, ctx, 0x0887FFBCu, {cell, second, size});
            } else {
                (void)call(rt, ctx, 0x0887F4FCu, {cell, second, size});
            }
            const u32 queue = call(rt, ctx, 0x0886A9A0u, {cell, 3u});
            const u32 entry = call(rt, ctx, 0x08BA415Cu, {queue});
            if (entry != 0u) {
                (void)call(rt, ctx, 0x08884720u, {entry});
                put(rt, entry + 0xCu, 0x90u);
            }
            (void)call(rt, ctx, 0x0886ADECu, {cell, 1u});
            ++index;
            continue;
        }
        ++index;
    }
}

} // namespace
} // namespace big_0887D6FC
} // namespace gt::game

GT_DECOMP(0x0887D6FCu, gt::game::big_0887D6FC::func_0887D6FC, gt::ReturnKind::Word);
