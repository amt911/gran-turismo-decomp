// Structured rewrites of functions from 0892A454 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_0892A454 {

using namespace gt::game::structured;

// a0 = vector of 28-byte elements, a1 = record {count, list}: resizes the vector to `count` elements (erasing the tail or
// appending copies of a temporary built from the record), then hands element i the i-th word of the list.
void func_0892A454(Runtime &rt, AllegrexContext &ctx) {
    const u32 vector = argument(ctx, 0);
    const u32 record = argument(ctx, 1);
    GuestFrame frame(ctx, 0x40u);
    const u32 prototype = frame.at(4u);
    const u32 wanted = word(rt, record);  // read before the call (its delay slot)
    call(rt, ctx, 0x0892A424u, {prototype, record});
    const u32 end = word(rt, vector + 4u);
    const u32 begin = word(rt, vector);
    const u32 size = static_cast<u32>(signed_of(end - begin) / 28);
    if (wanted < size) {
        call(rt, ctx, 0x08BDEE7Cu, {vector, begin + wanted * 28u, end, end});
    } else {
        call(rt, ctx, 0x08BDF434u, {vector, end, wanted - size, prototype});
    }
    call(rt, ctx, 0x08BDD7C8u, {word(rt, frame.at(0x14u)), word(rt, frame.at(0x18u)), frame.at(1u)});
    const u32 second_buffer = word(rt, frame.at(0x14u));
    if (second_buffer != 0u) call(rt, ctx, 0x08B35254u, {second_buffer});
    call(rt, ctx, 0x08BDD7B8u, {word(rt, frame.at(8u)), word(rt, frame.at(0xCu)), frame.at(0u)});
    const u32 first_buffer = word(rt, frame.at(8u));
    if (first_buffer != 0u) call(rt, ctx, 0x08B35254u, {first_buffer});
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
    give(ctx, 0u);  // the failed `index < count` test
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
    const u32 low = word(rt, self + 0xB0u);  // both read again after the call
    const u32 high = word(rt, self + 0xB4u);
    call(rt, ctx, 0x08936584u, {handle, argument(ctx, 1), low, high, frame.at(0u)});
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
    // The id lives in the frame and is read back from there after each call.
    const u32 saved_low = frame.at(0xF0u);
    const u32 saved_high = frame.at(0xF4u);
    put(rt, saved_low, id_low);
    put(rt, saved_high, id_high);

    const u32 holder = call(rt, ctx, 0x089363FCu, {object, argument(ctx, 1), id_low, id_high});
    if (call(rt, ctx, 0x089368DCu, {holder, 0u, word(rt, saved_low), word(rt, saved_high)}) == 0u) {
        give(ctx, 0u);
        return;
    }
    const u32 second_holder = call(rt, ctx, 0x089363FCu);
    call(rt, ctx, 0x08936584u, {second_holder, 0u, word(rt, saved_low), word(rt, saved_high), first_record});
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
    put(rt, object + 8u, word(rt, saved_low));
    put(rt, object + 0xCu, word(rt, saved_high));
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
    // The + 1 wraps: an infinite or NaN value truncates to INT_MAX and ends up at level 2.
    s32 level = signed_of(static_cast<u32>(trunc_word(scaled)) + 1u);
    if (level >= 4) level = 4;
    if (level < 2) level = 2;
    put(rt, argument(ctx, 2), flag != 0u ? static_cast<u32>(level) * 50u : static_cast<u32>(level) * 80u);
    put(rt, argument(ctx, 3), u8_at(rt, record + 5132u) * 100u);
    const u32 value = u8_at(rt, record + 5133u) * 1000u;
    put(rt, argument(ctx, 4), value);
    give(ctx, value);
}

} // namespace st_0892A454
} // namespace gt::game

GT_DECOMP(0x0892A454u, gt::game::st_0892A454::func_0892A454, gt::ReturnKind::Word);
GT_DECOMP(0x089333A0u, gt::game::st_0892A454::func_089333A0, gt::ReturnKind::Word);
GT_DECOMP(0x08935640u, gt::game::st_0892A454::func_08935640, gt::ReturnKind::Word);
GT_DECOMP(0x0893C320u, gt::game::st_0892A454::func_0893C320, gt::ReturnKind::Word);
