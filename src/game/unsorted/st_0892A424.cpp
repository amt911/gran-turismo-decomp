// Structured rewrites of functions from 0892A424 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_0892A424 {

using namespace gt::game::structured;

namespace {

// Sets up an object: word +0 cleared, the member at +4 built by 0x0892A414, then tail call to 0x0892A3E4 with the member at +0x10.
static void init_two_members_334(Runtime &rt, AllegrexContext &ctx) {
    const u32 object = argument(ctx, 0);
    {
        GuestFrame frame(ctx, 0x10u);
        put(rt, object, 0u);
        call(rt, ctx, 0x0892A414u, {object + 4u});
    }
    tail_call(ctx, 0x0892A3E4u, {object + 0x10u});
}

} // namespace

// Constructor of the object in a0: word +0 cleared, then its members at +4 and +0x10 are set up.
void func_0892A424(Runtime &rt, AllegrexContext &ctx) {
    init_two_members_334(rt, ctx);
}

// a0 = vector of 28-byte elements, a1 = record {count, list}: resizes the vector to `count` elements (erasing the tail or
// appending copies of a temporary built from the record), then hands element i the i-th word of the list.
void func_0892A454(Runtime &rt, AllegrexContext &ctx) {
    const u32 vector = argument(ctx, 0);
    const u32 record = argument(ctx, 1);
    GuestFrame frame(ctx, 0x40u);
    const u32 prototype = frame.at(4u);
    const u32 wanted = word(rt, record);
    call(rt, ctx, 0x0892A424u, {prototype, record});
    const u32 end = word(rt, vector + 4u);
    const u32 begin = word(rt, vector);
    const u32 size = static_cast<u32>(signed_of(end - begin) / 28);
    if (wanted < size) {
        call(rt, ctx, 0x08BDEE7Cu, {vector, begin + wanted * 28u, end, end});
    } else {
        call(rt, ctx, 0x08BDF434u, {vector, end, wanted - size, prototype});
    }
    call(rt, ctx, 0x08BDD7C8u, {word(rt, frame.at(0x14u)), word(rt, frame.at(0x18u)), frame.at(1u)});
    const u32 second_buffer = word(rt, frame.at(0x14u));
    if (second_buffer != 0u) call(rt, ctx, guest::free, {second_buffer});
    call(rt, ctx, 0x08BDD7B8u, {word(rt, frame.at(8u)), word(rt, frame.at(0xCu)), frame.at(0u)});
    const u32 first_buffer = word(rt, frame.at(8u));
    if (first_buffer != 0u) call(rt, ctx, guest::free, {first_buffer});
    if (word(rt, record) != 0u) {
        u32 index = 0u;
        do {
            const u32 list = word(rt, record + 4u);
            const u32 value = word(rt, list + index * 4u);
            call(rt, ctx, 0x0892A37Cu, {word(rt, vector) + index * 28u, value});
            ++index;
        } while (index < word(rt, record));
    }
    give(ctx, 0u);
}

// Constructor of the object in a0: word +0 cleared, then its members at +4 and +0x10 are set up.
void func_0892A5B4(Runtime &rt, AllegrexContext &ctx) {
    init_two_members_334(rt, ctx);
}

// a0 = range {begin, end} of byte pairs (key, id), a1 = lookup source, a2 = destination: for every pair, what 0x08B21410
// finds for the id is stored under the key with 0x0892AB78.
void func_0892AD90(Runtime &rt, AllegrexContext &ctx) {
    const u32 range = argument(ctx, 0);
    const u32 source = argument(ctx, 1);
    const u32 destination = argument(ctx, 2);
    GuestFrame frame(ctx, 0x20u);
    u32 cursor = word(rt, range);
    u32 end = word(rt, range + 4u);
    while (cursor != end) {
        const u32 id = u8_at(rt, cursor + 1u);
        const u32 key = u8_at(rt, cursor);
        const u32 value = call(rt, ctx, 0x08B21410u, {source, id});
        call(rt, ctx, 0x0892AB78u, {destination, key, value});
        end = word(rt, range + 4u);
        cursor += 2u;
    }
    give(ctx, end);
}

