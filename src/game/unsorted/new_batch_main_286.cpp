// basic_filebuf<char>::underflow of the game's C++ library.

#include "gt/functions/08B5.hpp"
#include "gt/functions/08B6.hpp"
#include "gt/functions/08B7.hpp"
#include "gt/functions/08C7.hpp"
#include "gt/game/typed.hpp"
#include "gt/globals/08CB5.hpp"
#include "gt/game/structured.hpp"

namespace gt::game {

using namespace structured;

// --- 0x08C7759C: std::basic_filebuf's underflow (the throws it reaches name it) ---
// The filebuf at self is checked (bit 3 of +0x2C set, +0x82 clear), a pending putback is folded back into the get area (+0x8C),
// and an unread byte is returned as is. With the get area exhausted, +0x90's codecvt (vtable slots 0x10 / 0x14 / 0x18 / 0x20) is used:
// 0x08B61718 reads more into the buffer (+0x94, size +0x98, indexes +0x9C / +0xA0), the conversion may grow that buffer
// (0x08B6461C / 0x08B79A88 / 0x08B79BAC / 0x08B61FC0), and the get area (+4 / +8 / +0xC) is set to the buffer with +0x81 flagged.
// A null codecvt, a partial character and a failed read end in 0x08B5A9FC / 0x08B5AA30, which do not return. The result is the
// byte or -1.
namespace filebuf {
constexpr u32 kIncomplete = text_08CB5CCC;      // "basic_filebuf::underflow incomplete character in file"
constexpr u32 kInvalidSequence = text_08CB5D04; // "basic_filebuf::underflow invalid byte sequence in file"
constexpr u32 kReadError = text_08CB5D3C;       // "basic_filebuf::underflow error reading the file"
constexpr u32 kMaxLength = text_08CB5C90;       // "basic_filebuf::underflow codecvt::max_length() is not valid"
constexpr u32 kEof = 0xFFFFFFFFu;
} // namespace filebuf

GT_FUNCTION(0x08C7759Cu, Filebuf_underflow, Word, (Game &game, u32 self)) {
    Frame frame(game, 0x30u);
    Saved saved(game, frame, {{16u, 0x10u}, {31u, 0x28u}, {21u, 0x24u}, {20u, 0x20u}, {19u, 0x1Cu}, {18u, 0x18u},
                              {17u, 0x14u}});
    if ((word(game, self + 0x2Cu) & 8u) == 0u) {
        return filebuf::kEof;
    }
    if (u8_at(game, self + 0x82u) != 0u) {
        return filebuf::kEof;
    }
    u32 read_pointer = word(game, self + 8u);
    if (u8_at(game, self + 0x8Cu) != 0u) {
        const u32 current = word(game, self + 4u);
        const u32 saved_position = word(game, self + 0x84u);
        const u32 saved_end = word(game, self + 0x88u);
        const u32 moved = (read_pointer ^ current) != 0u ? 1u : 0u;
        read_pointer = moved + saved_position;
        put(game, self + 4u, word(game, self + 0x78u));
        put(game, self + 0xCu, saved_end);
        put(game, self + 0x84u, read_pointer);
        put(game, self + 8u, read_pointer);
        put8(game, self + 0x8Cu, 0u);
    }
    if (read_pointer < word(game, self + 0xCu)) {
        return u8_at(game, read_pointer);
    }
    const u32 source = word(game, self + 0x90u);
    const u32 unit = word(game, self + 0x7Cu);
    const u32 count = unit < 2u ? 1u : unit - 1u;  // 0x08C77668, `movz v1, unit - 1, unit < 2`
    put(game, frame.at(0u), count);
    if (source == 0u) {
        throw_bad_cast(game);  // does not come back
        return filebuf::kEof;
    }
    u32 status = 0u;     // 0 none, 1 a partial character, 2 an invalid byte sequence, 3 consumed
    u32 wrote_eof = 0u;  // whether the read hit EOF
    u32 excess = 0u;     // bytes to read beyond what the buffer holds
    // The shared no-data tail: the get area goes back to the buffer start; a partial character throws instead of returning eof.
    const auto reset = [&](u32 code) -> u32 {
        const u32 base = word(game, self + 0x78u);
        put8(game, self + 0x81u, 0u);
        put(game, self + 0xCu, base);
        put(game, self + 4u, base);
        put(game, self + 8u, base);
        put(game, self + 0x14u, 0u);
        put(game, self + 0x10u, 0u);
        put(game, self + 0x18u, 0u);
        if (code != 1u) {
            return filebuf::kEof;
        }
        throw_ios_failure(game, filebuf::kIncomplete);
        return filebuf::kEof;
    };
    const auto throw_status = [&](u32 code) -> u32 {
        if (code == 2u) {
            throw_ios_failure(game, filebuf::kInvalidSequence);
            return filebuf::kEof;
        }
        throw_ios_failure(game, filebuf::kReadError);
        return filebuf::kEof;
    };
    // 0x08C77850: the get area takes `produced` bytes from the buffer; a non-positive count either resets or throws.
    const auto set_area = [&](u32 produced) -> u32 {
        if (static_cast<s32>(produced) <= 0) {
            if (wrote_eof != 0u) {
                return reset(status);
            }
            return throw_status(status);
        }
        const u32 base = word(game, self + 0x78u);
        if ((word(game, self + 0x2Cu) & 8u) != 0u) {
            put(game, self + 0xCu, base + produced);
            put(game, self + 4u, base);
            put(game, self + 8u, base);
        } else {
            put(game, self + 0xCu, base);
            put(game, self + 4u, base);
            put(game, self + 8u, base);
        }
        put8(game, self + 0x81u, 1u);
        put(game, self + 0x14u, 0u);
        put(game, self + 0x10u, 0u);
        put(game, self + 0x18u, 0u);
        return u8_at(game, word(game, self + 8u));
    };
    u32 converted_size;  // the size the conversion needs
    u32 scaled;          // scaled buffer size
    if (call_virtual(game, source, 0x18u, {source}).v0 != 0u) {
        // 0x08C7768C: the pending putback is already in the buffer, so one read fills it.
        status = 0u;
        u32 produced = read_retrying_on_interrupt(game, self + 0x24u, word(game, self + 4u), count);
        status = 0u;
        if (produced == 0u) {
            return reset(status);
        }
        wrote_eof = 0u;
        return set_area(produced);
    }
    {
        const u32 units = call_virtual(game, source, 0x14u, {source}).v0;
        if (static_cast<s32>(units) <= 0) {
            const u32 again = call_virtual(game, source, 0x20u, {source}).v0;
            converted_size = (again + count) - 1u;
            scaled = count;
        } else {
            scaled = count * units;
            converted_size = scaled;
        }
    }
    const u32 available = word(game, self + 0xA0u) - word(game, self + 0x9Cu);
    excess = available < scaled ? scaled - available : 0u;
    if (u8_at(game, self + 0x81u) != 0u) {
        u32 adjusted = 0u;
        if (available == 0u) adjusted = excess;
        if ((word(game, self + 0xCu) ^ word(game, self + 4u)) == 0u) excess = adjusted;
    }
    u32 carried = 0u;  // the bytes already in the buffer
    if (static_cast<s32>(word(game, self + 0x98u)) < static_cast<s32>(converted_size)) {
        const u32 grown = operator_new_array(game, converted_size);
        if (available != 0u) {
            gt_libc_memcpy(game, grown, word(game, self + 0x9Cu), available);
            carried = available;
        }
        const u32 old_buffer = word(game, self + 0x94u);
        if (old_buffer != 0u) operator_delete_array(game, old_buffer);
        put(game, self + 0x94u, grown);
        put(game, self + 0x98u, converted_size);
    } else if (available != 0u) {
        gt_libc_memmove(game, word(game, self + 0x94u), word(game, self + 0x9Cu), available);
        carried = available;
    }
    u32 buffer = word(game, self + 0x94u);
    put(game, self + 0x60u, word(game, self + 0x48u));
    put(game, self + 0x64u, word(game, self + 0x4Cu));
    put(game, self + 0x68u, word(game, self + 0x50u));
    put(game, self + 0x6Cu, word(game, self + 0x54u));
    put(game, self + 0x70u, word(game, self + 0x58u));
    put(game, self + 0x74u, word(game, self + 0x5Cu));
    put(game, self + 0x9Cu, buffer);
    put(game, self + 0xA0u, buffer + carried);
    status = 0u;
    wrote_eof = 0u;
    bool need_read = static_cast<s32>(excess) > 0;
    for (;;) {
        if (need_read) {
            if (static_cast<s32>(word(game, self + 0x98u)) <
                static_cast<s32>((word(game, self + 0xA0u) - buffer) + excess)) {
                throw_ios_failure(game, filebuf::kMaxLength);
                return filebuf::kEof;
            }
            const u32 got = read_retrying_on_interrupt(game, self + 0x24u, word(game, self + 0xA0u), excess);
            u32 end;
            if (got == 0u) {
                wrote_eof = 1u;
                end = word(game, self + 0xA0u);
            } else if (got == 0xFFFFFFFFu) {
                return throw_status(status);
            } else {
                end = word(game, self + 0xA0u) + got;
            }
            put(game, self + 0xA0u, end);
        }
        need_read = true;
        status = call_virtual(game, source, 0x10u,
                              {source, self + 0x48u, word(game, self + 0x9Cu), word(game, self + 0xA0u), self + 0x9Cu,
                               word(game, self + 4u), word(game, self + 4u) + count, frame.at(4u)}).v0;
        u32 consumed;
        if (status == 3u) {
            const u32 base = word(game, self + 0x94u);
            const u32 total = word(game, self + 0xA0u) - base;
            put(game, frame.at(8u), total);
            consumed = count < total ? count : total;
            gt_libc_memcpy(game, word(game, self + 4u), base, consumed);
            put(game, self + 0x9Cu, word(game, self + 0x94u) + consumed);
        } else {
            consumed = word(game, frame.at(4u)) - word(game, self + 4u);
        }
        if (status == 2u || consumed != 0u) {
            return set_area(consumed);
        }
        if (wrote_eof != 0u) {
            return reset(status);
        }
        excess = 1u; // delay slot 0x08C7783C: one more byte is read on the next turn
        buffer = word(game, self + 0x94u);
    }
}

} // namespace gt::game
