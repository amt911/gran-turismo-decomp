// Functions that share the helpers of this file.
#include "gt/functions/08B3.hpp"
#include "gt/functions/08B5.hpp"
#include "gt/functions/08B8.hpp"
#include "gt/functions/08B9.hpp"
#include "gt/functions/08BD.hpp"
#include "gt/functions/08C0.hpp"
#include "gt/functions/08C7.hpp"
#include "gt/game/typed.hpp"


namespace gt::game {

using namespace structured;

namespace {

// Builds in `destination` the substring [position, position + count) of the string at `source` (length at data - 12), through `copy`.
// A position past the end calls the out-of-range thrower; with `carry_on` the body goes on with the v1 it leaves as the length.
u32 substring_of(Game &game, u32 destination, u32 source, u32 position, u32 count, u32 message, u32 (*copy)(Game &, u32, u32), bool carry_on) {
    const u32 data = word(game, source);
    u32 length = word(game, data - 12u);
    Frame frame(game, 0x20u);
    if (length < position) {
        const u64 thrown = func_08B5AEDC(game, message);
        if (!carry_on) return static_cast<u32>(thrown);
        length = static_cast<u32>(thrown >> 32);
    }
    const u32 rest = length - position;
    const u32 cut = rest < count ? rest : count;
    const u32 result = copy(game, data + position, position + (data + cut));
    put(game, destination, result);
    return result;
}

} // namespace

// destination = substring of *source from `position`, at most `count` characters.
GT_FUNCTION(0x08B9479Cu, func_08B9479C, Void, (Game &game, u32 destination, u32 source, u32 position, u32 count)) {
    substring_of(game, destination, source, position, count, 0x08C9F6F4u, func_08B946E4, true);
}

// Sorts 8-byte records [begin, middle) and [middle, end): sifts the left part into a heap, inserts each smaller
// right record (keys compared as strings), then sorts the heap of [begin, middle). `flag` is a byte kept in the frame.
GT_FUNCTION(0x08BDAA80u, func_08BDAA80, Void, (Game &game, u32 begin, u32 middle, u32 end, u32 flag)) {
    Frame frame(game, 0x50u);
    const u32 span = middle - begin;
    const s32 count = signed_of(span) >> 3;
    put8(game, frame.at(0x10u), flag);
    if (signed_of(span) >= 16) {
        const s32 half = (count - 2) / 2;
        u32 record = begin + static_cast<u32>(half) * 8u;
        for (u32 index = 0u;; ++index) {
            const u32 low = word(game, record);
            const u32 high = word(game, record + 4u);
            put(game, frame.at(8u), low);
            put(game, frame.at(0xCu), high);
            record -= 8u;
            func_08BDA87C(game, begin, static_cast<u32>(half) - index, static_cast<u32>(count), frame.at(8u), record + 8u);
            if (static_cast<u32>(half) == index) break;
        }
    }
    if (middle < end) {
        u32 cursor = middle;
        do {
            const u32 probe = word(game, cursor);
            const u32 head = word(game, begin);
            if (signed_of(gt_libc_strcmp(game, probe, head)) < 0) {
                const u32 head_high = word(game, begin + 4u);
                const u32 probe_high = word(game, cursor + 4u);
                put(game, cursor, head);
                put(game, cursor + 4u, head_high);
                put(game, frame.at(4u), probe_high);
                put(game, frame.at(0u), probe);
                func_08BDA87C(game, begin, 0u, static_cast<u32>(count), frame.at(0u), cursor);
            }
            cursor += 8u;
        } while (cursor < end);
    }
    func_08BDA9C8(game, begin, middle);
}

// Runs the invoker's first method on the object picked by *index_slot, converts `value` to a float,
// and ends in the second method with the adjusted result and that float.
GT_FUNCTION(0x08C00610u, func_08C00610, Word, (Game &game, u32 invoker, u32 index_slot, u32 value)) {
    Frame frame(game, 0x10u);
    const u32 tag = word(game, invoker + 0x18u);
    const u32 index = word(game, index_slot);
    const u32 base = word(game, invoker + 0x14u);
    const u32 adjusted = index + static_cast<u32>(signed_of(tag) >> 1);
    u32 method = base;
    if ((tag & 1u) != 0u) method = word(game, word(game, adjusted) + base);
    high_word_before(game, tag & 1u);
    const u32 result = call_pointer(game, method, {adjusted, index, base, tag}).v0;

    const u32 next_tag = word(game, invoker + 0x28u);
    const u32 half = static_cast<u32>(signed_of(next_tag) >> 1);
    const u32 object = result + half;
    u32 next_method;
    if ((next_tag & 1u) == 0u) {
        next_method = word(game, invoker + 0x24u);
        low_word_before(game, 0u);
        high_word_before(game, half);
    } else {
        const u32 next_base = word(game, invoker + 0x24u);
        const u32 entry = word(game, object) + next_base;
        next_method = word(game, entry);
        low_word_before(game, entry);
        high_word_before(game, next_base);
    }
    const float converted = func_08B8C5D4(game, value);
    frame.close();
    return call_address(game, next_method, {object}, {converted}).v0;
}

// destination = substring of *source from `position`, at most `count` characters.
GT_FUNCTION(0x08C76860u, func_08C76860, Word, (Game &game, u32 destination, u32 source, u32 position, u32 count)) {
    return substring_of(game, destination, source, position, count, 0x08CB594Cu, func_08C76750, false);
}

// destination = substring of *source from `position`, at most `count` characters.
GT_FUNCTION(0x08C768C8u, func_08C768C8, Word, (Game &game, u32 destination, u32 source, u32 position, u32 count)) {
    return substring_of(game, destination, source, position, count, 0x08CB594Cu, func_08C76750, false);
}

} // namespace gt::game