// a0 = range {begin, end} of 2-byte entries, a1 = lookup source: returns the answer for id 0x35, with bit 3 for id 0x38,
// bit 1 if an entry of type 6 finds id 0x36 and bit 2 if an entry of type 0xB finds id 0x39.
void func_0892B0A0(Runtime &rt, AllegrexContext &ctx) {
    const u32 range = argument(ctx, 0);
    const u32 source = argument(ctx, 1);
    GuestFrame frame(ctx, 0x20u);
    u32 flags = call(rt, ctx, 0x08B21410u, {source, 0x35u});
    const u32 extra = call(rt, ctx, 0x08B21410u, {source, 0x38u});
    u32 cursor = word(rt, range);
    u32 end = word(rt, range + 4u);
    if (extra != 0u) flags |= 0x8u;
    while (end != cursor) {
        const u32 type = u8_at(rt, cursor);
        if (type == 6u) {
            const u32 found = call(rt, ctx, 0x08B21410u, {source, 0x36u});
            end = word(rt, range + 4u);
            if (found != 0u) flags |= 0x2u;
        } else if (type == 0xBu) {
            const u32 found = call(rt, ctx, 0x08B21410u, {source, 0x39u});
            end = word(rt, range + 4u);
            if (found != 0u) flags |= 0x4u;
        }
        cursor += 2u;
    }
    give(ctx, flags);
}

// a0 = object, a1 = value, a2 = input record: reacts to the newly set button bits (record +0x24) and, when the repeat
// count (record +0x34, plus bit 7, minus bit 8) is not zero, ends in 0x0892B558(value, 0x0892B7E0(object), count).
void func_0892B7E8(Runtime &rt, AllegrexContext &ctx) {
    const u32 object = argument(ctx, 0);
    const u32 value = argument(ctx, 1);
    const u32 input = argument(ctx, 2);
    u32 kind, count;
    {
        GuestFrame frame(ctx, 0x20u);
        const u32 previous = word(rt, object);
        const u32 held = word(rt, input + 0x24u);
        const u32 pressed = held & ~previous;
        const u32 toggle = bit_field(pressed, 4u, 1u);
        put8(rt, object + 0x15u, bit_field(pressed, 5u, 1u));
        put8(rt, object + 0x16u, bit_field(pressed, 6u, 1u));
        put(rt, object, held);
        put8(rt, object + 0x14u, toggle);
        if (toggle != 0u) call(rt, ctx, 0x0892B778u, {object, 0xFFFFFFFFu});
        if (u8_at(rt, object + 0x15u) != 0u) call(rt, ctx, 0x0892B778u, {object, 1u});
        if (u8_at(rt, object + 0x16u) != 0u) call(rt, ctx, 0x0892B7D0u, {object});
        count = word(rt, input + 0x34u) + bit_field(pressed, 7u, 1u) - bit_field(pressed, 8u, 1u);
        const bool moved = count != 0u;
        put8(rt, object + 0x17u, moved ? 1u : 0u);
        if (call(rt, ctx, 0x0892B768u, {object}) == 0u || !moved) return;
        kind = call(rt, ctx, 0x0892B7E0u, {object});
    }
    tail_call(ctx, 0x0892B558u, {value, kind, count});
}

// a0 = object, a1 = count (signed byte): stores the count at +0, allocates blocks of count * 576 bytes (+4, +8) and of
// count bytes (+0xC, +0x10) with 0x08B6461C, and fills the two byte blocks with 0xFF.
void func_0892BF7C(Runtime &rt, AllegrexContext &ctx) {
    const u32 object = argument(ctx, 0);
    const s32 count = static_cast<s8>(argument(ctx, 1));
    GuestFrame frame(ctx, 0x10u);
    put8(rt, object, static_cast<u32>(count));
    u32 block = call(rt, ctx, 0x08B6461Cu, {static_cast<u32>(count) * 576u, static_cast<u32>(count)});
    s32 stored = s8_at(rt, object);
    put(rt, object + 4u, block);
    block = call(rt, ctx, 0x08B6461Cu, {static_cast<u32>(stored) * 576u});
    stored = s8_at(rt, object);
    put(rt, object + 8u, block);
    block = call(rt, ctx, 0x08B6461Cu, {static_cast<u32>(stored)});
    stored = s8_at(rt, object);
    put(rt, object + 0xCu, block);
    block = call(rt, ctx, 0x08B6461Cu, {static_cast<u32>(stored)});
    stored = s8_at(rt, object);
    put(rt, object + 0x10u, block);
    if (stored <= 0) return;
    s32 index = 0;
    do {
        put8(rt, word(rt, object + 0xCu) + static_cast<u32>(index), 0xFFu);
        put8(rt, word(rt, object + 0x10u) + static_cast<u32>(index), 0xFFu);
        ++index;
    } while (index < s8_at(rt, object));
    give(ctx, 0u);
}

