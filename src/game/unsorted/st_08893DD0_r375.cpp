// Structured rewrites of functions from 08893DD0 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/functions/0889.hpp"
#include "gt/functions/0893.hpp"
#include "gt/functions/0895.hpp"
#include "gt/functions/08B7.hpp"
#include "gt/functions/088A.hpp"
#include "gt/functions/0894.hpp"
#include "gt/game/typed.hpp"
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_08893DD0_r375 {

using namespace gt::game::structured;

// `self` (a0), `first` (a1), `second` (a2), `third` (a3), `extra` (t0), `fourth` (t1) and floats f12/f13/f14: when the
// matrix at self+0x104 is empty and its holder's vtable float +0xC is not below f12, returns holder/vtable/float; else
// combines the transforms of second and first, rotates third/fourth/position by the quaternion of first and passes
// three 4-vectors to 0x0896108C(self+0x104, records), returning its result.
void func_088A7F1C(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    const u32 first = argument(ctx, 1);
    const u32 second = argument(ctx, 2);
    const u32 third = argument(ctx, 3);
    const u32 extra = argument(ctx, 4);
    const u32 fourth = argument(ctx, 5);
    const float f12 = float_argument(ctx, 0);
    const float f13 = float_argument(ctx, 1);
    const float f14 = float_argument(ctx, 2);
    GuestFrame frame(ctx, 0x110u);
    const u32 local = self + 0x104u;
    if (word(rt, local + 8u) == word(rt, local + 4u)) {
        const u32 holder = word(rt, local);
        const u32 table = word(rt, holder);
        const float probe = float_at(rt, table + 0xCu);
        give_pair(ctx, holder, table);
        give_float(ctx, probe);
        if (!(probe < f12)) return;
    }
    // Stores the pair the last call returned in two frame slots.
    const auto spill = [&](u32 low_slot, u32 high_slot) {
        put(rt, frame.at(low_slot), given(ctx));
        put(rt, frame.at(high_slot), given_high(ctx));
    };

    call(rt, ctx, 0x08BAE264u, {second + 0x50u, extra});
    spill(0x2Cu, 0x30u);
    spill(0xC0u, 0xC4u);
    call(rt, ctx, 0x08BAE250u, {second + 0x38u, frame.at(0x2Cu)});
    spill(0x34u, 0x38u);
    spill(0xC0u, 0xC4u);
    const u32 second_record = word(rt, frame.at(0x38u));
    call(rt, ctx, 0x08BAE2B0u, {frame.at(0x6Cu), word(rt, second_record), word(rt, second_record + 4u)});
    call(rt, ctx, 0x08BAE2FCu, {frame.at(0x3Cu), word(rt, frame.at(0x34u)), frame.at(0x6Cu)});

    call(rt, ctx, 0x08BAE264u, {first + 0x50u, third});
    spill(0x1Cu, 0x20u);
    spill(0xC0u, 0xC4u);
    call(rt, ctx, 0x08BAE250u, {first + 0x38u, frame.at(0x1Cu)});
    spill(0x24u, 0x28u);
    spill(0xC0u, 0xC4u);
    const u32 first_record = word(rt, frame.at(0x28u));
    call(rt, ctx, 0x08BAE2B0u, {frame.at(0x6Cu), word(rt, first_record), word(rt, first_record + 4u)});
    call(rt, ctx, 0x08BAE2FCu, {frame.at(0x48u), word(rt, frame.at(0x24u)), frame.at(0x6Cu)});
    call(rt, ctx, 0x08BAE330u, {frame.at(0x3Cu), frame.at(0x48u)});

    const u32 quaternion = call(rt, ctx, 0x08BAC230u, {first});
    put(rt, frame.at(0u), quaternion);
    put_float(rt, frame.at(0x78u), -float_at(rt, quaternion));
    put_float(rt, frame.at(0x7Cu), -float_at(rt, quaternion + 4u));
    put_float(rt, frame.at(0x80u), -float_at(rt, quaternion + 8u));
    put_float(rt, frame.at(0x84u), float_at(rt, quaternion + 0xCu));

    call(rt, ctx, 0x08BAE278u, {frame.at(0x78u), third});
    spill(0xC0u, 0xC4u);
    spill(0x14u, 0x18u);
    call(rt, ctx, 0x08BAC284u, {frame.at(0x54u), given(ctx), given_high(ctx)});
    call(rt, ctx, 0x08BAE278u, {frame.at(0x78u), fourth});
    spill(0xC0u, 0xC4u);
    spill(0xCu, 0x10u);
    call(rt, ctx, 0x08BAC284u, {frame.at(0x60u), given(ctx), given_high(ctx)});
    call(rt, ctx, 0x08BAE278u, {frame.at(0x78u), frame.at(0x3Cu)});
    spill(0xC0u, 0xC4u);
    spill(0x4u, 0x8u);
    call(rt, ctx, 0x08BAC284u, {frame.at(0x3Cu), given(ctx), given_high(ctx)});

    call(rt, ctx, 0x08BAE294u, {frame.at(0x88u), frame.at(0x54u)});
    call(rt, ctx, 0x08BAE294u, {frame.at(0x98u), frame.at(0x3Cu)});
    call(rt, ctx, 0x08BAE294u, {frame.at(0xA8u), frame.at(0x60u)});
    put_float(rt, frame.at(0x94u), f12);
    put_float(rt, frame.at(0xA4u), f13);
    put_float(rt, frame.at(0xB4u), f14);
    call(rt, ctx, 0x0896108Cu, {local, frame.at(0x88u)});
}

} // namespace st_08893DD0_r375
} // namespace gt::game

