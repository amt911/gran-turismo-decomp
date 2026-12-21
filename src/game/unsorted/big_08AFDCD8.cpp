// 0x08AFDCD8 (a0 = object, a1..a3 / t1 / t3 = passed on, t0 = the vector table, t2 = the other object; stack +0 =
// the slot index of the other object, +4 = an in/out word the record creator writes, +8 = a mask of vector indices to
// skip), rewritten from the asm. Walks the vector-index pairs of the other object's slot (other[0xD8] + index * 0x200 +
// 0x80, the 5-bit count at +0x1FC, the pairs from +0x1C0): a pair with either index masked is skipped; otherwise a
// segment is built from the two table vectors (0x08C45F44, 0x08C46658), 0x08B032A8 and 0x08B036F8 place it, the
// parameter at frame + 0x2C is clamped into [frame + 0x20, frame + 0x24], a placement is built from the object's and
// the other's frames (the 0x08C45EA8 ... 0x08BAC428 chain) and 0x08B01F0C creates the record: a 0 answer ends the
// walk, otherwise the record's +0x30 / +0x24 / +0x28 / +0x2C are filled from the two objects' bodies (+0xD8). v0 is
// the word at stack +4 on every exit. Several of the helper calls take or return an 8-byte pair in a1/a2 and v0/v1.
#include "decomp_registry.hpp"
#include "gt/game/hot_common.hpp"
#include "guest_call.hpp"

#include <bit>
#include <cstdint>
#include <initializer_list>

