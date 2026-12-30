// Functions that share the helpers of this file.
#include "gt/types/shared.hpp"
#include "gt/functions/08B6.hpp"
#include "gt/functions/08B7.hpp"
#include "gt/game/typed.hpp"

namespace gt::game {

using namespace structured;

namespace {

// --- one argument of a serialized record ----------------------------------------------------------------
// 0x08B636A0, 0x08B72830 and 0x08B75DA0 hold the same body, differing only in the two readers the width nibble 1 and 9
// reach and in the jump table. code_word = a type code (its low nibble picks the width, its bit 7 a dereference and bits 4-6 the
// base), a1 = the base an offset field is added to, a2 = the record cursor, a3 = the out word. The widths: 0/3/11 read an
// unaligned word and step 4, 4/12 the same but step 8, 2 an unsigned half, 10 a signed one, 1/9 hand the cursor to a reader
// that answers the value in a stack word, 5-8 (and 13-15) are the format error. A code 0x50 aligns the cursor up to the next
// word instead and takes the word there. A value other than 0 gets the base added - the record's own address when the code's
// bits 4-6 are 0x10 - and, with the code's sign bit set, one word is loaded from there. v0 = the advanced cursor.
u32 read_record_argument(Game &game, u32 code_word, u32 base, u32 start, u32 out, u32 reader_low, u32 reader_high) {
    const u32 code = code_word & 0xFFu;
    GT_FRAME(0x30u);
    u32 cursor = start;
    if (code == 0x50u) {
        const u32 aligned = (cursor + 3u) & 0xFFFFFFFCu;
        put(game, out, word(game, aligned));
        return aligned + 4u;
    }
    const u32 width = code & 0xFu;
    if (width >= 13u) {
        func_08B77B04(game);
        low_word_before(game, 0u); return 0u;
    }
    u32 loaded = 0u;
    switch (width) {
    case 0u:
    case 3u:
    case 11u:
        loaded = (static_cast<u32>(u8_at(game, cursor)) | (static_cast<u32>(u8_at(game, cursor + 1u)) << 8) |
           (static_cast<u32>(u8_at(game, cursor + 2u)) << 16) |
           (static_cast<u32>(u8_at(game, cursor + 3u)) << 24));
        cursor += 4u;
        break;
    case 4u:
    case 12u:
        loaded = (static_cast<u32>(u8_at(game, cursor)) | (static_cast<u32>(u8_at(game, cursor + 1u)) << 8) |
           (static_cast<u32>(u8_at(game, cursor + 2u)) << 16) |
           (static_cast<u32>(u8_at(game, cursor + 3u)) << 24));
        cursor += 8u;
        break;
    case 2u:
        loaded = static_cast<u32>(u8_at(game, cursor)) |
                 (static_cast<u32>(u8_at(game, cursor + 1u)) << 8);
        cursor += 2u;
        break;
    case 10u:
        loaded = static_cast<u32>(static_cast<s32>(static_cast<s16>(
            static_cast<u32>(u8_at(game, cursor)) | (static_cast<u32>(u8_at(game, cursor + 1u)) << 8))));
        cursor += 2u;
        break;
    case 1u: {
        const u32 next = call_address(game, reader_low, {cursor, frame.at(0u)}).v0;
        loaded = word(game, frame.at(0u));
        cursor = next;
        break;
    }
    case 9u: {
        const u32 next = call_address(game, reader_high, {cursor, frame.at(0u)}).v0;
        loaded = word(game, frame.at(0u));
        cursor = next;
        break;
    }
    default:  // 5-8: the jump table's format-error entries
        func_08B77B04(game);
        return 0u;
    }
    u32 value = loaded;
    if (loaded != 0u) {
        value = loaded + (((code & 0x70u) == 0x10u) ? start : base);
        if (static_cast<s8>(code) < 0) value = word(game, value);
    }
    put(game, out, value);
    return cursor;
}

} // namespace

GT_FUNCTION(0x08B636A0u, read_encoded_value, Word, (Game &game, u32 code_word, u32 base, Ptr<u8> start, u32 out)) {
    return read_record_argument(game, code_word, base, start, out, 0x08B63614u, 0x08B63648u);
}

GT_FUNCTION(0x08B72830u, read_encoded_value_2, Word, (Game &game, u32 code_word, u32 base, Ptr<u8> start, u32 out)) {
    return read_record_argument(game, code_word, base, start, out, 0x08B727A4u, 0x08B727D8u);
}

GT_FUNCTION(0x08B75DA0u, read_encoded_value_3, Word, (Game &game, u32 code_word, u32 base, Ptr<u8> start, u32 out)) {
    return read_record_argument(game, code_word, base, start, out, 0x08B75D14u, 0x08B75D48u);
}

} // namespace gt::game