namespace gt::game {

using namespace structured;

// Looks up the five keys (5, 6, 4, 1, 2) in the table at *(this + 0x18) with 0x089445D8, stores each present value
// (0x089444F8) in a stack array of -1s, and passes it to 0x088A6628(this + 8, array).
GT_FUNCTION(0x088A40B0u, func_088A40B0, Void, (Game &game, u32 self)) {
    Frame frame(game, 0x30u);
    const u32 values = frame.at(0u);
    for (u32 offset = 0u; offset <= 0x10u; offset += 4u) put(game, values + offset, 0xFFFFFFFFu);
    const u32 keys[5] = {5u, 6u, 4u, 1u, 2u};
    for (unsigned index = 0; index < 5u; ++index) {
        if (func_089445D8(game, word(game, self + 0x18u), keys[index]) == 1u) {
            const u32 value = func_089444F8(game, word(game, self + 0x18u), keys[index], 0u, 0u);
            put(game, values + 4u * index, value);
        }
    }
    func_088A6628(game, self + 8u, values);
}

} // namespace gt::game

namespace gt::game {

using namespace structured;
using namespace st_08893DD0_r375;

// Copies the record at *holder (a 32-byte header holding the row count at +4 and the rows at +8) to out, and returns the
// address after the copied rows. holder is the holder object, out the destination buffer.
GT_FUNCTION(0x08893DD0u, func_08893DD0, Word, (Game &game, u32 holder, u32 out)) {
    Frame frame(game, 0x10u);
    const u32 rows = out + 4u;
    put(game, out, word(game, word(game, holder) + 4u));
    const u32 container = word(game, holder);  // read again: the store above may have changed it
    gt_libc_memcpy(game, rows, word(game, container + 8u), word(game, container + 4u) * 32u);
    const u32 row_count = word(game, word(game, holder) + 4u);
    return rows + row_count * 32u;
}

// Calls 0x08896D94(object+8), copies the 0xB8 bytes at a1 into the block word(object) points at (in chunks, each read whole
// before it is written) and returns a1 + 0xC0.
GT_FUNCTION(0x088972BCu, func_088972BC, Word, (Game &game, u32 object, u32 source)) {
    Frame frame(game, 0x10u);
    func_08896D94(game, object + 8u);
    const u32 block = word(game, object);
    u32 offset = 0u;
    for (; offset < 0x80u; offset += 0x10u) {
        u32 chunk[4];
        for (u32 i = 0u; i < 4u; ++i) chunk[i] = unaligned_word(game, source + offset + 4u * i);
        for (u32 i = 0u; i < 4u; ++i) put(game, block + offset + 4u * i, chunk[i]);
    }
    const u32 word_80 = unaligned_word(game, source + 0x80u);
    const u32 word_84 = unaligned_word(game, source + 0x84u);
    const u32 word_88 = unaligned_word(game, source + 0x88u);
    put(game, block + 0x80u, word_80);
    put(game, block + 0x88u, word_88);
    put(game, block + 0x84u, word_84);
    u32 middle[4];
    for (u32 i = 0u; i < 4u; ++i) middle[i] = unaligned_word(game, source + 0x8Cu + 4u * i);
    for (u32 i = 0u; i < 4u; ++i) put_unaligned(game, block + 0x8Cu + 4u * i, middle[i]);
    put(game, block + 0x9Cu, unaligned_word(game, source + 0x9Cu));
    u32 late[4];
    for (u32 i = 0u; i < 4u; ++i) late[i] = unaligned_word(game, source + 0xA0u + 4u * i);
    put(game, block + 0xA0u, late[0]);
    put(game, block + 0xACu, late[3]);
    put(game, block + 0xA4u, late[1]);
    put(game, block + 0xA8u, late[2]);
    const u32 word_B0 = unaligned_word(game, source + 0xB0u);
    const u32 word_B4 = unaligned_word(game, source + 0xB4u);
    put_unaligned(game, block + 0xB0u, word_B0);
    put_unaligned(game, block + 0xB4u, word_B4);
    return source + 0xC0u;
}

// Whether the records at a0 and a1 agree: the word at +4, the bytes +8..+0xB, the three entries from +0x38 (0x08932494),
// the block at +0xC (0x0895832C), the bytes +0x2C..+0x2F, the word at +0x30, the halfwords +0x4B8..+0x4BE and the word +0x4D0.
GT_FUNCTION(0x088A76F8u, func_088A76F8, Word, (Game &game, u32 left, u32 right)) {
    u32 result = 0u;
    Frame frame(game, 0x30u);
    const u32 left_id = word(game, left + 4u);
    const u32 right_id = word(game, right + 4u);
    put(game, frame.at(0u), right_id);
    if (left_id != right_id) return 0u;
    for (u32 offset = 8u; offset <= 0xBu; ++offset) {
        if (s8_at(game, left + offset) != s8_at(game, right + offset)) return 0u;
    }
    for (u32 index = 0u; index < 3u; ++index) {
        const u32 offset = 0x38u + index * 0x180u;
        if ((result = func_08932494(game, left + offset, right + offset)) == 0u) return result;
    }
    if ((result = func_0895832C(game, left + 0xCu, right + 0xCu)) == 0u) return result;
    for (u32 offset = 0x2Cu; offset <= 0x2Fu; ++offset) {
        if (s8_at(game, left + offset) != s8_at(game, right + offset)) return 0u;
    }
    const u32 right_word = word(game, right + 0x30u);
    const u32 left_word = word(game, left + 0x30u);
    put(game, frame.at(0u), right_word);
    if (left_word != right_word) return 0u;
    for (u32 offset = 0x4B8u; offset <= 0x4BEu; offset += 2u) {
        const u32 right_half = u16_at(game, right + offset);
        const u32 left_half = u16_at(game, left + offset);
        put16(game, frame.at(0u), right_half);
        if (left_half != right_half) return 0u;
    }
    return word(game, left + 0x4D0u) == word(game, right + 0x4D0u) ? 1u : 0u;
}

// Asks the object at +0xC of a0 (0x089559D0, zero float argument, a1 passed on), or answers 0.0 without one.
GT_FUNCTION(0x088A8F08u, func_088A8F08, Float, (Game &game, u32 a0)) {
    const u32 object = word(game, a0 + 0xCu);
    if (object != 0u) return func_089559D0(game, object, 0.0f);
    return 0.0f;
}

} // namespace gt::game

GT_DECOMP(0x088A7F1Cu, gt::game::st_08893DD0_r375::func_088A7F1C, gt::ReturnKind::Word);
