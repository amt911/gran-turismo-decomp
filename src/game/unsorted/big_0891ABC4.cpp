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


// ----------------------------------------------------------------------------------------------------------------------------------------------------
// 0x0891ABC4 (a0 = self, a1 = other): the steering update. The float holder at self+0x1F8 answers three values (0x0891A698,
// 0x0891A874, 0x0891A864). With the kind word at self+0x1FC equal to 1, 3 or 4 the controller from 0x089260F4(self) is asked for
// three floats (its virtual word 0x30 with 0 / 4 / 8) and seven indices (word 0x28 with 0x19, 0x1A, 1, 2, 3, 4, 8): the byte at
// holder+0x29 picks -2.0 / 0.7 or -0.2 / 0.2 for the two accumulators, indices 1 / 2 / 3 / 4 add +-1, 0x19 / 0x1A pass an
// accumulator through 0x08B66684, index 8 flips the byte at holder+0x29, the third float scaled by 0x3C8EFA35 (degrees to radians)
// joins the third accumulator, and the first goes to float(self+0x200). Kind 2 skips all that. Any other kind takes the other
// branch: the float at self+0x200 is fed to 0x088D2BC8(word(other+0x61C)) and stored back, 0x088DA460(other) half of it is the
// step the first accumulator moves by (subtracting while the stored value is under half a step), then it relaxes toward the stored
// value by the factor at self+0x204. Both branches end with 0x0891A6A0(holder, f21, f22) / 0x0891A87C(holder, f23) and
// 0x0891A884(holder, f12, f13, f14) with the constants kind 3 and 4 pick (0 otherwise), other stored at holder+8,
// 0x0892632C(holder, self+0x10), and 0x08B4A774(self+0x1E4, self+0x10, sp) with a {0, 0, 0, 1.0} record; v0 is that last call's.
void func_0891ABC4(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const std::uint32_t self = ctx.gpr[4];   // s1
    const std::uint32_t other = ctx.gpr[5];  // s6
    GuestFrame frame(ctx, 0x70u);
    std::uint32_t holder = word(rt, self + 0x1F8u);  // s0
    float first = call_setf(rt, ctx, 0x0891A698u, {holder}, {}).f0;   // f21
    float second = call_setf(rt, ctx, 0x0891A874u, {holder}, {}).f0;  // f22
    float third = call_setf(rt, ctx, 0x0891A864u, {holder}, {}).f0;   // f23
    const std::uint32_t kind = word(rt, self + 0x1FCu);
    if (kind == 1u || kind == 3u || kind == 4u) {
        const std::uint32_t controller = call_set(rt, ctx, 0x089260F4u, {self});  // s0
        const float scale0 = call_virtual_full(rt, ctx, controller, 0x30u, {controller, 0u}).f0;   // f24
        const float scale1 = call_virtual_full(rt, ctx, controller, 0x30u, {controller, 4u}).f0;   // f20
        const float scale2 = call_virtual_full(rt, ctx, controller, 0x30u, {controller, 8u}).f0;   // f25
        const std::uint32_t selector19 = call_virtual(rt, ctx, controller, 0x28u, {controller, 0x19u});
        const std::uint32_t selector1A = call_virtual(rt, ctx, controller, 0x28u, {controller, 0x1Au});
        const std::uint32_t add_first = call_virtual(rt, ctx, controller, 0x28u, {controller, 1u});  // s4
        const std::uint32_t sub_first = call_virtual(rt, ctx, controller, 0x28u, {controller, 2u});  // s5
        const std::uint32_t sub_second = call_virtual(rt, ctx, controller, 0x28u, {controller, 3u}); // s7
        const std::uint32_t add_second = call_virtual(rt, ctx, controller, 0x28u, {controller, 4u}); // s2
        const std::uint32_t flip = call_virtual(rt, ctx, controller, 0x28u, {controller, 8u});       // s3
        holder = word(rt, self + 0x1F8u);
        const std::uint32_t marker = byte_u(rt, holder + 0x29u);
        if (marker == 0u) {
            first += psp_mul(scale1, f32(0xC0000000u));  // -2.0
            second += psp_mul(scale0, f32(0x3F333333u)); // 0.7
        } else {
            first += psp_mul(scale1, f32(0xBE4CCCCDu));  // -0.2
            second += psp_mul(scale0, f32(0x3E4CCCCDu)); // 0.2
        }
        if (add_first != 0u) {
            first += 1.0f;
        } else if (sub_first != 0u) {
            first -= 1.0f;
        }
        if (add_second != 0u) {
            second += 1.0f;
        } else if (sub_second != 0u) {
            second -= 1.0f;
        }
        if (selector19 != 0u) first = call_setf(rt, ctx, 0x08B66684u, {}, {first}).f0;
        if (selector1A != 0u) second = call_setf(rt, ctx, 0x08B66684u, {}, {second}).f0;
        if (flip != 0u) {
            put8(rt, holder + 0x29u, marker ^ 1u);
            holder = word(rt, self + 0x1F8u);
        }
        third += psp_mul(scale2, f32(0x3C8EFA35u));  // 0.017453293, degrees to radians
        put_float(rt, self + 0x200u, first);
    } else if (kind != 2u) {
        const float converted = call_setf(rt, ctx, 0x088D2BC8u, {word(rt, other + 0x61Cu)}, {float_at(rt, self + 0x200u)}).f0;  // f20
        put_float(rt, self + 0x200u, converted);
        const float answer = call_setf(rt, ctx, 0x088DA460u, {other}, {}).f0;
        const float distance = std::fabs(converted - first);
        if (psp_mul(answer, 0.5f) < distance) {
            const float step = call_setf(rt, ctx, 0x088DA460u, {other}, {}).f0;
            // The range is asked for a third time and that answer is the one applied.
            const bool low = float_at(rt, self + 0x200u) < psp_mul(step, 0.5f);
            const float turn = call_setf(rt, ctx, 0x088DA460u, {other}, {}).f0;
            if (low)
                first -= turn;
            else
                first += turn;
        }
        const float base = float_at(rt, self + 0x200u);
        first += psp_mul(base - first, float_at(rt, self + 0x204u));
        holder = word(rt, self + 0x1F8u);
    }
    (void)call_setf(rt, ctx, 0x0891A6A0u, {holder}, {first, second});
    (void)call_setf(rt, ctx, 0x0891A87Cu, {word(rt, self + 0x1F8u)}, {third});
    const std::uint32_t final_kind = word(rt, self + 0x1FCu);
    if (final_kind == 3u) {
        (void)call_setf(rt, ctx, 0x0891A884u, {word(rt, self + 0x1F8u)}, {0.0f, f32(0x3DE147AEu), 0.0f});
    } else if (final_kind == 4u) {
        (void)call_setf(rt, ctx, 0x0891A884u, {word(rt, self + 0x1F8u)},
                        {f32(0xBA095D0Bu), f32(0x3E570A3Du), f32(0x39302928u)});
    } else {
        (void)call_setf(rt, ctx, 0x0891A884u, {word(rt, self + 0x1F8u)}, {0.0f, 0.0f, 0.0f});
    }
    const std::uint32_t target = word(rt, self + 0x1F8u);
    put(rt, target + 8u, other);
    (void)call_set(rt, ctx, 0x0892632Cu, {target, self + 0x10u});
    put_float(rt, frame.at(0xCu), 1.0f);
    put(rt, frame.at(0u), 0u);
    put(rt, frame.at(4u), 0u);
    put(rt, frame.at(8u), 0u);
    (void)call_set(rt, ctx, 0x08B4A774u, {self + 0x1E4u, self + 0x10u, frame.at(0u)});
}

} // namespace
} // namespace big_0891ABC4
} // namespace gt::game

#define BIG16(address, name, kind) GT_DECOMP(address, gt::game::big_0891ABC4::name, gt::ReturnKind::kind)
BIG16(0x0891ABC4u, func_0891ABC4, Word);
