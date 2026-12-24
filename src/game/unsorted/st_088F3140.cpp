// Structured rewrites of functions from 088F3140 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_088F3140 {

using namespace gt::game::structured;

// Draws particle a1 of system a0 as a rotated quad: colour from 0x088F3084, corners from the rotation 0x08B580F0 gives
// for the record's angle, texture coordinates chosen by the top bits of the record's byte +2.
void func_088F3140(Runtime &rt, AllegrexContext &ctx) {
    const u32 system = argument(ctx, 0);
    const u32 particle = argument(ctx, 1);
    GuestFrame frame(ctx, 0x60u);
    const u32 record = word(rt, system + 4u) + (word(rt, particle + 0xCu) << 6);
    const u32 colour = call(rt, ctx, 0x088F3084u, {system, particle});
    const float angle = float_at(rt, record + 0x14u);
    const u32 frame_index = u8_at(rt, record + 2u) >> 6;
    const u32 low_slot = frame.at(0u);
    const u32 high_slot = frame.at(4u);
    call(rt, ctx, 0x08B580F0u, {low_slot, high_slot}, {angle});
    const float low = float_at(rt, low_slot);
    const float high = float_at(rt, high_slot);
    const float size = float_at(rt, record + 8u);
    const float x = float_at(rt, particle);
    const float y = float_at(rt, particle + 4u);
    const float z = float_at(rt, particle + 8u);
    const float sum = size * (high + low);
    const float difference = (high - low) * size;
    const u32 corners = frame.at(8u);
    put_float(rt, corners + 0x0u, difference + x);
    put_float(rt, corners + 0x4u, sum + y);
    put_float(rt, corners + 0x8u, z);
    put_float(rt, corners + 0xCu, x - sum);
    put_float(rt, corners + 0x10u, difference + y);
    put_float(rt, corners + 0x14u, z);
    put_float(rt, corners + 0x18u, sum + x);
    put_float(rt, corners + 0x1Cu, y - difference);
    put_float(rt, corners + 0x20u, z);
    put_float(rt, corners + 0x24u, x - difference);
    put_float(rt, corners + 0x28u, y - sum);
    put_float(rt, corners + 0x2Cu, z);
    put_float(rt, corners + 0x30u, z);
    put_float(rt, corners + 0x34u, z);
    call(rt, ctx, 0x088F2F90u, {system, corners, 0x08C8A2A0u + frame_index * 32u, colour, colour, 4u});
}

// Copies the 16 bytes src -> dst, writes dst+0x10..+0x18 from pair and dst+0x1C..+0x2C from ext, clears word dst+0x30
// and bytes dst+0xFC/+0xFD, sets bit 8 / clears bit 9 of word dst+0x100, and returns that word.
void func_088F7364(Runtime &rt, AllegrexContext &ctx) {
    const u32 dst = argument(ctx, 0);
    const u32 src = argument(ctx, 1);
    const u32 pair = argument(ctx, 2);
    const u32 ext = argument(ctx, 3);
    for (u32 offset = 0u; offset < 0x10u; offset += 4u) put_float(rt, dst + offset, float_at(rt, src + offset));
    put_float(rt, dst + 0x1Cu, float_at(rt, ext));
    put_float(rt, dst + 0x20u, float_at(rt, ext + 4u));
    put_float(rt, dst + 0x24u, float_at(rt, ext + 8u));
    put_float(rt, dst + 0x28u, float_at(rt, ext + 0xCu));
    put_float(rt, dst + 0x2Cu, float_at(rt, ext + 0x10u));
    put_float(rt, dst + 0x10u, float_at(rt, pair));
    put_float(rt, dst + 0x14u, float_at(rt, pair + 4u));
    put_float(rt, dst + 0x18u, float_at(rt, pair + 8u));
    const u32 old_flags = word(rt, dst + 0x100u);
    put(rt, dst + 0x30u, 0u);
    const u32 flags = with_bit_field(old_flags | 0x100u, 0u, 9u, 1u);
    put(rt, dst + 0x100u, flags);
    put8(rt, dst + 0xFCu, 0u);
    put8(rt, dst + 0xFDu, 0u);
    give(ctx, flags);
}

