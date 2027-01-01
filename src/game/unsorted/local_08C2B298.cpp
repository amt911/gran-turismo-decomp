// Functions that share the helpers of this file.
#include "gt/globals/08CB1.hpp"
#include "gt/globals/08CB3.hpp"
#include "gt/types/shared.hpp"
#include "gt/functions/08A5.hpp"
#include "gt/functions/08B5.hpp"
#include "gt/functions/08C2.hpp"
#include "gt/functions/08C3.hpp"
#include "gt/functions/08C5.hpp"
#include "gt/functions/08C7.hpp"
#include "gt/game/typed.hpp"

namespace gt::game {

using namespace structured;

namespace {

// partition_entries(base = a0, left = a1, reference = a2, key = a3): the partition step of a quick sort over 0x2C-byte records:
// compare_entries_by_mode(reference, left, key) advances `left` while it answers nonzero; `right` - 0x2C is walked down the same way
// with compare_entries_by_mode(reference, key, right); while left < right the two records are swapped (words +0/+4, floats +8/+0xC/
// +0x10/+0x14 and +0x18/+0x1C/+0x20/+0x24, word +0x28, through the frame at sp+8..sp+0x28) and left advances once more.
// The original's pointer-equality guards around the float blocks cannot fire for two distinct records. v0 = left.
// --- the insert-one-element shape of 0x08C2B298 and 0x08C3548C ---------------------------------------------------------
// (a0 = a vector {begin, finish, end} of 4-byte slots, a1 = the position, a2 = the source object): with room at the end
// (finish != end) the slot after finish is move-constructed from finish - 4 so finish can advance, the new element is
// move-constructed from the source into a frame slot, the slots from the position up are shifted by one (assign at
// destination/source pairs four bytes apart) and the frame slot is
// assigned to the position and destroyed. Without room the vector is doubled (4 bytes when empty, 0xFFFFFFFC on overflow),
// allocated with allocate_memory, the head copied into it, the element move-constructed, the tail copied after it, the old
// range destroyed (destroy_range on it) and its block freed (free_memory); begin/finish/end are updated.
void insert_one_element(Game &game, u32 self, u32 position, u32 source, u32 move_element, u32 copy_range, u32 destroy_range, u32 message) {
    GT_FRAME(0x30u);
    GT_LOCAL(u32, local_4, 4u);
    const u32 finish = word(game, self + 4u);
    if (finish == word(game, self + 8u)) {
        const u32 begin = word(game, self);
        const u32 size = static_cast<u32>(signed_of(finish - begin) >> 2);
        if (size == 0x3FFFFFFFu) throw_length_error(game, message);
        u32 bytes;
        if (size == 0u) {
            bytes = 4u;
        } else {
            const u32 doubled = size << 1;
            bytes = doubled < size ? 0xFFFFFFFCu : doubled << 2;
        }
        const u32 buffer = allocate_memory(game, bytes, 4u);
        const u32 head = call_address(game, copy_range, {word(game, self), position, buffer, frame.at(2u)}).v0;
        if (head != 0u) call_address(game, move_element, {head, source});
        const u32 tail = call_address(game, copy_range, {position, word(game, self + 4u), head + 4u, frame.at(1u)}).v0;
        call_address(game, destroy_range, {word(game, self), word(game, self + 4u), frame.at(0u)});
        const u32 old_begin = word(game, self);
        if (old_begin != 0u) free_memory(game, old_begin);
        put(game, self + 8u, buffer + bytes);
        low_word_before(game, buffer + bytes);   // v0 on exit
        put(game, self + 4u, tail);
        put(game, self, buffer);
        return;
    }
    if (finish != 0u) call_address(game, move_element, {finish, finish - 4u});
    const u32 grown = word(game, self + 4u);
    put(game, self + 4u, grown + 4u);
    call_address(game, move_element, {address_of(local_4), source});
    const u32 new_finish = word(game, self + 4u);
    u32 destination = new_finish - 8u;
    u32 from = new_finish - 0xCu;
    const s32 count = signed_of((new_finish - 8u) - position) >> 2;
    for (s32 i = 0; i < count; ++i) {  // shift [position, finish - 2) up by one, back to front
        gt_core_holder_reset(game, destination, word(game, from));
        destination -= 4u;
        from -= 4u;
    }
    if (position != address_of(local_4)) gt_core_holder_reset(game, position, local_4);
    gt_core_holder_destroy(game, &local_4);
}

// The locale-step pair 0x08C55DF0 / 0x08C55FDC (identical code): (out = a0, text = a1, flag = flag_word): byte out cleared, the
// record at text + *(text - 0xC); when its word +0x14 is zero the object at +0x70 (when set) is asked through
// flush_stream, and with `flag` set and the record's word +0xC holding 0x1000 the digit run is walked: the first character
// at the record's +0x78 object (its byte cursor +8 while below +0xC, else its virtual slot 0x24), then the table at the
// record's +0x7C (word +0x18's bytes, sign-extended) tests bit 8 of that character and of each following one (each cursor
// read, an exhausted cursor asking the slot, -1 ending the run): the loop consumes characters while their bit 8 stays set,
// and 0x08C55F84's exit (a 0xFF character) keeps two flag bits. The record's word +0x14 goes into the flags (4 when it is
// set or the flags are not zero) and Ios_clear(record, flags | word +0x14) ends the function; otherwise byte out
// becomes 1 and the function returns v0 = 1. throw_bad_cast reports a missing table.
u32 locale_digit_step(Game &game, u32 out, u32 text, u32 flag_word) {
    const u32 flag = flag_word & 0xFFu;
    GT_FRAME(0x20u);
    u32 data = word(game, text);
    put8(game, out, 0u);
    const u32 record = text + word(game, data - 0xCu);
    u32 flags = 0u;
    if (word(game, record + 0x14u) != 0u) {
    } else {
        const u32 inner = word(game, record + 0x70u);
        if (inner != 0u) {
            flush_stream(game, inner);
            data = word(game, text);
        }
        if (flag != 0u) {
        } else {
            const u32 now = text + word(game, data - 0xCu);
            if ((word(game, now + 0xCu) & 0x1000u) == 0u) {
            } else {
                const u32 state = word(game, now + 0x78u);
                const auto next_character = [&](bool advance) {
                    const u32 cursor = word(game, state + 8u);
                    if (cursor < word(game, state + 0xCu)) {
                        const u32 value = u8_at(game, cursor);
                        if (advance) put(game, state + 8u, cursor + 1u);
                        return value;
                    }
                    return call_virtual(game, state, advance ? 0x28u : 0x24u, {state}).v0;  // consuming has its own method
                };
                u32 character = next_character(false);
                u32 table = word(game, text + word(game, word(game, text) - 0xCu) + 0x7Cu);
                if (table == 0u) throw_bad_cast(game);
                if (character + 1u == 0u) {
                    flags = 2u;
                } else if ((static_cast<u32>(static_cast<s32>(static_cast<s8>((u8_at(game, word(game, table + 0x18u) + (character & 0xFFu)))))) & 8u) == 0u) {
                } else {
                    for (;;) {
                        const u32 value = next_character(true);
                        if (value + 1u == 0u) {
                            flags = 2u;
                            break;
                        }
                        const u32 peeked = next_character(false);
                        if (peeked == 0xFFFFFFFFu) {
                            flags = 2u;
                            break;
                        }
                        const u32 index = (peeked & 0xFFu) + word(game, table + 0x18u);
                        if ((static_cast<u32>(static_cast<s32>(static_cast<s8>(u8_at(game, index)))) & 8u) == 0u) {
                            break;
                        }
                    }
                }
            }
        }
    }
    const u32 record_now = text + word(game, word(game, text) - 0xCu);
    const u32 held = word(game, record_now + 0x14u);
    if (held != 0u || flags != 0u) {
        frame.close();
        return Ios_clear(game, record_now, held | (flags | 4u));
    }
    put8(game, out, 1u);
    return 1u;
}

} // namespace

GT_FUNCTION(0x08C2B298u, insert_path_vector_element, Void, (Game &game, Ptr<Object_08AAE4E4_1> self, Ptr<u32> position, Ptr<Object_08A8D308_2> source)) {
    insert_one_element(game, self, position, source, 0x08AAE3A8u, 0x08C2B234u, 0x08C2AD88u, text_08CB1CA0);
}

GT_FUNCTION(0x08C3548Cu, insert_one_element_2, Void, (Game &game, Ptr<Object_08AAE4E4_1> self, Ptr<u32> position, u32 source)) {
    insert_one_element(game, self, position, source, 0x08AAE214u, 0x08C35428u, 0x08C35154u, text_08CB398C);
}

GT_FUNCTION(0x08C55FDCu, forward_locale_digit_step, Word, (Game &game, Ptr<u8> out, Ptr<Object_08C55FDC_1> text, u32 flag_word)) {
    return locale_digit_step(game, out, text, flag_word);
}

} // namespace gt::game
