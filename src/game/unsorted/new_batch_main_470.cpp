// New batch 470 (main session): two functions an earlier draft mismatched the original on
// (0x089FA8B4 faulted on a missing array holder, 0x088F7D54 returned a stale v0), rewritten from
// `tools.disasm`. Unverified until the differential gate runs.
//
// Every call passes the argument registers the original sets before the jal; a jal's delay slot runs
// before the callee (a store there is overwritten by the callee, not after it); v0 is set where the
// original sets it and left alone elsewhere, so every exit returns what the asm returns; frames the
// callees read are reproduced (GuestFrame), the dead stack is not.
#include "decomp_registry.hpp"
#include "gt/game/hot_common.hpp"
#include "gt/vfpu.hpp"
#include "guest_call.hpp"

#include <bit>
#include <cstdint>
#include <initializer_list>

namespace gt::game {
namespace new_batch_main_470 {
namespace {

using namespace gt::game::hot;
using psprecomp::AllegrexContext;
using psprecomp::Runtime;
using u32 = std::uint32_t;
using s32 = std::int32_t;

// A guest call; afterwards v0 holds its result, as after the original's jal (a callee that never
// writes v0 leaves it what it was called with, and call_guest does the same).
u32 call(Runtime &rt, AllegrexContext &ctx, u32 target, std::initializer_list<u32> arguments = {}) {
    ctx.gpr[2] = call_guest(rt, ctx, target, arguments);
    return ctx.gpr[2];
}

// A guest call with float arguments in $f12-$f14 and a float result in $f0.
GuestResult call_f(Runtime &rt, AllegrexContext &ctx, u32 target, std::initializer_list<u32> arguments,
                   std::initializer_list<float> floats) {
    const GuestResult result = call_guest(rt, ctx, target, arguments, floats);
    ctx.gpr[2] = result.v0;
    ctx.gpr[3] = result.v1;
    ctx.fpr[0] = result.f0;
    return result;
}

s32 signed_half(Runtime &rt, u32 address) { return static_cast<std::int16_t>(rt.memory().load16(address)); }

// --- 0x089FA8B4 ---

// The colour conversion the original applies to each component: below zero gives 0, up to one scales by
// 255 (truncated toward zero), above one clamps at 255. NaN takes the scaling path, as `c.lt.s`
// against 0 and 1 both answer false; trunc.w.s of the NaN is the PSP's 0x7FFFFFFF.
u32 component_byte(AllegrexContext &ctx, float value) {
    if (value < 0.0f) return ctx.fpu_float_to_word(0.0f, 1u);
    if (!(1.0f < value)) return ctx.fpu_float_to_word(psp_mul(value, 255.0f), 1u);
    return ctx.fpu_float_to_word(255.0f, 1u);
}

// `dst = *scratch` unless they are the same holder, then the scratch is destroyed (the original's
// func_08A5BAD8 / func_08A5B9EC pair).
void hand_back(Runtime &rt, AllegrexContext &ctx, u32 dst, u32 scratch) {
    if (dst != scratch) call(rt, ctx, 0x08A5BAD8u, {dst, word(rt, scratch)});
    call(rt, ctx, 0x08A5B9ECu, {scratch});
}

// The reference-counted release of a std::string's representation (the same sequence as
// src/game/adhoc/value.cpp's string_release): the shared empty representation is left alone, a
// positive last count stops it, otherwise the allocation at chars - 0xC is freed with `allocator`.
void string_release(Runtime &rt, AllegrexContext &ctx, u32 chars, u32 allocator) {
    const u32 representation = chars - 0xCu;
    if (representation == 0x08D74FD0u) return;
    if (static_cast<s32>(call(rt, ctx, 0x08B60804u, {chars - 4u, 0xFFFFFFFFu})) > 0) return;
    call(rt, ctx, 0x08B8542Cu, {representation, allocator});
}

// 0x089FA8B4 (a0 = out holder, a1 = source): *out = nil, then out gets a new Adhoc array of four
// entries built at sp + 0x2C (0x08A98C1C out, 4 on both paths). A one-element source gives the four
// colour components of its single value; otherwise each entry i is an array of the four components of
// value i (component flag +0x10 negative), or one element holding value i as a string (flag at least
// zero). The scratch holders are built at sp + 0x28 - 4*i / sp + 0x10 - 4*i, as the original's
// unrolled blocks do.
void func_089FA8B4(Runtime &rt, AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x80u);
    const u32 out = ctx.gpr[4];
    const u32 source = ctx.gpr[5];
    const u32 array_holder = frame.at(0x2Cu);

