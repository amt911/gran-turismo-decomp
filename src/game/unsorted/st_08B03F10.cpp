// Structured rewrites of functions from 08B03F10 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_08B03F10 {

using namespace gt::game::structured;

// (self, f12): walks the chain of 6-byte records starting at the signed halfword index self+0x98 into the table *(self+0xA0)
// (negative: none); each record whose halfword +2 is non-negative with bit 14 clear goes to 0x08B07F6C(self+0xC8, self, record,
// f12); the next record is the signed halfword +4 index (negative ends the walk).
void func_08B03F10(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    const float value = float_argument(ctx, 0);
    GuestFrame frame(ctx, 0x40u);
    const u32 list = word(rt, self + 0xA0u);
    const s32 first_index = s16_at(rt, self + 0x98u);
    u32 record = 0u;
    if (first_index >= 0) record = word(rt, list) + static_cast<u32>(first_index) * 6u;
    const u32 stale = word(rt, frame.at(0u));
    give(ctx, stale);
    put(rt, frame.at(0x10u), stale);
    put(rt, frame.at(0xCu), 0u);
    put(rt, frame.at(8u), record);
    put(rt, frame.at(4u), list);
    put(rt, frame.at(0x14u), list);
    put(rt, frame.at(0x18u), record);
    put(rt, frame.at(0x1Cu), 0u);
    while (record != 0u) {
        const s32 flags = s16_at(rt, record + 2u);
        if (flags >= 0 && bit_field(static_cast<u32>(flags), 14u, 1u) == 0u) {
            give(ctx, static_cast<u32>(flags));
            call(rt, ctx, 0x08B07F6Cu, {self + 0xC8u, self, record}, {value});
        }
        const s32 next_index = s16_at(rt, record + 4u);
        give(ctx, static_cast<u32>(next_index));
        if (next_index < 0) break;
        const u32 table = word(rt, list);
        give(ctx, table);
        record = table + static_cast<u32>(next_index) * 6u;
    }
}

// (owner, object, extra): walks the 8-byte-record list at owner+0x44 starting from the signed halfword slot object+0xEC
// (negative: none); a record whose halfword +2 is non-negative goes to 0x08B047D0(owner, object, that, record, extra), any
// other to 0x08B046C0(owner, object, record, extra, extra); the next record is the signed halfword link +6.
void func_08B04A40(Runtime &rt, AllegrexContext &ctx) {
    const u32 owner = argument(ctx, 0);
    const u32 object = argument(ctx, 1);
    const u32 extra = argument(ctx, 2);
    GuestFrame frame(ctx, 0x60u);
    const s32 first = s16_at(rt, object + 0xECu);
    if (first < 0) return;
    const u32 links = owner + 0x44u;
    u32 record = word(rt, links) + static_cast<u32>(first) * 8u;
    give(ctx, record);
    const u32 garbage = word(rt, frame.at(0x10u));
    put(rt, frame.at(0x30u), garbage);
    put(rt, frame.at(0x1Cu), 0u);
    put(rt, frame.at(0x18u), record);
    put(rt, frame.at(0x14u), links);
    put(rt, frame.at(0x20u), garbage);
    put(rt, frame.at(0x24u), links);
    put(rt, frame.at(0x28u), record);
    put(rt, frame.at(0x2Cu), 0u);
    put(rt, frame.at(0x0u), garbage);
    put(rt, frame.at(0x4u), links);
    put(rt, frame.at(0x8u), record);
    put(rt, frame.at(0xCu), 0u);
    put(rt, frame.at(0x34u), links);
    put(rt, frame.at(0x38u), record);
    put(rt, frame.at(0x3Cu), 0u);
    while (record != 0u) {
        const s32 link = s16_at(rt, record + 2u);
        give(ctx, static_cast<u32>(link));
        if (link >= 0) {
            call(rt, ctx, 0x08B047D0u, {owner, object, static_cast<u32>(link), record, extra});
        } else {
            call(rt, ctx, 0x08B046C0u, {owner, object, record, extra, extra});
        }
        const s32 next_index = s16_at(rt, record + 6u);
        give(ctx, static_cast<u32>(next_index));
        if (next_index < 0) break;
        const u32 table = word(rt, links);
        give(ctx, table);
        record = table + static_cast<u32>(next_index) * 8u;
    }
}

