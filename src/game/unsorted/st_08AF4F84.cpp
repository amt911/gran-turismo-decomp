// Structured rewrites of functions from 08AF4F84 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/globals/08CD7.hpp"
#include "gt/globals/08CE0.hpp"
#include "gt/types/08AF.hpp"
#include "gt/functions/08AF.hpp"
#include "gt/game/typed.hpp"
#include "gt/game/structured.hpp"
#include "gt/render/pictures.hpp"
#include "gt/render/pixels.hpp"

#include <algorithm>

namespace gt::game {

using namespace structured;

// Tail call to 0x08AF4F34 with (0, 0xFFFF) as its first two arguments.
GT_FUNCTION(0x08AF4F84u, func_08AF4F84, Word, (Game &game)) {
    return manage_static_mutex(game, 0u, 0xFFFFu);
}

// Returns 1 when the word at +0 is the tag "3SXT" or "3SXt" (0x54585333 / 0x74585333), else 0.
GT_FUNCTION(0x08AF6CE8u, has_3sxt_tag, Word, (Game &game, Ptr<Object_08AF6CE8> self)) {
    const u32 tag = self->tag;
    return ((tag + 0xABA7ACCDu) == 0u ? 1u : 0u) | ((tag + 0x8BA7ACCDu) == 0u ? 1u : 0u);
}

// Sets up the record at +0: the half at +0xE is 1 when the half at +4 is at least 2, bytes +0x16/+0x17 are 1, the half at +0xC
// and the word at +0x10 are 0, and the half at +0x14 is 1 when the float at the word +8 is negative (NaN gives 0).
// Returns that flag in v0 (the high word of the pair is not part of the result).
GT_FUNCTION(0x08AF6FE0u, reset_record_state_2, Void, (Game &game, Ptr<Object_08AF6FE0> record)) {
    const Ptr<Object_08AF6FE0_source> source = record->source;
    const u32 kind = record->kind;
    record->fE = kind >= 2u ? 1u : 0u;
    record->f17 = 1u;
    record->source_index = 0u;
    record->ratio = 0.0f;
    record->f16 = 1u;
    const bool negative = source->f0 < 0.0f;
    const u32 flag = negative ? 1u : 0u;
    record->f14 = flag;
}

// Returns 0 when the float argument is above the threshold at 0x08CE0A14, 1 when above half of it, 2 when above a quarter, else 3.
GT_FUNCTION(0x08AF826Cu, get_threshold_band, Word, (Game &game, float value)) {
    const float threshold = g_threshold_band;
    if (threshold < value) {
        return 0u;
    }
    const float half = threshold * 0.5f;
    if (half < value) {
        return 1u;
    }
    const float quarter = threshold * 0.25f;
    return quarter < value ? 2u : 3u;
}

// Gives the 12-byte slot base + index*12 a new key and refreshes it (0x08AF6CE0(key)), unless it already has that key.
GT_FUNCTION(0x08AF8858u, set_slot_key, Word, (Game &game, Ptr<Object_08AF8858> base, u32 index, Ptr<Object_08AF6CE0> key)) {
    const Ptr<Object_08AF8858> slot = base + index * 12u;
    const Ptr<Object_08AF6CE0> current = slot->f0;
    if (current == key) return current;
    slot->f4 = 0u;
    slot->f0 = key;
    return func_08AF6CE0(game, key);
}

// Tail call to 0x08AF961C with (1, 0xFFFF) as its first two arguments.
GT_FUNCTION(0x08AF96B4u, func_08AF96B4, Word, (Game &game)) {
    return init_static_globals(game, 1u, 0xFFFFu);
}

// Calls 0x08B58960 with the floats at +0x20/+0x24 of self, then 0x08B52A08 on self+0x2C; returns 1 when that returns non-zero.
GT_FUNCTION(0x08AFAC20u, Class_08CD7738_use_picture_as_depth, Word, (Game &game, Ptr<Object_08AFA3F0> self)) {
    GT_FRAME(0x10u);
    render::set_depth_range(game, self->depth_start, self->depth_end);
    const u32 found = render::use_picture_as_depth(game, address_of(self->picture));
    return found != 0u ? 1u : 0u;
}

// Initialises the object at a0: vtable 0x08CD7798 at +0, zeros at +4..+0x20, 1.0f at +0x24 (f0 = 1.0f).
GT_FUNCTION(0x08AFB324u, Class_08CD7798_construct, Word, (Game &game, Ptr<Object_08AFB068> object)) {
    object->method_table = methods_08CD7798;
    object->f24 = 1.0f;
    for (u32 offset = 4u; offset < 0x24u; offset += 4u) put(game, object + offset, 0u);
    return methods_08CD7798;
}

} // namespace gt::game
