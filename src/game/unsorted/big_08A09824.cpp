// Big function 0x08A09824 (a0 = self, f12 = position, clamped to [0, 1]): inserts the position into the knot vector at
// self+0xE8 (a vector of floats: begin, end), builds a temporary vector of rows * (knots + 1) 16-byte entries with the
// matching row duplicated, and assigns it to the vector at self+0x100. rows = the size of the vector at self+0xF4 plus
// one; the old knot count + 1 is the source's row length, the new one the destination's. A position that falls in a
// knot interval is inserted at that index (s7), a position past the last knot but not above 1.0 is appended.
// The a1 register is what the previous call left (the byte count after the allocation, the fill's total after it).
#include "decomp_registry.hpp"
#include "gt/game/hot_common.hpp"
#include "guest_call.hpp"

#include <cstdint>
#include <initializer_list>

namespace gt::game {
namespace big_08A09824 {
namespace {

using namespace gt::game::hot;
using psprecomp::AllegrexContext;
using psprecomp::Runtime;
using u32 = std::uint32_t;
using s32 = std::int32_t;

// A guest `jal`: the argument registers are set as the original sets them (what the call does not pass keeps the
// value the context holds); afterwards v0 / v1 / f0 / a1 are the callee's.
u32 call(Runtime &rt, AllegrexContext &ctx, u32 target, std::initializer_list<u32> arguments) {
    unsigned reg = 4u;
    for (const u32 argument : arguments) {
        if (reg <= 11u) ctx.gpr[reg++] = argument;
    }
    const GuestResult result = call_guest(rt, ctx, target, arguments, {});
    ctx.gpr[2] = result.v0;
    ctx.gpr[3] = result.v1;
    ctx.gpr[5] = result.a1;
    ctx.fpr[0] = result.f0;
    return result.v0;
}

} // namespace

void func_08A09824(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    const float position = ctx.fpr[12];
    GuestFrame frame(ctx, 0x70u);
    const u32 knots = self + 0xE8u;
    const u32 begin = word(rt, self + 0xE8u);
    const u32 other_end = word(rt, self + 0xF8u);
    const u32 end = word(rt, knots + 4u);
    const u32 other_begin = word(rt, self + 0xF4u);
    put_float(rt, frame.at(0x20u), position);
    const s32 count = static_cast<s32>(end - begin) >> 2;
    const s32 rows = (static_cast<s32>(other_end - other_begin) >> 2) + 1;
    const s32 columns = static_cast<s32>(static_cast<u32>(count) + 1u);
    if (position < 0.0f) put_float(rt, frame.at(0x20u), 0.0f);
    if (1.0f < float_at(rt, frame.at(0x20u))) put_float(rt, frame.at(0x20u), 1.0f);

    float lower = 0.0f;
    s32 index = 0;
    bool found = false;
    if (count > 0) {
        const float value = float_at(rt, frame.at(0x20u));
        do {
            const float upper = float_at(rt, begin + (static_cast<u32>(index) << 2));
            if (lower <= value && value <= upper) {
                found = true;
                break;
            }
            ++index;
            lower = upper;
        } while (count != index);
    }
    if (found) {
        call(rt, ctx, 0x08C139E8u, {knots, word(rt, knots) + (static_cast<u32>(index) << 2), frame.at(0x20u)});
    }
    if (count == index) {
        const float value = float_at(rt, frame.at(0x20u));
        if (lower <= value && value <= 1.0f) {
            call(rt, ctx, 0x08C139E8u, {knots, word(rt, knots) + (static_cast<u32>(count) << 2), frame.at(0x20u)});
        }
    }

    const u32 new_begin = word(rt, knots);
    const u32 new_end = word(rt, knots + 4u);
    const u32 temporary = frame.at(0x10u);
    const u32 width = static_cast<u32>((static_cast<s32>(new_end - new_begin) >> 2) + 1);
    put(rt, frame.at(0x4u), 0u);
    put(rt, frame.at(0x24u), width);
    const u32 total = static_cast<u32>(rows) * width;
    const u32 bytes = total << 4;
    put(rt, frame.at(0x8u), 0u);
    put(rt, frame.at(0xCu), 0u);
    const u32 buffer = call(rt, ctx, 0x08B35840u, {0x10u, bytes});
    put(rt, frame.at(0xCu), buffer + bytes);
    put(rt, frame.at(0x4u), buffer);
    put(rt, frame.at(0x8u), buffer);
    call(rt, ctx, 0x089FA09Cu, {temporary});  // a1 is what the allocation left
    call(rt, ctx, 0x08C1251Cu, {buffer, total, temporary, frame.at(0x1u)});
    call(rt, ctx, 0x089F9B74u, {temporary});  // a1 is what the fill call left, a2 / a3 are its arguments
    put(rt, frame.at(0x8u), bytes + word(rt, frame.at(0x4u)));

    if (rows > 0) {
        s32 row = 0;
        do {
            if (columns > 0) {
                u32 source = (static_cast<u32>(row) * static_cast<u32>(columns)) << 4;
                const u32 destination_row = static_cast<u32>(row) * word(rt, frame.at(0x24u));
                u32 destination = 0u;
                s32 column = 0;
                do {
                    u32 base = word(rt, self + 0x100u);
                    u32 at = word(rt, frame.at(0x4u)) + ((destination + destination_row) << 4);
                    call(rt, ctx, 0x089FB570u, {at, base + source});
                    if (index == column) {  // s7: the knot's slot, or the count when it was appended
                        ++destination;
                        base = word(rt, self + 0x100u);
                        at = word(rt, frame.at(0x4u)) + ((destination + destination_row) << 4);
                        call(rt, ctx, 0x089FB570u, {at, base + source});
                    }
                    ++column;
                    ++destination;
                    source += 0x10u;
                } while (columns != column);
            }
            ++row;
        } while (rows != row);
    }

    const u32 points = self + 0x100u;
    if (points != frame.at(0x4u)) call(rt, ctx, 0x08C12E58u, {points, frame.at(0x4u)});
    const u32 first = word(rt, frame.at(0x4u));
    call(rt, ctx, 0x08C12060u, {first, word(rt, frame.at(0x8u)), frame.at(0x0u)});
    const u32 storage = word(rt, frame.at(0x4u));
    if (storage != 0u) call(rt, ctx, 0x08B35254u, {storage});
}

// 0x08B26EB8 (a0 = pool of 16-byte nodes, a1 = order, a2 = size): takes the order's block, splits it down while the
// size needs it, then relinks the first `order` lists sorted by (log, rank) and writes each node's path bits.
} // namespace big_08A09824
} // namespace gt::game

GT_DECOMP(0x08A09824u, gt::game::big_08A09824::func_08A09824, gt::ReturnKind::Word);
