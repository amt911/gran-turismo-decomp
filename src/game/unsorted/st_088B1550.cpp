// Structured rewrites of functions from 088B1550 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_088B1550 {

using namespace gt::game::structured;

// Hands the two words at record+0 and record+4 to object's virtual 0x30, each with a 4-byte descriptor built from the flag bytes
// at record+0x14 (bit 0x10 added when record+0xC is 0) and record+0x15. A null object does nothing.
void func_088B1550(Runtime &rt, AllegrexContext &ctx) {
    const u32 object = argument(ctx, 0);
    const u32 record = argument(ctx, 1);
    GuestFrame frame(ctx, 0x40u);
    const u32 first = frame.at(0u);
    const u32 second = frame.at(0xCu);
    if (object == 0u) {
        give(ctx, 0x08CC0000u);
        return;
    }
    u32 flags = u8_at(rt, record + 0x14u);
    if (word(rt, record + 0xCu) == 0u) flags |= 0x10u;
    const u32 table = word(rt, object);
    put8(rt, first + 8u, flags);
    put(rt, first + 4u, 4u);
    put(rt, first, 0x08CC3060u);
    call_virtual(rt, ctx, object, 0x30u, {object, word(rt, record), first, table});
    const u32 second_flags = u8_at(rt, record + 0x15u);
    put(rt, second + 4u, 4u);
    put(rt, second, 0x08CC3060u);
    put8(rt, second + 8u, second_flags);
    call_virtual(rt, ctx, object, 0x30u, {object, word(rt, record + 4u), second});
    put(rt, first, 0x08CC3030u);
    put(rt, second, 0x08CC3030u);
}

// Maps a kind to a class: 2 gives 2, 1 and 3 give 1, anything else 0.
void func_088B16A4(Runtime &rt, AllegrexContext &ctx) {
    (void)rt;
    switch (argument(ctx, 0)) {
    case 2u:
        give(ctx, 2u);
        break;
    case 1u:
    case 3u:
        give(ctx, 1u);
        break;
    default:
        give(ctx, 0u);
        break;
    }
}

// Entry `index` of the four words at object+0x2CC; an index of 4 or more reads entry 0.
void func_088B18C0(Runtime &rt, AllegrexContext &ctx) {
    const u32 object = argument(ctx, 0);
    u32 index = argument(ctx, 1);
    if (index >= 4u) index = 0u;
    give(ctx, word(rt, object + 0x2CCu + index * 4u));
}

// Asks other (virtual 0x24) for a record and passes its word +0x20, object+4 and 0x4000 on to 0x08AF1DE0.
void func_088B18D8(Runtime &rt, AllegrexContext &ctx) {
    const u32 object = argument(ctx, 0);
    const u32 other = argument(ctx, 1);
    if (other == 0u) return;
    u32 record;
    {
        GuestFrame frame(ctx, 0x10u);
        record = call_virtual(rt, ctx, other, 0x24u, {other});
    }
    if (record == 0u) return;
    tail_call(ctx, 0x08AF1DE0u, {word(rt, record + 0x20u), object + 4u, 0x4000u});
}

