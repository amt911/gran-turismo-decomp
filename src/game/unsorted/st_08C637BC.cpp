// Structured rewrites of functions from 08C637BC on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/globals/08CDB.hpp"
#include "gt/globals/08CE0.hpp"
#include "gt/globals/08D77.hpp"
#include "gt/types/08B6.hpp"
#include "gt/types/08C5.hpp"
#include "gt/types/08C6.hpp"
#include "gt/types/shared.hpp"
#include "gt/functions/08B5.hpp"
#include "gt/functions/08B6.hpp"
#include "gt/functions/08C6.hpp"
#include "gt/functions/08C7.hpp"
#include "gt/game/typed.hpp"
#include "gt/game/structured.hpp"
#include "gt/game/stream_failure.hpp"

#include <algorithm>

namespace gt::game {
namespace st_08C637BC {

using namespace gt::game::structured;

namespace {

// The money reader below walks two stream iterators, each a stream buffer (0 once it has run out) and a cached
// character. A buffer has its vtable at +0, its read cursor at +8 and the end of what is buffered at +0xC.
static constexpr u32 kNoCharacter_r2188 = 0xFFFFFFFFu;  // nothing cached

// True when the input iterator (no buffer left reads as no character) and the end iterator are both out of characters, or neither is.
static bool at_end_r2188(u32 cached, u32 end_buffer, u32 end_cached) {
    return (cached == kNoCharacter_r2188) == (end_buffer == 0u || end_cached == kNoCharacter_r2188);
}

// The parser's running state lives in the function's frame, and the original reads it back from there after its calls.
enum : u32 {
    kPattern_r2188 = 0x08u,       // the four field codes
    kSymbolLength_r2188 = 0x20u,
    kAtomDigits_r2188 = 0x24u,    // atoms + 1: "0123456789"
    kSeenPoint_r2188 = 0x28u,
    kMatched_r2188 = 0x2Cu,
    kRun_r2188 = 0x30u,           // digits since the last separator
    kIntegerRun_r2188 = 0x34u,    // the run as it was at the decimal point
    kBothSigns_r2188 = 0x38u,
    kSignLength_r2188 = 0x3Cu,    // length of the sign whose first character matched
    kNegative_r2188 = 0x40u,
    kAtoms_r2188 = 0x44u,         // the facet's "-0123456789"
    kCtype_r2188 = 0x48u,         // the character class table is at +0x18
    kField3_r2188 = 0x4Cu,
    kField2_r2188 = 0x50u,
    kField0_r2188 = 0x54u,
    kStream_r2188 = 0x58u,        // format flags at +0xC, locale at +0x6C
    kState_r2188 = 0x5Cu,
    kOutput_r2188 = 0x60u,
};

struct MoneyRead_r2188 {
    u32 slots;   // the frame
    u32 facet;   // the punctuation data of the locale
    u32 groups;  // string: how many digits each thousands group had
    u32 digits;  // string: the number read
    u32 buffer;
    u32 next;          // the input iterator
    u32 end_buffer;
    u32 end_next;  // the end iterator
};

static u32 slot_r2188(Runtime &rt, const MoneyRead_r2188 &read, u32 offset) { return word(rt, read.slots + offset); }
static void set_slot_r2188(Runtime &rt, const MoneyRead_r2188 &read, u32 offset, u32 value) { put(rt, read.slots + offset, value); }

// Caches the buffer's current character; a buffer with none left is dropped.
static void fill_r2188(Runtime &rt, AllegrexContext &ctx, u32 &buffer, u32 &cached) {
    if (buffer == 0u || cached != kNoCharacter_r2188) return;
    const u32 cursor = word(rt, buffer + 8u);
    cached = cursor < word(rt, buffer + 0xCu) ? u8_at(rt, cursor) : call_virtual(rt, ctx, buffer, 0x24u, {buffer});
    if (cached == kNoCharacter_r2188) buffer = 0u;
}

// The current character as a signed char, -1 without a buffer.
static s32 current_r2188(Runtime &rt, AllegrexContext &ctx, u32 &buffer, u32 &cached) {
    if (buffer == 0u) return -1;
    fill_r2188(rt, ctx, buffer, cached);
    return static_cast<s8>(cached);
}

// Looks at the input: returns the character seen, and leaves `ahead` empty when there is no buffer.
static u32 look_r2188(Runtime &rt, AllegrexContext &ctx, u32 &buffer, u32 &ahead) {
    if (buffer != 0u) {
        fill_r2188(rt, ctx, buffer, ahead);
        return ahead;
    }
    const u32 seen = ahead;
    ahead = kNoCharacter_r2188;
    return seen;
}

static void advance_r2188(Runtime &rt, AllegrexContext &ctx, u32 buffer) {
    const u32 cursor = word(rt, buffer + 8u);
    if (cursor < word(rt, buffer + 0xCu)) put(rt, buffer + 8u, cursor + 1u);
    else call_virtual(rt, ctx, buffer, 0x28u, {buffer});
}

static bool is_space_r2188(Runtime &rt, u32 ctype, s32 character) {
    return (u8_at(rt, word(rt, ctype + 0x18u) + (static_cast<u32>(character) & 0xFFu)) & 8u) != 0u;
}

// push_back on a copy-on-write string (length at data-0xC, capacity at data-8, reference count at data-4).
// `when_full` is what v0 holds when the string has to grow for lack of room; v0 ends as the terminator.
static void append_r2188(Runtime &rt, AllegrexContext &ctx, u32 string, u32 character, u32 when_full) {
    u32 data = word(rt, string);
    const u32 grown = word(rt, data - 0xCu) + 1u;
    const bool full = word(rt, data - 8u) < grown;
    if (full || s32_at(rt, data - 4u) > 0) {
        give(ctx, full ? when_full : word(rt, data - 4u));
        call(rt, ctx, 0x08C75840u, {string, grown});
    }
    data = word(rt, string);
    put8(rt, data + word(rt, data - 0xCu), character);
    data = word(rt, string);
    put(rt, data - 4u, 0u);
    put(rt, data - 0xCu, grown);
    const u32 terminator = u8_at(rt, &g_text_terminator);
    put8(rt, data + grown, terminator);
    give(ctx, terminator);
}

// Pattern field "space": at least the whitespace character in front, if there is one.
static void need_space_r2188(Runtime &rt, AllegrexContext &ctx, MoneyRead_r2188 &read) {
    u32 ahead = read.next;
    u32 seen = kNoCharacter_r2188;
    if (read.buffer != 0u) {
        fill_r2188(rt, ctx, read.buffer, ahead);
        seen = ahead;
    }
    fill_r2188(rt, ctx, read.end_buffer, read.end_next);
    read.next = ahead;
    bool matched = false;
    if (!at_end_r2188(seen, read.end_buffer, read.end_next)) {
        const s32 character = current_r2188(rt, ctx, read.buffer, ahead);
        read.next = ahead;
        matched = is_space_r2188(rt, slot_r2188(rt, read, kCtype_r2188), character);
    }
    set_slot_r2188(rt, read, kMatched_r2188, matched ? 1u : 0u);
    if (matched && read.buffer != 0u) {
        advance_r2188(rt, ctx, read.buffer);
        read.next = kNoCharacter_r2188;
        set_slot_r2188(rt, read, kMatched_r2188, 1u);
    }
}

static void skip_spaces_r2188(Runtime &rt, AllegrexContext &ctx, MoneyRead_r2188 &read) {
    u32 ahead = read.next;
    for (;;) {
        const u32 seen = look_r2188(rt, ctx, read.buffer, ahead);
        fill_r2188(rt, ctx, read.end_buffer, read.end_next);
        if (at_end_r2188(ahead, read.end_buffer, read.end_next)) {
            read.next = seen;
            return;
        }
        ahead = seen;
        const s32 character = current_r2188(rt, ctx, read.buffer, ahead);
        if (!is_space_r2188(rt, slot_r2188(rt, read, kCtype_r2188), character)) {
            read.next = ahead;
            return;
        }
        if (read.buffer != 0u) {
            advance_r2188(rt, ctx, read.buffer);
            ahead = kNoCharacter_r2188;
        }
    }
}

// Pattern field "symbol": the currency symbol (+0x14, length +0x18), required only with showbase.
static void read_symbol_r2188(Runtime &rt, AllegrexContext &ctx, MoneyRead_r2188 &read) {
    const u32 length = word(rt, read.facet + 0x18u);
    u32 ahead = read.next;
    u32 index = 0u;
    set_slot_r2188(rt, read, kSymbolLength_r2188, length);
    for (;;) {
        const u32 seen = look_r2188(rt, ctx, read.buffer, ahead);
        fill_r2188(rt, ctx, read.end_buffer, read.end_next);
        if (at_end_r2188(ahead, read.end_buffer, read.end_next)) {
            read.next = seen;
            break;
        }
        ahead = seen;
        if (index >= slot_r2188(rt, read, kSymbolLength_r2188)) {
            read.next = ahead;
            break;
        }
        const s32 character = current_r2188(rt, ctx, read.buffer, ahead);
        if (s8_at(rt, word(rt, read.facet + 0x14u) + index) != character) {
            read.next = ahead;
            break;
        }
        if (read.buffer != 0u) {
            advance_r2188(rt, ctx, read.buffer);
            ahead = kNoCharacter_r2188;
        }
        ++index;
    }
    bool matched;
    if (index == slot_r2188(rt, read, kSymbolLength_r2188)) matched = true;
    else if (index != 0u) matched = false;
    else matched = (word(rt, slot_r2188(rt, read, kStream_r2188) + 0xCu) & 0x200u) == 0u;
    set_slot_r2188(rt, read, kMatched_r2188, matched ? 1u : 0u);
}

// Pattern field "sign": only the first character of the positive (+0x1C, length +0x20) or the negative sign
// (+0x24, length +0x28) is read here.
static void read_sign_r2188(Runtime &rt, AllegrexContext &ctx, MoneyRead_r2188 &read) {
    u32 ahead = read.next;
    u32 end_next = read.end_next;
    if (word(rt, read.facet + 0x20u) != 0u) {
        if (read.buffer != 0u) {
            fill_r2188(rt, ctx, read.buffer, read.next);
            ahead = read.next;
        } else {
            read.next = kNoCharacter_r2188;
        }
        fill_r2188(rt, ctx, read.end_buffer, read.end_next);
        end_next = read.end_next;
        if (!at_end_r2188(read.next, read.end_buffer, read.end_next)) {
            const s32 character = current_r2188(rt, ctx, read.buffer, ahead);
            if (s8_at(rt, word(rt, read.facet + 0x1Cu)) == character) {
                read.next = ahead;
                set_slot_r2188(rt, read, kSignLength_r2188, word(rt, read.facet + 0x20u));
                set_slot_r2188(rt, read, kMatched_r2188, 1u);
                if (read.buffer != 0u) {
                    advance_r2188(rt, ctx, read.buffer);
                    read.next = kNoCharacter_r2188;
                    set_slot_r2188(rt, read, kMatched_r2188, 1u);
                }
                return;
            }
        }
    }
    if (word(rt, read.facet + 0x28u) != 0u) {
        const u32 seen = look_r2188(rt, ctx, read.buffer, ahead);
        fill_r2188(rt, ctx, read.end_buffer, end_next);
        const bool more = !at_end_r2188(ahead, read.end_buffer, end_next);
        ahead = seen;
        if (more) {
            const s32 character = current_r2188(rt, ctx, read.buffer, ahead);
            if (s8_at(rt, word(rt, read.facet + 0x24u)) == character) {
                set_slot_r2188(rt, read, kSignLength_r2188, word(rt, read.facet + 0x28u));
                read.next = ahead;
                if (read.buffer != 0u) {
                    advance_r2188(rt, ctx, read.buffer);
                    read.next = kNoCharacter_r2188;
                }
                read.end_next = end_next;
                set_slot_r2188(rt, read, kNegative_r2188, 1u);
                set_slot_r2188(rt, read, kMatched_r2188, 1u);
                return;
            }
        }
    }
    read.next = ahead;
    read.end_next = end_next;
    // No sign character: an empty negative sign next to a non-empty positive one makes the value negative.
    if (word(rt, read.facet + 0x20u) != 0u && word(rt, read.facet + 0x28u) == 0u) {
        set_slot_r2188(rt, read, kNegative_r2188, 1u);
        set_slot_r2188(rt, read, kMatched_r2188, 1u);
    } else {
        set_slot_r2188(rt, read, kMatched_r2188, slot_r2188(rt, read, kBothSigns_r2188) == 0u ? 1u : 0u);
    }
}

// Matched when the pattern field "value" ends with at least one digit.
static void end_value_r2188(Runtime &rt, const MoneyRead_r2188 &read) {
    set_slot_r2188(rt, read, kMatched_r2188, 1u);
    if (word(rt, word(rt, read.digits) - 0xCu) == 0u) set_slot_r2188(rt, read, kMatched_r2188, 0u);
}

// Pattern field "value": digits, the decimal point (+0x11) and, with grouping (+0x10), thousands separators
// (+0x12). Each digit is translated from the facet's "-0123456789" to the plain one.
static void read_value_r2188(Runtime &rt, AllegrexContext &ctx, MoneyRead_r2188 &read) {
    u32 ahead = read.next;
    u32 end_next = read.end_next;
    u32 seen;
    for (;;) {
        seen = look_r2188(rt, ctx, read.buffer, ahead);
        fill_r2188(rt, ctx, read.end_buffer, end_next);
        if (at_end_r2188(ahead, read.end_buffer, end_next)) {
            end_value_r2188(rt, read);
            break;
        }
        const s32 character = current_r2188(rt, ctx, read.buffer, seen);
        const u32 found = call(rt, ctx, 0x08B79998u,
                               {slot_r2188(rt, read, kAtomDigits_r2188), static_cast<u32>(character), 10u});  // memchr
        if (found != 0u) {
            const u32 plain = word(rt, &g_money_punctuation) + (found - slot_r2188(rt, read, kAtoms_r2188));
            append_r2188(rt, ctx, read.digits, u8_at(rt, plain), plain);
            set_slot_r2188(rt, read, kRun_r2188, slot_r2188(rt, read, kRun_r2188) + 1u);
        } else if (s8_at(rt, read.facet + 0x11u) == character && slot_r2188(rt, read, kSeenPoint_r2188) == 0u) {
            set_slot_r2188(rt, read, kSeenPoint_r2188, 1u);
            set_slot_r2188(rt, read, kIntegerRun_r2188, slot_r2188(rt, read, kRun_r2188));
            set_slot_r2188(rt, read, kRun_r2188, 0u);
        } else if (u8_at(rt, read.facet + 0x10u) == 0u || s8_at(rt, read.facet + 0x12u) != character ||
                   slot_r2188(rt, read, kSeenPoint_r2188) != 0u) {
            end_value_r2188(rt, read);
            break;
        } else {
            const u32 run = slot_r2188(rt, read, kRun_r2188);
            if (run == 0u) {
                set_slot_r2188(rt, read, kMatched_r2188, 0u);
                set_slot_r2188(rt, read, kSeenPoint_r2188, 0u);
                if (word(rt, word(rt, read.digits) - 0xCu) == 0u) set_slot_r2188(rt, read, kMatched_r2188, 0u);
                break;
            }
            append_r2188(rt, ctx, read.groups, run, 1u);
            set_slot_r2188(rt, read, kRun_r2188, 0u);
            set_slot_r2188(rt, read, kSeenPoint_r2188, 0u);
        }
        if (read.buffer != 0u) {
            advance_r2188(rt, ctx, read.buffer);
            seen = kNoCharacter_r2188;
        }
        ahead = seen;
    }
    read.next = seen;
    read.end_next = end_next;
}

// The characters of the sign after its first one, which follow the whole pattern. On a mismatch `read.next` is the
// input character reached.
static bool read_sign_rest_r2188(Runtime &rt, AllegrexContext &ctx, MoneyRead_r2188 &read) {
    const u32 sign = word(rt, read.facet + (slot_r2188(rt, read, kNegative_r2188) != 0u ? 0x24u : 0x1Cu));
    u32 ahead = read.next;
    for (u32 index = 1u;; ++index) {
        const u32 seen = look_r2188(rt, ctx, read.buffer, ahead);
        fill_r2188(rt, ctx, read.end_buffer, read.end_next);
        read.next = seen;
        if (index == slot_r2188(rt, read, kSignLength_r2188)) return true;
        if (at_end_r2188(ahead, read.end_buffer, read.end_next)) return false;
        ahead = seen;
        const s32 character = current_r2188(rt, ctx, read.buffer, ahead);
        read.next = ahead;
        if (s8_at(rt, sign + index) != character) return false;
        if (read.buffer != 0u) {
            advance_r2188(rt, ctx, read.buffer);
            ahead = kNoCharacter_r2188;
        }
    }
}

// Strips leading zeros, puts the '-' in front of a negative value and checks the grouping and the fraction length.
static bool finish_value_r2188(Runtime &rt, AllegrexContext &ctx, const MoneyRead_r2188 &read) {
    const u32 digits = read.digits;
    if (word(rt, word(rt, digits) - 0xCu) >= 2u) {
        give(ctx, 0u);
        u32 zeros = call(rt, ctx, 0x08C73830u, {digits, '0', 0u});  // find_first_not_of('0')
        if (zeros != 0u) {
            if (zeros == kNoCharacter_r2188) zeros = word(rt, word(rt, digits) - 0xCu) - 1u;
            const u32 length = word(rt, word(rt, digits) - 0xCu);
            give(ctx, zeros < length ? 1u : 0u);
            call(rt, ctx, 0x08C74B68u, {digits, 0u, zeros < length ? zeros : length, 0u});  // erase
        }
    }
    if (slot_r2188(rt, read, kNegative_r2188) != 0u) {
        u32 data = word(rt, digits);
        if (s32_at(rt, data - 4u) >= 0) {
            give(ctx, word(rt, data - 4u));
            call(rt, ctx, 0x08C75524u, {digits});  // unshare
            data = word(rt, digits);
        }
        if (s8_at(rt, data) != '0') {
            give(ctx, word(rt, data - 4u));
            if (s32_at(rt, data - 4u) >= 0) call(rt, ctx, 0x08C75524u, {digits});
            call(rt, ctx, 0x08C74FACu, {digits, 0u, 0u, 1u, '-'});  // insert
            put(rt, word(rt, digits) - 4u, kNoCharacter_r2188);
        }
    }
    bool grouped_well = true;
    if (word(rt, word(rt, read.groups) - 0xCu) != 0u) {
        const u32 integer_run = slot_r2188(rt, read, kIntegerRun_r2188);
        const u32 seen_point = slot_r2188(rt, read, kSeenPoint_r2188);
        append_r2188(rt, ctx, read.groups, seen_point != 0u ? integer_run : slot_r2188(rt, read, kRun_r2188), 1u);
        grouped_well = call(rt, ctx, 0x08B60568u,
                            {word(rt, read.facet + 8u), word(rt, read.facet + 0xCu), read.groups,
                             seen_point}) != 0u;
    }
    if (slot_r2188(rt, read, kSeenPoint_r2188) != 0u) {
        const s32 fraction = s32_at(rt, read.facet + 0x2Cu);
        if (fraction > 0 && static_cast<u32>(fraction) != slot_r2188(rt, read, kRun_r2188)) return false;
    }
    return grouped_well;
}

} // namespace

} // namespace st_08C637BC
} // namespace gt::game

