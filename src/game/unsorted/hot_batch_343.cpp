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
} // namespace
} // namespace hot_batch_343
} // namespace gt::game

#define HOT343(address, name, kind) GT_DECOMP(address, gt::game::hot_batch_343::name, gt::ReturnKind::kind)
