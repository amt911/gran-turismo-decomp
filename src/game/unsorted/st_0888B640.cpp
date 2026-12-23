// Structured rewrites of functions from 0888B640 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_0888B640 {

using namespace gt::game::structured;

namespace {

// Posts message 0xF with two words (a1 at +8, a2 at +0xC) to the object at self+0x18 through 0x088936A4.
static void post_message_720(Runtime &rt, AllegrexContext &ctx, const GuestFrame &frame, u32 self, u32 id) {
    put(rt, frame.at(0u), id);
    give(ctx, id);
    call(rt, ctx, 0x088936A4u, {word(rt, self + 0x18u), frame.at(0u)});
}

} // namespace

// Sends message 0xF to the object at self+0x18: word +8 = a1, word +0xC = a2.
void func_0888B640(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    GuestFrame frame(ctx, 0xB0u);
    put(rt, frame.at(8u), argument(ctx, 1));
    put(rt, frame.at(0xCu), argument(ctx, 2));
    post_message_720(rt, ctx, frame, self, 0xFu);
}

// Sends message 0x17 to the object at self+0x18: word +0x10 = a1, +8 = a2, +0xC = a3.
void func_0888B828(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    GuestFrame frame(ctx, 0xB0u);
    put(rt, frame.at(0x10u), argument(ctx, 1));
    put(rt, frame.at(8u), argument(ctx, 2));
    put(rt, frame.at(0xCu), argument(ctx, 3));
    post_message_720(rt, ctx, frame, self, 0x17u);
}

// Sends message 0x16 to the object at self+0x18: word +8 = a1, word +0xC = a2.
void func_0888BAC0(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    GuestFrame frame(ctx, 0xB0u);
    put(rt, frame.at(8u), argument(ctx, 1));
    put(rt, frame.at(0xCu), argument(ctx, 2));
    post_message_720(rt, ctx, frame, self, 0x16u);
}

// Moves the selection of self (only in state +0x1C == 1) from `from` (a1) to `to` (a2), using the view at +4 and the list
// at +0x14.
void func_0888BAF0(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    const u32 from = argument(ctx, 1);
    const u32 to = argument(ctx, 2);
    u32 target = 0u;
    u32 first = 0u;
    u32 second = 0u;
    {
        GuestFrame frame(ctx, 0x10u);
        give(ctx, 1u);
        if (word(rt, self + 0x1Cu) != 1u) return;
        if (signed_of(to) < 0) {
            target = 0x088DA964u;
            first = word(rt, self + 4u);
            second = from;
        } else if (to == from) {
            target = 0x08891E08u;
            first = word(rt, self + 0x14u);
            second = 0u;
        } else {
            call(rt, ctx, 0x08891E08u, {word(rt, self + 0x14u), 1u});
            call(rt, ctx, 0x08892678u, {word(rt, self + 0x14u)});
            const u32 cursor = call(rt, ctx, 0x08891644u, {word(rt, self + 0x14u)});
            const u32 row = call(rt, ctx, 0x08891488u, {cursor});
            if (signed_of(row) >= 0) {
                target = 0x088DA8DCu;
                first = word(rt, self + 4u);
                second = row;
            } else {
                if (call(rt, ctx, 0x08891624u, {word(rt, self + 0x14u)}) == 0u) return;
                const u32 item = call(rt, ctx, 0x088DA788u, {word(rt, self + 4u), from});
                if (s32_at(rt, item + 0x14u) <= 0) return;
                if (call(rt, ctx, 0x088915A8u, {word(rt, self + 0x14u)}) == 0u) return;
                target = 0x088DA8DCu;
                first = word(rt, self + 4u);
                second = to;
            }
        }
    }
    tail_call(ctx, target, {first, second, argument(ctx, 2)});
}

