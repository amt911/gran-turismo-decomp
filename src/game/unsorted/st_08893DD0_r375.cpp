// Structured rewrites of functions from 08893DD0 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/types/0889.hpp"
#include "gt/types/088A.hpp"
#include "gt/types/shared.hpp"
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

} // namespace st_08893DD0_r375
} // namespace gt::game

namespace gt::game {

using namespace structured;

// Looks up the five keys (5, 6, 4, 1, 2) in the table at *(this + 0x18) with 0x089445D8, stores each present value
// (0x089444F8) in a stack array of -1s, and passes it to 0x088A6628(this + 8, array).
GT_FUNCTION(0x088A40B0u, gather_allowed_action_values, Void, (Game &game, Ptr<Object_088A40B0> self)) {
    GT_FRAME(0x30u);
    const u32 values = frame.at(0u);
    for (u32 offset = 0u; offset <= 0x10u; offset += 4u) put(game, values + offset, 0xFFFFFFFFu);
    const u32 keys[5] = {5u, 6u, 4u, 1u, 2u};
    for (unsigned index = 0; index < 5u; ++index) {
        if (is_action_allowed(game, self->car, keys[index]) == 1u) {
            const u32 value = get_balance_and_limits(game, self->car, keys[index], 0u, 0u);
            put(game, values + 4u * index, value);
        }
    }
    set_selected_block_values(game, self + 8u, values);
}

} // namespace gt::game

namespace gt::game {

using namespace structured;
using namespace st_08893DD0_r375;

// Copies the record at *holder (a 32-byte header holding the row count at +4 and the rows at +8) to out, and returns the
// address after the copied rows. holder is the holder object, out the destination buffer.
GT_FUNCTION(0x08893DD0u, write_array_to_buffer, Word, (Game &game, Ptr<Object_08893DD0> holder, Ptr<Object_08893DD0_1> out)) {
    GT_FRAME(0x10u);
    const Ptr<Object_08893DD0_result> rows = address_of(out->rows);
    out->count = holder->container->count;
    const Ptr<Object_08893DD0_container> container = holder->container;  // read again: the store above may have changed it
    gt_libc_memcpy(game, pointer_cast<Object_0880D054_2>(rows), container->f8, container->count * 32u);
    const u32 row_count = holder->container->count;
    return rows + row_count * 32u;
}

// Calls 0x08896D94(object+8), copies the 0xB8 bytes at a1 into the block word(object) points at (in chunks, each read whole
// before it is written) and returns a1 + 0xC0.
GT_FUNCTION(0x088972BCu, load_from_buffer, Word, (Game &game, Ptr<Object_08866510_4> object, u32 source)) {
    GT_FRAME(0x10u);
    set_default_codes(game, address_of(object->codes));
    const Ptr<Object_088972BC_block> block = object->block;
    u32 offset = 0u;
    for (; offset < 0x80u; offset += 0x10u) {
        u32 chunk[4];
        for (u32 i = 0u; i < 4u; ++i) chunk[i] = unaligned_word(game, source + offset + 4u * i);
        for (u32 i = 0u; i < 4u; ++i) put(game, block + offset + 4u * i, chunk[i]);
    }
    const u32 word_80 = unaligned_word(game, source + 0x80u);
    const u32 word_84 = unaligned_word(game, source + 0x84u);
    const u32 word_88 = unaligned_word(game, source + 0x88u);
    block->f80 = word_80;
    block->f88 = word_88;
    block->f84 = word_84;
    u32 middle[4];
    for (u32 i = 0u; i < 4u; ++i) middle[i] = unaligned_word(game, source + 0x8Cu + 4u * i);
    for (u32 i = 0u; i < 4u; ++i) put_unaligned(game, block + 0x8Cu + 4u * i, middle[i]);
    block->f9C = unaligned_word(game, source + 0x9Cu);
    u32 late[4];
    for (u32 i = 0u; i < 4u; ++i) late[i] = unaligned_word(game, source + 0xA0u + 4u * i);
    block->fA0 = late[0];
    block->fAC = late[3];
    block->fA4 = late[1];
    block->fA8 = late[2];
    const u32 word_B0 = unaligned_word(game, source + 0xB0u);
    const u32 word_B4 = unaligned_word(game, source + 0xB4u);
    put_unaligned(game, block + 0xB0u, word_B0);
    put_unaligned(game, block + 0xB4u, word_B4);
    return source + 0xC0u;
}

// Whether the records at a0 and a1 agree: the word at +4, the bytes +8..+0xB, the three entries from +0x38 (0x08932494),
// the block at +0xC (0x0895832C), the bytes +0x2C..+0x2F, the word at +0x30, the halfwords +0x4B8..+0x4BE and the word +0x4D0.
GT_FUNCTION(0x088A76F8u, are_car_parameter_records_equal, Word, (Game &game, Ptr<Object_088A76F8> left, Ptr<Object_088A76F8_1> right)) {
    u32 result = 0u;
    GT_FRAME(0x30u);
    const u32 left_id = left->id;
    const u32 right_id = right->id;
    put(game, frame.at(0u), right_id);
    if (left_id != right_id) return 0u;
    for (u32 offset = 8u; offset <= 0xBu; ++offset) {
        if (left->f0[offset] != right->f0[offset]) return 0u;
    }
    for (u32 index = 0u; index < 3u; ++index) {
        const u32 offset = 0x38u + index * 0x180u;
        if ((result = is_record_equal(game, left + offset, right + offset)) == 0u) return result;
    }
    if ((result = are_blocks_equal(game, address_of(left->block), address_of(right->block))) == 0u) return result;
    for (u32 offset = 0x2Cu; offset <= 0x2Fu; ++offset) {
        if (left->f0[offset] != right->f0[offset]) return 0u;
    }
    const u32 right_word = right->f30;
    const u32 left_word = left->f30;
    put(game, frame.at(0u), right_word);
    if (left_word != right_word) return 0u;
    for (u32 offset = 0x4B8u; offset <= 0x4BEu; offset += 2u) {
        const u32 right_half = u16_at(game, right + offset);
        const u32 left_half = u16_at(game, left + offset);
        put16(game, frame.at(0u), right_half);
        if (left_half != right_half) return 0u;
    }
    return left->f4D0 == right->f4D0 ? 1u : 0u;
}

// Asks the object at +0xC of self (0x089559D0, zero float argument, a1 passed on), or answers 0.0 without one.
GT_FUNCTION(0x088A8F08u, Class_08CC2CB8_get_fourth_progress_value, Float, (Game &game, Ptr<Object_08899D84> self)) {
    const Ptr<Car> object = self->car;
    if (object != 0u) return blend_fourth_progress_value(game, object, 0.0f);
    return 0.0f;
}

} // namespace gt::game