// a0 = vector of 28-byte elements, a1 = record {count, list}: resizes the vector to `count` elements (erasing the tail or
// appending copies of a temporary built from the record), then hands element i the i-th word of the list.
void func_0892A454(Runtime &rt, AllegrexContext &ctx) {
    const u32 vector = argument(ctx, 0);
    const u32 record = argument(ctx, 1);
    GuestFrame frame(ctx, 0x40u);
    const u32 prototype = frame.at(4u);
    call(rt, ctx, 0x0892A424u, {prototype, record});
    const u32 end = word(rt, vector + 4u);
    const u32 begin = word(rt, vector);
    const u32 size = static_cast<u32>(signed_of(end - begin) / 28);
    if (word(rt, record) < size) {
        call(rt, ctx, 0x08BDEE7Cu, {vector, begin + word(rt, record) * 28u, end, end});
    } else {
        call(rt, ctx, 0x08BDF434u, {vector, end, word(rt, record) - size, prototype});
    }
    call(rt, ctx, 0x08BDD7C8u, {word(rt, frame.at(0x14u)), word(rt, frame.at(0x18u)), frame.at(1u)});
    const u32 second_buffer = word(rt, frame.at(0x14u));
    if (second_buffer == 0u) {
        call(rt, ctx, 0x08BDD7B8u, {word(rt, frame.at(8u)), word(rt, frame.at(0xCu)), frame.at(0u)});
    } else {
        call(rt, ctx, 0x08B35254u, {second_buffer});
        call(rt, ctx, 0x08BDD7B8u, {word(rt, frame.at(8u)), word(rt, frame.at(0xCu)), frame.at(0u)});
    }
    const u32 first_buffer = word(rt, frame.at(8u));
    if (first_buffer == 0u) give(ctx, word(rt, record));
    if (first_buffer != 0u) call(rt, ctx, 0x08B35254u, {first_buffer});
    // The original loads the record count into v0 in the delay slot of the first null test, and again after the last
    // release: the loop below loads it a third time only on its own paths, so v0 on the two exits is set explicitly.
    const u32 count = word(rt, record);
    if (count == 0u) {
        give(ctx, count);
        return;
    }
    u32 index = 0u;
    u32 offset = 0u;
    do {
        const u32 value = word(rt, word(rt, record + 4u) + index * 4u);
        call(rt, ctx, 0x0892A37Cu, {word(rt, vector) + offset, value});
        ++index;
        offset += 28u;
    } while (index < word(rt, record));
    give(ctx, 1u);
}

// When self+0xB0 and self+0xB4 are both -1 returns -1; otherwise fills a stack record from that pair through
// 0x089363FC and 0x08936584 and returns the record's byte at +2.
void func_089333A0(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    GuestFrame frame(ctx, 0x20u);
    const u32 field_b0 = word(rt, self + 0xB0u);
    if (field_b0 == 0xFFFFFFFFu && word(rt, self + 0xB4u) == field_b0) {
        give(ctx, 0xFFFFFFFFu);
        return;
    }
    const u32 handle = call(rt, ctx, 0x089363FCu, {0xFFFFFFFFu});
    const u32 field_b4 = word(rt, self + 0xB4u);
    call(rt, ctx, 0x08936584u, {handle, argument(ctx, 1), field_b0, field_b4, frame.at(0u)});
    give(ctx, u8_at(rt, frame.at(2u)));
}