// Closes the screen of self: stops the list by the state at +0x1C, resets the slots of every entry unless the race is
// endless, sends message 5 to +0x18 and runs the callback at +0x24 with +0x30.
void func_0888BC00(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    GuestFrame frame(ctx, 0xC0u);
    const u32 state = word(rt, self + 0x1Cu);
    give(ctx, 2u);
    if (state == 2u) {
        call(rt, ctx, 0x08891560u, {word(rt, self + 0x14u)});
    } else {
        give(ctx, 1u);
        if (state == 1u) call(rt, ctx, 0x08891EF8u, {word(rt, self + 0x14u), 0u});
    }
    call(rt, ctx, 0x089178ACu, {word(rt, self + 8u)});
    if (call(rt, ctx, guest::endless, {word(rt, self + 4u) + 4u}) == 0u) {
        const s32 count = signed_of(call(rt, ctx, 0x088D9F80u, {word(rt, self + 4u)}));
        for (s32 index = 0; index < count; ++index) {
            const u32 object = call(rt, ctx, 0x088DA588u, {word(rt, self + 4u), static_cast<u32>(index)});
            if (object == 0u) continue;
            call_virtual(rt, ctx, object, 0x1Cu, {object, 1u});
            call_virtual(rt, ctx, object, 0x18u, {object, 1u, 0x32u});
        }
    }
    put(rt, frame.at(0u), 5u);
    give(ctx, 5u);
    call(rt, ctx, 0x088936A4u, {word(rt, self + 0x18u), frame.at(0u)});
    const u32 callback = word(rt, self + 0x24u);
    give(ctx, callback);
    if (callback != 0u) call_pointer(rt, ctx, callback, {word(rt, self + 0x30u)});
}

// Sends message 0x20 to the object at self+0x18: word +8 = a1.
void func_0888C0B8(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    GuestFrame frame(ctx, 0xB0u);
    put(rt, frame.at(8u), argument(ctx, 1));
    post_message_720(rt, ctx, frame, self, 0x20u);
}

// When entry `key` (a1) of self is flagged 0x20 and idle, and `value` (a2) is one of three named ids, clears the pending
// byte and runs self's virtual slot 0x70 for that key.
void func_0888C0E4(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    const u32 key = argument(ctx, 1);
    const u32 value = argument(ctx, 2);
    GuestFrame frame(ctx, 0x30u);
    const u32 flags = call(rt, ctx, 0x0889417Cu, {word(rt, self + 0xCu), key, value});
    const u32 flag_bits = word(rt, flags);
    const u32 pending = word(rt, word(rt, self + 4u) + 0x618u);
    if ((flag_bits & 0x20u) == 0u) return;
    const u32 entry = call(rt, ctx, 0x088DA788u, {word(rt, self + 4u), key});
    for (const u32 offset : {0x25u, 0x27u, 0x26u}) {
        const u32 busy = u8_at(rt, entry + offset);
        give(ctx, busy);
        if (busy != 0u) return;
    }
    const u32 waiting = u8_at(rt, pending);
    give(ctx, waiting);
    if (waiting == 0u) return;
    if (call(rt, ctx, 0x088DB2C8u, {word(rt, self + 4u), key}) == 0u) return;
    const u32 index = call(rt, ctx, 0x088E0BE4u, {word(rt, self + 4u), value});
    if (index != call(rt, ctx, 0x088DAF90u, {word(rt, self + 4u), 0x08CA0770u}) &&
        index != call(rt, ctx, 0x088DAF90u, {word(rt, self + 4u), 0x08CA0778u}) &&
        index != call(rt, ctx, 0x088DAF90u, {word(rt, self + 4u), 0x08CA0780u}))
        return;
    put16(rt, frame.at(0u), key);
    put8(rt, word(rt, word(rt, self + 4u) + 0x618u), 0u);
    call_virtual(rt, ctx, self, 0x70u, {self, word(rt, self + 4u) + 4u, frame.at(0u), 1u, 0u, 0u});
}

// Forwards (a1, a2, 1) to 0x088D08E0; then, in state +0x1C == 1 with the flag a3 set and `value` (a2) below the limit of
// the table, tail calls 0x088D2594(table, value, 0).
void func_0888C228(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    const u32 object = argument(ctx, 1);
    const u32 value = argument(ctx, 2);
    const u32 flag = argument(ctx, 3) & 0xFFu;
    u32 table = 0u;
    {
        GuestFrame frame(ctx, 0x10u);
        call(rt, ctx, 0x088D08E0u, {object, value, 1u});
        give(ctx, 1u);
        if (word(rt, self + 0x1Cu) != 1u) return;
        table = word(rt, word(rt, self + 4u) + 0x618u);
        give(ctx, table + 0x22Cu);
        if (flag == 0u) return;
        const bool below = value < word(rt, table + 0x230u);
        give(ctx, below ? 1u : 0u);
        if (!below) return;
    }
    tail_call(ctx, 0x088D2594u, {table, value, 0u});
}

