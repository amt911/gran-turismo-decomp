// Hot batch 133: functions of 500+ instructions the 11-route gate reaches, written by hand from `tools.disasm`;
// role words describe access shapes, none is a game name.
#include "decomp_registry.hpp"
#include "gt/game/hot_common.hpp"
#include "guest_call.hpp"

#include <algorithm>
#include <bit>
#include <cmath>
#include <cstdint>
#include <utility>
#include <vector>
#include <optional>

namespace gt::game {
namespace hot_batch_133 {
namespace {

using namespace gt::game::hot;

inline void take(psprecomp::AllegrexContext &ctx, const GuestResult &result) {
    ctx.gpr[2] = result.v0;
    ctx.gpr[3] = result.v1;
    ctx.fpr[0] = result.f0;
}
// A guest call whose results stay in the registers like the original's: v0 / v1 / f0 of the callee are what the next instruction sees.
inline GuestResult call_keep(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx, std::uint32_t address, std::initializer_list<std::uint32_t> arguments,
                             std::initializer_list<float> float_arguments) {
    const GuestResult result = call_guest(rt, ctx, address, arguments, float_arguments);
    take(ctx, result);
    return result;
}
// A guest call with the argument registers set like the original sets them before the jal (a0-a3, t0-t3 in order): what the callee does not take stays as the caller had it.
inline std::uint32_t call_set(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx, std::uint32_t address, std::initializer_list<std::uint32_t> arguments) {
    unsigned reg = 4u;
    for (const std::uint32_t argument : arguments) {
        if (reg <= 11u) ctx.gpr[reg++] = argument;
    }
    return call_keep(rt, ctx, address, arguments, {}).v0;
}
// The same with float arguments in f12-f15 as well.
inline GuestResult call_setf(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx, std::uint32_t address, std::initializer_list<std::uint32_t> arguments,
                             std::initializer_list<float> float_arguments) {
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
// A virtual call `object->slot(...)`: `lw v1, 0(object); lw v0, slot(v1); jalr v0`, both registers set like the original sets them.
inline std::uint32_t call_virtual_at(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx, std::uint32_t object, std::uint32_t slot,
                                     std::initializer_list<std::uint32_t> arguments) {
    ctx.gpr[3] = word(rt, object);
    ctx.gpr[2] = word(rt, ctx.gpr[3] + slot);
    return call_set(rt, ctx, ctx.gpr[2], arguments);
}
inline std::uint32_t byte_u(psprecomp::Runtime &rt, std::uint32_t address) { return rt.memory().load8(address); }
inline std::uint32_t half_u(psprecomp::Runtime &rt, std::uint32_t address) { return rt.memory().load16(address); }
inline void put8(psprecomp::Runtime &rt, std::uint32_t address, std::uint32_t value) { rt.memory().store8(address, static_cast<std::uint8_t>(value)); }
inline void put16(psprecomp::Runtime &rt, std::uint32_t address, std::uint32_t value) { rt.memory().store16(address, static_cast<std::uint16_t>(value)); }
inline std::uint32_t sext8(std::uint32_t value) { return static_cast<std::uint32_t>(static_cast<std::int32_t>(static_cast<std::int8_t>(value))); }
inline std::uint32_t sext16(std::uint32_t value) { return static_cast<std::uint32_t>(static_cast<std::int32_t>(static_cast<std::int16_t>(value))); }
inline std::int32_t signed_of(std::uint32_t value) { return static_cast<std::int32_t>(value); }
// The Allegrex div's quotient: -1 (numerator >= 0) or 1 when dividing by zero, 0x80000000 for 0x80000000 / -1.
inline std::int32_t allegrex_div(std::int32_t numerator, std::int32_t denominator) {
    if (denominator == 0) return numerator >= 0 ? -1 : 1;
    if (numerator == INT32_MIN && denominator == -1) return INT32_MIN;
    return numerator / denominator;
}

// The lock pair several of these wrap their body in: func_08B344E0(lock) before, a tail jump to func_08B3457C(lock) after.
constexpr std::uint32_t kLock = 0x08B344E0u;
constexpr std::uint32_t kUnlock = 0x08B3457Cu;
// The value-object pair of the 0x08A5xxxx library: func_08A5BAD8(dst, src->+0) assigns, func_08A5B9EC(object) destroys.
constexpr std::uint32_t kAssign = 0x08A5BAD8u;
constexpr std::uint32_t kDestroy = 0x08A5B9ECu;

// The end of a function that built a value object in its frame at `temporary`: assigned to `target` (skipped when the
// target is that temporary itself), then the temporary is destroyed.
inline void keep_temporary(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx, std::uint32_t target, std::uint32_t temporary) {
    if (target != temporary) call_set(rt, ctx, kAssign, {target, word(rt, temporary)});
    call_set(rt, ctx, kDestroy, {temporary});
}

// Releases the shared string whose data pointer sits at `slot` (the libstdc++ copy-on-write layout: the rep 0xC bytes
// before the data, its count at -4): unless it is the empty rep `empty`, func_08B60804(&count, -1) steps the count and
// `release`(rep, frame) frees it when the old count was not positive.
inline void release_string(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx, std::uint32_t slot, std::uint32_t empty,
                           std::uint32_t release, std::uint32_t frame_base) {
    const std::uint32_t text = word(rt, slot);
    const std::uint32_t rep = text - 0xCu;
    ctx.gpr[4] = text - 4u;
    ctx.gpr[5] = 0xFFFFFFFFu;
    if (rep == empty) return;
    if (signed_of(call_set(rt, ctx, 0x08B60804u, {text - 4u, 0xFFFFFFFFu})) > 0) return;
    call_set(rt, ctx, release, {rep, frame_base});
}

// A script class's method table: func_08B86FB0(*holder, name, method) for each pair, *holder read again each time (an
// empty one first reported through func_08A5BB7C(report)); with `tail` the last registration is the function's tail jump.
inline void register_methods(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx, std::uint32_t holder,
                             std::uint32_t report, const std::uint32_t (*methods)[2], std::size_t count, bool tail) {
    for (std::size_t index = 0u; index < count; ++index) {
        const std::uint32_t object = word(rt, holder);
        if (object == 0u) (void)call_set(rt, ctx, 0x08A5BB7Cu, {report});
        if (tail && index + 1u == count) return tail_call(ctx, 0x08B86FB0u, {object, methods[index][0], methods[index][1]});
        (void)call_set(rt, ctx, 0x08B86FB0u, {object, methods[index][0], methods[index][1]});
    }
}

// The original's unsigned-to-float conversion: halves a value with the top bit set (keeping the low bit) and doubles
// the converted result.
inline float unsigned_to_float(std::uint32_t value) {
    if (signed_of(value) >= 0) return static_cast<float>(signed_of(value));
    const float half = static_cast<float>(signed_of((value >> 1) | (value & 1u)));
    return half + half;
}


// func_0892E51C's section parsers scale profile values by percentages with the compiler's multiply-high divisions: the
// signed / 100 (0x51EB851F, >> 5, minus the sign), the signed / 1000 (0x10624DD3, >> 6) and the unsigned / 100 of a
// non-negative product (the high word shifted right logically).
inline std::uint32_t high_word(std::uint32_t value, std::uint32_t magic) {
    return static_cast<std::uint32_t>((static_cast<std::int64_t>(signed_of(value)) * signed_of(magic)) >> 32);
}
// `sra t, product, 31; subu v, v, t`: the sign word (0 or -1) is subtracted, so a negative quotient gets +1 (truncation
// toward zero). It was subtracted as a 0 / 1 bit, 2 off for every negative product (synthetic cases, 2026-10-27).
inline std::uint32_t signed_percent(std::uint32_t product) {
    return static_cast<std::uint32_t>(signed_of(high_word(product, 0x51EB851Fu)) >> 5) -
           static_cast<std::uint32_t>(signed_of(product) >> 31);
}
inline std::uint32_t signed_permille(std::uint32_t product) {
    return static_cast<std::uint32_t>(signed_of(high_word(product, 0x10624DD3u)) >> 6) -
           static_cast<std::uint32_t>(signed_of(product) >> 31);
}
inline std::uint32_t unsigned_percent(std::uint32_t product) { return high_word(product, 0x51EB851Fu) >> 5; }

// The two limits at out+0x10A / +0x10C scaled by the section's halfwords at `first` and `first` + 2 (percent).
inline void scale_limits(psprecomp::Runtime &rt, std::uint32_t out, std::uint32_t buffer, std::uint32_t first) {
    put16(rt, out + 0x10Au, signed_percent(half_u(rt, out + 0x10Au) * half_u(rt, buffer + first)));
    put16(rt, out + 0x10Cu, signed_percent(half_u(rt, out + 0x10Cu) * half_u(rt, buffer + first + 2u)));
}

// out+0xBA / +0xB8 scaled by the section's bytes +4 / +3 (unsigned percent), the signed out+0x174 / +0x176 by its bytes
// +5 / +6 (percent).
inline void scale_handling(psprecomp::Runtime &rt, std::uint32_t out, std::uint32_t buffer) {
    put16(rt, out + 0xBAu, unsigned_percent(half_u(rt, out + 0xBAu) * byte_u(rt, buffer + 4u)));
    put16(rt, out + 0xB8u, unsigned_percent(half_u(rt, out + 0xB8u) * byte_u(rt, buffer + 3u)));
    put16(rt, out + 0x174u, signed_percent(sext16(half_u(rt, out + 0x174u)) * byte_u(rt, buffer + 5u)));
    put16(rt, out + 0x176u, signed_percent(sext16(half_u(rt, out + 0x176u)) * byte_u(rt, buffer + 6u)));
}

// The sixteen levels out+0xC0..+0xCF raised by the section's byte `step`, out+0xBD by its byte `bonus`, then the limits
// scaled by its halfwords at `first`.
inline void raise_levels(psprecomp::Runtime &rt, std::uint32_t out, std::uint32_t buffer, std::uint32_t step, std::uint32_t bonus,
                         std::uint32_t first) {
    for (std::uint32_t index = 0u; index < 16u; ++index)
        put8(rt, out + 0xC0u + index, byte_u(rt, out + 0xC0u + index) + byte_u(rt, buffer + step));
    put8(rt, out + 0xBDu, byte_u(rt, out + 0xBDu) + byte_u(rt, buffer + bonus));
    scale_limits(rt, out, buffer, first);
}

// The shape of func_0892E12C / func_0892E2A4: the section holds six more 64-bit offsets (+8..+0x34, copied to the frame);
// three times a pair of sub-sections is loaded (frame +0x48 and +4) and func_0892DD3C(source, block, first, second)
// fills the next 0xC0-byte block of out from `base`; then the section at the offset +0 is loaded to the frame and four
// bytes go out: its byte +2, byte +3, the low byte of its halfword +0, and the constant 4.
inline void load_blocks(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx, const GuestFrame &frame, std::uint32_t source,
                        std::uint32_t out, std::uint32_t buffer, std::uint32_t base, const std::uint32_t (&targets)[4]) {
    const auto sp = [&](std::uint32_t offset) { return frame.at(offset); };
    for (std::uint32_t index = 0u; index < 12u; ++index) put(rt, sp(0x18u + index * 4u), word(rt, buffer + 8u + index * 4u));
    const auto load = [&](std::uint32_t offsets, std::uint32_t into) {
        const std::uint32_t handle = call_set(rt, ctx, 0x089363FCu, {});
        (void)call_set(rt, ctx, 0x08936584u, {handle, ctx.gpr[5], word(rt, offsets), word(rt, offsets + 4u), into});
    };
    for (std::uint32_t block = 0u; block < 3u; ++block) {
        load(sp(0x18u + block * 8u), sp(0x48u));
        load(sp(0x30u + block * 8u), sp(4u));
        (void)call_set(rt, ctx, 0x0892DD3Cu, {source, out + base + block * 0xC0u, sp(0x48u), sp(4u)});
    }
    load(buffer, sp(0u));
    put8(rt, out + targets[0], byte_u(rt, sp(2u)));
    put8(rt, out + targets[1], byte_u(rt, sp(3u)));
    put8(rt, out + targets[2], half_u(rt, sp(0u)));
    put8(rt, out + targets[3], 4u);
}

} // namespace

// func_0892D71C(source, out, buffer): one of func_0892E51C's section parsers: copies 2 fields of the loaded section into `out` (a leaf).
void func_0892D71C(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const std::uint32_t source = ctx.gpr[4];
    const std::uint32_t out = ctx.gpr[5];
    const std::uint32_t buffer = ctx.gpr[6];
    put8(rt, out + 0x11Du, byte_u(rt, source + 0x15Du));
    put16(rt, out + 0x11Eu, half_u(rt, buffer));
}

// func_0892CE18(source, out, buffer): a section parser of func_0892E51C: out+0x20 (signed) scaled by the section's
// halfword +0 per mille, out+0x24 by its byte +5 percent.
void func_0892CE18(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const std::uint32_t out = ctx.gpr[5];
    const std::uint32_t buffer = ctx.gpr[6];
    put16(rt, out + 0x20u, signed_permille(sext16(half_u(rt, out + 0x20u)) * half_u(rt, buffer)));
    put8(rt, out + 0x24u, unsigned_percent(byte_u(rt, out + 0x24u) * byte_u(rt, buffer + 5u)));
}

// func_0892CF40, func_0892D108, func_0892D164, func_0892D5EC, func_0892D648, func_0892D6A4 (source, out, buffer): six
// identical section parsers of func_0892E51C: the limits out+0x10A / +0x10C scaled by the section's halfwords +0 / +2.
void func_0892CF40(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { scale_limits(rt, ctx.gpr[5], ctx.gpr[6], 0u); }
void func_0892D108(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { scale_limits(rt, ctx.gpr[5], ctx.gpr[6], 0u); }
void func_0892D164(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { scale_limits(rt, ctx.gpr[5], ctx.gpr[6], 0u); }
void func_0892D648(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { scale_limits(rt, ctx.gpr[5], ctx.gpr[6], 0u); }
void func_0892D6A4(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { scale_limits(rt, ctx.gpr[5], ctx.gpr[6], 0u); }

// func_0892D3E0(source, out, buffer): out+0xBA / +0xB8 scaled by the section's bytes +4 / +3 (unsigned percent) and the
// signed out+0x174 / +0x176 by its bytes +5 / +6 (percent).
void func_0892D3E0(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { scale_handling(rt, ctx.gpr[5], ctx.gpr[6]); }

// func_0892D520(source, out, buffer): out+0xBA scaled by the section's byte +3 (unsigned percent), the signed out+0x174,
// +0x176, +0x164, +0x166 by its bytes +4 .. +7 (percent).
void func_0892D520(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const std::uint32_t out = ctx.gpr[5];
    const std::uint32_t buffer = ctx.gpr[6];
    put16(rt, out + 0xBAu, unsigned_percent(half_u(rt, out + 0xBAu) * byte_u(rt, buffer + 3u)));
    static constexpr std::uint32_t kTargets[] = {0x174u, 0x176u, 0x164u, 0x166u};
    for (std::uint32_t index = 0u; index < 4u; ++index)
        put16(rt, out + kTargets[index], signed_percent(sext16(half_u(rt, out + kTargets[index])) * byte_u(rt, buffer + 4u + index)));
}

// func_0892CF9C(source, out, buffer): the levels out+0xC0.. raised by the section's byte +7, out+0xBD by +8, the limits
// scaled by its halfwords +0 / +2.
void func_0892CF9C(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { raise_levels(rt, ctx.gpr[5], ctx.gpr[6], 7u, 8u, 0u); }

// func_0892D1C0(source, out, buffer): func_0892CF9C with the section's bytes +9 / +0xA and halfwords +4 / +6.
void func_0892D1C0(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { raise_levels(rt, ctx.gpr[5], ctx.gpr[6], 9u, 0xAu, 4u); }

} // namespace hot_batch_133
} // namespace gt::game

#define HOT133(address, name, kind) GT_DECOMP(address, gt::game::hot_batch_133::name, gt::ReturnKind::kind)
// HOT133(0x0892D71Cu, func_0892D71C, Void);  // batch 133: compared 0 in the fast gate (an optional profile section the routes do not load)
// HOT133(0x0892CE18u, func_0892CE18, Void);  // batch 133: compared 0 in the fast gate (an optional profile section the routes do not load)
// HOT133(0x0892CF40u, func_0892CF40, Void);  // batch 133: compared 0 in the fast gate (an optional profile section the routes do not load)
// HOT133(0x0892D108u, func_0892D108, Void);  // batch 133: compared 0 in the fast gate (an optional profile section the routes do not load)
// HOT133(0x0892D164u, func_0892D164, Void);  // batch 133: compared 0 in the fast gate (an optional profile section the routes do not load)
// HOT133(0x0892D648u, func_0892D648, Void);  // batch 133: compared 0 in the fast gate (an optional profile section the routes do not load)
// HOT133(0x0892D6A4u, func_0892D6A4, Void);  // batch 133: compared 0 in the fast gate (an optional profile section the routes do not load)
// HOT133(0x0892D3E0u, func_0892D3E0, Void);  // batch 133: compared 0 in the fast gate (an optional profile section the routes do not load)
// HOT133(0x0892D520u, func_0892D520, Void);  // batch 133: compared 0 in the fast gate (an optional profile section the routes do not load)
// HOT133(0x0892CF9Cu, func_0892CF9C, Void);  // batch 133: compared 0 in the fast gate (an optional profile section the routes do not load)
// HOT133(0x0892D1C0u, func_0892D1C0, Void);  // batch 133: compared 0 in the fast gate (an optional profile section the routes do not load)