// Finishes the transform `self`: converts the float at word(source+0xD8)+0x60 with 0x08C45E40 into the record at self+0x30,
// packs source+0x5C with 0x08C4AC84 into self+0xC, sums the two heights from 0x08BBBEC4, stores 1/total into both through
// 0x08C4ACD0, scales self+0x64 by it and calls 0x08B057F0 on the array entry (word(self+0x6C) >> 12) & 0x3FF.
void func_08B062BC(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    const u32 source = argument(ctx, 1);
    const u32 array = argument(ctx, 2);
    GuestFrame frame(ctx, 0x60u);
    const GuestResult converted =
        call_full(rt, ctx, 0x08C45E40u, {self}, {float_at(rt, word(rt, source + 0xD8u) + 0x60u)});
    const u32 converted_low = converted.v0, converted_high = converted.v1;
    put(rt, frame.at(0xCu), converted_low);
    put(rt, frame.at(0x10u), converted_high);
    put(rt, frame.at(0x20u), converted_low);
    put(rt, frame.at(0x24u), converted_high);
    call(rt, ctx, 0x08C46718u, {self + 0x30u, frame.at(0xCu), converted_high});
    const u64 packed = call_wide(rt, ctx, 0x08C4AC84u, {self + 0xCu, source + 0x5Cu});
    const u32 packed_low = static_cast<u32>(packed), packed_high = static_cast<u32>(packed >> 32);
    put(rt, frame.at(0x20u), packed_low);
    put(rt, frame.at(0x24u), packed_high);
    put(rt, frame.at(4u), packed_low);
    put(rt, frame.at(8u), packed_high);
    call(rt, ctx, 0x08C4B5C8u, {self + 0x3Cu, packed_low, packed_high});
    float total = call_float(rt, ctx, 0x08BBBEC4u, {self + 0x30u, self});
    total = total + call_float(rt, ctx, 0x08BBBEC4u, {self + 0x3Cu, self + 0xCu});
    const float scale = 1.0f / total;
    put_float(rt, frame.at(0u), scale);
    call(rt, ctx, 0x08C4ACD0u, {self + 0x30u, frame.at(0u)});
    put_float(rt, frame.at(0u), scale);
    call(rt, ctx, 0x08C4ACD0u, {self + 0x3Cu, frame.at(0u)});
    const float scaled = psp_mul(scale, float_at(rt, self + 0x64u));
    const u32 index = bit_field(word(rt, self + 0x6Cu), 12u, 10u);
    put_float(rt, self + 0x64u, scaled);
    call(rt, ctx, 0x08B057F0u, {array + index * 24u, self}, {float_at(rt, self + 0x60u)});
}

// Takes the flag at [object]->0x1A8 when it is clear (sets it to 1), stores the low byte of `value` at [object]+0, then clears
// the flag again when it is 1. The ll/sc pairs are plain loads and stores.
void func_08B09040(Runtime &rt, AllegrexContext &ctx) {
    const u32 object = argument(ctx, 0);
    const u32 value = argument(ctx, 1) & 0xFFu;
    const u32 flag = word(rt, object) + 0x1A8u;
    const u32 locked = word(rt, flag);
    give(ctx, 1u);
    if (locked != 0u) return;
    put(rt, flag, 1u);
    put(rt, word(rt, object), value);
    const u32 flag_again = word(rt, object) + 0x1A8u;
    if (word(rt, flag_again) != 1u) return;  // v0 stays 1, the result of the comparison
    put(rt, flag_again, 0u);
    give(ctx, 1u);  // the successful sc
}

} // namespace st_08B03F10
} // namespace gt::game

GT_DECOMP(0x08B03F10u, gt::game::st_08B03F10::func_08B03F10, gt::ReturnKind::Word);
GT_DECOMP(0x08B04A40u, gt::game::st_08B03F10::func_08B04A40, gt::ReturnKind::Word);
GT_DECOMP(0x08B062BCu, gt::game::st_08B03F10::func_08B062BC, gt::ReturnKind::Word);
GT_DECOMP(0x08B09040u, gt::game::st_08B03F10::func_08B09040, gt::ReturnKind::Word);
