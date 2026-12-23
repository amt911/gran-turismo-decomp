// Structured rewrites of functions from 0888A9B8 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_0888A9B8 {

using namespace gt::game::structured;

namespace {

// A big-endian word read into host order, or the reverse (`wsbw`).
static u32 swapped_028(u32 value) { return __builtin_bswap32(value); }

} // namespace

// Sets up entry `index` of the object from 16 bytes at `source`, two words and 16 colour-like values (chosen by the byte at
// +0x1C35). With a non-zero flag byte it also hands the entry to two lists and refills the 100 values of the index's block.
void func_0888A9B8(Runtime &rt, AllegrexContext &ctx) {
    const u32 object = argument(ctx, 0), index = argument(ctx, 1), source = argument(ctx, 2);
    const u32 field_18 = argument(ctx, 4), field_1C = argument(ctx, 5), flag = argument(ctx, 6) & 0xFFu;
    GuestFrame frame(ctx, 0x30u);
    const u32 entry = object + 168u * index + 0xD78u;
    call(rt, ctx, 0x08B7C830u, {entry, source, 0x10u});
    put(rt, entry + 0x18u, field_18);
    put(rt, entry + 0x1Cu, field_1C);
    put16(rt, entry + 0x14u, 0xFFFFu);
    put8(rt, entry + 0x11u, 0u);
    put8(rt, entry + 0x12u, 0u);
    put8(rt, entry + 0x13u, 0u);
    const auto current_value = [&] { return u8_at(rt, object + 0x1C35u) == 0u ? 0x481907FFu : 0xFFFFFFFFu; };
    const u32 head_value = current_value();
    put(rt, entry + 0x24u, 0u);
    put(rt, entry + 0x20u, head_value);
    u32 value = 0u;
    for (u32 i = 0u; i < 16u; ++i) {
        value = current_value();
        put(rt, entry + 0x28u + i * 4u, value);
        put(rt, entry + 0x68u + i * 4u, 0u);
    }
    if (flag != 0u) {
        const u32 row = object + 168u * index;
        call(rt, ctx, 0x0888A878u, {row + 0x1018u, entry});
        call(rt, ctx, 0x0888A878u, {row + 0x12B8u, entry});
        const u32 block = object + 432u * index + 0x1560u;
        put16(rt, block, 0u);
        put16(rt, block + 2u, 0u);
        put16(rt, block + 4u, 0u);
        for (u32 i = 0u; i < 100u; ++i) {
            value = current_value();
            put(rt, block + 0x1Cu + i * 4u, value);
        }
    }
    give(ctx, value);
}

// For each of the `count` halfword ids in `table`: passes the start type of `base` to the id's slot and refreshes the id's
// entry. Then sends one message of type 9 per id to the object at +0x18.
void func_0888B4E0(Runtime &rt, AllegrexContext &ctx) {
    const u32 object = argument(ctx, 0), base = argument(ctx, 1), table = argument(ctx, 2);
    const s32 count = signed_of(argument(ctx, 3));
    GuestFrame frame(ctx, 0xD0u);
    if (count <= 0) return;
    u32 cursor = table;
    s32 done = 0;
    do {
        const u32 pool = word(rt, object + 4u);
        const u32 id = u16_at(rt, cursor);
        const u32 slot_object = word(rt, pool + 0x620u);
        const u32 type = call(rt, ctx, guest::start_type, {base});
        call(rt, ctx, 0x088D2E78u, {slot_object, id, type});
        const u32 found = call(rt, ctx, 0x088DA788u, {word(rt, object + 4u), id});
        ++done;
        cursor += 2u;
        call(rt, ctx, 0x088D089Cu, {found});
    } while (count != done);

    cursor = table;
    done = 0;
    do {
        const u32 id = u16_at(rt, cursor);
        const u32 target = word(rt, object + 0x18u);
        put(rt, frame.at(8u), id);
        put(rt, frame.at(0u), 9u);
        ++done;
        cursor += 2u;
        give(ctx, id);
        call(rt, ctx, 0x088936A4u, {target, frame.at(0u)});
    } while (count != done);
}

