// Big function 0x08B07048 (see the comment below). Written by hand from `tools.disasm`; drafted by the equivalence fuzzer's
// batch 265 and re-read against the asm.
#include "decomp_registry.hpp"
#include "gt/game/hot_common.hpp"
#include "guest_call.hpp"

#include <bit>
#include <cstdint>
#include <initializer_list>

namespace gt::game {
namespace big_08B07048 {
namespace {

using namespace gt::game::hot;
using psprecomp::AllegrexContext;
using psprecomp::Runtime;
using u32 = std::uint32_t;

inline void take(AllegrexContext &ctx, const GuestResult &result) {
    ctx.gpr[2] = result.v0;
    ctx.gpr[3] = result.v1;
    ctx.fpr[0] = result.f0;
}
// A guest call whose v0 / v1 / f0 stay in the registers like the original's (the next instruction reads them).
inline GuestResult call_keep(Runtime &rt, AllegrexContext &ctx, u32 address, std::initializer_list<u32> arguments,
                             std::initializer_list<float> floats) {
    const GuestResult result = call_guest(rt, ctx, address, arguments, floats);
    take(ctx, result);
    return result;
}
// A guest call with the argument registers set like the original sets them before the jal; v0 = its result.
inline u32 call_set(Runtime &rt, AllegrexContext &ctx, u32 address, std::initializer_list<u32> arguments) {
    return call_keep(rt, ctx, address, arguments, {}).v0;
}
inline GuestResult call_setf(Runtime &rt, AllegrexContext &ctx, u32 address, std::initializer_list<u32> arguments,
                             std::initializer_list<float> floats) {
    return call_keep(rt, ctx, address, arguments, floats);
}

// A MIPS `ins` (bitfield insert): `width` bits of `source` go to bit `at` of `value`.
inline u32 insert_bits(u32 value, u32 source, unsigned at, unsigned width) {
    const u32 mask = ((1u << width) - 1u) << at;
    return (value & ~mask) | ((source << at) & mask);
}

// 0x08B07048 (a0 = record table, a1 / a2 / a3 / t0 / t1 / t2 = arguments, f12 / f13 floats) -> the record count
// plus the three records written (count + 3, or count + 2 on the zero reach). func_08B06C10 answers how many 0x70-byte
// records the table already holds; the new ones are appended at base + count * 0x70. Each record gets three words at
// +0 / +4 / +8 (a vector func_08B0562C fills into the frame), 8-byte objects from func_08BAE2B0 at +0xC, +0x18, +0x24
// (built from func_08BAE264 / func_08BAE364 / func_08C4ACC8 over func_08BDCCB8 pairs, func_08C46D64 and the pointer
// func_08BAE2FC / func_08BAC428 wrap), the floats at +0x60..+0x68 (the caller's reach, func_08B061D8's answer, and
// -FLT_MAX or zero) and a packed word at +0x6C (0xFFF, then t1 and t2 in 10-bit fields). The third record's reach is
// the float at a2 + 4 * count + 0x30, negated when negative; when it is zero only a zero float at a2 + 4 * count + 0x3C
// is written and the count + 2 returned. func_08B06978 closes every record. Drafted from the asm with the recompiled
// unit read as a register-flow aid, then transcribed in the asm's own order: every frame word the asm reloads after a
// call (the arguments it spilled, the count it re-reads, the pair it hands func_08C4ACC8) is read back here too, and at
// the same point, because a callee may write the caller's frame and the proof compares it at every call.
// Shape: a2 -> {+0xC / +0x18 / +0x20 / +0x24 handed to the helpers, +0x30 reach, +0x34..+0x3C per-record floats,
// +4 * count table}; a0 is the record table the appended records write (0x70 bytes each).
void func_08B07048(Runtime &rt, AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x160u);
    const auto at = [&](u32 offset) { return frame.at(offset); };
    const u32 base = ctx.gpr[4];
    const u32 arg_a1 = ctx.gpr[5];
    const u32 shape = ctx.gpr[6];
    const u32 arg_a3 = ctx.gpr[7];
    const u32 arg_t0 = ctx.gpr[8];
    const u32 arg_t1 = ctx.gpr[9];
    const u32 arg_t2 = ctx.gpr[10];
    const float arg_f12 = ctx.fpr[12];
    const float arg_f13 = ctx.fpr[13];
    const float kBack = std::bit_cast<float>(0xFF7FFFFFu);  // the asm's f20, -FLT_MAX

