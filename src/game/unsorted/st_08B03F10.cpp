// Structured rewrites of functions from 08B03F10 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/functions/08B0.hpp"
#include "gt/game/typed.hpp"
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_08B03F10 {

using namespace gt::game::structured;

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

} // namespace st_08B03F10
} // namespace gt::game

namespace gt::game {

using namespace structured;
using namespace st_08B03F10;

// (self, f12): walks the chain of 6-byte records starting at the signed halfword index self+0x98 into the table *(self+0xA0)
// (negative: none); each record whose halfword +2 is non-negative with bit 14 clear goes to 0x08B07F6C(self+0xC8, self, record,
// f12); the next record is the signed halfword +4 index (negative ends the walk).
GT_FUNCTION(0x08B03F10u, func_08B03F10, Void, (Game &game, u32 self, float value)) {
    Frame frame(game, 0x40u);
    const u32 list = word(game, self + 0xA0u);
    const s32 first_index = s16_at(game, self + 0x98u);
    u32 record = 0u;
    if (first_index >= 0) record = word(game, list) + static_cast<u32>(first_index) * 6u;
    const u32 stale = word(game, frame.at(0u));
    put(game, frame.at(0x10u), stale);
    put(game, frame.at(0xCu), 0u);
    put(game, frame.at(8u), record);
    put(game, frame.at(4u), list);
    put(game, frame.at(0x14u), list);
    put(game, frame.at(0x18u), record);
    put(game, frame.at(0x1Cu), 0u);
    while (record != 0u) {
        const s32 flags = s16_at(game, record + 2u);
        if (flags >= 0 && bit_field(static_cast<u32>(flags), 14u, 1u) == 0u) {
            func_08B07F6C(game, self + 0xC8u, self, record, value);
        }
        const s32 next_index = s16_at(game, record + 4u);
        if (next_index < 0) break;
        const u32 table = word(game, list);
        record = table + static_cast<u32>(next_index) * 6u;
    }
}

// (owner, object, extra): walks the 8-byte-record list at owner+0x44 starting from the signed halfword slot object+0xEC
// (negative: none); a record whose halfword +2 is non-negative goes to 0x08B047D0(owner, object, that, record, extra), any
// other to 0x08B046C0(owner, object, record, extra, extra); the next record is the signed halfword link +6.
GT_FUNCTION(0x08B04A40u, func_08B04A40, Void, (Game &game, u32 owner, u32 object, u32 extra)) {
    Frame frame(game, 0x60u);
    const s32 first = s16_at(game, object + 0xECu);
    if (first < 0) return;
    const u32 links = owner + 0x44u;
    u32 record = word(game, links) + static_cast<u32>(first) * 8u;
    const u32 garbage = word(game, frame.at(0x10u));
    put(game, frame.at(0x30u), garbage);
    put(game, frame.at(0x1Cu), 0u);
    put(game, frame.at(0x18u), record);
    put(game, frame.at(0x14u), links);
    put(game, frame.at(0x20u), garbage);
    put(game, frame.at(0x24u), links);
    put(game, frame.at(0x28u), record);
    put(game, frame.at(0x2Cu), 0u);
    put(game, frame.at(0x0u), garbage);
    put(game, frame.at(0x4u), links);
    put(game, frame.at(0x8u), record);
    put(game, frame.at(0xCu), 0u);
    put(game, frame.at(0x34u), links);
    put(game, frame.at(0x38u), record);
    put(game, frame.at(0x3Cu), 0u);
    while (record != 0u) {
        const s32 link = s16_at(game, record + 2u);
        if (link >= 0) {
            func_08B047D0(game, owner, object, static_cast<u32>(link), record, extra);
        } else {
            func_08B046C0(game, owner, object, record, extra);
        }
        const s32 next_index = s16_at(game, record + 6u);
        if (next_index < 0) break;
        const u32 table = word(game, links);
        record = table + static_cast<u32>(next_index) * 8u;
    }
}

// Takes the flag at [object]->0x1A8 when it is clear (sets it to 1), stores the low byte of `value` at [object]+0, then clears
// the flag again when it is 1. The ll/sc pairs are plain loads and stores.
GT_FUNCTION(0x08B09040u, func_08B09040, Void, (Game &game, u32 object, u32 a1)) {
    const u32 value = a1 & 0xFFu;
    const u32 flag = word(game, object) + 0x1A8u;
    const u32 locked = word(game, flag);
    if (locked != 0u) return;
    put(game, flag, 1u);
    put(game, word(game, object), value);
    const u32 flag_again = word(game, object) + 0x1A8u;
    if (word(game, flag_again) != 1u) return;  // v0 stays 1, the result of the comparison
    put(game, flag_again, 0u);
      // the successful sc
}

} // namespace gt::game

GT_DECOMP(0x08B062BCu, gt::game::st_08B03F10::func_08B062BC, gt::ReturnKind::Word);
