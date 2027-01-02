// Functions that share the helpers of this file.
#include "gt/globals/08CA2.hpp"
#include "gt/types/shared.hpp"
#include "gt/functions/0893.hpp"
#include "gt/functions/08B0.hpp"
#include "gt/functions/08B7.hpp"
#include "gt/game/typed.hpp"

namespace gt::game {

using namespace structured;

namespace {

void copy_words(Game &game, u32 destination, u32 source, u32 words) {
    for (u32 index = 0u; index < words; ++index) put(game, destination + index * 4u, word(game, source + index * 4u));
}

// The text at a0 + 0xC with 0x08CA21EC (or 0x08CA21FC) is handed to 0x08939D50(a0 + 0x1F4 / a0 + 0x2D0), then
// 0x08B0CE58(sp + 0x40) and 0x08B0EC60(sp + 0x180, sp + 0x80) fill a 60-byte record that is copied down to sp and again
// to sp + 0x40; v0 = word(sp + 0x50).
u32 copy_built_text(Game &game, u32 self, u32 field, u32 suffix) {
    GT_FRAME(0x1D0u);
    GT_LOCAL(u8, local_80, 0x80u);
    libc_strcpy(game, address_of(local_80), self + 0xCu);
    append_c_string_at_end(game, &local_80, suffix);
    load_gtst_if_empty(game, self + field, address_of(local_80));
    reset_fields_and_records(game, frame.at(0x40u));
    get_file_status(game, frame.at(0x180u), address_of(local_80));
    copy_words(game, frame.at(0u), frame.at(0x180u), 15u);  // 60 bytes: three 4-word rounds and three words
    copy_words(game, frame.at(0x40u), frame.at(0u), 15u);
    return word(game, frame.at(0x50u));
}

} // namespace

GT_FUNCTION(0x089371B0u, copy_second_built_text, Word, (Game &game, Ptr<Object_089364AC> self)) {
    return copy_built_text(game, self, 0x2D0u, text_08CA21FC);
}

} // namespace gt::game
