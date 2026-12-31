// Structured rewrites of functions from 08900E14 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/types/088F.hpp"
#include "gt/types/0890.hpp"
#include "gt/types/shared.hpp"
#include "gt/functions/0890.hpp"
#include "gt/functions/08BD.hpp"
#include "gt/game/typed.hpp"
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {

using namespace structured;

// Float at index a2 of the table at word(a0 + 0x48) (entries 8 bytes, the second word points at floats indexed by a1 * 4).
// f0 = 0.0 unless a2 < the count at +0x44 (signed). v0 = 1 when in range, else 0 (and 0 is returned).
GT_FUNCTION(0x08900E14u, get_second_pair_row_value, Float, (Game &game, Ptr<Object_08900DE8> self, u32 column, u32 index)) {
    const u32 count = self->count;
    const bool in_range = signed_of(index) < signed_of(count);
    if (!in_range) return 0.0f;
    const Ptr<Object_08900E14_entry> entry = self->entries + index * 8u;
    return entry->f4[column];
}

// Float at index a2 of the table at word(a0 + 0x14) (entries 8 bytes, the second word points at floats indexed by a1 * 4).
// f0 = 0.0 unless a2 < the count at +0x10 (signed). v0 = 1 when in range, else 0 (and 0 is returned).
GT_FUNCTION(0x08900F20u, get_row_value_2, Float, (Game &game, Ptr<Object_08900F20> self, u32 column, u32 index)) {
    const u32 count = self->count;
    const bool in_range = signed_of(index) < signed_of(count);
    if (!in_range) return 0.0f;
    const Ptr<Object_08900F20_entry> entry = self->f14 + index * 8u;
    return entry->f4[column];
}

// Reduces the angle f12 modulo the period at self + 0x14 into (-period, period]; returns the remainder in f0.
GT_FUNCTION(0x0890103Cu, wrap_by_period, Float, (Game &game, Ptr<Object_08900DE8> self, float angle)) {
    const float period = self->wrap_period;
    if (period < angle) {
        const float steps = static_cast<float>(trunc_word(angle / period));
        angle -= period * steps;
    } else if (angle < 0.0f) {
        const float steps = static_cast<float>(trunc_word(angle / period - 1.0f));
        angle -= period * steps;
    }
    return angle;
}

// Fills out[0..2] from entry *index of the 12-byte table at obj + 0x78: out[0] = obj->+0x84,
// out[1] = obj->+0x8C + (packed & 0xFFFFFF) * 2, out[2] = out[1] + (packed >> 24) * 2. Returns out.
GT_FUNCTION(0x089032FCu, get_entry_index_range, Void, (Game &game, Ptr<Object_089032FC> out, Ptr<Object_089032FC_1> obj, Ptr<Object_088FAD1C_2> object)) {
    const u32 index = object->index;
    const Ptr<Object_089032FC_entry> entry = obj->entries + index * 12u;
    const u32 first_value = obj->f84;
    const u32 packed = entry->packed_value;
    const u32 first = obj->index_base + (packed & 0x00FFFFFFu) * 2u;
    const u32 second = first + (packed >> 24) * 2u;
    out->begin = first_value;
    out->cursor = first;
    out->end = second;
}

// Float i of row j (rows of 8 bytes at +0x58, the float array at +4 of each); 0.0 unless j < the u16 count at +0x38.
GT_FUNCTION(0x0890337Cu, get_first_pair_row_value, Float, (Game &game, Ptr<Object_08903350> self, u32 column, u32 row_index)) {
    const u32 count = self->row_count;
    if (!(signed_of(row_index) < signed_of(count))) return 0.0f;
    const Ptr<Object_0890337C_row> row = self->rows + row_index * 8u;
    const Ptr<float> element = address_of(row->column_values[column]);
    return *element;
}

// Calls 08905FB4(word(block + 4..0x10), argument) for each of the four words, then tail-calls it with word(block + 0x14).
GT_FUNCTION(0x08905FD8u, reset_child_records, Void, (Game &game, Ptr<Object_08905EB4> block, u32 value)) {
    GT_FRAME(0x10u);
    for (u32 offset = 4u; offset <= 0x10u; offset += 4u) {
        reset_inner_records(game, word(game, block + offset), value);
    }
    frame.close();
    reset_inner_records(game, block->child_records, value);
}

// Tail-calls 089062A8(1, 0xFFFF).
GT_FUNCTION(0x089062F8u, func_089062F8, Word, (Game &game)) {
    return make_listener_object(game, 1u, 0xFFFFu);
}

// Tail-calls 08906670(1, 0xFFFF).
GT_FUNCTION(0x08906730u, func_08906730, Word, (Game &game)) {
    return register_five_factories_3(game, 1u, 0xFFFFu);
}

// Builds the block *holder from the table at word(source) + 0x48: sets up its sub-objects with 08BD3400 / 089099B8 / 08BD31D4,
// stores 3 and 0x7F7FFFFF at +0x3C/+0x44, sets flag 0x20000 on two sub-objects, then copies source[0] to +0x14 and its counted pointer to +0x18.
GT_FUNCTION(0x0890673Cu, build_from_source_table, Void, (Game &game, Ptr<Object_0890673C> holder, Ptr<Object_0890673C_1> source)) {
    constexpr u32 kFlag = 0x20000u;
    GT_FRAME(0x20u);
    auto table = [&]() { return u32(source->f0->f48); };
    auto block = [&]() { return u32(holder->f0); };
    call_then_flag_record_2(game, address_of(Ptr<Object_0890673C_base>(block())->f1C), Ptr<Object_0890673C_t>(table())->f4);
    reset_record_for_new_key(game, block() + 0x28u, Ptr<Object_0890673C_t>(table())->f28);
    Ptr<Object_0890673C_base>(block())->f1C.f20 = 3u;
    Ptr<Object_0890673C_base>(block())->f44 = float_of(0x7F7FFFFFu);
    {
        const Ptr<Object_08BD31AC> base = address_of(Ptr<Object_0890673C_base>(block())->f1C);
        base->f24 |= kFlag;
    }
    call_then_flag_record(game, address_of(Ptr<Object_0890673C_base>(block())->f48), Ptr<Object_0890673C_t>(table())->f4);
    {
        const Ptr<Object_08BD31C0> base = address_of(Ptr<Object_0890673C_base>(block())->f48);
        base->f14 |= kFlag;
    }
    call_then_flag_record(game, address_of(Ptr<Object_0890673C_base>(block())->f64), Ptr<Object_0890673C_t>(table())->fC);
    call_then_flag_record(game, address_of(Ptr<Object_0890673C_base>(block())->f80), Ptr<Object_0890673C_t>(table())->f8);
    call_then_flag_record_2(game, address_of(Ptr<Object_0890673C_base>(block())->f9C), Ptr<Object_0890673C_t>(table())->f10);
    reset_record_for_new_key(game, block() + 0xA8u, Ptr<Object_0890673C_t>(table())->f2C);
    call_then_flag_record(game, address_of(Ptr<Object_0890673C_base>(block())->fC8), Ptr<Object_0890673C_t>(table())->f14);
    call_then_flag_record_2(game, address_of(Ptr<Object_0890673C_base>(block())->fE4), Ptr<Object_0890673C_t>(table())->f4);
    {
        const Ptr<Object_0890673C_t> t = table();
        const Ptr<Object_089099B8> target = block() + 0xF0u;
        const u32 value = func_08BD2D68(game, t->f34, t->f28);
        reset_record_for_new_key(game, target, value);
    }
    call_then_flag_record_2(game, address_of(Ptr<Object_0890673C_base>(block())->f110), Ptr<Object_0890673C_t>(table())->f10);
    {
        const Ptr<Object_0890673C_t> t = table();
        const Ptr<Object_089099B8> target = block() + 0x11Cu;
        const u32 value = func_08BD2D68(game, t->f3C, t->f2C);
        reset_record_for_new_key(game, target, value);
    }
    const Ptr<Object_0890673C_base> base = block();
    const u32 previous = base->f18;
    const Ptr<Object_0890673C_object> object = source->f0;
    const u32 counted = source->f4;
    base->f14 = object;
    if (counted != previous) {
        retain_block(game, counted);
        release_block(game, previous);
        base->f18 = counted;
    }
}

} // namespace gt::game
