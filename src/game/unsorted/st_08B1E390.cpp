// Structured rewrites of functions from 08B1E390 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/globals/08CB5.hpp"
#include "gt/types/08B1.hpp"
#include "gt/types/08B2.hpp"
#include "gt/types/shared.hpp"
#include "gt/functions/08B1.hpp"
#include "gt/functions/08B2.hpp"
#include "gt/functions/08B3.hpp"
#include "gt/functions/08B7.hpp"
#include "gt/game/typed.hpp"
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {

using namespace structured;

// With `self` (a0) null the result is the low byte of `byte` (byte_word). Otherwise 0x08B7DF7C(self, 0, 10) nonzero gives 1; else
// 0x08B7B8C4(self, string, 10) is asked for four strings, 1 at the first zero answer, 0 when none is zero.
GT_FUNCTION(0x08B1E390u, parse_boolean_or_default, Word, (Game &game, Ptr<u8> self, u32 byte_word)) {
    const u32 byte = byte_word & 0xFFu;
    GT_FRAME(0x10u);
    u32 result = byte;
    if (self != 0u) {
        result = 1u;
        if (parse_signed_current_thread(game, pointer_cast<s8>(self), 0u, 0xAu) == 0u) {
            static constexpr u32 strings[4] = {text_08CB5374, text_08CB537C, text_08CB5380, text_08CB5388};
            result = 0u;
            for (const u32 string : strings) {
                if (static_cast<u32>(libc_strcasecmp(game, self, string)) == 0u) {
                    result = 1u;
                    break;
                }
            }
        }
    }
    return result;
}

// Looks up `text` (a1) in the table of `self` (a0): +0 the searcher object, +4 the entry count, +8 the entries (two words
// each). Entries are filled with -1, then 0x08B37954/0x08B1AC1C walk the text; 1 when the searcher hits, else 0.
GT_FUNCTION(0x08B1EA48u, search_text_for_match, Word, (Game &game, Ptr<Object_08B1EA48> self, Ptr<u8> text)) {
    GT_FRAME(0x30u);
    u32 result = 0u;
    if (text != 0u) {
        const Ptr<Object_08B3772C> searcher = self->f0;
        if (searcher != 0u) {
            Ptr<u8> end = text;
            while (*end != 0u) ++end;
            const s32 count = self->f4;
            const Ptr<Object_08B1EA48_entries> entries = self->f8;
            put(game, frame.at(0u), text);
            put(game, frame.at(4u), end);
            put(game, frame.at(8u), static_cast<u32>(count));
            put(game, frame.at(0xCu), entries);
            put(game, frame.at(0x10u), text);
            put(game, frame.at(0x14u), text);
            if (count > 0) {
                for (s32 index = 0; index < count; ++index) {
                    const Ptr<Object_08B1EA48_entries> entry = entries + static_cast<u32>(index) * 8u;
                    entry->f0 = 0xFFFFFFFFu;
                    entry->f4 = 0xFFFFFFFFu;
                }
            }
            for (;;) {
                if (find_match_offsets(game, searcher, frame.at(0u)) != 0u) {
                    result = 1u;
                    break;
                }
                if (word(game, frame.at(0x10u)) == word(game, frame.at(4u))) break;
                read_utf8_code_point(game, frame.at(0x10u));
                const u32 current = word(game, frame.at(0x10u));
                if (current == word(game, frame.at(4u))) break;
                put(game, frame.at(0x14u), current);
            }
        }
    }
    return result;
}

// Steps the cursor `self` (a0): 0x08B34D40(self + 8, out) (a1 = out), stores self + 4 to *out, calls 0x08B34D80(self + 8)
// and returns the word at self.
GT_FUNCTION(0x08B1F67Cu, get_pair, Word, (Game &game, Ptr<Object_08B1F1C4> self, Ptr<Object_08B1F67C_1> out)) {
    GT_FRAME(0x10u);
    enter_critical_section(game, address_of(self->f8));
    out->slot = self->f4;
    const u32 result = self->f0;
    leave_critical_section(game, address_of(self->f8));
    return result;
}

// Calls 0x08B1FC48(self, value) on the value at self + 4 when nonzero and returns that value.
GT_FUNCTION(0x08B1FDD0u, pop_front_node, Word, (Game &game, Ptr<Object_08B1FB14> self)) {
    GT_FRAME(0x10u);
    const u32 value = self->f4;
    if (value != 0u) remove_node(game, pointer_cast<Object_08B1FC48>(self), value);
    return value;
}

// Calls 0x08B1FC48(self, value) on the value at self + 8 when nonzero and returns that value.
GT_FUNCTION(0x08B1FE04u, pop_back_node, Word, (Game &game, Ptr<Object_08B1FB60> self)) {
    GT_FRAME(0x10u);
    const u32 value = self->f8;
    if (value != 0u) remove_node(game, pointer_cast<Object_08B1FC48>(self), value);
    return value;
}

// Tail call 0x08B20008 with a1 = byte at self + index + 0x14, a2 = self[8], a3 = self[0xC].
GT_FUNCTION(0x08B20064u, func_08B20064, Word, (Game &game, Ptr<Object_08B20008> self, u32 index)) {
    return get_record_word_by_flags(game, self, self->f14[index], self->f8, self->fC);
}

// Tail call 0x08B20008 with a1 = byte at self + index + 0x118, a2 = self[8], a3 = self[0xC].
GT_FUNCTION(0x08B20078u, func_08B20078, Word, (Game &game, Ptr<Object_08B20008> self, u32 index)) {
    return get_record_word_by_flags(game, self, self->f118[index], self->f8, self->fC);
}

// Tail call 0x08B24D20(self + 0x40, self + 0x70, 0xF8, 2).
GT_FUNCTION(0x08B21A98u, func_08B21A98, Void, (Game &game, Ptr<Object_08B21A98> self)) {
    set_buffer(game, address_of(self->buffer), self + 0x70u, 0xF8u, 2u);
}

} // namespace gt::game
