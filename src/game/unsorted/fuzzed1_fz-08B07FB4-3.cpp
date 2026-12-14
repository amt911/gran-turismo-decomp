// Main-session batch 3579: functions no game route reaches, drafted from tools.disasm to be verified by formal proof.
#include "decomp_registry.hpp"
#include "gt/game/hot_common.hpp"
#include "guest_call.hpp"

#include <cstdint>
#include <initializer_list>

namespace gt::game {
namespace new_batch_main_3579_f1 {
namespace {

using namespace gt::game::hot;
using psprecomp::AllegrexContext;
using psprecomp::Runtime;
using u32 = std::uint32_t;
using s32 = std::int32_t;

u32 call(Runtime &rt, AllegrexContext &ctx, u32 target, std::initializer_list<u32> arguments = {}) {
    ctx.gpr[2] = call_guest(rt, ctx, target, arguments);
    return ctx.gpr[2];
}
s32 signed_byte(Runtime &rt, u32 a) { return static_cast<std::int8_t>(rt.memory().load8(a)); }

// The empty string representation: a string whose header (data - 12) is this one is never released.
constexpr u32 kEmptyRep = 0x08D74FD0u;

// Drops one reference of the string whose characters are at `data`; the last one frees it (`scratch` is an unused local).
void release_string(Runtime &rt, AllegrexContext &ctx, u32 data, u32 scratch) {
    const u32 rep = data - 12u;
    if (rep != kEmptyRep) {
        if (static_cast<s32>(call(rt, ctx, 0x08B60804u, {data - 4u, 0xFFFFFFFFu})) <= 0)
            call(rt, ctx, 0x08B8542Cu, {rep, scratch});
    }
}


// A debug dump of `count` records of 0x70 bytes: the pairwise sums for matching ids, then one value per record.
void func_08B07FB4(Runtime &rt, AllegrexContext &ctx) {
    const u32 records = ctx.gpr[4];
    const s32 count = static_cast<s32>(ctx.gpr[5]);
    {
        GuestFrame frame(ctx, 0x50u);
        put(rt, frame.at(0u), records);
        call(rt, ctx, 0x08B376B4u, {0x08CB4B14u});
        if (count > 0) {
            u32 row = word(rt, frame.at(0u));
            s32 rows = 0;
            do {
                call(rt, ctx, 0x08B376B4u, {0x08CB4B1Cu});
                u32 column = word(rt, frame.at(0u));
                s32 columns = 0;
                do {
                    u32 a1v = column;  // $a1 as the last call (or the setup) leaves it
                    u32 other = word(rt, column + 0x6Cu);
                    u32 own = word(rt, row + 0x6Cu);
                    auto distance = [&](u32 left, u32 right) {
                        ctx.gpr[6] = own;  // a2 / a3 keep the flag words the compares loaded
                        ctx.gpr[7] = other;
                        const GuestResult r = call_guest(rt, ctx, 0x08BBBEC4u, {left, right}, {});
                        a1v = r.a1;
                        return r.f0;
                    };
                    ++columns;
                    float total = 0.0f;
                    if ((own & 0x003FF000u) == (other & 0x003FF000u)) {
                        float part = distance(row + 0x30u, column);
                        part = part + distance(row + 0x3Cu, column + 0xCu);
                        other = word(rt, column + 0x6Cu);
                        own = word(rt, row + 0x6Cu);
                        total = part + total;
                    }
                    a1v = column + 0x18u;
                    if (((own >> 12) & 0x3FFu) == (other >> 22)) {
                        float part = distance(row + 0x30u, column + 0x18u);
                        part = part + distance(row + 0x3Cu, column + 0x24u);
                        other = word(rt, column + 0x6Cu);
                        own = word(rt, row + 0x6Cu);
                        total = total + part;
                    }
                    a1v = column;
                    if ((own >> 22) == ((other >> 12) & 0x3FFu)) {
                        float part = distance(row + 0x48u, column);
                        part = part + distance(row + 0x54u, column + 0xCu);
                        total = total + part;
                    }
                    const u32 other_top = word(rt, column + 0x6Cu) >> 22;
                    const u32 own_top = word(rt, row + 0x6Cu) >> 22;
                    a1v = column + 0x18u;
                    u32 a0v = row + 0x48u;
                    if (own_top == other_top) {
                        float part = distance(row + 0x48u, column + 0x18u);
                        part = part + distance(row + 0x54u, column + 0x24u);
                        total = total + part;
                        a0v = row + 0x54u;
                    }
                    ctx.gpr[4] = a0v;
                    ctx.gpr[5] = a1v;
                    ctx.gpr[6] = own;
                    ctx.gpr[7] = other;
                    ctx.fpr[12] = total;  // `mov.s f12, f21` stays in f12 for every later call
                    const GuestResult wide = call_guest(rt, ctx, 0x08B70F28u, {}, {total});
                    column += 0x70u;
                    call(rt, ctx, 0x08B376B4u, {0x08CB4B20u, wide.a1, wide.v0, wide.v1});
                } while (count != columns);
                call(rt, ctx, 0x08B376B4u, {0x08CB4B28u});
                ++rows;
                row += 0x70u;
            } while (count != rows);
        }
        call(rt, ctx, 0x08B376B4u, {0x08CB4B2Cu});
        if (count > 0) {
            u32 record = word(rt, frame.at(0u));
            s32 index = 0;
            do {
                const float value = float_at(rt, record + 0x64u);
                ++index;
                ctx.gpr[4] = index == 1 ? 0x08CB4B2Cu : 0x08CB4B20u;
                ctx.fpr[12] = value;
                const GuestResult wide = call_guest(rt, ctx, 0x08B70F28u, {}, {value});
                record += 0x70u;
                call(rt, ctx, 0x08B376B4u, {0x08CB4B20u, wide.a1, wide.v0, wide.v1});
            } while (count != index);
        }
    }
    tail_call(ctx, 0x08B376B4u, {0x08CB4B34u});
}

// Reads up to nine values from a stream and stores them, transposed, into the 3x3 matrix at *(self + 0xC).

// Selects one of nine named entries (by `name`) and, when it changes, relabels the widgets of the current page.

} // namespace
} // namespace new_batch_main_3579_f1
} // namespace gt::game

#define NEWMAIN3579(address, name) GT_DECOMP(address, gt::game::new_batch_main_3579_f1::name, gt::ReturnKind::Word)
NEWMAIN3579(0x08B07FB4u, func_08B07FB4);