// Two differences for entry a1 of self: (object word - table word, table word - record word), from the pair at table+0x210
// when the selector a2 is 1, else from the 12-byte entry picked by record+0x30. A nonzero a3 reverses both.
void func_0888CAFC(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    const u32 key = argument(ctx, 1);
    const u32 selector = argument(ctx, 2) & 0xFFu;
    const u32 reverse = argument(ctx, 3) & 0xFFu;
    GuestFrame frame(ctx, 0x20u);
    const u32 world = word(rt, self + 4u);
    const u32 table = word(rt, world + 0x618u);
    const u32 record = call(rt, ctx, 0x088DA788u, {world, key});
    u32 table_time = 0u;
    u32 object_word = 0u;
    u32 table_word = 0u;
    if (selector == 1u) {
        table_time = word(rt, table + 0x214u);
        table_word = word(rt, table + 0x210u);
        object_word = word(rt, record + 0x70u);
    } else {
        const u32 index = word(rt, record + 0x30u);
        const u32 entry = table + index * 12u;
        table_time = word(rt, entry + 0x14u);
        object_word = word(rt, record + index * 4u + 0x100u);
        table_word = word(rt, entry + 0x10u);
    }
    const u32 record_word = word(rt, record + 0x14u);
    if (reverse == 0u)
        give_pair(ctx, object_word - table_word, table_time - record_word);
    else
        give_pair(ctx, table_word - object_word, record_word - table_time);
}

