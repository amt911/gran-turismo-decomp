// Structured rewrites of functions from 08C3D6C0 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_08C3D6C0 {

using namespace gt::game::structured;

namespace {

// Tail call of the virtual function +0x18 of `object` (passed as both arguments); nothing happens without an object.
static void call_method_18_670(Runtime &rt, AllegrexContext &ctx) {
    const u32 object = argument(ctx, 1);
    if (object == 0u) return;
    const u32 vtable = word(rt, object);
    give(ctx, vtable);
    tail_call(ctx, word(rt, vtable + 0x18u), {object, object});
}

// The little-endian halfword at any address.
static u32 packed_half_670(Runtime &rt, u32 address) { return u8_at(rt, address) | u8_at(rt, address + 1u) << 8; }
static u32 signed_packed_half_670(Runtime &rt, u32 address) {
    return static_cast<u32>(static_cast<s32>(static_cast<s16>(packed_half_670(rt, address))));
}

// Entry `index` (a2) of the 0x30-byte entries of the object in a0: if its handle at +0x18 is set and its check passes, runs
// `step`(object, a1, index, owner, &handle, t0) until it answers 0. The owner is a3, or the object's +0x68 when a3 is 0. v0 = 1 if run.
static void run_entry_670(Runtime &rt, AllegrexContext &ctx, u32 step) {
    const u32 object = argument(ctx, 0);
    const u32 second = argument(ctx, 1);
    const u32 index = argument(ctx, 2);
    u32 owner = argument(ctx, 3);
    const u32 extra = argument(ctx, 4);
    GuestFrame frame(ctx, 0x30u);
    if (index >= u16_at(rt, object + 0x10u)) {
        give(ctx, 0u);
        return;
    }
    const u32 entry = word(rt, object + 0x30u) + index * 0x30u;
    const u32 handle = word(rt, entry + 0x18u);
    put(rt, frame.at(0u), handle);
    if (handle == 0u) {
        give(ctx, 0u);
        return;
    }
    if (owner == 0u) owner = word(rt, object + 0x68u);
    const u32 kind = u8_at(rt, entry + 0x13u);
    if (kind != 0u) {
        const u32 flags = word(rt, owner + 0x28u);
        if ((flags & 1u) == 0u) {
            const u32 value = word(rt, entry + 0x14u);
            const u32 check = (flags & 2u) != 0u ? 0x08B542ACu : 0x08B543B4u;
            if (call(rt, ctx, check, {kind, value}) == 0u) {
                give(ctx, 0u);
                return;
            }
        }
    }
    while (call(rt, ctx, step, {object, second, index, owner, frame.at(0u), extra}) != 0u) {
    }
    give(ctx, 1u);
}

} // namespace

// Virtual call (+0x18) on the object in a1, if any.
void func_08C3D6C0(Runtime &rt, AllegrexContext &ctx) {
    call_method_18_670(rt, ctx);
}

// Virtual call (+0x18) on the object in a1, if any.
void func_08C3D878(Runtime &rt, AllegrexContext &ctx) {
    call_method_18_670(rt, ctx);
}

// Virtual call (+0x18) on the object in a1, if any.
void func_08C3D9C8(Runtime &rt, AllegrexContext &ctx) {
    call_method_18_670(rt, ctx);
}

// Takes the first free slot of the pool in a0 (124-byte slots from +0xC) and links it at the head of the used list.
// Returns the slot, or 0 when no slot is free.
void func_08C3DB68(Runtime &rt, AllegrexContext &ctx) {
    const u32 pool = argument(ctx, 0);
    const s32 index = s16_at(rt, pool + 4u);
    if (index < 0) {
        give(ctx, 0u);
        return;
    }
    const u32 slot = pool + static_cast<u32>(index) * 124u + 0xCu;
    const u32 next_free = u16_at(rt, slot + 8u);
    const u32 old_head = u16_at(rt, pool + 2u);
    put16(rt, pool + 4u, next_free);
    put16(rt, slot + 4u, old_head);
    put16(rt, slot + 8u, 0xFFFFu);
    put16(rt, slot + 6u, 0xFFFFu);
    if (s16_at(rt, pool) < 0) put16(rt, pool, static_cast<u32>(index));
    const s32 head = s16_at(rt, pool + 2u);
    if (head >= 0) put16(rt, pool + static_cast<u32>(head) * 124u + 0x12u, static_cast<u32>(index));
    const u32 used = u16_at(rt, pool + 8u);
    put16(rt, pool + 2u, static_cast<u32>(index));
    put16(rt, pool + 8u, used + 1u);
    give(ctx, slot);
}

