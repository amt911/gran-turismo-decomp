// Structured rewrites of functions from 08818F28 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_08818F28_r43 {

using namespace gt::game::structured;

// Collects text and values from a record of seven virtual getters (record at a3) and passes them to 0x08818210 with the
// id of a name (a3's list, a2 the count: a2 < 7 returns at once, v0 untouched). Returns what 0x08818210 returns.
void func_08818F28(Runtime &rt, AllegrexContext &ctx) {
    const u32 count = argument(ctx, 2);
    const u32 record = argument(ctx, 3);
    GuestFrame frame(ctx, 0x60u);
    if (signed_of(count) < 7) {
        return;
    }

    call(rt, ctx, 0x08817FCCu, {frame.at(0x18u)});
    const u32 name = word(rt, frame.at(0x18u));
    if (name == 0u) call(rt, ctx, guest::null_object_check, {0x08C98D6Cu});
    const u32 id = call(rt, ctx, 0x08817A54u, {name});
    put(rt, frame.at(0x24u), id);
    call(rt, ctx, guest::holder_destroy, {frame.at(0x18u)});

    const u32 first = word(rt, record);
    if (first == 0u) call(rt, ctx, guest::null_object_check, {0x08C98D34u});
    const u32 first_table = word(rt, first);
    const u32 first_getter = word(rt, first_table + 0x50u);
    give_pair(ctx, first_getter, first_table);  // v0, v1 at the call: an empty getter returns them
    const GuestResult first_pair = call_full(rt, ctx, first_getter, {first});

    const u32 second = word(rt, record + 0x4u);
    if (second == 0u) call(rt, ctx, guest::null_object_check, {0x08C98D34u});
    const u32 second_value = call_virtual(rt, ctx, second, 0x4Cu, {second});
    put(rt, frame.at(0x20u), second_value);

    const u32 third = word(rt, record + 0x8u);
    if (third == 0u) call(rt, ctx, guest::null_object_check, {0x08C98D34u});
    const u32 third_table = word(rt, third);
    const u32 third_getter = word(rt, third_table + 0x50u);
    give_pair(ctx, third_getter, third_table);  // v0, v1 at the call: an empty getter returns them
    const GuestResult third_pair = call_full(rt, ctx, third_getter, {third});

    const u32 text_holder = word(rt, record + 0xCu);
    if (text_holder == 0u) call(rt, ctx, guest::null_object_check, {0x08C98D34u});
    call_virtual(rt, ctx, text_holder, 0xCu, {frame.at(0x14u), text_holder});
    const u32 text_result = call(rt, ctx, 0x08B20A54u, {0x08CE2A9Cu, word(rt, frame.at(0x14u)), 0u});
    const u32 text = word(rt, frame.at(0x14u));
    const u32 header = text - 0xCu;
    if (header != 0x08D74FD0u) {
        const u32 left = call(rt, ctx, 0x08B60804u, {text - 0x4u, 0xFFFFFFFFu});
        if (signed_of(left) <= 0) call(rt, ctx, 0x08B8542Cu, {header, frame.at(0x10u)});
    }

    const u32 fourth = word(rt, record + 0x10u);
    if (fourth == 0u) call(rt, ctx, guest::null_object_check, {0x08C98D34u});
    const u32 fourth_value = call_virtual(rt, ctx, fourth, 0x44u, {fourth});

    const u32 fifth = word(rt, record + 0x14u);
    u32 fifth_value = 0u;
    if (fifth != 0u) fifth_value = call_virtual(rt, ctx, fifth, 0x44u, {fifth});

    const u32 sixth = word(rt, record + 0x18u);
    if (sixth == 0u) call(rt, ctx, guest::null_object_check, {0x08C98D34u});
    const u32 sixth_value = call_virtual(rt, ctx, sixth, 0x3Cu, {sixth});

    put(rt, frame.at(0x0u), text_result);
    put(rt, frame.at(0x4u), fourth_value);
    put(rt, frame.at(0x8u), fifth_value);
    put(rt, frame.at(0xCu), sixth_value);
    const u32 name_id = word(rt, frame.at(0x24u));
    const u32 id_value = word(rt, name_id);
    const u32 flags = word(rt, frame.at(0x20u)) & 0xFFu;
    call(rt, ctx, 0x08818210u, {name_id, id_value, first_pair.v0, first_pair.v1, flags, argument(ctx, 5), third_pair.v0, third_pair.v1});
}

