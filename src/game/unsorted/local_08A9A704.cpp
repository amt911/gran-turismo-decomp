// Functions that share the helpers of this file.
#include "gt/globals/08CB2.hpp"
#include "gt/globals/08D74.hpp"
#include "gt/types/08A9.hpp"
#include "gt/functions/08A7.hpp"
#include "gt/functions/08A9.hpp"
#include "gt/functions/08AA.hpp"
#include "gt/functions/08B6.hpp"
#include "gt/functions/08B8.hpp"
#include "gt/game/typed.hpp"

namespace gt::game {

using namespace structured;

namespace {

void release(Game &game, u32 string, u32 scratch) {
    constexpr u32 kEmptyRep = &g_empty_string_sentinel;
    const u32 data = word(game, string);
    const u32 rep = data - 0xCu;
    if (rep == kEmptyRep) return;
    if (static_cast<s32>(exchange_and_add(game, data - 4u, 0xFFFFFFFFu)) > 0) return;
    String_free_block(game, rep);
}

} // namespace

GT_FUNCTION(0x08A9A704u, hArray_to_string, Word, (Game &game, Ptr<hArray> output, Ptr<Object_08A9A704_1> list)) {
    constexpr u32 kLiteralHead = table_array_literal_head;
    constexpr u32 kLiteralCount = text_08CB23D8;
    constexpr u32 kLiteralOpen = table_array_literal_open;
    constexpr u32 kLiteralSeparator = table_array_literal_separator;
    constexpr u32 kLiteralNull = text_08CB23E4;
    constexpr u32 kLiteralLong = text_08CB23E8;
    constexpr u32 kLiteralClose = table_array_literal_close;
    constexpr u32 kLiteralEnd = table_array_literal_end;
    GT_FRAME(0x30u);
    GT_LOCAL(u32, text, 8u);
    const u32 temporary = frame.at(4u);
    const u32 scratch = frame.at(0u);

    func_08AAB5DC(game, &text);
    const u32 first = append_c_string_3(game, address_of(text), kLiteralHead);
    const u32 target = list->method_table->f24;
    const u32 named = call_pointer(game, target, {list}).v0;
    const u32 name = func_08A7BDB0(game, named);
    append_c_string_3(game, first, name);
    const u32 stream = append_c_string_3(game, address_of(text), kLiteralHead);
    const Ptr<u32> begin = list->begin;
    const u32 end = list->end;
    const u32 counted = append_unsigned_int(game, stream, static_cast<u32>(static_cast<s32>(end - begin) >> 2));
    append_c_string_3(game, counted, kLiteralCount);
    append_c_string_3(game, address_of(text), kLiteralOpen);

    Ptr<u32> cursor = list->begin;
    if (cursor != list->end) {
        for (;;) {
            if (list->begin != cursor) append_c_string_3(game, address_of(text), kLiteralSeparator);
            const Ptr<Object_08A9A704_element> element = *cursor;
            if (element == 0u) {
                append_c_string_3(game, address_of(text), kLiteralNull);
            } else {
                call_pointer(game, element->method_table->fC, {temporary, element});
                append_text_3(game, address_of(text), temporary);
                release(game, temporary, frame.at(1u));
            }
            const Ptr<u32> so_far = func_08AAB540(game, &text);
            const u32 length = word(game, *so_far - 0xCu);
            if (length >= 0x81u) {
                append_c_string_3(game, address_of(text), kLiteralLong);
                break;
            }
            ++cursor;
            if (cursor == list->end) break;
        }
    }
    append_c_string_3(game, address_of(text), kLiteralClose);
    append_c_string_3(game, address_of(text), kLiteralEnd);
    const Ptr<u32> whole = func_08AAB540(game, &text);
    String_copy(game, pointer_cast<Object_08B88F44>(output), whole);
    release(game, address_of(text), scratch);
    return output;
}

} // namespace gt::game