// Constructor of the object in a0: the base 0x08B1E334(object, a1, a2 byte), its own vtable, +0x14 = 0, then 0x08B1E1C0.
void func_08C3DF3C(Runtime &rt, AllegrexContext &ctx) {
    const u32 object = argument(ctx, 0);
    {
        GuestFrame frame(ctx, 0x10u);
        call(rt, ctx, 0x08B1E334u, {object, argument(ctx, 1), argument(ctx, 2) & 0xFFu});
        put(rt, object, 0x08CD1D88u);
        put(rt, object + 0x14u, 0u);
    }
    give(ctx, 0x08CD1D88u);
    tail_call(ctx, 0x08B1E1C0u, {object});
}

// Heap push over 8-byte (unsigned low, signed high) keys at a0: sifts the value t0:t1 up from hole a1, not above a2.
void func_08C3E2A0(Runtime &rt, AllegrexContext &ctx) {
    const u32 first = argument(ctx, 0);
    s32 hole = signed_of(argument(ctx, 1));
    const s32 top = signed_of(argument(ctx, 2));
    const u32 low = argument(ctx, 4);
    const s32 high = signed_of(argument(ctx, 5));
    s32 parent = signed_of(static_cast<u32>(hole) - 1u) / 2;
    while (top < hole) {
        const u32 from = first + static_cast<u32>(parent) * 8u;
        const s32 parent_high = s32_at(rt, from + 4u);
        if (high >= parent_high && (parent_high != high || low >= word(rt, from))) break;
        const u32 moved_high = word(rt, from + 4u);
        const u32 moved_low = word(rt, from);
        const u32 to = first + static_cast<u32>(hole) * 8u;
        put(rt, to, moved_low);
        put(rt, to + 4u, moved_high);
        hole = parent;
        parent = signed_of(static_cast<u32>(parent) - 1u) / 2;
    }
    const u32 slot = first + static_cast<u32>(hole) * 8u;
    put(rt, slot, low);
    put(rt, slot + 4u, static_cast<u32>(high));
    give(ctx, slot);
}

// Partial sort of the 8-byte pairs: heaps [first a0, middle a1), swaps into it every later pair up to last (a2) that orders
// before the top, then sorts the heap with 0x08C3E450. 0x08C3E380 sifts one pair down.
void func_08C3E4E8(Runtime &rt, AllegrexContext &ctx) {
    const u32 first = argument(ctx, 0);
    const u32 middle = argument(ctx, 1);
    const u32 last = argument(ctx, 2);
    u32 cursor = 0u;  // 0x08C3E450 does not read it; the original leaves the caller's s0 when both loops are skipped
    {
        GuestFrame frame(ctx, 0x30u);
        const s32 bytes = signed_of(middle - first);
        const u32 count = static_cast<u32>(bytes >> 3);
        if (bytes >= 16) {
            const s32 last_parent = signed_of(count - 2u) / 2;
            cursor = first + static_cast<u32>(last_parent) * 8u;
            for (s32 index = last_parent; index >= 0; --index) {
                const u32 low = word(rt, cursor), high = word(rt, cursor + 4u);
                call(rt, ctx, 0x08C3E380u, {first, static_cast<u32>(index), count, 0u, low, high, cursor});
                cursor -= 8u;
            }
        }
        if (middle < last) {
            for (cursor = middle; cursor < last; cursor += 8u) {
                const s32 high = s32_at(rt, cursor + 4u);
                const s32 top_high = s32_at(rt, first + 4u);
                if (top_high < high || (high == top_high && word(rt, first) < word(rt, cursor))) {
                    const u32 top_low = word(rt, first);
                    const u32 top_word = word(rt, first + 4u);
                    const u32 low = word(rt, cursor);
                    const u32 value_high = word(rt, cursor + 4u);
                    put(rt, cursor, top_low);
                    put(rt, cursor + 4u, top_word);
                    call(rt, ctx, 0x08C3E380u, {first, 0u, count, static_cast<u32>(high), low, value_high, cursor});
                }
            }
        }
    }
    give(ctx, 0u);
    tail_call(ctx, 0x08C3E450u, {first, middle, cursor});
}

// Destructor of the object in a0: sets its vtable, runs 0x08B8E4D0(+4, +8, scratch), frees +4 and leaves the base vtable.
void func_08C3F7A8(Runtime &rt, AllegrexContext &ctx) {
    const u32 object = argument(ctx, 0);
    GuestFrame frame(ctx, 0x20u);
    const u32 buffer = word(rt, object + 4u);
    const u32 field_8 = word(rt, object + 8u);
    put(rt, object, 0x08CD70F8u);
    give(ctx, 0x08CD70F8u);
    call(rt, ctx, 0x08B8E4D0u, {buffer, field_8, frame.at(0u)});
    const u32 owned = word(rt, object + 4u);
    give(ctx, owned);
    if (owned != 0u) call(rt, ctx, guest::free, {owned});
    put(rt, object, 0x08CD7118u);
    give(ctx, 0x08CD7118u);
}

