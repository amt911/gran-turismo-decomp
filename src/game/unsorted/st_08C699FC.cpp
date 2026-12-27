// Structured rewrites of functions from 08C699FC on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/types/08C5.hpp"
#include "gt/types/08C6.hpp"
#include "gt/functions/08B5.hpp"
#include "gt/functions/08B6.hpp"
#include "gt/functions/08B7.hpp"
#include "gt/functions/08C6.hpp"
#include "gt/functions/08C7.hpp"
#include "gt/game/typed.hpp"
#include "gt/game/structured.hpp"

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
GT_FUNCTION(0x08C699FCu, func_08C699FC, DoubleWord, (Game &game, Ptr<Object_08C59B3C>, Ptr<Object_08C699FC_1> first, Ptr<Object_08C699FC_2> last, Ptr<Object_08C699FC_3> io, u32 a4, u32 a5)) {
    Frame frame(game, 0x90u);
    // Most of the locals live in the frame: the original reads them again after its calls.
    const u32 grouping = frame.at(4u);  // the string of group lengths that were found
    const u32 end_slot = frame.at(0x10u);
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
    put(game, state_slot, a4);
    put(game, output_slot, a5);
    Iterator_zr916 end{last->f0, last->f4};
    Iterator_zr916 beg{first->f0, first->f4};
    const auto add_state = [&](u32 bit) {
        const Ptr<u32> state = word(game, state_slot);
        *state |= bit;
    };
    const auto atom = [&](u32 index) { return s8_at(game, word(game, atoms_slot) + index); };  // "-+xX0123..."

    // The numpunct cache of the stream's locale, built and installed on first use.
    const u32 index = func_08B5C2B0(game, 0x08D77484u);
    put(game, frame.at(0x54u), 0u);
    put(game, frame.at(0x50u), 0u);
    put(game, frame.at(0x38u), io + 0x6Cu);
    const Ptr<Object_08C699FC_cache_slot> cache_slot = io->f6C->fC + index * 4u;
    Ptr<Object_08C699FC_cache> cache = cache_slot->f0;
    if (cache == 0u) {
        const Ptr<Object_08C595BC> created = func_08B62344(game, 0x68u);
        const u32 locale = word(game, frame.at(0x38u));
        created->f0 = 0x08CDBAD8u;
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
        created->f64 = 0u;
        func_08C661C4(game, created, locale);
        func_08B5C2F8(game, word(game, word(game, frame.at(0x38u))), pointer_cast<Object_08B5C2F8_1>(created), index);
        cache = cache_slot->f0;
    }

    const u32 basefield = io->fC & 0x4Au;
    put(game, atoms_slot, cache + 0x4Au);
    put(game, base_slot, basefield == 0x40u ? 8u : basefield == 8u ? 16u : 10u);

    iterator_get_zr916(game.rt, game.ctx, beg);
    put(game, end_slot, end.buffer);
    const bool end_is_read = end.buffer != 0u && end.cached == -1;
    bool at_end = iterators_equal_zr916(game.rt, game.ctx, beg, end, end_slot);
    if (end_is_read) put(game, end_slot, end.buffer);  // this first comparison stores it again after the read
    s32 c = 0;
    bool negative = false;

    // The optional sign, unless that character is the thousands separator or the decimal point.
    if (!at_end) {
        c = iterator_char_zr916(game.rt, game.ctx, beg);
        negative = c == atom(0u);
        put(game, negative_slot, negative ? 1u : 0u);
        bool is_sign = negative;
        if (!negative) {
            is_sign = c == atom(1u);
            if (!is_sign) put(game, negative_slot, 0u);
        }
        if (is_sign && !(cache->f10 != 0u && c == cache->f25) && c != cache->f24) {
            at_end = advance_zr916(game.rt, game.ctx, beg, end, end_slot, c);
        }
    } else {
        put(game, negative_slot, 0u);
    }

    // Leading zeros and the 0x / 0X prefix.
    put(game, zero_slot, 0u);
    while (!at_end) {
        if ((cache->f10 != 0u && c == cache->f25) || c == cache->f24) break;
        if (c == atom(4u) && (word(game, zero_slot) == 0u || word(game, base_slot) == 10u)) {
            put(game, zero_slot, 1u);
        } else if (word(game, zero_slot) == 0u) {
            break;
        } else if (c == atom(2u) || c == atom(3u)) {
            if (basefield != 0u && word(game, base_slot) != 16u) break;
            put(game, base_slot, 16u);
            put(game, zero_slot, 0u);
        } else {
            if (basefield == 0u) {
                put(game, zero_slot, 1u);
                put(game, base_slot, 8u);
            }
            break;
        }
        at_end = advance_zr916(game.rt, game.ctx, beg, end, end_slot, c);
        if (word(game, zero_slot) == 0u) break;
    }

    // The digits, with the separator positions collected and an overflow guard.
    const u32 length = word(game, base_slot) == 16u ? 0x16u : word(game, base_slot);
    put(game, grouping, 0x08D77498u + 0xCu);  // the shared empty string
    if (cache->f10 != 0u) func_08C75840(game, grouping, 0x20u);
    put(game, limit_slot, word(game, negative_slot) != 0u ? 0x80000000u : 0x7FFFFFFFu);
    const u32 base = word(game, base_slot);
    put(game, digits_slot, word(game, atoms_slot) + 4u);
    put(game, frame.at(0x44u), word(game, limit_slot) / base);
    put(game, result_slot, 0u);
    if (!at_end) put8(game, frame.at(0x48u), u8_at(game, 0x08CDBE28u));
    put(game, count_slot, 0u);
    put(game, overflow_slot, 0u);
    while (!at_end) {
        if (cache->f10 != 0u && c == cache->f25) {
            if (word(game, count_slot) == 0u) {
                add_state(4u);
                break;
            }
            push_back_zr916(game.rt, game.ctx, grouping, word(game, count_slot), frame.at(0x48u));
            put(game, count_slot, 0u);
        } else if (c == cache->f24) {
            break;
        } else {
            const u32 found = func_08B79998(game, word(game, digits_slot), static_cast<u32>(c), length);
            if (found == 0u) break;
            s32 digit = signed_of(found - word(game, digits_slot));
            if (digit >= 16) digit -= 6;  // 'A'-'F' follow 'a'-'f'
            const u32 result = word(game, result_slot);
            if (result > word(game, frame.at(0x44u))) {
                put(game, overflow_slot, 1u);
            } else {
                const u32 shifted = result * word(game, base_slot);
                const bool too_big = word(game, limit_slot) - static_cast<u32>(digit) < shifted;
                put(game, count_slot, word(game, count_slot) + 1u);
                put(game, overflow_slot, word(game, overflow_slot) | (too_big ? 1u : 0u));
                put(game, result_slot, shifted + static_cast<u32>(digit));
            }
        }
        at_end = advance_zr916(game.rt, game.ctx, beg, end, end_slot, c);
    }

    // The grouping found has to match the locale's.
    if (word(game, word(game, grouping) - 12u) != 0u) {
        push_back_zr916(game.rt, game.ctx, grouping, word(game, count_slot), 0x08CDBE28u);
        if (func_08B60568(game, cache->f8, cache->fC, grouping) == 0u) add_state(4u);
    }

    if ((word(game, word(game, state_slot)) & 4u) != 0u || word(game, overflow_slot) != 0u ||
        (word(game, count_slot) == 0u && word(game, zero_slot) == 0u && word(game, word(game, grouping) - 12u) == 0u)) {
        add_state(4u);
    } else {
        const u32 result = word(game, result_slot);
        put(game, word(game, output_slot), word(game, negative_slot) != 0u ? 0u - result : result);
    }
    if (at_end) add_state(2u);

    put(game, frame.at(0xCu), static_cast<u32>(beg.cached));
    put(game, frame.at(8u), beg.buffer);
    // The string's destructor: the shared empty block is never released.
    const u32 data = word(game, grouping);
    if (data - 12u != 0x08D77498u && signed_of(func_08B60804(game, data - 4u, 0xFFFFFFFFu)) <= 0) {
        func_08C74884(game, data - 12u);
    }
    const u32 buffer = word(game, frame.at(8u));
    const u32 cached = word(game, frame.at(0xCu));
    put(game, frame.at(0x50u), buffer);
    put(game, frame.at(0x54u), cached);
    return pair(buffer, cached);
}

} // namespace gt::game
