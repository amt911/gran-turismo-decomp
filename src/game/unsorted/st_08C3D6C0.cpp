// Structured rewrites of functions from 08C3D6C0 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/globals/08CD1.hpp"
#include "gt/globals/08CD7.hpp"
#include "gt/globals/08CE0.hpp"
#include "gt/globals/08D47.hpp"
#include "gt/types/08C3.hpp"
#include "gt/types/0886.hpp"
#include "gt/types/08AD.hpp"
#include "gt/types/08AF.hpp"
#include "gt/types/08C1.hpp"
#include "gt/types/08C4.hpp"
#include "gt/types/shared.hpp"
#include "gt/functions/08AF.hpp"
#include "gt/functions/08B1.hpp"
#include "gt/functions/08B3.hpp"
#include "gt/functions/08B8.hpp"
#include "gt/functions/08C3.hpp"
#include "gt/functions/08C4.hpp"
#include "gt/game/typed.hpp"
#include "gt/game/structured.hpp"
#include "gt/render/visibility.hpp"

#include <algorithm>

namespace gt::game {
namespace st_08C3D6C0 {

using namespace gt::game::structured;

namespace {

// The little-endian halfword at any address.
static u32 packed_half_670(Game &game, u32 address) { return u8_at(game, address) | u8_at(game, address + 1u) << 8; }
static u32 signed_packed_half_670(Game &game, u32 address) {
    return static_cast<u32>(static_cast<s32>(static_cast<s16>(packed_half_670(game, address))));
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
    GT_FRAME(0x30u);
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
GT_FUNCTION(0x08C3D6C0u, Class_08CD69E8_call_object_virtual_method, Void, (Game &game, Ptr<u32>, u32 object)) {
    call_method_18_670(game, object);
}

// Virtual call (+0x18) on the object in a1, if any.
GT_FUNCTION(0x08C3D878u, Class_08CD6A70_call_object_virtual_method, Void, (Game &game, u32, u32 object)) {
    call_method_18_670(game, object);
}

// Virtual call (+0x18) on the object in a1, if any.
GT_FUNCTION(0x08C3D9C8u, Class_08CD6AF8_call_object_virtual_method, Void, (Game &game, u32, u32 object)) {
    call_method_18_670(game, object);
}

// Takes the first free slot of the pool in a0 (124-byte slots from +0xC) and links it at the head of the used list.
// Returns the slot, or 0 when no slot is free.
GT_FUNCTION(0x08C3DB68u, allocate_slot, Word, (Game &game, Ptr<Object_08C3DB68> pool)) {
    const s32 index = pool->f4;
    if (index < 0) {
        return 0u;
    }
    const Ptr<Object_08AD230C> slot = pool + static_cast<u32>(index) * 124u + 0xCu;
    const u32 next_free = slot->next_free;
    const u32 old_head = pool->f2;
    pool->f4 = next_free;
    slot->previous_head = old_head;
    slot->next_free = 0xFFFFu;
    slot->f6 = 0xFFFFu;
    if (pool->f0 < 0) pool->f0 = static_cast<u32>(index);
    const s32 head = s16(pool->f2);
    if (head >= 0) put16(game, pool + static_cast<u32>(head) * 124u + 0x12u, static_cast<u32>(index));
    const u32 used = pool->f8;
    pool->f2 = static_cast<u32>(index);
    pool->f8 = used + 1u;
    return slot;
}

// Constructor of the object in a0: the base 0x08B1E334(object, key, a2 byte), its own vtable, +0x14 = 0, then 0x08B1E1C0.
GT_FUNCTION(0x08C3DF3Cu, Class_08CD1D88_construct_2, Void, (Game &game, Ptr<Object_08C1A21C> object, u32 key, u32 a2)) {
    {
        GT_FRAME(0x10u);
        Class_08CD9370_construct_4(game, pointer_cast<Object_08B1E11C>(object), key, a2 & 0xFFu);
        object->method_table = methods_08CD1D88;
        object->f14 = 0u;
    }
    apply_item_if_enabled(game, object);
}

// Heap push over 8-byte (unsigned low, signed high) keys at a0: sifts the value t0:t1 up from hole a1, not above a2.
GT_FUNCTION(0x08C3E2A0u, push_heap_wide_key, Void, (Game &game, Ptr<Object_08AD6A00> first, s32 hole, s32 top, u32, u32 low, s32 high)) {
    s32 parent = signed_of(static_cast<u32>(hole) - 1u) / 2;
    while (top < hole) {
        const Ptr<Object_08AD6A00> from = first + static_cast<u32>(parent) * 8u;
        const s32 parent_high = signed_of(from->key_high);
        if (high >= parent_high && (parent_high != high || low >= from->key_low)) break;
        const u32 moved_high = from->key_high;
        const u32 moved_low = from->key_low;
        const Ptr<Object_08AD6A00> to = first + static_cast<u32>(hole) * 8u;
        to->key_low = moved_low;
        to->key_high = moved_high;
        hole = parent;
        parent = signed_of(static_cast<u32>(parent) - 1u) / 2;
    }
    const Ptr<Object_08AD6A00> slot = first + static_cast<u32>(hole) * 8u;
    slot->key_low = low;
    slot->key_high = static_cast<u32>(high);
}

// Destructor of the object in a0: sets its vtable, runs 0x08B8E4D0(+4, +8, scratch), frees +4 and leaves the base vtable.
GT_FUNCTION(0x08C3F7A8u, Class_08CD70F8_destroy, Word, (Game &game, Ptr<Object_08869D1C_1> object)) {
    GT_FRAME(0x20u);
    const Ptr<u32> buffer = object->begin;
    const u32 field_8 = object->end;
    object->method_table = methods_08CD70F8;
    func_08B8E4D0(game, buffer, field_8);
    const Ptr<u32> owned = object->begin;
    if (owned != 0u) gt_libc_free(game, owned);
    object->method_table = methods_08CD7118;
    return methods_08CD7118;
}

// Runs 0x08C3FC14 over the half records of 8 bytes at a0, with a3 and a2 in a stack block. Returns its answer, or 0 when a0
// is null or the answer is the end of the records.
GT_FUNCTION(0x08C3FD78u, find_record_by_two_words, Word, (Game &game, u32 first, u32 half, u32 field_4, u32 field_0)) {
    Ptr<Object_08C3FC14_result> result = 0u;
    const u32 end = first + half * 8u;
    GT_FRAME(0x20u);
    GT_LOCAL(Object_08C3FC14_2, local_0, 0u);
    if (first == 0u) {
        return 0u;
    }
    local_0.offset = field_4;
    local_0.wanted_value = field_0;
    if ((result = find_by_word_at_offset(game, first, end, &local_0)) == end) return 0u;
    return result;
}

// Decodes one command of the byte stream whose cursor is at *t0: results go to the two words at a1, object a3 gives the case
// table (+0xC) and a provider (+4), t1 is a mode. Returns 0 at the end of the stream, else 1.
GT_FUNCTION(0x08C41D90u, decode_stream_command, Word, (Game &game, Ptr<Object_08AF9CB0>, Ptr<Object_08C41D90_1> out, u32 context, Ptr<Object_08AF9CB0_3> object, Ptr<Object_08AF9CB0_1> cursor, u32 mode)) {
    GT_FRAME(0x40u);
    const Ptr<Object_08C41D90_pair_skip_pair> start = cursor->start;
    const Ptr<s32> table = object->table;
    const u32 opcode = start->f0;
    cursor->start = start + 1u;
    u32 result = 1u;
    // The end of a command with an index pair: the signed half at `pair` is a further jump past it.
    const auto skip_pair = [&](Ptr<Object_08C41D90_pair_skip_pair> pair) {
        cursor->start = pair;
        cursor->start = pair + 2u + signed_packed_half_670(game, pair);
    };
    switch (opcode) {
    case 0u:
        result = 0u;
        break;
    case 3u:
    case 59u: {
        const u32 value = start->f1;
        cursor->start = start + (opcode == 3u ? 2u : 3u);
        out->f4 = value;
        break;
    }
    case 4u:
    case 60u: {
        const u32 value = packed_half_670(game, start + 1u);
        cursor->start = start + (opcode == 4u ? 3u : 5u);
        out->f4 = value;
        break;
    }
    case 62u: {
        const u32 value = signed_packed_half_670(game, start + 1u);
        cursor->start = start + 3u;
        out->f0 = value;
        break;
    }
    case 71u:
        out->f0 = 0xFFFFFFFFu;
        break;
    case 11u:
        cursor->start = start + 4u + start->f1 * 12u;
        break;
    case 9u:
        cursor->start = start + 2u + start->f1;
        break;
    case 10u:
        cursor->start = start + 3u + signed_packed_half_670(game, start + 1u);
        break;
    case 8u: {  // three words of payload and a float key choose one of a list of index pairs
        u32 position = start + 1u;
        float ratio = 0.0f;
        if (g_display_command_flag != 0u) {
            u32 payload = 0u;
            const u32 provider = object->provider;
            if (provider != 0u) payload = call_virtual(game, provider, 0x14u, {provider, context}).v0;
            if (payload == 0u) {
                payload = frame.at(0u);
                for (u32 i = 0u; i < 3u; ++i) put(game, frame.at(i * 4u), unaligned_word(game, start + 1u + i * 4u));
            }
            const float key = float_of(unaligned_word(game, start + 0xDu));
            const float scale = render::size_on_screen_with(game, payload, g_size_on_screen_scale);
            position = cursor->start;
            ratio = psp_mul(key, scale) * 1000.0f;
        }
        position += 0x10u;
        cursor->start = position;
        const u32 provider = object->provider;
        s32 index;
        if (provider != 0u) {
            index = signed_of(call_virtual(game, provider, 0x18u, {provider}, {ratio}).v0);
            position = cursor->start;
        } else {
            index = signed_of(get_threshold_band(game, ratio));
        }
        const s32 count = static_cast<s32>(u8_at(game, position));
        if (index >= count) index = count - 1;
        skip_pair(position + 1u + static_cast<u32>(index) * 2u);
        break;
    }
    case 5u: {  // the values 0x2710-0x2712 select a case by the game state
        const s32 value = signed_of(signed_packed_half_670(game, start + 1u));
        cursor->start = start + 3u;
        const s32 limit = static_cast<s32>(start->limit);
        cursor->start = start + 4u;
        s32 chosen = 0;
        if (value == 0x2710) {
            if (g_script_mode == 1u) {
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
            if (g_range_high == 0u) {
                chosen = 1;
            } else if (g_range_low == 1u) {
                chosen = 2;
            }
        }
        if (chosen < limit) {
            skip_pair(start + 4u + static_cast<u32>(chosen) * 2u);
        } else {
            cursor->start = start + 4u + static_cast<u32>(limit) * 2u;
        }
        break;
    }
    case 54u: {  // the case table gives the case
        const u32 field = packed_half_670(game, start + 1u);
        cursor->start = start + 3u;
        const s32 chosen = table[field];
        const s32 limit = static_cast<s32>(start->limit);
        cursor->start = start + 4u;
        if (chosen < limit && chosen >= 0) {
            skip_pair(start + 4u + static_cast<u32>(chosen) * 2u);
        } else {
            cursor->start = start + 4u + static_cast<u32>(limit) * 2u;
        }
        break;
    }
    case 16u:
    case 17u:
        cursor->start = start + 0x41u;
        break;
    case 18u:
    case 19u:
        cursor->start = start + 0xDu;
        break;
    case 68u:
        cursor->start = start + 0x19u;
        break;
    case 2u: case 7u: case 29u: case 45u: case 46u: case 47u:
    case 49u: case 50u: case 51u: case 52u: case 53u: case 65u:
        cursor->start = start + 3u;
        break;
    case 6u: case 13u: case 26u: case 34u: case 69u:
        cursor->start = start + 2u;
        break;
    case 21u: case 22u: case 23u: case 43u: case 66u: case 67u:
        cursor->start = start + 5u;
        break;
    case 20u: case 55u: case 56u:
        cursor->start = start + 0x11u;
        break;
    case 37u: case 57u: case 58u:
        cursor->start = start + 9u;
        break;
    case 72u:
        cursor->start = start + 4u;
        break;
    default:  // the opcode byte alone
        break;
    }
    return result;
}

// Runs 0x08C426A0 on entry a2 of the object in a0 until it answers 0, if the entry has a handle and passes its check.
GT_FUNCTION(0x08C436F4u, run_entry_until_done, Word, (Game &game, Ptr<Object_088853F0_1> object, u32 second, u32 index, Ptr<Object_08AF7FF8_1> owner, u32 extra)) {
    return run_entry_670(game, object, second, index, owner, extra, 0x08C426A0u);
}

// Runs 0x08C437F8 on entry a2 of the object in a0 until it answers 0, if the entry has a handle and passes its check.
GT_FUNCTION(0x08C44434u, run_entry_until_done_2, Void, (Game &game, Ptr<Object_088853F0_1> object, u32 second, u32 index, Ptr<Object_08AF7FF8_1> owner, u32 extra)) {
    run_entry_670(game, object, second, index, owner, extra, 0x08C437F8u);
}

} // namespace gt::game
