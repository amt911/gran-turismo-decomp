// Functions that share the helpers of this file.
#include "gt/types/0886.hpp"
#include "gt/types/08AD.hpp"
#include "gt/functions/0886.hpp"
#include "gt/functions/08AD.hpp"
#include "gt/functions/08B6.hpp"
#include "gt/functions/08B7.hpp"
#include "gt/game/typed.hpp"


namespace gt::game {

using namespace structured;

// (self, source): passes a retained copy of the counted pair at *source to func_0886BB40(base + 0x4238, ...) and releases it.
GT_FUNCTION(0x0886A3A4u, func_0886A3A4, Word, (Game &game, Ptr<Object_0886A3A4> self, Ptr<Object_0886A3A4_1> source)) {
    Frame frame(game, 0x20u);
    const Ptr<Object_0886A3A4_base> base = self->f4;
    const u32 control = source->f4;
    put(game, frame.at(4u), control);
    put(game, frame.at(0u), source->f0);
    retain_block(game, control);
    const u32 result = func_0886BB40(game, address_of(base->f4238), frame.at(0u));
    const u32 held = word(game, frame.at(4u));
    if (held == 0u) return result;
    if (!count_down(game, held + 4u)) return 1u;
    call_virtual(game, held, 8u, {held});
    if (!count_down(game, held + 8u)) return 1u;
    return call_virtual(game, held, 0xCu, {held}).v0;
}

// Finds func_08ADBE98(object, name, 0); without one answers the pair at 0x08CB65D0. With one, optionally maps the value
// through func_08ADCF48 when transform is set, widens it with func_08B6EE80, converts the object's word +0xC with
// func_08B71CE0 and combines the pairs with func_08B71720, answering that pair.
GT_FUNCTION(0x08ADD1ECu, func_08ADD1EC, DoubleWord, (Game &game, u32 obj, u32 name, u32 lo_in, u32 hi_in, u32 map, u32 flags, u32, u32)) {
    Frame frame(game, 0x20u);
    const Ptr<Object_08ADCF48> found = func_08ADBE98(game, obj, name, 0u);
    if (found == 0u) return pair(word(game, 0x08CB65D0u), word(game, 0x08CB65D4u));
    const u32 field = found->fC;
    u32 lo = lo_in;
    u32 hi = hi_in;
    if (map != 0u) {
        const u32 mapped = func_08ADCF48(game, found, name, lo_in, hi_in, flags);
        lo = mapped;
        hi = static_cast<u32>(signed_of(mapped) >> 31);
    }
    const u64 widened = func_08B6EE80(game, lo, hi);
    const u64 converted = func_08B71CE0(game, field);
    return func_08B71720(game, static_cast<u32>(widened), static_cast<u32>(widened >> 32), static_cast<u32>(converted), static_cast<u32>(converted >> 32));
}

} // namespace gt::game
