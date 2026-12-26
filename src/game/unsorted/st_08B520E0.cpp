// Structured rewrites of functions from 08B520E0 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/functions/08B5.hpp"
#include "gt/game/typed.hpp"
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {

using namespace structured;

// Forwards to 0x08B5209C with the fixed arguments (1, 0xFFFF).
GT_FUNCTION(0x08B520E0u, func_08B520E0, Word, (Game &game)) {
    return func_08B5209C(game, 1u, 0xFFFFu);
}

// Forwards to 0x08B5209C with the fixed arguments (0, 0xFFFF).
GT_FUNCTION(0x08B520ECu, func_08B520EC, Word, (Game &game)) {
    return func_08B5209C(game, 0u, 0xFFFFu);
}

// Value for a kind below 11, chosen by the case address in the jump table at 0x08C955B8: 8, 16, 32 or 4; otherwise 0.
GT_FUNCTION(0x08B52320u, func_08B52320, Word, (Game &game, u32 kind)) {
    u32 value = 0u;
    if (kind < 11u) {
        switch (word(game, 0x08C955B8u + kind * 4u)) {
        case 0x08B52344u: value = 8u; break;
        case 0x08B52354u: value = 16u; break;
        case 0x08B5235Cu: value = 32u; break;
        case 0x08B52364u: value = 4u; break;
        default: break;
        }
    }
    return value;
}

// Colour-lookup upload for the block in a0: saves its 11 parameter words (block+0x18) and appends to the display list either
// a two-word reference (block[0] set) or the base commands, one triple per row (block+0x40) and, for types 4-7, two more.
GT_FUNCTION(0x08B52578u, func_08B52578, Word, (Game &game, u32 block)) {
    constexpr u32 kState = 0x08D6CE00u;
    const u32 params = block + 0x18u;
    for (u32 i = 0u; i < 11u; ++i) put(game, 0x08D6D048u + i * 4u, word(game, params + i * 4u));
    const u32 reference = word(game, block);
    if (reference != 0u) {
        const u32 list = word(game, kState + 0x5Cu);
        put(game, list, with_bit_field(0x10000000u, reference >> 24, 16, 8));
        put(game, list + 4u, with_bit_field(0x0A000000u, word(game, block), 0, 24));
        put(game, kState + 0x27Cu, 0x800u);
        put(game, kState + 0x5Cu, list + 8u);
    } else {
        const u32 base = word(game, block + 8u);
        const u32 list = word(game, kState + 0x5Cu);
        put(game, list, with_bit_field(0x48000000u, base >> 8, 0, 24));
        put(game, list + 4u, with_bit_field(0x49000000u, word(game, block + 0xCu) >> 8, 0, 24));
        put(game, list + 8u, with_bit_field(0x4A000000u, word(game, block + 0x10u) >> 8, 0, 24));
        put(game, list + 0xCu, with_bit_field(0x4B000000u, word(game, block + 0x14u) >> 8, 0, 24));
        u32 out = list + 0x10u;
        u32 row = block + 0x40u;
        u32 first_tag = 0xA0000000u;
        u32 second_tag = 0xA8000000u;
        u32 third_tag = 0xB8000000u;
        s32 rows_done = 0;
        do {
            put(game, out, with_bit_field(first_tag, word(game, row + 8u), 0, 24));
            ++rows_done;
            const u32 format = u8_at(game, row + 0xBu);
            const u32 width = u16_at(game, row + 0xCu);
            put(game, out + 4u, with_bit_field(with_bit_field(second_tag, format, 16, 8), width, 0, 11));
            const u32 high = u8_at(game, row + 0xFu);
            const u32 low = u8_at(game, row + 0xEu);
            put(game, out + 8u, with_bit_field(with_bit_field(third_tag, high, 8, 8), low, 0, 8));
            first_tag += 0x01000000u;
            second_tag += 0x01000000u;
            third_tag += 0x01000000u;
            row += 8u;
            out += 0xCu;
        } while (signed_of(u8_at(game, params + 0xAu)) >= rows_done);
        if (((u8_at(game, params + 0xCu) - 4u) & 0xFFu) < 4u) {
            put(game, out, with_bit_field(0xB0000000u, word(game, block + 0x44u), 0, 24));
            put(game, out + 4u, with_bit_field(0xB1000000u, u8_at(game, block + 0x47u), 16, 8));
            out += 8u;
        }
        put(game, kState + 0x27Cu, 0xFFFu);
        put(game, kState + 0x5Cu, out);
    }
    const u32 flags = word(game, kState + 0x6Cu);
    put(game, kState + 0x278u, 0xFFFu);
    put(game, kState + 0x6Cu, flags | 0x80u);
    return kState;
}

// Address of the data of entry `index` (32-byte entries): the offset at entry+0x30 added to the base (a0 = base, a1 = index).
GT_FUNCTION(0x08B531FCu, func_08B531FC, Word, (Game &game, u32 base, u32 index)) {
    return word(game, base + index * 32u + 0x30u) + base;
}

// Forwards to 0x08B53814 with the fixed arguments (1, 0xFFFF).
GT_FUNCTION(0x08B53838u, func_08B53838, Word, (Game &game)) {
    return func_08B53814(game, 1u, 0xFFFFu);
}

// Resets the object in a0 with `count` (a1) records of 0x1C bytes, takes a node from 0x08B54810 and links it at +0x14 with
// the object's words at +0 and +4.
GT_FUNCTION(0x08B54E98u, func_08B54E98, Word, (Game &game, u32 object, s32 count)) {
    Frame frame(game, 0x10u);
    if (count > 0) {
        u32 record = object + 0x10u;
        for (s32 i = 0; i < count; ++i) {
            put(game, record + 0x18u, 0u);
            put(game, record + 0x14u, 0u);
            put(game, record + 0x10u, 0u);
            put(game, record + 0xCu, 0u);
            put(game, record + 0x20u, 0u);
            put(game, record + 0x1Cu, 0u);
            put(game, record + 0x24u, 0u);
            record += 0x1Cu;
        }
    }
    put(game, object + 0x18u, 0u);
    put(game, object + 8u, 0u);
    put(game, object + 0x10u, 0u);
    const u32 node = func_08B54810(game, object);
    put(game, object + 0x14u, node);
    put(game, node + 0x18u, object + 0x14u);
    const u32 first = word(game, object);
    put(game, word(game, object + 0x14u) + 4u, first);
    const u32 second = word(game, object + 4u);
    const u32 linked = word(game, object + 0x14u);
    put(game, linked + 8u, second);
    return linked;
}

// Stores a0 clamped to at most 0xFFFF at 0x08D6D0C0 and returns it.
GT_FUNCTION(0x08B55570u, func_08B55570, Void, (Game &game, u32 requested)) {
    const u32 value = 0xFFFFu < requested ? 0xFFFFu : requested;
    put(game, 0x08D6D0C0u, value);
}

// Keeps a0 in the graphics state (+0x2DC) and appends the command 0x12 with its low 24 bits to the display list.
GT_FUNCTION(0x08B55678u, func_08B55678, Void, (Game &game, u32 value)) {
    constexpr u32 kState = 0x08D6CE00u;
    const u32 list = word(game, kState + 0x5Cu);
    const u32 command = with_bit_field(0x12000000u, value, 0, 24);
    put(game, kState + 0x2DCu, value);
    put(game, list, command);
    put(game, kState + 0x5Cu, list + 4u);
}

// Sets field `index` (a0) of the block (a2) from `value` (a1) and returns the mask of the group changed, 0 for no field.
GT_FUNCTION(0x08B5596Cu, func_08B5596C, Word, (Game &game, u32 index, u32 value, u32 block)) {
    u32 changed = 0u;
    switch (index) {
    case 0u: changed = 0x200u; put8(game, block + 0x25u, value); break;
    case 1u: changed = 0x200u; put8(game, block + 0x26u, value); break;
    case 2u: changed = 0x200u; put8(game, block + 0x24u, value); break;
    case 3u: changed = 0x40u; put8(game, block + 0x18u, value); break;
    case 4u: changed = 0x40u; put8(game, block + 0x19u, value); break;
    case 5u: changed = 0x80u; put8(game, block + 0x1Cu, value); break;
    case 6u: changed = 0x80u; put8(game, block + 0x1Du, value); break;
    case 8u: changed = 4u; put8(game, block + 0xAu, value); break;
    case 9u: changed = 4u; put8(game, block + 8u, value); break;
    case 10u: changed = 0x100u; put8(game, block + 0x20u, value); break;
    case 11u: changed = 0x100u; put8(game, block + 0x22u, value); break;
    case 13u: changed = 4u; put8(game, block + 9u, value); break;
    case 14u:
        changed = 0x20u;
        put(game, block + 0x14u, with_bit_field(word(game, block + 0x14u), value, 2, 5));
        break;
    case 15u: changed = 0x20u; put8(game, block + 0x15u, value); break;
    case 16u: changed = 0x20u; put8(game, block + 0x16u, static_cast<u32>(signed_of(value) >> 4)); break;
    case 17u: changed = 1u; put8(game, block, value); break;
    case 18u: changed = 1u; put8(game, block + 1u, value); break;
    case 19u: changed = 2u; put8(game, block + 4u, value); break;
    case 20u: changed = 2u; put8(game, block + 5u, value); break;
    case 21u:
        changed = 0x400u;
        put8(game, block + 0x2Au, static_cast<u32>(signed_of(value) >> 16));
        put8(game, block + 0x29u, static_cast<u32>(signed_of(value) >> 8));
        put8(game, block + 0x28u, value);
        break;
    default: break;
    }
    return changed;
}

// Builds in a0 a 4x4 orthographic projection matrix from left/right (f12, f13), top/bottom (f14, f15) and the two depth
// planes (f16, f17).
GT_FUNCTION(0x08B55E30u, func_08B55E30, Void, (Game &game, u32 matrix, float f0, float f1, float f2, float f3, float f4, float f5)) {
    const float x0 = f0, x1 = f1;
    const float y0 = f2, y1 = f3;
    const float z0 = f4, z1 = f5;
    const float one = float_at(game, 0x08CB61B0u);
    const float inverse_x = one / (x0 - x1);
    const float inverse_y = one / (y0 - y1);
    const float inverse_z = one / (z0 - z1);
    const float scale = float_at(game, 0x08CB61B4u);
    put_float(game, matrix + 0x3Cu, one);
    for (const u32 offset : {0x4u, 0x8u, 0xCu, 0x10u, 0x18u, 0x1Cu, 0x20u}) put(game, matrix + offset, 0u);
    put_float(game, matrix + 0x30u, psp_mul(inverse_x, x0 + x1));
    put_float(game, matrix, psp_mul(inverse_x, scale));
    put_float(game, matrix + 0x14u, psp_mul(inverse_y, scale));
    put_float(game, matrix + 0x28u, inverse_z + inverse_z);
    put_float(game, matrix + 0x34u, psp_mul(inverse_y, y0 + y1));
    put_float(game, matrix + 0x38u, psp_mul(inverse_z, z0 + z1));
    put(game, matrix + 0x24u, 0u);
    put(game, matrix + 0x2Cu, 0u);
}

} // namespace gt::game
