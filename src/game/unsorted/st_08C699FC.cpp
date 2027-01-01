// Structured rewrites of functions from 08C699FC on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/globals/08CDB.hpp"
#include "gt/globals/08D77.hpp"
#include "gt/types/08C5.hpp"
#include "gt/types/08C6.hpp"
#include "gt/functions/08B5.hpp"
#include "gt/functions/08B6.hpp"
#include "gt/functions/08B7.hpp"
#include "gt/functions/08C6.hpp"
#include "gt/functions/08C7.hpp"
#include "gt/game/typed.hpp"
#include "gt/game/structured.hpp"
#include "gt/game/stream_failure.hpp"

#include <algorithm>

namespace gt::game {
namespace st_08C699FC {

using namespace gt::game::structured;

namespace {

// istreambuf_iterator<char>: the streambuf and the cached character (-1: fetch it again).
struct Iterator_zr916 {
    u32 buffer;
    s32 cached;
};
// _M_get(): the cached character, else the streambuf's (in-pointer +8, end +0xC, virtual +0x24); eof drops the streambuf.
static u32 iterator_get_zr916(Runtime &rt, AllegrexContext &ctx, Iterator_zr916 &it) {
    if (it.buffer == 0u) return 0xFFFFFFFFu;
    if (it.cached != -1) return static_cast<u32>(it.cached);
    const u32 buffer = it.buffer;
    const u32 current = word(rt, buffer + 8u);
    const u32 fetched = current < word(rt, buffer + 0xCu) ? u8_at(rt, current) : call_virtual(rt, ctx, buffer, 0x24u, {buffer});
    if (fetched != 0xFFFFFFFFu) it.cached = signed_of(fetched);
    else it.buffer = 0u;
    return fetched;
}
static bool iterators_equal_zr916(Runtime &rt, AllegrexContext &ctx, Iterator_zr916 &left, Iterator_zr916 &right,
                                  u32 right_slot) {
    const bool left_eof = iterator_get_zr916(rt, ctx, left) == 0xFFFFFFFFu;
    right.buffer = word(rt, right_slot);  // the end iterator's streambuf stays on the stack
    const bool had_buffer = right.buffer != 0u;
    const bool right_eof = iterator_get_zr916(rt, ctx, right) == 0xFFFFFFFFu;
    if (had_buffer && right.buffer == 0u) put(rt, right_slot, 0u);
    return left_eof == right_eof;
}
static s32 iterator_char_zr916(Runtime &rt, AllegrexContext &ctx, Iterator_zr916 &it) {
    return static_cast<s8>(iterator_get_zr916(rt, ctx, it));
}
// `if (++beg != end) c = *beg;` -- true at the end of the input. The slow path of the increment is virtual +0x28.
static bool advance_zr916(Runtime &rt, AllegrexContext &ctx, Iterator_zr916 &beg, Iterator_zr916 &end, u32 end_slot, s32 &c) {
    if (beg.buffer != 0u) {
        const u32 buffer = beg.buffer;
        const u32 current = word(rt, buffer + 8u);
        if (current < word(rt, buffer + 0xCu)) put(rt, buffer + 8u, current + 1u);
        else call_virtual(rt, ctx, buffer, 0x28u, {buffer});
        beg.cached = -1;
    }
    if (iterators_equal_zr916(rt, ctx, beg, end, end_slot)) return true;
    c = iterator_char_zr916(rt, ctx, beg);
    return false;
}
// push_back on the copy-on-write string at `slot` (length at data-12, capacity -8, references -4).
static void push_back_zr916(Runtime &rt, AllegrexContext &ctx, u32 slot, u32 value, u32 nul) {
    u32 data = word(rt, slot);
    const u32 wanted = word(rt, data - 12u) + 1u;
    if (word(rt, data - 8u) < wanted || s32_at(rt, data - 4u) > 0) {
        call(rt, ctx, 0x08C75840u, {slot, wanted});
        data = word(rt, slot);
    }
    put8(rt, data + word(rt, data - 12u), value);
    data = word(rt, slot);
    put(rt, data - 4u, 0u);
    put(rt, data - 12u, wanted);
    put8(rt, data + wanted, u8_at(rt, nul));
}

} // namespace

} // namespace st_08C699FC
} // namespace gt::game

