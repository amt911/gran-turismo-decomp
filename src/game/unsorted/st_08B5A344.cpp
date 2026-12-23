// Structured rewrites of functions from 08B5A344 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_08B5A344 {

using namespace gt::game::structured;

// Initialises the display state block at 0x08D6CE00: clears it, fills its settings and a 12-word command table,
// starts the display through the 0x08C7Axxx calls and sets up two buffers. No arguments.
void func_08B5A344(Runtime &rt, AllegrexContext &ctx) {
    constexpr u32 state = 0x08D6CE00u;
    constexpr u32 command_table = 0x08D6D048u;
    GuestFrame frame(ctx, 0x20u);
    put8(rt, 0x08D6E0F0u, 1u);
    call(rt, ctx, 0x08C7A9B0u, {0u, 0x4000u});
    call(rt, ctx, guest::memset, {state, 0u, 0x12F0u});

    const float scale = float_at(rt, 0x08CB620Cu);
    put(rt, state + 0x70u, 0x20u);
    put(rt, state + 0xC0u, 4u);
    put_float(rt, state + 0x13Cu, scale);
    put(rt, state + 0x78u, 2u);
    put(rt, state + 0xF8u, 1u);
    put(rt, state + 0xFCu, 0u);
    put(rt, state + 0x64u, 0u);
    put_float(rt, state + 0xC4u, scale);
    put(rt, state + 0x138u, 0u);
    put(rt, state + 0x74u, 0u);
    for (u32 command = 0xC0u; command != 0xCCu; ++command) put(rt, command_table + (command - 0xC0u) * 4u, command << 24);

    put8(rt, state + 0x25Du, 0xFFu);
    put8(rt, state + 0x255u, 1u);
    put(rt, state + 0x278u, 0u);
    put(rt, state + 0x27Cu, 0u);
    put(rt, state + 0x12E0u, 0u);
    put(rt, state + 0x12E4u, 0u);
    give(ctx, 1u);
    call(rt, ctx, 0x08C7AC00u, {0u, 0x1E0u, 0x110u});
    call(rt, ctx, 0x08C7AC40u, {0x08C95980u, 0u, 0xFFFFFFFFu, 0u});
    const u32 field_2C = call(rt, ctx, 0x08C7AC30u);
    put(rt, state + 0x2Cu, field_2C);
    const u32 field_28 = call(rt, ctx, 0x08C7AC50u);
    put(rt, state + 0x28u, field_28);
    put(rt, state + 0x4Cu, 1u);
    give(ctx, 1u);
    call(rt, ctx, 0x08C7AAB0u, {state, 0x08CB5774u, 0x300u, 0u, 0u});
    put(rt, state + 0x20u, 0u);
    put(rt, state + 0x24u, 0u);
    call(rt, ctx, 0x08B84B5Cu, {0u, 0x08B5A330u, state});

    // Two (function, argument) pairs on the stack.
    put(rt, frame.at(0x8u), 0x08B5A314u);
    put(rt, frame.at(0x4u), state);
    put(rt, frame.at(0xCu), state);
    put(rt, frame.at(0x0u), 0x08B5A2F8u);
    give(ctx, 0x08B5A2F8u);
    const u32 field_30 = call(rt, ctx, 0x08C7AC38u, {frame.at(0x0u)});
    put(rt, state + 0x30u, field_30);
    call(rt, ctx, 0x08B56B70u, {0x08D6D0E0u});

    const s32 bytes = s32_at(rt, state + 0x2Cu);
    const u32 base = word(rt, state + 0x28u);
    give(ctx, bytes < 0 ? 1u : 0u);
    call(rt, ctx, 0x08B59C90u, {0x08D6DE70u, base, static_cast<u32>(bytes / 0x2000 - 1)});
}