    call(rt, ctx, 0x08A76AA0u, {out});  // *out = the global nil

    if (call(rt, ctx, 0x089FA8A0u, {source}) == 1u) {
        call(rt, ctx, 0x08A98C1Cu, {array_holder, 4u});
        for (u32 i = 0u; i < 4u; ++i) {
            const u32 slots = word(rt, word(rt, array_holder) + 0x14u) + 4u * i;
            const u32 value = call(rt, ctx, 0x089F9B54u, {source, 0u});
            call(rt, ctx, 0x08A85B1Cu,
                 {frame.at(0x28u - 4u * i), component_byte(ctx, float_at(rt, value + 4u * i))});
            hand_back(rt, ctx, slots, frame.at(0x28u - 4u * i));
        }
    } else {
        call(rt, ctx, 0x08A98C1Cu, {array_holder, 4u});
        for (u32 i = 0u; i < 4u; ++i) {
            const u32 inner_holder = frame.at(0x30u);
            if (static_cast<s32>(word(rt, call(rt, ctx, 0x089F9B54u, {source, i}) + 0x10u)) >= 0) {
                call(rt, ctx, 0x08A98C1Cu, {inner_holder, 1u});
                const u32 temp_slot = word(rt, word(rt, inner_holder) + 0x14u);
                const u32 value = call(rt, ctx, 0x089F9B54u, {source, i});
                call(rt, ctx, 0x08A0AD70u, {frame.at(0x14u), value});
                call(rt, ctx, 0x08A6D2D4u, {frame.at(0x18u), frame.at(0x14u)});
                hand_back(rt, ctx, temp_slot, frame.at(0x18u));
                string_release(rt, ctx, word(rt, frame.at(0x14u)), frame.at(0u));
            } else {
                call(rt, ctx, 0x08A98C1Cu, {inner_holder, 4u});
                for (u32 j = 0u; j < 4u; ++j) {
                    const u32 slots = word(rt, word(rt, inner_holder) + 0x14u) + 4u * j;
                    const u32 value = call(rt, ctx, 0x089F9B54u, {source, i});
                    call(rt, ctx, 0x08A85B1Cu,
                         {frame.at(0x10u - 4u * j), component_byte(ctx, float_at(rt, value + 4u * j))});
                    hand_back(rt, ctx, slots, frame.at(0x10u - 4u * j));
                }
            }
            hand_back(rt, ctx, word(rt, word(rt, array_holder) + 0x14u) + 4u * i, inner_holder);
        }
    }