// a0 = table, a1 = key: counts the entries whose value (from their 64-bit id) equals the key, stopping at the first
// larger one (unsigned).
void func_0892F8A4(Runtime &rt, AllegrexContext &ctx) {
    const u32 table = argument(ctx, 0);
    const u32 key = argument(ctx, 1);
    GuestFrame frame(ctx, 0x20u);
    u32 matches = 0u;
    const s32 total = signed_of(call(rt, ctx, 0x0892F868u, {table, key}));
    if (total > 0) {
        s32 index = 0;
        do {
            const u64 id = call_wide(rt, ctx, 0x0892F878u, {table, static_cast<u32>(index)});
            const u32 database = call(rt, ctx, 0x089363FCu);
            const u32 value = call(rt, ctx, 0x0893656Cu, {database, 0u, static_cast<u32>(id), static_cast<u32>(id >> 32)});
            if (value == key) {
                ++matches;
            } else if (key < value) {
                break;
            }
            ++index;
        } while (index != total);
    }
    give(ctx, matches);
}

// a0, a1 = the low and high words of a 64-bit id: asks 0x08936578 of the object from 0x089363FC about it. Leaves 0x28 in v1.
void func_08930244(Runtime &rt, AllegrexContext &ctx) {
    const u32 id_low = argument(ctx, 0);
    const u32 id_high = argument(ctx, 1);
    GuestFrame frame(ctx, 0x10u);
    const u32 database = call(rt, ctx, 0x089363FCu, {id_low, id_high});
    call(rt, ctx, 0x08936578u, {database, 0u, id_low, id_high});
    give_pair(ctx, given(ctx), 0x28u);
}

// Forwards (a0, a1, a2) to 0x089310A0 with the code 0x23 in front.
void func_0893116C(Runtime &rt, AllegrexContext &ctx) {
    const u32 first = argument(ctx, 0);
    const u32 second = argument(ctx, 1);
    const u32 third = argument(ctx, 2);
    give(ctx, second);
    tail_call(ctx, 0x089310A0u, {0x23u, first, second, third});
}

// Forwards (a0, a1, a2) to 0x089310A0 with the code 0x26 in front.
void func_08931184(Runtime &rt, AllegrexContext &ctx) {
    const u32 first = argument(ctx, 0);
    const u32 second = argument(ctx, 1);
    const u32 third = argument(ctx, 2);
    give(ctx, second);
    tail_call(ctx, 0x089310A0u, {0x26u, first, second, third});
}

// Forwards (a0, a1, a2) to 0x089310A0 with the code 0x22 in front.
void func_089311B4(Runtime &rt, AllegrexContext &ctx) {
    const u32 first = argument(ctx, 0);
    const u32 second = argument(ctx, 1);
    const u32 third = argument(ctx, 2);
    give(ctx, second);
    tail_call(ctx, 0x089310A0u, {0x22u, first, second, third});
}

} // namespace st_0892A424
} // namespace gt::game

GT_DECOMP(0x0892A424u, gt::game::st_0892A424::func_0892A424, gt::ReturnKind::Word);
GT_DECOMP(0x0892A454u, gt::game::st_0892A424::func_0892A454, gt::ReturnKind::Word);
GT_DECOMP(0x0892A5B4u, gt::game::st_0892A424::func_0892A5B4, gt::ReturnKind::Word);
GT_DECOMP(0x0892AD90u, gt::game::st_0892A424::func_0892AD90, gt::ReturnKind::Word);
GT_DECOMP(0x0892B0A0u, gt::game::st_0892A424::func_0892B0A0, gt::ReturnKind::Word);
GT_DECOMP(0x0892B7E8u, gt::game::st_0892A424::func_0892B7E8, gt::ReturnKind::Word);
GT_DECOMP(0x0892BF7Cu, gt::game::st_0892A424::func_0892BF7C, gt::ReturnKind::Word);
GT_DECOMP(0x0892F8A4u, gt::game::st_0892A424::func_0892F8A4, gt::ReturnKind::Word);
GT_DECOMP(0x08930244u, gt::game::st_0892A424::func_08930244, gt::ReturnKind::Word);
GT_DECOMP(0x0893116Cu, gt::game::st_0892A424::func_0893116C, gt::ReturnKind::Word);
GT_DECOMP(0x08931184u, gt::game::st_0892A424::func_08931184, gt::ReturnKind::Word);
GT_DECOMP(0x089311B4u, gt::game::st_0892A424::func_089311B4, gt::ReturnKind::Word);