// Fills the object a0 from the records of the 64-bit id (a2, a3) and of the id that first record names. Answers 0 when a
// lookup fails or one of the pairs at +0x18..+0x60 is all ones, else whether 0x0892ED70 accepts the object.
void func_08935640(Runtime &rt, AllegrexContext &ctx) {
    // {offset in the object, offset in the second record}, in the order they are stored.
    static constexpr u32 kFields[][2] = {
        {0x1Cu, 0x04u}, {0x20u, 0x08u}, {0x24u, 0x0Cu}, {0x28u, 0x28u}, {0x2Cu, 0x2Cu}, {0x30u, 0x58u},
        {0x34u, 0x5Cu}, {0x38u, 0x48u}, {0x3Cu, 0x4Cu}, {0x40u, 0x50u}, {0x44u, 0x54u}, {0x48u, 0x10u},
        {0x4Cu, 0x14u}, {0x50u, 0xB8u}, {0x54u, 0xBCu}, {0x58u, 0xC0u}, {0x5Cu, 0xC4u}, {0x60u, 0xC8u},
        {0x64u, 0xCCu}, {0x68u, 0x40u}, {0x6Cu, 0x44u}, {0x70u, 0x38u}, {0x74u, 0x3Cu}, {0x78u, 0x30u},
        {0x7Cu, 0x34u}, {0x80u, 0x70u}, {0x84u, 0x74u}, {0x88u, 0x78u}, {0x8Cu, 0x7Cu}, {0x90u, 0x80u},
        {0x94u, 0x84u}, {0x98u, 0x88u}, {0x9Cu, 0x8Cu}, {0xA0u, 0x60u}, {0xA4u, 0x64u}, {0xA8u, 0x68u},
        {0xACu, 0x6Cu}, {0xB0u, 0xA8u}, {0xB4u, 0xACu}, {0xB8u, 0xA0u}, {0xBCu, 0xA4u}, {0xC0u, 0xB0u},
        {0xC4u, 0xB4u}, {0xC8u, 0x98u}, {0xCCu, 0x9Cu}, {0xD0u, 0x90u}, {0xD4u, 0x94u}, {0xD8u, 0x18u},
        {0xDCu, 0x1Cu}, {0xE0u, 0x20u}, {0xE4u, 0x24u},
    };
    const u32 object = argument(ctx, 0);
    const u32 id_low = argument(ctx, 2);
    const u32 id_high = argument(ctx, 3);
    GuestFrame frame(ctx, 0x150u);
    const u32 first_record = frame.at(0u);
    const u32 second_record = frame.at(0x18u);
    put(rt, frame.at(0xF0u), id_low);
    put(rt, frame.at(0xF4u), id_high);

    const u32 holder = call(rt, ctx, 0x089363FCu, {object, argument(ctx, 1), id_low, id_high});
    if (call(rt, ctx, 0x089368DCu, {holder, 0u, id_low, id_high}) == 0u) {
        give(ctx, 0u);
        return;
    }
    const u32 second_holder = call(rt, ctx, 0x089363FCu);
    call(rt, ctx, 0x08936584u, {second_holder, 0u, id_low, id_high, first_record});
    if (word(rt, first_record + 8u) == 0xFFFFFFFFu && word(rt, first_record + 0xCu) == 0xFFFFFFFFu) {
        give(ctx, 0u);
        return;
    }
    const u32 third_holder = call(rt, ctx, 0x089363FCu);
    if (call(rt, ctx, 0x089368DCu,
             {third_holder, 0u, word(rt, first_record + 8u), word(rt, first_record + 0xCu)}) == 0u) {
        give(ctx, 0u);
        return;
    }
    const u32 fourth_holder = call(rt, ctx, 0x089363FCu);
    call(rt, ctx, 0x08936584u,
         {fourth_holder, 0u, word(rt, first_record + 8u), word(rt, first_record + 0xCu), second_record});
    call(rt, ctx, 0x089322CCu, {object});

    // The original stages these pairs of the second record in its frame, where the later calls still see them.
    static constexpr u32 kStaged[] = {0x38u, 0x30u, 0x70u, 0x78u, 0x80u};
    u32 staged = 0xF8u;
    for (const u32 field : kStaged) {
        put(rt, frame.at(staged), word(rt, second_record + field));
        put(rt, frame.at(staged + 4u), word(rt, second_record + field + 4u));
        staged += 8u;
    }
    put(rt, object, word(rt, first_record));
    put(rt, object + 4u, word(rt, first_record + 4u));
    put(rt, object + 0x18u, word(rt, second_record));
    put(rt, object + 8u, id_low);
    put(rt, object + 0xCu, id_high);
    for (const auto &field : kFields) put(rt, object + field[0], word(rt, second_record + field[1]));
    put(rt, object + 0xE8u, 0xFFFFFFFFu);
    put(rt, object + 0xECu, 0xFFFFFFFFu);

    for (u32 offset = 0x18u; offset <= 0x60u; offset += 8u) {
        if (word(rt, object + offset) == 0xFFFFFFFFu && word(rt, object + offset + 4u) == 0xFFFFFFFFu) {
            give(ctx, 0u);
            return;
        }
    }
    // The pairs +0x64 and +0xA0..+0xAC of the second record are still in the argument registers here.
    call(rt, ctx, 0x08934238u,
         {object, word(rt, second_record + 0x64u), word(rt, second_record + 0x68u), word(rt, second_record + 0x6Cu),
          word(rt, second_record + 0xA8u), word(rt, second_record + 0xACu), word(rt, second_record + 0xA0u),
          word(rt, second_record + 0xA4u)});
    const u32 extra_low = word(rt, first_record + 0x10u);
    const u32 extra_high = word(rt, first_record + 0x14u);
    put8(rt, object + 0x10u, 0u);
    u32 accepted;
    if (extra_low != 0xFFFFFFFFu || extra_high != 0xFFFFFFFFu) {
        call(rt, ctx, 0x089354CCu, {object, 0u, extra_low, extra_high});
        accepted = call(rt, ctx, 0x0892ED70u, {object});
    } else {
        accepted = call(rt, ctx, 0x0892ED70u, {object, 0u, extra_low, extra_high});
    }
    give(ctx, accepted != 0u ? 1u : 0u);
}

