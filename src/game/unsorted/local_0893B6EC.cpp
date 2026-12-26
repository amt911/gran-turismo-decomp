// Functions that share the helpers of this file.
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
GT_FUNCTION(0x0893B6ECu, func_0893B6EC, Void, (Game &game, u32 owner, u32 mode, u32 stored_byte, float input)) {
    Frame frame(game, 0x20u);
    const u32 state = word(game, owner + 8u);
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
        if (mode == 0u && func_0894D050(game, word(game, owner)) != 0u) level = psp_mul(level, 0.5f);
    }
    if (float_at(game, state + 0x740u) < level) {
        put8(game, state + 0x749u, stored_byte);
        put_float(game, state + 0x740u, level);
        put8(game, state + 0x748u, mode);
    }
}

// Unpacks the byte settings at 0x08CDE508 + 0x1C5..0x1D7 into the record at 0x08CF35A0: plain values as words,
// percentages as fractions of 1, and four bytes scaled by the float 0x3E8E38E4.
GT_FUNCTION(0x0895B454u, func_0895B454, Void, (Game &game)) {
    constexpr u32 source = 0x08CDE508u, target = 0x08CF35A0u;
    const auto byte = [&](u32 offset) { return u8_at(game, source + offset); };
    const auto percent = [&](u32 offset) { return static_cast<float>(byte(offset)) / 100.0f; };
    const float scale = float_of(0x3E8E38E4u);
    const auto scaled = [&](u32 offset) { return static_cast<float>(byte(offset)) * scale; };

    put(game, target, byte(0x1C5u));
    put_float(game, target + 0x34u, scaled(0x1D2u));
    put_float(game, target + 0x38u, scaled(0x1D3u));
    put(game, target + 4u, byte(0x1C6u));
    put_float(game, target + 8u, percent(0x1C7u));
    put_float(game, target + 0xCu, percent(0x1C8u));
    put_float(game, target + 0x10u, percent(0x1C9u));
    put(game, target + 0x14u, byte(0x1CAu));
    put_float(game, target + 0x18u, percent(0x1CBu));
    put_float(game, target + 0x1Cu, percent(0x1CCu));
    put_float(game, target + 0x20u, percent(0x1CDu));
    put(game, target + 0x24u, byte(0x1CEu));
    put(game, target + 0x28u, byte(0x1CFu));
    put(game, target + 0x2Cu, byte(0x1D0u));
    put(game, target + 0x30u, byte(0x1D1u));
    put(game, target + 0x3Cu, byte(0x1D4u));
    put(game, target + 0x40u, byte(0x1D5u));
    put_float(game, target + 0x48u, scaled(0x1D7u));
    put_float(game, target + 0x44u, scaled(0x1D6u));
}

// Builds a list from the text at 0x08CAE358 and the 12 name / integer entries at 0x08CDEF40, then hands it to the
// object held by `holder`. Returns what the last holder destroy leaves.
GT_FUNCTION(0x08A4646Cu, func_08A4646C, Word, (Game &game, u32 holder)) {
    Frame frame(game, 0x40u);
    func_08A69B3C(game, frame.at(0u), 0x08CAE358u);
    const u32 object = func_08A5BC20(game, 0x38u, 4u);
    func_08A7E914(game, object, frame.at(0u));
    put(game, frame.at(4u), object);
    func_08A76AB4(game, frame.at(0xCu), frame.at(4u));
    func_08A69D68(game, frame.at(0u));
    for (u32 entry = 0x08CDEF40u; entry != 0x08CDEFA0u; entry += 8u) {
        const u32 list = word(game, frame.at(0xCu));
        if (list == 0u) gt_core_null_object_check(game);
        const u32 name = word(game, entry);
        const u32 value = word(game, entry + 4u);
        adhoc_new_integer_object(game, frame.at(8u), value);
        func_08B86E98(game, list, name, frame.at(8u));
        gt_core_holder_destroy(game, frame.at(8u));
    }
    const u32 member = word(game, holder);
    if (member == 0u) gt_core_null_object_check(game);
    func_08A7CE50(game, member, frame.at(0xCu));
    return gt_core_holder_destroy(game, frame.at(0xCu));
}

} // namespace gt::game
