// 0x08850C74: an Adhoc script native (a0 = result slot, a1 = pointer to the Ref holding `self`, a2 = argc, a3 = argv).
// argv[0] is a Bool value object (vtable slot 0x3C, non-zero = true; default true), argv[1..4] are Float value objects
// (slot 0x54): the scales 1000.0f / 200.0f (defaults) and the divisors 1.0f / 1.0f (a given value other than 0 is inverted).
// `self` is cast to the class of the static getter 0x08854670 (0x088547C4 -> 0x08854718); its field +0x14 (0x08854678) is a
// record from which 0x088A5AF4 copies 0x100 bytes (the curve table) into the frame at sp + 0x28:
//   +0x00 / +0x04 floats (the two maxima), +0x0C u16 count at +0x0E, +0x0C u16 first sample at +0x0C (sp + 0x34), halfword
//   samples at sp + 0x38, float arrays at sp + 0x68 and sp + 0xC8.
// Two 0x804-byte tables ({count, then (x, y) float pairs}) are built from them, each wrapped by 0x08A44D9C into a Ref stored in
// slots 0 and 1 of the six-entry (0x08A98C1C, count 8) result table; the other slots take Float objects (0x08A87EEC): the two
// maxima, the first and last samples, and the two largest-y x positions. The table is assigned to a0.
// A null object reports the error 0x08A5BB7C and is dereferenced anyway, as the original does; every call goes through call_keep.
#include "decomp_registry.hpp"
#include "gt/game/hot_common.hpp"
#include "guest_call.hpp"

#include <bit>
#include <cstdint>
#include <initializer_list>

