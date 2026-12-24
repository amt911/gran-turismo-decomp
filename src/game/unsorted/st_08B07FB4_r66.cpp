// Structured rewrites of functions from 08B07FB4 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_08B07FB4_r66 {

using namespace gt::game::structured;

// Debug dump of `count` (a1) records of 0x70 bytes at `records` (a0): header lines, pairwise sums of matching id fields
// (low 10 bits at +0x6C for rows, top 10 bits for columns, each compared with the opposite field) formatted by
// 0x08B70F28, then the float at each record+0x64; strings come from 0x08CB4B14..0x08CB4B34.
void func_08B07FB4(Runtime &rt, AllegrexContext &ctx) {
    const u32 records = argument(ctx, 0);
    const s32 count = signed_of(argument(ctx, 1));
    GuestFrame frame(ctx, 0x50u);
    call(rt, ctx, 0x08B376B4u, {0x08CB4B14u});
    if (count > 0) {
        u32 row = records;
        for (s32 rows = 0; rows != count; ++rows) {
            call(rt, ctx, 0x08B376B4u, {0x08CB4B1Cu});
            u32 column = records;
            for (s32 columns = 0; columns != count; ++columns) {
                u32 own = word(rt, row + 0x6Cu);
                u32 other = word(rt, column + 0x6Cu);
                float total = 0.0f;
                if ((own & 0x003FF000u) == (other & 0x003FF000u)) {
                    float part = call_float(rt, ctx, 0x08BBBEC4u, {row + 0x30u, column});
                    part = part + call_float(rt, ctx, 0x08BBBEC4u, {row + 0x3Cu, column + 0xCu});
                    own = word(rt, row + 0x6Cu);
                    other = word(rt, column + 0x6Cu);
                    total = part + total;
                }
                if ((own >> 12) == (other >> 22)) {
                    float part = call_float(rt, ctx, 0x08BBBEC4u, {row + 0x30u, column + 0x18u});
                    part = part + call_float(rt, ctx, 0x08BBBEC4u, {row + 0x3Cu, column + 0x24u});
                    own = word(rt, row + 0x6Cu);
                    other = word(rt, column + 0x6Cu);
                    total = total + part;
                }
                if ((own >> 22) == (other >> 12)) {
                    float part = call_float(rt, ctx, 0x08BBBEC4u, {row + 0x48u, column});
                    part = part + call_float(rt, ctx, 0x08BBBEC4u, {row + 0x54u, column + 0xCu});
                    total = total + part;
                }
                if ((word(rt, row + 0x6Cu) >> 22) == (word(rt, column + 0x6Cu) >> 22)) {
                    float part = call_float(rt, ctx, 0x08BBBEC4u, {row + 0x48u, column + 0x18u});
                    part = part + call_float(rt, ctx, 0x08BBBEC4u, {row + 0x54u, column + 0x24u});
                    total = total + part;
                }
                const GuestResult formatted = call_full(rt, ctx, 0x08B70F28u, {}, {total});
                column += 0x70u;
                call(rt, ctx, 0x08B376B4u, {0x08CB4B20u, formatted.a1, formatted.v0, formatted.v1});
            }
            call(rt, ctx, 0x08B376B4u, {0x08CB4B28u});
            row += 0x70u;
        }
    }
    call(rt, ctx, 0x08B376B4u, {0x08CB4B2Cu});
    if (count > 0) {
        u32 record = records;
        for (s32 index = 0; index != count; ++index) {
            const float value = float_at(rt, record + 0x64u);
            const GuestResult formatted = call_full(rt, ctx, 0x08B70F28u, {}, {value});
            record += 0x70u;
            call(rt, ctx, 0x08B376B4u, {0x08CB4B20u, formatted.a1, formatted.v0, formatted.v1});
        }
    }
    tail_call(ctx, 0x08B376B4u, {0x08CB4B34u});
}

} // namespace st_08B07FB4_r66
} // namespace gt::game

GT_DECOMP(0x08B07FB4u, gt::game::st_08B07FB4_r66::func_08B07FB4, gt::ReturnKind::Word);