namespace gt::game {

using namespace structured;
using namespace st_08C637BC;

// money_get's extraction: a1 = &{input buffer, char}, a2 = &{end buffer, char}, a3 = the stream, t0 = &iostate,
// t1 = the output string. Reads a monetary amount by the locale's pattern; returns the input iterator {buffer, char}.
GT_FUNCTION(0x08C637BCu, extract_money_amount_2, DoubleWord, (Game &game, Ptr<Object_08C592D4>, Ptr<Object_08C637BC_1> input, Ptr<Object_08C637BC_2> end, Ptr<Object_08C61C54_3> stream, u32 state, u32 output)) {
    GT_FRAME(0xA0u);
    MoneyRead_r2188 read{};
    read.slots = frame.at(0u);
    read.groups = frame.at(0x00u);
    read.digits = frame.at(0x04u);
    set_slot_r2188(game, read, kStream_r2188, stream);
    read.end_buffer = end->buffer;
    read.end_next = end->next;
    set_slot_r2188(game, read, kState_r2188, state);
    set_slot_r2188(game, read, kOutput_r2188, output);
    read.buffer = input->buffer;
    const Ptr<Object_08B64C80> locale = address_of(stream->locale);
    read.next = input->next;

    const u32 ctype = get_entry_for_locale_id(game, locale);
    set_slot_r2188(game, read, kCtype_r2188, ctype);
    const u32 id = LocaleId_index_of(game, &g_money_format_facet);
    const Ptr<Object_08C637BC_locale_body> locale_body = word(game, slot_r2188(game, read, kStream_r2188) + 0x6Cu);
    put(game, frame.at(0x68u), 0u);
    const Ptr<u32> facets = locale_body->fC;
    put(game, frame.at(0x6Cu), 0u);
    const Ptr<u32> facet_slot = address_of(facets[id]);
    read.facet = *facet_slot;
    if (read.facet == 0u) {  // first use: build the cache and install it in the locale
        const Ptr<Object_08C5905C> cache = operator_new(game, 0x44u);
        cache->method_table = methods_08CDBAC8;
        cache->f4 = 0u;
        cache->f8 = 0u;
        cache->fC = 0u;
        cache->f10 = 0u;
        cache->f11 = 0u;
        cache->f12 = 0u;
        for (u32 offset = 0x14u; offset <= 0x34u; offset += 4u) put(game, cache + offset, 0u);
        cache->f43 = 0u;
        {
            const OnException unfinished([&] { delete_unfinished(game, cache); });
            func_08C6304C(game, cache, locale);
        }
        install_slot_entry(game, pointer_cast<Object_08B5C2F8>(locale->descriptor), pointer_cast<Object_08B5C2F8_1>(cache), id);
        read.facet = *facet_slot;
    }
    const Ptr<Object_08C637BC_facet> facet = read.facet;
    set_slot_r2188(game, read, kAtoms_r2188, facet + 0x38u);

    const bool both_signs = facet->f20 != 0u && facet->f28 != 0u;
    set_slot_r2188(game, read, kBothSigns_r2188, both_signs ? 1u : 0u);
    const bool grouping = facet->grouping != 0u;
    put(game, read.groups, table_shared_empty_string);  // the empty string
    const OnException leave_groups([&] { release_string_data_3(game, read.groups); });
    if (grouping) reserve_string_capacity_2(game, read.groups, 0x20u);  // reserve
    put(game, read.digits, table_shared_empty_string);
    const OnException leave_digits([&] { release_string_data_3(game, read.digits); });
    reserve_string_capacity_2(game, read.digits, 0x20u);

    const u32 pattern = facet->pattern;
    set_slot_r2188(game, read, kSignLength_r2188, 0u);
    set_slot_r2188(game, read, kPattern_r2188, pattern);
    const u32 atoms = slot_r2188(game, read, kAtoms_r2188);
    const s32 field3 = s8_at(game, frame.at(0x0Bu));
    const s32 field0 = s8_at(game, frame.at(0x08u));
    const s32 field2 = s8_at(game, frame.at(0x0Au));
    set_slot_r2188(game, read, kAtomDigits_r2188, atoms + 1u);
    set_slot_r2188(game, read, kField3_r2188, static_cast<u32>(field3));
    set_slot_r2188(game, read, kField0_r2188, static_cast<u32>(field0));
    set_slot_r2188(game, read, kField2_r2188, static_cast<u32>(field2));
    set_slot_r2188(game, read, kIntegerRun_r2188, 0u);
    set_slot_r2188(game, read, kRun_r2188, 0u);
    set_slot_r2188(game, read, kSeenPoint_r2188, 0u);
    set_slot_r2188(game, read, kNegative_r2188, 0u);

    u32 position = 0u;
    do {
        const s32 code = s8_at(game, frame.at(kPattern_r2188) + position);
        switch (code) {
        case 0:  // none
        case 1:  // space
            if (code == 1) need_space_r2188(game.rt, game.ctx, read);
            else set_slot_r2188(game, read, kMatched_r2188, 1u);
            if (position != 3u) skip_spaces_r2188(game.rt, game.ctx, read);
            break;
        case 2: {  // symbol
            const auto slot = [&](u32 offset) { return slot_r2188(game, read, offset); };
            const bool wanted =
                (word(game, slot(kStream_r2188) + 0xCu) & 0x200u) != 0u || slot(kSignLength_r2188) >= 2u || position == 0u ||
                (position == 1u && (slot(kBothSigns_r2188) != 0u || slot(kField0_r2188) == 3u || slot(kField2_r2188) == 1u)) ||
                (position == 2u && (slot(kField3_r2188) == 4u || (slot(kBothSigns_r2188) != 0u && slot(kField3_r2188) == 3u)));
            if (wanted) read_symbol_r2188(game.rt, game.ctx, read);
            else set_slot_r2188(game, read, kMatched_r2188, 1u);
            break;
        }
        case 3:  // sign
            read_sign_r2188(game.rt, game.ctx, read);
            break;
        case 4:  // value
            read_value_r2188(game.rt, game.ctx, read);
            break;
        default:
            set_slot_r2188(game, read, kMatched_r2188, 1u);
            break;
        }
        ++position;
    } while (position != 4u && slot_r2188(game, read, kMatched_r2188) != 0u);

    bool good;
    if (slot_r2188(game, read, kSignLength_r2188) < 2u) good = slot_r2188(game, read, kMatched_r2188) != 0u;
    else good = slot_r2188(game, read, kMatched_r2188) != 0u && read_sign_rest_r2188(game.rt, game.ctx, read);
    if (good) {
        good = finish_value_r2188(game.rt, game.ctx, read);
        if (good) {
            (void)(slot_r2188(game, read, kSeenPoint_r2188) != 0u ? u32(facet->f2C) : 0u);
            swap_string_data_2(game, slot_r2188(game, read, kOutput_r2188), read.digits);  // assign
        }
    }
    if (!good) {
        const Ptr<u32> flags = slot_r2188(game, read, kState_r2188);
        *flags |= 4u;  // failbit
    }

    u32 next = read.next;
    u32 seen = kNoCharacter_r2188;
    if (read.buffer != 0u) {
        fill_r2188(game.rt, game.ctx, read.buffer, next);
        seen = next;
    }
    u32 end_next = read.end_next;
    fill_r2188(game.rt, game.ctx, read.end_buffer, end_next);
    if (at_end_r2188(seen, read.end_buffer, end_next)) {
        const Ptr<Object_08C637BC_state_word> state_word = slot_r2188(game, read, kState_r2188);
        const u32 flags = state_word->flags | 2u;  // eofbit
        state_word->flags = flags;
    }

    put(game, frame.at(0x0Cu), read.buffer);
    put(game, frame.at(0x10u), next);
    release_string_data_3(game, read.digits);
    release_string_data_3(game, read.groups);
    return pair(word(game, frame.at(0x0Cu)), word(game, frame.at(0x10u)));
}

} // namespace gt::game
