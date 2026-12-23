// Structured rewrites of functions from 0892F878 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_0892F878 {

using namespace gt::game::structured;

namespace {

// Fills `record` with the data of the 64-bit entry (low, high) through 0x08936584; false when it has none.
static bool read_record_753(Runtime &rt, AllegrexContext &ctx, u32 low, u32 high, u32 record) {
    const u32 manager = call(rt, ctx, 0x089363FCu, {});
    return call(rt, ctx, 0x08936584u, {manager, 0u, low, high, record}) != 0u;
}

} // namespace

// The 64-bit value at +8 of entry `index` (16 bytes each) of the table at object+0x10.
void func_0892F878(Runtime &rt, AllegrexContext &ctx) {
    const u32 table = word(rt, argument(ctx, 0) + 0x10u);
    const u32 entry = table + argument(ctx, 1) * 16u;
    give_pair(ctx, word(rt, entry + 8u), word(rt, entry + 0xCu));
}

// The word at +0x10 of entry `index` (16 bytes each) of the table at object+0x10.
void func_0892F890(Runtime &rt, AllegrexContext &ctx) {
    const u32 table = word(rt, argument(ctx, 0) + 0x10u);
    give(ctx, word(rt, table + argument(ctx, 1) * 16u + 0x10u));
}

// The 64-bit entry of object a0 whose rank equals `key` (a1) and whose value equals `value` (a2). (0, 0x1F) when key is
// 0x1F; (-1, -1) when there is none, giving up at the first rank above key.
void func_0892F95C(Runtime &rt, AllegrexContext &ctx) {
    const u32 object = argument(ctx, 0);
    const u32 key = argument(ctx, 1);
    const u32 value = argument(ctx, 2);
    GuestFrame frame(ctx, 0x30u);
    if (key == 0x1Fu) {
        give_pair(ctx, 0u, 0x1Fu);
        return;
    }
    const s32 count = signed_of(call(rt, ctx, 0x0892F868u, {object}));
    for (s32 index = 0; index < count; ++index) {
        const GuestResult entry = call_full(rt, ctx, 0x0892F878u, {object, static_cast<u32>(index)});
        const u32 manager = call(rt, ctx, 0x089363FCu, {});
        const u32 rank = call(rt, ctx, 0x0893656Cu, {manager, argument(ctx, 1), entry.v0, entry.v1});
        if (key == rank && call(rt, ctx, 0x0892F890u, {object, static_cast<u32>(index)}) == value) {
            give_pair(ctx, entry.v0, entry.v1);
            return;
        }
        if (key < rank) break;
    }
    give_pair(ctx, 0xFFFFFFFFu, 0xFFFFFFFFu);
}

// A field of the record of the entry that 0x0892F95C finds for (a0, kind = a1, a2); the kind picks the field.
// -1 when there is no entry or record, or the kind has no field.
void func_0892FDA0(Runtime &rt, AllegrexContext &ctx) {
    const u32 object = argument(ctx, 0);
    const u32 kind = argument(ctx, 1);
    const u32 value = argument(ctx, 2);
    GuestFrame frame(ctx, 0xB0u);
    const GuestResult entry = call_full(rt, ctx, 0x0892F95Cu, {object, kind, value});
    if ((entry.v0 == 0xFFFFFFFFu && entry.v1 == 0xFFFFFFFFu) || kind >= 0x20u) {
        give(ctx, 0xFFFFFFFFu);
        return;
    }
    const u32 record = frame.at(0u);
    u32 offset = 0u;
    switch (kind) {
    case 1u:
    case 2u:
    case 4u:
    case 5u:
    case 21u:
    case 22u:
    case 23u:
    case 24u:
        offset = 0u;
        break;
    case 3u:
    case 10u:
        offset = 0xCu;
        break;
    case 8u:
    case 27u:
        offset = 2u;
        break;
    case 11u:
        offset = 0x20u;
        break;
    case 15u:
    case 16u:
    case 17u:
    case 18u:
    case 19u:
    case 20u:
    case 28u:
        offset = 4u;
        break;
    case 25u:
        offset = 0x38u;
        break;
    case 13u:
    case 14u:
        // the only kinds whose field is a whole word
        if (read_record_753(rt, ctx, entry.v0, entry.v1, record)) {
            give(ctx, word(rt, record));
        } else {
            give(ctx, 0xFFFFFFFFu);
        }
        return;
    case 31u:
        give(ctx, 30000u);
        return;
    default:
        give(ctx, 0xFFFFFFFFu);
        return;
    }
    if (read_record_753(rt, ctx, entry.v0, entry.v1, record)) {
        give(ctx, u16_at(rt, record + offset));
    } else {
        give(ctx, 0xFFFFFFFFu);
    }
}

// The 64-bit result of 0x08930140(object), or that of 0x08930110(object) when the first is -1.
void func_08930170(Runtime &rt, AllegrexContext &ctx) {
    const u32 object = argument(ctx, 0);
    {
        GuestFrame frame(ctx, 0x10u);
        const GuestResult found = call_full(rt, ctx, 0x08930140u, {object});
        if (found.v0 != 0xFFFFFFFFu || found.v1 != 0xFFFFFFFFu) return;
    }
    tail_call(ctx, 0x08930110u, {object, 0xFFFFFFFFu});
}

