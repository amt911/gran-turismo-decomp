// 0x089C5148: a GE vertex-block builder (see the function comment). Written by hand from tools.disasm as structured C.
#include "decomp_registry.hpp"
#include "gt/game/hot_common.hpp"
#include "guest_call.hpp"

#include <bit>
#include <cmath>
#include <cstdint>
#include <initializer_list>

namespace gt::game {
namespace big_089C5148 {
namespace {

using namespace gt::game::hot;
using psprecomp::AllegrexContext;
using psprecomp::Runtime;
using s32 = std::int32_t;
using u32 = std::uint32_t;

// The callee's return registers stay in the context, as after the original's `jal`.
inline void take(AllegrexContext &ctx, const GuestResult &result) {
    ctx.gpr[2] = result.v0;
    ctx.gpr[3] = result.v1;
    ctx.fpr[0] = result.f0;
}
inline GuestResult call_keep(Runtime &rt, AllegrexContext &ctx, u32 address, std::initializer_list<u32> arguments,
                             std::initializer_list<float> floats) {
    const GuestResult result = call_guest(rt, ctx, address, arguments, floats);
    take(ctx, result);
    return result;
}
inline GuestResult call_keep(Runtime &rt, AllegrexContext &ctx, u32 address, std::initializer_list<u32> arguments = {}) {
    return call_keep(rt, ctx, address, arguments, {});
}
// A guest call with a0-a3 / t0-t3 set like the original sets them before the `jal`.
inline GuestResult call_set_result(Runtime &rt, AllegrexContext &ctx, u32 address,
                                   std::initializer_list<u32> arguments, std::initializer_list<float> floats = {}) {
    unsigned reg = 4u;
    for (const u32 argument : arguments) {
        if (reg <= 11u) ctx.gpr[reg++] = argument;
    }
    unsigned freg = 12u;
    for (const float argument : floats) {
        if (freg <= 15u) ctx.fpr[freg++] = argument;
    }
    return call_keep(rt, ctx, address, arguments, floats);
}
inline u32 call_set(Runtime &rt, AllegrexContext &ctx, u32 address, std::initializer_list<u32> arguments,
                    std::initializer_list<float> floats = {}) {
    return call_set_result(rt, ctx, address, arguments, floats).v0;
}

inline s32 signed_of(u32 value) { return static_cast<s32>(value); }
inline s32 signed_half(Runtime &rt, u32 address) { return static_cast<std::int16_t>(rt.memory().load16(address)); }
inline s32 signed_byte(Runtime &rt, u32 address) { return static_cast<std::int8_t>(rt.memory().load8(address)); }
inline u32 byte_u(Runtime &rt, u32 address) { return rt.memory().load8(address); }
inline void put8(Runtime &rt, u32 address, u32 value) { rt.memory().store8(address, static_cast<std::uint8_t>(value)); }
inline void put16(Runtime &rt, u32 address, u32 value) { rt.memory().store16(address, static_cast<std::uint16_t>(value)); }
inline u32 sext8(u32 value) { return static_cast<u32>(static_cast<s32>(static_cast<std::int8_t>(value))); }
inline u32 sext16(u32 value) { return static_cast<u32>(static_cast<s32>(static_cast<std::int16_t>(value))); }

// s0-s7 are callee-saved: the original saves and restores them.
struct SavedRegisters {
    AllegrexContext &ctx;
    u32 saved[8];
    explicit SavedRegisters(AllegrexContext &c) : ctx(c) {
        for (unsigned i = 0u; i < 8u; ++i) saved[i] = c.gpr[16u + i];
    }
    ~SavedRegisters() {
        for (unsigned i = 0u; i < 8u; ++i) ctx.gpr[16u + i] = saved[i];
    }
};

inline float fadd_o(float a, float b) {
    // A NaN operand comes back quieted, fs's first: what the host's addss does in the recompiled original.
    if (std::isnan(a)) return std::bit_cast<float>(std::bit_cast<std::uint32_t>(a) | 0x00400000u);
    if (std::isnan(b)) return std::bit_cast<float>(std::bit_cast<std::uint32_t>(b) | 0x00400000u);
    return a + b;
}

// 0x089C5148 (a0 = object, a1 / a2 = a count, a3 = first of `count` coordinate pairs, t0 = first of `count`
// coordinate pairs): asks 0x089A8B20 for a transform and tests it (1,0,0,0 / 0,1,0 / 1 at +0x00,+0x04,+0x08,+0x0C,
// +0x10,+0x14,+0x20); a non-identity one disables the offset path. Then 0x089A8BF4(object), a `count` * 0x1C byte
// block from 0x08B550E0, and one record per element: the pair, -1, 0,0,0x7F,0, and at +0x10/+0x14 either the pair
// plus the transform's +0x18/+0x1C, or 0x08B4AD64(sp, transform, pair); +0x18 = 0. Finally 0x08B555F8(block),
// 0x08B556A0(0, 0, 0x103, 0x101, 3, 0x103) and v0 = 0x08B55588(a1, a2).
void func_089C5148(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    const u32 argument1 = ctx.gpr[5];
    const u32 count_in = ctx.gpr[6];
    const u32 first_pairs = ctx.gpr[7];
    const u32 second_pairs = ctx.gpr[8];
    {
        SavedRegisters saved(ctx);
        GuestFrame frame(ctx, 0x70u);
        put(rt, frame.at(0x1Cu), argument1);
        put(rt, frame.at(0x20u), count_in);
        const u32 transform = call_set(rt, ctx, 0x089A8B20u, {self, argument1, count_in});
        put(rt, frame.at(0x14u), transform);
        const float one = 1.0f;
        put(rt, frame.at(0x18u), transform);  // delay slot of the first branch: stored whichever way it goes
        if (!(float_at(rt, transform) == one && float_at(rt, transform + 4u) == 0.0f &&
              float_at(rt, transform + 8u) == 0.0f && float_at(rt, transform + 0x0Cu) == 0.0f &&
              float_at(rt, transform + 0x10u) == one && float_at(rt, transform + 0x14u) == 0.0f &&
              float_at(rt, transform + 0x20u) == one)) {
            put(rt, frame.at(0x18u), 0u);
        }
        (void)call_set(rt, ctx, 0x089A8BF4u, {self});
        const u32 count = word(rt, frame.at(0x20u));
        u32 block = call_set(rt, ctx, 0x08B550E0u, {(count << 5u) - (count << 2u)});
        if (signed_of(word(rt, frame.at(0x20u))) > 0) {
            put(rt, frame.at(0x10u), 0u);
            for (u32 index = 0u;; ++index) {  // the pointers advance by themselves; only the exit test reads the frame
                const u32 input = second_pairs + 8u * index;
                const u32 record = block + 0x1Cu * index;
                put_float(rt, record, float_at(rt, input));
                put_float(rt, record + 4u, float_at(rt, input + 4u));
                put(rt, record + 8u, 0xFFFFFFFFu);
                const u32 marker = record + 0x0Cu;
                put8(rt, marker, 0u);
                put8(rt, marker + 1u, 0u);
                put8(rt, marker + 2u, 0x7Fu);
                put8(rt, marker + 3u, 0u);
                const u32 offset_source = word(rt, frame.at(0x18u));
                if (offset_source != 0u) {
                    put_float(rt, frame.at(0u), fadd_o(float_at(rt, first_pairs + 8u * index), float_at(rt, offset_source + 0x18u)));
                    put_float(rt, frame.at(4u), fadd_o(float_at(rt, first_pairs + 8u * index + 4u), float_at(rt, offset_source + 0x1Cu)));
                } else {
                    put(rt, frame.at(0x30u), block);
                    (void)call_set(rt, ctx, 0x08B4AD64u, {frame.at(0u), word(rt, frame.at(0x14u)), first_pairs + 8u * index});
                    block = word(rt, frame.at(0x30u));
                }
                const u32 next = word(rt, frame.at(0x10u)) + 1u;
                put(rt, frame.at(0x10u), next);
                put_float(rt, record + 0x10u, float_at(rt, frame.at(0u)));
                put_float(rt, record + 0x14u, float_at(rt, frame.at(4u)));
                put(rt, record + 0x18u, 0u);
                if (word(rt, frame.at(0x20u)) == next) break;
            }
        }
        (void)call_set(rt, ctx, 0x08B555F8u, {block});
        (void)call_set(rt, ctx, 0x08B556A0u, {0u, 0u, 0x103u, 0x101u, 3u, 0x103u});
        (void)call_set(rt, ctx, 0x08B55588u, {word(rt, frame.at(0x1Cu)), word(rt, frame.at(0x20u))});
    }
}

} // namespace
} // namespace big_089C5148
} // namespace gt::game
GT_DECOMP(0x089C5148u, gt::game::big_089C5148::func_089C5148, gt::ReturnKind::Word);

