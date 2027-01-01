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
GT_FUNCTION(0x088A1444u, invoke_element_pair_hooks, Word, (Game &game, u32 first, u32 second, Ptr<Object_088A1444_2> table, float amount)) {
    u32 hook = 0u;
    u32 before = 0u;
    u32 other = 0u;
    Ptr<s16> second_id = 0u;
    u32 base = 0u;
    u32 result = 0u;
    {
        GT_FRAME(0x20u);
        const SavedAndReloaded saved(game, frame, {{18u, 0x8u}, {17u, 0x4u}, {16u, 0x0u}, {31u, 0xCu}});
        const SavedFloats floats(game, frame, 0x10u, 1u);
        VisibleRegisters visible(game);
        visible.set(2u, first);
        visible.set(1u, second);
        visible.set(0u, table);
        const Ptr<s16> ids = table->ids;
        base = table->base;
        const u32 element = base + static_cast<u32>(ids[first]) * 0x430u;
        second_id = address_of(ids[second]);
        if (second != 0xFFFFFFFFu) other = base + static_cast<u32>(*second_id) * 0x430u;
        before = table->before;
        if (before != 0u) {
            const u32 user = table->user;
            result = call_pointer(game, before, {first, second, element, other, user, base}, {amount}).v0;
        }
        hook = table->hook;
    }
    if (before == 0u) low_word_before(game, 0u);
    if (hook == 0u) return result;
    const u32 data = table->f30;
    if (before != 0u) return call_address(game, hook, {first, second, data}, {amount}).v0;
    return call_address(game, hook, {first, second, data, other, second_id, base}, {amount}).v0;
}

// Picks the record the s16 table (self+0x10) names for `index` (at least 0), gives it `value` (flag chooses the setter) and
// then its element of the table at self+0x4C. Returns the record.
GT_FUNCTION(0x088A1A3Cu, set_up_indexed_car_record, Word, (Game &game, Ptr<Object_088A1A3C> self, u32 index, Ptr<Object_0881AFA0_1> value, u32 flag)) {
    GT_FRAME(0x10u);
    const SavedAndReloaded saved(game, frame, {{18u, 0x8u}, {17u, 0x4u}, {16u, 0x0u}, {31u, 0xCu}});
    const Ptr<s16> indices = self->indices;
    const Ptr<Object_088A1A3C_records> records = self->records;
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
    build_current_entry_parameters(game, record, self->entry_parameters + number * 0x690u);
    return record;
}

// Walks a chain of 0xF0-byte nodes starting at word(record) + 0xF0 * (signed halfword at `halfword`). Bit 2 of node+0xE2 is cleared when the
// float at self+0x44 (node+0x38) or self+0x48 (node+0x50) is <= what 0x08BBBEC4 returns, otherwise set; 0x08C46D74 gives the next index
// (negative ends). The byte in v0 on entry goes to the frame and is passed on as a stack value. If nothing was cleared, the halfword at
// halfword+2 gets 0x4000. (In the original v0 is then that value, else 0.)
GT_FUNCTION(0x08B059D0u, update_chain_resting_flags, Void, (Game &game, Ptr<Object_089AFA10_2> self, Ptr<Object_08AFD994_1> record, Ptr<Object_08B059D0_2> halfword)) {
    const u32 incoming = low_word_left(game);
    GT_FRAME(0x40u);
    GT_LOCAL(u32, local_4, 4u);
    GT_LOCAL(u32, local_8, 8u);
    GT_LOCAL(u32, local_C, 0xCu);
    GT_LOCAL(u32, local_10, 0x10u);
    GT_LOCAL(u32, local_14, 0x14u);
    GT_LOCAL(u32, local_18, 0x18u);
    GT_LOCAL(u32, local_1C, 0x1Cu);
    GT_LOCAL(u32[4], local_20, 0x20u);
    const SavedAndReloaded saved(game, frame, {{18u, 0x38u}, {17u, 0x34u}, {16u, 0x30u}, {31u, 0x3Cu}});
    VisibleRegisters visible(game);
    visible.set(2u, 1u);
    visible.set(1u, halfword);
    visible.set(0u, self);
    const u32 x = static_cast<u32>(halfword->f0);
    put8(game, frame.at(0u), incoming);
    const u32 chain_start = record->record_array.begin + ((x << 8) - (x << 4));
    const u32 packed = word(game, frame.at(0u));
    // The original leaves these stack copies behind; the callee reads frame+0x20 and the loop reads 0x24 and 0x28.
    local_20[0] = packed;
    local_20[1] = record;
    local_20[2] = chain_start;
    local_C = 0u;
    local_8 = chain_start;
    local_4 = record;
    local_10 = packed;
    local_14 = record;
    local_18 = chain_start;
    local_1C = 0u;
    local_20[3] = 0u;
    bool keep = true;
    while (local_20[2] != 0u) {
        const Ptr<Object_08B059D0_first_point> first_point = local_20[2] + 0x38u;
        const float first_limit = func_08BBBEC4(game, address_of(first_point->point), address_of(first_point->point));
        bool clear = self->rest_limit <= first_limit;
        if (!clear) {
            const Ptr<Object_08B059D0_second_point> second_point = local_20[2] + 0x50u;
            const float second_limit = func_08BBBEC4(game, address_of(second_point->point), address_of(second_point->point));
            clear = float_at(game, self + 0x48u) <= second_limit;
        }
        const Ptr<Object_08B059D0_node> node = local_20[2];
        if (clear) {
            keep = false;
            visible.set(2u, 0u);
            node->flags &= ~4u;
        } else {
            node->flags |= 4u;
        }
        const Ptr<Object_08AFD524> current = local_20[2];
        local_20[3] = current;
        const u32 returned = forward_variadic_call(game, current, address_of(local_20[0]), self);
        const s32 step = static_cast<s16>(returned);
        u32 next = 0u;
        if (step >= 0) next = word(game, local_20[1]) + ((static_cast<u32>(step) << 8) - (static_cast<u32>(step) << 4));
        local_20[2] = next;
    }
    if (keep) halfword->flags |= 0x4000u;
}

} // namespace gt::game