    // The three arguments it reloads after the first call are spilled across it.
    put(rt, at(0x108u), arg_a1);
    put(rt, at(0x10Cu), arg_t1);
    put(rt, at(0x110u), arg_t2);
    // func_08C4AC68(shape + 0x24): what it answers is the argument the second func_08BDCCB8 call passes (s1).
    const u32 carried = call_keep(rt, ctx, 0x08C4AC68u, {shape + 0x24u}, {}).v0;
    const u32 count = call_setf(rt, ctx, 0x08B06C10u,
                                {base, word(rt, at(0x108u)), shape, arg_a3, arg_t0, word(rt, at(0x10Cu)),
                                 word(rt, at(0x110u))},
                                {arg_f12, arg_f13}).v0;
    put(rt, at(0x100u), count);
    const u32 appended = base + count * 0x70u;  // fp: the first appended record
    // Two vectors of three words that every record writer reads from the frame.
    (void)call_set(rt, ctx, 0x08B0562Cu, {shape, at(0x7Cu), at(0x88u)});
    GuestResult pair = call_keep(rt, ctx, 0x08BDCCB8u, {shape + 0xCu, shape}, {});
    put(rt, at(0xF0u), pair.v0);
    put(rt, at(0x74u), pair.v0);
    put(rt, at(0x104u), shape + 0x18u);
    // The count is re-read here (s3 = it * 4 + shape): the per-record floats come from that table.
    const u32 table_step = word(rt, at(0x100u)) * 4u;
    const u32 indexed = table_step + shape;
    put(rt, at(0xF4u), pair.v1);
    put(rt, at(0x114u), table_step);
    put(rt, at(0x78u), pair.v1);
    (void)call_set(rt, ctx, 0x08BAE2FCu, {at(0x94u), pair.v0, pair.v1});
    pair = call_keep(rt, ctx, 0x08BDCCB8u, {word(rt, at(0x104u)), carried}, {});
    const u32 second = appended + 0x70u;  // s1
    put(rt, at(0xF0u), pair.v0);
    put(rt, at(0xF4u), pair.v1);
    put(rt, at(0x6Cu), pair.v0);
    put(rt, at(0x70u), pair.v1);
    (void)call_set(rt, ctx, 0x08BAE2FCu, {at(0xA0u), pair.v0, pair.v1});
    pair = call_keep(rt, ctx, 0x08BDCCB8u, {at(0xA0u), arg_t0 + 0x20u}, {});
    put(rt, at(0x54u), pair.v0);
    put(rt, at(0x58u), pair.v1);
    put(rt, at(0xF0u), pair.v0);
    put(rt, at(0xF4u), pair.v1);
    pair = call_keep(rt, ctx, 0x08C4AC70u, {at(0x54u), arg_a3 + 0x20u}, {});
    put(rt, at(0x5Cu), pair.v0);
    put(rt, at(0x60u), pair.v1);
    put(rt, at(0xF0u), pair.v0);
    put(rt, at(0xF4u), pair.v1);
    const GuestResult boxed = call_keep(rt, ctx, 0x08C4ACACu, {at(0x5Cu), at(0x94u)}, {});
    put(rt, at(0x68u), boxed.v1);
    put(rt, at(0x64u), boxed.v0);
    put(rt, at(0xF0u), boxed.v0);
    put(rt, at(0xF4u), boxed.v1);
    // The two words behind the pointer it answered (a2 = the second one; a1 in the jal's delay slot).
    const u32 behind = word(rt, boxed.v0);
    (void)call_set(rt, ctx, 0x08BAE2FCu, {at(0xDCu), word(rt, behind), word(rt, behind + 4u)});
    (void)call_set(rt, ctx, 0x08BAC428u, {at(0xD0u), at(0xDCu), word(rt, boxed.v0 + 4u)});
    (void)call_set(rt, ctx, 0x08BAC428u, {at(0xACu), at(0xD0u), word(rt, at(0x68u))});
    // The tail of one record: func_08B061D8's float at +0x64 (its f12 / f13 / f14 arguments), the packed word at
    // +0x6C (0xFFF, then t1 and t2 in 10-bit fields, read back from the frame like the asm) and func_08B06978, whose
    // fourth argument is the spilled a1 read back. The caller writes +0x60 / +0x68 first.
    const auto pack = [&](u32 record, float extra) {
        const float amount = call_setf(rt, ctx, 0x08B061D8u, {record, arg_a3, arg_t0}, {arg_f12, arg_f13, extra}).f0;
        put_float(rt, record + 0x64u, amount);
        u32 packed = word(rt, record + 0x6Cu) & ~0xFFFu;
        packed = insert_bits(packed, 0xFFFu, 0u, 12u);
        packed = insert_bits(packed, word(rt, at(0x10Cu)), 12u, 10u);
        packed = insert_bits(packed, word(rt, at(0x110u)), 22u, 10u);
        put(rt, record + 0x6Cu, packed);
        (void)call_set(rt, ctx, 0x08B06978u, {record, arg_a3, arg_t0, word(rt, at(0x108u))});
    };

