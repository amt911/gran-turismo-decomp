// Functions that share the helpers of this file.
#include "gt/globals/08CB4.hpp"
#include "gt/types/08AC.hpp"
#include "gt/functions/08AC.hpp"
#include "gt/functions/08B0.hpp"
#include "gt/functions/08B2.hpp"
#include "gt/functions/08B3.hpp"
#include "gt/functions/08B7.hpp"
#include "gt/game/typed.hpp"

namespace gt::game {

using namespace structured;

namespace {

void copy_words(Game &game, u32 destination, u32 source, u32 bytes) {
    for (u32 offset = 0; offset < bytes; offset += 4u) put(game, destination + offset, word(game, source + offset));
}

} // namespace

// 0x08AC3DDC (a0 = self, a1 = a name): takes the lock at self + 0x18C (0x08B344E0), copies the name into
// self + 0x1B6 and self + 0x236 (0x80 bytes each, the byte at +0x235 cleared), marks self + 0x1B5, and when the name's
// length is 1..0x7E and the character at self + 0x236 + length - 1 is not '/' runs 0x08B7B9AC(self + 0x236,
// "off"). Then 0x08B2DE00 picks the 0x3C-byte block: zero, 0x08B0EC60(sp + 0xC0, self + 0x1B6) fills it, otherwise
// 0x08B0CE58(sp + 0x80) with word 5 at its head. The block moves to sp + 0x40; self + 0x1B4 becomes 1 when its first
// word is zero and its second is 3, else 0. The byte at +0x2B5 is cleared and v0 = self[0x1B4] after the lock's
// release (0x08B3457C).
GT_FUNCTION(0x08AC3DDCu, set_path_and_check_directory, Word, (Game &game, Ptr<Object_08AC3DDC> self, Ptr<u8> name)) {
    GT_FRAME(0x120u);
    const Ptr<u8> string = address_of(self->string_buffer);
    gt_libc_page_heap_heap_lock(game, self + 0x18Cu);
    libc_strncpy(game, string, name, 0x80u);
    self->f235 = 0u;
    libc_strncpy(game, address_of(self->f236[0u]), name, 0x80u);
    const u32 length = gt_libc_strlen(game, name) - 1u;
    if (length < 0x7Eu) {
        if (static_cast<s8>(self->f236[length]) != 0x2F) {
            append_c_string_at_end(game, address_of(self->f236[0u]), data_path_suffix);
        }
    }
    self->f1B5 = 1u;
    self->f2B5 = 0u;
    const u32 opened = func_08B2DE00(game);
    const u32 scratch = frame.at(0u);
    const u32 block_bytes = 0xF0u - 0xC0u;
    u32 block_source;
    if (opened == 0u) {
        get_file_status(game, frame.at(0xC0u), string);
        block_source = frame.at(0xC0u);
    } else {
        reset_fields_and_records(game, frame.at(0x80u));
        put(game, frame.at(0x80u), 5u);
        block_source = frame.at(0x80u);
    }
    copy_words(game, scratch, block_source, block_bytes);
    copy_words(game, scratch + block_bytes, block_source + block_bytes, 0x0Cu);
    copy_words(game, frame.at(0x40u), scratch, 0x30u);
    copy_words(game, frame.at(0x40u) + 0x30u, scratch + 0x30u, 0x0Cu);
    const bool first_empty = word(game, frame.at(0x40u)) == 0u;
    const bool second_three = word(game, frame.at(0x44u)) == 3u;
    self->f1B4 = first_empty && second_three ? 1u : 0u;
    const u32 answer = self->f1B4;
    gt_libc_page_heap_heap_unlock(game, self + 0x18Cu);
    return answer;
}

} // namespace gt::game
