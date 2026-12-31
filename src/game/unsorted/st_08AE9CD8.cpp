// Structured rewrites of functions from 08AE9CD8 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/types/0888.hpp"
#include "gt/types/0890.hpp"
#include "gt/types/08AF.hpp"
#include "gt/types/08BA.hpp"
#include "gt/types/shared.hpp"
#include "gt/functions/08AF.hpp"
#include "gt/functions/08B4.hpp"
#include "gt/functions/08B5.hpp"
#include "gt/functions/08C3.hpp"
#include "gt/functions/08C4.hpp"
#include "gt/game/typed.hpp"
#include "gt/game/structured.hpp"
#include "gt/render/textures.hpp"

#include <algorithm>

namespace gt::game {

using namespace structured;

// (self, object): lets the object's virtual +0xC fill a 0x20-byte buffer and run 0x08B507B8 on it, calls its virtual +0x10 for a float,
// copies eight floats from frame +0x40 to frame +0, runs 0x08B4A6A0 and 0x08B4A8D4, and stores frame +0x10..+0x18 into self. v0 = self.
GT_FUNCTION(0x08AF4CECu, get_point_along_view_axis, Word, (Game &game, Ptr<Vector3> self, Ptr<Object_08AF4CEC_1> object)) {
    GT_FRAME(0x70u);
    GT_LOCAL(float[3], local_10, 0x10u);
    const u32 buffer = frame.at(0x20u);
    call_virtual(game, object, 0xCu, {buffer});
    func_08B507B8(game, buffer);
    const u32 method = object->f0->f10;
    const float amount = call_pointer(game, method, {object}).f0;
    for (u32 pair = 0u; pair < 4u; ++pair) {
        const float second = float_at(game, frame.at(0x44u + 8u * pair));
        const float first = float_at(game, frame.at(0x40u + 8u * pair));
        put_float(game, frame.at(4u + 8u * pair), second);
        put_float(game, frame.at(8u * pair), first);
    }
    scale_vector4(game, frame.at(0u), amount);
    subtract_vector4(game, &local_10[0], &local_10[0], frame.at(0u));
    const float z = local_10[2];
    const float x = local_10[0];
    const float y = local_10[1];
    self->z = z;
    self->y = y;
    self->x = x;
    return self;
}

// (owner, object, flag): calls 0x08B5240C(object, row->word1C, entry->word8, row) with the row picked by the signed halfword at
// object+0x8E and the entry by the one at object+0x8A; then tail-calls 0x08B52560(object, 8, flag) when flag is non-negative.
GT_FUNCTION(0x08AF6D2Cu, place_object_texture, Void, (Game &game, Ptr<Object_0890153C> owner, Ptr<Object_08AF6D2C_1> object, u32 flag)) {
    {
        GT_FRAME(0x10u);
        const u32 row_offset = static_cast<u32>(object->row_index) * 32u;
        const Ptr<Object_08AF6D2C_rows> rows = pointer_cast<Object_08AF6D2C_rows>(owner->texture_rows.array);
        const s32 index = s16_at(game, object + 0x8Au);
        const Ptr<Object_08AF6D2C_row> row = rows + row_offset;
        u32 entry_value = 0u;
        if (index >= 0) {
            if (owner->flag_record_count != 0u) {
                const Ptr<Object_08AF7148_1> entry = static_cast<u32>(index) * 12u + owner->flag_records.f0;
                entry_value = entry->f8;
            }
        }
        render::place_texture(game, object, row->f1C, entry_value);
    }
    if (signed_of(flag) >= 0) render::set_texture_option_of(game, object, 8u, flag);
}

// (self, index): walks the count at self+0x14 entries of the table at self+0x18 (stride 0x98) against the halfwords of the list at
// self+0x30 starting after index*count, rewrites each mismatching +0x8A halfword and calls 0x08AF6D2C(self, entry, -1).
GT_FUNCTION(0x08AF6DCCu, update_entry_textures, Void, (Game &game, Ptr<Object_0890153C> self, u32 index)) {
    GT_FRAME(0x20u);
    const Ptr<s16> list = self->f30;
    if (list == 0u) return;
    if (signed_of(index) >= signed_of(u16(*list))) {
        return;
    }
    u32 count = self->texture_count;
    const u32 start = list + (index * count) * 2u;
    if (signed_of(count) <= 0) {
        return;
    }
    Ptr<s16> cursor = start + 2u;
    u32 offset = 0u;
    for (s32 step = 1;; ++step) {
        const Ptr<Object_08AF6D2C_1> entries = self->texture_entries.f0;
        const s32 expected = *cursor;
        const Ptr<Object_08AF6D2C_1> entry = entries + offset;
        const s32 stored = s16_at(game, entry + 0x8Au);
        ++cursor;
        offset += 0x98u;
        if (stored != expected) {
            put16(game, entry + 0x8Au, static_cast<u32>(expected));
            place_object_texture(game, self, entry, 0xFFFFFFFFu);
            count = self->texture_count;
        }
        if (step >= signed_of(count)) break;
    }
}

// (self): when word(self + 0x2C) is set, calls 0x08C3FFD4 on its record at u16_at(self + 0x26)*12 and stores the result at frame
// +0x18..+0x24; then calls 0x08C3FF20(base, base + u16_at(self + 0x16)*32, {0x08AF7320, 0}) and stores 0x54585333 at self.
GT_FUNCTION(0x08AF7504u, reset_entries_and_restore_magic, Void, (Game &game, Ptr<Object_0890153C> self)) {
    GT_FRAME(0x40u);
    const Ptr<Object_08AF7148_1> object = self->flag_records.f0;
    if (object != 0u) {
        const u32 index = self->flag_record_count;
        put(game, frame.at(0x10u), 0x08AF7420u);
        put(game, frame.at(0x14u), 0u);
        const u64 result = call_method_on_record_entries(game, object, object + index * 12u, frame.at(0x10u));
        const u32 low = static_cast<u32>(result);
        const u32 high = static_cast<u32>(result >> 32);
        put(game, frame.at(0x18u), low);
        put(game, frame.at(0x1Cu), high);
        put(game, frame.at(0x20u), low);
        put(game, frame.at(0x24u), high);
    }
    const u32 count = self->row_count;
    const Ptr<Object_08AF6D2C_rows> base = pointer_cast<Object_08AF6D2C_rows>(self->texture_rows.array);
    put(game, frame.at(0u), 0x08AF7320u);
    put(game, frame.at(4u), 0u);
    call_method_on_entry_rows(game, base, base + count * 32u, frame.at(0u));
    self->magic = 0x54585333u;
}

// (object, value, selector, index, extra): checks index < u16_at(object + 0x10) and the state bits 0/1 of the 0x30-byte entry.
// Selector 0 with entry byte +0x13 set calls 0x08AFCC0C; a non-zero selector stores value in the frame and calls 0x08C44434.
GT_FUNCTION(0x08AFA208u, run_entry_by_selector, Void, (Game &game, Ptr<Object_088853F0_1> object, u32 value, u32 selector_word, u32 index, Ptr<Object_08AF7FF8_1> extra)) {
    const u32 selector = selector_word & 0xFFu;
    GT_FRAME(0x20u);
    if (index >= object->entry_count) {
        return;
    }
    const Ptr<Object_08AF8CAC> entry = object->entries + index * 0x30u;
    const u32 state = entry->flags;
    const u32 first_bit = state & 0x1u;
    const u32 second_bit = bit_field(state, 1u, 1u);
    if (first_bit == 0u && second_bit == 0u) {
        return;
    }
    const u32 byte13 = entry->f13;
    if (selector == 0u) {
        if (byte13 == 0u) return;
        func_08AFCC0C(game);
        return;
    }
    put(game, frame.at(0u), value);
    run_entry_until_done_2(game, object, frame.at(0u), index, extra, 5u);
}

} // namespace gt::game