namespace gt::game {
namespace big_08AFDCD8 {
namespace {

using namespace gt::game::hot;
using psprecomp::AllegrexContext;
using psprecomp::Runtime;
using u32 = std::uint32_t;
using s32 = std::int32_t;

GuestResult call(Runtime &rt, AllegrexContext &ctx, u32 target, std::initializer_list<u32> arguments) {
    const GuestResult result = call_guest(rt, ctx, target, arguments, {});
    ctx.gpr[2] = result.v0;
    ctx.gpr[3] = result.v1;
    ctx.fpr[0] = result.f0;
    return result;
}

void copy_word(Runtime &rt, u32 to, u32 from) { put(rt, to, word(rt, from)); }

void func_08AFDCD8(Runtime &rt, AllegrexContext &ctx) {
    const u32 entry_sp = ctx.gpr[29];
    const u32 object = ctx.gpr[4];
    const u32 arg1 = ctx.gpr[5];
    const u32 arg2 = ctx.gpr[6];
    const u32 arg3 = ctx.gpr[7];
    const u32 table = ctx.gpr[8];
    const u32 arg5 = ctx.gpr[9];
    const u32 other = ctx.gpr[10];
    const u32 arg7 = ctx.gpr[11];
    const u32 slot_index = word(rt, entry_sp);
    const u32 result_word = entry_sp + 4u;
    const u32 mask = word(rt, entry_sp + 8u);
    GuestFrame frame(ctx, 0x160u);

    const u32 slot = word(rt, other + 0xD8u) + (slot_index << 9) + 0x80u;
    const u32 object_slot = word(rt, object + 0xD8u) + (arg3 << 9) + 0x80u;
    const auto count_of = [&] { return static_cast<s32>((word(rt, slot + 0x1FCu) >> 25) & 31u); };

    if (count_of() > 0) {
        u32 entries = slot + 0x1C0u;
        for (s32 pair = 0; pair < count_of(); ++pair, entries += 2u) {
            const u32 first_index = rt.memory().load8(entries);
            const u32 second_index = rt.memory().load8(entries + 1u);
            if (((1u << (first_index & 31u)) & mask) != 0u) continue;
            if ((mask & (1u << (second_index & 31u))) != 0u) continue;
            const u32 first_vector = table + (first_index << 4);
            const u32 second_vector = table + (second_index << 4);

            const GuestResult segment = call(rt, ctx, 0x08C45F44u, {second_vector, first_vector});
            put(rt, frame.at(0x1Cu), frame.at(0x60u));
            put(rt, frame.at(0x60u), segment.v0);
            put(rt, frame.at(0x64u), segment.v1);
            call(rt, ctx, 0x08C46658u, {frame.at(0xD4u), segment.v0, segment.v1, frame.at(0x60u)});
            copy_word(rt, frame.at(0x80u), frame.at(0xD4u));
            copy_word(rt, frame.at(0x84u), frame.at(0xD8u));
            copy_word(rt, frame.at(0x88u), frame.at(0xDCu));
            if (call(rt, ctx, 0x08B032A8u, {object_slot, first_vector, frame.at(0x80u), frame.at(0x20u), frame.at(0x24u)})
                    .v0 == 0u)
                continue;

            copy_word(rt, frame.at(0x74u), first_vector);
            copy_word(rt, frame.at(0x78u), first_vector + 4u);
            copy_word(rt, frame.at(0x7Cu), first_vector + 8u);
            put(rt, frame.at(0x18u), first_vector);
            const u32 hit = call(rt, ctx, 0x08B036F8u,
                                 {object_slot, arg5, frame.at(0x74u), frame.at(0x80u),
                                  frame.at(0x28u), frame.at(0x8Cu), frame.at(0x2Cu)}).v0;
            if (static_cast<s32>(hit) < 0) continue;

            if (float_at(rt, frame.at(0x2Cu)) < float_at(rt, frame.at(0x20u))) copy_word(rt, frame.at(0x2Cu), frame.at(0x20u));
            if (float_at(rt, frame.at(0x24u)) < float_at(rt, frame.at(0x2Cu))) copy_word(rt, frame.at(0x2Cu), frame.at(0x24u));

            put(rt, frame.at(0x14u), first_vector);
            // 0x08C45EA8 returns (a0, the bits of f12): f12 is the clamped parameter the asm just loaded from frame + 0x2C.
            const float parameter = float_at(rt, frame.at(0x2Cu));
            ctx.fpr[12] = parameter;
            const GuestResult point = call_guest(rt, ctx, 0x08C45EA8u, {frame.at(0x80u)}, {parameter});
            ctx.gpr[2] = point.v0;
            ctx.gpr[3] = point.v1;
            put(rt, frame.at(0x48u), point.v0);
            put(rt, frame.at(0x4Cu), point.v1);
            const GuestResult shifted = call(rt, ctx, 0x08C46048u, {frame.at(0x14u), frame.at(0x48u)});
            put(rt, frame.at(0x50u), shifted.v0);
            put(rt, frame.at(0x54u), shifted.v1);
            const GuestResult node = call(rt, ctx, 0x08C45F30u, {object, frame.at(0x50u)});
            put(rt, frame.at(0x58u), node.v0);
            put(rt, frame.at(0x5Cu), node.v1);
            const u32 position = word(rt, word(rt, node.v1));
            copy_word(rt, frame.at(0xC8u), position);
            copy_word(rt, frame.at(0xCCu), position + 4u);
            copy_word(rt, frame.at(0xD0u), position + 8u);
            const u32 extent = word(rt, node.v1 + 4u);
            call(rt, ctx, 0x08BBBECCu, {frame.at(0xD4u), word(rt, extent), extent + 4u});
            call(rt, ctx, 0x08BAE2FCu, {frame.at(0xBCu), frame.at(0xC8u), frame.at(0xD4u)});
            call(rt, ctx, 0x08BAC284u, {frame.at(0x98u), word(rt, frame.at(0x58u)), frame.at(0xBCu)});
            const GuestResult basis = call(rt, ctx, 0x08BDCCB8u, {frame.at(0x98u), object + 0x20u});
            put(rt, frame.at(0x40u), basis.v0);
            put(rt, frame.at(0x44u), basis.v1);
            call(rt, ctx, 0x08BAE2FCu, {frame.at(0xA4u), basis.v0, basis.v1});
            const GuestResult world = call(rt, ctx, 0x08BAE278u, {object, frame.at(0x8Cu)});
            put(rt, frame.at(0x3Cu), world.v1);
            put(rt, frame.at(0x38u), world.v0);
            const u32 placed = call(rt, ctx, 0x08BAE28Cu, {frame.at(0x38u)}).v0;
            put(rt, frame.at(0x10u), placed);
            call(rt, ctx, 0x08BAC284u, {frame.at(0xD4u), word(rt, placed), word(rt, placed + 4u)});
            call(rt, ctx, 0x08BAE364u, {frame.at(0xB0u), frame.at(0xD4u)});
            const GuestResult other_basis = call(rt, ctx, 0x08BAC270u, {frame.at(0xA4u), other + 0x20u});
            put(rt, frame.at(0x30u), other_basis.v0);
            put(rt, frame.at(0x34u), other_basis.v1);
            call(rt, ctx, 0x08BAC428u, {frame.at(0x68u), other_basis.v0, other_basis.v1});

            put(rt, frame.at(0u), slot_index);
            put(rt, frame.at(8u), frame.at(0x68u));
            put(rt, frame.at(4u), static_cast<u32>(pair));
            put(rt, frame.at(0xCu), frame.at(0xB0u));
            const u32 record = call(rt, ctx, 0x08B01F0Cu,
                                    {arg1, result_word, 2u, arg2, arg3, hit, frame.at(0x98u), arg7}).v0;
            if (record == 0u) break;
            copy_word(rt, record + 0x30u, frame.at(0x28u));
            const float half = std::bit_cast<float>(0x3F000000u);
            u32 mine = word(rt, object + 0xD8u);
            u32 theirs = word(rt, other + 0xD8u);
            const float sum_a = float_at(rt, mine + 0x68u) + float_at(rt, theirs + 0x68u);
            const float sum_b = float_at(rt, mine + 0x64u) + float_at(rt, theirs + 0x64u);
            put_float(rt, record + 0x24u, psp_mul(sum_a, half));
            put_float(rt, record + 0x28u, psp_mul(sum_b, half));
            mine = word(rt, object + 0xD8u);
            theirs = word(rt, other + 0xD8u);
            put_float(rt, record + 0x2Cu, psp_mul(float_at(rt, mine + 0x6Cu), float_at(rt, theirs + 0x6Cu)));
        }
    }
    ctx.gpr[2] = word(rt, result_word);
}

} // namespace
} // namespace big_08AFDCD8
} // namespace gt::game

GT_DECOMP(0x08AFDCD8u, gt::game::big_08AFDCD8::func_08AFDCD8, gt::ReturnKind::Word);
