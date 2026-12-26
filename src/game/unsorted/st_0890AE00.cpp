// Structured rewrites of functions from 0890AE00 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/functions/088D.hpp"
#include "gt/functions/0890.hpp"
#include "gt/functions/0891.hpp"
#include "gt/functions/0892.hpp"
#include "gt/functions/08AB.hpp"
#include "gt/functions/08B2.hpp"
#include "gt/functions/08B3.hpp"
#include "gt/functions/08B4.hpp"
#include "gt/functions/08B7.hpp"
#include "gt/functions/08BD.hpp"
#include "gt/game/typed.hpp"
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {

using namespace structured;

// Checks a stored checksum: 1 when the byte-swapped word at a0 equals the crc32 of the a2 (t0) bytes at a3, else 0.
GT_FUNCTION(0x0890AE00u, func_0890AE00, Word, (Game &game, u32 checksum, u32 a1, u32 a2, u32 data, u32 length)) {
    Frame frame(game, 0x10u);
    const u32 stored = word(game, checksum);
    const u32 seed = gt_game_crc32(game, 0u, a1, a2);
    const u32 crc = gt_game_crc32(game, seed, data, length);
    return __builtin_bswap32(stored) == crc ? 1u : 0u;
}

// When a0 is 1 and a1 is 0xFFFF, constructs (0x08BDABCC) and then registers (0x08BDA64C) the static object at 0x08CDD7E8.
GT_FUNCTION(0x0890B19Cu, func_0890B19C, Void, (Game &game, u32 mode, u32 priority)) {
    if (mode != 1u) {
        return;
    }
    if (priority != 0xFFFFu) {
        return;
    }
    const u32 block = 0x08CDD7E8u;
    const u32 member = block + 8u;
    {
        Frame frame(game, 0x10u);
        func_08BDABCC(game, block, member, 0u);
    }
    func_08BDA64C(game, block, member, block);
}

// Destructor-like cleanup of the object in a0: drops the shared block at +0x100, then releases the six (value, owner)
// pairs from +0x28 down to +0, calling the owner's virtual +0 with the value and clearing both words.
GT_FUNCTION(0x0890B62Cu, func_0890B62C, Void, (Game &game, u32 self)) {
    Frame frame(game, 0x10u);
    func_0890B3D0(game, self);
    release_block(game, word(game, self + 0x100u));
    for (u32 offset = 0x28u; offset != 0u; offset -= 8u) {
        const u32 pair = self + offset;
        const u32 owner = word(game, pair + 4u);
        if (owner != 0u) {
            call_virtual(game, owner, 0u, {owner, word(game, pair)});
            put(game, pair + 4u, 0u);
            put(game, pair, 0u);
        }
    }
    const u32 owner = word(game, self + 4u);
    if (owner != 0u) {
        call_virtual(game, owner, 0u, {owner, word(game, self)});
        put(game, self, 0u);
        put(game, self + 4u, 0u);
    }
}

// When the words at +0xB8 / +0xBC of the object in a1 are not both zero, stores at a0+8 what 0x08ABC388 answers for the
// key {object+0xC8, object+0xB8} in the table 0x08CA1784.
GT_FUNCTION(0x0890EF6Cu, func_0890EF6C, Word, (Game &game, u32 out, u32 object)) {
    u32 result = 0u;
    Frame frame(game, 0x20u);
    const u32 field_B8 = word(game, object + 0xB8u);
    const u32 either = field_B8 | word(game, object + 0xBCu);
    if (either == 0u) {
        return 0u;
    }
    const u32 field_C8 = word(game, object + 0xC8u);
    put(game, frame.at(4u), field_B8);
    put(game, frame.at(0u), field_C8);
    put(game, out + 8u, (result = func_08ABC388(game, 0x08CA1784u, frame.at(0u))));
    return result;
}

// Updates the state in a0 from the source object in a2 and pushes it to the target in a1: on a new source value (or a
// negative byte +0x28) resets the parameters at +8..+0x14, then hands the source's three vectors and +8 to the target.
GT_FUNCTION(0x0890FAD0u, func_0890FAD0, Void, (Game &game, u32 object, u32 target, u32 source, float f0)) {
    Frame frame(game, 0x40u);
    const u32 value = call_virtual(game, source, 0x24u, {source}, {f0}).v0;
    const s32 state = s8_at(game, object + 0x28u);
    const u32 previous = word(game, object + 0x80u);
    put(game, object + 0x80u, value);
    if (state < 0 || value != previous) {
        put8(game, object + 0x28u, 0u);
        put8(game, object + 0x29u, 0xFFu);
        const u32 kind = call_virtual(game, source, 0x60u, {source}).v0;
        if (kind != 4u) {
            put_float(game, object + 0x14u, 5.0f);
            put_float(game, object + 8u, float_of(0x3DCCCCCDu));
            put_float(game, object + 0x10u, 5.0f);
        }
        put_float(game, object + 0xCu, 1.0f);
        func_08AB8720(game, target);
    }
    call_virtual(game, source, 0x10u, {source, frame.at(0u)});
    func_08AB8A28(game, target, 0u, frame.at(0u));
    call_virtual(game, source, 0x14u, {source, frame.at(0xCu)});
    func_08AB8930(game, target, 0u, frame.at(0xCu));
    call_virtual(game, source, 0x18u, {source, frame.at(0u)});
    func_08AB8A04(game, target, 0u, frame.at(0u));
    func_08AB897C(game, target, 0u, 0u, float_at(game, object + 8u));
}

// Fetches the current node of the source in a3 (its first child if it has children), updates the state a0 / target a1
// from it (0x0890FAD0, f12 passed on), then sets the target's mode and two factors according to the node's kind.
GT_FUNCTION(0x0890FC28u, func_0890FC28, Void, (Game &game, u32 state, u32 target, u32, u32 source, float scale)) {
    float factor = 2.0f;
    float last = 10.0f;
    {
        Frame frame(game, 0x20u);
        u32 node = call_virtual(game, source, 0xCu, {source, 0u, 0u}).v0;
        if (node != 0u) {
            if (signed_of(call_virtual(game, node, 8u, {node}).v0) > 0) {
                node = call_virtual(game, node, 0xCu, {node, 0u}).v0;
            } else {
                node = 0u;
            }
        }
        func_0890FAD0(game, state, target, node, scale);
        call_virtual(game, node, 0x60u, {node});
        func_08AB8774(game);
        const u32 info = call_virtual(game, node, 0x74u, {node}).v0;
        if (call_virtual(game, info, 0x18u, {info}).v0 == 0u) {
            if (call_virtual(game, info, 0x1Cu, {info}).v0 != 0u) {
                factor = 1.5f;
            } else if (call_virtual(game, info, 0x20u, {info}).v0 != 0u) {
                factor = 1.5f;
            } else {
                factor = 1.0f;
                last = 30.0f;
            }
        }
        func_08AB8970(game, target, factor);
    }
    func_08AB8768(game, target, last);
}

// Pushes the 3-float sample slot of the history at a1 (count byte +0x1AC, capped at 0x80; 12-byte entries at +0x1B0) and
// writes to the vector a0 the average: sums the entries from the top down while shifting them up one. Returns a0.
GT_FUNCTION(0x08911594u, func_08911594, Void, (Game &game, u32 sum, u32 history)) {
    Frame frame(game, 0x20u);
    s32 top = static_cast<s32>(u8_at(game, history + 0x1ACu));
    s32 count = top + 1;
    u32 stored = static_cast<u32>(count) & 0xFFu;
    if (count >= 0x81) {
        count = 0x80;
        stored = 0x80u;
        top = 0x7F;
    }
    put8(game, history + 0x1ACu, stored);
    put(game, sum, 0u);
    put(game, sum + 4u, 0u);
    put(game, sum + 8u, 0u);
    for (s32 index = top; index >= 0; --index) {
        const u32 entry = history + 0x1B0u + static_cast<u32>(index) * 12u;
        func_08B4AA34(game, sum, sum, entry);
        if (index < 0x7F) {
            const u32 x = word(game, entry), y = word(game, entry + 4u), z = word(game, entry + 8u);
            put(game, entry + 0xCu, x);
            put(game, entry + 0x10u, y);
            put(game, entry + 0x14u, z);
        }
    }
    func_08B4A5E8(game, sum, 1.0f / static_cast<float>(count));
}

// Calls 0x08911D88(a0, a1, a2), then tail-calls virtual +8 of the object *a1 with (object, 0, a2) when there is one.
GT_FUNCTION(0x08911F48u, func_08911F48, Void, (Game &game, u32 a0, u32 holder, u32 extra)) {
    {
        Frame frame(game, 0x10u);
        func_08911D88(game, a0, holder);
    }
    const u32 object = word(game, holder);
    if (object == 0u) return;
    const u32 method = word(game, word(game, object) + 8u);
    call_address(game, method, {object, 0u, extra});
}

// Per-frame smoothing of the value of a0 under its lock (+0x38): reads the new target from the source (+4) into +0x10,
// moves +0x18 one step towards it when far enough, blends 8% of the remaining gap, then applies it (0x089167B4).
GT_FUNCTION(0x089167E8u, func_089167E8, Word, (Game &game, u32 object)) {
    const u32 lock = object + 0x38u;
    {
        Frame frame(game, 0x30u);
        if (word(game, object + 4u) == 0u) {
            return 0u;
        }
        if (u8_at(game, object + 8u) == 0u) {
            return 0u;
        }
        gt_libc_page_heap_heap_lock(game, lock);
        const float current = float_at(game, object + 0x10u);
        const float target = func_088D2BC8(game, word(game, object + 4u), current);
        const float previous = float_at(game, object + 0x18u);
        const u32 source = word(game, object + 4u);
        put_float(game, object + 0x10u, target);
        const float gap = std::fabs(target - previous);
        const float half_step = func_088D2C28(game, source) * 0.5f;
        if (half_step < gap) {
            const u32 again = word(game, object + 4u);
            const float goal = float_at(game, object + 0x10u);
            const float limit = func_088D2C28(game, again) * 0.5f;
            const bool below = goal < limit;
            const u32 third = word(game, object + 4u);
            const float base = float_at(game, object + 0x18u);
            const float step = func_088D2C28(game, third);
            put_float(game, object + 0x18u, below ? base - step : base + step);
        }
        const float value = float_at(game, object + 0x18u);
        const u64 wide_value = func_08B70F28(game, value);
        const u32 value_low = static_cast<u32>(wide_value), value_high = static_cast<u32>(wide_value >> 32);
        const float difference = float_at(game, object + 0x10u) - value;
        const u64 wide_difference = func_08B70F28(game, difference);
        // 0x3FB47AE147AE147B is the double 0.08
        const u64 scaled = func_08B71394(game, static_cast<u32>(wide_difference), static_cast<u32>(wide_difference >> 32), 0x47AE147Bu, 0x3FB47AE1u);
        const u64 sum = func_08B71328(game, value_low, value_high, static_cast<u32>(scaled), static_cast<u32>(scaled >> 32));
        const float result = func_08B71EC8(game, static_cast<u32>(sum), static_cast<u32>(sum >> 32));
        put_float(game, object + 0x18u, result);
        func_089167B4(game, object);
    }
    return static_cast<u32>(gt_libc_page_heap_heap_unlock(game, lock));
}

// Resets the object in a0: 0x0890B2F4 on its member at +4, then clears the byte +0x14 and the word +0x10.
GT_FUNCTION(0x08916A50u, func_08916A50, Void, (Game &game, u32 object)) {
    Frame frame(game, 0x10u);
    func_0890B2F4(game, object + 4u);
    put8(game, object + 0x14u, 0u);
    put(game, object + 0x10u, 0u);
}

// Forwards to 0x089280D8 with element a1 of the pointer array at a0+8 and the argument a2.
GT_FUNCTION(0x08917E30u, func_08917E30, Void, (Game &game, u32 table, u32 index, u32 a2)) {
    const u32 element = word(game, table + index * 4u + 8u);
    func_089280D8(game, element, a2);
}

// Forwards to 0x089272FC with element a1 of the pointer array at a0+8 and the argument a2.
GT_FUNCTION(0x08917E5Cu, func_08917E5C, Void, (Game &game, u32 table, u32 index, u32 a2)) {
    const u32 element = word(game, table + index * 4u + 8u);
    func_089272FC(game, element, a2);
}

} // namespace gt::game
