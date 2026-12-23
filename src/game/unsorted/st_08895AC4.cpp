// Structured rewrites of functions from 08895AC4 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_08895AC4 {

using namespace gt::game::structured;

// Sets up the record (argument 0) for owner (argument 1) and count (argument 2), starts the two halves of its buffer at +0x1C
// and fills the header 0x08894B60 returns for the owner's first word: the "MNPL" tag, a big-endian 100 and zeros.
void func_08895AC4(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    const u32 owner = argument(ctx, 1);
    const u32 count = argument(ctx, 2);
    GuestFrame frame(ctx, 0x10u);
    const u32 link = owner + 0x20u;
    const u32 buffer = word(rt, self + 0x1Cu);
    put(rt, self + 4u, count);
    put(rt, self, owner);
    put(rt, self + 8u, 0u);
    put(rt, self + 0xCu, 0u);
    call(rt, ctx, 0x0892B440u, {buffer});
    call(rt, ctx, 0x0892B440u, {buffer + 0x20u});
    put(rt, buffer + 0x40u, 0u);
    const u32 first_word = word(rt, self);
    put(rt, self + 0x24u, 0u);
    put8(rt, self + 0x18u, 0u);
    const u32 header = call(rt, ctx, 0x08894B60u, {first_word});
    put(rt, header + 0x1Cu, 0u);
    put(rt, header, 0x4C504E4Du);
    put(rt, header + 4u, 0x64000000u);
    put(rt, header + 8u, 0u);
    put(rt, header + 0xCu, 0u);
    put(rt, header + 0x10u, 0u);
    put(rt, header + 0x18u, 0u);
    put(rt, self + 0x28u, link);
    put(rt, self + 0x2Cu, link);
    put(rt, self + 0x34u, 0u);
    put8(rt, self + 0x30u, 0u);
}

// Copies the 0x24-byte object at argument 1 to argument 0 (two words, four interleaved rows of bytes, the tail) and returns the target.
void func_08896E38(Runtime &rt, AllegrexContext &ctx) {
    const u32 target = argument(ctx, 0);
    const u32 source = argument(ctx, 1);
    const u32 head = word(rt, source);
    const u32 next_head = word(rt, source + 4u);
    put(rt, target, head);
    put(rt, target + 4u, next_head);
    for (u32 row = 0u; row < 4u; ++row) {
        const u32 byte_c = u8_at(rt, source + row + 0xCu);
        const u32 byte_10 = u8_at(rt, source + row + 0x10u);
        const u32 byte_14 = u8_at(rt, source + row + 0x14u);
        const u32 byte_18 = u8_at(rt, source + row + 0x18u);
        const u32 byte_8 = u8_at(rt, source + row + 8u);
        put8(rt, target + row + 0xCu, byte_c);
        put8(rt, target + row + 0x10u, byte_10);
        put8(rt, target + row + 0x14u, byte_14);
        put8(rt, target + row + 0x18u, byte_18);
        put8(rt, target + row + 8u, byte_8);
    }
    const u32 byte_1c = u8_at(rt, source + 0x1Cu);
    const u32 byte_1f = u8_at(rt, source + 0x1Fu);
    const u32 byte_1d = u8_at(rt, source + 0x1Du);
    const u32 field_20 = word(rt, source + 0x20u);
    const u32 byte_1e = u8_at(rt, source + 0x1Eu);
    put8(rt, target + 0x1Cu, byte_1c);
    put8(rt, target + 0x1Du, byte_1d);
    put(rt, target + 0x20u, field_20);
    put8(rt, target + 0x1Eu, byte_1e);
    put8(rt, target + 0x1Fu, byte_1f);
    give(ctx, target);
}

