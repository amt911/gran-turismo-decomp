// Structured rewrites of functions from 08B4880C on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_08B4880C {

using namespace gt::game::structured;

// strcmp of the first argument with the string whose pointer the second argument points at.
void func_08B4880C(Runtime &rt, AllegrexContext &ctx) {
    const u32 text = argument(ctx, 0);
    const u32 other = word(rt, argument(ctx, 1));
    tail_call(ctx, guest::strcmp, {text, other});
}

// strcmp of the first argument with the string whose pointer the second argument points at.
void func_08B48840(Runtime &rt, AllegrexContext &ctx) {
    const u32 text = argument(ctx, 0);
    const u32 other = word(rt, argument(ctx, 1));
    tail_call(ctx, guest::strcmp, {text, other});
}

// (-, object, value): passes (object, value) on to 0x08B48848; returns 0 when there is no object.
void func_08B4889C(Runtime &rt, AllegrexContext &ctx) {
    (void)rt;
    const u32 object = argument(ctx, 1);
    const u32 value = argument(ctx, 2);
    give(ctx, object);
    if (object == 0u) return;
    tail_call(ctx, 0x08B48848u, {object, value});
}

// (self, -, value): when self's first word is set, 0x08B48814 finds an entry for self and 0x08B4889C gets (self, entry, value).
// Returns 0 when the first word is 0.
void func_08B488BC(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    const u32 value = argument(ctx, 2);
    u32 entry = 0u;
    {
        GuestFrame frame(ctx, 0x10u);
        give(ctx, 0u);
        if (word(rt, self) == 0u) return;
        entry = call(rt, ctx, 0x08B48814u, {self});
    }
    tail_call(ctx, 0x08B4889Cu, {self, entry, value});
}

// (record, delta): relocates the two pointers of an 8-byte record by delta; null pointers stay null.
void func_08B4891C(Runtime &rt, AllegrexContext &ctx) {
    const u32 record = argument(ctx, 0);
    const u32 delta = argument(ctx, 1);
    const u32 first = word(rt, record);
    if (first != 0u) put(rt, record, delta + first);
    const u32 second = word(rt, record + 4u);
    if (second != 0u) put(rt, record + 4u, delta + second);
    give(ctx, second);
}

// (list, delta): relocates a record list (pointer at +0, count at +4, 8-byte records at +8) by delta, then each record.
void func_08B48944(Runtime &rt, AllegrexContext &ctx) {
    const u32 list = argument(ctx, 0);
    const u32 delta = argument(ctx, 1);
    GuestFrame frame(ctx, 0x10u);
    const u32 pointer = word(rt, list);
    if (pointer != 0u) put(rt, list, delta + pointer);
    const u32 records = word(rt, list + 8u);
    if (records != 0u) put(rt, list + 8u, delta + records);
    const s32 count = s32_at(rt, list + 4u);
    if (count <= 0) {
        give(ctx, static_cast<u32>(count));
        return;
    }
    s32 index = 0;
    do {
        call(rt, ctx, 0x08B4891Cu, {word(rt, list + 8u) + static_cast<u32>(index) * 8u, delta});
        ++index;
    } while (index < s32_at(rt, list + 4u));
    give(ctx, 0u);
}

// (object, x): converts x by the mode at object+0x10: modes 1 and 2 scale it, modes 3 and 4 give 100 / x, others keep it.
void func_08B48FA0(Runtime &rt, AllegrexContext &ctx) {
    const s32 mode = s32_at(rt, argument(ctx, 0) + 0x10u);
    const float input = float_argument(ctx, 0);
    float result = input;
    if (mode == 2) {
        result = input * float_of(0x3E61413Bu);
    } else if (mode < 3) {
        if (mode == 1) result = input * float_of(0x3E874251u);
    } else if (mode < 5) {
        result = 100.0f / input;
    }
    give_float(ctx, result);
}

// (setting, x): x scaled by 0.000625 when the word at setting is 1, by 0.001 otherwise.
void func_08B49150(Runtime &rt, AllegrexContext &ctx) {
    const u32 mode = word(rt, argument(ctx, 0));
    const float factor = float_of(mode == 1u ? 0x3A22E4C7u : 0x3A83126Fu);
    give_float(ctx, float_argument(ctx, 0) * factor);
}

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

// 0x08B49504 with (0, 0xFFFF).
void func_08B49528(Runtime &rt, AllegrexContext &ctx) {
    (void)rt;
    tail_call(ctx, 0x08B49504u, {0u, 0xFFFFu});
}

// 0x08B49504 with (1, 0xFFFF).
void func_08B49534(Runtime &rt, AllegrexContext &ctx) {
    (void)rt;
    tail_call(ctx, 0x08B49504u, {1u, 0xFFFFu});
}

// 0x08B495F8 with (1, 0xFFFF).
void func_08B4961C(Runtime &rt, AllegrexContext &ctx) {
    (void)rt;
    tail_call(ctx, 0x08B495F8u, {1u, 0xFFFFu});
}

} // namespace st_08B4880C
} // namespace gt::game

GT_DECOMP(0x08B4880Cu, gt::game::st_08B4880C::func_08B4880C, gt::ReturnKind::Word);
GT_DECOMP(0x08B48840u, gt::game::st_08B4880C::func_08B48840, gt::ReturnKind::Word);
GT_DECOMP(0x08B4889Cu, gt::game::st_08B4880C::func_08B4889C, gt::ReturnKind::Word);
GT_DECOMP(0x08B488BCu, gt::game::st_08B4880C::func_08B488BC, gt::ReturnKind::Word);
GT_DECOMP(0x08B4891Cu, gt::game::st_08B4880C::func_08B4891C, gt::ReturnKind::Word);
GT_DECOMP(0x08B48944u, gt::game::st_08B4880C::func_08B48944, gt::ReturnKind::Word);
GT_DECOMP(0x08B48FA0u, gt::game::st_08B4880C::func_08B48FA0, gt::ReturnKind::Float);
GT_DECOMP(0x08B49150u, gt::game::st_08B4880C::func_08B49150, gt::ReturnKind::Float);
GT_DECOMP_NESTED(0x08B491D0u, gt::game::st_08B4880C::func_08B491D0, gt::ReturnKind::Word);
GT_DECOMP(0x08B49528u, gt::game::st_08B4880C::func_08B49528, gt::ReturnKind::Word);
GT_DECOMP(0x08B49534u, gt::game::st_08B4880C::func_08B49534, gt::ReturnKind::Word);
GT_DECOMP(0x08B4961Cu, gt::game::st_08B4880C::func_08B4961C, gt::ReturnKind::Word);
