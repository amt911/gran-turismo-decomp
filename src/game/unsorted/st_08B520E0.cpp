// Structured rewrites of functions from 08B520E0 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_08B520E0 {

using namespace gt::game::structured;

// Forwards to 0x08B5209C with the fixed arguments (1, 0xFFFF).
void func_08B520E0(Runtime &rt, AllegrexContext &ctx) {
    tail_call(ctx, 0x08B5209Cu, {1u, 0xFFFFu});
}

// Forwards to 0x08B5209C with the fixed arguments (0, 0xFFFF).
void func_08B520EC(Runtime &rt, AllegrexContext &ctx) {
    tail_call(ctx, 0x08B5209Cu, {0u, 0xFFFFu});
}

// Value for a kind below 11, chosen by the case address in the jump table at 0x08C955B8: 8, 16, 32 or 4; otherwise 0.
void func_08B52320(Runtime &rt, AllegrexContext &ctx) {
    const u32 kind = argument(ctx, 0);
    u32 value = 0u;
    if (kind < 11u) {
        switch (word(rt, 0x08C955B8u + kind * 4u)) {
        case 0x08B52344u: value = 8u; break;
        case 0x08B52354u: value = 16u; break;
        case 0x08B5235Cu: value = 32u; break;
        case 0x08B52364u: value = 4u; break;
        default: break;
        }
    }
    give(ctx, value);
}

// Colour-lookup upload for the block in a0: saves its 11 parameter words (block+0x18) and appends to the display list either
// a two-word reference (block[0] set) or the base commands, one triple per row (block+0x40) and, for types 4-7, two more.
void func_08B52578(Runtime &rt, AllegrexContext &ctx) {
    constexpr u32 kState = 0x08D6CE00u;
    const u32 block = argument(ctx, 0);
    const u32 params = block + 0x18u;
    for (u32 i = 0u; i < 11u; ++i) put(rt, 0x08D6D048u + i * 4u, word(rt, params + i * 4u));
    const u32 reference = word(rt, block);
    if (reference != 0u) {
        const u32 list = word(rt, kState + 0x5Cu);
        put(rt, list, with_bit_field(0x10000000u, reference >> 24, 16, 8));
        put(rt, list + 4u, with_bit_field(0x0A000000u, word(rt, block), 0, 24));
        put(rt, kState + 0x27Cu, 0x800u);
        put(rt, kState + 0x5Cu, list + 8u);
    } else {
        const u32 base = word(rt, block + 8u);
        const u32 list = word(rt, kState + 0x5Cu);
        put(rt, list, with_bit_field(0x48000000u, base >> 8, 0, 24));
        put(rt, list + 4u, with_bit_field(0x49000000u, word(rt, block + 0xCu) >> 8, 0, 24));
        put(rt, list + 8u, with_bit_field(0x4A000000u, word(rt, block + 0x10u) >> 8, 0, 24));
        put(rt, list + 0xCu, with_bit_field(0x4B000000u, word(rt, block + 0x14u) >> 8, 0, 24));
        u32 out = list + 0x10u;
        u32 row = block + 0x40u;
        u32 first_tag = 0xA0000000u;
        u32 second_tag = 0xA8000000u;
        u32 third_tag = 0xB8000000u;
        s32 rows_done = 0;
        do {
            put(rt, out, with_bit_field(first_tag, word(rt, row + 8u), 0, 24));
            ++rows_done;
            const u32 format = u8_at(rt, row + 0xBu);
            const u32 width = u16_at(rt, row + 0xCu);
            put(rt, out + 4u, with_bit_field(with_bit_field(second_tag, format, 16, 8), width, 0, 11));
            const u32 high = u8_at(rt, row + 0xFu);
            const u32 low = u8_at(rt, row + 0xEu);
            put(rt, out + 8u, with_bit_field(with_bit_field(third_tag, high, 8, 8), low, 0, 8));
            first_tag += 0x01000000u;
            second_tag += 0x01000000u;
            third_tag += 0x01000000u;
            row += 8u;
            out += 0xCu;
        } while (signed_of(u8_at(rt, params + 0xAu)) >= rows_done);
        if (((u8_at(rt, params + 0xCu) - 4u) & 0xFFu) < 4u) {
            put(rt, out, with_bit_field(0xB0000000u, word(rt, block + 0x44u), 0, 24));
            put(rt, out + 4u, with_bit_field(0xB1000000u, u8_at(rt, block + 0x47u), 16, 8));
            out += 8u;
        }
        put(rt, kState + 0x27Cu, 0xFFFu);
        put(rt, kState + 0x5Cu, out);
    }
    const u32 flags = word(rt, kState + 0x6Cu);
    put(rt, kState + 0x278u, 0xFFFu);
    put(rt, kState + 0x6Cu, flags | 0x80u);
    give(ctx, kState);
}

