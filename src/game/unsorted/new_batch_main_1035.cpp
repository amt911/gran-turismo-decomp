// New batch main 1035: hand-written drafts from `tools/disasm`, one function at a time. Delay slots are read as
// "before the call / branch"; `v0` is written wherever the asm leaves it (it is compared on every exit path) and the
// callee-saved registers are never touched, as the asm leaves them as it found them. Not verified yet.
#include "decomp_registry.hpp"
#include "gt/game/hot_common.hpp"
#include "guest_call.hpp"

#include <cstdint>
#include <initializer_list>

namespace gt::game {
namespace new_batch_main_1035 {
namespace {

using namespace gt::game::hot;
using psprecomp::AllegrexContext;
using psprecomp::Runtime;
using u32 = std::uint32_t;
using s32 = std::int32_t;

inline void take(AllegrexContext &ctx, const GuestResult &result) {
    ctx.gpr[2] = result.v0;
    ctx.gpr[3] = result.v1;
    ctx.fpr[0] = result.f0;
}
// A guest call that keeps v0 / v1 / f0: the caller sees the callee's answers.
inline GuestResult call_keep(Runtime &rt, AllegrexContext &ctx, u32 address, std::initializer_list<u32> arguments,
                             std::initializer_list<float> float_arguments) {
    const GuestResult result = call_guest(rt, ctx, address, arguments, float_arguments);
    take(ctx, result);
    return result;
}
// The argument registers are set like the original sets them before the `jal` (a0-a3, t0-t3 in order).
inline u32 call_set(Runtime &rt, AllegrexContext &ctx, u32 address, std::initializer_list<u32> arguments) {
    unsigned reg = 4u;
    for (const u32 argument : arguments) {
        if (reg <= 11u) ctx.gpr[reg++] = argument;
    }
    return call_keep(rt, ctx, address, arguments, {}).v0;
}
// A virtual call `object->slot(...)`: `lw v1, 0(object); lw v0, slot(v1); jalr v0`.
inline u32 call_virtual_at(Runtime &rt, AllegrexContext &ctx, u32 object, u32 slot,
                           std::initializer_list<u32> arguments) {
    ctx.gpr[3] = word(rt, object);
    ctx.gpr[2] = word(rt, ctx.gpr[3] + slot);
    return call_set(rt, ctx, ctx.gpr[2], arguments);
}

// The shared-pointer counts of the 0x08Bxxxxx library: `ll/sc` steps on guest words (single-threaded here). A release
// drops the use count (+4); at zero the object's slot 8 runs, then the weak count (+8) drops and at zero its slot 0xC.
inline void count_up(Runtime &rt, u32 control) { put(rt, control + 4u, word(rt, control + 4u) + 1u); }
inline void release_control(Runtime &rt, AllegrexContext &ctx, u32 control) {
    if (control == 0u) return;
    const u32 uses = word(rt, control + 4u);
    put(rt, control + 4u, uses - 1u);
    if (uses != 1u) return;
    (void)call_virtual_at(rt, ctx, control, 8u, {control});
    const u32 weak = word(rt, control + 8u);
    put(rt, control + 8u, weak - 1u);
    if (weak != 1u) return;
    (void)call_virtual_at(rt, ctx, control, 0xCu, {control});
}
// `slot`'s control word takes `control`: counted up first, the old one released, then stored.
inline void assign_control(Runtime &rt, AllegrexContext &ctx, u32 slot, u32 control) {
    if (control == word(rt, slot)) return;
    if (control != 0u) count_up(rt, control);
    release_control(rt, ctx, word(rt, slot));
    put(rt, slot, control);
}

// func_08BD4A8C(request): a request's sending step (state +4: 0 starts it with func_08AC04B4 and becomes 0xFA; 0xFA
// waits until the transfer (+8)->+0xA8 is done, then hands self->+0x7C (the size at +0xB8 of the transfer) and the
// buffer pair built from the store func_089624EC(self->+0x38) to self->+0x80, moves the state to 0x107 through
// func_08AC0448; 0x107 finishes through func_08AF771C / func_08AF7B0C and moves self->+0x84 into the holder
// func_08AF7B0C's object at +0x13C / +0x140). The frame's own pair (func_08BD3C3C at sp+8) is released on every exit.

inline s32 signed_of(u32 value) { return static_cast<s32>(value); }
inline void put8(Runtime &rt, u32 address, u32 value) { rt.memory().store8(address, static_cast<std::uint8_t>(value)); }
inline u32 call_virtual_atf(Runtime &rt, AllegrexContext &ctx, u32 object, u32 slot, std::initializer_list<u32> arguments,
                            std::initializer_list<float> floats) {
    ctx.gpr[3] = word(rt, object);
    ctx.gpr[2] = word(rt, ctx.gpr[3] + slot);
    unsigned reg = 4u;
    for (const u32 argument : arguments) {
        if (reg <= 11u) ctx.gpr[reg++] = argument;
    }
    return call_keep(rt, ctx, ctx.gpr[2], arguments, floats).v0;
}

inline u32 swap_bytes(u32 value) {
    return (value >> 24) | ((value >> 8) & 0xFF00u) | ((value << 8) & 0xFF0000u) | (value << 24);
}
inline void put16(Runtime &rt, u32 address, u32 value) {
    rt.memory().store16(address, static_cast<std::uint16_t>(value));
}
// The Allegrex div's quotient: -1 (numerator >= 0) or 1 when dividing by zero, 0x80000000 for 0x80000000 / -1.
inline s32 allegrex_div(s32 numerator, s32 denominator) {
    if (denominator == 0) return numerator >= 0 ? -1 : 1;
    if (numerator == INT32_MIN && denominator == -1) return INT32_MIN;
    return numerator / denominator;
}

// func_0888F558(request, session, ...): builds a 0x178-byte header and a table of 0x20-byte entries in the block at
// *request (the pair counts come from func_08AC0448's helpers: func_089624F4 and friends below). Every offset stored in
// the block is `pointer - block` byte-swapped, hence the `wsbw` pairs; the two closing loops write the tail entries.

} // namespace
} // namespace new_batch_main_1035
} // namespace gt::game

#define NEWMAIN1035(address, name, kind) GT_DECOMP(address, gt::game::new_batch_main_1035::name, gt::ReturnKind::kind)
