// Structured rewrites of functions from 08B10474 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/functions/08B0.hpp"
#include "gt/functions/08B1.hpp"
#include "gt/functions/08B2.hpp"
#include "gt/functions/08B3.hpp"
#include "gt/functions/08B6.hpp"
#include "gt/functions/08B7.hpp"
#include "gt/functions/08C4.hpp"
#include "gt/game/typed.hpp"
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {

using namespace structured;

// Object (a0) finishing: sets the flag byte at +0x9C, then runs 0x08B28C74 on +0x64, 0x08B2E224 on the pointer at +0x90 and 0x08B103EC on itself.
GT_FUNCTION(0x08B10474u, func_08B10474, Word, (Game &game, u32 object)) {
    {
        Frame frame(game, 0x10u);
        put8(game, object + 0x9Cu, 1u);
        func_08B28C74(game, object + 0x64u);
        func_08B2E224(game, word(game, object + 0x90u));
    }
    return func_08B103EC(game, object);
}

// Forwards to the virtual function at slot 0x88 of the object (a0), keeping a1 and a3, with a2 = 1 and t0 = t1 = 0.
GT_FUNCTION(0x08B104C4u, func_08B104C4, Word, (Game &game, u32 object, u32 a1, u32, u32 a3)) {
    const u32 method = word(game, word(game, object) + 0x88u);
    return call_pointer(game, method, {object, a1, 1u, a3, 0u, 0u}).v0;
}

// If 0x08B0DD88 accepts the inner object (first word of the holder at +0x5C of a0), hands it to the virtual +0x6C and three
// helpers, then ends with the inner object's virtual +0x24.
GT_FUNCTION(0x08B10D34u, func_08B10D34, Word, (Game &game, u32 object)) {
    u32 result = 0u;
    u32 inner = 0u;
    u32 last_method = 0u;
    {
        Frame frame(game, 0x10u);
        const u32 holder = word(game, object + 0x5Cu);
        inner = word(game, holder);
        if ((result = func_08B0DD88(game, inner)) == 0u) return result;
        const u32 methods = word(game, object);
        const u32 method = word(game, methods + 0x6Cu);
        low_word_before(game, methods);
        call_address(game, method, {object, inner});
        func_08B10CC4(game, object, inner);
        func_08B10A40(game, inner);
        func_08B0E31C(game, inner);
        const u32 inner_methods = word(game, inner);
        low_word_before(game, inner_methods);
        last_method = word(game, inner_methods + 0x24u);
    }
    return call_address(game, last_method, {inner}).v0;
}

// When the byte at 0x08D47494 is set: finds in the list at 0x08D4745C the first node whose item has a key (+0x10) above that of
// the object (a0), passes it with object + 4 to 0x08B1FC10, and ends with 0x08B34B24 on the table at 0x08D47468.
GT_FUNCTION(0x08B10E58u, func_08B10E58, Void, (Game &game, u32 object)) {
    constexpr u32 table = 0x08D47468u;
    constexpr u32 list = 0x08D4745Cu;
    {
        Frame frame(game, 0x10u);
        if (u8_at(game, 0x08D47494u) == 0u) return;
        func_08B34888(game, table);
        u32 node = word(game, list + 4u);
        const s32 key = s32_at(game, object + 0x10u);
        u32 compared = list;
        while (node != 0u) {
            compared = key < s32_at(game, word(game, node) + 0x10u) ? 1u : 0u;
            if (compared != 0u) break;
            node = word(game, node + 8u);
        }
        func_08B1FC10(game, list, node, object + 4u);
    }
    func_08B34B24(game, table);
}

// Constructor of the object at a0: vtable 0x08CD7CA8, the members at +4, +0x14, +0x40, +0x4C, +0x58 and +0x64 initialised,
// the words at +0x10 and +0x90..+0x98 and the byte at +0x9C cleared.
GT_FUNCTION(0x08B118A4u, func_08B118A4, Word, (Game &game, u32 object)) {
    u32 result = 0u;
    Frame frame(game, 0x10u);
    put(game, object, 0x08CD7CA8u);
    func_08C4C88C(game, object + 4u, object);
    put(game, object + 0x10u, 0u);
    func_08B28D34(game, object + 0x14u);
    func_08C4C82C(game, object + 0x40u);
    func_08C4C82C(game, object + 0x4Cu);
    func_08C4C82C(game, object + 0x58u);
    result = func_08B28D34(game, object + 0x64u);
    put8(game, object + 0x9Cu, 0u);
    put(game, object + 0x90u, 0u);
    put(game, object + 0x94u, 0u);
    put(game, object + 0x98u, 0u);
    return result;
}

// Destructor step of the object at a0: restores its two vtables (+0 and +0xA0), tears down the members at +0x280, +0x1E0,
// +0x1B8 and +0xA0 and ends with 0x08B11918 on the object.
GT_FUNCTION(0x08B11D7Cu, func_08B11D7C, Void, (Game &game, u32 object)) {
    {
        Frame frame(game, 0x10u);
        put(game, object, 0x08CD7D60u);
        put(game, object + 0xA0u, 0x08CD7E40u);
        func_08B2B910(game, object + 0x280u);
        func_08B28DC4(game, object + 0x1E0u);
        func_08B28DC4(game, object + 0x1B8u);
        func_08B0CEB4(game, object + 0xA0u);
    }
    func_08B11918(game, object);
}

// Deleting destructor of the object at a0: the same teardown as 0x08B11D7C followed by 0x08B64654 on the object.
GT_FUNCTION(0x08B11DD8u, func_08B11DD8, Void, (Game &game, u32 object)) {
    {
        Frame frame(game, 0x10u);
        put(game, object, 0x08CD7D60u);
        put(game, object + 0xA0u, 0x08CD7E40u);
        func_08B2B910(game, object + 0x280u);
        func_08B28DC4(game, object + 0x1E0u);
        func_08B28DC4(game, object + 0x1B8u);
        func_08B0CEB4(game, object + 0xA0u);
        func_08B11918(game, object);
    }
    func_08B64654(game, object);
}

// Copies the string of the object's (a0) virtual +0x9C result to the destination (a2) if it is shorter than the limit (a3);
// returns 1 if copied, else 0.
GT_FUNCTION(0x08B11EA0u, func_08B11EA0, Word, (Game &game, u32 object, u32 a1, u32 destination, u32 limit)) {
    Frame frame(game, 0x20u);
    u32 copied = 0u;
    const u32 holder = call_virtual(game, object, 0x9Cu, {object, a1}).v0;
    const u32 text = func_08B17A98(game, holder);
    if (gt_libc_strlen(game, text) < limit) {
        copied = 1u;
        func_08B7BB6C(game, destination, text);
    }
    func_08B17AA8(game, holder);
    return copied;
}

// Runs 0x08C7B200 on the object (a0), then ends with 0x08B2EE2C on its member at +0x4D8.
GT_FUNCTION(0x08B120E0u, func_08B120E0, Word, (Game &game, u32 object)) {
    {
        Frame frame(game, 0x10u);
        call_address(game, 0x08C7B200u, {object});
    }
    return func_08B2EE2C(game, object + 0x4D8u);
}

// Translates count (a2) bytes from source (a1) to destination (a0) through the byte table at 0x08C92BC0.
GT_FUNCTION(0x08B1222Cu, func_08B1222C, Void, (Game &game, u32 destination, u32 source, u32 count)) {
    constexpr u32 table = 0x08C92BC0u;
    for (u32 i = 0u; i != count; ++i) {
        const u32 translated = u8_at(game, table + u8_at(game, source + i));
        put8(game, destination + i, translated);
    }
}

// Reloads the state record at +0x10 of the holder (a1) for the object (a0): releases its handle (+0), advances its offset (+4)
// by the object's +0x254 if +0x10 is positive, and stores the new handle from 0x08B11F8C, marking +0x10 as -1.
GT_FUNCTION(0x08B1297Cu, func_08B1297C, Void, (Game &game, u32 object, u32 a1)) {
    Frame frame(game, 0x10u);
    const u32 state = word(game, a1 + 0x10u);
    const s32 old_handle = s32_at(game, state);
    if (old_handle >= 0) func_08B33A24(game, static_cast<u32>(old_handle));
    const s32 advance = s32_at(game, state + 0x10u);
    u32 offset = word(game, state + 4u);
    if (advance > 0) {
        const u32 step = word(game, object + 0x254u);
        offset += step;
        put(game, state + 4u, offset);
    }
    const u32 handle = func_08B11F8C(game, object, object + 0xACu, offset + word(game, state + 8u));
    put(game, state + 0x10u, 0xFFFFFFFFu);
    put(game, state, handle);
}

// Fills the 0x40-byte record (a0) from the status that 0x08C7A848 reads for the name (a1), keeps a2 and a3 in it and seals
// it with a byte-swapped table hash of its first 0x3C bytes. Returns 1, or 0 if the read failed.
GT_FUNCTION(0x08B136A8u, func_08B136A8, Word, (Game &game, u32 record, u32 name, u32 first_extra, u32 second_extra)) {
    Frame frame(game, 0x100u);
    const u32 status = frame.at(0u);
    const u32 request = frame.at(0x58u);
    const u32 buffer = frame.at(0x64u);
    put(game, request, buffer);
    put(game, request + 4u, 0x80u);
    put(game, request + 8u, 0u);
    put8(game, buffer, 0u);
    const u32 path = func_08B1262C(game, request);
    func_08B23A70(game, path, 0x08CB4BD4u);
    if (signed_of(call_address(game, 0x08C7A848u, {word(game, request), status}).v0) < 0) {
        return 0u;
    }
    gt_libc_memset(game, record, 0u, 0x40u);
    put(game, record + 0x20u, word(game, status + 8u));
    put(game, record, word(game, status + 0x10u));
    put(game, record + 4u, word(game, status + 0x14u));
    put(game, record + 0x24u, word(game, status + 0xCu));
    put(game, record + 8u, word(game, status + 0x18u));
    put(game, record + 0xCu, word(game, status + 0x1Cu));
    put(game, record + 0x10u, word(game, status + 0x30u));
    put(game, record + 0x14u, word(game, status + 0x34u));
    put(game, record + 0x18u, word(game, status + 0x38u));
    put(game, record + 0x1Cu, word(game, status + 0x3Cu));
    put(game, record + 0x28u, first_extra);
    put(game, record + 0x2Cu, second_extra);
    constexpr u32 hash_table = 0x08CD7EC8u;
    u32 hash = 0u;
    for (u32 i = 0u; i < 0x3Cu; ++i) hash = word(game, hash_table + (u8_at(game, record + i) ^ (hash >> 24)) * 4u) ^ (hash << 8);
    put(game, record + 0x3Cu, __builtin_bswap32(hash));
    return 1u;
}

} // namespace gt::game