// 1 when one of the first (at most two) points of other (virtual 0x10) passes a distance test against the segment that object's
// shape sweeps for that point, else 0.
void func_088B1C94(Runtime &rt, AllegrexContext &ctx) {
    const u32 object = argument(ctx, 0);
    const u32 other = argument(ctx, 1);
    GuestFrame frame(ctx, 0xB0u);
    if (object == 0u || call_virtual(rt, ctx, object, 8u, {object}) == 0u || other == 0u) {
        give(ctx, 0u);
        return;
    }
    const u32 owner = call_virtual(rt, ctx, object, 0x20u, {object});
    s32 count = signed_of(call_virtual(rt, ctx, other, 8u, {other}));
    if (owner == 0u || count <= 0 || call_virtual(rt, ctx, object, 0x18u, {object, 9u}) == 0u ||
        call_virtual(rt, ctx, object, 0x18u, {object, 8u}) == 0u) {
        give(ctx, 0u);
        return;
    }
    if (count >= 3) count = 2;

    const u32 point = frame.at(0u);
    const u32 position = frame.at(0x10u);
    const u32 query = frame.at(0x28u);
    s32 index = 0;
    do {
        const u32 found = call_virtual(rt, ctx, other, 0x10u, {other, static_cast<u32>(index), point});
        ++index;
        if (found == 0u) continue;

        put(rt, position + 8u, word(rt, point));
        put(rt, position + 0x10u, word(rt, point + 8u));
        put(rt, position, 0u);
        put(rt, position + 4u, 0u);
        put(rt, position + 0xCu, word(rt, point + 4u));
        const float height = call_float(rt, ctx, word(rt, word(rt, owner) + 8u), {owner, position});

        const float negated_z = -float_at(rt, point + 8u);
        const u32 table = word(rt, object);
        const float y = float_at(rt, point + 4u);
        put_float(rt, query + 0x10u, height);
        const float x = float_at(rt, point);
        put_float(rt, query + 0x2Cu, negated_z);
        put_float(rt, query + 0x28u, x);
        put_float(rt, query + 0x30u, y);
        put_float(rt, point + 8u, y);
        put_float(rt, point + 4u, negated_z);
        put(rt, query + 8u, 9u);
        put(rt, query, 1u);
        put(rt, query + 4u, 0u);
        put(rt, query + 0xCu, 0u);
        put(rt, query + 0x14u, 0u);
        const u32 first_shape = call_virtual(rt, ctx, object, 0x1Cu, {object, table});
        call_virtual(rt, ctx, first_shape, 8u, {first_shape, object, query});

        put(rt, query + 8u, 8u);
        const float start_x = float_at(rt, query + 0x28u);
        const float start_y = float_at(rt, query + 0x2Cu);
        const u32 second_shape = call_virtual(rt, ctx, object, 0x1Cu, {object});
        call_virtual(rt, ctx, second_shape, 8u, {second_shape, object, query});

        const float end_y = float_at(rt, query + 0x2Cu);
        const float end_x = float_at(rt, query + 0x28u);
        const float point_x = float_at(rt, point);
        const float point_y = float_at(rt, point + 4u);
        const float along_x = end_x - start_x;
        const float along_y = end_y - start_y;
        const float from_start = along_x * (point_x - start_x) + along_y * (point_y - start_y);
        const float length_squared = along_x * along_x + along_y * along_y;
        const float from_end = along_x * (point_x - end_x) + along_y * (point_y - end_y);
        if (from_start < 0.0f) {
            if (length_squared < from_start * from_start) {
                give(ctx, 1u);
                return;
            }
        } else if (0.0f < from_end) {
            if (along_x * along_x + along_y * along_y < from_end * from_end) {
                give(ctx, 1u);
                return;
            }
        }
    } while (index != count);
    give(ctx, 0u);
}

// When the byte at object+0x328 is set: builds the 48-bit random state from the seed at +0x2FC (srand48 layout, times the 64-bit
// factor at +0x300 when it is not 0) into +0x308, then resets +0x310 and runs 0x08BB0C98 over the range at +0x2E4..+0x2EC.
void func_088B2238(Runtime &rt, AllegrexContext &ctx) {
    const u32 object = argument(ctx, 0);
    GuestFrame frame(ctx, 0x30u);
    const u32 armed = u8_at(rt, object + 0x328u);
    if (armed == 0u) {
        give(ctx, 0u);
        return;
    }
    const u32 seed = word(rt, object + 0x2FCu);
    const u32 factor_low = word(rt, object + 0x300u);
    const u32 factor_high = word(rt, object + 0x304u);
    const u32 upper = seed >> 16u;
    u32 low = (seed << 16u) | 0x330Eu;
    u32 high = upper;
    put8(rt, object + 0x329u, 2u);
    give_pair(ctx, seed << 16u, upper);
    if ((factor_low | factor_high) != 0u) {
        const u64 product = call_wide(rt, ctx, 0x08B708C4u, {low, upper, factor_low, factor_high});
        low = static_cast<u32>(product);
        high = static_cast<u32>(product >> 32);
    }
    put(rt, object + 0x308u, low);
    put(rt, object + 0x30Cu, high);
    call(rt, ctx, 0x088B4080u, {object + 0x310u, 1u});
    const u32 end = word(rt, object + 0x2ECu);
    const u32 begin = word(rt, object + 0x2E4u);
    put(rt, frame.at(0u), 0x088B4938u);
    put(rt, frame.at(4u), 0u);
    give(ctx, 0x088B4938u);
    call(rt, ctx, 0x08BB0C98u, {begin, end, frame.at(0u)});
}