    hand_back(rt, ctx, out, array_holder);
    ctx.gpr[2] = out;
}

// --- 0x088F7D54 ---

// 0x088F7D54 (a0 = particle, a1 = emitter, f12 = step): advances one particle of an emitter.
//   * the life at +0x30 grows by the step; the decay at +0x38 is replaced by itself * 1.0273 and the
//     growth at +0x6C is integrated through the VFPU's exp2 (mtv S020, vmov.q C000, C020,
//     vexp2.s S010, S000; the prefix is vpfxs X, X, X, X, whose data field is 0), with
//     1.4426950 = log2 e; the tick (1 - step * decay) clamps at 0.01.
//   * the spawn ring at +0x74 (20-byte entries, the signed halfword at +0x10 a 1/4096 position)
//     advances one index at +0xFC per entry up to the count at +0xFD, converting each position and
//     reporting a resting entry through 0x088F7528 (mode 6) once.
//   * the flag word at +0x100 selects the paths: 0x800 one 0x088F6F04 update, 0x400 the surface
//     normal, 0x200 a bounce, otherwise the free-flight integration; 0x100 is cleared when the life is
//     above the position, and +0x100 comes back as v0 then.
void func_088F7D54(Runtime &rt, AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x80u);
    const u32 object = ctx.gpr[4];
    const u32 emitter = ctx.gpr[5];
    const u32 state = object + 0x34u;  // +0x34 flags source, +0x38 decay, +0x6C growth, +0x70 log2 rate
    float step = ctx.fpr[12];

    put_float(rt, object + 0x30u, float_at(rt, object + 0x30u) + step);

    const float exponent = psp_mul(psp_mul(step, float_at(rt, state + 0x3Cu)), std::bit_cast<float>(0x3FB8AA3Bu));
    const float decay = psp_mul(step, float_at(rt, state + 4u));
    const float dust = psp_mul(float_at(rt, state + 4u), std::bit_cast<float>(0x3F83D70Au));
    float position = float_at(rt, state + 0x38u) - float_at(rt, emitter + 0x10u);
    float tick = 1.0f - decay;
    put_float(rt, state + 4u, dust);
    gt::vfpu::prefix(ctx, 0u, 0u);              // vpfxs X, X, X, X (data field 0)
    gt::vfpu::move_to(ctx, std::bit_cast<u32>(exponent), 2u);  // mtv v0, S020
    gt::vfpu::unary(ctx, 0u, 0u, 2u, 4u);       // vmov.q C000, C020
    gt::vfpu::unary(ctx, 20u, 1u, 0u, 1u);      // vexp2.s S010, S000
    position = psp_mul(position, std::bit_cast<float>(ctx.vfpu_scalar_bits(1u)));
    put_float(rt, state + 0x38u, float_at(rt, emitter + 0x10u) + position);
    if (tick < std::bit_cast<float>(0x3C23D70Au)) tick = std::bit_cast<float>(0x3C23D70Au);

    const u32 count = rt.memory().load8(object + 0xFDu);
    if (static_cast<s32>(count) > 0) {
        u32 index = rt.memory().load8(object + 0xFCu);
        const u32 ring = object + 0x74u;
        u32 resting = 0u;
        for (u32 i = 0u; i < count; ++i) {
            const u32 entry = ring + 20u * index;
            const float value = psp_mul(tick, psp_mul(static_cast<float>(signed_half(rt, entry + 0x10u)),
                                                     std::bit_cast<float>(0x39800000u))) -
                                std::bit_cast<float>(0x3CA3D70Au);
            const float scaled = psp_mul(value, std::bit_cast<float>(0x45800000u));
            // trunc.w.s, with the >= 2^31 case as trunc(x - 2^31) | 0x80000000 (the PSP's unsigned form).
            u32 converted = ctx.fpu_float_to_word(scaled, 1u);
            if (std::bit_cast<float>(0x4F000000u) <= scaled)
                converted = ctx.fpu_float_to_word(scaled - std::bit_cast<float>(0x4F000000u), 1u) | 0x80000000u;
            rt.memory().store16(entry + 0x10u, static_cast<std::uint16_t>(converted));
            if (value <= 0.0f) {
                if (resting == 0u) resting = 1u;
                else call(rt, ctx, 0x088F7528u, {object, 6u});
            } else {
                resting = 0u;
            }
            ++index;
            if (index >= 6u) index = 0u;
        }
    }

