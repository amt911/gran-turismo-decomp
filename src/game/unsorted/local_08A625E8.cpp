// Functions that share the helpers of this file.
#include "gt/globals/08D74.hpp"
#include "gt/types/08A6.hpp"
#include "gt/types/shared.hpp"
#include "gt/functions/08A5.hpp"
#include "gt/functions/08A6.hpp"
#include "gt/functions/08A7.hpp"
#include "gt/functions/08AA.hpp"
#include "gt/functions/08B6.hpp"
#include "gt/functions/08B8.hpp"
#include "gt/game/typed.hpp"


namespace gt::game {

using namespace structured;

namespace {

// Releases the text block whose data is at `data`, leaving the empty string in v0; a positive reference count
// keeps it, otherwise the block header is freed.
static void release_text(Game &game, u32 data) {
    constexpr u32 kEmptyString = &g_empty_string_sentinel;
    const u32 header = data - 0xCu;
    low_word_before(game, kEmptyString);
    if (header == kEmptyString) return;
    if (signed_of(exchange_and_add(game, data - 4u, 0xFFFFFFFFu)) <= 0) String_free_block(game, header);
}

} // namespace

// Reads `self` (and its member at +8) from the stream, then the text member at +0x14 and, when the stream version at
// stream+0x28 is 10 or more, the text member at +0x18.
GT_FUNCTION(0x08A625E8u, Class_08CD2A48_read_symbols_and_names, Void, (Game &game, Ptr<Object_08A625E8> self, Ptr<Object_08A616DC_1> stream)) {
    GT_FRAME(0x30u);
    Saved saved(game, frame, {{16u, 0x10u}, {17u, 0x14u}, {18u, 0x18u}, {19u, 0x1Cu}, {20u, 0x20u}, {21u, 0x24u}, {31u, 0x28u}});
    VisibleRegisters visible(game);
    GT_LOCAL(u32, text, 0xCu);
    visible.set(1u, self + 0x14u);
    visible.set(2u, stream);
    visible.set(3u, self + 0x18u);
    visible.set(4u, address_of(text));
    read_symbol_vector(game, address_of(self->symbols), stream);
    visible.set(5u, &g_empty_string_sentinel);
    text = &g_empty_string_table;
    GT_LOCAL(Object_08A69654, first, 8u);
    visible.set(0u, address_of(first));
    read_versioned_string(game, stream, &text);
    set_interned_name(game, &first, address_of(text));
    assign_reference_2(game, self + 0x14u, pointer_cast<Object_08A6A23C_1>(&first));
    Symbol_release(game, &first.name);
    GT_LOCAL(Object_08A69654, second, 4u);
    visible.set(0u, address_of(second));
    if (signed_of(stream->version) >= 10) {
        read_versioned_string(game, stream, &text);
        set_interned_name(game, &second, address_of(text));
        assign_reference_2(game, self + 0x18u, pointer_cast<Object_08A6A23C_1>(&second));
        Symbol_release(game, &second.name);
    }
    const u32 data = text;
    visible.set(0u, data - 0xCu);
    release_text(game, data);
}

// Reads a text from the source in *holder (virtual +0xC into a text slot) and, when it is non-empty, stores its first byte
// at offset `offset` of the text at self+0x14, making either text unique with 0x08B88FF8 first; releases the read text.
GT_FUNCTION(0x08A6FD00u, hString_set_element, Void, (Game &game, Ptr<hString> self, u32 offset, Ptr<Object_08A6FD00_2> holder)) {
    GT_FRAME(0x30u);
    Saved saved(game, frame, {{16u, 0x10u}, {17u, 0x14u}, {18u, 0x18u}, {19u, 0x1Cu}, {31u, 0x20u}});
    VisibleRegisters visible(game);
    GT_LOCAL(u32, text_slot, 4u);
    const u32 source = holder->f0;
    visible.set(0u, source);
    visible.set(1u, self);
    visible.set(2u, offset);
    if (source == 0u) gt_core_null_object_check(game);
    visible.set(3u, address_of(text_slot));
    call_virtual(game, source, 0xCu, {address_of(text_slot), source});
    Ptr<s8> text = text_slot;
    if (word(game, text - 0xCu) != 0u) {
        Ptr<Object_08838DA8_1> table = self->string_data;
        if (s32_at(game, table - 4u) >= 0) {
            String_leak_hard(game, address_of(self->string_data));
            table = self->string_data;
            text = text_slot;
        }
        const Ptr<u8> target = table + offset;
        visible.set(0u, target);
        if (s32_at(game, text - 4u) >= 0) {
            String_leak_hard(game, &text_slot);
            text = text_slot;
        }
        *target = static_cast<u32>(*text);
        text = text_slot;
    }
    visible.set(0u, text - 0xCu);
    release_text(game, text);
}

} // namespace gt::game
