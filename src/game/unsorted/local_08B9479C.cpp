// Functions that share the helpers of this file.
#include "gt/globals/08C9F.hpp"
#include "gt/globals/08CB5.hpp"
#include "gt/types/08BD.hpp"
#include "gt/types/08C0.hpp"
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
    GT_FRAME(0x20u);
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
GT_FUNCTION(0x08B9479Cu, copy_source_substring_range, Void, (Game &game, u32 destination, u32 source, u32 position, u32 count)) {
    substring_of(game, destination, source, position, count, text_08C9F6F4, with_words<func_08B946E4>, true);
}

// Sorts 8-byte records [begin, middle) and [middle, end): sifts the left part into a heap, inserts each smaller
// right record (keys compared as strings), then sorts the heap of [begin, middle). `flag` is a byte kept in the frame.
GT_FUNCTION(0x08BDAA80u, partial_sort_by_string, Void, (Game &game, Ptr<Object_08BDA784> begin, Ptr<Object_08BDA4F0> middle, Ptr<Object_08BDA4F0> end, Ptr<Object_08BDA4F0> flag)) {
    GT_FRAME(0x50u);
    GT_LOCAL(Object_08BDA87C_3, local_0, 0u);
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
            adjust_heap_by_string(game, begin, static_cast<u32>(half) - index, static_cast<u32>(count), frame.at(8u), record + 8u);
            if (static_cast<u32>(half) == index) break;
        }
    }
    if (middle < end) {
        u32 cursor = middle;
        do {
            const Ptr<u8> probe = word(game, cursor);
            const Ptr<u8> head = begin->key;
            if (signed_of(gt_libc_strcmp(game, probe, head)) < 0) {
                const u32 head_high = begin->f4;
                const u32 probe_high = word(game, cursor + 4u);
                put(game, cursor, head);
                put(game, cursor + 4u, head_high);
                local_0.f4 = probe_high;
                local_0.key = probe;
                adjust_heap_by_string(game, begin, 0u, static_cast<u32>(count), &local_0, cursor);
            }
            cursor += 8u;
        } while (cursor < end);
    }
    sort_heap_by_string(game, begin, middle);
}

// Runs the invoker's first method on the object picked by *index_slot, converts `value` to a float,
// and ends in the second method with the adjusted result and that float.
GT_FUNCTION(0x08C00610u, Class_08CCF080_call_methods_with_float, Word, (Game &game, Ptr<Object_08C00610> invoker, Ptr<Object_08C00610_1> index_slot, u32 value)) {
    GT_FRAME(0x10u);
    const u32 tag = invoker->tag;
    const u32 index = index_slot->f0;
    const u32 base = invoker->base;
    const Ptr<Object_08C00610_adjusted> adjusted = index + static_cast<u32>(signed_of(tag) >> 1);
    u32 method = base;
    if ((tag & 1u) != 0u) method = word(game, adjusted->method_table + base);
    high_word_before(game, tag & 1u);
    const u32 result = call_pointer(game, method, {adjusted, index, base, tag}).v0;

    const u32 next_tag = invoker->next_tag;
    const u32 half = static_cast<u32>(signed_of(next_tag) >> 1);
    const Ptr<Object_08C00610_object> object = result + half;
    u32 next_method;
    if ((next_tag & 1u) == 0u) {
        next_method = invoker->f24;
        low_word_before(game, 0u);
        high_word_before(game, half);
    } else {
        const u32 next_base = invoker->f24;
        const Ptr<Object_08C00610_entry> entry = object->f0 + next_base;
        next_method = entry->next_method;
        low_word_before(game, entry);
        high_word_before(game, next_base);
    }
    const float converted = func_08B8C5D4(game, value);
    frame.close();
    return call_address(game, next_method, {object}, {converted}).v0;
}

// destination = substring of *source from `position`, at most `count` characters.
GT_FUNCTION(0x08C76860u, get_substring_2, Word, (Game &game, u32 destination, u32 source, u32 position, u32 count)) {
    return substring_of(game, destination, source, position, count, text_08CB594C, with_words<func_08C76750>, false);
}

// destination = substring of *source from `position`, at most `count` characters.
GT_FUNCTION(0x08C768C8u, get_substring_3, Word, (Game &game, u32 destination, u32 source, u32 position, u32 count)) {
    return substring_of(game, destination, source, position, count, text_08CB594C, with_words<func_08C76750>, false);
}

} // namespace gt::game