// Runs the optional callback at +0x2C with (first, second, the word at +0x30), then sends message 0x1D carrying the three
// arguments to the object at +0x18.
void func_0888C03C(Runtime &rt, AllegrexContext &ctx) {
    const u32 object = argument(ctx, 0), first = argument(ctx, 1), second = argument(ctx, 2), third = argument(ctx, 3);
    GuestFrame frame(ctx, 0xC0u);
    const u32 callback = word(rt, object + 0x2Cu);
    give(ctx, callback);
    if (callback != 0u) call_pointer(rt, ctx, callback, {first, second, word(rt, object + 0x30u), third});
    const u32 target = word(rt, object + 0x18u);
    put(rt, frame.at(8u), first);
    put(rt, frame.at(0xCu), second);
    put(rt, frame.at(0x10u), third);
    put(rt, frame.at(0u), 0x1Du);
    give(ctx, 0x1Du);
    call(rt, ctx, 0x088936A4u, {target, frame.at(0u)});
}

// Collects those of the two ids whose entries qualify (flags clear, and for record flag 8 far enough from the other id's
// position and longer than it) and passes the list to the object's +0x70 virtual. v0 is 0 without record flags 0x18.
void func_0888E81C(Runtime &rt, AllegrexContext &ctx) {
    const u32 object = argument(ctx, 0), first = argument(ctx, 1), second = argument(ctx, 2);
    GuestFrame frame(ctx, 0x70u);
    const u32 record = call(rt, ctx, 0x0889417Cu, {word(rt, object + 0xCu)});
    const u32 flags = word(rt, record);
    const u32 enabled_byte = word(rt, word(rt, object + 4u) + 0x618u);
    if ((flags & 0x18u) == 0u) {
        give(ctx, 0u);
        return;
    }
    const u32 ids = frame.at(4u);
    put(rt, ids + 4u, 0xFFFFFFFFu);
    put(rt, ids, 0xFFFFFFFFu);
    give(ctx, 0xFFFFFFFFu);
    const u32 first_valid = call(rt, ctx, 0x088DB2C8u, {word(rt, object + 4u), first});
    put(rt, ids, first_valid != 0u ? first : word(rt, ids));
    const u32 second_valid = call(rt, ctx, 0x088DB2C8u, {word(rt, object + 4u), second});
    put(rt, ids + 4u, second_valid != 0u ? second : word(rt, ids + 4u));

    s32 collected = 0;
    for (u32 which = 0u; which != 2u; ++which) {
        const u32 id = word(rt, ids + which * 4u);
        if (signed_of(id) < 0) continue;
        const u32 entry = call(rt, ctx, 0x088DA788u, {word(rt, object + 4u), id});
        if (u8_at(rt, entry + 0x25u) != 0u) continue;
        if (u8_at(rt, entry + 0x27u) != 0u) continue;
        if (u8_at(rt, entry + 0x26u) != 0u) continue;
        if (u8_at(rt, enabled_byte) == 0u) continue;
        if ((word(rt, record) & 8u) == 0u) {
            ++collected;  // counted without storing the id
            continue;
        }
        const u32 position = entry + 0x1BCu;
        put(rt, frame.at(0x20u), position);
        const u32 other = call(rt, ctx, 0x088DA788u, {word(rt, object + 4u), which != 0u ? first : second, position});
        const u32 difference = frame.at(0xCu);
        const u32 other_position = other + 0x1BCu;
        const u32 x = word(rt, other_position);
        put(rt, frame.at(0x24u), other_position);
        put(rt, difference, x);
        const u32 y = word(rt, other_position + 4u);
        const u32 own_position = word(rt, frame.at(0x20u));
        put(rt, difference + 4u, y);
        put(rt, difference + 8u, word(rt, other_position + 8u));
        put(rt, difference + 0xCu, word(rt, other_position + 0xCu));
        call(rt, ctx, 0x08B4A8D4u, {difference, difference, own_position});
        const float distance = std::sqrt(call_float(rt, ctx, 0x08B4A744u, {difference})) * 216.0f;
        if (distance <= 30.0f) continue;
        const float own_length = std::sqrt(call_float(rt, ctx, 0x08B4A744u, {word(rt, frame.at(0x20u))}));
        const float other_length = std::sqrt(call_float(rt, ctx, 0x08B4A744u, {word(rt, frame.at(0x24u))}));
        if (own_length <= other_length) continue;
        put16(rt, frame.at(0u) + static_cast<u32>(collected) * 2u, id);
        ++collected;
    }
    give(ctx, 2u);
    if (collected <= 0) return;
    put8(rt, word(rt, word(rt, object + 4u) + 0x618u), 0u);
    call_virtual(rt, ctx, object, 0x70u,
                 {object, word(rt, object + 4u) + 4u, frame.at(0u), static_cast<u32>(collected), 0u, 0u});
}

