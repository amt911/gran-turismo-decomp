// Functions that share the helpers of this file.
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
    constexpr u32 kEmptyString = 0x08D74FD0u;
    const u32 header = data - 0xCu;
    low_word_before(game, kEmptyString);
    if (header == kEmptyString) return;
    if (signed_of(func_08B60804(game, data - 4u, 0xFFFFFFFFu)) <= 0) func_08B8542C(game, header);
}

} // namespace

// Reads `self` (and its member at +8) from the stream, then the text member at +0x14 and, when the stream version at
// stream+0x28 is 10 or more, the text member at +0x18.
GT_FUNCTION(0x08A625E8u, func_08A625E8, Void, (Game &game, Ptr<Object_08A625E8> self, Ptr<Object_08A616DC_1> stream)) {
    Frame frame(game, 0x30u);
    Saved saved(game, frame, {{16u, 0x10u}, {17u, 0x14u}, {18u, 0x18u}, {19u, 0x1Cu}, {20u, 0x20u}, {21u, 0x24u}, {31u, 0x28u}});
    VisibleRegisters visible(game);
    const u32 text = frame.at(0xCu);
    visible.set(1u, self + 0x14u);
    visible.set(2u, stream);
    visible.set(3u, self + 0x18u);
    visible.set(4u, text);
    func_08A75F54(game, address_of(self->f8), stream);
    visible.set(5u, 0x08D74FD0u);
    put(game, text, 0x08D74FD0u + 0xCu);
    const u32 first = frame.at(8u);
    visible.set(0u, first);
    func_08AA69A0(game, stream, text);
    func_08A69654(game, first, text);
    func_08A6A23C(game, self + 0x14u, first);
    func_08A69D68(game, first);
    const u32 second = frame.at(4u);
    visible.set(0u, second);
    if (signed_of(stream->f28) >= 10) {
        func_08AA69A0(game, stream, text);
        func_08A69654(game, second, text);
        func_08A6A23C(game, self + 0x18u, second);
        func_08A69D68(game, second);
    }
    const u32 data = word(game, text);
    visible.set(0u, data - 0xCu);
    release_text(game, data);
}

// Reads a text from the source in *holder (virtual +0xC into a text slot) and, when it is non-empty, stores its first byte
// at offset `offset` of the text at self+0x14, making either text unique with 0x08B88FF8 first; releases the read text.
GT_FUNCTION(0x08A6FD00u, func_08A6FD00, Void, (Game &game, Ptr<Object_08A6BF88> self, u32 offset, Ptr<Object_08A6FD00_2> holder)) {
    Frame frame(game, 0x30u);
    Saved saved(game, frame, {{16u, 0x10u}, {17u, 0x14u}, {18u, 0x18u}, {19u, 0x1Cu}, {31u, 0x20u}});
    VisibleRegisters visible(game);
    const u32 text_slot = frame.at(4u);
    const u32 source = holder->f0;
    visible.set(0u, source);
    visible.set(1u, self);
    visible.set(2u, offset);
    if (source == 0u) gt_core_null_object_check(game);
    visible.set(3u, text_slot);
    call_virtual(game, source, 0xCu, {text_slot, source});
    Ptr<s8> text = word(game, text_slot);
    if (word(game, text - 0xCu) != 0u) {
        Ptr<Object_08838DA8_1> table = self->f14.f0[0u];
        if (s32_at(game, table - 4u) >= 0) {
            func_08B88FF8(game, address_of(self->f14));
            table = self->f14.f0[0u];
            text = word(game, text_slot);
        }
        const Ptr<u8> target = table + offset;
        visible.set(0u, target);
        if (s32_at(game, text - 4u) >= 0) {
            func_08B88FF8(game, text_slot);
            text = word(game, text_slot);
        }
        *target = static_cast<u32>(*text);
        text = word(game, text_slot);
    }
    visible.set(0u, text - 0xCu);
    release_text(game, text);
}

} // namespace gt::game