// Destroys the two objects of ring slot `index` (a0): each non-null one gets its virtual +4 and its slot is cleared.
void func_08930888(Runtime &rt, AllegrexContext &ctx) {
    const u32 index = argument(ctx, 0);
    GuestFrame frame(ctx, 0x10u);
    for (const u32 slots : {0x08CF297Cu, 0x08CF296Cu}) {
        const u32 slot = slots + index * 4u;
        const u32 object = word(rt, slot);
        give(ctx, object);
        if (object != 0u) {
            const u32 table = word(rt, object);
            give(ctx, table);
            call(rt, ctx, word(rt, table + 4u), {object});
            put(rt, slot, 0u);
        }
    }
}

// A quarter (rounded toward zero) of the word at +8 of the stack block that 0x08930D20(a0, a1, block) fills.
void func_08930DD8(Runtime &rt, AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x30u);
    call(rt, ctx, 0x08930D20u, {argument(ctx, 0), argument(ctx, 1), frame.at(0u)});
    give(ctx, static_cast<u32>(s32_at(rt, frame.at(8u)) / 4));
}

// Passes the 64-bit entry of object a0 (0x08930170, else 0x08930110) and a1 to 0x08930338; 0 when both give -1.
void func_08930F10(Runtime &rt, AllegrexContext &ctx) {
    const u32 object = argument(ctx, 0);
    const u32 field = argument(ctx, 1);
    GuestFrame frame(ctx, 0x10u);
    GuestResult entry = call_full(rt, ctx, 0x08930170u, {object, field, argument(ctx, 2), argument(ctx, 3)});
    if (entry.v0 == 0xFFFFFFFFu && entry.v1 == 0xFFFFFFFFu) {
        entry = call_full(rt, ctx, 0x08930110u, {object, argument(ctx, 1), argument(ctx, 2), argument(ctx, 3)});
        if (entry.v0 == 0xFFFFFFFFu && entry.v1 == 0xFFFFFFFFu) {
            give(ctx, 0u);
            return;
        }
    }
    call(rt, ctx, 0x08930338u, {entry.v0, entry.v1, field, argument(ctx, 3)});
}

// 1 when 0x08938CB4 accepts the value of the 64-bit entry of object a0 together with a1, else 0 (also for entry -1).
void func_08930F8C(Runtime &rt, AllegrexContext &ctx) {
    const u32 object = argument(ctx, 0);
    const u32 second = argument(ctx, 1);
    GuestFrame frame(ctx, 0x10u);
    const GuestResult entry = call_full(rt, ctx, 0x08931900u, {object});
    if (entry.v0 == 0xFFFFFFFFu && entry.v1 == 0xFFFFFFFFu) {
        give(ctx, 0u);
        return;
    }
    const u32 manager = call(rt, ctx, 0x089363FCu, {});
    const u32 value = call(rt, ctx, 0x08936578u, {manager, argument(ctx, 1), entry.v0, entry.v1});
    const u32 found = call(rt, ctx, 0x08938CB4u, {word(rt, 0x08CF2980u), value, second});
    give(ctx, found != 0u ? 1u : 0u);
}

// Ten times the byte at +0x89 of the record at object+4.
void func_089318C4(Runtime &rt, AllegrexContext &ctx) {
    const u32 record = word(rt, argument(ctx, 0) + 4u);
    give(ctx, u8_at(rt, record + 0x89u) * 10u);
}

// Ten times the byte at +0x5E of the record at object+4.
void func_089318DC(Runtime &rt, AllegrexContext &ctx) {
    const u32 record = word(rt, argument(ctx, 0) + 4u);
    give(ctx, u8_at(rt, record + 0x5Eu) * 10u);
}

// The 64-bit value at +8 of the record at object+4.
void func_08931900(Runtime &rt, AllegrexContext &ctx) {
    const u32 record = word(rt, argument(ctx, 0) + 4u);
    give_pair(ctx, word(rt, record + 8u), word(rt, record + 0xCu));
}

} // namespace st_0892F878
} // namespace gt::game

GT_DECOMP(0x0892F878u, gt::game::st_0892F878::func_0892F878, gt::ReturnKind::DoubleWord);
GT_DECOMP(0x0892F890u, gt::game::st_0892F878::func_0892F890, gt::ReturnKind::Word);
GT_DECOMP(0x0892F95Cu, gt::game::st_0892F878::func_0892F95C, gt::ReturnKind::DoubleWord);
GT_DECOMP(0x0892FDA0u, gt::game::st_0892F878::func_0892FDA0, gt::ReturnKind::Word);
GT_DECOMP(0x08930170u, gt::game::st_0892F878::func_08930170, gt::ReturnKind::DoubleWord);
GT_DECOMP(0x08930888u, gt::game::st_0892F878::func_08930888, gt::ReturnKind::Word);
GT_DECOMP(0x08930DD8u, gt::game::st_0892F878::func_08930DD8, gt::ReturnKind::Word);
GT_DECOMP(0x08930F10u, gt::game::st_0892F878::func_08930F10, gt::ReturnKind::Word);
GT_DECOMP(0x08930F8Cu, gt::game::st_0892F878::func_08930F8C, gt::ReturnKind::Word);
GT_DECOMP(0x089318C4u, gt::game::st_0892F878::func_089318C4, gt::ReturnKind::Word);
GT_DECOMP(0x089318DCu, gt::game::st_0892F878::func_089318DC, gt::ReturnKind::Word);
GT_DECOMP(0x08931900u, gt::game::st_0892F878::func_08931900, gt::ReturnKind::DoubleWord);