// Teardown, only when the byte at +0x1D4 is set: destroys and frees the 4 objects at +0x1A0 and the 4 x 2 objects at
// +0x1B0, releases the block at +0x184 and clears the byte.
void func_0888EA68(Runtime &rt, AllegrexContext &ctx) {
    const u32 object = argument(ctx, 0);
    GuestFrame frame(ctx, 0x30u);
    const u32 active = u8_at(rt, object + 0x1D4u);
    give(ctx, active);
    if (active == 0u) return;
    for (u32 i = 0u; i < 4u; ++i) {
        const u32 slot = object + 0x1A0u + i * 4u;
        const u32 held = word(rt, slot);
        if (held == 0u) continue;
        call(rt, ctx, 0x088A7548u, {held});
        call(rt, ctx, 0x08B64654u, {held});
        put(rt, slot, 0u);
    }
    for (u32 row = 0u; row < 4u; ++row) {
        for (u32 column = 0u; column < 2u; ++column) {
            const u32 slot = object + 0x1B0u + row * 8u + column * 4u;
            const u32 held = word(rt, slot);
            if (held == 0u) continue;
            call(rt, ctx, 0x088978B4u, {held});
            call(rt, ctx, 0x08B64654u, {held});
            put(rt, slot, 0u);
        }
    }
    const u32 block = word(rt, object + 0x184u);
    if (block != 0u) {
        call(rt, ctx, 0x08B61FC0u, {block});
        put(rt, object + 0x184u, 0u);
    }
    put8(rt, object + 0x1D4u, 0u);
}

// Validates a replay header (big-endian, magic "RPLY"): 1 when its stored values match the ones the game computes now,
// 0 otherwise or for a null header.
void func_0888FC28(Runtime &rt, AllegrexContext &ctx) {
    const u32 record = argument(ctx, 0);
    GuestFrame frame(ctx, 0x40u);
    if (record == 0u) {
        give(ctx, 0u);
        return;
    }
    const u32 stored_key = word(rt, record + 0xD8u);
    const u32 value_98 = call(rt, ctx, 0x088D4800u);
    const u32 value_9C = call(rt, ctx, 0x0888F390u);
    const u32 value_A8 = call(rt, ctx, 0x08894020u);
    const u32 value_B8 = call(rt, ctx, 0x088A1978u);
    const u32 value_C0 = call(rt, ctx, 0x088A6C78u);
    const u32 value_C4 = call(rt, ctx, 0x088A1954u);
    const u32 value_E4 = call(rt, ctx, 0x088D06A4u);
    const u32 value_C8 = call(rt, ctx, 0x08898874u, {swapped_028(stored_key)});
    const u32 value_D0 = call(rt, ctx, 0x088975C8u);
    const u32 value_D4 = call(rt, ctx, 0x08898230u);
    const auto field = [&](u32 offset) { return swapped_028(word(rt, record + offset)); };
    const auto matches = [&] {
        if (field(0u) != 0x52504C59u) return false;
        if (call(rt, ctx, 0x0888FC14u, {record, 0u}) == 0u) return false;
        const s32 limit = signed_of(call(rt, ctx, 0x088A364Cu, {argument(ctx, 0), 0u}));
        if (limit < signed_of(field(0x10u))) return false;
        if (value_98 != field(0x98u) || value_9C != field(0x9Cu) || value_A8 != field(0xA8u)) return false;
        if (value_B8 != field(0xB8u) || value_C0 != field(0xC0u) || value_C4 != field(0xC4u)) return false;
        const u32 optional = field(0xE4u);
        if (optional != 0u && value_E4 != optional) return false;
        return value_C8 == field(0xC8u) && value_D0 == field(0xD0u) && value_D4 == field(0xD4u);
    };
    const u32 valid = matches() ? 1u : 0u;
    give(ctx, valid);
}

