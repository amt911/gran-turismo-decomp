// Functions that share the helpers of this file.
#include "gt/globals/08CF2.hpp"
#include "gt/globals/08D6C.hpp"
#include "gt/types/0886.hpp"
#include "gt/types/0893.hpp"
#include "gt/functions/0886.hpp"
#include "gt/functions/0887.hpp"
#include "gt/functions/088A.hpp"
#include "gt/functions/0893.hpp"
#include "gt/functions/08B5.hpp"
#include "gt/game/typed.hpp"


namespace gt::game {

using namespace structured;

namespace {

// Packs two bit widths into a word and appends it to the table at 0x08D6CE00 + 0x5C.
u32 count_leading_zeros(u32 value) { return value == 0u ? 32u : static_cast<u32>(__builtin_clz(value)); }
void pack_bit_widths(Game &game, u32 object, u32 first_count, u32 second_count) {
    constexpr u32 kTable = &g_08D6CE00;
    const u32 cursor = word(game, kTable + 0x5Cu);
    const u32 second_width = 0x20u - count_leading_zeros(second_count - 1u);
    const u32 first_width = 0x20u - count_leading_zeros(first_count - 1u);
    u32 packed = (object + 0xB8u) << 24;
    packed = (packed & ~0xFF00u) | ((second_width & 0xFFu) << 8);
    packed = (packed & ~0xFFu) | (first_width & 0xFFu);
    put(game, cursor, packed);
    put(game, kTable + 0x5Cu, cursor + 4u);
}

// The table, its selected record and the signed record index held in the byte at table + 8.
struct Record {
    u32 table;
    u32 record;
    u32 index;
};
Record locate_record(Game &game, u32 self) {
    const u32 table = word(game, self);
    const u32 index = static_cast<u32>(s8_at(game, table + 8u));
    const u32 record = table + (index << 9) - (index << 7);
    return Record{table, record, index};
}
// Stores the low halfword of `value` at `offset` of the selected record.
void store_record_half(Game &game, u32 self, u32 value, u32 offset) {
    const Record r = locate_record(game, self);
    put16(game, r.record + offset, value);
}

} // namespace

// Turns state 6 of `self` on (`enable` != 0) or off if needed, then forwards `enable` to 0x088738DC for the member at self[0x70]+0x28.
GT_FUNCTION(0x0886E008u, func_0886E008, Void, (Game &game, Ptr<Object_0886E008> self, u32 enable)) {
    GT_FRAME(0x10u);
    if (enable != 0u) {
        if (func_0886A9A0(game, pointer_cast<Object_0886A9A0>(self), 6u) == 0u) {
            func_0886AAA4(game, pointer_cast<Object_0886A9C0>(self), address_of(self->f70->f28));
        }
    } else {
        if (func_0886A9A0(game, pointer_cast<Object_0886A9A0>(self), 6u) != 0u) func_0886AA0C(game, pointer_cast<Object_0886AA0C>(self), 6u);
    }
    const Ptr<Object_0886AAA4_1> target = address_of(self->f70->f28);
    frame.close();
    return func_088738DC(game, target, enable);
}

// 0x088A62E4: a1 stored as the halfword at +0x192; v0 = table.
GT_FUNCTION(0x088A62E4u, CarParameter_set_quicktune_power, Void, (Game &game, u32 self, u32 value)) {
    store_record_half(game, self, value, 0x192u);
}

// 0x088A6324: a1 stored as the halfword at +0x190; v0 = table.
GT_FUNCTION(0x088A6324u, CarParameter_set_quicktune_weight, Void, (Game &game, u32 self, u32 value)) {
    store_record_half(game, self, value, 0x190u);
}

// Destroys the two objects of ring slot `index` (a0): each non-null one gets its virtual +4 and its slot is cleared.
GT_FUNCTION(0x08930888u, func_08930888, Word, (Game &game, u32 index)) {
    GT_FRAME(0x10u);
    u32 result = 0u;
    for (const u32 base : {(&g_08CF297C).address, table_08CF296C.address}) {
        const Ptr<Object_08930888_slot> slot = base + index * 4u;
        const u32 object = slot->f0;
        result = object;
        if (object != 0u) {
            result = call_slot(game, object, 4u, {object}).v0;
            slot->f0 = 0u;
        }
    }
    return result;
}

// Looks up the id at a0 + 0x10/+0x14 through 0x089363FC/0x08936578, fills the stack record with 0x08936544
// and returns 0x08937D90(...) when it succeeds, else 0.
GT_FUNCTION(0x08932248u, func_08932248, Word, (Game &game, Ptr<Object_08932248> self)) {
    GT_FRAME(0x30u);
    const u32 first = func_089363FC(game);
    const u32 second = func_08936578(game, first, 0u, self->f10, self->f14);
    const Ptr<Object_089364AC> third = func_089363FC(game);
    const u32 sp = frame.at(0u);
    const u32 found = static_cast<u32>(func_08936544(game, third, second, 0x22u, sp));
    if (found == 0u) return 0u;
    const Ptr<Object_08932248_again> again = func_089363FC(game);
    return func_08937D90(game, again->f1EC, word(game, sp + 4u));
}

// Packs the widths of two counts (a1, a2) for the object a0 and appends the word to the table cursor.
GT_FUNCTION(0x08B55924u, func_08B55924, Void, (Game &game, u32 object, u32 first_count, u32 second_count)) {
    pack_bit_widths(game, object, first_count, second_count);
}

} // namespace gt::game