// For each of the `count` (a3) halfword entry ids at a2: sets up the entry's record and, for entries of the group of
// `query` (a1), builds two pairs of differences and offers them to every item of self+8.
void func_0888CBAC(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    const u32 query = argument(ctx, 1);
    u32 ids = argument(ctx, 2);
    const u32 count = argument(ctx, 3);
    GuestFrame frame(ctx, 0x70u);
    const u32 table = word(rt, word(rt, self + 4u) + 0x618u);
    put(rt, frame.at(0x24u), table);
    const u32 enabled = u8_at(rt, table);
    give(ctx, enabled);
    if (enabled == 0u || signed_of(count) <= 0) return;
    for (u32 done = 0u; done != count; ++done, ids += 2u) {
        const u32 id = u16_at(rt, ids);
        const u32 entity = call(rt, ctx, 0x088DA788u, {word(rt, self + 4u), id});
        if (call(rt, ctx, 0x088DD0E4u, {word(rt, self + 4u), id}) == 0u &&
            call(rt, ctx, 0x088DC858u, {word(rt, self + 4u), id}) == 0u) {
            const u32 second = word(rt, entity + 0x140u);
            const u32 third = word(rt, entity + 0x14u);
            put(rt, frame.at(0u), id);
            put(rt, frame.at(4u), second);
            put(rt, frame.at(8u), third);
            const u32 key = call(rt, ctx, 0x088D26B4u, {word(rt, frame.at(0x24u)), frame.at(0u), word(rt, entity + 0x30u)});
            put(rt, entity + 0x38u, key);
            const u32 records = word(rt, self + 0x34u);
            give(ctx, records);
            if (records != 0u && s32_at(rt, entity + 0x14u) > 0) {
                const u32 object = call(rt, ctx, 0x088DCD28u, {word(rt, self + 4u), id});
                const u32 method = word(rt, word(rt, object) + 0x1Cu);
                give(ctx, method);
                const float speed = call_float(rt, ctx, method, {object});
                const u32 base = word(rt, self + 0x34u);
                const u32 level = word(rt, entity + 0x2Cu);
                const u32 entry = base + id * 168u + 0xD78u;
                put8(rt, entry + 0x13u, level);
                put8(rt, entry + 0x11u, 1u);
                put8(rt, entry + 0x12u, 0u);
                const u32 row = entry + (level - 1u) * 4u;
                const u32 position = word(rt, entity + 0x14u);
                put16(rt, entry + 0x14u, position);
                const u32 built = call(rt, ctx, 0x088D09A8u, {entity, level - 1u});
                const s32 scaled = gt::trunc_word(speed * float_of(0x40666666u));
                put(rt, row + 0x28u, built);
                put(rt, row + 0x68u, static_cast<u32>(static_cast<s32>(static_cast<s16>(scaled))));
                call(rt, ctx, 0x0888AD94u, {word(rt, self + 0x34u), id, entry});
                const u32 target = call(rt, ctx, 0x088DA7F0u, {word(rt, self + 4u), id});
                call(rt, ctx, 0x088D0580u, {target, word(rt, entity + 0x30u)}, {speed});
            }
        }
        const u32 group = call(rt, ctx, 0x088DCEACu, {word(rt, self + 4u), id});
        if (group != call(rt, ctx, 0x088D4FC0u, {query})) continue;
        if (call(rt, ctx, 0x088DC858u, {word(rt, self + 4u), id}) != 0u) continue;
        for (u32 offset = 0xCu; offset != 0x1Cu; offset += 4u) put(rt, frame.at(offset), 0u);
        const u32 other = call(rt, ctx, 0x088DA788u, {word(rt, self + 4u), id});
        if (s32_at(rt, other + 0x14u) <= 0) continue;
        const u32 reference = word(rt, entity + word(rt, entity + 0x30u) * 4u + 0xC0u);
        put(rt, frame.at(0x20u), reference);
        if (call(rt, ctx, guest::race_type, {query}) == 0u) {
            if (word(rt, entity + 0x38u) != 0u) {
                const u64 gap = call_wide(rt, ctx, 0x0888CAFCu, {self, id, 0u, 0u});
                const u32 low = static_cast<u32>(gap), high = static_cast<u32>(gap >> 32);
                put(rt, frame.at(0xCu), low);
                put(rt, frame.at(0x10u), high);
                if (signed_of(high) > 0) {
                    put(rt, frame.at(0xCu), 0u);
                    put(rt, frame.at(0x10u), 0u);
                }
            }
            if (call(rt, ctx, 0x088DA1C8u, {word(rt, self + 4u), id}) == 1u) {
                const u64 gap = call_wide(rt, ctx, 0x0888CAFCu, {self, id, 0u, 1u});
                put(rt, frame.at(0x14u), static_cast<u32>(gap));
                put(rt, frame.at(0x18u), static_cast<u32>(gap >> 32));
            }
        } else if (call(rt, ctx, 0x088DF324u, {word(rt, self + 4u), id, 0u}) != 0x481907FFu) {
            const u32 world = word(rt, self + 4u);
            const u32 kind = word(rt, entity + 0x30u);
            const u32 row = word(rt, world + 0x618u) + kind * 12u;
            const u32 time = word(rt, entity + kind * 4u + 0xC0u);
            put(rt, frame.at(0xCu), time - word(rt, row + 0x23Cu));
        }
        u32 mode = word(rt, self + 0x1Cu);
        give(ctx, mode);
        bool idle = false;
        if (mode != 2u) {
            const u32 result = call(rt, ctx, 0x08917898u, {word(rt, self + 8u)});
            mode = word(rt, self + 0x1Cu);
            idle = result == 0u;
        }
        if (mode == 2u && call(rt, ctx, 0x088D4DB8u, {query}) == 1u) {
            put(rt, frame.at(0xCu), 0u);
            put(rt, frame.at(0x14u), 0u);
            put(rt, frame.at(0x10u), 0u);
            put(rt, frame.at(0x18u), 0u);
        } else if (!idle) {
            continue;
        }
        for (s32 item = 0; item < signed_of(call(rt, ctx, 0x08917840u, {word(rt, self + 8u)})); ++item) {
            const u32 slot = static_cast<u32>(item);
            if (call(rt, ctx, 0x08918438u, {word(rt, self + 8u), id, slot}) != 0u)
                call(rt, ctx, 0x0888B24Cu, {self, slot, word(rt, frame.at(0x20u)), frame.at(0xCu)});
            const u32 level = word(rt, entity + 0x2Cu);
            const u32 world = word(rt, self + 4u);
            const u32 leader = word(rt, word(rt, world + 0x618u) + level * 12u);
            if (call(rt, ctx, 0x08918438u, {word(rt, self + 8u), leader, slot}) != 0u &&
                word(rt, frame.at(0x18u)) == 0u)
                call(rt, ctx, 0x0888B24Cu, {self, slot, 0u, frame.at(0x14u)});
        }
        give(ctx, 0u);
    }
}