// Builds the object (a0) from the source (a1) with value a2 at +0: copies two arrays of `count` references (retaining each
// non-null one) and duplicates up to six strings, stopping at the first null one.
void func_08B5CFFC(Runtime &rt, AllegrexContext &ctx) {
    const u32 object = argument(ctx, 0);
    const u32 source = argument(ctx, 1);
    const u32 value = argument(ctx, 2);
    GuestFrame frame(ctx, 0x20u);
    const Saved callers(rt, ctx, frame, {{16u, 0x0u}, {17u, 0x4u}, {18u, 0x8u}, {19u, 0xCu}, {20u, 0x10u}, {21u, 0x14u}, {31u, 0x18u}});
    u32 count = word(rt, source + 8u);
    put(rt, object, value);
    put(rt, object + 4u, 0u);
    put(rt, object + 8u, count);
    put(rt, object + 0xCu, 0u);
    put(rt, object + 0x10u, 0u);
    const u32 first_array = call(rt, ctx, 0x08B6461Cu, {count * 4u, count, value});
    count = word(rt, object + 8u);
    put(rt, object + 4u, first_array);
    if (count != 0u) {
        u32 index = 0u;
        do {
            const u32 element = word(rt, word(rt, source + 4u) + index * 4u);
            put(rt, word(rt, object + 4u) + index * 4u, element);
            if (element != 0u) {
                call(rt, ctx, 0x08B6085Cu, {element + 4u, 1u});
                count = word(rt, object + 8u);
            }
            ++index;
        } while (index < count);
    }

    const u32 second_array = call(rt, ctx, 0x08B6461Cu, {count * 4u, count});
    count = word(rt, object + 8u);
    put(rt, object + 0xCu, second_array);
    if (count != 0u) {
        u32 index = 0u;
        do {
            const u32 element = word(rt, word(rt, source + 0xCu) + index * 4u);
            put(rt, word(rt, object + 0xCu) + index * 4u, element);
            if (element != 0u) {
                call(rt, ctx, 0x08B6085Cu, {element + 4u, 1u});
                count = word(rt, object + 8u);
            }
            ++index;
        } while (index < count);
    }

    const u32 strings = call(rt, ctx, 0x08B6461Cu, {0x18u, count});
    put(rt, object + 0x10u, strings);
    for (u32 offset = 0u; offset != 0x18u; offset += 4u) put(rt, strings + offset, 0u);

    for (u32 offset = 0u; offset != 0x18u; offset += 4u) {
        const u32 entry = word(rt, source + 0x10u) + offset;
        const u32 text = word(rt, entry);
        if (text == 0u) {
            give(ctx, entry);
            return;
        }
        const u32 size = call(rt, ctx, guest::strlen, {text}) + 1u;
        const u32 slot = word(rt, object + 0x10u) + offset;
        const u32 copy = call(rt, ctx, 0x08B6461Cu, {size});
        const u32 copies = word(rt, object + 0x10u);
        const u32 texts = word(rt, source + 0x10u);
        put(rt, slot, copy);
        const u32 from = word(rt, texts + offset);
        const u32 to = word(rt, copies + offset);
        call(rt, ctx, guest::memcpy, {to, from, size});
    }
}

// Compares the text (a0, a1 = its length) backwards against the string at *a2 (length at string - 0xC): answers whether
// it matches, also checking the text byte after the compared part against the string's first byte.
void func_08B60568(Runtime &rt, AllegrexContext &ctx) {
    const u32 text = argument(ctx, 0);
    const u32 pattern = word(rt, argument(ctx, 2));
    const u32 text_last = argument(ctx, 1) - 1u;
    u32 remaining = word(rt, pattern - 0xCu) - 1u;
    GuestFrame frame(ctx, 0x10u);
    const u32 count = text_last < remaining ? text_last : remaining;

    bool match = true;
    if (count != 0u) {
        u32 done = 0u;
        do {
            match = s8_at(rt, pattern + remaining) == s8_at(rt, text + done);
            ++done;
            --remaining;
        } while (done != count && match);
    }

    const s32 next = s8_at(rt, text + count);
    if (remaining != 0u && match) {
        // The rest of the pattern must all be that byte.
        for (u32 step = 0u;; ++step) {
            match = s8_at(rt, pattern + remaining - step) == next;
            if (step == remaining - 1u || !match) break;
        }
    }

    if (next <= 0) {
        give(ctx, match ? 1u : 0u);
        return;
    }
    give(ctx, match && next >= s8_at(rt, pattern) ? 1u : 0u);
}

// Creates an object from a2 and, unless 0x08B61534 reports the slot (a0) busy, stores in it what 0x08B78750 makes of a1 and
// the object. Returns the slot (with its flag at +4 set) or 0.
void func_08B615E0(Runtime &rt, AllegrexContext &ctx) {
    const u32 slot = argument(ctx, 0);
    const u32 source = argument(ctx, 1);
    const u32 key = argument(ctx, 2);
    GuestFrame frame(ctx, 0x10u);
    const u32 object = call(rt, ctx, 0x08B613D8u, {key, source, key});
    if (object != 0u && call(rt, ctx, 0x08B61534u, {slot}) == 0u) {
        const u32 handle = call(rt, ctx, 0x08B78750u, {source, object});
        put(rt, slot, handle);
        if (handle != 0u) {
            put8(rt, slot + 4u, 1u);
            give(ctx, slot);
            return;
        }
    }
    give(ctx, 0u);
}

