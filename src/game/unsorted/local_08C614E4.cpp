// Functions that share the helpers of this file.
#include "gt/game/stream_failure.hpp"
#include "gt/globals/08CE0.hpp"
#include "gt/globals/08D77.hpp"
#include "gt/types/shared.hpp"
#include "gt/functions/08B3.hpp"
#include "gt/functions/08B5.hpp"
#include "gt/functions/08B6.hpp"
#include "gt/functions/08B7.hpp"
#include "gt/functions/08C6.hpp"
#include "gt/functions/08C7.hpp"
#include "gt/game/typed.hpp"

namespace gt::game {

using namespace structured;

namespace {

// 0x08C6304C / 0x08C614E4 (a0 = the object, a1 = a pointer to the container whose word 0 holds {?, entries, count};
// the two members differ only in the name key, 0x08D77490 / 0x08D77494). The byte at +0x43 is set, the entry for the
// key is taken (an out-of-range or empty slot throws through 0x08B5A9FC) and the object is filled from it: the entry's
// vtable slot 0x10 answers a counted string, copied into a fresh 0x08B6461C buffer (length at +0x, buffer four bytes
// below it) for the members at +0xC/+8, +0x18/+0x14, +0x20/+0x1C and +0x28/+0x24, its bytes at +0x11 / +0x12 from
// slots 8 / 0xC, its word at +0x2C from slot 0x20, the words at +0x30 / +0x34 from slots 0x24 / 0x28; +0x10 is set
// from the first character of the string when there is one. Then the entry for the key 0x08D721D4 in the container is
// taken (0x08B64C80) and its cache at +0x1C / +0x1D drives one of three paths: a filled cache (byte 1) copies the
// 11-byte table 0x08CE0E18 holds into the object's +0x38; any other non-zero state calls the entry's virtual at
// 0x1C with (object, table, table + 0xB, object + 0x38); state 0 first builds the 0..0xFF identity table on the frame,
// hands it to that virtual, marks the state and memcmpares the table with the cache, marking a mismatch as state 2.
u32 locale_fill(Game &game, u32 self, u32 source, u32 key) {
    GT_FRAME(0x170u);
    const auto sp = [&](u32 offset) { return frame.at(offset); };

    put8(game, self + 0x43u, 1u);
    const u32 index = LocaleId_index_of(game, key);
    const u32 table = word(game, source);
    u32 entry = 0u;
    if (index < word(game, table + 8u)) entry = word(game, word(game, table + 4u) + index * 4u);
    if (entry == 0u) {
        return static_cast<u32>(func_08B5A9FC(game));
    }

    // The counted string's release: an "empty" record (0x08D77498) and one whose count the decrement keeps positive
    // are left alone; otherwise 0x08C74884 deletes the record (its second argument is the frame slot, unused).
    const auto release = [&](u32 slot, u32 frame_base) {
        const u32 data = word(game, slot);
        const u32 record = data - 0xCu;
        if (record == &g_empty_string_rep) return;
        if (static_cast<s32>(exchange_and_add(game, data - 4u, 0xFFFFFFFFu)) > 0) return;
        func_08C74884(game, record);
    };
    const auto ask = [&](u32 slot, u32 destination) {
        return call_virtual(game, entry, slot, {destination, entry}).v0;
    };
    // One counted string: the length at data-0xC goes to `length_field` (before the temporary's release), the bytes
    // into a fresh buffer of that length, and the buffer to `buffer_field` once the second temporary is released.
    const auto import_string = [&](u32 slot, u32 length_field, u32 buffer_field, u32 first, u32 second,
                                   u32 first_frame, u32 second_frame) {
        (void)ask(slot, sp(first));
        put(game, self + length_field, word(game, word(game, sp(first)) - 0xCu));
        release(sp(first), sp(first_frame));
        const u32 buffer = static_cast<u32>(operator_new_array(game, word(game, self + length_field)));
        (void)ask(slot, sp(second));
        const OnException leave([&] { structured::leave_characters(game, sp(second)); });
        func_08C742D8(game, sp(second), buffer, word(game, self + length_field), 0u);
        release(sp(second), sp(second_frame));
        put(game, self + buffer_field, buffer);
    };

    import_string(0x10u, 0xCu, 8u, 0x34u, 0x30u, 8u, 7u);
    if (word(game, self + 0xCu) != 0u) {
        // With a string present, its first character (a signed byte) decides the flag byte at +0x10.
        (void)ask(0x10u, sp(0x2Cu));
        const OnException leave([&] { structured::leave_characters(game, sp(0x2Cu)); });
        u32 data = word(game, sp(0x2Cu));
        if (static_cast<s32>(word(game, data - 4u)) >= 0) {
            mark_string_unshareable_2(game, sp(0x2Cu));
            data = word(game, sp(0x2Cu));
        }
        const bool positive = s8_at(game, data) > 0;
        put8(game, self + 0x10u, positive ? 1u : 0u);
        release(sp(0x2Cu), sp(6u));
    } else {
        put8(game, self + 0x10u, 0u);
    }

    put8(game, self + 0x11u, static_cast<u8>(call_virtual(game, entry, 8u, {entry}).v0));
    put8(game, self + 0x12u, static_cast<u8>(call_virtual(game, entry, 0xCu, {entry}).v0));
    put(game, self + 0x2Cu, call_virtual(game, entry, 0x20u, {entry}).v0);
    import_string(0x14u, 0x18u, 0x14u, 0x28u, 0x24u, 5u, 4u);
    import_string(0x18u, 0x20u, 0x1Cu, 0x20u, 0x1Cu, 3u, 2u);
    import_string(0x1Cu, 0x28u, 0x24u, 0x18u, 0x14u, 1u, 0u);
    const u32 upper = call_virtual(game, entry, 0x24u, {entry}).v0;
    put(game, sp(0x140u), upper);
    put(game, self + 0x30u, upper);
    put(game, sp(0x3Cu), upper);
    const u32 lower = call_virtual(game, entry, 0x28u, {entry}).v0;
    put(game, sp(0x140u), lower);
    put(game, self + 0x34u, lower);
    put(game, sp(0x38u), lower);

    // The second facet (key 0x08D721D4) and its cache state at +0x1C; the table its global at 0x08CE0E18 points to.
    const u32 global = g_money_punctuation;
    const u32 cache = get_entry_for_locale_id(game, source);
    const u32 state = static_cast<u32>(s8_at(game, cache + 0x1Cu));
    if (state == 1u) {
        return gt_libc_memcpy(game, self + 0x38u, global, 0xBu);
    }
    if (state != 0u) {
        return call_virtual(game, cache, 0x1Cu, {cache, global, global + 0xBu, self + 0x38u}).v0;
    }
    // State 0: the identity table 0..0xFF is built on the frame (the counter starts at the zero state byte).
    u32 value = 0u;
    while (value != 0x100u) {
        put8(game, sp(0x40u) + value, static_cast<u8>(value));
        ++value;
    }
    const u32 cached = cache + 0x1Du;
    call_virtual(game, cache, 0x1Cu, {cache, sp(0x40u), sp(0x140u), cached});
    put8(game, cache + 0x1Cu, 1u);
    // 0x08B36170 (the memcmp): the tool arg_reads lists t3, but the callee's first instruction copies t3 to t2 only to
    // compare the two with each other, so no value of t3 reaches its result (the batch-95 case of the workflow).
    if (gt_libc_memcmp(game, sp(0x40u), cached, 0x100u) != 0u) put8(game, cache + 0x1Cu, 2u);
    return call_virtual(game, cache, 0x1Cu, {cache, global, global + 0xBu, self + 0x38u}).v0;
}

} // namespace

GT_FUNCTION(0x08C614E4u, fill_from_locale, Word, (Game &game, Ptr<Object_08C58EBC> self, Ptr<Object_08B64C80> source)) {
    return locale_fill(game, self, source, &g_money_parse_facet);
}

} // namespace gt::game