namespace gt::game {

using namespace structured;
using namespace st_08C699FC;

// num_get<char>::_M_extract_int<long>: a1/a2 point to the begin/end input iterators, a3 is the ios_base, t0 the iostate, t1 the
// value to store. Parses sign, base prefix, digits and thousands grouping; returns the advanced begin iterator in v0/v1.
GT_FUNCTION(0x08C699FCu, extract_long, DoubleWord, (Game &game, Ptr<Object_08C59B3C>, Ptr<Object_08C699FC_1> first, Ptr<Object_08C699FC_2> last, Ptr<Object_08C699FC_3> io, u32 value, u32 number_output)) {
    GT_FRAME(0x90u);
    // Most of the locals live in the frame: the original reads them again after its calls.
    const u32 grouping = frame.at(4u);  // the string of group lengths that were found
    GT_LOCAL(u32[14], end_slot, 0x10u);
    const u32 digits_slot = frame.at(0x14u);
    const u32 result_slot = frame.at(0x18u);
    const u32 limit_slot = frame.at(0x1Cu);
    const u32 overflow_slot = frame.at(0x20u);
    const u32 count_slot = frame.at(0x24u);
    const u32 zero_slot = frame.at(0x28u);
    const u32 negative_slot = frame.at(0x2Cu);
    const u32 base_slot = frame.at(0x30u);
    const u32 atoms_slot = frame.at(0x34u);
    const u32 state_slot = frame.at(0x3Cu);
    const u32 output_slot = frame.at(0x40u);
    end_slot[11] = value;
    end_slot[12] = number_output;
    Iterator_zr916 end{last->end_buffer, last->end_char};
    Iterator_zr916 beg{first->begin_buffer, first->begin_char};
    const auto add_state = [&](u32 bit) {
        const Ptr<u32> state = end_slot[11];
        *state |= bit;
    };
    const auto atom = [&](u32 index) { return s8_at(game, end_slot[9] + index); };  // "-+xX0123..."

    // The numpunct cache of the stream's locale, built and installed on first use.
    const u32 index = LocaleId_index_of(game, &g_number_format_facet);
    put(game, frame.at(0x54u), 0u);
    put(game, frame.at(0x50u), 0u);
    end_slot[10] = io + 0x6Cu;
    const Ptr<Object_08C699FC_cache_slot> cache_slot = io->cache_table->fC + index * 4u;
    Ptr<Object_08C699FC_cache> cache = cache_slot->cache;
    if (cache == 0u) {
        const Ptr<Object_08C595BC> created = operator_new(game, 0x68u);
        const u32 locale = end_slot[10];
        created->method_table = methods_08CDBAD8;
        created->f4 = 0u;
        created->f8 = 0u;
        created->fC = 0u;
        created->f10 = 0u;
        created->f14 = 0u;
        created->f18 = 0u;
        created->f1C = 0u;
        created->f20 = 0u;
        created->f24 = 0u;
        created->f25 = 0u;
        created->owns_buffers = 0u;
        {
            const OnException unfinished([&] { delete_unfinished(game, created); });
            func_08C661C4(game, created, locale);
        }
        install_slot_entry(game, word(game, end_slot[10]), pointer_cast<Object_08B5C2F8_1>(created), index);
        cache = cache_slot->cache;
    }

    const u32 basefield = io->format_flags & 0x4Au;
    end_slot[9] = cache + 0x4Au;
    end_slot[8] = basefield == 0x40u ? 8u : basefield == 8u ? 16u : 10u;

    iterator_get_zr916(game.rt, game.ctx, beg);
    end_slot[0] = end.buffer;
    const bool end_is_read = end.buffer != 0u && end.cached == -1;
    bool at_end = iterators_equal_zr916(game.rt, game.ctx, beg, end, address_of(end_slot[0]));
    if (end_is_read) end_slot[0] = end.buffer;  // this first comparison stores it again after the read
    s32 c = 0;
    bool negative = false;

    // The optional sign, unless that character is the thousands separator or the decimal point.
    if (!at_end) {
        c = iterator_char_zr916(game.rt, game.ctx, beg);
        negative = c == atom(0u);
        end_slot[7] = negative ? 1u : 0u;
        bool is_sign = negative;
        if (!negative) {
            is_sign = c == atom(1u);
            if (!is_sign) end_slot[7] = 0u;
        }
        if (is_sign && !(cache->sign_flag != 0u && c == cache->alternate_sign_char) && c != cache->sign_char) {
            at_end = advance_zr916(game.rt, game.ctx, beg, end, address_of(end_slot[0]), c);
        }
    } else {
        end_slot[7] = 0u;
    }

    // Leading zeros and the 0x / 0X prefix.
    end_slot[6] = 0u;
    while (!at_end) {
        if ((cache->sign_flag != 0u && c == cache->alternate_sign_char) || c == cache->sign_char) break;
        if (c == atom(4u) && (end_slot[6] == 0u || end_slot[8] == 10u)) {
            end_slot[6] = 1u;
        } else if (end_slot[6] == 0u) {
            break;
        } else if (c == atom(2u) || c == atom(3u)) {
            if (basefield != 0u && end_slot[8] != 16u) break;
            end_slot[8] = 16u;
            end_slot[6] = 0u;
        } else {
            if (basefield == 0u) {
                end_slot[6] = 1u;
                end_slot[8] = 8u;
            }
            break;
        }
        at_end = advance_zr916(game.rt, game.ctx, beg, end, address_of(end_slot[0]), c);
        if (end_slot[6] == 0u) break;
    }

    // The digits, with the separator positions collected and an overflow guard.
    const u32 length = end_slot[8] == 16u ? 0x16u : end_slot[8];
    put(game, grouping, table_shared_empty_string);  // the shared empty string
    const OnException leave([&] { leave_characters(game, grouping); });
    if (cache->sign_flag != 0u) reserve_string_capacity_2(game, grouping, 0x20u);
    end_slot[3] = end_slot[7] != 0u ? 0x80000000u : 0x7FFFFFFFu;
    const u32 base = end_slot[8];
    end_slot[1] = end_slot[9] + 4u;
    end_slot[13] = end_slot[3] / base;
    end_slot[2] = 0u;
    if (!at_end) put8(game, frame.at(0x48u), g_text_terminator);
    end_slot[5] = 0u;
    end_slot[4] = 0u;
    while (!at_end) {
        if (cache->sign_flag != 0u && c == cache->alternate_sign_char) {
            if (end_slot[5] == 0u) {
                add_state(4u);
                break;
            }
            push_back_zr916(game.rt, game.ctx, grouping, end_slot[5], frame.at(0x48u));
            end_slot[5] = 0u;
        } else if (c == cache->sign_char) {
            break;
        } else {
            const u32 found = find_byte_in_memory(game, end_slot[1], static_cast<u32>(c), length);
            if (found == 0u) break;
            s32 digit = signed_of(found - end_slot[1]);
            if (digit >= 16) digit -= 6;  // 'A'-'F' follow 'a'-'f'
            const u32 result = end_slot[2];
            if (result > end_slot[13]) {
                end_slot[4] = 1u;
            } else {
                const u32 shifted = result * end_slot[8];
                const bool too_big = end_slot[3] - static_cast<u32>(digit) < shifted;
                end_slot[5] = end_slot[5] + 1u;
                end_slot[4] = end_slot[4] | (too_big ? 1u : 0u);
                end_slot[2] = shifted + static_cast<u32>(digit);
            }
        }
        at_end = advance_zr916(game.rt, game.ctx, beg, end, address_of(end_slot[0]), c);
    }

    // The grouping found has to match the locale's.
    if (word(game, word(game, grouping) - 12u) != 0u) {
        push_back_zr916(game.rt, game.ctx, grouping, end_slot[5], &g_text_terminator);
        if (verify_digit_grouping(game, cache->grouping_first, cache->fC, grouping) == 0u) add_state(4u);
    }

    if ((word(game, end_slot[11]) & 4u) != 0u || end_slot[4] != 0u ||
        (end_slot[5] == 0u && end_slot[6] == 0u && word(game, word(game, grouping) - 12u) == 0u)) {
        add_state(4u);
    } else {
        const u32 result = end_slot[2];
        put(game, end_slot[12], end_slot[7] != 0u ? 0u - result : result);
    }
    if (at_end) add_state(2u);

    put(game, frame.at(0xCu), static_cast<u32>(beg.cached));
    put(game, frame.at(8u), beg.buffer);
    // The string's destructor: the shared empty block is never released.
    const u32 data = word(game, grouping);
    if (data - 12u != &g_empty_string_rep && signed_of(exchange_and_add(game, data - 4u, 0xFFFFFFFFu)) <= 0) {
        func_08C74884(game, data - 12u);
    }
    const u32 buffer = word(game, frame.at(8u));
    const u32 cached = word(game, frame.at(0xCu));
    put(game, frame.at(0x50u), buffer);
    put(game, frame.at(0x54u), cached);
    return pair(buffer, cached);
}

} // namespace gt::game