// Closes the slot (a0): if its flag at +4 is set, repeats 0x08B77E28 on the handle while it fails with error 4. Clears the
// handle and returns the slot on success, 0 otherwise.
void func_08B61674(Runtime &rt, AllegrexContext &ctx) {
    const u32 slot = argument(ctx, 0);
    GuestFrame frame(ctx, 0x10u);
    if (call(rt, ctx, 0x08B61534u, {slot}) == 0u) {
        give(ctx, 0u);
        return;
    }
    if (u8_at(rt, slot + 4u) != 0u) {
        const u32 error = call(rt, ctx, 0x08B77D40u);
        put(rt, error, 0u);
        while (call(rt, ctx, 0x08B77E28u, {word(rt, slot)}) != 0u) {
            if (word(rt, call(rt, ctx, 0x08B77D40u)) != 4u) {
                put(rt, slot, 0u);
                give(ctx, 0u);
                return;
            }
        }
    }
    put(rt, slot, 0u);
    give(ctx, slot);
}

// Calls 0x08B7E894 on the handle of the object (a0) with a1 and a2, again while it returns -1 with error 4. Returns its result.
void func_08B61718(Runtime &rt, AllegrexContext &ctx) {
    const u32 object = argument(ctx, 0);
    const u32 buffer = argument(ctx, 1);
    const u32 size = argument(ctx, 2);
    GuestFrame frame(ctx, 0x20u);
    u32 result;
    do {
        const u32 handle = call(rt, ctx, 0x08B61664u, {object});
        result = call(rt, ctx, 0x08B7E894u, {handle, buffer, size});
        if (result != 0xFFFFFFFFu) break;
    } while (word(rt, call(rt, ctx, 0x08B77D40u)) == 4u);
    give(ctx, result);
}

// Parses the text (a0) into the 8-byte value at a1 under the locale at 0x08CB5B14; on failure sets bit 2 of the state word
// at a2. Does nothing if that bit is already set.
void func_08B61A80(Runtime &rt, AllegrexContext &ctx) {
    const u32 text = argument(ctx, 0);
    const u32 out = argument(ctx, 1);
    const u32 state = argument(ctx, 2);
    GuestFrame frame(ctx, 0x30u);
    const u32 failed = word(rt, state) & 4u;
    if (failed != 0u) {
        give(ctx, failed);
        return;
    }
    const u32 current_locale = call(rt, ctx, 0x08B79794u, {0u, 0u});
    const u32 saved_locale = call(rt, ctx, 0x08B7BBF4u, {current_locale});
    call(rt, ctx, 0x08B79794u, {0u, 0x08CB5B14u});
    const u32 error = call(rt, ctx, 0x08B77D40u);
    put(rt, error, 0u);
    const u32 matched = call(rt, ctx, 0x08B7B5D8u, {text, 0x08CB5B18u, frame.at(0x0u)});

    if (matched != 0u && matched != 0xFFFFFFFFu && word(rt, call(rt, ctx, 0x08B77D40u)) != 0x22u) {
        const u32 low = word(rt, frame.at(0x0u));
        const u32 high = word(rt, frame.at(0x4u));
        put(rt, out, low);
        put(rt, out + 4u, high);
    } else {
        put(rt, state, word(rt, state) | 4u);
    }
    call(rt, ctx, 0x08B79794u, {0u, saved_locale});
    call(rt, ctx, guest::free, {saved_locale});
}

// Converts the text (a0) to a 64-bit value stored at a1, under the locale at 0x08CB5B14; if nothing was read or it is out of
// range, sets bit 2 of the state word at a2. Does nothing if that bit is already set.
void func_08B61CDC(Runtime &rt, AllegrexContext &ctx) {
    const u32 text = argument(ctx, 0);
    const u32 out = argument(ctx, 1);
    const u32 state = argument(ctx, 2);
    GuestFrame frame(ctx, 0x30u);
    const u32 failed = word(rt, state) & 4u;
    if (failed != 0u) {
        give(ctx, failed);
        return;
    }
    const u32 current_locale = call(rt, ctx, 0x08B79794u, {0u, 0u});
    const u32 saved_locale = call(rt, ctx, 0x08B7BBF4u, {current_locale});
    call(rt, ctx, 0x08B79794u, {0u, 0x08CB5B14u});
    const u32 error = call(rt, ctx, 0x08B77D40u);
    put(rt, error, 0u);
    const u64 value = call_wide(rt, ctx, 0x08B7DC1Cu, {text, frame.at(0x0u)});
    const u32 end = word(rt, frame.at(0x0u));

    if (text != end && word(rt, call(rt, ctx, 0x08B77D40u)) != 0x22u) {
        put(rt, out, static_cast<u32>(value));
        put(rt, out + 4u, static_cast<u32>(value >> 32));
    } else {
        put(rt, state, word(rt, state) | 4u);
    }
    call(rt, ctx, 0x08B79794u, {0u, saved_locale});
    call(rt, ctx, guest::free, {saved_locale});
}

