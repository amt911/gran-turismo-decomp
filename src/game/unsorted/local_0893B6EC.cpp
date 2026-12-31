// Functions that share the helpers of this file.
#include "gt/globals/08CAE.hpp"
#include "gt/globals/08CDE.hpp"
#include "gt/globals/08CF3.hpp"
#include "gt/types/08A6.hpp"
#include "gt/types/088A.hpp"
#include "gt/types/0894.hpp"
#include "gt/types/0895.hpp"
#include "gt/types/08A4.hpp"
#include "gt/functions/0893.hpp"
#include "gt/functions/0894.hpp"
#include "gt/functions/0895.hpp"
#include "gt/functions/08A4.hpp"
#include "gt/functions/08A5.hpp"
#include "gt/functions/08A6.hpp"
#include "gt/functions/08A7.hpp"
#include "gt/functions/08A8.hpp"
#include "gt/functions/08B8.hpp"
#include "gt/game/typed.hpp"


namespace gt::game {

using namespace structured;

// Raises the level kept at state + 0x740 (state = word at owner + 8): owner, mode, byte stored with it, input.
// Mode -1 does nothing. Modes 0 / 1 give input / 10000, mode 2 gives |input / 50| (at least 0.2), others 0.
// The clamp keeps the level in [0, 1] (below 0.2 it becomes 0); in mode 0 the owner's first word through 0x0894D050 halves it.
GT_FUNCTION(0x0893B6ECu, raise_stored_level, Void, (Game &game, Ptr<Car> owner, u32 mode, u32 stored_byte, float input)) {
    GT_FRAME(0x20u);
    const Ptr<CarState> state = owner->state;
    if (mode == 0xFFFFFFFFu) return;
    float level = 0.0f;
    bool clamp = true;
    if (mode == 0u || mode == 1u) {
        level = input / float_of(0x461C4000u);
    } else if (mode == 2u) {
        level = input / float_of(0x42480000u);
        if (level < 0.0f) level = -level;
        if (level < float_of(0x3E4CCCCDu)) {
            level = float_of(0x3E4CCCCDu);
            clamp = false;
        }
    }
    if (clamp) {
        if (float_of(0x3F800000u) < level) level = float_of(0x3F800000u);
        else if (level < float_of(0x3E4CCCCDu)) level = 0.0f;
        if (mode == 0u && get_mode_code(game, owner->world) != 0u) level = psp_mul(level, 0.5f);
    }
    if (state->stored_level < level) {
        state->f749 = stored_byte;
        state->stored_level = level;
        state->stored_mode = mode;
    }
}

// Unpacks the byte settings at 0x08CDE508 + 0x1C5..0x1D7 into the record at 0x08CF35A0: plain values as words,
// percentages as fractions of 1, and four bytes scaled by the float 0x3E8E38E4.
GT_FUNCTION(0x0895B454u, unpack_feedback_settings, Void, (Game &game)) {
    constexpr Ptr<u8> source = pointer_cast<u8>(&g_settings_table);
    constexpr Ptr<Object_0895B454_target> target = &g_slip_feedback_settings;
    const auto byte = [&](u32 offset) { return u32(source[offset]); };
    const auto percent = [&](u32 offset) { return static_cast<float>(byte(offset)) / 100.0f; };
    const float scale = float_of(0x3E8E38E4u);
    const auto scaled = [&](u32 offset) { return static_cast<float>(byte(offset)) * scale; };

    target->f0 = byte(0x1C5u);
    target->f34 = scaled(0x1D2u);
    target->f38 = scaled(0x1D3u);
    target->f4 = byte(0x1C6u);
    target->f8 = percent(0x1C7u);
    target->fC = percent(0x1C8u);
    target->f10 = percent(0x1C9u);
    target->f14 = byte(0x1CAu);
    target->f18 = percent(0x1CBu);
    target->f1C = percent(0x1CCu);
    target->f20 = percent(0x1CDu);
    target->f24 = byte(0x1CEu);
    target->f28 = byte(0x1CFu);
    target->f2C = byte(0x1D0u);
    target->f30 = byte(0x1D1u);
    target->f3C = byte(0x1D4u);
    target->f40 = byte(0x1D5u);
    target->f48 = scaled(0x1D7u);
    target->f44 = scaled(0x1D6u);
}

// Builds a list from the text at 0x08CAE358 and the 12 name / integer entries at 0x08CDEF40, then hands it to the
// object held by `holder`. Returns what the last holder destroy leaves.
GT_FUNCTION(0x08A4646Cu, define_constant_table, Word, (Game &game, Ptr<Object_08A4646C> holder)) {
    GT_FRAME(0x40u);
    GT_LOCAL(Object_08A69B3C, local_0, 0u);
    GT_LOCAL(u32, local_4, 4u);
    GT_LOCAL(u32, local_8, 8u);
    GT_LOCAL(u32, local_C, 0xCu);
    Symbol_from_text(game, &local_0, text_08CAE358);
    const Ptr<hModule> object = allocate_memory(game, 0x38u, 4u);
    hModule_construct(game, object, &local_0.symbol);
    local_4 = object;
    Holder_copy(game, &local_C, address_of(local_4));
    Symbol_release(game, &local_0.symbol);
    for (Ptr<Object_08A4646C_entry> entry = &g_constant_table_entries; entry != data_constant_table_end; ++entry) {
        const Ptr<Object_08808D54> list = local_C;
        if (list == 0u) gt_core_null_object_check(game);
        const u32 name = entry->name;
        const u32 value = entry->f4;
        adhoc_new_integer_object(game, address_of(local_8), value);
        call_named_method_with_argument(game, list, name, &local_8);
        gt_core_holder_destroy(game, &local_8);
    }
    const Ptr<Object_08808D54> member = holder->f0;
    if (member == 0u) gt_core_null_object_check(game);
    define_holder_by_name(game, member, pointer_cast<Object_08A7CE50_1>(&local_C));
    return gt_core_holder_destroy(game, &local_C);
}

} // namespace gt::game
