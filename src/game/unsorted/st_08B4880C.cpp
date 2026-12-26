// Structured rewrites of functions from 08B4880C on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/functions/08B3.hpp"
#include "gt/functions/08B4.hpp"
#include "gt/game/typed.hpp"
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_08B4880C {

using namespace gt::game::structured;

// MUnit::GetCourseLengthString: (units, length, from) -> the length in the shown unit, rounded. `from` is 0 for km, 1 for
// miles; the shown unit is km when the word at units is 0. A length already in the shown unit is returned as it is.
void func_08B491D0(Runtime &rt, AllegrexContext &ctx) {
    const u32 units = argument(ctx, 0);
    const u32 length = argument(ctx, 1);
    const u32 from = argument(ctx, 2);
    const bool shown_in_km = word(rt, units) == 0u;
    const u32 shown_unit = shown_in_km ? 0u : 1u;
    if (from == shown_unit) {
        give(ctx, length);
        return;
    }
    const float factor = float_of(shown_in_km ? 0x3FCDF3B6u : 0x3F1F136Au);
    const float converted = static_cast<float>(signed_of(length)) * factor;
    give(ctx, static_cast<u32>(gt::trunc_word(converted + 0.5f)));
}

} // namespace st_08B4880C
} // namespace gt::game

namespace gt::game {

using namespace structured;
using namespace st_08B4880C;

// strcmp of the first argument with the string whose pointer the second argument points at.
GT_FUNCTION(0x08B4880Cu, func_08B4880C, Word, (Game &game, u32 text, u32 a1)) {
    const u32 other = word(game, a1);
    return gt_libc_strcmp(game, text, other);
}

// strcmp of the first argument with the string whose pointer the second argument points at.
GT_FUNCTION(0x08B48840u, func_08B48840, Word, (Game &game, u32 text, u32 a1)) {
    const u32 other = word(game, a1);
    return gt_libc_strcmp(game, text, other);
}

// (-, object, value): passes (object, value) on to 0x08B48848; returns 0 when there is no object.
GT_FUNCTION(0x08B4889Cu, func_08B4889C, Word, (Game &game, u32, u32 object, u32 value)) {
    if (object == 0u) return object;
    return func_08B48848(game, object, value);
}

// (self, -, value): when self's first word is set, 0x08B48814 finds an entry for self and 0x08B4889C gets (self, entry, value).
// Returns 0 when the first word is 0.
GT_FUNCTION(0x08B488BCu, func_08B488BC, Word, (Game &game, u32 self, u32 a1, u32 value)) {
    u32 entry = 0u;
    {
        Frame frame(game, 0x10u);
        if (word(game, self) == 0u) return 0u;
        entry = func_08B48814(game, self, a1);
    }
    return func_08B4889C(game, self, entry, value);
}

// (record, delta): relocates the two pointers of an 8-byte record by delta; null pointers stay null.
GT_FUNCTION(0x08B4891Cu, func_08B4891C, Void, (Game &game, u32 record, u32 delta)) {
    const u32 first = word(game, record);
    if (first != 0u) put(game, record, delta + first);
    const u32 second = word(game, record + 4u);
    if (second != 0u) put(game, record + 4u, delta + second);
}

// (list, delta): relocates a record list (pointer at +0, count at +4, 8-byte records at +8) by delta, then each record.
GT_FUNCTION(0x08B48944u, func_08B48944, Void, (Game &game, u32 list, u32 delta)) {
    Frame frame(game, 0x10u);
    const u32 pointer = word(game, list);
    if (pointer != 0u) put(game, list, delta + pointer);
    const u32 records = word(game, list + 8u);
    if (records != 0u) put(game, list + 8u, delta + records);
    const s32 count = s32_at(game, list + 4u);
    if (count <= 0) {
        return;
    }
    s32 index = 0;
    do {
        func_08B4891C(game, word(game, list + 8u) + static_cast<u32>(index) * 8u, delta);
        ++index;
    } while (index < s32_at(game, list + 4u));
}

// (object, x): converts x by the mode at object+0x10: modes 1 and 2 scale it, modes 3 and 4 give 100 / x, others keep it.
GT_FUNCTION(0x08B48FA0u, func_08B48FA0, Float, (Game &game, u32 a0, float input)) {
    const s32 mode = s32_at(game, a0 + 0x10u);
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
GT_FUNCTION(0x08B49150u, func_08B49150, Float, (Game &game, u32 a0, float f0)) {
    const u32 mode = word(game, a0);
    const float factor = float_of(mode == 1u ? 0x3A22E4C7u : 0x3A83126Fu);
    return f0 * factor;
}

// 0x08B49504 with (0, 0xFFFF).
GT_FUNCTION(0x08B49528u, func_08B49528, Word, (Game &game)) {
    return func_08B49504(game, 0u, 0xFFFFu);
}

// 0x08B49504 with (1, 0xFFFF).
GT_FUNCTION(0x08B49534u, func_08B49534, Word, (Game &game)) {
    return func_08B49504(game, 1u, 0xFFFFu);
}

// 0x08B495F8 with (1, 0xFFFF).
GT_FUNCTION(0x08B4961Cu, func_08B4961C, Word, (Game &game)) {
    return func_08B495F8(game, 1u, 0xFFFFu);
}

} // namespace gt::game

GT_DECOMP_NESTED(0x08B491D0u, gt::game::st_08B4880C::func_08B491D0, gt::ReturnKind::Word);