// 0x088B3C40 with (1, 0xFFFF).
void func_088B3D14(Runtime &rt, AllegrexContext &ctx) {
    (void)rt;
    tail_call(ctx, 0x088B3C40u, {1u, 0xFFFFu});
}

// Forwards to virtual 0x20 of the member object at +0x38, with (member, object+4, value, object).
void func_088B43A8(Runtime &rt, AllegrexContext &ctx) {
    const u32 object = argument(ctx, 0);
    const u32 value = argument(ctx, 1);
    const u32 member = word(rt, object + 0x38u);
    const u32 table = word(rt, member);
    const u32 target = word(rt, table + 0x20u);
    give_pair(ctx, target, table);
    tail_call(ctx, target, {member, object + 4u, value, object});
}

// Forwards to virtual 0x1C of the member object at +0x38, with (member, object+4, value, object).
void func_088B43C8(Runtime &rt, AllegrexContext &ctx) {
    const u32 object = argument(ctx, 0);
    const u32 value = argument(ctx, 1);
    const u32 member = word(rt, object + 0x38u);
    const u32 table = word(rt, member);
    const u32 target = word(rt, table + 0x1Cu);
    give_pair(ctx, target, table);
    tail_call(ctx, target, {member, object + 4u, value, object});
}

// 0x088B5414 with (0, 0xFFFF).
void func_088B551C(Runtime &rt, AllegrexContext &ctx) {
    (void)rt;
    tail_call(ctx, 0x088B5414u, {0u, 0xFFFFu});
}

// 0x088B5414 with (1, 0xFFFF).
void func_088B5528(Runtime &rt, AllegrexContext &ctx) {
    (void)rt;
    tail_call(ctx, 0x088B5414u, {1u, 0xFFFFu});
}

// Entry for a record {row, count}: rows of 72 bytes start at table+0xA4 and entry count-1 (8 bytes each) is returned; a count
// of 0 takes the row's word +0x40. Row 0xFF gives table+0x88, or table+0x90 when the record's halfword is 0x1FF.
void func_088B66E8(Runtime &rt, AllegrexContext &ctx) {
    const u32 table = argument(ctx, 0);
    const u32 record = argument(ctx, 1);
    const u32 row_index = u8_at(rt, record);
    if (row_index == 0xFFu) {
        give(ctx, u16_at(rt, record) != 0x1FFu ? table + 0x88u : table + 0x90u);
        return;
    }
    u32 count = u8_at(rt, record + 1u);
    const u32 row = table + 0xA4u + row_index * 72u;
    if (count == 0u) count = word(rt, row + 0x40u);
    give(ctx, row + (count - 1u) * 8u);
}

} // namespace st_088B1550
} // namespace gt::game

GT_DECOMP(0x088B1550u, gt::game::st_088B1550::func_088B1550, gt::ReturnKind::Word);
GT_DECOMP(0x088B16A4u, gt::game::st_088B1550::func_088B16A4, gt::ReturnKind::Word);
GT_DECOMP(0x088B18C0u, gt::game::st_088B1550::func_088B18C0, gt::ReturnKind::Word);
GT_DECOMP(0x088B18D8u, gt::game::st_088B1550::func_088B18D8, gt::ReturnKind::Word);
GT_DECOMP(0x088B1C94u, gt::game::st_088B1550::func_088B1C94, gt::ReturnKind::Word);
GT_DECOMP(0x088B2238u, gt::game::st_088B1550::func_088B2238, gt::ReturnKind::Word);
GT_DECOMP(0x088B3D14u, gt::game::st_088B1550::func_088B3D14, gt::ReturnKind::Word);
GT_DECOMP(0x088B43A8u, gt::game::st_088B1550::func_088B43A8, gt::ReturnKind::Word);
GT_DECOMP(0x088B43C8u, gt::game::st_088B1550::func_088B43C8, gt::ReturnKind::Word);
GT_DECOMP(0x088B551Cu, gt::game::st_088B1550::func_088B551C, gt::ReturnKind::Word);
GT_DECOMP(0x088B5528u, gt::game::st_088B1550::func_088B5528, gt::ReturnKind::Word);
GT_DECOMP(0x088B66E8u, gt::game::st_088B1550::func_088B66E8, gt::ReturnKind::Word);
