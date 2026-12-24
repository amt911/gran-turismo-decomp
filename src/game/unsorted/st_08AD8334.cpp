// Structured rewrites of functions from 08AD8334 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_08AD8334 {

using namespace gt::game::structured;

// Two-level table lookup in the object 0x08ADB278(a0, 0x08C90E78) gives back: `row` indexes the table at object+0x34 (count
// at +0x38), whose offset leads into the data at object[0x14]; `column` indexes that one (count at +4). v0 = the entry or 0.
void func_08ADBFE0(Runtime &rt, AllegrexContext &ctx) {
    const s32 row = signed_of(argument(ctx, 1));
    const s32 column = signed_of(argument(ctx, 2));
    GuestFrame frame(ctx, 0x10u);
    const u32 object = call(rt, ctx, 0x08ADB278u, {argument(ctx, 0), 0x08C90E78u});
    if (object == 0u) {
        give(ctx, 0u);
        return;
    }
    const u32 table = word(rt, object + 0x34u);
    if (table == 0u || row < 0) {
        give(ctx, 0u);
        return;
    }
    if (signed_of(word(rt, object + 0x38u) - 1u) < row) {
        give(ctx, 0u);
        return;
    }
    const u32 slot = table + static_cast<u32>(row) * 4u;
    const u32 offset = word(rt, slot + 8u);
    if (offset == 0u) {
        give(ctx, 0u);
        return;
    }
    const u32 base = word(rt, object + 0x14u);
    const u32 second = base + offset;
    if (column < 0) {
        give(ctx, 0u);
        return;
    }
    if (signed_of(word(rt, second + 4u) - 1u) < column) {
        give(ctx, 0u);
        return;
    }
    const u32 inner = word(rt, second + 8u + static_cast<u32>(column) * 4u);
    if (inner == 0u) {
        give(ctx, 0u);
        return;
    }
    give(ctx, base + inner);
}

// Looks up the object 0x08ADB278(a0, 0x08C90E80); answers the word at index a1 of its table (+0x50, count +0x54, slot +8),
// or 0 when there is no object, the table is null, the index is negative or past the count.
void func_08ADC094(Runtime &rt, AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x10u);
    const s32 index = signed_of(argument(ctx, 1));
    const u32 object = call(rt, ctx, 0x08ADB278u, {argument(ctx, 0), 0x08C90E80u});
    if (object == 0u) {
        give(ctx, 0u);
        return;
    }
    const u32 table = word(rt, object + 0x50u);
    if (table == 0u || index < 0 || signed_of(word(rt, object + 0x54u) - 1u) < index) {
        give(ctx, 0u);
        return;
    }
    give(ctx, word(rt, table + static_cast<u32>(index) * 4u + 8u));
}

} // namespace st_08AD8334
} // namespace gt::game

GT_DECOMP(0x08ADBFE0u, gt::game::st_08AD8334::func_08ADBFE0, gt::ReturnKind::Word);
GT_DECOMP(0x08ADC094u, gt::game::st_08AD8334::func_08ADC094, gt::ReturnKind::Word);