// Looks up item `item` of the record found for (object, key) and hands its id and car code to `target`; returns 1 on
// success and 0 otherwise.
void func_08890330(Runtime &rt, AllegrexContext &ctx) {
    const u32 object = argument(ctx, 0), key = argument(ctx, 1);
    const s32 item = signed_of(argument(ctx, 2));
    const u32 target = argument(ctx, 3);
    GuestFrame frame(ctx, 0x30u);
    const u32 selection = frame.at(0u);
    call(rt, ctx, 0x088A79ACu, {selection, 0u});
    const auto apply = [&] {
        if (call(rt, ctx, 0x088902ECu, {object, key, selection}) == 0u) return false;
        const u32 record = call(rt, ctx, 0x0888FEF0u, {object, key});
        if (record == 0u) return false;
        if (item >= signed_of(call(rt, ctx, 0x0888FE78u, {object, key}))) return false;
        const u32 items = swapped_028(word(rt, record + 0x14u));
        const u32 id = word(rt, items + static_cast<u32>(item) * 16u);
        const u64 code = call_wide(rt, ctx, guest::car_code, {selection});
        call(rt, ctx, 0x08897F60u,
             {target, swapped_028(id), static_cast<u32>(code), static_cast<u32>(code >> 32)});
        return true;
    };
    const u32 success = apply() ? 1u : 0u;
    call(rt, ctx, 0x088A7548u, {selection});
    give(ctx, success);
}

// Compacts the data of the two record tables (+0xE8 and +0xF0) of the object's big-endian header so that each block
// follows the previous one, and takes the consumed bytes off the size at +0xC. A header with +4 zero is set up and
// finished around it.
void func_08890788(Runtime &rt, AllegrexContext &ctx) {
    const u32 object = argument(ctx, 0);
    GuestFrame frame(ctx, 0x40u);
    const u32 header = word(rt, object);
    const bool fresh = word(rt, header + 4u) == 0u;
    if (fresh) call(rt, ctx, 0x08890068u, {object});

    u32 total = 0u;
    u32 end = 0u;  // where the previous record's routine stopped
    const auto compact = [&](u32 table, u32 stride, u32 routine) {
        const s32 first_count = signed_of(swapped_028(word(rt, table)));
        u32 record = swapped_028(word(rt, table + 4u));
        if (first_count <= 0) return;
        s32 index = 0;
        do {
            if (index > 0 || end != 0u) {
                const u32 source = swapped_028(word(rt, record + 8u));
                const u32 size = swapped_028(word(rt, record + 0xCu));
                call(rt, ctx, guest::memmove, {end, source, size});
                put(rt, record + 8u, swapped_028(end));
            }
            end = call(rt, ctx, routine, {record, frame.at(0u)});
            total += word(rt, frame.at(0u));
            record += stride;
            ++index;
        } while (index < signed_of(swapped_028(word(rt, table))));
    };
    compact(header + 0xE8u, 0x20u, 0x0888FE08u);
    compact(header + 0xF0u, 0x10u, 0x0888FE40u);

    const u32 size = swapped_028(swapped_028(word(rt, header + 0xCu)) - total);
    put(rt, header + 0xCu, size);
    give(ctx, size);
    if (fresh) call(rt, ctx, 0x08890554u, {object});
}