// Runs 0x08C3FC14 over the a1 records of 8 bytes at a0, with a3 and a2 in a stack block. Returns its answer, or 0 when a0
// is null or the answer is the end of the records.
void func_08C3FD78(Runtime &rt, AllegrexContext &ctx) {
    const u32 first = argument(ctx, 0);
    const u32 end = first + argument(ctx, 1) * 8u;
    const u32 field_4 = argument(ctx, 2);
    const u32 field_0 = argument(ctx, 3);
    GuestFrame frame(ctx, 0x20u);
    if (first == 0u) {
        give(ctx, 0u);
        return;
    }
    put(rt, frame.at(4u), field_4);
    put(rt, frame.at(0u), field_0);
    if (call(rt, ctx, 0x08C3FC14u, {first, end, frame.at(0u), field_0, field_4}) == end) give(ctx, 0u);
}

// Decodes one command of the byte stream whose cursor is at *t0: results go to the two words at a1, object a3 gives the case
// table (+0xC) and a provider (+4), t1 is a mode. Returns 0 at the end of the stream, else 1.
void func_08C41D90(Runtime &rt, AllegrexContext &ctx) {
    const u32 out = argument(ctx, 1);
    const u32 context = argument(ctx, 2);
    const u32 object = argument(ctx, 3);
    const u32 cursor = argument(ctx, 4);
    const u32 mode = argument(ctx, 5);
    GuestFrame frame(ctx, 0x40u);
    const u32 start = word(rt, cursor);
    const u32 table = word(rt, object + 0xCu);
    const u32 opcode = u8_at(rt, start);
    put(rt, cursor, start + 1u);
    u32 result = 1u;
    // The end of a command with an index pair: the signed half at `pair` is a further jump past it.
    const auto skip_pair = [&](u32 pair) {
        put(rt, cursor, pair);
        put(rt, cursor, pair + 2u + signed_packed_half_670(rt, pair));
    };
    switch (opcode) {
    case 0u:
        result = 0u;
        break;
    case 3u:
    case 59u: {
        const u32 value = u8_at(rt, start + 1u);
        put(rt, cursor, start + (opcode == 3u ? 2u : 3u));
        put(rt, out + 4u, value);
        break;
    }
    case 4u:
    case 60u: {
        const u32 value = packed_half_670(rt, start + 1u);
        put(rt, cursor, start + (opcode == 4u ? 3u : 5u));
        put(rt, out + 4u, value);
        break;
    }
    case 62u: {
        const u32 value = signed_packed_half_670(rt, start + 1u);
        put(rt, cursor, start + 3u);
        put(rt, out, value);
        break;
    }
    case 71u:
        put(rt, out, 0xFFFFFFFFu);
        break;
    case 11u:
        put(rt, cursor, start + 4u + u8_at(rt, start + 1u) * 12u);
        break;
    case 9u:
        put(rt, cursor, start + 2u + u8_at(rt, start + 1u));
        break;
    case 10u:
        put(rt, cursor, start + 3u + signed_packed_half_670(rt, start + 1u));
        break;
    case 8u: {  // three words of payload and a float key choose one of a list of index pairs
        u32 position = start + 1u;
        float ratio = 0.0f;
        if (u8_at(rt, 0x08CE0A0Du) != 0u) {
            u32 payload = 0u;
            const u32 provider = word(rt, object + 4u);
            if (provider != 0u) payload = call_virtual(rt, ctx, provider, 0x14u, {provider, context});
            if (payload == 0u) {
                payload = frame.at(0u);
                for (u32 i = 0u; i < 3u; ++i) put(rt, frame.at(i * 4u), unaligned_word(rt, start + 1u + i * 4u));
            }
            const float key = float_of(unaligned_word(rt, start + 0xDu));
            const float scale = call_float(rt, ctx, 0x08B5420Cu, {payload, word(rt, 0x08CE0A08u)}, {0.0f});
            position = word(rt, cursor);
            ratio = psp_mul(key, scale) * 1000.0f;
        }
        position += 0x10u;
        put(rt, cursor, position);
        const u32 provider = word(rt, object + 4u);
        s32 index;
        if (provider != 0u) {
            index = signed_of(call_virtual(rt, ctx, provider, 0x18u, {provider}, {ratio}));
            position = word(rt, cursor);
        } else {
            index = signed_of(call(rt, ctx, 0x08AF826Cu, {provider}, {ratio}));
        }
        const s32 count = static_cast<s32>(u8_at(rt, position));
        if (index >= count) index = count - 1;
        skip_pair(position + 1u + static_cast<u32>(index) * 2u);
        break;
    }
    case 5u: {  // the values 0x2710-0x2712 select a case by the game state
        const s32 value = signed_of(signed_packed_half_670(rt, start + 1u));
        put(rt, cursor, start + 3u);
        const s32 limit = static_cast<s32>(u8_at(rt, start + 3u));
        put(rt, cursor, start + 4u);
        s32 chosen = 0;
        if (value == 0x2710) {
            if (word(rt, 0x08D472B0u) == 1u) {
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
            if (word(rt, 0x08D47268u) == 0u) {
                chosen = 1;
            } else if (word(rt, 0x08D47264u) == 1u) {
                chosen = 2;
            }
        }
        if (chosen < limit) {
            skip_pair(start + 4u + static_cast<u32>(chosen) * 2u);
        } else {
            put(rt, cursor, start + 4u + static_cast<u32>(limit) * 2u);
        }
        break;
    }
    case 54u: {  // the case table gives the case
        const u32 field = packed_half_670(rt, start + 1u);
        put(rt, cursor, start + 3u);
        const s32 chosen = s32_at(rt, table + field * 4u);
        const s32 limit = static_cast<s32>(u8_at(rt, start + 3u));
        put(rt, cursor, start + 4u);
        if (chosen < limit && chosen >= 0) {
            skip_pair(start + 4u + static_cast<u32>(chosen) * 2u);
        } else {
            put(rt, cursor, start + 4u + static_cast<u32>(limit) * 2u);
        }
        break;
    }
    case 16u:
    case 17u:
        put(rt, cursor, start + 0x41u);
        break;
    case 18u:
    case 19u:
        put(rt, cursor, start + 0xDu);
        break;
    case 68u:
        put(rt, cursor, start + 0x19u);
        break;
    case 2u: case 7u: case 29u: case 45u: case 46u: case 47u:
    case 49u: case 50u: case 51u: case 52u: case 53u: case 65u:
        put(rt, cursor, start + 3u);
        break;
    case 6u: case 13u: case 26u: case 34u: case 69u:
        put(rt, cursor, start + 2u);
        break;
    case 21u: case 22u: case 23u: case 43u: case 66u: case 67u:
        put(rt, cursor, start + 5u);
        break;
    case 20u: case 55u: case 56u:
        put(rt, cursor, start + 0x11u);
        break;
    case 37u: case 57u: case 58u:
        put(rt, cursor, start + 9u);
        break;
    case 72u:
        put(rt, cursor, start + 4u);
        break;
    default:  // the opcode byte alone
        break;
    }
    give(ctx, result);
}

// Runs 0x08C426A0 on entry a2 of the object in a0 until it answers 0, if the entry has a handle and passes its check.
void func_08C436F4(Runtime &rt, AllegrexContext &ctx) {
    run_entry_670(rt, ctx, 0x08C426A0u);
}

// Runs 0x08C437F8 on entry a2 of the object in a0 until it answers 0, if the entry has a handle and passes its check.
void func_08C44434(Runtime &rt, AllegrexContext &ctx) {
    run_entry_670(rt, ctx, 0x08C437F8u);
}

} // namespace st_08C3D6C0
} // namespace gt::game

