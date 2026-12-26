// Structured rewrites of functions from 08895AC4 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/functions/0889.hpp"
#include "gt/functions/088A.hpp"
#include "gt/functions/088F.hpp"
#include "gt/functions/0892.hpp"
#include "gt/functions/0893.hpp"
#include "gt/functions/0894.hpp"
#include "gt/functions/0895.hpp"
#include "gt/functions/08AF.hpp"
#include "gt/functions/08B1.hpp"
#include "gt/functions/08B5.hpp"
#include "gt/game/typed.hpp"
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {

using namespace structured;

// Sets up the record (argument 0) for owner (argument 1) and count (argument 2), starts the two halves of its buffer at +0x1C
// and fills the header 0x08894B60 returns for the owner's first word: the "MNPL" tag, a big-endian 100 and zeros.
GT_FUNCTION(0x08895AC4u, func_08895AC4, Void, (Game &game, u32 self, u32 owner, u32 count)) {
    Frame frame(game, 0x10u);
    const u32 link = owner + 0x20u;
    const u32 buffer = word(game, self + 0x1Cu);
    put(game, self + 4u, count);
    put(game, self, owner);
    put(game, self + 8u, 0u);
    put(game, self + 0xCu, 0u);
    func_0892B440(game, buffer);
    func_0892B440(game, buffer + 0x20u);
    put(game, buffer + 0x40u, 0u);
    const u32 first_word = word(game, self);
    put(game, self + 0x24u, 0u);
    put8(game, self + 0x18u, 0u);
    const u32 header = func_08894B60(game, first_word);
    put(game, header + 0x1Cu, 0u);
    put(game, header, 0x4C504E4Du);
    put(game, header + 4u, 0x64000000u);
    put(game, header + 8u, 0u);
    put(game, header + 0xCu, 0u);
    put(game, header + 0x10u, 0u);
    put(game, header + 0x18u, 0u);
    put(game, self + 0x28u, link);
    put(game, self + 0x2Cu, link);
    put(game, self + 0x34u, 0u);
    put8(game, self + 0x30u, 0u);
}

// Copies the 0x24-byte object at argument 1 to argument 0 (two words, four interleaved rows of bytes, the tail) and returns the target.
GT_FUNCTION(0x08896E38u, func_08896E38, Word, (Game &game, u32 target, u32 source)) {
    const u32 head = word(game, source);
    const u32 next_head = word(game, source + 4u);
    put(game, target, head);
    put(game, target + 4u, next_head);
    for (u32 row = 0u; row < 4u; ++row) {
        const u32 byte_c = u8_at(game, source + row + 0xCu);
        const u32 byte_10 = u8_at(game, source + row + 0x10u);
        const u32 byte_14 = u8_at(game, source + row + 0x14u);
        const u32 byte_18 = u8_at(game, source + row + 0x18u);
        const u32 byte_8 = u8_at(game, source + row + 8u);
        put8(game, target + row + 0xCu, byte_c);
        put8(game, target + row + 0x10u, byte_10);
        put8(game, target + row + 0x14u, byte_14);
        put8(game, target + row + 0x18u, byte_18);
        put8(game, target + row + 8u, byte_8);
    }
    const u32 byte_1c = u8_at(game, source + 0x1Cu);
    const u32 byte_1f = u8_at(game, source + 0x1Fu);
    const u32 byte_1d = u8_at(game, source + 0x1Du);
    const u32 field_20 = word(game, source + 0x20u);
    const u32 byte_1e = u8_at(game, source + 0x1Eu);
    put8(game, target + 0x1Cu, byte_1c);
    put8(game, target + 0x1Du, byte_1d);
    put(game, target + 0x20u, field_20);
    put8(game, target + 0x1Eu, byte_1e);
    put8(game, target + 0x1Fu, byte_1f);
    return target;
}

// Looks up (arguments 2 and 3) with a scratch reader; when found, writes three of its bytes into the record at *argument 0
// (+0xA8, +0xAB, +0xAE) and clears the bytes between them.
GT_FUNCTION(0x08897190u, func_08897190, Void, (Game &game, u32 holder, u32 a1, u32 key, u32 extra)) {
    Frame frame(game, 0x30u);
    const u32 scratch = frame.at(0u);
    func_08931B74(game, scratch);
    // Argument 1 is whatever the first call left there.
    if (func_08931D70(game, scratch, a1, key, extra) != 0u) {
        const u32 record = word(game, holder);
        const u32 first = func_089317A8(game, scratch);
        put8(game, record + 0xA8u, first);
        const u32 second = func_089317CC(game, scratch);
        const u32 cell = record + 0xA8u;
        put8(game, cell + 3u, second);
        const u32 third = func_0893179C(game, scratch);
        put8(game, cell + 6u, third);
        put8(game, cell + 4u, 0u);
        put8(game, cell + 5u, 0u);
        put8(game, cell + 7u, 0u);
        put8(game, cell + 1u, 0u);
        put8(game, cell + 2u, 0u);
    }
    func_08931C38(game, scratch);
}

// Destructor: sets the table 0x08CC20A8, destroys the owned objects at +0x38 and +0x30 (virtual +4) and goes on in 0x088F897C.
GT_FUNCTION(0x088983DCu, func_088983DC, Word, (Game &game, u32 self)) {
    {
        Frame frame(game, 0x10u);
        const u32 first = word(game, self + 0x38u);
        put(game, self, 0x08CC20A8u);
        if (first != 0u) {
            const u32 table = word(game, first);
            low_word_before(game, table);
            call_address(game, word(game, table + 4u), {first});
        }
        const u32 second = word(game, self + 0x30u);
        put(game, self + 0x38u, 0u);
        if (second != 0u) {
            const u32 table = word(game, second);
            low_word_before(game, table);
            call_address(game, word(game, table + 4u), {second});
        }
        put(game, self + 0x30u, 0u);
    }
    return func_088F897C(game, self);
}

// Asks the object (virtual +0x10) for its position and tests the box of half-size 8 around it with 0x08B54474; returns 0 or 1.
GT_FUNCTION(0x08899B38u, func_08899B38, Word, (Game &game, u32 object)) {
    Frame frame(game, 0x40u);
    const u32 position = frame.at(0u);
    call_virtual(game, object, 0x10u, {object, position});
    const float x = float_at(game, position);
    const float y = float_at(game, position + 4u);
    const float z = float_at(game, position + 8u);
    const u32 low = frame.at(0xCu);
    const u32 high = frame.at(0x1Cu);
    put_float(game, low, x - 8.0f);
    put_float(game, low + 4u, y - 8.0f);
    put_float(game, low + 8u, z - 8.0f);
    put_float(game, high, x + 8.0f);
    put_float(game, high + 4u, y + 8.0f);
    put_float(game, high + 8u, z + 8.0f);
    const u32 hit = func_08B54474(game, low, high);
    return hit != 0u ? 1u : 0u;
}

// Calls virtual +0x6C of the object held at owner+0xB04 (owner is argument 1) and stores the float it returns at argument 0.
GT_FUNCTION(0x0889A01Cu, func_0889A01C, Float, (Game &game, u32 out, u32 owner)) {
    Frame frame(game, 0x10u);
    const u32 object = word(game, owner + 0xB04u);
    const u32 table = word(game, object);
    const u32 method = word(game, table + 0x6Cu);
    low_word_before(game, method);
    const float value = call_pointer(game, method, {object, table}).f0;
    put_float(game, out, value);
    return value;
}

// Attaches the entry of the node at self+0x68 to self+0xB0C; a node without a +0x48 value takes it from the first node of
// self's chain and goes on in 0x08AF8EB4.
GT_FUNCTION(0x0889A100u, func_0889A100, Void, (Game &game, u32 self)) {
    u32 node;
    {
        Frame frame(game, 0x10u);
        node = word(game, self + 0x68u);
        if (node == 0u) return;
        const u32 entry = word(game, node + 0x68u);
        func_08AF93DC(game, word(game, entry), entry, 0x08C89A88u, 0xEu);
        put(game, entry + 4u, self + 0xB0Cu);
        const u32 current = word(game, node + 0x48u);
        if (current != 0u) return;
        const u32 link = word(game, self + 0x20u);
        const u32 head = link != 0u ? word(game, link + 8u) : 0u;
        const u32 inherited = word(game, head + 0x48u);
        put(game, node + 0x48u, inherited);
    }
    func_08AF8EB4(game, node, 0u);
}

// When the request (argument 1) has a value at +0x10: hands it to the list at self+0x4C, sets up the list's next 0xAD8-byte
// slot with argument 2, and goes on in 0x08B1C104 with the list and the old count.
GT_FUNCTION(0x0889DE44u, func_0889DE44, Word, (Game &game, u32 self, u32 request, u32 key)) {
    const u32 list = self + 0x4Cu;
    u32 count;
    {
        Frame frame(game, 0x20u);
        const u32 value = word(game, request + 0x10u);
        if (value == 0u) return value;
        func_08B1BEBC(game, list, value);
        count = word(game, list + 4u);
        func_0889F3A8(game, self + count * 0xAD8u + 0x60u, key, 0u);
    }
    return func_08B1C104(game, list, count);
}

// Constructor of a blend of two sources (arguments 1 and 2, each standing in for the other when null) with weight f12: builds
// four 0x1C-byte entries from 0x088A8B14 and four 0x14-byte pairs of addresses with the weights 1 - f12 and f12.
GT_FUNCTION(0x088A0BD8u, func_088A0BD8, Void, (Game &game, u32 self, u32 source_a, u32 source_b, float weight)) {
    const float rest = 1.0f - weight;
    Frame frame(game, 0x70u);
    put(game, self, 0x08CC2590u);
    put(game, self + 4u, 0x08CC26B4u);
    put(game, self + 0xCu, source_b != 0u ? source_b : source_a);
    put(game, self + 8u, source_a != 0u ? source_a : source_b);
    put_float(game, self + 0x10u, rest);
    put_float(game, self + 0x14u, weight);
    for (u32 i = 0u; i < 4u; ++i) {
        const u32 entry = self + 0x18u + i * 0x1Cu;
        put(game, entry, 0x08CC2C68u);
        put(game, entry + 0x14u, 0x08CC4110u);
        put(game, entry + 0x18u, 0u);
    }
    for (u32 i = 0u; i < 4u; ++i) put(game, self + 0x88u + i * 0x14u, 0x08CC3630u);
    const u32 pair_record = frame.at(0u);
    const u32 built = frame.at(0x14u);
    const u32 extra_record = frame.at(0x28u);
    for (u32 i = 0u; i < 4u; ++i) {
        const u32 part = 0x170u + i * 0xB8u;
        const u32 base_a = word(game, self + 8u);
        const u32 base_b = word(game, self + 0xCu);
        func_088A8B14(game, built, base_a + part + 8u, base_b + part + 8u, weight);
        const u32 entry = self + 0x18u + i * 0x1Cu;
        const u32 field_4 = word(game, built + 4u);
        put(game, entry + 4u, field_4);
        const u32 field_8 = word(game, built + 8u);
        const float field_c = float_at(game, built + 0xCu);
        put_float(game, entry + 0xCu, field_c);
        put(game, entry + 8u, field_8);
        const float field_10 = float_at(game, built + 0x10u);
        const u32 field_18 = word(game, built + 0x18u);
        put_float(game, entry + 0x10u, field_10);
        put(game, entry + 0x18u, field_18);

        const u32 slot = 0x450u + i * 0x24u;
        const u32 now_a = word(game, self + 8u);
        const u32 now_b = word(game, self + 0xCu);
        put(game, extra_record, 0x08CC2760u);
        const u32 address_a = now_a + slot + 8u;
        const u32 address_b = now_b + slot + 8u;
        const u32 first = address_a != 0u ? address_a : address_b;
        const u32 second = address_b != 0u ? address_b : address_a;
        const u32 pair = self + 0x88u + i * 0x14u;
        put(game, pair + 4u, first);
        put(game, pair + 8u, second);
        put(game, built, 0x08CBF428u);
        put(game, pair_record, 0x08CC2790u);
        put_float(game, pair + 0xCu, rest);
        put_float(game, pair + 0x10u, weight);
        put(game, pair_record + 4u, first);
        put(game, pair_record + 8u, second);
        put_float(game, pair_record + 0xCu, rest);
        put_float(game, pair_record + 0x10u, weight);
    }
}

// For element index (argument 1) of self: when its virtual +0x7C agrees, plays the effect of its pool at the position
// (argument 2, distance in f12) and goes on in the element's virtual +0x30.
GT_FUNCTION(0x088A1854u, func_088A1854, Void, (Game &game, u32 self, u32 index, u32 position, float distance)) {
    u32 element;
    u32 method;
    {
        Frame frame(game, 0x30u);
        const u32 ids = word(game, self + 0x10u);
        const u32 elements = word(game, self + 8u);
        const s32 id = s16_at(game, ids + index * 2u);
        element = elements + static_cast<u32>(id) * 0x430u;
        if (call_virtual(game, element, 0x7Cu, {element}).v0 == 0u) return;
        const u32 pool = func_0894CFF8(game, word(game, self + 0x54u), index);
        const float z = float_at(game, position + 8u);
        const float x = float_at(game, position);
        const float y = float_at(game, position + 4u);
        // Argument 1 is whatever 0x0894CFF8 left there.
        func_0894106C(game, pool, index, 0xFFFFFFFFu, 0xFFFFFFFFu, 1u, x, y, z, distance);
        method = word(game, word(game, element) + 0x30u);
    }
    call_address(game, method, {element, 0u});
}

// Updates entry index (argument 1) of the table at self+0x60 from the signed bytes at +1 and +2 of argument 2 (-1 is none),
// telling the grid at self+0x54 each new piece.
GT_FUNCTION(0x088A1CB8u, func_088A1CB8, Word, (Game &game, u32 self, u32 index, u32 codes)) {
    const u32 offset = index * 20u;
    u32 grid;
    u32 piece;
    {
        Frame frame(game, 0x20u);
        const s32 first = s8_at(game, codes + 1u);
        if (first != -1) {
            const u32 code = static_cast<u32>(first);
            const u32 entry = word(game, self + 0x60u) + offset;
            const u32 made = func_0892C778(game, entry, code);
            func_0894DCF8(game, word(game, self + 0x54u), index, 0u, made);
        }
        const s32 second = s8_at(game, codes + 2u);
        if (second == -1) return offset;
        piece = func_0892C790(game, word(game, self + 0x60u) + offset, static_cast<u32>(second));
        grid = word(game, self + 0x54u);
    }
    return func_0894DCF8(game, grid, index, 1u, piece);
}

// Spawns element index (argument 1) of self: arguments 2 and 3 are passed on as its placement, 4 and 5 are two flags, 6 an
// optional source object and 7 a last setting. Sets up its grid cell, layer and record, then goes on in 0x088A3718.
GT_FUNCTION(0x088A1D84u, func_088A1D84, Word,
            (Game &game, u32 self, u32 index, u32 place, u32 heading, u32 a4, u32 a5, u32 source, u32 setting)) {
    const u32 boosted = a4 & 0xFFu;
    const u32 kind = a5 & 0xFFu;
    u32 object;
    {
        Frame frame(game, 0x50u);
        const u32 place_slot = frame.at(0u);
        const u32 setting_slot = frame.at(4u);
        const u32 ids = word(game, self + 0x10u);
        const u32 elements = word(game, self + 8u);
        const u32 id = static_cast<u32>(s16_at(game, ids + index * 2u));
        put(game, place_slot, place);
        object = elements + id * 0x430u;
        put(game, setting_slot, setting);
        if (call_virtual(game, object, 0x7Cu, {object}).v0 == 0u) {
            return id * 16u;
        }
        const u32 entry = word(game, self + 0x4Cu) + id * 0x690u;
        u32 mode = 0u;
        u32 extra = 0u;
        if (boosted != 0u) {
            mode = 4u;
            if (source != 0u) {
                extra = func_088970D4(game, source + 0x20u);
            }
        } else if (source != 0u) {
            mode = call_virtual(game, source, 0x60u, {source}).v0 != 0u ? 2u : 0u;
            extra = func_088970D4(game, source + 0x20u);
        }
        const u32 states = word(game, self + 0x20u);
        const u32 grid = word(game, self + 0x54u);
        const u32 state = word(game, states + index * 4u);
        func_0894D2E0(game, grid, index, mode, kind, entry, extra, state);
        const u32 placed = word(game, place_slot);
        func_0894D484(game, word(game, self + 0x54u), index, placed, heading, 0u);
        const u32 cell = func_0894CFF8(game, word(game, self + 0x54u), index);
        const u32 layer = word(game, self + 0x50u);
        const float value_a = func_0895523C(game, cell);
        const float value_b = func_08955248(game, cell);
        const float value_c = func_08955254(game, cell);
        const float value_d = func_08955260(game, cell);
        const float value_e = func_0895526C(game, cell);
        func_088AF2C8(game, layer, index, value_a, value_b, value_c, float_of(0x3E4CCCCDu), value_d, value_e);
        const u32 current_layer = word(game, self + 0x50u);
        call_virtual(game, current_layer, 0x10u, {current_layer, index});
        call_virtual(game, object, 0xDCu, {object, word(game, place_slot), heading});
        call_virtual(game, object, 0x30u, {object, 0u});
        const u32 record = func_088AF28C(game, word(game, self + 0x50u), index);
        put(game, object + 0x1E4u, record);
        put(game, record + 0x3FCu, cell);
        put(game, record + 0x3F8u, kind);
        if (kind == 1u) put(game, record + 0x3F8u, index);
        func_0894D5A0(game, word(game, self + 0x54u), index);
        func_088AF2E0(game, word(game, self + 0x50u), index);
        func_088A386C(game, object, word(game, setting_slot), index);
        func_088A3980(game, object, index, self + 4u);
    }
    return func_088A3718(game, object);
}

} // namespace gt::game