    // First record.
    put(rt, appended + 0x00u, word(rt, at(0x7Cu)));
    put(rt, appended + 0x04u, word(rt, at(0x80u)));
    put(rt, appended + 0x08u, word(rt, at(0x84u)));
    pair = call_keep(rt, ctx, 0x08BAE264u, {at(0x94u), at(0x7Cu)}, {});
    put(rt, at(0xF4u), pair.v1);
    put(rt, at(0x50u), pair.v1);
    put(rt, at(0xF0u), pair.v0);
    put(rt, at(0x4Cu), pair.v0);
    (void)call_set(rt, ctx, 0x08BAE2B0u, {appended + 0x0Cu, pair.v0, pair.v1});
    const u32 joined = call_set(rt, ctx, 0x08C46D64u, {at(0x7Cu)});
    put(rt, at(0x18u), joined);
    (void)call_set(rt, ctx, 0x08BAE364u, {appended + 0x18u, joined});
    pair = call_keep(rt, ctx, 0x08BAE264u, {at(0xA0u), at(0x7Cu)}, {});
    put(rt, at(0x48u), pair.v1);
    put(rt, at(0xF4u), pair.v1);
    put(rt, at(0x44u), pair.v0);
    put(rt, at(0xF0u), pair.v0);
    const u32 box = call_set(rt, ctx, 0x08C4ACC8u, {at(0x44u), at(0x7Cu), pair.v1});
    put(rt, at(0x14u), box);
    (void)call_set(rt, ctx, 0x08BAE2B0u, {at(0xDCu), word(rt, box), word(rt, box + 4u)});
    (void)call_set(rt, ctx, 0x08BAE364u, {appended + 0x24u, at(0xDCu)});
    {
        const float colour = float_at(rt, indexed + 0x34u);
        put_float(rt, appended + 0x68u, kBack);
        put_float(rt, appended + 0x60u, colour);
        pack(appended, call_setf(rt, ctx, 0x08BBBEC4u, {at(0xACu), at(0x7Cu)}, {}).f0);
    }

    // Second record (s1 = fp + 0x70).
    put(rt, second + 0x00u, word(rt, at(0x88u)));
    put(rt, second + 0x04u, word(rt, at(0x8Cu)));
    put(rt, second + 0x08u, word(rt, at(0x90u)));
    pair = call_keep(rt, ctx, 0x08BAE264u, {at(0x94u), at(0x88u)}, {});
    put(rt, at(0xF4u), pair.v1);
    put(rt, at(0x40u), pair.v1);
    put(rt, at(0xF0u), pair.v0);
    put(rt, at(0x3Cu), pair.v0);
    (void)call_set(rt, ctx, 0x08BAE2B0u, {second + 0x0Cu, pair.v0, pair.v1});
    const u32 joined_second = call_set(rt, ctx, 0x08C46D64u, {at(0x88u)});
    put(rt, at(0x10u), joined_second);
    (void)call_set(rt, ctx, 0x08BAE364u, {second + 0x18u, joined_second});
    pair = call_keep(rt, ctx, 0x08BAE264u, {at(0xA0u), at(0x88u)}, {});
    put(rt, at(0x38u), pair.v1);
    put(rt, at(0xF4u), pair.v1);
    put(rt, at(0x34u), pair.v0);
    put(rt, at(0xF0u), pair.v0);
    const u32 box_second = call_set(rt, ctx, 0x08C4ACC8u, {at(0x34u), at(0x88u), pair.v1});
    put(rt, at(0x0Cu), box_second);
    (void)call_set(rt, ctx, 0x08BAE2B0u, {at(0xDCu), word(rt, box_second), word(rt, box_second + 4u)});
    (void)call_set(rt, ctx, 0x08BAE364u, {second + 0x24u, at(0xDCu)});
    {
        const float colour = float_at(rt, indexed + 0x38u);
        put_float(rt, second + 0x68u, kBack);
        put_float(rt, second + 0x60u, colour);
        pack(second, call_setf(rt, ctx, 0x08BBBEC4u, {at(0xACu), at(0x88u)}, {}).f0);
    }

