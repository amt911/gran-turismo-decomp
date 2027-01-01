// Structured rewrites of functions from 08B4880C on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/types/08B4.hpp"
#include "gt/types/shared.hpp"
#include "gt/functions/08B3.hpp"
#include "gt/functions/08B4.hpp"
#include "gt/game/typed.hpp"
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_08B4880C {

using namespace gt::game::structured;

} // namespace st_08B4880C
} // namespace gt::game

namespace gt::game {

using namespace structured;
using namespace st_08B4880C;

// strcmp of the first argument with the string whose pointer the second argument points at.
GT_FUNCTION(0x08B4880Cu, func_08B4880C, Word, (Game &game, Ptr<u8> text, Ptr<Object_08B4880C_1> object)) {
    const Ptr<u8> other = object->f0;
    return gt_libc_strcmp(game, text, other);
}

// strcmp of the first argument with the string whose pointer the second argument points at.
GT_FUNCTION(0x08B48840u, func_08B48840, Word, (Game &game, Ptr<u8> text, Ptr<Object_08B48840_1> object)) {
    const Ptr<u8> other = object->f0;
    return gt_libc_strcmp(game, text, other);
}

// (-, object, value): passes (object, value) on to 0x08B48848; returns 0 when there is no object.
GT_FUNCTION(0x08B4889Cu, forward_value_lookup, Word, (Game &game, Ptr<Object_08B487AC>, Ptr<Object_08B48848> object, u32 value)) {
    if (object == 0u) return object;
    return lookup_named_table_value(game, object, value);
}

// (self, -, value): when self's first word is set, 0x08B48814 finds an entry for self and 0x08B4889C gets (self, entry, value).
// Returns 0 when the first word is 0.
GT_FUNCTION(0x08B488BCu, find_value_for_key, Word, (Game &game, Ptr<Object_08B487AC> self, u32 key, u32 value)) {
    Ptr<Object_08B48848> entry = 0u;
    {
        GT_FRAME(0x10u);
        if (self->owned_buffer == 0u) return 0u;
        entry = find_entry_pointer_by_key(game, self, key);
    }
    return forward_value_lookup(game, self, entry, value);
}

// (record, delta): relocates the two pointers of an 8-byte record by delta; null pointers stay null.
GT_FUNCTION(0x08B4891Cu, relocate_record_two_pointers, Void, (Game &game, Ptr<Object_08B4891C> record, u32 delta)) {
    const u32 first = record->f0;
    if (first != 0u) record->f0 = delta + first;
    const u32 second = record->f4;
    if (second != 0u) record->f4 = delta + second;
}

// (list, delta): relocates a record list (pointer at +0, count at +4, 8-byte records at +8) by delta, then each record.
GT_FUNCTION(0x08B48944u, relocate_record_list, Void, (Game &game, Ptr<Object_08B48944> list, u32 delta)) {
    GT_FRAME(0x10u);
    const u32 pointer = list->f0;
    if (pointer != 0u) list->f0 = delta + pointer;
    const Ptr<Object_08B4891C> records = list->f8;
    if (records != 0u) list->f8 = delta + records;
    const s32 count = list->count;
    if (count <= 0) {
        return;
    }
    s32 index = 0;
    do {
        relocate_record_two_pointers(game, list->f8 + static_cast<u32>(index) * 8u, delta);
        ++index;
    } while (index < list->count);
}

// (object, x): converts x by the mode at object+0x10: modes 1 and 2 scale it, modes 3 and 4 give 100 / x, others keep it.
GT_FUNCTION(0x08B48FA0u, convert_fuel_value, Float, (Game &game, Ptr<Object_08B48FA0> self, float input)) {
    const s32 mode = signed_of(self->mode);
    float result = input;
    if (mode == 2) {
        result = input * float_of(0x3E61413Bu);
    } else if (mode < 3) {
        if (mode == 1) result = input * float_of(0x3E874251u);
    } else if (mode < 5) {
        result = 100.0f / input;
    }
    return result;
}

// (setting, x): x scaled by 0.000625 when the word at setting is 1, by 0.001 otherwise.
GT_FUNCTION(0x08B49150u, convert_metres_to_distance_unit, Float, (Game &game, Ptr<Object_08B49150> kUnitSettings, float metres)) {
    const u32 mode = kUnitSettings->mode;
    const float factor = float_of(mode == 1u ? 0x3A22E4C7u : 0x3A83126Fu);
    return metres * factor;
}

// 0x08B49504 with (0, 0xFFFF).
GT_FUNCTION(0x08B49528u, func_08B49528, Word, (Game &game)) {
    return apply_default_units_on_init(game, 0u, 0xFFFFu);
}

// 0x08B49504 with (1, 0xFFFF).
GT_FUNCTION(0x08B49534u, func_08B49534, Word, (Game &game)) {
    return apply_default_units_on_init(game, 1u, 0xFFFFu);
}

// 0x08B495F8 with (1, 0xFFFF).
GT_FUNCTION(0x08B4961Cu, func_08B4961C, Word, (Game &game)) {
    return run_static_initializer_3(game, 1u, 0xFFFFu);
}

} // namespace gt::game