// Looks up (arguments 2 and 3) with a scratch reader; when found, writes three of its bytes into the record at *argument 0
// (+0xA8, +0xAB, +0xAE) and clears the bytes between them.
void func_08897190(Runtime &rt, AllegrexContext &ctx) {
    const u32 holder = argument(ctx, 0);
    const u32 key = argument(ctx, 2);
    const u32 extra = argument(ctx, 3);
    GuestFrame frame(ctx, 0x30u);
    const u32 scratch = frame.at(0u);
    call(rt, ctx, 0x08931B74u, {scratch});
    // Argument 1 is whatever the first call left there.
    if (call(rt, ctx, 0x08931D70u, {scratch, argument(ctx, 1), key, extra}) != 0u) {
        const u32 record = word(rt, holder);
        const u32 first = call(rt, ctx, 0x089317A8u, {scratch});
        put8(rt, record + 0xA8u, first);
        const u32 second = call(rt, ctx, 0x089317CCu, {scratch});
        const u32 cell = record + 0xA8u;
        put8(rt, cell + 3u, second);
        const u32 third = call(rt, ctx, 0x0893179Cu, {scratch});
        put8(rt, cell + 6u, third);
        put8(rt, cell + 4u, 0u);
        put8(rt, cell + 5u, 0u);
        put8(rt, cell + 7u, 0u);
        put8(rt, cell + 1u, 0u);
        put8(rt, cell + 2u, 0u);
    }
    call(rt, ctx, 0x08931C38u, {scratch});
}

// Destructor: sets the table 0x08CC20A8, destroys the owned objects at +0x38 and +0x30 (virtual +4) and goes on in 0x088F897C.
void func_088983DC(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    {
        GuestFrame frame(ctx, 0x10u);
        give(ctx, 0x08CC20A8u);
        const u32 first = word(rt, self + 0x38u);
        put(rt, self, 0x08CC20A8u);
        if (first != 0u) {
            const u32 table = word(rt, first);
            give(ctx, table);
            call(rt, ctx, word(rt, table + 4u), {first});
        }
        const u32 second = word(rt, self + 0x30u);
        give(ctx, second);
        put(rt, self + 0x38u, 0u);
        if (second != 0u) {
            const u32 table = word(rt, second);
            give(ctx, table);
            call(rt, ctx, word(rt, table + 4u), {second});
        }
        put(rt, self + 0x30u, 0u);
    }
    tail_call(ctx, 0x088F897Cu, {self});
}

// Asks the object (virtual +0x10) for its position and tests the box of half-size 8 around it with 0x08B54474; returns 0 or 1.
void func_08899B38(Runtime &rt, AllegrexContext &ctx) {
    const u32 object = argument(ctx, 0);
    GuestFrame frame(ctx, 0x40u);
    const u32 position = frame.at(0u);
    call_virtual(rt, ctx, object, 0x10u, {object, position});
    const float x = float_at(rt, position);
    const float y = float_at(rt, position + 4u);
    const float z = float_at(rt, position + 8u);
    const u32 low = frame.at(0xCu);
    const u32 high = frame.at(0x1Cu);
    put_float(rt, low, x - 8.0f);
    put_float(rt, low + 4u, y - 8.0f);
    put_float(rt, low + 8u, z - 8.0f);
    put_float(rt, high, x + 8.0f);
    put_float(rt, high + 4u, y + 8.0f);
    put_float(rt, high + 8u, z + 8.0f);
    const u32 hit = call(rt, ctx, 0x08B54474u, {low, high});
    give(ctx, hit != 0u ? 1u : 0u);
}

// Calls virtual +0x6C of the object held at owner+0xB04 (owner is argument 1) and stores the float it returns at argument 0.
void func_0889A01C(Runtime &rt, AllegrexContext &ctx) {
    const u32 out = argument(ctx, 0);
    const u32 owner = argument(ctx, 1);
    GuestFrame frame(ctx, 0x10u);
    const u32 object = word(rt, owner + 0xB04u);
    const u32 table = word(rt, object);
    const u32 method = word(rt, table + 0x6Cu);
    give(ctx, method);
    const float value = call_float(rt, ctx, method, {object, table});
    put_float(rt, out, value);
}

// Attaches the entry of the node at self+0x68 to self+0xB0C; a node without a +0x48 value takes it from the first node of
// self's chain and goes on in 0x08AF8EB4.
void func_0889A100(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    u32 node;
    {
        GuestFrame frame(ctx, 0x10u);
        node = word(rt, self + 0x68u);
        if (node == 0u) return;
        const u32 entry = word(rt, node + 0x68u);
        call(rt, ctx, 0x08AF93DCu, {word(rt, entry), entry, 0x08C89A88u, 0xEu});
        put(rt, entry + 4u, self + 0xB0Cu);
        const u32 current = word(rt, node + 0x48u);
        give(ctx, current);
        if (current != 0u) return;
        const u32 link = word(rt, self + 0x20u);
        const u32 head = link != 0u ? word(rt, link + 8u) : 0u;
        const u32 inherited = word(rt, head + 0x48u);
        put(rt, node + 0x48u, inherited);
        give(ctx, inherited);
    }
    tail_call(ctx, 0x08AF8EB4u, {node, 0u});
}

