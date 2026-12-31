// Functions that share the helpers of this file.
#include "gt/globals/08CB2.hpp"
#include "gt/globals/08CB6.hpp"
#include "gt/globals/08CF6.hpp"
#include "gt/globals/08D74.hpp"
#include "gt/types/0880.hpp"
#include "gt/types/08A4.hpp"
#include "gt/types/08B5.hpp"
#include "gt/types/08C3.hpp"
#include "gt/types/shared.hpp"
#include "gt/functions/0896.hpp"
#include "gt/functions/0898.hpp"
#include "gt/functions/089A.hpp"
#include "gt/functions/08A4.hpp"
#include "gt/functions/08A5.hpp"
#include "gt/functions/08B5.hpp"
#include "gt/functions/08B6.hpp"
#include "gt/functions/08B8.hpp"
#include "gt/functions/08C3.hpp"
#include "gt/game/typed.hpp"

namespace gt::game {

using namespace structured;

namespace {

void release_cell(Game &game, u32 data, u32 flag) {
      // the delay slot of the beq
    if (data - 0xCu == &g_empty_string_sentinel) return;
    const u32 references = exchange_and_add(game, data - 4u, 0xFFFFFFFFu);
      // the delay slot of the bgtz
    if (signed_of(references) <= 0) (void)String_free_block(game, data - 0xCu);
}

u32 ins_bits(u32 target, u32 source, unsigned pos, unsigned size) {
    const u32 mask = (size >= 32u ? 0xFFFFFFFFu : ((1u << size) - 1u)) << pos;
    return (target & ~mask) | ((source << pos) & mask);
}

} // namespace

// apply_object_draw_settings(this, object): copies the settings of `this` into the record r = D_08CF68E8 (the word at that address) using the answers of `object`'s accessors: s = mRenderContext_get_opacity(object) (a float) goes to select_entry_with_scale(r, this[0x30]) and, as f12, to the two pack_color_scaled_alpha calls (this + 0x50, this + 0x80) whose results are stored in r[0x40] / r[0x44]; r[0x20] / r[0x24] / r[0x5C] /
// r[0x60] / r[0x64] / r[0x68] copy the floats at this + 0xBC, 0xC0, 0x48, 0x70, 0xA4, 0xA0; the flag word r[0x58] takes this[0x34] at bit 10, this[0x35] at 11, this[0x39] at 14, this[0x36] at 9 (a third pack_color_scaled_alpha(this + 0x10, s) gives r[0x3C]), this[0xA8] at 12; then four more accessors (func_089A8B38 / B50 / B68 / B80) give the floats a, b, c, d and r[0x48] = a, r[0x4C] = b, r[0x50] = a + c, r[0x54] = b + d.
// With this[0x38] set get_table_entry_or_default(r, this[0x3C]) is called (its low byte is stored at r[0x58], bit 8 is set); otherwise set_position_2(r, this[0xB4], this[0xB8]). When has_flag_and_value(object) is non-zero, bit 13 is set, the virtual slot 0x138 of the object runs with (object, 1) and its four floats at object + 0x140 are copied to r + 0x10; otherwise bit 13 is cleared. Bit 16 takes this[0xA9]. v0 = r[0x58].
// Branches the routes do not take (from `tools.decomp_gate coverage` of the fast gate, read against the asm by hand, branch targets and delay slots included): `if (visible != 0u)`
GT_FUNCTION(0x08983F74u, apply_object_draw_settings, Void, (Game &game, Ptr<Object_0897D5D0> self, Ptr<Object_08809BB0_1> object)) {
    GT_FRAME(0x20u);
    const Ptr<Object_08A4CDD8> record = g_game_global;  // s0, the delay slot of the first jal
    const float scale = mRenderContext_get_opacity(game, object);  // f20
    select_entry_with_scale(game, record, self->style);
    record->x_scale = self->scale_x;
    record->y_scale = self->scale_y;
    record->f5C = self->shadow_value;  // the delay slot of the jal
    const u32 first = pack_color_scaled_alpha(game, self + 0x50u, scale);
    record->f40 = first;
    record->f60 = self->outline_value;  // the delay slot of the jal
    const u32 second = pack_color_scaled_alpha(game, self + 0x80u, scale);
    record->f44 = second;
    record->line_height = self->nextline_offset;
    record->extra_width = self->type_spacing;
    u32 flags = record->flags;
    flags = ins_bits(flags, u8_at(game, self + 0x34u), 10u, 1u);
    flags = ins_bits(flags, u8_at(game, self + 0x35u), 11u, 1u);
    flags = ins_bits(flags, u8_at(game, self + 0x39u), 14u, 1u);
    flags = ins_bits(flags, u8_at(game, self + 0x36u), 9u, 1u);
    record->flags = flags;  // the delay slot of the jal
    const u32 third = pack_color_scaled_alpha(game, self + 0x10u, scale);
    record->colour = third;
    flags = ins_bits(record->flags, self->fA8, 12u, 1u);
    record->flags = flags;  // the delay slot of the jal
    const float a = func_089A8B38(game, object);
    const float b = func_089A8B50(game, object);
    const float c = func_089A8B68(game, object);
    const float d = func_089A8B80(game, object);
    record->base_y = a;
    record->high_y = a + c;
    record->f54 = b + d;
    record->view_top = b;
    if (u8_at(game, self + 0x38u) != 0u) {
        const u32 low = get_table_entry_or_default(game, record, word(game, self + 0x3Cu));
        put8(game, record + 0x58u, low);
        flags = record->flags | 0x100u;
        record->flags = flags;
    } else {
        set_position_2(game, record, self->fB4, self->fB8);
    }
    const u32 visible = has_flag_and_value(game, object);
    if (visible != 0u) {
        flags = record->flags | 0x2000u;
        record->flags = flags;
        call_slot(game, object, 0x138u, {object, 1u});
        const Ptr<Object_08983F74_floats> floats = address_of(object->draw_settings);  // addiu v0, s2, 0x140
        const float x0 = object->draw_settings.f0, x1 = floats->f4;
        flags = record->flags;
        record->x0 = x0;
        record->x1 = x1;
        record->f18 = floats->f8;
        record->f1C = floats->fC;
    } else {
        flags = ins_bits(record->flags, 0u, 13u, 1u);
        record->flags = flags;
    }
    flags = ins_bits(flags, self->fA9, 16u, 1u);
    record->flags = flags;
}

// insert_string(vector, position, value): insert a copy of the string `value` before `position` into a vector of string pointers {begin, end, capacity} (4-byte elements, the element copy is String_copy(dest, source), the element assignment String_assign(dest, source)). With room (end != capacity): a non-null end gets
// String_copy(end, end - 4), the end grows by 4, a temporary at sp + 4 is made from `value` (String_copy), n = (end' - 8 - position) >> 2 elements are moved up one slot from the last (String_assign(dest, source)), position takes the temporary (String_assign(position, sp + 4)) and the temporary is released (release_cell with a1 = sp).
// Without room: size = (end - begin) >> 2 (0x3FFFFFFF calls throw_length_error(D_08CB2DA0)), bytes = 4 for an empty vector, size * 8 otherwise (-4 when the doubling overflowed), block = allocate_memory(bytes, 4), e = copy_string_range(begin, position, block, sp + 3), a non-null e gets String_copy(e, value), last = copy_string_range(position, end, e + 4, sp + 2),
// release_string_range_3(begin, end, sp + 1) destroys the old elements, the old block is freed with free_memory(begin, ((capacity - begin) >> 2) * 4, 4) and the vector becomes {block, last, block + bytes}; v0 = block + bytes.
// Branches the routes do not take (from `tools.decomp_gate coverage` of the fast gate, read against the asm by hand, branch targets and delay slots included): `if (end != word(rt, vector + 8u))`; `if (end != 0u) (void)call_set(rt, ctx, 0x08B88F44u, {end, end - 4u});`; `if (signed_of(moved) > 0)`; `for (u32 done = 0u; done != moved; ++done)`; `if (size == 0x3FFFFFFFu) (void)call_set(rt, ctx, 0x08B5ADDCu, {0x08CB2DA0u});`; `bytes = doubled < size ? 0xFFFFFFFCu : doubled << 2;`; `if (e != 0u) (void)call_set(rt, ctx, 0x08B88F44u, {e, value});`
GT_FUNCTION(0x08C30AD0u, insert_string, Void, (Game &game, Ptr<Object_08C30AD0> vector, Ptr<u32> position, Ptr<u32> value)) {
    GT_FRAME(0x30u);
    const u32 end = vector->end;
    if (end != vector->capacity) {
        if (end != 0u) (void)String_copy(game, end, end - 4u);
        const u32 grown = vector->end + 4u;
        vector->end = grown;
        GT_LOCAL(u32, temp, 4u);
        String_copy(game, pointer_cast<Object_08B88F44>(&temp), value);
        const u32 top = vector->end;
        u32 source = top - 8u;
        const u32 moved = static_cast<u32>(signed_of(source - position) >> 2);
        if (signed_of(moved) > 0) {
            u32 dest = top - 4u;
            for (u32 done = 0u; done != moved; ++done) {
                dest -= 4u;
                source -= 4u;
                String_assign(game, dest, source);
            }
        }
        String_assign(game, position, &temp);
          // v0 when the temporary holds the empty string
        release_cell(game, temp, frame.at(0u));
        return;
    }
    const Ptr<u32> begin = vector->begin;
    const u32 size = static_cast<u32>(signed_of(end - begin) >> 2);
    if (size == 0x3FFFFFFFu) (void)throw_length_error(game, text_08CB2DA0);
    u32 bytes = 4u;
    if (size != 0u) {
        const u32 doubled = size << 1;
        bytes = doubled < size ? 0xFFFFFFFCu : doubled << 2;
    }
    const Ptr<u32> block = allocate_memory(game, bytes, 4u);
    const u32 e = copy_string_range(game, vector->begin, position, block);
    if (e != 0u) (void)String_copy(game, e, value);
    const u32 last = copy_string_range(game, position, vector->end, e + 4u);
    release_string_range_3(game, vector->begin, vector->end);
    const Ptr<u32> old_begin = vector->begin;
    if (old_begin != 0u) (void)free_memory(game, old_begin);
    vector->capacity = block + bytes;
    vector->end = last;
    vector->begin = block;
}

} // namespace gt::game
