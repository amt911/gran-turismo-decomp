// Structured rewrites of functions from 08B5C3F0 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/functions/08B3.hpp"
#include "gt/functions/08B5.hpp"
#include "gt/functions/08B6.hpp"
#include "gt/functions/08B7.hpp"
#include "gt/game/typed.hpp"
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {

using namespace structured;

// Copies the shared pointer word at `source` into `destination` and takes a reference on it (0x08B6085C(value, 1)).
GT_FUNCTION(0x08B5C3F0u, func_08B5C3F0, Word, (Game &game, u32 destination, u32 source)) {
    Frame frame(game, 0x10u);
    const u32 value = word(game, source);
    put(game, destination, value);
    return func_08B6085C(game, value, 1u);
}

// Copies the shared pointer word at `source` into `destination` and takes a reference on it (0x08B6085C(value, 1)).
GT_FUNCTION(0x08B5C450u, func_08B5C450, Word, (Game &game, u32 destination, u32 source)) {
    Frame frame(game, 0x10u);
    const u32 value = word(game, source);
    put(game, destination, value);
    return func_08B6085C(game, value, 1u);
}

// Copy constructor of a table (self, source, field_0): two arrays of `count` shared pointers (source +4 and +0xC), each
// non-null entry retained, then a block of up to six strings (source +0x10) duplicated until the first null one.
GT_FUNCTION(0x08B5CE18u, func_08B5CE18, Word, (Game &game, u32 self, u32 source, u32 field_0)) {
    u32 result = 0u;
    Frame frame(game, 0x20u);
    u32 count = word(game, source + 8u);
    put(game, self, field_0);
    put(game, self + 4u, 0u);
    put(game, self + 8u, count);
    put(game, self + 0xCu, 0u);
    put(game, self + 0x10u, 0u);
    for (const u32 array_offset : {4u, 0xCu}) {
        const u32 array = static_cast<u32>(func_08B6461C(game, count * 4u));
        count = word(game, self + 8u);
        put(game, self + array_offset, array);
        if (count == 0u) continue;
        u32 index = 0u;
        do {
            const u32 entry = word(game, word(game, source + array_offset) + index * 4u);
            put(game, word(game, self + array_offset) + index * 4u, entry);
            if (entry != 0u) {
                func_08B6085C(game, entry + 4u, 1u);
                count = word(game, self + 8u);
            }
            ++index;
        } while (index < count);
    }
    const u32 block = static_cast<u32>(func_08B6461C(game, 0x18u)); result = block;
    put(game, self + 0x10u, block);
    for (u32 offset = 0u; offset != 0x18u; offset += 4u) put(game, block + offset, 0u);
    for (u32 offset = 0u; offset != 0x18u; offset += 4u) {
        const u32 slot = word(game, source + 0x10u) + offset;
        const u32 text = word(game, slot);
        if (text == 0u) return slot;
        // a1 still holds the zeroing loop's bound on the first round.
        const u32 length = offset == 0u ? gt_libc_strlen(game, text) : gt_libc_strlen(game, text);
        const u32 size = length + 1u;
        const u32 destination = word(game, self + 0x10u) + offset;
        put(game, destination, static_cast<u32>(func_08B6461C(game, size)));
        const u32 to_slot = word(game, self + 0x10u) + offset;
        const u32 from = word(game, word(game, source + 0x10u) + offset);
        result = gt_libc_memcpy(game, word(game, to_slot), from, size);
    }
    return result;
}

// Releases the reference in `handle`: when 0x08B60804(*handle, -1) answers 1 and the target is not null, it is destroyed
// (0x08B5CC1C) and freed (tail call to 0x08B64654).
GT_FUNCTION(0x08B5D34Cu, func_08B5D34C, Void, (Game &game, u32 handle)) {
    u32 target;
    {
        Frame frame(game, 0x10u);
        target = word(game, handle);
        if (func_08B60804(game, target, 0xFFFFFFFFu) != 1u || target == 0u) return;
        func_08B5CC1C(game, target);
    }
    func_08B64654(game, target);
}

// Tail call of 0x08B601D0(1, 0xFFFF).
GT_FUNCTION(0x08B6055Cu, func_08B6055C, Word, (Game &game)) {
    return func_08B601D0(game, 1u, 0xFFFFu);
}

// Copies the input stream buffer to the output stream buffer until end of input, a short write or a refused character.
// Returns the number of characters copied.
GT_FUNCTION(0x08B6065Cu, func_08B6065C, Word, (Game &game, u32 input, u32 output)) {
    constexpr u32 kEof = 0xFFFFFFFFu;
    Frame frame(game, 0x20u);
    u32 copied = 0u;
    u32 current;
    if (word(game, input + 8u) < word(game, input + 0xCu)) {
        current = u8_at(game, word(game, input + 8u));
    } else {
        current = call_virtual(game, input, 0x24u, {input}).v0;
    }
    while (current != kEof) {
        const u32 end = word(game, input + 0xCu);
        const u32 next = word(game, input + 8u);
        const u32 available = end - next;
        if (available >= 2u) {
            const u32 written = call_virtual(game, output, 0x30u, {output, next, available}).v0;
            put(game, input + 8u, word(game, input + 8u) + written);
            copied += written;
            if (written < available) break;
            current = call_virtual(game, input, 0x24u, {input}).v0;
            continue;
        }
        u32 stored;
        const u32 position = word(game, output + 0x14u);
        if (position < word(game, output + 0x18u)) {
            put8(game, position, current);
            stored = current & 0xFFu;
            put(game, output + 0x14u, word(game, output + 0x14u) + 1u);
        } else {
            stored = call_virtual(game, output, 0x34u, {output, current & 0xFFu}).v0;
        }
        if (stored == kEof) break;
        const u32 taken_from = word(game, input + 8u);
        const bool buffered = taken_from < word(game, input + 0xCu);
        ++copied;
        u32 consumed;
        if (buffered) {
            consumed = u8_at(game, taken_from);
            put(game, input + 8u, taken_from + 1u);
        } else {
            consumed = call_virtual(game, input, 0x28u, {input, stored}).v0;
        }
        if (consumed == kEof) break;
        const u32 following = word(game, input + 8u);
        if (following < word(game, input + 0xCu)) {
            current = u8_at(game, following);
        } else {
            current = call_virtual(game, input, 0x24u, {input, 0xFFFFFFFFu}).v0;
        }
    }
    return copied;
}

// Calls 0x08B7BB64(a1, a2) and reduces its signed result to (result >> 30) | (result != 0).
GT_FUNCTION(0x08B60864u, func_08B60864, Word, (Game &game, u32, u32 a1, u32 a2)) {
    Frame frame(game, 0x10u);
    const u32 result = func_08B7BB64(game, a1, a2);
    return static_cast<u32>(signed_of(result) >> 30) | (result != 0u ? 1u : 0u);
}

// Creates the object at self +8 when missing (0x68 bytes, vtable 0x08CDBAD8), then fills it with its default separators,
// names and the two character tables. Returns 0x08CB5988.
GT_FUNCTION(0x08B60DB8u, func_08B60DB8, Word, (Game &game, u32 self)) {
    Frame frame(game, 0x10u);
    u32 object = word(game, self + 8u);
    if (object == 0u) {
        object = static_cast<u32>(func_08B62344(game, 0x68u));
        put8(game, object + 0x24u, 0u);
        put8(game, object + 0x25u, 0u);
        put(game, object, 0x08CDBAD8u);
        put(game, object + 4u, 0u);
        put(game, object + 8u, 0u);
        put(game, object + 0xCu, 0u);
        put8(game, object + 0x10u, 0u);
        put(game, object + 0x14u, 0u);
        put(game, object + 0x18u, 0u);
        put(game, object + 0x1Cu, 0u);
        put(game, object + 0x20u, 0u);
        put8(game, object + 0x64u, 0u);
        put(game, self + 8u, object);
    }
    put8(game, object + 0x24u, 0x2Eu);
    const u32 stored = word(game, self + 8u);
    put(game, object + 8u, 0x08C95DFCu);
    put8(game, stored + 0x25u, 0x2Cu);
    put(game, object + 0xCu, 0u);
    put8(game, object + 0x10u, 0u);
    for (u32 i = 0u; i != 0x24u; ++i) {
        const u32 from = word(game, 0x08CE0E10u) + i;
        const u32 target = word(game, self + 8u);
        put8(game, target + 0x26u + i, u8_at(game, from));
    }
    for (u32 i = 0u; i != 0x1Au; ++i) {
        const u32 from = word(game, 0x08CE0E14u) + i;
        const u32 target = word(game, self + 8u);
        put8(game, target + 0x4Au + i, u8_at(game, from));
    }
    const u32 filled = word(game, self + 8u);
    put(game, filled + 0x14u, 0x08CB5980u);
    put(game, filled + 0x20u, 5u);
    put(game, filled + 0x18u, 4u);
    put(game, filled + 0x1Cu, 0x08CB5988u);
    return 0x08CB5988u;
}

// (state, value): when 0x08B61534(state) is idle and value is set, waits on 0x08B61974(state) (retrying while the error word
// of 0x08B77D40 reads 4) and publishes value at state +0 with a zero byte at +4. Returns state on success, else 0.
GT_FUNCTION(0x08B6197Cu, func_08B6197C, Word, (Game &game, u32 state, u32 value)) {
    Frame frame(game, 0x10u);
    if (func_08B61534(game, state) != 0u || value == 0u) {
        return 0u;
    }
    const u32 error = func_08B77D40(game);
    put(game, error, 0u);
    while (func_08B61974(game, state) != 0u) {
        if (word(game, func_08B77D40(game)) != 4u) {
            return 0u;
        }
    }
    put(game, state, value);
    put8(game, state + 4u, 0u);
    return state;
}

} // namespace gt::game