// When the request (argument 1) has a value at +0x10: hands it to the list at self+0x4C, sets up the list's next 0xAD8-byte
// slot with argument 2, and goes on in 0x08B1C104 with the list and the old count.
void func_0889DE44(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    const u32 request = argument(ctx, 1);
    const u32 key = argument(ctx, 2);
    const u32 list = self + 0x4Cu;
    u32 count;
    {
        GuestFrame frame(ctx, 0x20u);
        const u32 value = word(rt, request + 0x10u);
        give(ctx, value);
        if (value == 0u) return;
        call(rt, ctx, 0x08B1BEBCu, {list, value});
        count = word(rt, list + 4u);
        call(rt, ctx, 0x0889F3A8u, {self + count * 0xAD8u + 0x60u, key, 0u});
    }
    tail_call(ctx, 0x08B1C104u, {list, count});
}

// Constructor of a blend of two sources (arguments 1 and 2, each standing in for the other when null) with weight f12: builds
// four 0x1C-byte entries from 0x088A8B14 and four 0x14-byte pairs of addresses with the weights 1 - f12 and f12.
void func_088A0BD8(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    const u32 source_a = argument(ctx, 1);
    const u32 source_b = argument(ctx, 2);
    const float weight = float_argument(ctx, 0);
    const float rest = 1.0f - weight;
    GuestFrame frame(ctx, 0x70u);
    put(rt, self, 0x08CC2590u);
    put(rt, self + 4u, 0x08CC26B4u);
    put(rt, self + 0xCu, source_b != 0u ? source_b : source_a);
    put(rt, self + 8u, source_a != 0u ? source_a : source_b);
    put_float(rt, self + 0x10u, rest);
    put_float(rt, self + 0x14u, weight);
    for (u32 i = 0u; i < 4u; ++i) {
        const u32 entry = self + 0x18u + i * 0x1Cu;
        put(rt, entry, 0x08CC2C68u);
        put(rt, entry + 0x14u, 0x08CC4110u);
        put(rt, entry + 0x18u, 0u);
    }
    for (u32 i = 0u; i < 4u; ++i) put(rt, self + 0x88u + i * 0x14u, 0x08CC3630u);
    const u32 pair_record = frame.at(0u);
    const u32 built = frame.at(0x14u);
    const u32 extra_record = frame.at(0x28u);
    for (u32 i = 0u; i < 4u; ++i) {
        const u32 part = 0x170u + i * 0xB8u;
        const u32 base_a = word(rt, self + 8u);
        const u32 base_b = word(rt, self + 0xCu);
        call(rt, ctx, 0x088A8B14u, {built, base_a + part + 8u, base_b + part + 8u}, {weight});
        const u32 entry = self + 0x18u + i * 0x1Cu;
        const u32 field_4 = word(rt, built + 4u);
        put(rt, entry + 4u, field_4);
        const u32 field_8 = word(rt, built + 8u);
        const float field_c = float_at(rt, built + 0xCu);
        put_float(rt, entry + 0xCu, field_c);
        put(rt, entry + 8u, field_8);
        const float field_10 = float_at(rt, built + 0x10u);
        const u32 field_18 = word(rt, built + 0x18u);
        put_float(rt, entry + 0x10u, field_10);
        put(rt, entry + 0x18u, field_18);

        const u32 slot = 0x450u + i * 0x24u;
        const u32 now_a = word(rt, self + 8u);
        const u32 now_b = word(rt, self + 0xCu);
        put(rt, extra_record, 0x08CC2760u);
        const u32 address_a = now_a + slot + 8u;
        const u32 address_b = now_b + slot + 8u;
        const u32 first = address_a != 0u ? address_a : address_b;
        const u32 second = address_b != 0u ? address_b : address_a;
        const u32 pair = self + 0x88u + i * 0x14u;
        put(rt, pair + 4u, first);
        put(rt, pair + 8u, second);
        put(rt, built, 0x08CBF428u);
        put(rt, pair_record, 0x08CC2790u);
        put_float(rt, pair + 0xCu, rest);
        put_float(rt, pair + 0x10u, weight);
        put(rt, pair_record + 4u, first);
        put(rt, pair_record + 8u, second);
        put_float(rt, pair_record + 0xCu, rest);
        put_float(rt, pair_record + 0x10u, weight);
    }
    give(ctx, 4u);
}

