// Functions from 08C60000 on, in address order.
#include "gt/globals/08D77.hpp"
#include "gt/types/08B6.hpp"
#include "gt/types/08C5.hpp"
#include "gt/types/08C6.hpp"
#include "gt/types/shared.hpp"
#include "gt/functions/08B5.hpp"
#include "gt/functions/08C5.hpp"
#include "gt/functions/08C6.hpp"
#include "gt/functions/08C7.hpp"
#include "gt/game/typed.hpp"

namespace gt::game {

using namespace structured;

// Calls 08C5FBAC on copies of two stream positions (stream, character; `left` and `right`) and returns the pair it gives.
// Sets bit 1 of *status when both or neither of that result and `right` are at the end (character -1).
GT_FUNCTION(0x08C60DE8u, TimeGet_do_get_date, DoubleWord, (Game &game, u32 self, Ptr<Object_08C60DE8_1> left, Ptr<Object_08C60DE8_2> right, Ptr<Object_08C5FBAC_3> context, u32 status, u32 extra_argument)) {
    GT_FRAME(0x70u);
    GT_LOCAL(Object_08C5FBAC_2, local_8, 8u);
    put(game, frame.at(0x30u), status);
    const u32 left_stream = left->f0;
    const u32 left_character = left->character;
    const Ptr<Object_08C60DE8_right_stream> right_stream = right->f0;
    const u32 right_character = right->character;
    const u32 index = LocaleId_index_of(game, &g_time_format_facet);
    const Ptr<Object_08C5FBAC_locale> table = pointer_cast<Object_08C5FBAC_locale>(context->locale.descriptor);
    Ptr<Object_08C60DE8_entry> entry = 0u;
    if (index < table->count) entry = table->entries[index];
    if (entry == 0u) {
        // 08B5A9FC is not meant to return (no facet). If it does, the code falls into the read of `right`, with the high word
        // of its result as the read position, and gives back `context` and `self`.
        const Ptr<u8> position = static_cast<u32>(func_08B5A9FC(game) >> 32);
        u32 last = 0u;
        if (position < right_stream->end) {
            last = *position;
        } else {
            last = call_virtual(game, right_stream, 0x24u, {right_stream}).v0;
        }
        if ((extra_argument == 0xFFFFFFFFu) == (last == 0xFFFFFFFFu)) {
            put(game, word(game, frame.at(0x30u)), word(game, word(game, frame.at(0x30u))) | 2u);
        }
        return pair(context, self);
    }
    const u32 facet = entry->f8->f8;
    put(game, frame.at(0x14u), left_character);
    put(game, frame.at(0x10u), left_stream);
    local_8.last_cached = right_character;
    local_8.last_buffer = right_stream;
    const u64 result = parse_time_by_format(game, self, frame.at(0x10u), &local_8, context, word(game, frame.at(0x30u)), extra_argument, facet);
    const u32 result_low = static_cast<u32>(result);
    const u32 result_high = static_cast<u32>(result >> 32);
    u32 stream = result_low;
    u32 character = result_high;
    put(game, frame.at(0x20u), result_low);
    put(game, frame.at(0x24u), result_high);
    put(game, frame.at(0x10u), result_low);
    put(game, frame.at(0x14u), result_high);
    const auto peek = [&](Ptr<Object_08C60DE8_state_peek> state) -> u32 {
        if (state->f8 < state->fC) return *state->f8;
        return call_virtual(game, state, 0x24u, {state}).v0;
    };
    u32 result_character = 0xFFFFFFFFu;
    if (result_low != 0u) {
        result_character = result_high;
        if (result_high == 0xFFFFFFFFu) {
            result_character = peek(result_low);
            character = result_character;
            if (result_character == 0xFFFFFFFFu) {
                stream = 0u;
                character = 0xFFFFFFFFu;
            }
        }
    }
    u32 other_character = right_character;
    if (right_stream == 0u) {
        other_character = 0xFFFFFFFFu;
    } else if (other_character == 0xFFFFFFFFu) {
        other_character = peek(pointer_cast<Object_08C60DE8_state_peek>(right_stream));
    }
    const bool other_at_end = other_character == 0xFFFFFFFFu;
    const bool result_at_end = result_character == 0xFFFFFFFFu;
    if (result_at_end == other_at_end) put(game, word(game, frame.at(0x30u)), word(game, word(game, frame.at(0x30u))) | 2u);
    return pair(stream, character);
}

// Batch 155 rows (tools.family_rows).
GT_FUNCTION(0x08C61238u, Moneypunct_do_grouping, Word, (Game &game, Ptr<u32> self, Ptr<Object_08C61238_1> object)) {
    GT_FRAME(0x20u);
    const Ptr<Object_08C61238_answer> answer = object->f8;
    construct_string_from_c_string_2(game, self, answer->grouping_string, frame.at(0u));
    return self;
}

GT_FUNCTION(0x08C61274u, Moneypunct_do_curr_symbol, Word, (Game &game, Ptr<u32> self, Ptr<Object_08C61274_1> object)) {
    GT_FRAME(0x20u);
    const Ptr<Object_08C61274_answer> answer = object->answer;
    construct_string_from_c_string_2(game, self, answer->currency_symbol_string, frame.at(0u));
    return self;
}

GT_FUNCTION(0x08C612B0u, Moneypunct_do_positive_sign, Word, (Game &game, Ptr<u32> self, Ptr<Object_08C612B0_1> object)) {
    GT_FRAME(0x20u);
    const Ptr<Object_08C612B0_answer> answer = object->answer;
    construct_string_from_c_string_2(game, self, answer->positive_sign_string, frame.at(0u));
    return self;
}

GT_FUNCTION(0x08C612ECu, Moneypunct_do_negative_sign, Word, (Game &game, Ptr<u32> self, Ptr<Object_08C612EC_1> object)) {
    GT_FRAME(0x20u);
    const Ptr<Object_08C612EC_answer> answer = object->answer;
    construct_string_from_c_string_2(game, self, answer->f24, frame.at(0u));
    return self;
}

GT_FUNCTION(0x08C61328u, MoneypunctInternational_do_grouping, Word, (Game &game, Ptr<u32> self, Ptr<Object_08C61328_1> object)) {
    GT_FRAME(0x20u);
    const Ptr<Object_08C61328_answer> answer = object->answer;
    construct_string_from_c_string_2(game, self, answer->grouping_string, frame.at(0u));
    return self;
}

GT_FUNCTION(0x08C61364u, MoneypunctInternational_do_curr_symbol, Word, (Game &game, Ptr<u32> self, Ptr<Object_08C61364_1> object)) {
    GT_FRAME(0x20u);
    const Ptr<Object_08C61364_answer> answer = object->answer;
    construct_string_from_c_string_2(game, self, answer->currency_symbol_string, frame.at(0u));
    return self;
}

GT_FUNCTION(0x08C613A0u, MoneypunctInternational_do_positive_sign, Word, (Game &game, Ptr<u32> self, Ptr<Object_08C613A0_1> object)) {
    GT_FRAME(0x20u);
    const Ptr<Object_08C613A0_answer> answer = object->answer;
    construct_string_from_c_string_2(game, self, answer->positive_sign_string, frame.at(0u));
    return self;
}

GT_FUNCTION(0x08C613DCu, MoneypunctInternational_do_negative_sign, Word, (Game &game, Ptr<u32> self, Ptr<Object_08C613DC_1> object)) {
    GT_FRAME(0x20u);
    const Ptr<Object_08C613DC_answer> answer = object->answer;
    construct_string_from_c_string_2(game, self, answer->f24, frame.at(0u));
    return self;
}

GT_FUNCTION(0x08C61418u, Numpunct_do_grouping, Word, (Game &game, Ptr<u32> self, Ptr<Object_08C61418_1> object)) {
    GT_FRAME(0x20u);
    const Ptr<Object_08C61418_answer> answer = object->answer;
    construct_string_from_c_string_2(game, self, answer->grouping_string, frame.at(0u));
    return self;
}

GT_FUNCTION(0x08C61454u, Numpunct_do_truename, Word, (Game &game, Ptr<u32> self, Ptr<Object_08C61454_1> object)) {
    GT_FRAME(0x20u);
    const Ptr<Object_08C61454_answer> answer = object->answer;
    construct_string_from_c_string_2(game, self, answer->true_name_string, frame.at(0u));
    return self;
}

GT_FUNCTION(0x08C61490u, Numpunct_do_falsename, Word, (Game &game, Ptr<u32> self, Ptr<Object_08C61490_1> object)) {
    GT_FRAME(0x20u);
    const Ptr<Object_08C61490_answer> answer = object->answer;
    construct_string_from_c_string_2(game, self, answer->false_name_string, frame.at(0u));
    return self;
}

// Sets the vtable at +0 to 0x08D77498 + 0xC; returns a0.
GT_FUNCTION(0x08C614CCu, func_08C614CC, Word, (Game &game, Ptr<u32> self)) {
    *self = table_shared_empty_string;
    return self;
}

} // namespace gt::game