// Allocates (0x08B59AC8) unit * (width rounded up to 64) * height bytes, unit 4 for kind 3 else 2, and describes it in the
// object (a0 = object, a1 = width, a2 = height, a3 = kind). Returns 1 when the block was allocated.
void func_08B52870(Runtime &rt, AllegrexContext &ctx) {
    const u32 object = argument(ctx, 0);
    const u32 width = argument(ctx, 1);
    const u32 height = argument(ctx, 2);
    const u32 kind = argument(ctx, 3);
    GuestFrame frame(ctx, 0x20u);
    const u32 unit = kind == 3u ? 4u : 2u;
    const u32 stride = (width + 0x3Fu) & ~0x3Fu;
    const u32 block = call(rt, ctx, 0x08B59AC8u, {unit * stride * height, stride, height, kind ^ 3u});
    put(rt, object, block);
    u32 allocated = 0u;
    if (block != 0u) {
        put(rt, object + 0x1Cu, height);
        allocated = 1u;
        put(rt, object + 4u, kind);
        put(rt, object + 0x18u, width);
        put(rt, object + 8u, width);
        put(rt, object + 0xCu, height);
        put(rt, object + 0x10u, 0u);
        put(rt, object + 0x14u, 0u);
    }
    give(ctx, allocated);
}

// Address of the data of entry `index` (32-byte entries): the offset at entry+0x30 added to the base (a0 = base, a1 = index).
void func_08B531FC(Runtime &rt, AllegrexContext &ctx) {
    const u32 base = argument(ctx, 0);
    const u32 index = argument(ctx, 1);
    give(ctx, word(rt, base + index * 32u + 0x30u) + base);
}

// Forwards to 0x08B53814 with the fixed arguments (1, 0xFFFF).
void func_08B53838(Runtime &rt, AllegrexContext &ctx) {
    tail_call(ctx, 0x08B53814u, {1u, 0xFFFFu});
}

// Resets the object in a0 with `count` (a1) records of 0x1C bytes, takes a node from 0x08B54810 and links it at +0x14 with
// the object's words at +0 and +4.
void func_08B54E98(Runtime &rt, AllegrexContext &ctx) {
    const u32 object = argument(ctx, 0);
    const s32 count = signed_of(argument(ctx, 1));
    GuestFrame frame(ctx, 0x10u);
    if (count > 0) {
        u32 record = object + 0x10u;
        for (s32 i = 0; i < count; ++i) {
            put(rt, record + 0x18u, 0u);
            put(rt, record + 0x14u, 0u);
            put(rt, record + 0x10u, 0u);
            put(rt, record + 0xCu, 0u);
            put(rt, record + 0x20u, 0u);
            put(rt, record + 0x1Cu, 0u);
            put(rt, record + 0x24u, 0u);
            record += 0x1Cu;
        }
    }
    put(rt, object + 0x18u, 0u);
    put(rt, object + 8u, 0u);
    put(rt, object + 0x10u, 0u);
    const u32 node = call(rt, ctx, 0x08B54810u, {object, static_cast<u32>(count)});
    put(rt, object + 0x14u, node);
    put(rt, node + 0x18u, object + 0x14u);
    const u32 first = word(rt, object);
    put(rt, word(rt, object + 0x14u) + 4u, first);
    const u32 second = word(rt, object + 4u);
    const u32 linked = word(rt, object + 0x14u);
    put(rt, linked + 8u, second);
    give(ctx, linked);
}

// Stores a0 clamped to at most 0xFFFF at 0x08D6D0C0 and returns it.
void func_08B55570(Runtime &rt, AllegrexContext &ctx) {
    const u32 requested = argument(ctx, 0);
    const u32 value = 0xFFFFu < requested ? 0xFFFFu : requested;
    put(rt, 0x08D6D0C0u, value);
    give(ctx, value);
}

// Keeps a0 in the graphics state (+0x2DC) and appends the command 0x12 with its low 24 bits to the display list.
void func_08B55678(Runtime &rt, AllegrexContext &ctx) {
    constexpr u32 kState = 0x08D6CE00u;
    const u32 value = argument(ctx, 0);
    const u32 list = word(rt, kState + 0x5Cu);
    const u32 command = with_bit_field(0x12000000u, value, 0, 24);
    put(rt, kState + 0x2DCu, value);
    put(rt, list, command);
    put(rt, kState + 0x5Cu, list + 4u);
    give(ctx, command);
}

