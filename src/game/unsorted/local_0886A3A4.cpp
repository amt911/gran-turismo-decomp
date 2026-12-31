// Functions that share the helpers of this file.
#include "gt/globals/08CB6.hpp"
#include "gt/types/0886.hpp"
#include "gt/types/08AD.hpp"
#include "gt/functions/0886.hpp"
#include "gt/functions/08AD.hpp"
#include "gt/functions/08B6.hpp"
#include "gt/functions/08B7.hpp"
#include "gt/game/typed.hpp"


namespace gt::game {

using namespace structured;

// (self, source): passes a retained copy of the counted pair at *source to set_held_shared_pair(base + 0x4238, ...) and releases it.
GT_FUNCTION(0x0886A3A4u, set_shared_pair, Word, (Game &game, Ptr<Object_0886A3A4> self, Ptr<Object_0886A3A4_1> source)) {
    GT_FRAME(0x20u);
    GT_LOCAL(Object_0886BB40_1, local_0, 0u);
    const Ptr<Object_0886A3A4_base> base = self->base;
    const u32 control = source->control;
    local_0.control = control;
    local_0.f0 = source->f0;
    retain_block(game, control);
    const u32 result = set_held_shared_pair(game, address_of(base->held_shared_pair), &local_0);
    const u32 held = local_0.control;
    if (held == 0u) return result;
    if (!count_down(game, held + 4u)) return 1u;
    call_virtual(game, held, 8u, {held});
    if (!count_down(game, held + 8u)) return 1u;
    return call_virtual(game, held, 0xCu, {held}).v0;
}

// Finds get_slot_descriptor(object, name, 0); without one answers the pair at 0x08CB65D0. With one, optionally maps the value
// through clamp_or_wrap_value when transform is set, widens it with convert_int64_to_double, converts the object's word +0xC with
// convert_int_to_double and combines the pairs with divide_doubles, answering that pair.
GT_FUNCTION(0x08ADD1ECu, get_slot_value_ratio, DoubleWord, (Game &game, u32 obj, u32 name, u32 lo_in, u32 hi_in, u32 map, u32 flags, u32, u32)) {
    GT_FRAME(0x20u);
    const Ptr<Object_08ADCF48> found = get_slot_descriptor(game, obj, name, 0u);
    if (found == 0u) return pair(g_slot_ratio_default_low, g_slot_ratio_default_high);
    const u32 field = found->slot_value;
    u32 lo = lo_in;
    u32 hi = hi_in;
    if (map != 0u) {
        const u32 mapped = clamp_or_wrap_value(game, found, name, lo_in, hi_in, flags);
        lo = mapped;
        hi = static_cast<u32>(signed_of(mapped) >> 31);
    }
    const u64 widened = convert_int64_to_double(game, lo, hi);
    const u64 converted = convert_int_to_double(game, field);
    return divide_doubles(game, static_cast<u32>(widened), static_cast<u32>(widened >> 32), static_cast<u32>(converted), static_cast<u32>(converted >> 32));
}

} // namespace gt::game
