// Functions that share the helpers of this file.
#include "gt/globals/08D69.hpp"
#include "gt/globals/08D74.hpp"
#include "gt/types/shared.hpp"
#include "gt/functions/08A4.hpp"
#include "gt/functions/08B6.hpp"
#include "gt/functions/08B8.hpp"
#include "gt/game/typed.hpp"


namespace gt::game {

using namespace structured;

namespace {

// Appends one byte to the COW string in slot, growing it when capacity is short or the data is shared.
void append_byte(Game &game, u32 slot, u32 value) {
    const u32 data = word(game, slot);
    const u32 length = word(game, data - 0xCu);
    const u32 capacity = word(game, data - 0x8u);
    const u32 shared = word(game, data - 0x4u);
    const u32 want = length + 1u;
    if (capacity < want || static_cast<s32>(shared) > 0) reserve_byte_string_capacity(game, slot, want);
    const u32 current = word(game, slot);
    const u32 current_length = word(game, current - 0xCu);
    put8(game, current + current_length, value);
    put(game, current - 0x4u, 0u);
    put(game, current - 0xCu, want);
    put8(game, current + want, 0u);
}

// Releases the string held in slot unless it is the shared empty cell; destroys it when the last reference goes.
void release_string(Game &game, u32 slot) {
    const u32 data = word(game, slot);
    if (data - 0xCu == &g_empty_string_sentinel) return;
    const u32 references = exchange_and_add(game, data - 4u, 0xFFFFFFFFu);
    if (static_cast<s32>(references) > 0) return;
    String_free_block(game, data - 0xCu);
}

} // namespace

// Builds the destination string from the source string: when mode at 0x08D69524 is below 10 and its bit in 0x3D8 is
// set, copies the source through a COW string replacing '.' with ',' then rebuilds and assigns it; otherwise assigns the
// source directly. Finally constructs destination from the result and releases the temporary cell.
GT_FUNCTION(0x08A473D0u, copy_with_decimal_comma, Void, (Game &game, u32 destination, Ptr<u32> source)) {
    Frame frame(game, 0x50u);
    auto &[runtime, context] = game;
    SavedAndReloaded saved(runtime, context, frame,
                           {{16u, 0x20u}, {17u, 0x24u}, {18u, 0x28u}, {19u, 0x2Cu}, {20u, 0x30u},
                            {21u, 0x34u}, {22u, 0x38u}, {23u, 0x3Cu}, {31u, 0x40u}});
    const u32 empty_data = &g_empty_string_table;
    put(game, frame.at(0x0Cu), empty_data);  // the string handed to the final construction
    const u32 mode = g_language_setting->language_index;
    const bool replace_dots = mode < 10u && ((1u << mode) & 0x3D8u) != 0u;
    if (replace_dots) {
        put(game, frame.at(0x10u), empty_data);  // the accumulated copy
        const Ptr<Object_08A8220C> text = *source;
        if (word(game, text - 0xCu) != 0u) {
            for (u32 index = 0u; index < word(game, *source - 0xCu); ++index) {
                const s32 character = s8_at(game, *source + index);
                append_byte(game, frame.at(0x10u), character == 0x2E ? 0x2Cu : static_cast<u32>(character));
            }
        }
        String_from_text(game, frame.at(0x08u), word(game, frame.at(0x10u)), frame.at(0x03u));
        release_string(game, frame.at(0x10u));
        String_assign(game, frame.at(0x0Cu), frame.at(0x08u));
        release_string(game, frame.at(0x08u));
    } else {
        String_assign(game, frame.at(0x0Cu), source);
    }
    String_from_text(game, destination, word(game, frame.at(0x0Cu)), frame.at(0x04u));
    release_string(game, frame.at(0x0Cu));
}

} // namespace gt::game
