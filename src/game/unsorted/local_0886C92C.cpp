// Functions that share the helpers of this file.
#include "gt/globals/08C9F.hpp"
#include "gt/globals/08CB6.hpp"
#include "gt/globals/08D75.hpp"
#include "gt/types/08B9.hpp"
#include "gt/types/shared.hpp"
#include "gt/functions/0886.hpp"
#include "gt/functions/08B5.hpp"
#include "gt/functions/08B6.hpp"
#include "gt/functions/08B7.hpp"
#include "gt/functions/08B9.hpp"
#include "gt/game/typed.hpp"

namespace gt::game {

using namespace structured;

namespace {

void release_rep(Game &game, u32 data, u32 empty_rep, u32 allocator) {
    const u32 rep = data - 0xCu;
    if (rep == empty_rep) return;
    if (static_cast<s32>(exchange_and_add(game, data - 4u, 0xFFFFFFFFu)) <= 0) free_memory_3(game, rep);
}

} // namespace

GT_FUNCTION(0x0886C92Cu, parse_comma_separated_floats, Void, (Game &game, Ptr<float> destination, Ptr<s8> text)) {
    GT_FRAME(0x40u);
    *destination = 0.0f;
    destination[1u] = 0.0f;
    destination[2u] = 0.0f;
    destination[3u] = 0.0f;
    if (text == 0u || *text == 0) {
        return;
    }
    GT_LOCAL(Object_08B93BCC, whole, 4u);
    GT_LOCAL(Object_08B93BCC, field, 8u);
    String_construct_characters(game, pointer_cast<Object_08B93CD8>(&whole), pointer_cast<u8>(text), frame.at(2));
    u32 start = 0u;
    u32 fields = 0u;
    Ptr<float> out = destination;
    u32 empty_rep;
    for (;;) {
        const u32 comma = find_byte_in_string(game, &whole, 0x2Cu, start);
        const u32 span = comma - start;
        const u32 count = comma != 0xFFFFFFFFu ? span : 0xFFFFFFFFu;  // movn a3, a1, ~s3
        // a1 = comma - start, a2 = start and a3 = count are still set from the lines above (the asm passes them on).
        if (word(game, whole.string_data - 0xCu) < start) func_08B5AEDC(game, text_08C9F728);
        copy_source_substring_range(game, address_of(field), address_of(whole), start, count);
        start = 0xFFFFFFFFu;
        u32 space;
        while ((space = find_byte_in_string(game, &field, 0x20u, 0u)) != start) {
            const u32 length = word(game, field.string_data - 0xCu);
            u32 rest = length - space;
            if (length < space) rest = static_cast<u32>(func_08B5AEDC(game, text_08C9F740));
            resize_string_gap(game, pointer_cast<Object_08B943A0>(&field), space, rest < 2u ? rest : 1u, 0u);
        }
        const u64 number = func_08B77BF4(game, field.string_data);
        const float single = double_to_float(game, static_cast<u32>(number), static_cast<u32>(number >> 32));
        *out = single;
        if (comma == space) {
            empty_rep = data_shared_empty_cell;
            release_rep(game, field.string_data, empty_rep, frame.at(1));
            break;
        }
        empty_rep = g_empty_float_representation;
        start = comma + 1u;
        release_rep(game, field.string_data, empty_rep, frame.at(1));
        ++fields;
        ++out;
        if (fields == 4u) break;
    }
    release_rep(game, whole.string_data, empty_rep, frame.at(0));
}

} // namespace gt::game