// Sets field `index` (a0) of the block (a2) from `value` (a1) and returns the mask of the group changed, 0 for no field.
void func_08B5596C(Runtime &rt, AllegrexContext &ctx) {
    const u32 index = argument(ctx, 0);
    const u32 value = argument(ctx, 1);
    const u32 block = argument(ctx, 2);
    u32 changed = 0u;
    switch (index) {
    case 0u: changed = 0x200u; put8(rt, block + 0x25u, value); break;
    case 1u: changed = 0x200u; put8(rt, block + 0x26u, value); break;
    case 2u: changed = 0x200u; put8(rt, block + 0x24u, value); break;
    case 3u: changed = 0x40u; put8(rt, block + 0x18u, value); break;
    case 4u: changed = 0x40u; put8(rt, block + 0x19u, value); break;
    case 5u: changed = 0x80u; put8(rt, block + 0x1Cu, value); break;
    case 6u: changed = 0x80u; put8(rt, block + 0x1Du, value); break;
    case 8u: changed = 4u; put8(rt, block + 0xAu, value); break;
    case 9u: changed = 4u; put8(rt, block + 8u, value); break;
    case 10u: changed = 0x100u; put8(rt, block + 0x20u, value); break;
    case 11u: changed = 0x100u; put8(rt, block + 0x22u, value); break;
    case 13u: changed = 4u; put8(rt, block + 9u, value); break;
    case 14u:
        changed = 0x20u;
        put(rt, block + 0x14u, with_bit_field(word(rt, block + 0x14u), value, 2, 5));
        break;
    case 15u: changed = 0x20u; put8(rt, block + 0x15u, value); break;
    case 16u: changed = 0x20u; put8(rt, block + 0x16u, static_cast<u32>(signed_of(value) >> 4)); break;
    case 17u: changed = 1u; put8(rt, block, value); break;
    case 18u: changed = 1u; put8(rt, block + 1u, value); break;
    case 19u: changed = 2u; put8(rt, block + 4u, value); break;
    case 20u: changed = 2u; put8(rt, block + 5u, value); break;
    case 21u:
        changed = 0x400u;
        put8(rt, block + 0x2Au, static_cast<u32>(signed_of(value) >> 16));
        put8(rt, block + 0x29u, static_cast<u32>(signed_of(value) >> 8));
        put8(rt, block + 0x28u, value);
        break;
    default: break;
    }
    give(ctx, changed);
}

// Builds in a0 a 4x4 orthographic projection matrix from left/right (f12, f13), top/bottom (f14, f15) and the two depth
// planes (f16, f17).
void func_08B55E30(Runtime &rt, AllegrexContext &ctx) {
    const u32 matrix = argument(ctx, 0);
    const float x0 = float_argument(ctx, 0), x1 = float_argument(ctx, 1);
    const float y0 = float_argument(ctx, 2), y1 = float_argument(ctx, 3);
    const float z0 = float_argument(ctx, 4), z1 = float_argument(ctx, 5);
    const float one = float_at(rt, 0x08CB61B0u);
    const float inverse_x = one / (x0 - x1);
    const float inverse_y = one / (y0 - y1);
    const float inverse_z = one / (z0 - z1);
    const float scale = float_at(rt, 0x08CB61B4u);
    put_float(rt, matrix + 0x3Cu, one);
    for (const u32 offset : {0x4u, 0x8u, 0xCu, 0x10u, 0x18u, 0x1Cu, 0x20u}) put(rt, matrix + offset, 0u);
    put_float(rt, matrix + 0x30u, psp_mul(inverse_x, x0 + x1));
    put_float(rt, matrix, psp_mul(inverse_x, scale));
    put_float(rt, matrix + 0x14u, psp_mul(inverse_y, scale));
    put_float(rt, matrix + 0x28u, inverse_z + inverse_z);
    put_float(rt, matrix + 0x34u, psp_mul(inverse_y, y0 + y1));
    put_float(rt, matrix + 0x38u, psp_mul(inverse_z, z0 + z1));
    put(rt, matrix + 0x24u, 0u);
    put(rt, matrix + 0x2Cu, 0u);
    give(ctx, 0x08CB0000u);
}

} // namespace st_08B520E0
} // namespace gt::game

GT_DECOMP(0x08B520E0u, gt::game::st_08B520E0::func_08B520E0, gt::ReturnKind::Word);
GT_DECOMP(0x08B520ECu, gt::game::st_08B520E0::func_08B520EC, gt::ReturnKind::Word);
GT_DECOMP(0x08B52320u, gt::game::st_08B520E0::func_08B52320, gt::ReturnKind::Word);
GT_DECOMP(0x08B52578u, gt::game::st_08B520E0::func_08B52578, gt::ReturnKind::Word);
GT_DECOMP(0x08B52870u, gt::game::st_08B520E0::func_08B52870, gt::ReturnKind::Word);
GT_DECOMP(0x08B531FCu, gt::game::st_08B520E0::func_08B531FC, gt::ReturnKind::Word);
GT_DECOMP(0x08B53838u, gt::game::st_08B520E0::func_08B53838, gt::ReturnKind::Word);
GT_DECOMP(0x08B54E98u, gt::game::st_08B520E0::func_08B54E98, gt::ReturnKind::Word);
GT_DECOMP(0x08B55570u, gt::game::st_08B520E0::func_08B55570, gt::ReturnKind::Word);
GT_DECOMP(0x08B55678u, gt::game::st_08B520E0::func_08B55678, gt::ReturnKind::Word);
GT_DECOMP(0x08B5596Cu, gt::game::st_08B520E0::func_08B5596C, gt::ReturnKind::Word);
GT_DECOMP(0x08B55E30u, gt::game::st_08B520E0::func_08B55E30, gt::ReturnKind::Word);
