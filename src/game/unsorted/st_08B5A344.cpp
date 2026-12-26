// Structured rewrites of functions from 08B5A344 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/functions/08B3.hpp"
#include "gt/functions/08B5.hpp"
#include "gt/functions/08B6.hpp"
#include "gt/functions/08B7.hpp"
#include "gt/functions/08B8.hpp"
#include "gt/game/typed.hpp"
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {

using namespace structured;

// Initialises the display state block at 0x08D6CE00: clears it, fills its settings and a 12-word command table,
// starts the display through the 0x08C7Axxx calls and sets up two buffers. No arguments.
GT_FUNCTION(0x08B5A344u, func_08B5A344, Void, (Game &game)) {
    constexpr u32 state = 0x08D6CE00u;
    constexpr u32 command_table = 0x08D6D048u;
    Frame frame(game, 0x20u);
    put8(game, 0x08D6E0F0u, 1u);
    call_address(game, 0x08C7A9B0u, {0u, 0x4000u});
    gt_libc_memset(game, state, 0u, 0x12F0u);

    const float scale = float_at(game, 0x08CB620Cu);
    put(game, state + 0x70u, 0x20u);
    put(game, state + 0xC0u, 4u);
    put_float(game, state + 0x13Cu, scale);
    put(game, state + 0x78u, 2u);
    put(game, state + 0xF8u, 1u);
    put(game, state + 0xFCu, 0u);
    put(game, state + 0x64u, 0u);
    put_float(game, state + 0xC4u, scale);
    put(game, state + 0x138u, 0u);
    put(game, state + 0x74u, 0u);
    for (u32 command = 0xC0u; command != 0xCCu; ++command) put(game, command_table + (command - 0xC0u) * 4u, command << 24);

    put8(game, state + 0x25Du, 0xFFu);
    put8(game, state + 0x255u, 1u);
    put(game, state + 0x278u, 0u);
    put(game, state + 0x27Cu, 0u);
    put(game, state + 0x12E0u, 0u);
    put(game, state + 0x12E4u, 0u);
    call_address(game, 0x08C7AC00u, {0u, 0x1E0u, 0x110u});
    call_address(game, 0x08C7AC40u, {0x08C95980u, 0u, 0xFFFFFFFFu, 0u});
    const u32 field_2C = call_address(game, 0x08C7AC30u, {}).v0;
    put(game, state + 0x2Cu, field_2C);
    const u32 field_28 = call_address(game, 0x08C7AC50u, {}).v0;
    put(game, state + 0x28u, field_28);
    put(game, state + 0x4Cu, 1u);
    call_address(game, 0x08C7AAB0u, {state, 0x08CB5774u, 0x300u, 0u, 0u});
    put(game, state + 0x20u, 0u);
    put(game, state + 0x24u, 0u);
    func_08B84B5C(game, 0u, 0x08B5A330u, state);

    // Two (function, argument) pairs on the stack.
    put(game, frame.at(0x8u), 0x08B5A314u);
    put(game, frame.at(0x4u), state);
    put(game, frame.at(0xCu), state);
    put(game, frame.at(0x0u), 0x08B5A2F8u);
    const u32 field_30 = call_address(game, 0x08C7AC38u, {frame.at(0x0u)}).v0;
    put(game, state + 0x30u, field_30);
    func_08B56B70(game, 0x08D6D0E0u);

    const s32 bytes = s32_at(game, state + 0x2Cu);
    const u32 base = word(game, state + 0x28u);
    func_08B59C90(game, 0x08D6DE70u, base, static_cast<u32>(bytes / 0x2000 - 1));
}

// Builds the object (a0) from the source (a1) with value a2 at +0: copies two arrays of `count` references (retaining each
// non-null one) and duplicates up to six strings, stopping at the first null one.
GT_FUNCTION(0x08B5CFFCu, func_08B5CFFC, Word, (Game &game, u32 object, u32 source, u32 value)) {
    u32 result = 0u;
    Frame frame(game, 0x20u);
    const Saved callers(game.rt, game.ctx, frame, {{16u, 0x0u}, {17u, 0x4u}, {18u, 0x8u}, {19u, 0xCu}, {20u, 0x10u}, {21u, 0x14u}, {31u, 0x18u}});
    u32 count = word(game, source + 8u);
    put(game, object, value);
    put(game, object + 4u, 0u);
    put(game, object + 8u, count);
    put(game, object + 0xCu, 0u);
    put(game, object + 0x10u, 0u);
    const u32 first_array = static_cast<u32>(func_08B6461C(game, count * 4u));
    count = word(game, object + 8u);
    put(game, object + 4u, first_array);
    if (count != 0u) {
        u32 index = 0u;
        do {
            const u32 element = word(game, word(game, source + 4u) + index * 4u);
            put(game, word(game, object + 4u) + index * 4u, element);
            if (element != 0u) {
                func_08B6085C(game, element + 4u, 1u);
                count = word(game, object + 8u);
            }
            ++index;
        } while (index < count);
    }

    const u32 second_array = static_cast<u32>(func_08B6461C(game, count * 4u));
    count = word(game, object + 8u);
    put(game, object + 0xCu, second_array);
    if (count != 0u) {
        u32 index = 0u;
        do {
            const u32 element = word(game, word(game, source + 0xCu) + index * 4u);
            put(game, word(game, object + 0xCu) + index * 4u, element);
            if (element != 0u) {
                func_08B6085C(game, element + 4u, 1u);
                count = word(game, object + 8u);
            }
            ++index;
        } while (index < count);
    }

    const u32 strings = static_cast<u32>(func_08B6461C(game, 0x18u)); result = strings;
    put(game, object + 0x10u, strings);
    for (u32 offset = 0u; offset != 0x18u; offset += 4u) put(game, strings + offset, 0u);

    for (u32 offset = 0u; offset != 0x18u; offset += 4u) {
        const u32 entry = word(game, source + 0x10u) + offset;
        const u32 text = word(game, entry);
        if (text == 0u) {
            return entry;
        }
        const u32 size = gt_libc_strlen(game, text) + 1u;
        const u32 slot = word(game, object + 0x10u) + offset;
        const u32 copy = static_cast<u32>(func_08B6461C(game, size));
        const u32 copies = word(game, object + 0x10u);
        const u32 texts = word(game, source + 0x10u);
        put(game, slot, copy);
        const u32 from = word(game, texts + offset);
        const u32 to = word(game, copies + offset);
        result = gt_libc_memcpy(game, to, from, size);
    }
    return result;
}

// Compares the text (a0, a1 = its length) backwards against the string at *a2 (length at string - 0xC): answers whether
// it matches, also checking the text byte after the compared part against the string's first byte.
GT_FUNCTION(0x08B60568u, func_08B60568, Word, (Game &game, u32 text, u32 a1, u32 a2)) {
    const u32 pattern = word(game, a2);
    const u32 text_last = a1 - 1u;
    u32 remaining = word(game, pattern - 0xCu) - 1u;
    Frame frame(game, 0x10u);
    const u32 count = text_last < remaining ? text_last : remaining;

    bool match = true;
    if (count != 0u) {
        u32 done = 0u;
        do {
            match = s8_at(game, pattern + remaining) == s8_at(game, text + done);
            ++done;
            --remaining;
        } while (done != count && match);
    }

    const s32 next = s8_at(game, text + count);
    if (remaining != 0u && match) {
        // The rest of the pattern must all be that byte.
        for (u32 step = 0u;; ++step) {
            match = s8_at(game, pattern + remaining - step) == next;
            if (step == remaining - 1u || !match) break;
        }
    }

    if (next <= 0) {
        return match ? 1u : 0u;
    }
    return match && next >= s8_at(game, pattern) ? 1u : 0u;
}

// Creates an object from a2 and, unless 0x08B61534 reports the slot (a0) busy, stores in it what 0x08B78750 makes of a1 and
// the object. Returns the slot (with its flag at +4 set) or 0.
GT_FUNCTION(0x08B615E0u, func_08B615E0, Word, (Game &game, u32 slot, u32 source, u32 key)) {
    Frame frame(game, 0x10u);
    const u32 object = func_08B613D8(game, key);
    if (object != 0u && func_08B61534(game, slot) == 0u) {
        const u32 handle = func_08B78750(game, source, object);
        put(game, slot, handle);
        if (handle != 0u) {
            put8(game, slot + 4u, 1u);
            return slot;
        }
    }
    return 0u;
}

// Closes the slot (a0): if its flag at +4 is set, repeats 0x08B77E28 on the handle while it fails with error 4. Clears the
// handle and returns the slot on success, 0 otherwise.
GT_FUNCTION(0x08B61674u, func_08B61674, Word, (Game &game, u32 slot)) {
    Frame frame(game, 0x10u);
    if (func_08B61534(game, slot) == 0u) {
        return 0u;
    }
    if (u8_at(game, slot + 4u) != 0u) {
        const u32 error = func_08B77D40(game);
        put(game, error, 0u);
        while (func_08B77E28(game, word(game, slot)) != 0u) {
            if (word(game, func_08B77D40(game)) != 4u) {
                put(game, slot, 0u);
                return 0u;
            }
        }
    }
    put(game, slot, 0u);
    return slot;
}

// Calls 0x08B7E894 on the handle of the object (a0) with a1 and a2, again while it returns -1 with error 4. Returns its result.
GT_FUNCTION(0x08B61718u, func_08B61718, Word, (Game &game, u32 object, u32 buffer, u32 size)) {
    Frame frame(game, 0x20u);
    u32 result;
    do {
        const u32 handle = func_08B61664(game, object);
        result = func_08B7E894(game, handle, buffer, size);
        if (result != 0xFFFFFFFFu) break;
    } while (word(game, func_08B77D40(game)) == 4u);
    return result;
}

// Parses the text (a0) into the 8-byte value at a1 under the locale at 0x08CB5B14; on failure sets bit 2 of the state word
// at a2. Does nothing if that bit is already set.
GT_FUNCTION(0x08B61A80u, func_08B61A80, Void, (Game &game, u32 text, u32 out, u32 state)) {
    Frame frame(game, 0x30u);
    const u32 failed = word(game, state) & 4u;
    if (failed != 0u) {
        return;
    }
    const u32 current_locale = func_08B79794(game, 0u, 0u);
    const u32 saved_locale = func_08B7BBF4(game, current_locale);
    func_08B79794(game, 0u, 0x08CB5B14u);
    const u32 error = func_08B77D40(game);
    put(game, error, 0u);
    const u32 matched = func_08B7B5D8(game, text, 0x08CB5B18u, frame.at(0x0u));

    if (matched != 0u && matched != 0xFFFFFFFFu && word(game, func_08B77D40(game)) != 0x22u) {
        const u32 low = word(game, frame.at(0x0u));
        const u32 high = word(game, frame.at(0x4u));
        put(game, out, low);
        put(game, out + 4u, high);
    } else {
        put(game, state, word(game, state) | 4u);
    }
    func_08B79794(game, 0u, saved_locale);
    gt_libc_free(game, saved_locale);
}

// Converts the text (a0) to a 64-bit value stored at a1, under the locale at 0x08CB5B14; if nothing was read or it is out of
// range, sets bit 2 of the state word at a2. Does nothing if that bit is already set.
GT_FUNCTION(0x08B61CDCu, func_08B61CDC, Void, (Game &game, u32 text, u32 out, u32 state)) {
    Frame frame(game, 0x30u);
    const u32 failed = word(game, state) & 4u;
    if (failed != 0u) {
        return;
    }
    const u32 current_locale = func_08B79794(game, 0u, 0u);
    const u32 saved_locale = func_08B7BBF4(game, current_locale);
    func_08B79794(game, 0u, 0x08CB5B14u);
    const u32 error = func_08B77D40(game);
    put(game, error, 0u);
    const u64 value = func_08B7DC1C(game, text, frame.at(0x0u));
    const u32 end = word(game, frame.at(0x0u));

    if (text != end && word(game, func_08B77D40(game)) != 0x22u) {
        put(game, out, static_cast<u32>(value));
        put(game, out + 4u, static_cast<u32>(value >> 32));
    } else {
        put(game, state, word(game, state) | 4u);
    }
    func_08B79794(game, 0u, saved_locale);
    gt_libc_free(game, saved_locale);
}

// Frees the block at a0: a block of the 512-byte pool at 0x08D6E1A0 has its bit cleared in the used mask with interrupts
// suspended; any other goes to free() from 0x50 bytes before.
GT_FUNCTION(0x08B61DF4u, func_08B61DF4, Void, (Game &game, u32 block)) {
    constexpr u32 pool_begin = 0x08D6E1A0u;
    constexpr u32 pool_end = 0x08D721A0u;
    constexpr u32 used_mask = 0x08D6E194u;
    {
        Frame frame(game, 0x10u);
        const Saved callers(game.rt, game.ctx, frame, {{16u, 0x0u}, {31u, 0x4u}});
        if (block >= pool_begin && block < pool_end) {
            const u32 offset = block - pool_begin;
            const u32 slot = offset >> 9;
            const u32 interrupts = call_address(game, 0x08C7A888u, {block, pool_begin}).v0;
            const u32 used = word(game, used_mask);
            put(game, used_mask, used & ~(1u << (slot & 31u)));
            put(game, 0x08D6E198u, interrupts);
            call_address(game, 0x08C7A8A8u, {interrupts, used});
            return;
        }
    }
    gt_libc_free(game, block - 0x50u);
}

// Asks the object (a0, virtual +0x18) about the handle at *a2 through a 16-byte record; if bits 1-2 of the record's flags
// are both set, stores the record's first word at a2 and returns 1, else 0.
GT_FUNCTION(0x08B62E34u, func_08B62E34, Word, (Game &game, u32 object, u32 mode, u32 handle)) {
    Frame frame(game, 0x20u);
    const u32 table = word(game, object);
    const u32 current = word(game, handle);
    put(game, frame.at(0x8u), 0x10u);
    const u32 method = word(game, table + 0x18u);
    put(game, frame.at(0x0u), 0u);
    put(game, frame.at(0x4u), 0u);
    put(game, frame.at(0xCu), 0u);
    call_pointer(game, method, {object, mode, current, frame.at(0x0u)});
    if ((word(game, frame.at(0x4u)) & 6u) != 6u) {
        return 0u;
    }
    put(game, handle, word(game, frame.at(0x0u)));
    return 1u;
}

} // namespace gt::game