    float reach = float_at(rt, shape + 0x30u);
    if (reach == 0.0f) {
        const u32 reached = word(rt, at(0x100u));  // the count the asm re-reads for the zero reach's index
        put_float(rt, shape + (reached + 2u) * 4u + 0x34u, 0.0f);
        ctx.gpr[2] = reached + 2u;
        ctx.gpr[3] = reached + 2u;
        return;
    }
    pair = call_keep(rt, ctx, 0x08BDCCB8u, {word(rt, at(0x104u)), at(0x88u)}, {});
    put(rt, at(0xF0u), pair.v0);
    put(rt, at(0xF4u), pair.v1);
    put(rt, at(0x2Cu), pair.v0);
    put(rt, at(0x30u), pair.v1);
    (void)call_set(rt, ctx, 0x08BAE2FCu, {at(0xB8u), pair.v0, pair.v1});
    if (reach < 0.0f) {
        reach = -reach;
        const u32 mirrored = call_set(rt, ctx, 0x08C46D64u, {at(0x7Cu)});
        put(rt, at(0x8u), mirrored);
        (void)call_set(rt, ctx, 0x08BAE364u, {at(0xC4u), mirrored});
    } else {
        put(rt, at(0xC4u), word(rt, at(0x7Cu)));
        put(rt, at(0xC8u), word(rt, at(0x80u)));
        put(rt, at(0xCCu), word(rt, at(0x84u)));
    }
    // Third record (s0 = fp + 0xE0), its three words the pair above (or its copy) left in the frame.
    const u32 third = appended + 0xE0u;
    put(rt, third + 0x00u, word(rt, at(0xC4u)));
    put(rt, third + 0x04u, word(rt, at(0xC8u)));
    put(rt, third + 0x08u, word(rt, at(0xCCu)));
    pair = call_keep(rt, ctx, 0x08BAE264u, {at(0xB8u), at(0xC4u)}, {});
    put(rt, at(0x28u), pair.v1);
    put(rt, at(0xF4u), pair.v1);
    put(rt, at(0x24u), pair.v0);
    put(rt, at(0xF0u), pair.v0);
    (void)call_set(rt, ctx, 0x08BAE2B0u, {third + 0x0Cu, pair.v0, pair.v1});
    const u32 joined_third = call_set(rt, ctx, 0x08C46D64u, {at(0xC4u)});
    put(rt, at(0x4u), joined_third);
    (void)call_set(rt, ctx, 0x08BAE364u, {third + 0x18u, joined_third});
    pair = call_keep(rt, ctx, 0x08BAE264u, {at(0xB8u), at(0xC4u)}, {});
    put(rt, at(0x20u), pair.v1);
    put(rt, at(0xF4u), pair.v1);
    put(rt, at(0x1Cu), pair.v0);
    put(rt, at(0xF0u), pair.v0);
    const u32 box_third = call_set(rt, ctx, 0x08C4ACC8u, {at(0x1Cu), at(0xC4u), pair.v1});
    put(rt, at(0x0u), box_third);
    (void)call_set(rt, ctx, 0x08BAE2B0u, {at(0xDCu), word(rt, box_third), word(rt, box_third + 4u)});
    (void)call_set(rt, ctx, 0x08BAE364u, {third + 0x24u, at(0xDCu)});
    {
        const float colour = float_at(rt, word(rt, at(0x114u)) + shape + 0x3Cu);  // the step re-read, like the asm
        put_float(rt, third + 0x60u, colour);
        put_float(rt, third + 0x68u, 0.0f);
        pack(third, reach);
    }
    const u32 total = word(rt, at(0x100u)) + 3u;  // the count the asm re-reads in the epilogue
    ctx.gpr[2] = total;
    ctx.gpr[3] = total;
}

} // namespace
} // namespace big_08B07048
} // namespace gt::game

GT_DECOMP(0x08B07048u, gt::game::big_08B07048::func_08B07048, gt::ReturnKind::Word);
