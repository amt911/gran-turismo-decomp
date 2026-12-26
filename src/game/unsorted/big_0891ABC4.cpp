// Fuzz-found draft, checked against the asm and verified by synthetic cases (hand-built pad object, config/synth_corpus/0891ABC4.txt).
#include "decomp_registry.hpp"
#include "gt/game/hot_common.hpp"
#include "guest_call.hpp"
#include <bit>
#include <cmath>
#include <cstdint>

namespace gt::game {
namespace big_0891ABC4 {
namespace {

using namespace gt::game::hot;
using psprecomp::AllegrexContext;
using psprecomp::Runtime;
using u32 = std::uint32_t;
using s32 = std::int32_t;

using namespace gt::game::hot;

inline void take(psprecomp::AllegrexContext &ctx, const GuestResult &result) {
    ctx.gpr[2] = result.v0;
    ctx.gpr[3] = result.v1;
    ctx.fpr[0] = result.f0;
}
// A guest call whose results stay in the registers like the original's: v0 / v1 / f0 of the callee are what the next instruction
// sees, and a callee that sets no v0 hands the previous one on to the code after it.
inline GuestResult call_keep(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx, std::uint32_t address,
                             std::initializer_list<std::uint32_t> arguments, std::initializer_list<float> float_arguments) {
    const GuestResult result = call_guest(rt, ctx, address, arguments, float_arguments);
    take(ctx, result);
    return result;
}
inline std::uint32_t call_keep(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx, std::uint32_t address,
                               std::initializer_list<std::uint32_t> arguments) {
    return call_keep(rt, ctx, address, arguments, {}).v0;
}
// A guest call with the argument registers set like the original sets them before the jal (a0-a3, t0-t3 in order).
inline std::uint32_t call_set(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx, std::uint32_t address,
                              std::initializer_list<std::uint32_t> arguments) {
    unsigned reg = 4u;
    for (const std::uint32_t argument : arguments) {
        if (reg <= 11u) ctx.gpr[reg++] = argument;
    }
    return call_keep(rt, ctx, address, arguments);
}
// The same with float registers too (f12-f15), for the callees that take floats.
inline GuestResult call_setf(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx, std::uint32_t address,
                             std::initializer_list<std::uint32_t> arguments, std::initializer_list<float> float_arguments) {
    unsigned reg = 4u;
    for (const std::uint32_t argument : arguments) {
        if (reg <= 11u) ctx.gpr[reg++] = argument;
    }
    unsigned freg = 12u;
    for (const float argument : float_arguments) {
        if (freg <= 15u) ctx.fpr[freg++] = argument;
    }
    return call_keep(rt, ctx, address, arguments, float_arguments);
}
// The virtual call the way the compiler issues it: v1 = the object's vtable (object[0]), v0 = the slot's function, then jalr v0.
inline GuestResult call_virtual_full(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx, std::uint32_t object,
                                     std::uint32_t offset, std::initializer_list<std::uint32_t> arguments) {
    const std::uint32_t table = word(rt, object);
    const std::uint32_t function = word(rt, table + offset);
    ctx.gpr[3] = table;
    ctx.gpr[2] = function;
    unsigned reg = 4u;
    for (const std::uint32_t argument : arguments) {
        if (reg <= 11u) ctx.gpr[reg++] = argument;
    }
    return call_keep(rt, ctx, function, arguments, {});
}
inline std::uint32_t call_virtual(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx, std::uint32_t object,
                                  std::uint32_t offset, std::initializer_list<std::uint32_t> arguments) {
    return call_virtual_full(rt, ctx, object, offset, arguments).v0;
}

inline std::uint32_t byte_u(psprecomp::Runtime &rt, std::uint32_t address) { return rt.memory().load8(address); }
inline std::uint32_t half_u(psprecomp::Runtime &rt, std::uint32_t address) { return rt.memory().load16(address); }
inline void put8(psprecomp::Runtime &rt, std::uint32_t address, std::uint32_t value) {
    rt.memory().store8(address, static_cast<std::uint8_t>(value));
}
inline void put16(psprecomp::Runtime &rt, std::uint32_t address, std::uint32_t value) {
    rt.memory().store16(address, static_cast<std::uint16_t>(value));
}
// `lb` / `lbu` / `lhu` and the `sra` / `sltu` the original uses: signed where the asm is signed.
inline std::int32_t signed_byte(psprecomp::Runtime &rt, std::uint32_t address) {
    return static_cast<std::int8_t>(rt.memory().load8(address));
}
inline std::uint32_t shift_right_arithmetic(std::uint32_t difference, unsigned bits) {
    return static_cast<std::uint32_t>(static_cast<std::int32_t>(difference) >> bits);
}
inline float f32(std::uint32_t bits) { return std::bit_cast<float>(bits); }
inline std::uint32_t bits_of(float value) { return std::bit_cast<std::uint32_t>(value); }

// The reference-count steps of the shared-object holder: `ll/sc` on a word of guest memory (single-threaded here, the host never
// preempts inside one). The decrement leaves a0 = the old value, v1 = the word's address and v0 = 1 (the successful `sc`, then
// `addiu v0, zero, 1` in the delay slot); true when the old value was 1 (the count reached zero).
inline bool count_down(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx, std::uint32_t address) {
    const std::uint32_t old = word(rt, address);
    put(rt, address, old - 1u);
    ctx.gpr[3] = address;
    ctx.gpr[4] = old;
    ctx.gpr[2] = 1u;
    return old == 1u;
}
// The release the original repeats: the strong counter at +4 down; when it was 1 the vtable word at +8 runs with the object, then
// the weak counter at +8 down; when that was 1 the vtable word at +0xC runs. A null object does nothing.
inline void release_counted(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx, std::uint32_t object) {
    if (object == 0u) return;
    if (!count_down(rt, ctx, object + 4u)) return;
    (void)call_virtual(rt, ctx, object, 8u, {object});
    if (!count_down(rt, ctx, object + 8u)) return;
    (void)call_virtual(rt, ctx, object, 0xCu, {object});
}

// ----------------------------------------------------------------------------------------------------------------------------------------------------
// 0x088C22C8 (a0 = self): the per-frame state update. 0x088BCA5C(self) runs first; the state block at self+0x24 has a mode byte at


} // namespace
} // namespace big_0891ABC4
} // namespace gt::game

#define BIG16(address, name, kind) GT_DECOMP(address, gt::game::big_0891ABC4::name, gt::ReturnKind::kind)
