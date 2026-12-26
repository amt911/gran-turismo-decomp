// Functions that share the helpers of this file.
#include "gt/functions/088A.hpp"
#include "gt/functions/08B0.hpp"
#include "gt/functions/08BB.hpp"
#include "gt/functions/08C4.hpp"
#include "gt/game/typed.hpp"


namespace gt::game {

using namespace structured;

// Looks up the elements of `first` and `second` (0x430 bytes each, through the id table at table + 0x10), calls the
// optional hook at table + 0x24 with them and the float, then ends with the optional hook at table + 0x2C.
GT_FUNCTION(0x088A1444u, func_088A1444, Word, (Game &game, u32 first, u32 second, u32 table, float amount)) {
    u32 hook = 0u;
    u32 before = 0u;
    u32 other = 0u;
    u32 second_id = 0u;
    u32 base = 0u;
    u32 result = 0u;
    {
        Frame frame(game, 0x20u);
        const SavedAndReloaded saved(game, frame, {{18u, 0x8u}, {17u, 0x4u}, {16u, 0x0u}, {31u, 0xCu}});
        const SavedFloats floats(game, frame, 0x10u, 1u);
        VisibleRegisters visible(game);
        visible.set(2u, first);
        visible.set(1u, second);
        visible.set(0u, table);
        const u32 ids = word(game, table + 0x10u);
        base = word(game, table + 8u);
        const u32 element = base + static_cast<u32>(s16_at(game, first * 2u + ids)) * 0x430u;
        second_id = second * 2u + ids;
        if (second != 0xFFFFFFFFu) other = base + static_cast<u32>(s16_at(game, second_id)) * 0x430u;
        before = word(game, table + 0x24u);
        if (before != 0u) {
            const u32 user = word(game, table + 0x28u);
            result = call_pointer(game, before, {first, second, element, other, user, base}, {amount}).v0;
        }
        hook = word(game, table + 0x2Cu);
    }
    if (before == 0u) low_word_before(game, 0u);
    if (hook == 0u) return result;
    const u32 data = word(game, table + 0x30u);
    if (before != 0u) return call_address(game, hook, {first, second, data}, {amount}).v0;
    return call_address(game, hook, {first, second, data, other, second_id, base}, {amount}).v0;
}

// Picks the record the s16 table (self+0x10) names for `index` (at least 0), gives it `value` (flag chooses the setter) and
// then its element of the table at self+0x4C. Returns the record.
GT_FUNCTION(0x088A1A3Cu, func_088A1A3C, Word, (Game &game, u32 self, u32 index, u32 value, u32 flag)) {
    Frame frame(game, 0x10u);
    const SavedAndReloaded saved(game, frame, {{18u, 0x8u}, {17u, 0x4u}, {16u, 0x0u}, {31u, 0xCu}});
    const u32 indices = word(game, self + 0x10u);
    const u32 records = word(game, self + 8u);
    const s32 entry = s16_at(game, indices + index * 2u);
    const u32 number = entry > 0 ? static_cast<u32>(entry) : 0u;
    const u32 record = records + number * 0x430u + 8u;
    VisibleRegisters visible(game);
    visible.set(2u, self);
    visible.set(0u, number);
    visible.set(1u, record);
    // The callees see these registers, and what they leave on the stack reaches memory.
    low_word_before(game, number * 0x430u);
    high_word_before(game, number * 64u);
    if ((flag & 0xFFu) != 0u) {
        func_088A5814(game, record, value);
    } else {
        CarParameter_set_changeable_params(game, record, value);
    }
    low_word_before(game, number * 112u);
    high_word_before(game, number * 16u);
    func_088A6068(game, record, word(game, self + 0x4Cu) + number * 0x690u);
    return record;
}

// Walks a chain of 0xF0-byte nodes starting at word(record) + 0xF0 * (signed halfword at `halfword`). Bit 2 of node+0xE2 is cleared when the
// float at self+0x44 (node+0x38) or self+0x48 (node+0x50) is <= what 0x08BBBEC4 returns, otherwise set; 0x08C46D74 gives the next index
// (negative ends). The byte in v0 on entry goes to the frame and is passed on as a stack value. If nothing was cleared, the halfword at
// halfword+2 gets 0x4000. (In the original v0 is then that value, else 0.)
GT_FUNCTION(0x08B059D0u, func_08B059D0, Void, (Game &game, u32 self, u32 record, u32 halfword)) {
    const u32 incoming = low_word_left(game);
    Frame frame(game, 0x40u);
    const SavedAndReloaded saved(game, frame, {{18u, 0x38u}, {17u, 0x34u}, {16u, 0x30u}, {31u, 0x3Cu}});
    VisibleRegisters visible(game);
    visible.set(2u, 1u);
    visible.set(1u, halfword);
    visible.set(0u, self);
    const u32 x = static_cast<u32>(s16_at(game, halfword));
    put8(game, frame.at(0u), incoming);
    const u32 chain_start = word(game, record) + ((x << 8) - (x << 4));
    const u32 packed = word(game, frame.at(0u));
    // The original leaves these stack copies behind; the callee reads frame+0x20 and the loop reads 0x24 and 0x28.
    put(game, frame.at(0x20u), packed);
    put(game, frame.at(0x24u), record);
    put(game, frame.at(0x28u), chain_start);
    put(game, frame.at(0xCu), 0u);
    put(game, frame.at(8u), chain_start);
    put(game, frame.at(4u), record);
    put(game, frame.at(0x10u), packed);
    put(game, frame.at(0x14u), record);
    put(game, frame.at(0x18u), chain_start);
    put(game, frame.at(0x1Cu), 0u);
    put(game, frame.at(0x2Cu), 0u);
    bool keep = true;
    while (word(game, frame.at(0x28u)) != 0u) {
        const u32 first_point = word(game, frame.at(0x28u)) + 0x38u;
        const float first_limit = func_08BBBEC4(game, first_point, first_point);
        bool clear = float_at(game, self + 0x44u) <= first_limit;
        if (!clear) {
            const u32 second_point = word(game, frame.at(0x28u)) + 0x50u;
            const float second_limit = func_08BBBEC4(game, second_point, second_point);
            clear = float_at(game, self + 0x48u) <= second_limit;
        }
        const u32 node = word(game, frame.at(0x28u));
        if (clear) {
            keep = false;
            visible.set(2u, 0u);
            put16(game, node + 0xE2u, u16_at(game, node + 0xE2u) & ~4u);
        } else {
            put16(game, node + 0xE2u, u16_at(game, node + 0xE2u) | 4u);
        }
        const u32 current = word(game, frame.at(0x28u));
        put(game, frame.at(0x2Cu), current);
        const u32 returned = func_08C46D74(game, current, frame.at(0x20u), self);
        const s32 step = static_cast<s16>(returned);
        u32 next = 0u;
        if (step >= 0) next = word(game, word(game, frame.at(0x24u))) + ((static_cast<u32>(step) << 8) - (static_cast<u32>(step) << 4));
        put(game, frame.at(0x28u), next);
    }
    if (keep) put16(game, halfword + 2u, u16_at(game, halfword + 2u) | 0x4000u);
}

} // namespace gt::game