    u32 flags = word(rt, object + 0x100u);
    const bool one_shot = (flags & 0x800u) != 0u;
    ctx.gpr[2] = flags & 0x400u;  // the `andi v0, v1, 0x400` in the beqz's delay slot
    if (one_shot) {
        call_f(rt, ctx, 0x088F6F04u, {object, object + 0xECu, 0u}, {tick});
        flags = word(rt, object + 0x100u) & ~0x800u;
        put(rt, object + 0x100u, flags);
        ctx.gpr[2] = flags & 0x400u;
    }
    if (ctx.gpr[2] != 0u) {
        // 0x400: the surface normal at +0x50..+0x5C against the position, so a particle below the
        // plane's height at +4 is lifted onto it (0x088F67C0).
        const float facing = psp_mul(float_at(rt, object), float_at(rt, state + 0x1Cu)) +
                             psp_mul(float_at(rt, object + 4u), float_at(rt, state + 0x20u)) +
                             psp_mul(float_at(rt, object + 8u), float_at(rt, state + 0x24u)) +
                             float_at(rt, state + 0x28u);
        if (facing < 0.0f) {
            const float height = call_f(rt, ctx, 0x088F67C0u, {state + 0x1Cu},
                                        {float_at(rt, object), float_at(rt, object + 8u)}).f0;
            put_float(rt, object + 4u, height);
            flags = word(rt, object + 0x100u);
        }
        flags &= ~0x400u;
        put(rt, object + 0x100u, flags);
    } else {
        const u32 inner = object + 0x10u;
        // The position block, pinned in f23 across the calls below (the original loads it before the
        // 0x200 test, in both paths).
        const float kept_z = float_at(rt, object + 0x18u);
        put_float(rt, frame.at(0x1Cu), float_at(rt, object));
        put_float(rt, frame.at(0x20u), float_at(rt, object + 4u));
        put_float(rt, frame.at(0x24u), float_at(rt, object + 8u));
        put_float(rt, frame.at(0x28u), float_at(rt, object + 0xCu));
        put_float(rt, frame.at(0x4u), float_at(rt, object + 0x10u));
        put_float(rt, frame.at(0x8u), float_at(rt, object + 0x14u));
        put_float(rt, frame.at(0xCu), kept_z);
        ctx.gpr[2] = flags & 0x200u;
        if (ctx.gpr[2] != 0u) {
            // 0x200: the bounce — 0x088F6C78 pushes the inner vector against the object's plane, then
            // the height is recomputed. v0 = s1 is 0x088F6C78's (set in the next call's delay slot).
            put(rt, frame.at(0x10u), 0u);
            put(rt, frame.at(0x14u), 0u);
            put(rt, frame.at(0x18u), 0u);
            const u32 bounced = call_f(rt, ctx, 0x088F6C78u,
                                       {inner, frame.at(0x10u), object + 0x1Cu, emitter, state + 0x1Cu},
                                       {std::bit_cast<float>(0x3E19999Au), step})
                                    .v0;
            call_f(rt, ctx, 0x088F6804u, {object, inner}, {step});
            const float height = call_f(rt, ctx, 0x088F67C0u, {state + 0x1Cu},
                                        {float_at(rt, object), float_at(rt, object + 8u)}).f0;
            put_float(rt, object + 4u, height + psp_mul(float_at(rt, object + 0x2Cu), 0.5f));
            if (bounced != 0u) {
                ctx.gpr[2] = word(rt, object + 0x100u) & ~0x100u;
                put(rt, object + 0x100u, ctx.gpr[2]);
            }
        } else {
            // Free flight: 0x088F6A74 pushes the inner vector, 0x088F6804 moves the position, and when
            // 0x088F7B48 says the step crosses the object's plane the move is split at the crossing
            // (0x088F6678), the rest of the step applied, and 0x088F77F4 asked whether the surface was hit.
            const float source_height = float_at(rt, emitter + 4u);
            const float ratio = source_height / float_at(rt, object + 0x1Cu);
            const float seed = psp_mul(float_at(rt, state + 0x18u), source_height);
            const float spread = psp_mul(float_at(rt, emitter), 1.0f - ratio);
            call_f(rt, ctx, 0x088F6A74u, {inner}, {seed, spread, step});
            call_f(rt, ctx, 0x088F6804u, {object, inner}, {step});
            if (call(rt, ctx, 0x088F7B48u, {object, frame.at(0x1Cu), state + 0x1Cu}) != 0u) {
                // A zero answer from 0x088F6678 leaves its output word zeroed (the beql's own store).
                if (call(rt, ctx, 0x088F6678u, {state + 0x1Cu, frame.at(0x1Cu), inner, frame.at(0u)}) == 0u)
                    put_float(rt, frame.at(0u), 0.0f);
                float remaining = float_at(rt, frame.at(0u));
                if (remaining < 0.0f) {
                    remaining = 0.0f;
                    put_float(rt, frame.at(0u), 0.0f);
                }
                if (step < remaining) {
                    remaining = step;
                    put_float(rt, frame.at(0u), step);
                }
                put_float(rt, object + 8u, float_at(rt, frame.at(0x24u)));
                put_float(rt, object + 0xCu, float_at(rt, frame.at(0x28u)));
                put_float(rt, object, float_at(rt, frame.at(0x1Cu)));
                step = step - remaining;
                put_float(rt, object + 4u, float_at(rt, frame.at(0x20u)));
                call_f(rt, ctx, 0x088F6804u, {object, inner}, {remaining});
                put_float(rt, object + 0x10u, float_at(rt, frame.at(0x4u)));
                put_float(rt, inner + 4u, float_at(rt, frame.at(0x8u)));
                put_float(rt, inner + 8u, kept_z);
                call_f(rt, ctx, 0x088F6A74u, {inner}, {seed, spread, float_at(rt, frame.at(0u))});
                call(rt, ctx, 0x088F66F8u, {state + 0x1Cu, inner});
                if (call_f(rt, ctx, 0x088F77F4u, {inner},
                           {std::bit_cast<float>(0x3F666666u), std::bit_cast<float>(0x3F333333u),
                            std::bit_cast<float>(0x3E800000u)})
                        .v0 != 0u) {
                    put(rt, object + 0x100u, word(rt, object + 0x100u) | 0x200u);
                }
                call_f(rt, ctx, 0x088F6A74u, {inner}, {seed, spread, step});
                call_f(rt, ctx, 0x088F6804u, {object, inner}, {step});
                ctx.gpr[2] = call(rt, ctx, 0x088F7B48u, {object, frame.at(0x1Cu), state + 0x1Cu});
                flags = word(rt, object + 0x100u);
                if (ctx.gpr[2] != 0u) {
                    flags |= 0x200u;
                    put(rt, object + 0x100u, flags);
                }
                ctx.gpr[2] = flags & 0x200u;
                if (ctx.gpr[2] != 0u) {
                    const float height = call_f(rt, ctx, 0x088F67C0u, {state + 0x1Cu},
                                                {float_at(rt, object), float_at(rt, object + 8u)}).f0;
                    put_float(rt, object + 4u, height + psp_mul(float_at(rt, object + 0x2Cu), 0.5f));
                }
            }
        }
    }

    // Above the particle's position: the life is over, so bit 8 (0x100) is cleared and comes back in v0.
    if (float_at(rt, state) < float_at(rt, object + 0x30u)) {
        ctx.gpr[2] = word(rt, object + 0x100u) & ~0x100u;
        put(rt, object + 0x100u, ctx.gpr[2]);
    }
}

} // namespace
} // namespace new_batch_main_470
} // namespace gt::game

#define MAIN470(address, name, kind) GT_DECOMP(address, gt::game::new_batch_main_470::name, gt::ReturnKind::kind)
MAIN470(0x088F7D54u, func_088F7D54, Word);
MAIN470(0x089FA8B4u, func_089FA8B4, Word);
