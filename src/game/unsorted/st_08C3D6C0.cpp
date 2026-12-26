// Structured rewrites of functions from 08C3D6C0 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/functions/08AF.hpp"
#include "gt/functions/08B1.hpp"
#include "gt/functions/08B3.hpp"
#include "gt/functions/08B5.hpp"
#include "gt/functions/08B8.hpp"
#include "gt/functions/08C3.hpp"
#include "gt/functions/08C4.hpp"
#include "gt/game/typed.hpp"
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_08C3D6C0 {

using namespace gt::game::structured;

namespace {

// The little-endian halfword at any address.
static u32 packed_half_670(Runtime &rt, u32 address) { return u8_at(rt, address) | u8_at(rt, address + 1u) << 8; }
static u32 signed_packed_half_670(Runtime &rt, u32 address) {
    return static_cast<u32>(static_cast<s32>(static_cast<s16>(packed_half_670(rt, address))));
}

} // namespace

} // namespace st_08C3D6C0
} // namespace gt::game

namespace gt::game {

using namespace structured;
using namespace st_08C3D6C0;

// Tail call of the virtual function +0x18 of `object` (passed as both arguments); nothing happens without an object.
static void call_method_18_670(Game &game, u32 object) {
    if (object == 0u) return;
    const u32 vtable = word(game, object);
    call_address(game, word(game, vtable + 0x18u), {object, object});
}

// Entry `index` (a2) of the 0x30-byte entries of the object in a0: if its handle at +0x18 is set and its check passes, runs
// `step`(object, a1, index, owner, &handle, t0) until it answers 0. The owner is a3, or the object's +0x68 when a3 is 0. v0 = 1 if run.
static u32 run_entry_670(Game &game, u32 object, u32 second, u32 index, u32 owner, u32 extra, u32 step) {
    Frame frame(game, 0x30u);
    if (index >= u16_at(game, object + 0x10u)) {
        return 0u;
    }
    const u32 entry = word(game, object + 0x30u) + index * 0x30u;
    const u32 handle = word(game, entry + 0x18u);
    put(game, frame.at(0u), handle);
    if (handle == 0u) {
        return 0u;
    }
    if (owner == 0u) owner = word(game, object + 0x68u);
    const u32 kind = u8_at(game, entry + 0x13u);
    if (kind != 0u) {
        const u32 flags = word(game, owner + 0x28u);
        if ((flags & 1u) == 0u) {
            const u32 value = word(game, entry + 0x14u);
            const u32 check = (flags & 2u) != 0u ? 0x08B542ACu : 0x08B543B4u;
            if (call_address(game, check, {kind, value}).v0 == 0u) {
                return 0u;
            }
        }
    }
    while (call_address(game, step, {object, second, index, owner, frame.at(0u), extra}).v0 != 0u) {
    }
    return 1u;
}

// Virtual call (+0x18) on the object in a1, if any.
GT_FUNCTION(0x08C3D6C0u, func_08C3D6C0, Void, (Game &game, u32, u32 object)) {
    call_method_18_670(game, object);
}

// Virtual call (+0x18) on the object in a1, if any.
GT_FUNCTION(0x08C3D878u, func_08C3D878, Void, (Game &game, u32, u32 object)) {
    call_method_18_670(game, object);
}

// Virtual call (+0x18) on the object in a1, if any.
GT_FUNCTION(0x08C3D9C8u, func_08C3D9C8, Void, (Game &game, u32, u32 object)) {
    call_method_18_670(game, object);
}

// Takes the first free slot of the pool in a0 (124-byte slots from +0xC) and links it at the head of the used list.
// Returns the slot, or 0 when no slot is free.
GT_FUNCTION(0x08C3DB68u, func_08C3DB68, Word, (Game &game, u32 pool)) {
    const s32 index = s16_at(game, pool + 4u);
    if (index < 0) {
        return 0u;
    }
    const u32 slot = pool + static_cast<u32>(index) * 124u + 0xCu;
    const u32 next_free = u16_at(game, slot + 8u);
    const u32 old_head = u16_at(game, pool + 2u);
    put16(game, pool + 4u, next_free);
    put16(game, slot + 4u, old_head);
    put16(game, slot + 8u, 0xFFFFu);
    put16(game, slot + 6u, 0xFFFFu);
    if (s16_at(game, pool) < 0) put16(game, pool, static_cast<u32>(index));
    const s32 head = s16_at(game, pool + 2u);
    if (head >= 0) put16(game, pool + static_cast<u32>(head) * 124u + 0x12u, static_cast<u32>(index));
    const u32 used = u16_at(game, pool + 8u);
    put16(game, pool + 2u, static_cast<u32>(index));
    put16(game, pool + 8u, used + 1u);
    return slot;
}

// Constructor of the object in a0: the base 0x08B1E334(object, a1, a2 byte), its own vtable, +0x14 = 0, then 0x08B1E1C0.
GT_FUNCTION(0x08C3DF3Cu, func_08C3DF3C, Void, (Game &game, u32 object, u32 a1, u32 a2)) {
    {
        Frame frame(game, 0x10u);
        func_08B1E334(game, object, a1, a2 & 0xFFu);
        put(game, object, 0x08CD1D88u);
        put(game, object + 0x14u, 0u);
    }
    func_08B1E1C0(game, object);
}

// Heap push over 8-byte (unsigned low, signed high) keys at a0: sifts the value t0:t1 up from hole a1, not above a2.
GT_FUNCTION(0x08C3E2A0u, func_08C3E2A0, Void, (Game &game, u32 first, s32 hole, s32 top, u32, u32 low, s32 high)) {
    s32 parent = signed_of(static_cast<u32>(hole) - 1u) / 2;
    while (top < hole) {
        const u32 from = first + static_cast<u32>(parent) * 8u;
        const s32 parent_high = s32_at(game, from + 4u);
        if (high >= parent_high && (parent_high != high || low >= word(game, from))) break;
        const u32 moved_high = word(game, from + 4u);
        const u32 moved_low = word(game, from);
        const u32 to = first + static_cast<u32>(hole) * 8u;
        put(game, to, moved_low);
        put(game, to + 4u, moved_high);
        hole = parent;
        parent = signed_of(static_cast<u32>(parent) - 1u) / 2;
    }
    const u32 slot = first + static_cast<u32>(hole) * 8u;
    put(game, slot, low);
    put(game, slot + 4u, static_cast<u32>(high));
}

// Destructor of the object in a0: sets its vtable, runs 0x08B8E4D0(+4, +8, scratch), frees +4 and leaves the base vtable.
GT_FUNCTION(0x08C3F7A8u, func_08C3F7A8, Word, (Game &game, u32 object)) {
    Frame frame(game, 0x20u);
    const u32 buffer = word(game, object + 4u);
    const u32 field_8 = word(game, object + 8u);
    put(game, object, 0x08CD70F8u);
    func_08B8E4D0(game, buffer, field_8);
    const u32 owned = word(game, object + 4u);
    if (owned != 0u) gt_libc_free(game, owned);
    put(game, object, 0x08CD7118u);
    return 0x08CD7118u;
}

// Runs 0x08C3FC14 over the a1 records of 8 bytes at a0, with a3 and a2 in a stack block. Returns its answer, or 0 when a0
// is null or the answer is the end of the records.
GT_FUNCTION(0x08C3FD78u, func_08C3FD78, Word, (Game &game, u32 first, u32 a1, u32 field_4, u32 field_0)) {
    u32 result = 0u;
    const u32 end = first + a1 * 8u;
    Frame frame(game, 0x20u);
    if (first == 0u) {
        return 0u;
    }
    put(game, frame.at(4u), field_4);
    put(game, frame.at(0u), field_0);
    if ((result = func_08C3FC14(game, first, end, frame.at(0u))) == end) return 0u;
    return result;
}

// Decodes one command of the byte stream whose cursor is at *t0: results go to the two words at a1, object a3 gives the case
// table (+0xC) and a provider (+4), t1 is a mode. Returns 0 at the end of the stream, else 1.
GT_FUNCTION(0x08C41D90u, func_08C41D90, Word, (Game &game, u32, u32 out, u32 context, u32 object, u32 cursor, u32 mode)) {
    Frame frame(game, 0x40u);
    const u32 start = word(game, cursor);
    const u32 table = word(game, object + 0xCu);
    const u32 opcode = u8_at(game, start);
    put(game, cursor, start + 1u);
    u32 result = 1u;
    // The end of a command with an index pair: the signed half at `pair` is a further jump past it.
    const auto skip_pair = [&](u32 pair) {
        put(game, cursor, pair);
        put(game, cursor, pair + 2u + signed_packed_half_670(game, pair));
    };
    switch (opcode) {
    case 0u:
        result = 0u;
        break;
    case 3u:
    case 59u: {
        const u32 value = u8_at(game, start + 1u);
        put(game, cursor, start + (opcode == 3u ? 2u : 3u));
        put(game, out + 4u, value);
        break;
    }
    case 4u:
    case 60u: {
        const u32 value = packed_half_670(game, start + 1u);
        put(game, cursor, start + (opcode == 4u ? 3u : 5u));
        put(game, out + 4u, value);
        break;
    }
    case 62u: {
        const u32 value = signed_packed_half_670(game, start + 1u);
        put(game, cursor, start + 3u);
        put(game, out, value);
        break;
    }
    case 71u:
        put(game, out, 0xFFFFFFFFu);
        break;
    case 11u:
        put(game, cursor, start + 4u + u8_at(game, start + 1u) * 12u);
        break;
    case 9u:
        put(game, cursor, start + 2u + u8_at(game, start + 1u));
        break;
    case 10u:
        put(game, cursor, start + 3u + signed_packed_half_670(game, start + 1u));
        break;
    case 8u: {  // three words of payload and a float key choose one of a list of index pairs
        u32 position = start + 1u;
        float ratio = 0.0f;
        if (u8_at(game, 0x08CE0A0Du) != 0u) {
            u32 payload = 0u;
            const u32 provider = word(game, object + 4u);
            if (provider != 0u) payload = call_virtual(game, provider, 0x14u, {provider, context}).v0;
            if (payload == 0u) {
                payload = frame.at(0u);
                for (u32 i = 0u; i < 3u; ++i) put(game, frame.at(i * 4u), unaligned_word(game, start + 1u + i * 4u));
            }
            const float key = float_of(unaligned_word(game, start + 0xDu));
            const float scale = func_08B5420C(game, payload, word(game, 0x08CE0A08u));
            position = word(game, cursor);
            ratio = psp_mul(key, scale) * 1000.0f;
        }
        position += 0x10u;
        put(game, cursor, position);
        const u32 provider = word(game, object + 4u);
        s32 index;
        if (provider != 0u) {
            index = signed_of(call_virtual(game, provider, 0x18u, {provider}, {ratio}).v0);
            position = word(game, cursor);
        } else {
            index = signed_of(func_08AF826C(game, ratio));
        }
        const s32 count = static_cast<s32>(u8_at(game, position));
        if (index >= count) index = count - 1;
        skip_pair(position + 1u + static_cast<u32>(index) * 2u);
        break;
    }
    case 5u: {  // the values 0x2710-0x2712 select a case by the game state
        const s32 value = signed_of(signed_packed_half_670(game, start + 1u));
        put(game, cursor, start + 3u);
        const s32 limit = static_cast<s32>(u8_at(game, start + 3u));
        put(game, cursor, start + 4u);
        s32 chosen = 0;
        if (value == 0x2710) {
            if (word(game, 0x08D472B0u) == 1u) {
                chosen = 1;
            } else if (mode == 5u) {
                chosen = 2;
            }
        } else if (value == 0x2711) {
            if (mode == 1u || mode == 4u) {
                chosen = 1;
            } else if (mode == 2u) {
                chosen = 2;
            }
        } else if (value == 0x2712) {
            if (word(game, 0x08D47268u) == 0u) {
                chosen = 1;
            } else if (word(game, 0x08D47264u) == 1u) {
                chosen = 2;
            }
        }
        if (chosen < limit) {
            skip_pair(start + 4u + static_cast<u32>(chosen) * 2u);
        } else {
            put(game, cursor, start + 4u + static_cast<u32>(limit) * 2u);
        }
        break;
    }
    case 54u: {  // the case table gives the case
        const u32 field = packed_half_670(game, start + 1u);
        put(game, cursor, start + 3u);
        const s32 chosen = s32_at(game, table + field * 4u);
        const s32 limit = static_cast<s32>(u8_at(game, start + 3u));
        put(game, cursor, start + 4u);
        if (chosen < limit && chosen >= 0) {
            skip_pair(start + 4u + static_cast<u32>(chosen) * 2u);
        } else {
            put(game, cursor, start + 4u + static_cast<u32>(limit) * 2u);
        }
        break;
    }
    case 16u:
    case 17u:
        put(game, cursor, start + 0x41u);
        break;
    case 18u:
    case 19u:
        put(game, cursor, start + 0xDu);
        break;
    case 68u:
        put(game, cursor, start + 0x19u);
        break;
    case 2u: case 7u: case 29u: case 45u: case 46u: case 47u:
    case 49u: case 50u: case 51u: case 52u: case 53u: case 65u:
        put(game, cursor, start + 3u);
        break;
    case 6u: case 13u: case 26u: case 34u: case 69u:
        put(game, cursor, start + 2u);
        break;
    case 21u: case 22u: case 23u: case 43u: case 66u: case 67u:
        put(game, cursor, start + 5u);
        break;
    case 20u: case 55u: case 56u:
        put(game, cursor, start + 0x11u);
        break;
    case 37u: case 57u: case 58u:
        put(game, cursor, start + 9u);
        break;
    case 72u:
        put(game, cursor, start + 4u);
        break;
    default:  // the opcode byte alone
        break;
    }
    return result;
}

// Runs 0x08C426A0 on entry a2 of the object in a0 until it answers 0, if the entry has a handle and passes its check.
GT_FUNCTION(0x08C436F4u, func_08C436F4, Word, (Game &game, u32 object, u32 second, u32 index, u32 owner, u32 extra)) {
    return run_entry_670(game, object, second, index, owner, extra, 0x08C426A0u);
}

// Runs 0x08C437F8 on entry a2 of the object in a0 until it answers 0, if the entry has a handle and passes its check.
GT_FUNCTION(0x08C44434u, func_08C44434, Void, (Game &game, u32 object, u32 second, u32 index, u32 owner, u32 extra)) {
    run_entry_670(game, object, second, index, owner, extra, 0x08C437F8u);
}

} // namespace gt::game
