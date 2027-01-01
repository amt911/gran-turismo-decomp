// Structured rewrites of functions from 08AF7C8C on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/globals/08D47.hpp"
#include "gt/types/08AF.hpp"
#include "gt/types/08B0.hpp"
#include "gt/types/shared.hpp"
#include "gt/functions/08AF.hpp"
#include "gt/functions/08B0.hpp"
#include "gt/functions/08BA.hpp"
#include "gt/functions/08BD.hpp"
#include "gt/functions/08C4.hpp"
#include "gt/game/typed.hpp"
#include "gt/game/structured.hpp"
#include "gt/render/pictures.hpp"

#include <algorithm>

namespace gt::game {
namespace st_08AF7C8C {

using namespace gt::game::structured;

} // namespace st_08AF7C8C
} // namespace gt::game

namespace gt::game {

using namespace structured;
using namespace st_08AF7C8C;

// Stores the record (a1, a2, a3, t0) at 0x08D471C4 + index * 16 (index = a0) and clears the word at 0x08D471C0.
// v0 = 0x08D40000 (the upper half of that address).
GT_FUNCTION(0x08AF7C8Cu, set_sprite_entry, Word, (Game &game, u32 index, u32 field_0, u32 field_4, u32 field_8, u32 field_c)) {
    const Ptr<Object_08AF7C8C_entry> entry = &g_sprite_entries + index * 16u;
    entry->fC = field_c;
    entry->f0 = field_0;
    entry->f4 = field_4;
    entry->f8 = field_8;
    g_sprite_owner = 0u;
    return 0x08D40000u;
}

// The pixel of the picture held at +0x2C of the object.
GT_FUNCTION(0x08AFA57Cu, func_08AFA57C, Word, (Game &game, Ptr<Object_08AFA3F0> object, u32 first, u32 second)) {
    return render::picture_pixel(game, address_of(object->picture), first, second);
}

// Passes `byte` and `name` on to the object at +0x4C, when there is one.
GT_FUNCTION(0x08AFC88Cu, set_child_named_entry_byte, Void, (Game &game, Ptr<Object_08AFC88C> object, u32 byte, Ptr<u8> name)) {
    const Ptr<Object_08AFC7C8> target = object->child;
    if (target == 0u) return;
    set_named_entry_byte(game, target, byte, name);
}

// As 0x08B063FC for the two-sided blocks: a0 the object, a2 / a3 / t0 the sources, a1 the table for 0x08B06978, t1 / t2 the
// two fields of the packed words; f12 / f13 go to 0x08B061D8. Each of the three blocks is blended by 0x08B06978. Returns 3.
GT_FUNCTION(0x08B06C10u, build_two_body_axis_constraints, Word,
            (Game &game, Ptr<Object_08B06C10> object, Ptr<Object_08AFEC54_1> table, Ptr<Object_08B014BC_1> source, Ptr<Object_08AFD524> left, Ptr<Object_08AFD524> right, u32 middle, u32 top, float scale, float cap)) {
    GT_FRAME(0xF0u);
    GT_LOCAL(u32[2], local_48, 0x48u);
    GT_LOCAL(u32[4], local_50, 0x50u);
    GT_LOCAL(float, local_6C, 0x6Cu);
    put(game, frame.at(0xA4u), table);
    put(game, frame.at(0xA8u), middle);
    put(game, frame.at(0xACu), top);

    put(game, frame.at(0xA0u), source + 0x18u);
    const u64 difference = func_08BDCCB8(game, right + 0x20u, source + 0x18u);
    local_48[0] = static_cast<u32>(difference);
    local_48[1] = static_cast<u32>(difference >> 32);
    put(game, frame.at(0x90u), static_cast<u32>(difference));
    put(game, frame.at(0x94u), static_cast<u32>(difference >> 32));
    const u64 sum = func_08C4AC70(game, address_of(local_48[0]), left + 0x20u);
    local_50[0] = static_cast<u32>(sum);
    local_50[1] = static_cast<u32>(sum >> 32);
    put(game, frame.at(0x90u), static_cast<u32>(sum));
    put(game, frame.at(0x94u), static_cast<u32>(sum >> 32));
    const u64 projected = func_08C4ACAC(game, address_of(local_50[0]), source + 0xCu);
    const Ptr<Object_08B06C10_holder> holder = static_cast<u32>(projected);
    const u32 third = static_cast<u32>(projected >> 32);
    local_50[3] = third;
    put(game, frame.at(0x94u), third);
    put(game, frame.at(0x90u), holder);
    local_50[2] = holder;
    const Ptr<Object_08B06C10_pair> pair = holder->f0;
    add_vector3_2(game, frame.at(0x78u), pair->f0, pair->f4);
    subtract_vectors(game, &local_6C, frame.at(0x78u), holder->f4);
    subtract_vectors(game, frame.at(0x60u), &local_6C, local_50[3]);

    for (u32 axis = 0u; axis < 3u; ++axis) {
        const Ptr<Object_08B057F0_1> block = address_of(object->f0[axis]);
        // Row `axis` of an identity: 1 in its own column, the other two cleared from the last one down.
        put_float(game, block + axis * 4u, 1.0f);
        for (u32 column = 3u; column-- > 0u;) {
            if (column != axis) put(game, block + column * 4u, 0u);
        }
        const u64 along = func_08BAE264(game, source + 0xCu, block);
        const u32 along_slot = frame.at(0x40u - axis * 0x10u);
        put(game, frame.at(0x94u), static_cast<u32>(along >> 32));
        put(game, along_slot + 4u, static_cast<u32>(along >> 32));
        put(game, frame.at(0x90u), static_cast<u32>(along));
        put(game, along_slot, static_cast<u32>(along));
        compute_cross_product(game, address_of(block->second_vector), static_cast<u32>(along), static_cast<u32>(along >> 32));
        const Ptr<float> value = func_08C46D64(game, block);
        put(game, frame.at(0x14u - axis * 8u), value);
        negate_vector3(game, address_of(block->vector_array[0u].x), value);

        const u64 across = func_08BAE264(game, word(game, frame.at(0xA0u)), block);
        const u32 across_slot = frame.at(0x38u - axis * 0x10u);
        put(game, across_slot + 4u, static_cast<u32>(across >> 32));
        put(game, frame.at(0x94u), static_cast<u32>(across >> 32));
        put(game, across_slot, static_cast<u32>(across));
        put(game, frame.at(0x90u), static_cast<u32>(across));
        const Ptr<Object_08B06C10_scaled> scaled = func_08C4ACC8(game, across_slot);
        put(game, frame.at(0x10u - axis * 8u), scaled);
        compute_cross_product(game, frame.at(0x78u), scaled->f0, scaled->f4);
        negate_vector3(game, address_of(block->vector_array[1u].x), frame.at(0x78u));

        const float sample = source->records[0u].f34[axis];
        const float weight = float_at(game, frame.at(0x60u + axis * 4u));
        block->f68 = float_of(0xFF7FFFFFu);
        block->length = sample;
        const float result = sum_products_minus_offset(game, block, left, right, scale, cap, weight);
        const u32 packed = block->index;
        block->f64 = result;
        const u32 low_field = with_bit_field(packed, 0xFFFu, 0u, 12u);
        const u32 middle_field = with_bit_field(low_field, word(game, frame.at(0xA8u)), 12u, 10u);
        block->index = with_bit_field(middle_field, word(game, frame.at(0xACu)), 22u, 10u);
        prepare_two_body_constraint(game, block, left, right, word(game, frame.at(0xA4u)));
    }
    return 3u;
}

// Atomically clears the flag at (*arg0)+0x1A8 when it is 2; any other value is left alone. Returns v0 = 1 either way.
GT_FUNCTION(0x08B08D54u, clear_state_if_two, Void, (Game &game, Ptr<Object_08B089DC> self)) {
    const Ptr<Object_08B08D54_flag> flag = address_of(self->inner->lock);
    if (flag->state == 2u) flag->state = 0u;
}

} // namespace gt::game