namespace gt::game {
namespace big_08850C74 {
namespace {

using namespace gt::game::hot;
using psprecomp::AllegrexContext;
using psprecomp::Runtime;
using u32 = std::uint32_t;
using s32 = std::int32_t;

constexpr u32 kCastSelf = 0x088547C4u;       // (out Ref, in Ref *)
constexpr u32 kRecordOf = 0x08854678u;       // (self) -> self + 0x14
constexpr u32 kCopyCurve = 0x088A5AF4u;      // (record, destination): copies 0x100 bytes
constexpr u32 kNewTable = 0x08A98C1Cu;       // (out Ref, count)
constexpr u32 kAllocate = 0x08B2B5E0u;
constexpr u32 kNewBuffer = 0x08A44D9Cu;      // (out Ref, buffer, size, flag)
constexpr u32 kNewFloat = 0x08A87EECu;       // (out Ref; f12 = the value)
constexpr u32 kRefAssign = 0x08A5BAD8u;
constexpr u32 kRefRelease = 0x08A5B9ECu;
constexpr u32 kNullError = 0x08A5BB7Cu;
constexpr u32 kArgNullText = 0x08C9D394u;
constexpr u32 kSelfNullText = 0x08C9D3BCu;
constexpr u32 kTableBytes = 0x804u;

struct Result {
    u32 v0;
    float f0;
};

Result call_keepf(Runtime &rt, AllegrexContext &ctx, u32 target, std::initializer_list<u32> arguments,
                  std::initializer_list<float> float_arguments = {}) {
    const GuestResult result = call_guest(rt, ctx, target, arguments, float_arguments);
    ctx.gpr[2] = result.v0;
    ctx.gpr[3] = result.v1;
    ctx.fpr[0] = result.f0;
    return {result.v0, result.f0};
}
u32 call_keep(Runtime &rt, AllegrexContext &ctx, u32 target, std::initializer_list<u32> arguments) {
    return call_keepf(rt, ctx, target, arguments).v0;
}

float load_float(Runtime &rt, u32 address) { return std::bit_cast<float>(word(rt, address)); }
void store_float(Runtime &rt, u32 address, float value) { put(rt, address, std::bit_cast<u32>(value)); }
s32 load_half_signed(Runtime &rt, u32 address) {
    return static_cast<s32>(static_cast<std::int16_t>(rt.memory().load16(address)));
}
u32 load_half_unsigned(Runtime &rt, u32 address) { return rt.memory().load16(address); }

// An argv entry's virtual slot: `lw v1, 0(object)`, `lw v0, slot(v1)`, `jalr v0` with a0 = object (a null object is reported).
Result call_value_slot(Runtime &rt, AllegrexContext &ctx, u32 object, u32 slot) {
    if (object == 0u) call_keep(rt, ctx, kNullError, {kArgNullText});
    const u32 table = word(rt, object);
    const u32 method = word(rt, table + slot);
    ctx.gpr[3] = table;
    ctx.gpr[2] = method;
    return call_keepf(rt, ctx, method, {object});
}

// One of the two curve tables: {count, (x, y) pairs}; x = (sample - first) / (last - first), y = the float / scale. Returns the
// x of the largest y (0 when none is positive).
float build_curve(Runtime &rt, u32 table, u32 samples, u32 values, float scale, s32 count, float &best_x) {
    best_x = 0.0f;
    float best_y = 0.0f;
    const s32 first = load_half_signed(rt, samples);
    for (s32 index = 0; index < count; ++index) {
        const s32 sample = load_half_signed(rt, samples + 2u * static_cast<u32>(index));
        const u32 last = load_half_unsigned(rt, samples - 4u);
        const float x = static_cast<float>(sample - first) / static_cast<float>(static_cast<s32>(last) - first);
        const float y = load_float(rt, values + 4u * static_cast<u32>(index)) / scale;
        store_float(rt, table + 4u + 8u * static_cast<u32>(index), x);
        store_float(rt, table + 8u + 8u * static_cast<u32>(index), y);
        if (best_y < y) {
            best_x = x;
            best_y = y;
        }
    }
    return best_x;
}

void func_08850C74(Runtime &rt, AllegrexContext &ctx) {
    const u32 result_slot = ctx.gpr[4];
    const u32 self_ref = ctx.gpr[5];
    const s32 argc = static_cast<s32>(ctx.gpr[6]);
    const u32 argv = ctx.gpr[7];
    GuestFrame frame(ctx, 0x160u);

    bool flag = true;
    if (argc > 0) flag = call_value_slot(rt, ctx, word(rt, argv), 0x3Cu).v0 != 0u;
    float limit_a = 1000.0f;
    if (argc > 1) limit_a = call_value_slot(rt, ctx, word(rt, argv + 4u), 0x54u).f0;
    float limit_b = 200.0f;
    if (argc > 2) limit_b = call_value_slot(rt, ctx, word(rt, argv + 8u), 0x54u).f0;
    float divisor_a = 1.0f;
    if (argc > 3) {
        divisor_a = call_value_slot(rt, ctx, word(rt, argv + 0xCu), 0x54u).f0;
        if (divisor_a != 0.0f) divisor_a = 1.0f / divisor_a;
    }
    float divisor_b = 1.0f;
    if (argc > 4) {
        divisor_b = call_value_slot(rt, ctx, word(rt, argv + 0x10u), 0x54u).f0;
        if (divisor_b != 0.0f) divisor_b = 1.0f / divisor_b;
    }

    const u32 cast_ref = frame.at(0x20u);
    call_keep(rt, ctx, kCastSelf, {cast_ref, self_ref});
    const u32 self = word(rt, cast_ref);
    if (self == 0u) call_keep(rt, ctx, kNullError, {kSelfNullText});
    const u32 record = call_keep(rt, ctx, kRecordOf, {self});
    call_keep(rt, ctx, kRefRelease, {cast_ref});
    const u32 curve = frame.at(0x28u);
    call_keep(rt, ctx, kCopyCurve, {record, curve});
    const u32 table_ref = frame.at(0x24u);
    call_keep(rt, ctx, kNewTable, {table_ref, 8u});
    const u32 samples = frame.at(0x38u);
    const u32 count_word = load_half_unsigned(rt, frame.at(0x36u));
    const s32 count = static_cast<s32>(count_word);
    const u32 slots = word(rt, word(rt, table_ref) + 0x14u);

    // Table 0 (scale from the first float) and table 1 (from the second).
    float best_x_first = 0.0f;
    float best_x_second = 0.0f;
    for (u32 pass = 0u; pass < 2u; ++pass) {
        const u32 buffer = call_keep(rt, ctx, kAllocate, {kTableBytes});
        put(rt, buffer, count_word);
        const float maximum = load_float(rt, curve + 4u * pass);
        const float limit = pass == 0u ? limit_a : limit_b;
        float top = maximum;
        if (!flag && !(limit < maximum)) top = limit;
        const float scale = (pass == 0u ? divisor_a : divisor_b) * top;
        float best = 0.0f;
        if (count > 0) build_curve(rt, buffer, samples, frame.at(pass == 0u ? 0x68u : 0xC8u), scale, count, best);
        (pass == 0u ? best_x_first : best_x_second) = best;
        const u32 buffer_ref = frame.at(pass == 0u ? 0x1Cu : 0x18u);
        call_keep(rt, ctx, kNewBuffer, {buffer_ref, buffer, kTableBytes, 1u});
        const u32 slot = slots + 4u * pass;
        if (slot != buffer_ref) call_keep(rt, ctx, kRefAssign, {slot, word(rt, buffer_ref)});
        call_keep(rt, ctx, kRefRelease, {buffer_ref});
    }

    const float first_sample = count > 0 ? static_cast<float>(load_half_signed(rt, samples)) : 0.0f;
    const float values[6] = {load_float(rt, curve), load_float(rt, curve + 4u), first_sample,
                             static_cast<float>(load_half_unsigned(rt, frame.at(0x34u))), best_x_first, best_x_second};
    const u32 refs[6] = {frame.at(0x14u), frame.at(0x10u), frame.at(0x0Cu), frame.at(0x08u), frame.at(0x04u), frame.at(0u)};
    for (u32 index = 0u; index < 6u; ++index) {
        const u32 slot = slots + 8u + 4u * index;
        call_keepf(rt, ctx, kNewFloat, {refs[index]}, {values[index]});
        if (slot != refs[index]) call_keep(rt, ctx, kRefAssign, {slot, word(rt, refs[index])});
        call_keep(rt, ctx, kRefRelease, {refs[index]});
    }
    if (result_slot != table_ref) call_keep(rt, ctx, kRefAssign, {result_slot, word(rt, table_ref)});
    call_keep(rt, ctx, kRefRelease, {table_ref});
}

} // namespace
} // namespace big_08850C74
} // namespace gt::game

GT_DECOMP(0x08850C74u, gt::game::big_08850C74::func_08850C74, gt::ReturnKind::Word);