// For element index (argument 1) of self: when its virtual +0x7C agrees, plays the effect of its pool at the position
// (argument 2, distance in f12) and goes on in the element's virtual +0x30.
void func_088A1854(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    const u32 index = argument(ctx, 1);
    const u32 position = argument(ctx, 2);
    const float distance = float_argument(ctx, 0);
    u32 element;
    u32 method;
    {
        GuestFrame frame(ctx, 0x30u);
        const u32 ids = word(rt, self + 0x10u);
        const u32 elements = word(rt, self + 8u);
        const s32 id = s16_at(rt, ids + index * 2u);
        element = elements + static_cast<u32>(id) * 0x430u;
        if (call_virtual(rt, ctx, element, 0x7Cu, {element}) == 0u) return;
        const u32 pool = call(rt, ctx, 0x0894CFF8u, {word(rt, self + 0x54u), index});
        const float z = float_at(rt, position + 8u);
        const float x = float_at(rt, position);
        const float y = float_at(rt, position + 4u);
        // Argument 1 is whatever 0x0894CFF8 left there.
        call(rt, ctx, 0x0894106Cu, {pool, argument(ctx, 1), 0xFFFFFFFFu, 0xFFFFFFFFu, 1u}, {x, y, z, distance});
        method = word(rt, word(rt, element) + 0x30u);
    }
    tail_call(ctx, method, {element, 0u});
}

// Updates entry index (argument 1) of the table at self+0x60 from the signed bytes at +1 and +2 of argument 2 (-1 is none),
// telling the grid at self+0x54 each new piece.
void func_088A1CB8(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    const u32 index = argument(ctx, 1);
    const u32 codes = argument(ctx, 2);
    const u32 offset = index * 20u;
    u32 grid;
    u32 piece;
    {
        GuestFrame frame(ctx, 0x20u);
        const s32 first = s8_at(rt, codes + 1u);
        if (first != -1) {
            const u32 code = static_cast<u32>(first);
            const u32 entry = word(rt, self + 0x60u) + offset;
            give(ctx, index * 16u);
            const u32 made = call(rt, ctx, 0x0892C778u, {entry, code, code});
            call(rt, ctx, 0x0894DCF8u, {word(rt, self + 0x54u), index, 0u, made});
        }
        const s32 second = s8_at(rt, codes + 2u);
        give(ctx, offset);
        if (second == -1) return;
        piece = call(rt, ctx, 0x0892C790u, {word(rt, self + 0x60u) + offset, static_cast<u32>(second)});
        grid = word(rt, self + 0x54u);
    }
    tail_call(ctx, 0x0894DCF8u, {grid, index, 1u, piece});
}

