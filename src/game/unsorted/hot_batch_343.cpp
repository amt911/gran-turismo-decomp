// Hot batch 343: functions still recompiled (picked with `tools.next_leaves --ready`), written as structured C from
// `tools.disasm` and verified by synthetic cases: record decoders (bytes into floats and integers), a
// curve evaluator, a power-of-two scaling, searches over arrays of words / pointers that unroll by four, a byte-table record conversion (two copies of
// one routine with a shifted argument list) and short functions that call others.
// The callee-saved registers are set where the asm sets them, because a callee may read them, and put back at the end (the
// original saves and restores them). `v0` ends as the asm leaves it: the last call's result or a loaded value.
// No names: none has evidence.
#include "decomp_registry.hpp"
#include "gt/game/hot_common.hpp"
#include "guest_call.hpp"

#include <algorithm>
#include <bit>
#include <cstdint>
#include <initializer_list>

namespace gt::game {
namespace hot_batch_343 {
namespace {

using namespace gt::game::hot;
using psprecomp::AllegrexContext;
using psprecomp::Runtime;
using u32 = std::uint32_t;
using s32 = std::int32_t;

// The same with float arguments ($f12, ...); afterwards v0 / v1 / f0 are the callee's.
float call_float(Runtime &rt, AllegrexContext &ctx, u32 target, std::initializer_list<u32> arguments,
                 std::initializer_list<float> floats) {
    const GuestResult result = call_guest(rt, ctx, target, arguments, floats);
    ctx.gpr[2] = result.v0;
    ctx.gpr[3] = result.v1;
    ctx.fpr[0] = result.f0;
    return result.f0;
}
u32 byte_at(Runtime &rt, u32 address) { return rt.memory().load8(address); }
u32 half_at(Runtime &rt, u32 address) { return rt.memory().load16(address); }
void set_byte(Runtime &rt, u32 address, u32 value) { rt.memory().store8(address, static_cast<std::uint8_t>(value)); }
void set_half(Runtime &rt, u32 address, u32 value) { rt.memory().store16(address, static_cast<std::uint16_t>(value)); }

// The callee-saved registers s0-s7: the original saves and restores them, so the body may set them (a callee reads them
// through the context) and they come back as they were.
class SavedRegisters {
public:
    explicit SavedRegisters(AllegrexContext &ctx) : ctx_(ctx) {
        for (unsigned i = 0u; i < 8u; ++i) saved_[i] = ctx.gpr[16u + i];
    }
    ~SavedRegisters() {
        for (unsigned i = 0u; i < 8u; ++i) ctx_.gpr[16u + i] = saved_[i];
    }
    SavedRegisters(const SavedRegisters &) = delete;
    SavedRegisters &operator=(const SavedRegisters &) = delete;

private:
    AllegrexContext &ctx_;
    u32 saved_[8];
};

// The search over an array that unrolls by four: the first element at `first` (elements of 1 << shift bytes) that `matches`,
// else `last`. Fewer than four elements are looked at by their count (0 or less: none).
template <unsigned kShift, typename Match>
u32 search_unrolled(u32 first, u32 last, Match matches) {
    const s32 blocks = static_cast<s32>(last - first) >> (kShift + 2u);
    u32 cursor = first;
    for (s32 block = 0; block < blocks; ++block) {
        for (u32 lane = 0u; lane < 4u; ++lane) {
            if (matches(cursor)) return cursor;
            cursor += 1u << kShift;
        }
    }
    const s32 remaining = static_cast<s32>(last - cursor) >> kShift;
    for (s32 index = 0; index < remaining && index < 3; ++index) {
        if (matches(cursor)) return cursor;
        cursor += 1u << kShift;
    }
    return last;
}

// 0x08BB1180: the first word in [a0, a1) equal to the word a2 points at.
void func_08BB1180(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 value_address = ctx.gpr[6];
    ctx.gpr[2] = search_unrolled<2u>(ctx.gpr[4], ctx.gpr[5], [&](u32 element) { return word(rt, element) == word(rt, value_address); });
}
// 0x08C40938: the first pointer in [a0, a1) whose target has the halfword a2 at +4.
void func_08C40938(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 wanted = ctx.gpr[6];
    ctx.gpr[2] = search_unrolled<2u>(ctx.gpr[4], ctx.gpr[5], [&](u32 element) { return half_at(rt, word(rt, element) + 4u) == wanted; });
}
// 0x08C3FC14: the first element of 8 bytes in [a0, a1) whose word at the offset (word +4 of a2) equals the word a2 points at.
void func_08C3FC14(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 wanted = word(rt, ctx.gpr[6]);
    const u32 offset = word(rt, ctx.gpr[6] + 4u);
    ctx.gpr[2] = search_unrolled<3u>(ctx.gpr[4], ctx.gpr[5], [&](u32 element) { return word(rt, element + offset) == wanted; });
}

// A record conversion by byte tables: runs of bytes copied from the first source (kind 0) or the second (kind 2) to the
// destination, and constant bytes (kind 1: the value is in `source`). 31 runs, 127 bytes; the same for both functions.
struct ByteRun {
    std::uint8_t destination;
    std::uint8_t source;
    std::uint8_t count;
    std::uint8_t kind;
};
constexpr ByteRun kByteRuns[] = {
    {0, 1, 1, 0}, {2, 10, 1, 0}, {8, 8, 1, 1}, {1, 0, 1, 0}, {16, 11, 15, 0}, {9, 6, 1, 1}, {31, 26, 1, 0}, {32, 39, 6, 0}, {48, 45, 6, 0}, {64, 57, 5, 0}, {10, 6, 1, 1}, {69, 62, 1, 0}, {40, 63, 6, 0}, {56, 69, 6, 0}, {72, 81, 5, 0}, {11, 4, 1, 1}, {77, 86, 1, 0}, {92, 2, 7, 0}, {12, 6, 1, 1}, {99, 9, 1, 0}, {80, 27, 12, 0}, {3, 87, 2, 0}, {15, 8, 1, 1}, {5, 89, 2, 0}, {148, 91, 16, 0}, {164, 115, 8, 0}, {100, 0, 10, 2}, {110, 13, 5, 2}, {120, 10, 1, 2}, {121, 12, 1, 2}, {122, 11, 1, 2}
};
// Returns the last byte read, which the original leaves in v0.
u32 convert_record(Runtime &rt, u32 destination, u32 first_source, u32 second_source) {
    u32 last_read = 0u;
    for (const ByteRun &run : kByteRuns) {
        for (u32 index = 0u; index < run.count; ++index) {
            if (run.kind == 1u) {
                set_byte(rt, destination + run.destination + index, run.source);
            } else {
                last_read = byte_at(rt, (run.kind == 0u ? first_source : second_source) + run.source + index);
                set_byte(rt, destination + run.destination + index, last_read);
            }
        }
    }
    return last_read;
}
// 0x08B6ECC4: x * 2^n for the float f12 and the integer a0: zero, infinities and NaNs come back (doubled
// for the last two), a subnormal is scaled up by 2^25 first, the exponent field is rewritten when the result is normal, a result
// below the smallest normal is built by scaling the exponent (+ 25) and a huge or tiny one goes through 0x08B6EE30 with a constant.
void func_08B6ECC4(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x20u);
    float x = ctx.fpr[12];
    const s32 n = static_cast<s32>(ctx.gpr[4]);
    const auto finish = [&](float value) {
        ctx.fpr[12] = value;
        ctx.fpr[0] = value;
    };
    u32 pattern = std::bit_cast<u32>(x);
    const u32 magnitude = pattern & 0x7FFFFFFFu;
    if (magnitude == 0u) {
        ctx.fpr[0] = x;
        return;
    }
    const u32 exponent = magnitude >> 23;
    if (magnitude > 0x7F7FFFFFu) {
        finish(x + x);
        return;
    }
    s32 combined;
    if (magnitude > 0x007FFFFFu) {
        combined = static_cast<s32>(exponent) + n;
    } else {
        x = psp_mul(x, float_at(rt, 0x08CB65BCu));
        ctx.fpr[12] = x;
        pattern = std::bit_cast<u32>(x);
        const s32 scaled_exponent = static_cast<s32>((pattern >> 23) & 0xFFu) - 25;
        if (n < -50000) {
            finish(psp_mul(x, float_at(rt, 0x08CB65C0u)));
            return;
        }
        combined = scaled_exponent + n;
    }
    bool overflow = false;
    float constant = 0.0f;
    if (combined < 255) {
        if (combined > 0) {
            pattern = (pattern & ~(0xFFu << 23)) | (static_cast<u32>(combined) << 23);
            finish(std::bit_cast<float>(pattern));
            return;
        }
        if (combined < -22) {
            overflow = 50000 < n;
            constant = float_at(rt, overflow ? 0x08CB65C4u : 0x08CB65C0u);
        } else {
            pattern = (pattern & ~(0xFFu << 23)) | (static_cast<u32>(combined + 25) << 23);
            finish(psp_mul(std::bit_cast<float>(pattern), float_at(rt, 0x08CB65C8u)));
            return;
        }
    } else {
        constant = float_at(rt, 0x08CB65C4u);
    }
    ctx.fpr[20] = constant;
    ctx.fpr[13] = x;
    const float adjusted = call_float(rt, ctx, 0x08B6EE30u, {}, {constant, x});
    finish(psp_mul(adjusted, constant));
}

} // namespace
} // namespace hot_batch_343
} // namespace gt::game

#define HOT343(address, name, kind) GT_DECOMP(address, gt::game::hot_batch_343::name, gt::ReturnKind::kind)
HOT343(0x08BB1180u, func_08BB1180, Word);
HOT343(0x08C40938u, func_08C40938, Word);
HOT343(0x08C3FC14u, func_08C3FC14, Word);
HOT343(0x08B6ECC4u, func_08B6ECC4, Float);
