// 0x089C2554: from the equivalence fuzzer's draft, re-read against the asm and verified with synthetic cases (see the commit).
#include "decomp_registry.hpp"
#include "gt/game/hot_common.hpp"
#include "guest_call.hpp"

#include <bit>
#include <cmath>
#include <cstdint>
#include <initializer_list>

namespace gt::game {
namespace big_089C2554 {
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
// A guest call whose result stays in the registers like the original's: v0 / v1 / f0 of the callee are what the next
// instruction sees.
inline GuestResult call_keep(Runtime &rt, AllegrexContext &ctx, u32 address, std::initializer_list<u32> arguments,
                             std::initializer_list<float> float_arguments) {
    const GuestResult result = call_guest(rt, ctx, address, arguments, float_arguments);
    take(ctx, result);
    return result;
}
// A guest call with the argument registers set like the original sets them before the jal (a0-a3, t0-t3 in order): what
// the callee does not take stays as the caller had it.
inline u32 call_set(Runtime &rt, AllegrexContext &ctx, u32 address, std::initializer_list<u32> arguments) {
    unsigned reg = 4u;
    for (const u32 argument : arguments) {
        if (reg <= 11u) ctx.gpr[reg++] = argument;
    }
    return call_keep(rt, ctx, address, arguments, {}).v0;
}
// The same with float arguments in f12-f15.
inline GuestResult call_setf(Runtime &rt, AllegrexContext &ctx, u32 address, std::initializer_list<u32> arguments,
                             std::initializer_list<float> float_arguments) {
    unsigned reg = 4u;
    for (const u32 argument : arguments) {
        if (reg <= 11u) ctx.gpr[reg++] = argument;
    }
    unsigned freg = 12u;
    for (const float argument : float_arguments) {
        if (freg <= 15u) ctx.fpr[freg++] = argument;
    }
    return call_keep(rt, ctx, address, arguments, float_arguments);
}
// A virtual call `object->slot(...)`: `lw v1, 0(object); lw v0, slot(v1); jalr v0`, both registers set like the original
// sets them.
inline u32 call_virtual_at(Runtime &rt, AllegrexContext &ctx, u32 object, u32 slot, std::initializer_list<u32> arguments) {
    ctx.gpr[3] = word(rt, object);
    ctx.gpr[2] = word(rt, ctx.gpr[3] + slot);
    return call_set(rt, ctx, ctx.gpr[2], arguments);
}
inline u32 byte_u(Runtime &rt, u32 address) { return rt.memory().load8(address); }
inline u32 half_u(Runtime &rt, u32 address) { return rt.memory().load16(address); }
inline void put8(Runtime &rt, u32 address, u32 value) { rt.memory().store8(address, static_cast<std::uint8_t>(value)); }
inline void put16(Runtime &rt, u32 address, u32 value) { rt.memory().store16(address, static_cast<std::uint16_t>(value)); }
inline s32 signed_of(u32 value) { return static_cast<s32>(value); }
inline s32 signed_byte(Runtime &rt, u32 address) { return static_cast<std::int8_t>(rt.memory().load8(address)); }
inline s32 signed_half(Runtime &rt, u32 address) { return static_cast<std::int16_t>(rt.memory().load16(address)); }
inline float as_float(u32 bits) { return std::bit_cast<float>(bits); }
// The low 32 bits of a 32 x 32 product (`mult` / `mflo`), the same modulo 2^32 for signed and unsigned operands.
inline u32 low_product(u32 a, u32 b) { return a * b; }
// `sra`: the arithmetic right shift the asm uses for pointer differences (gcc and clang shift a signed value so).
inline u32 sra32(u32 value, unsigned shift) { return static_cast<u32>(signed_of(value) >> shift); }

// The FPU's add / subtract / divide: the results that are NaN only because an infinity met one (inf - inf, inf / inf,
// 0 / 0) are the PSP's default NaN (0x7FC00000), not the host's (0xFFC00000, as in `psp_mul`).
inline float psp_add(float a, float b) {
    if (std::isinf(a) && std::isinf(b) && std::signbit(a) != std::signbit(b)) return std::bit_cast<float>(0x7FC00000u);
    return a + b;
}
inline float psp_sub(float a, float b) {
    if (std::isinf(a) && std::isinf(b) && std::signbit(a) == std::signbit(b)) return std::bit_cast<float>(0x7FC00000u);
    return a - b;
}
inline float psp_div(float a, float b) {
    if ((a == 0.0f && b == 0.0f) || (std::isinf(a) && std::isinf(b))) return std::bit_cast<float>(0x7FC00000u);
    return a / b;
}

// A guest function called with a float argument in f12 (and f13) and a float result.
inline float call_float(Runtime &rt, AllegrexContext &ctx, u32 address, std::initializer_list<u32> arguments,
                        std::initializer_list<float> float_arguments) {
    return call_setf(rt, ctx, address, arguments, float_arguments).f0;
}

// 0x089C1FDC (a0 = value, a1 = target, f12 * f13 = the step): its first instruction after the compare is
// `mul.s $f12, $f12, $f13` (in the branch delay slot), so the caller's f12 afterwards is the product and f13 stays; the
// next call that reads a stale f12 (0x089C2024, 0x089C1F00 of the following step) sees it.
inline GuestResult call_1fdc(Runtime &rt, AllegrexContext &ctx, std::initializer_list<u32> arguments,
                             std::initializer_list<float> floats) {
    const float step = *floats.begin();
    const float rate = *(floats.begin() + 1);
    const GuestResult result = call_setf(rt, ctx, 0x089C1FDCu, arguments, floats);
    ctx.fpr[12] = psp_mul(step, rate);
    ctx.fpr[13] = rate;
    return result;
}

// func_089C2554(self, argument) -> 1, or the inner flag.
// Unless bit 19 of self+0x60 is set: f20 = float(self+0xCC) + func_089A8E8C(argument), f21 = 1.0, f22 = 0.0, and
// float(self+0xCC) = f20. Then while 0 < float(self+0xCC): it steps down by 1/60 (0x3C888889) and, by the byte at
// self+0xC8 being set, the direction between self+0x90 and self+0x80 (byte self+0xCA set: the four differences
// self+0x90 - self+0x80 go to frame + 0x30 and func_089C2024(self+0xB0, self+0x90, frame + 0x30) runs; otherwise
// func_089C1F00(self+0xB0, self+0x90)); then func_089C1FDC(self+0xC0, self+0xA0, f12, f13) with f13 = float(self+0xC4)
// and f12 = float(self+0xA0) - 1 (byte set; a1 = self+0xA0) or float(self+0xC4) (byte clear). When all four floats of
// self+0xB0 equal those of self+0x90 and self+0xC0 equals self+0xA0 the inner flag is set. With the byte at self+0xC8
// clear instead: the differences self+0x80 - self+0x90 go to frame + 0x20 and func_089C2024(self+0xB0, self+0x80,
// frame + 0x20) runs (otherwise func_089C1F00(self+0xB0, self+0x80)), then func_089C1FDC(self+0xC0, vector, f12, f13)
// with the vector {1.0} at frame + 4 (byte set: f12 = 1 - float(self+0xA0), f13 = float(self+0xC4)) or at frame + 0
// (f12 = float(self+0xC4)); four equal floats and self+0xC0 == 1.0 set the inner flag. After the loop
// float(self+0xCC) = 0; with the inner flag set and byte self+0xC9 clear the flag stays, byte self+0xC9 set and
// self+0xCB clear runs virtual slot 0x19C of self, otherwise func_08A0F16C(self) and the flag clears. With bit 18 of
// self+0x60 set: a vector of four floats (self+0xB0 copied when float(self+0xC0) == 1.0, else func_089B30A8(frame + 0x40,
// self+0xB0)) is compared with the four floats at self+0xD0; when they differ it is stored there and handed as four
// pointers to func_0896A9C4(self->+0x78, ...); the answer is the inner flag. Without bit 18 the answer is 1.
void func_089C2554(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    const u32 argument = ctx.gpr[5];
    const float kSixtieth = std::bit_cast<float>(0x3C888889u);  // 1/60 as the asm builds it (lui / ori / mtc1)
    GuestFrame frame(ctx, 0x80u);
    const u32 forward = self + 0x80u;   // s4
    const u32 backward = self + 0x90u;  // s1 / s3
    const u32 state = self + 0xB0u;     // s2
    u32 changed = 0u;
    if ((word(rt, self + 0x60u) & 0x80000u) == 0u) {
        const float added = psp_add(float_at(rt, self + 0xCCu), call_float(rt, ctx, 0x089A8E8Cu, {argument}, {}));
        put_float(rt, self + 0xCCu, added);
        // The vector differences a direction update works on, four floats at `at`.
        const auto differences = [&](u32 at, u32 from, u32 to) {
            put_float(rt, at, psp_sub(float_at(rt, from), float_at(rt, to)));
            put_float(rt, at + 4u, psp_sub(float_at(rt, from + 4u), float_at(rt, to + 4u)));
            put_float(rt, at + 8u, psp_sub(float_at(rt, from + 8u), float_at(rt, to + 8u)));
            put_float(rt, at + 0xCu, psp_sub(float_at(rt, from + 0xCu), float_at(rt, to + 0xCu)));
        };
        for (;;) {
            const float remaining = float_at(rt, self + 0xCCu);
            if (!(0.0f < remaining)) break;
            put_float(rt, self + 0xCCu, psp_sub(remaining, kSixtieth));
            if (byte_u(rt, self + 0xC8u) != 0u) {
                ctx.fpr[12] = float_at(rt, self + 0xC4u);  // the delay slot of the byte-0xCA test (0x089C25E4 / 0x089C270C)
                if (byte_u(rt, self + 0xCAu) != 0u) {
                    differences(frame.at(0x30u), backward, forward);
                    call_set(rt, ctx, 0x089C2024u, {state, backward, frame.at(0x30u)});
                    call_1fdc(rt, ctx, {self + 0xC0u, self + 0xA0u},
                              {psp_sub(float_at(rt, self + 0xA0u), 1.0f), float_at(rt, self + 0xC4u)});
                } else {
                    call_set(rt, ctx, 0x089C1F00u, {state, backward});
                    call_setf(rt, ctx, 0x089C1EACu, {self + 0xC0u, self + 0xA0u}, {float_at(rt, self + 0xC4u)});
                }
                if (float_at(rt, state) == float_at(rt, backward) && float_at(rt, state + 4u) == float_at(rt, backward + 4u) &&
                    float_at(rt, state + 8u) == float_at(rt, backward + 8u) && float_at(rt, state + 0xCu) == float_at(rt, backward + 0xCu) &&
                    float_at(rt, self + 0xC0u) == float_at(rt, self + 0xA0u))
                    changed = 1u;
            } else {
                ctx.fpr[12] = float_at(rt, self + 0xC4u);  // the delay slot of the byte-0xCA test (0x089C25E4 / 0x089C270C)
                if (byte_u(rt, self + 0xCAu) != 0u) {
                    differences(frame.at(0x20u), forward, backward);
                    call_set(rt, ctx, 0x089C2024u, {state, forward, frame.at(0x20u)});
                    put_float(rt, frame.at(4u), 1.0f);
                    call_1fdc(rt, ctx, {self + 0xC0u, frame.at(4u)},
                              {psp_sub(1.0f, float_at(rt, self + 0xA0u)), float_at(rt, self + 0xC4u)});
                } else {
                    call_set(rt, ctx, 0x089C1F00u, {state, forward});
                    put_float(rt, frame.at(0u), 1.0f);  // the delay slot of the 1EAC call
                    call_setf(rt, ctx, 0x089C1EACu, {self + 0xC0u, frame.at(0u)}, {float_at(rt, self + 0xC4u)});
                }
                if (float_at(rt, state) == float_at(rt, forward) && float_at(rt, state + 4u) == float_at(rt, forward + 4u) &&
                    float_at(rt, state + 8u) == float_at(rt, forward + 8u) && float_at(rt, state + 0xCu) == float_at(rt, forward + 0xCu) &&
                    float_at(rt, self + 0xC0u) == 1.0f)
                    changed = 1u;
            }
        }
        put_float(rt, self + 0xCCu, 0.0f);
        if (changed != 0u) {
            if (byte_u(rt, self + 0xC9u) == 0u) {
                changed = 1u;
            } else if (byte_u(rt, self + 0xCBu) == 0u) {
                call_virtual_at(rt, ctx, self, 0x19Cu, {self});
                changed = 0u;
            } else {
                call_set(rt, ctx, 0x08A0F16Cu, {self});
                changed = 0u;
            }
        }
    }
    if ((word(rt, self + 0x60u) & 0x40000u) == 0u) {
        ctx.gpr[2] = 1u;
        return;
    }
    const u32 vector = frame.at(0x40u);
    const u32 stored = self + 0xD0u;  // the four floats the vector is compared with and stored to
    if (float_at(rt, self + 0xC0u) == 1.0f) {
        put_float(rt, vector, float_at(rt, state));
        put_float(rt, vector + 4u, float_at(rt, state + 4u));
        put_float(rt, vector + 8u, float_at(rt, state + 8u));
        put_float(rt, vector + 0xCu, float_at(rt, state + 0xCu));
    } else {
        // f12 = float(self+0xC0) is the scale 0x089B30A8 reads (set by the `lwc1 $f12, 0xC0` before the compare).
        ctx.fpr[12] = float_at(rt, self + 0xC0u);
        call_setf(rt, ctx, 0x089B30A8u, {vector, state}, {ctx.fpr[12]});
    }
    if (!(float_at(rt, stored) == float_at(rt, vector) && float_at(rt, stored + 4u) == float_at(rt, vector + 4u) &&
          float_at(rt, stored + 8u) == float_at(rt, vector + 8u) && float_at(rt, stored + 0xCu) == float_at(rt, vector + 0xCu))) {
        if (stored != vector) {
            put_float(rt, stored + 0xCu, float_at(rt, vector + 0xCu));
            put_float(rt, stored, float_at(rt, vector));
            put_float(rt, stored + 4u, float_at(rt, vector + 4u));
            put_float(rt, stored + 8u, float_at(rt, vector + 8u));
        }
        put_float(rt, frame.at(0x14u), float_at(rt, vector));
        put_float(rt, frame.at(0x10u), float_at(rt, vector + 4u));
        put_float(rt, frame.at(0xCu), float_at(rt, vector + 8u));
        put_float(rt, frame.at(8u), float_at(rt, vector + 0xCu));
        call_set(rt, ctx, 0x0896A9C4u,
                 {word(rt, self + 0x78u), frame.at(0x14u), frame.at(0x10u), frame.at(0xCu), frame.at(8u)});
    }
    ctx.gpr[2] = changed;
}

} // namespace
} // namespace big_089C2554
} // namespace gt::game

GT_DECOMP(0x089C2554u, gt::game::big_089C2554::func_089C2554, gt::ReturnKind::Word);