// Spawns element index (argument 1) of self: arguments 2 and 3 are passed on as its placement, 4 and 5 are two flags, 6 an
// optional source object and 7 a last setting. Sets up its grid cell, layer and record, then goes on in 0x088A3718.
void func_088A1D84(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    const u32 index = argument(ctx, 1);
    const u32 place = argument(ctx, 2);
    const u32 heading = argument(ctx, 3);
    const u32 boosted = argument(ctx, 4) & 0xFFu;
    const u32 kind = argument(ctx, 5) & 0xFFu;
    const u32 source = argument(ctx, 6);
    const u32 setting = argument(ctx, 7);
    u32 object;
    {
        GuestFrame frame(ctx, 0x50u);
        const u32 place_slot = frame.at(0u);
        const u32 setting_slot = frame.at(4u);
        const u32 ids = word(rt, self + 0x10u);
        const u32 elements = word(rt, self + 8u);
        const u32 id = static_cast<u32>(s16_at(rt, ids + index * 2u));
        put(rt, place_slot, place);
        object = elements + id * 0x430u;
        put(rt, setting_slot, setting);
        if (call_virtual(rt, ctx, object, 0x7Cu, {object}) == 0u) {
            give(ctx, id * 16u);
            return;
        }
        const u32 entry = word(rt, self + 0x4Cu) + id * 0x690u;
        u32 mode = 0u;
        u32 extra = 0u;
        if (boosted != 0u) {
            mode = 4u;
            if (source != 0u) {
                give(ctx, id * 0x690u);
                extra = call(rt, ctx, 0x088970D4u, {source + 0x20u});
            }
        } else if (source != 0u) {
            mode = call_virtual(rt, ctx, source, 0x60u, {source}) != 0u ? 2u : 0u;
            extra = call(rt, ctx, 0x088970D4u, {source + 0x20u});
        }
        const u32 states = word(rt, self + 0x20u);
        const u32 grid = word(rt, self + 0x54u);
        const u32 state = word(rt, states + index * 4u);
        call(rt, ctx, 0x0894D2E0u, {grid, index, mode, kind, entry, extra, state});
        const u32 placed = word(rt, place_slot);
        call(rt, ctx, 0x0894D484u, {word(rt, self + 0x54u), index, placed, heading, 0u});
        const u32 cell = call(rt, ctx, 0x0894CFF8u, {word(rt, self + 0x54u), index});
        const u32 layer = word(rt, self + 0x50u);
        const float value_a = call_float(rt, ctx, 0x0895523Cu, {cell});
        const float value_b = call_float(rt, ctx, 0x08955248u, {cell});
        const float value_c = call_float(rt, ctx, 0x08955254u, {cell});
        const float value_d = call_float(rt, ctx, 0x08955260u, {cell});
        const float value_e = call_float(rt, ctx, 0x0895526Cu, {cell});
        call(rt, ctx, 0x088AF2C8u, {layer, index}, {value_a, value_b, value_c, float_of(0x3E4CCCCDu), value_d, value_e});
        const u32 current_layer = word(rt, self + 0x50u);
        call_virtual(rt, ctx, current_layer, 0x10u, {current_layer, index});
        call_virtual(rt, ctx, object, 0xDCu, {object, word(rt, place_slot), heading});
        call_virtual(rt, ctx, object, 0x30u, {object, 0u});
        const u32 record = call(rt, ctx, 0x088AF28Cu, {word(rt, self + 0x50u), index});
        put(rt, object + 0x1E4u, record);
        put(rt, record + 0x3FCu, cell);
        put(rt, record + 0x3F8u, kind);
        if (kind == 1u) put(rt, record + 0x3F8u, index);
        give(ctx, 1u);
        call(rt, ctx, 0x0894D5A0u, {word(rt, self + 0x54u), index});
        call(rt, ctx, 0x088AF2E0u, {word(rt, self + 0x50u), index});
        call(rt, ctx, 0x088A386Cu, {object, word(rt, setting_slot), index});
        call(rt, ctx, 0x088A3980u, {object, index, self + 4u});
    }
    tail_call(ctx, 0x088A3718u, {object});
}

} // namespace st_08895AC4
} // namespace gt::game

GT_DECOMP(0x08895AC4u, gt::game::st_08895AC4::func_08895AC4, gt::ReturnKind::Word);
GT_DECOMP(0x08896E38u, gt::game::st_08895AC4::func_08896E38, gt::ReturnKind::Word);
GT_DECOMP(0x08897190u, gt::game::st_08895AC4::func_08897190, gt::ReturnKind::Word);
GT_DECOMP(0x088983DCu, gt::game::st_08895AC4::func_088983DC, gt::ReturnKind::Word);
GT_DECOMP(0x08899B38u, gt::game::st_08895AC4::func_08899B38, gt::ReturnKind::Word);
GT_DECOMP(0x0889A01Cu, gt::game::st_08895AC4::func_0889A01C, gt::ReturnKind::Float);
GT_DECOMP(0x0889A100u, gt::game::st_08895AC4::func_0889A100, gt::ReturnKind::Word);
GT_DECOMP(0x0889DE44u, gt::game::st_08895AC4::func_0889DE44, gt::ReturnKind::Word);
GT_DECOMP(0x088A0BD8u, gt::game::st_08895AC4::func_088A0BD8, gt::ReturnKind::Word);
GT_DECOMP(0x088A1854u, gt::game::st_08895AC4::func_088A1854, gt::ReturnKind::Word);
GT_DECOMP(0x088A1CB8u, gt::game::st_08895AC4::func_088A1CB8, gt::ReturnKind::Word);
GT_DECOMP(0x088A1D84u, gt::game::st_08895AC4::func_088A1D84, gt::ReturnKind::Word);
