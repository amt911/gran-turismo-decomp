// Functions that share the helpers of this file.
#include "gt/globals/08C8B.hpp"
#include "gt/globals/08C8C.hpp"
#include "gt/globals/08CA2.hpp"
#include "gt/globals/08CA5.hpp"
#include "gt/globals/08D74.hpp"
#include "gt/types/shared.hpp"
#include "gt/functions/0897.hpp"
#include "gt/functions/0898.hpp"
#include "gt/functions/089B.hpp"
#include "gt/functions/08B3.hpp"
#include "gt/functions/08B6.hpp"
#include "gt/functions/08B7.hpp"
#include "gt/functions/08B8.hpp"
#include "gt/game/typed.hpp"

#include <algorithm>

namespace gt::game {

using namespace structured;

namespace {

// Releases a reference to a data block, destroying it when the count reaches zero.
void release_cell(Game &game, u32 data) {
    if (data - 0xCu == &g_empty_string_sentinel) return;
    const u32 references = exchange_and_add(game, data - 4u, 0xFFFFFFFFu);
    if (signed_of(references) <= 0) String_free_block(game, data - 0xCu);
}
// Parses a float list from a stream into self's array, comparing the stream's text with a literal.
void parse_floats(Game &game, u32 self, u32 stream, u32 count, u32 literal, u32 defaults) {
    Frame frame(game, count == 2u ? 0x50u : 0x60u);
    const u32 text = frame.at(8u);
    const u32 literal_text = frame.at(4u);
    const u32 cell = frame.at(0x14u);
    String_copy(game, text, self + 4u);
    String_from_text(game, literal_text, literal, frame.at(3u));
    const u32 text_data = word(game, text);
    const u32 literal_data = word(game, literal_text);
    const u32 text_length = word(game, text_data - 0xCu);
    const u32 literal_length = word(game, literal_data - 0xCu);
    put(game, frame.at(0xCu), text_length);
    put(game, frame.at(0x10u), literal_length);
    u32 difference = text_length - literal_length;
    const u32 answer = gt_libc_memcmp(game, text_data, literal_data, std::min(text_length, literal_length));
    if (answer != 0u) difference = answer;
    release_cell(game, literal_data);
    release_cell(game, word(game, text));
    if (difference != 0u) return;
    put(game, cell, &g_empty_string_table);
    read_and_store_token(game, stream, cell);
    for (u32 i = 0u; i != count; ++i) put(game, frame.at(0x18u + 4u * i), word(game, defaults + 4u * i));
    u32 cursor = frame.at(0x18u);
    const u32 end = frame.at(0x18u + 4u * count);
    for (;;) {
        const u32 item = read_and_store_token(game, stream, cell);
        if (item == 0xFFFFFFFFu) {
            skip_brace_block(game, stream, 1u);
            break;
        }
        if (item == 0x7Du) break;
        const u64 wide = func_08B77BF4(game, word(game, cell));
        const float value = double_to_float(game, static_cast<u32>(wide), static_cast<u32>(wide >> 32));
        put_float(game, cursor, value);
        cursor += 4u;
        if (cursor == end) {
            skip_brace_block(game, stream, 1u);
            break;
        }
    }
    for (u32 i = 0u; i != count; ++i) {
        put_float(game, word(game, self + 0xCu) + 4u * i, float_at(game, frame.at(0x18u + 4u * i)));
    }
    release_cell(game, word(game, cell));
}

} // namespace

// Parses two floats from the stream into self, using the given literal and defaults.
GT_FUNCTION(0x089765C0u, Class_08CCDA08_parse_two_floats, Void, (Game &game, Ptr<Object_089765C0> self, Ptr<Object_08970758_1> stream)) {
    parse_floats(game, self, stream, 2u, text_08CA2E50, data_08C8BD9C);
}

// Parses four floats from the stream into self, using the given literal and defaults.
GT_FUNCTION(0x089B2E94u, Class_08CCDA20_parse_four_floats, Void, (Game &game, Ptr<Object_089B2E94> self, Ptr<Object_08970758_1> stream)) {
    parse_floats(game, self, stream, 4u, text_08CA55C0, data_08C8C8E4);
}

// Parses four floats from the stream into self, using another literal and defaults.
GT_FUNCTION(0x089B31F0u, Class_08CCDA38_parse_four_float_values, Void, (Game &game, u32 self, Ptr<Object_08970758_1> stream)) {
    parse_floats(game, self, stream, 4u, text_08CA5618, data_08C8C8F8);
}

} // namespace gt::game