// Writes the setup record's derived values: *flag = word 0x08D6950C; *a = 50 or (flag clear) 80 times a level 2..4 from
// the +0xC record's float +0x1360; *b = 100 * byte +0x140C; *c = 1000 * byte +0x140D; returns *c.
void func_0893C320(Runtime &rt, AllegrexContext &ctx) {
    const u32 record = word(rt, argument(ctx, 0) + 0xCu);
    const u32 flag = word(rt, 0x08D6950Cu);
    put(rt, argument(ctx, 1), flag);
    const float scaled = psp_mul(float_at(rt, record + 4960u), float_of(0x3F8CCCCDu)) / float_of(0x41B1C71Du);
    s32 level = trunc_word(scaled) + 1;
    if (level >= 4) level = 4;
    if (level < 2) level = 2;
    put(rt, argument(ctx, 2), flag != 0u ? static_cast<u32>(level) * 50u : static_cast<u32>(level) * 80u);
    put(rt, argument(ctx, 3), u8_at(rt, record + 5132u) * 100u);
    const u32 value = u8_at(rt, record + 5133u) * 1000u;
    put(rt, argument(ctx, 4), value);
    give(ctx, value);
}

} // namespace st_088F3140
} // namespace gt::game

GT_DECOMP(0x088F3140u, gt::game::st_088F3140::func_088F3140, gt::ReturnKind::Word);
GT_DECOMP(0x088F7364u, gt::game::st_088F3140::func_088F7364, gt::ReturnKind::Word);
GT_DECOMP(0x0892A454u, gt::game::st_088F3140::func_0892A454, gt::ReturnKind::Word);
GT_DECOMP(0x089333A0u, gt::game::st_088F3140::func_089333A0, gt::ReturnKind::Word);
GT_DECOMP(0x08935640u, gt::game::st_088F3140::func_08935640, gt::ReturnKind::Word);
GT_DECOMP(0x0893C320u, gt::game::st_088F3140::func_0893C320, gt::ReturnKind::Word);
