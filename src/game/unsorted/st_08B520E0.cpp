// Structured rewrites of functions from 08B520E0 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/globals/08C95.hpp"
#include "gt/globals/08CB6.hpp"
#include "gt/globals/08D6C.hpp"
#include "gt/globals/08D6D.hpp"
#include "gt/types/08AF.hpp"
#include "gt/types/08B5.hpp"
#include "gt/types/shared.hpp"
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
        switch (methods_08C955B8[kind]) {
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
GT_FUNCTION(0x08B52578u, func_08B52578, Word, (Game &game, Ptr<Object_08AF6CE0> block)) {
    constexpr u32 kState = &g_08D6CE00;
    const Ptr<Object_08B52578_params> params = address_of(block->f18);
    for (u32 i = 0u; i < 11u; ++i) table_08D6D048[i] = params->f0[i];
    const u32 reference = block->f0;
    if (reference != 0u) {
        const Ptr<Object_08B52578_list> list = word(game, kState + 0x5Cu);
        list->f0 = with_bit_field(0x10000000u, reference >> 24, 16, 8);
        list->f4 = with_bit_field(0x0A000000u, block->f0, 0, 24);
        put(game, kState + 0x27Cu, 0x800u);
        put(game, kState + 0x5Cu, list + 8u);
    } else {
        const u32 base = block->f8;
        const Ptr<Object_08B52578_list_v2> list = word(game, kState + 0x5Cu);
        list->f0 = with_bit_field(0x48000000u, base >> 8, 0, 24);
        list->f4 = with_bit_field(0x49000000u, block->fC >> 8, 0, 24);
        list->f8 = with_bit_field(0x4A000000u, block->f10 >> 8, 0, 24);
        list->fC = with_bit_field(0x4B000000u, block->f14 >> 8, 0, 24);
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
        } while (signed_of(params->fA) >= rows_done);
        if (((params->fC - 4u) & 0xFFu) < 4u) {
            put(game, out, with_bit_field(0xB0000000u, block->f40.f4, 0, 24));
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
GT_FUNCTION(0x08B531FCu, func_08B531FC, Word, (Game &game, Ptr<Object_08B5314C> base, u32 index)) {
    return word(game, base + index * 32u + 0x30u) + base;
}

// Forwards to 0x08B53814 with the fixed arguments (1, 0xFFFF).
GT_FUNCTION(0x08B53838u, func_08B53838, Word, (Game &game)) {
    return func_08B53814(game, 1u, 0xFFFFu);
}

// Resets the object in a0 with `count` (a1) records of 0x1C bytes, takes a node from 0x08B54810 and links it at +0x14 with
// the object's words at +0 and +4.
GT_FUNCTION(0x08B54E98u, func_08B54E98, Word, (Game &game, Ptr<Object_08B54810> object, s32 count)) {
    GT_FRAME(0x10u);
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
    object->f10.f8 = 0u;
    object->f8 = 0u;
    object->f10.f0 = 0u;
    const Ptr<Object_08B54858_1> node = func_08B54810(game, object);
    object->f10.f4 = node;
    node->f18 = object + 0x14u;
    const u32 first = object->f0;
    put(game, object->f10.f4 + 4u, first);
    const u32 second = object->f4;
    const Ptr<Object_08B54858_1> linked = object->f10.f4;
    linked->f8 = second;
    return linked;
}

// Stores a0 clamped to at most 0xFFFF at 0x08D6D0C0 and returns it.
GT_FUNCTION(0x08B55570u, func_08B55570, Void, (Game &game, u32 requested)) {
    const u32 value = 0xFFFFu < requested ? 0xFFFFu : requested;
    g_08D6D0C0 = value;
}

// Keeps a0 in the graphics state (+0x2DC) and appends the command 0x12 with its low 24 bits to the display list.
GT_FUNCTION(0x08B55678u, func_08B55678, Void, (Game &game, u32 value)) {
    constexpr u32 kState = &g_08D6CE00;
    const Ptr<Object_08B55678_list> list = word(game, kState + 0x5Cu);
    const u32 command = with_bit_field(0x12000000u, value, 0, 24);
    put(game, kState + 0x2DCu, value);
    list->f0 = command;
    put(game, kState + 0x5Cu, list + 4u);
}

// Sets field `index` (a0) of the block (a2) from `value` (a1) and returns the mask of the group changed, 0 for no field.
GT_FUNCTION(0x08B5596Cu, func_08B5596C, Word, (Game &game, u32 index, u32 value, Ptr<Object_08B5596C_2> block)) {
    u32 changed = 0u;
    switch (index) {
    case 0u: changed = 0x200u; block->f25 = value; break;
    case 1u: changed = 0x200u; block->f26 = value; break;
    case 2u: changed = 0x200u; block->f24 = value; break;
    case 3u: changed = 0x40u; block->f18 = value; break;
    case 4u: changed = 0x40u; block->f19 = value; break;
    case 5u: changed = 0x80u; block->f1C = value; break;
    case 6u: changed = 0x80u; block->f1D = value; break;
    case 8u: changed = 4u; put8(game, block + 0xAu, value); break;
    case 9u: changed = 4u; block->f8 = value; break;
    case 10u: changed = 0x100u; block->f20 = value; break;
    case 11u: changed = 0x100u; block->f22 = value; break;
    case 13u: changed = 4u; block->f9 = value; break;
    case 14u:
        changed = 0x20u;
        block->f14 = with_bit_field(block->f14, value, 2, 5);
        break;
    case 15u: changed = 0x20u; put8(game, block + 0x15u, value); break;
    case 16u: changed = 0x20u; put8(game, block + 0x16u, static_cast<u32>(signed_of(value) >> 4)); break;
    case 17u: changed = 1u; put8(game, block, value); break;
    case 18u: changed = 1u; put8(game, block + 1u, value); break;
    case 19u: changed = 2u; block->f4 = value; break;
    case 20u: changed = 2u; block->f5 = value; break;
    case 21u:
        changed = 0x400u;
        block->f2A = static_cast<u32>(signed_of(value) >> 16);
        block->f29 = static_cast<u32>(signed_of(value) >> 8);
        block->f28 = value;
        break;
    default: break;
    }
    return changed;
}

// Builds in a0 a 4x4 orthographic projection matrix from left/right (f12, f13), top/bottom (f14, f15) and the two depth
// planes (f16, f17).
GT_FUNCTION(0x08B55E30u, func_08B55E30, Void, (Game &game, Ptr<Object_08B55E30> matrix, float f0, float f1, float f2, float f3, float f4, float f5)) {
    const float x0 = f0, x1 = f1;
    const float y0 = f2, y1 = f3;
    const float z0 = f4, z1 = f5;
    const float one = g_08CB61B0;
    const float inverse_x = one / (x0 - x1);
    const float inverse_y = one / (y0 - y1);
    const float inverse_z = one / (z0 - z1);
    const float scale = g_08CB61B4;
    matrix->f3C = one;
    for (const u32 offset : {0x4u, 0x8u, 0xCu, 0x10u, 0x18u, 0x1Cu, 0x20u}) put(game, matrix + offset, 0u);
    matrix->f30 = psp_mul(inverse_x, x0 + x1);
    matrix->f0 = psp_mul(inverse_x, scale);
    matrix->f14 = psp_mul(inverse_y, scale);
    matrix->f28 = inverse_z + inverse_z;
    matrix->f34 = psp_mul(inverse_y, y0 + y1);
    matrix->f38 = psp_mul(inverse_z, z0 + z1);
    matrix->f24 = 0u;
    matrix->f2C = 0u;
}

} // namespace gt::game