// Fills the big-endian structure of the object: `value` at +0xE0, the byte `option` at +0x64, a 64-bit value at +0x18,
// and copies 17 words of the record chosen by (group, item). Returns that record's +0x7C word byte-reversed.
void func_08890D80(Runtime &rt, AllegrexContext &ctx) {
    const u32 object = argument(ctx, 0), value = argument(ctx, 1), group = argument(ctx, 2), item = argument(ctx, 3);
    const u32 option = argument(ctx, 4);
    GuestFrame frame(ctx, 0x20u);
    call(rt, ctx, 0x08890CC8u, {object, value, group, item, option});
    const u32 structure = call(rt, ctx, 0x0888F548u, {object});
    put(rt, structure + 0x64u, swapped_028(option & 0xFFu));
    put(rt, structure + 0xE0u, swapped_028(value));
    const u64 stamp = call_wide(rt, ctx, 0x08B2DEE4u);
    put(rt, structure + 0x18u, swapped_028(static_cast<u32>(stamp >> 32)));
    put(rt, structure + 0x1Cu, swapped_028(static_cast<u32>(stamp)));
    call(rt, ctx, 0x08890068u, {object});
    const u32 header = call(rt, ctx, 0x0889095Cu, {object, 0u});
    const u32 stored_destination = word(rt, header + 0xCu);
    const u32 record = call(rt, ctx, 0x088DF13Cu, {group, item});
    const u32 field_7C = word(rt, record + 0x7Cu);
    const u32 destination = swapped_028(stored_destination);
    put(rt, destination + 0x7Cu, field_7C);
    for (u32 i = 0u; i < 16u; ++i) put(rt, destination + 0x80u + i * 4u, word(rt, record + 0x80u + i * 4u));
    // +0x7C is read again after the store to +0x78: the two may overlap.
    const u32 first = swapped_028(word(rt, record + 0x7Cu));
    put(rt, structure + 0x78u, first);
    const u32 second = swapped_028(word(rt, record + 0x7Cu));
    put16(rt, structure + 0x70u, 0xFFFFu);
    put(rt, structure + 0x88u, second);
    give(ctx, first);
}

} // namespace st_0888A9B8
} // namespace gt::game

GT_DECOMP(0x0888A9B8u, gt::game::st_0888A9B8::func_0888A9B8, gt::ReturnKind::Word);
GT_DECOMP(0x0888B4E0u, gt::game::st_0888A9B8::func_0888B4E0, gt::ReturnKind::Word);
GT_DECOMP(0x0888C03Cu, gt::game::st_0888A9B8::func_0888C03C, gt::ReturnKind::Word);
GT_DECOMP(0x0888E81Cu, gt::game::st_0888A9B8::func_0888E81C, gt::ReturnKind::Word);
GT_DECOMP(0x0888EA68u, gt::game::st_0888A9B8::func_0888EA68, gt::ReturnKind::Word);
GT_DECOMP(0x0888FC28u, gt::game::st_0888A9B8::func_0888FC28, gt::ReturnKind::Word);
GT_DECOMP(0x08890330u, gt::game::st_0888A9B8::func_08890330, gt::ReturnKind::Word);
GT_DECOMP(0x08890788u, gt::game::st_0888A9B8::func_08890788, gt::ReturnKind::Word);
GT_DECOMP(0x08890D80u, gt::game::st_0888A9B8::func_08890D80, gt::ReturnKind::Word);
