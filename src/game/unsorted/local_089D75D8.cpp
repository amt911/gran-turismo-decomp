// Functions that share the helpers of this file.
#include "gt/functions/089D.hpp"
#include "gt/functions/08A8.hpp"
#include "gt/functions/08B2.hpp"
#include "gt/functions/08B7.hpp"
#include "gt/functions/08B8.hpp"
#include "gt/functions/08C1.hpp"
#include "gt/game/typed.hpp"


namespace gt::game {

using namespace structured;

namespace {

// Calls slot `slot` of the table of the object held by `holder` (the call goes through a1, the table stays in v0) and stores
// the two result words at self+0x18 / +0x1C. `message` is what the null check finds in a0.
u32 store_pair_from_virtual(Game &game, u32 self, u32 holder, u32 message, u32 slot) {
    Frame frame(game, 0x10u);
    const u32 object = word(game, holder);
    if (object == 0u) call_address(game, 0x08A5BB7Cu, {message});
    const u32 table = word(game, object);
    const u32 target = word(game, table + slot);
    low_word_before(game, table);
    const GuestResult result = call_address(game, target, {object, target});
    put(game, self + 0x18u, result.v0);
    put(game, self + 0x1Cu, result.v1);
    return result.v0;
}

// Builds a temporary from the table at `table`, looks up the word at source+offset in it and builds `self` from the answer.
u32 build_and_bind(Game &game, u32 self, u32 source, u32 table, u32 offset) {
    Frame frame(game, 0x20u);
    const u32 temporary = frame.at(4u);
    func_08B20920(game, temporary, table);
    const u32 found = func_08B20968(game, temporary, word(game, source + offset));
    func_08B85EB8(game, self, found, frame.at(0u));
    return self;
}

} // namespace

// Builds `self` from the entry that the table at 0x08C8CFD8 has for the word at source+8.
GT_FUNCTION(0x089D75D8u, func_089D75D8, Void, (Game &game, u32 self, u32 source)) {
    build_and_bind(game, self, source, 0x08C8CFD8u, 0x8u);
}

// Builds `self` from the entry that the table at 0x08C8CFE8 has for the word at source+4.
GT_FUNCTION(0x089D7640u, func_089D7640, Void, (Game &game, u32 self, u32 source)) {
    build_and_bind(game, self, source, 0x08C8CFE8u, 0x4u);
}

// Builds `self` from the entry that the table at 0x08C8D174 has for the word at source+0x7C, and returns `self`.
GT_FUNCTION(0x089D8BB8u, func_089D8BB8, Word, (Game &game, u32 self, u32 source)) {
    return build_and_bind(game, self, source, 0x08C8D174u, 0x7Cu);
}

// Stores at self+0x18 / +0x1C the two words that virtual slot 0x58 of the object held by `holder` gives.
GT_FUNCTION(0x08A8AD68u, func_08A8AD68, Word, (Game &game, u32 self, u32 holder)) {
    return store_pair_from_virtual(game, self, holder, 0x08CB1BE8u, 0x58u);
}

// Compares two records (kind at +0) and returns -1, 0 or 1; a kind below 2 gives 1, and two records of kind 4 give the
// difference of their words +4. Otherwise words +4, then signed +8, unsigned +0x14 and +0x10 decide.
GT_FUNCTION(0x08B72440u, func_08B72440, Word, (Game &game, u32 first, u32 second)) {
    const u32 one = 1u;
    const u32 minus_one = 0xFFFFFFFFu;

    const u32 first_kind = word(game, first);
    if (first_kind < 2u) return one;
    const u32 second_kind = word(game, second);
    if (second_kind < 2u) return one;
    if (first_kind == 4u) {
        if (second_kind == 4u) {
            const u32 second_value = word(game, second + 0x4u);
            return second_value - word(game, first + 0x4u);
        }
        return word(game, first + 0x4u) == 0u ? one : minus_one;
    }
    if (first_kind == 2u) {
        if (second_kind == 2u) return 0u;
        return word(game, second + 0x4u) == 0u ? minus_one : one;
    }
    if (second_kind == 4u) return word(game, second + 0x4u) == 0u ? minus_one : one;
    if (second_kind == 2u) return word(game, first + 0x4u) == 0u ? one : minus_one;

    const u32 flag = word(game, first + 0x4u);
    if (flag != word(game, second + 0x4u)) return flag == 0u ? one : minus_one;
    const u32 when_first_greater = flag != 0u ? minus_one : one;
    const u32 when_first_less = flag == 0u ? minus_one : one;
    const s32 first_major = s32_at(game, first + 0x8u);
    const s32 second_major = s32_at(game, second + 0x8u);
    if (second_major < first_major) return when_first_greater;
    if (first_major < second_major) return when_first_less;
    const u32 first_high = word(game, first + 0x14u);
    const u32 second_high = word(game, second + 0x14u);
    if (second_high < first_high) return when_first_greater;
    if (second_high != first_high) return when_first_less;
    const u32 first_low = word(game, first + 0x10u);
    const u32 second_low = word(game, second + 0x10u);
    if (second_low < first_low) return when_first_greater;
    if (first_low < second_low) return when_first_less;
    return 0u;
}

// Stores at self+0x18 / +0x1C the two words that virtual slot 0x58 of the object held by `holder` gives.
GT_FUNCTION(0x08C1FF18u, func_08C1FF18, Word, (Game &game, u32 self, u32 holder)) {
    return store_pair_from_virtual(game, self, holder, 0x08CB0284u, 0x58u);
}

} // namespace gt::game