// Inserts (key = a2 & 0xFFFF, tag = t0) into the table at a1 (4-byte entries: key halfword, tag byte, up to 100, a zero key
// ends it): the last entry with that key and tag is replaced, or the entry is appended at the first zero key (or slot 100),
// shifting the entries after the replaced one down. Returns 1. With no match before a non-zero key at slot 99, slot 0 is dropped.
void func_0881AA94(Runtime &rt, AllegrexContext &ctx) {
    const u32 table = argument(ctx, 1);
    const u32 key = argument(ctx, 2) & 0xFFFFu;
    const u32 tag = argument(ctx, 4) & 0xFFu;
    u32 destination = 0u;
    s32 best = -1;
    u32 index = 0u;
    u32 cursor = table;
    u32 previous = table;
    u32 last = 0u;
    for (;;) {
        const u32 entry_key = u16_at(rt, cursor);
        previous = cursor;
        cursor += 4u;
        if (entry_key == key) {
            if (u8_at(rt, previous + 2u) == tag) best = static_cast<s32>(index);
        }
        if (entry_key == 0u) {
            last = index - 1u;
            if (best < 0) destination = previous;
            break;
        }
        if (index == 99u && best == -1) best = 0;
        index += 1u;
        if (index == 100u) {
            last = 0x63u;
            if (best < 0) destination = table + 0x18Cu;
            break;
        }
    }
    if (best >= 0 && static_cast<u32>(best) < index) {
        u32 out = table + (static_cast<u32>(best) * 4u);
        u32 in = out;
        const u32 count = index - static_cast<u32>(best);
        for (u32 k = 0u; k < count; ++k) {
            const u32 lo = u16_at(rt, in + 4u);
            const u32 hi = u16_at(rt, in + 6u);
            put16(rt, out, lo);
            put16(rt, out + 2u, hi);
            in += 4u;
            out += 4u;
        }
    }
    if (best >= 0) destination = table + (last * 4u);
    give(ctx, 1u);
    put8(rt, destination + 2u, argument(ctx, 4));
    put16(rt, destination, key);
}

// Sets destination (a0) up with 0x0881A774 and 0x0881A7AC(destination, word(source)) (a1), copies the first 0x30 bytes of
// source into it, then 0x08B79A88 copies word(destination) * 0x22 bytes from source + 0x30 to word(destination + 0x30).
// Returns source + 0x30 + word(destination) * 0x22.
void func_0881B660(Runtime &rt, AllegrexContext &ctx) {
    const u32 destination = argument(ctx, 0);
    const u32 source = argument(ctx, 1);
    GuestFrame frame(ctx, 0x10u);
    call(rt, ctx, 0x0881A774u, {destination});
    call(rt, ctx, 0x0881A7ACu, {destination, word(rt, source)});
    const u32 source_end = source + 0x30u;
    u32 from = source;
    u32 to = destination;
    if (((from | to) & 0x3u) == 0u) {
        do {
            const u32 word0 = word(rt, from), word1 = word(rt, from + 4u);
            const u32 word2 = word(rt, from + 8u), word3 = word(rt, from + 0xCu);
            put(rt, to, word0);
            put(rt, to + 4u, word1);
            put(rt, to + 8u, word2);
            put(rt, to + 0xCu, word3);
            from += 0x10u;
            to += 0x10u;
        } while (from != source_end);
    } else {
        do {
            const u32 word0 = unaligned_word(rt, from), word1 = unaligned_word(rt, from + 4u);
            const u32 word2 = unaligned_word(rt, from + 8u), word3 = unaligned_word(rt, from + 0xCu);
            put(rt, to, word0);
            put(rt, to + 4u, word1);
            put(rt, to + 8u, word2);
            put(rt, to + 0xCu, word3);
            from += 0x10u;
            to += 0x10u;
        } while (from != source_end);
    }
    const u32 count = word(rt, destination);
    call(rt, ctx, 0x08B79A88u, {word(rt, destination + 0x30u), source_end, count * 0x22u});
    const u32 final_count = word(rt, destination);
    give(ctx, source_end + final_count * 0x22u);
}

} // namespace st_08818F28_r43
} // namespace gt::game

GT_DECOMP(0x08818F28u, gt::game::st_08818F28_r43::func_08818F28, gt::ReturnKind::Word);
GT_DECOMP(0x0881AA94u, gt::game::st_08818F28_r43::func_0881AA94, gt::ReturnKind::Word);
GT_DECOMP(0x0881B660u, gt::game::st_08818F28_r43::func_0881B660, gt::ReturnKind::Word);
