// Functions that share the helpers of this file.
#include "gt/types/088A.hpp"
#include "gt/types/08AF.hpp"
#include "gt/types/08B0.hpp"
#include "gt/types/shared.hpp"
#include "gt/functions/088A.hpp"
#include "gt/functions/08B0.hpp"
#include "gt/functions/08BB.hpp"
#include "gt/functions/08C4.hpp"
#include "gt/game/typed.hpp"


namespace gt::game {

using namespace structured;

// Looks up the elements of `first` and `second` (0x430 bytes each, through the id table at table + 0x10), calls the
// optional hook at table + 0x24 with them and the float, then ends with the optional hook at table + 0x2C.
GT_FUNCTION(0x088A1444u, func_088A1444, Word, (Game &game, u32 first, u32 second, Ptr<Object_088A1444_2> table, float amount)) {
    u32 hook = 0u;
    u32 before = 0u;
    u32 other = 0u;
    Ptr<s16> second_id = 0u;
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
        const Ptr<s16> ids = table->f10;
        base = table->f8;
        const u32 element = base + static_cast<u32>(ids[first]) * 0x430u;
        second_id = address_of(ids[second]);
        if (second != 0xFFFFFFFFu) other = base + static_cast<u32>(*second_id) * 0x430u;
        before = table->f24;
        if (before != 0u) {
            const u32 user = table->f28;
            result = call_pointer(game, before, {first, second, element, other, user, base}, {amount}).v0;
        }
        hook = table->f2C;
    }
    if (before == 0u) low_word_before(game, 0u);
    if (hook == 0u) return result;
    const u32 data = table->f30;
    if (before != 0u) return call_address(game, hook, {first, second, data}, {amount}).v0;
    return call_address(game, hook, {first, second, data, other, second_id, base}, {amount}).v0;
}

// Picks the record the s16 table (self+0x10) names for `index` (at least 0), gives it `value` (flag chooses the setter) and
// then its element of the table at self+0x4C. Returns the record.
GT_FUNCTION(0x088A1A3Cu, func_088A1A3C, Word, (Game &game, Ptr<Object_088A1A3C> self, u32 index, Ptr<Object_0881AFA0_1> value, u32 flag)) {
    Frame frame(game, 0x10u);
    const SavedAndReloaded saved(game, frame, {{18u, 0x8u}, {17u, 0x4u}, {16u, 0x0u}, {31u, 0xCu}});
    const Ptr<s16> indices = self->f10;
    const Ptr<Object_088A1A3C_records> records = self->f8;
    const s32 entry = indices[index];
    const u32 number = entry > 0 ? static_cast<u32>(entry) : 0u;
    const Ptr<Object_0881AFA0_1> record = records + number * 0x430u + 8u;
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
    func_088A6068(game, record, self->f4C + number * 0x690u);
    return record;
}

// Walks a chain of 0xF0-byte nodes starting at word(record) + 0xF0 * (signed halfword at `halfword`). Bit 2 of node+0xE2 is cleared when the
// float at self+0x44 (node+0x38) or self+0x48 (node+0x50) is <= what 0x08BBBEC4 returns, otherwise set; 0x08C46D74 gives the next index
// (negative ends). The byte in v0 on entry goes to the frame and is passed on as a stack value. If nothing was cleared, the halfword at
// halfword+2 gets 0x4000. (In the original v0 is then that value, else 0.)
GT_FUNCTION(0x08B059D0u, func_08B059D0, Void, (Game &game, Ptr<Object_089AFA10_2> self, Ptr<Object_08AFD994_1> record, Ptr<Object_08B059D0_2> halfword)) {
    const u32 incoming = low_word_left(game);
    Frame frame(game, 0x40u);
    const SavedAndReloaded saved(game, frame, {{18u, 0x38u}, {17u, 0x34u}, {16u, 0x30u}, {31u, 0x3Cu}});
    VisibleRegisters visible(game);
    visible.set(2u, 1u);
    visible.set(1u, halfword);
    visible.set(0u, self);
    const u32 x = static_cast<u32>(halfword->f0);
    put8(game, frame.at(0u), incoming);
    const u32 chain_start = record->f0.f0 + ((x << 8) - (x << 4));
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
        const Ptr<Object_08B059D0_first_point> first_point = word(game, frame.at(0x28u)) + 0x38u;
        const float first_limit = func_08BBBEC4(game, address_of(first_point->f0), address_of(first_point->f0));
        bool clear = self->f44 <= first_limit;
        if (!clear) {
            const Ptr<Object_08B059D0_second_point> second_point = word(game, frame.at(0x28u)) + 0x50u;
            const float second_limit = func_08BBBEC4(game, address_of(second_point->f0), address_of(second_point->f0));
            clear = float_at(game, self + 0x48u) <= second_limit;
        }
        const Ptr<Object_08B059D0_node> node = word(game, frame.at(0x28u));
        if (clear) {
            keep = false;
            visible.set(2u, 0u);
            node->fE2 &= ~4u;
        } else {
            node->fE2 |= 4u;
        }
        const Ptr<Object_08AFD524> current = word(game, frame.at(0x28u));
        put(game, frame.at(0x2Cu), current);
        const u32 returned = func_08C46D74(game, current, frame.at(0x20u), self);
        const s32 step = static_cast<s16>(returned);
        u32 next = 0u;
        if (step >= 0) next = word(game, word(game, frame.at(0x24u))) + ((static_cast<u32>(step) << 8) - (static_cast<u32>(step) << 4));
        put(game, frame.at(0x28u), next);
    }
    if (keep) halfword->f2 |= 0x4000u;
}

} // namespace gt::game