// Like 0x0888C0E4 for the flag bits 0x40 or 4 of entry `key` (a1) and no name test; with bit 4 set, `time` (f12) divided by
// the object's virtual slot 0x10 must also reach 5.0.
void func_0888E62C(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    const u32 key = argument(ctx, 1);
    const float time = float_argument(ctx, 0);
    GuestFrame frame(ctx, 0x40u);
    const u32 flags = call(rt, ctx, 0x0889417Cu, {word(rt, self + 0xCu), key});
    const u32 flag_bits = word(rt, flags);
    const u32 pending = word(rt, word(rt, self + 4u) + 0x618u);
    give(ctx, flag_bits & 0x40u);
    if ((flag_bits & 0x40u) == 0u) {
        give(ctx, flag_bits & 4u);
        if ((flag_bits & 4u) == 0u) return;
    }
    const u32 entry = call(rt, ctx, 0x088DA788u, {word(rt, self + 4u), key});
    for (const u32 offset : {0x25u, 0x27u, 0x26u}) {
        const u32 busy = u8_at(rt, entry + offset);
        give(ctx, busy);
        if (busy != 0u) return;
    }
    const u32 waiting = u8_at(rt, pending);
    give(ctx, waiting);
    if (waiting == 0u) return;
    if (call(rt, ctx, 0x088DB2C8u, {word(rt, self + 4u), key}) == 0u) return;
    const u32 object = call(rt, ctx, 0x088DCD28u, {word(rt, self + 4u), key});
    const u32 method = word(rt, word(rt, object) + 0x10u);
    give(ctx, method);
    const float duration = call_float(rt, ctx, method, {object});
    const u32 timed = word(rt, flags) & 4u;
    give(ctx, timed);
    if (timed != 0u && !(5.0f <= time / duration)) return;
    put16(rt, frame.at(0u), key);
    put8(rt, word(rt, word(rt, self + 4u) + 0x618u), 0u);
    call_virtual(rt, ctx, self, 0x70u, {self, word(rt, self + 4u) + 4u, frame.at(0u), 1u, 0u, 0u});
}

// Returns the word at [row a1][column a2] of the two-column table at +0x1B0 of the block self (a0) points to.
void func_0888EBF4(Runtime &rt, AllegrexContext &ctx) {
    const u32 table = word(rt, argument(ctx, 0));
    const u32 row = argument(ctx, 1);
    const u32 column = argument(ctx, 2);
    give(ctx, word(rt, table + (row * 2u + column) * 4u + 0x1B0u));
}

} // namespace st_0888B640
} // namespace gt::game

GT_DECOMP(0x0888B640u, gt::game::st_0888B640::func_0888B640, gt::ReturnKind::Word);
GT_DECOMP(0x0888B828u, gt::game::st_0888B640::func_0888B828, gt::ReturnKind::Word);
GT_DECOMP(0x0888BAC0u, gt::game::st_0888B640::func_0888BAC0, gt::ReturnKind::Word);
GT_DECOMP(0x0888BAF0u, gt::game::st_0888B640::func_0888BAF0, gt::ReturnKind::Word);
GT_DECOMP(0x0888BC00u, gt::game::st_0888B640::func_0888BC00, gt::ReturnKind::Word);
GT_DECOMP(0x0888C0B8u, gt::game::st_0888B640::func_0888C0B8, gt::ReturnKind::Word);
GT_DECOMP(0x0888C0E4u, gt::game::st_0888B640::func_0888C0E4, gt::ReturnKind::Word);
GT_DECOMP(0x0888C228u, gt::game::st_0888B640::func_0888C228, gt::ReturnKind::Word);
GT_DECOMP(0x0888CAFCu, gt::game::st_0888B640::func_0888CAFC, gt::ReturnKind::DoubleWord);
GT_DECOMP(0x0888CBACu, gt::game::st_0888B640::func_0888CBAC, gt::ReturnKind::Word);
GT_DECOMP(0x0888E62Cu, gt::game::st_0888B640::func_0888E62C, gt::ReturnKind::Word);
GT_DECOMP(0x0888EBF4u, gt::game::st_0888B640::func_0888EBF4, gt::ReturnKind::Word);