// Frees the block at a0: a block of the 512-byte pool at 0x08D6E1A0 has its bit cleared in the used mask with interrupts
// suspended; any other goes to free() from 0x50 bytes before.
void func_08B61DF4(Runtime &rt, AllegrexContext &ctx) {
    constexpr u32 pool_begin = 0x08D6E1A0u;
    constexpr u32 pool_end = 0x08D721A0u;
    constexpr u32 used_mask = 0x08D6E194u;
    const u32 block = argument(ctx, 0);
    {
        GuestFrame frame(ctx, 0x10u);
        const Saved callers(rt, ctx, frame, {{16u, 0x0u}, {31u, 0x4u}});
        if (block >= pool_begin && block < pool_end) {
            const u32 offset = block - pool_begin;
            const u32 slot = offset >> 9;
            give(ctx, offset);
            const u32 interrupts = call(rt, ctx, 0x08C7A888u, {block, pool_begin});
            const u32 used = word(rt, used_mask);
            put(rt, used_mask, used & ~(1u << (slot & 31u)));
            put(rt, 0x08D6E198u, interrupts);
            call(rt, ctx, 0x08C7A8A8u, {interrupts, used});
            return;
        }
    }
    give(ctx, block < pool_begin ? 0x08D70000u : block - pool_begin);
    tail_call(ctx, guest::free, {block - 0x50u, pool_begin});
}

// Asks the object (a0, virtual +0x18) about the handle at *a2 through a 16-byte record; if bits 1-2 of the record's flags
// are both set, stores the record's first word at a2 and returns 1, else 0.
void func_08B62E34(Runtime &rt, AllegrexContext &ctx) {
    const u32 object = argument(ctx, 0);
    const u32 mode = argument(ctx, 1);
    const u32 handle = argument(ctx, 2);
    GuestFrame frame(ctx, 0x20u);
    const u32 table = word(rt, object);
    const u32 current = word(rt, handle);
    put(rt, frame.at(0x8u), 0x10u);
    const u32 method = word(rt, table + 0x18u);
    put(rt, frame.at(0x0u), 0u);
    put(rt, frame.at(0x4u), 0u);
    put(rt, frame.at(0xCu), 0u);
    call_pointer(rt, ctx, method, {object, mode, current, frame.at(0x0u)});
    if ((word(rt, frame.at(0x4u)) & 6u) != 6u) {
        give(ctx, 0u);
        return;
    }
    put(rt, handle, word(rt, frame.at(0x0u)));
    give(ctx, 1u);
}

} // namespace st_08B5A344
} // namespace gt::game

GT_DECOMP(0x08B5A344u, gt::game::st_08B5A344::func_08B5A344, gt::ReturnKind::Word);
GT_DECOMP(0x08B5CFFCu, gt::game::st_08B5A344::func_08B5CFFC, gt::ReturnKind::Word);
GT_DECOMP(0x08B60568u, gt::game::st_08B5A344::func_08B60568, gt::ReturnKind::Word);
GT_DECOMP(0x08B615E0u, gt::game::st_08B5A344::func_08B615E0, gt::ReturnKind::Word);
GT_DECOMP(0x08B61674u, gt::game::st_08B5A344::func_08B61674, gt::ReturnKind::Word);
GT_DECOMP(0x08B61718u, gt::game::st_08B5A344::func_08B61718, gt::ReturnKind::Word);
GT_DECOMP(0x08B61A80u, gt::game::st_08B5A344::func_08B61A80, gt::ReturnKind::Word);
GT_DECOMP(0x08B61CDCu, gt::game::st_08B5A344::func_08B61CDC, gt::ReturnKind::Word);
GT_DECOMP(0x08B61DF4u, gt::game::st_08B5A344::func_08B61DF4, gt::ReturnKind::Word);
GT_DECOMP(0x08B62E34u, gt::game::st_08B5A344::func_08B62E34, gt::ReturnKind::Word);