GT_DECOMP(0x08C3D6C0u, gt::game::st_08C3D6C0::func_08C3D6C0, gt::ReturnKind::Word);
GT_DECOMP(0x08C3D878u, gt::game::st_08C3D6C0::func_08C3D878, gt::ReturnKind::Word);
GT_DECOMP(0x08C3D9C8u, gt::game::st_08C3D6C0::func_08C3D9C8, gt::ReturnKind::Word);
GT_DECOMP(0x08C3DB68u, gt::game::st_08C3D6C0::func_08C3DB68, gt::ReturnKind::Word);
GT_DECOMP(0x08C3DF3Cu, gt::game::st_08C3D6C0::func_08C3DF3C, gt::ReturnKind::Word);
GT_DECOMP(0x08C3E2A0u, gt::game::st_08C3D6C0::func_08C3E2A0, gt::ReturnKind::Word);
GT_DECOMP(0x08C3E4E8u, gt::game::st_08C3D6C0::func_08C3E4E8, gt::ReturnKind::Word);
GT_DECOMP(0x08C3F7A8u, gt::game::st_08C3D6C0::func_08C3F7A8, gt::ReturnKind::Word);
GT_DECOMP(0x08C3FD78u, gt::game::st_08C3D6C0::func_08C3FD78, gt::ReturnKind::Word);
GT_DECOMP(0x08C41D90u, gt::game::st_08C3D6C0::func_08C41D90, gt::ReturnKind::Word);
GT_DECOMP(0x08C436F4u, gt::game::st_08C3D6C0::func_08C436F4, gt::ReturnKind::Word);
GT_DECOMP(0x08C44434u, gt::game::st_08C3D6C0::func_08C44434, gt::ReturnKind::Word);
