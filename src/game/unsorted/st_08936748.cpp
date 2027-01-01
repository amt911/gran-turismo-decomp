// Structured rewrites of functions from 08936748 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/globals/08CA2.hpp"
#include "gt/globals/08CC6.hpp"
#include "gt/globals/08CF2.hpp"
#include "gt/types/088A.hpp"
#include "gt/types/0893.hpp"
#include "gt/types/0894.hpp"
#include "gt/functions/0893.hpp"
#include "gt/functions/08B0.hpp"
#include "gt/functions/08B6.hpp"
#include "gt/functions/08B7.hpp"
#include "gt/game/typed.hpp"
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {

using namespace structured;

// owner (a0), entry arguments a1/a2/a3 and an out slot (t0): builds a record from the owner's +0x2D0 sub-object, feeds it
// to a decoder, and on success hands the decoded value to the caller's out slot; returns that value (0 otherwise).
GT_FUNCTION(0x08936748u, load_file_data_by_key, Word, (Game &game, Ptr<Object_08936748> owner, u32 entry_a1, u32 entry_a2, u32 entry_a3, Ptr<Object_08936748_4> out)) {
    GT_FRAME(0x240u);
    GT_LOCAL(u32[2], local_0, 0u);
    const Ptr<Object_08938E50> sub = address_of(owner->sub);
    const u32 first = func_0893656C(game, owner, entry_a1, entry_a2, entry_a3);
    const u32 second = func_08936578(game, owner, entry_a1, entry_a2, entry_a3);
    Ptr<Object_08936748_result> result = 0u;
    if (first == 0x23u) {
        const u32 handle = find_entry_index_by_key_2(game, sub, second);
        if (handle != 0xFFFFFFFFu) {
            const u32 buffer = frame.at(0x108u);
            GT_LOCAL(u8, iterator, 8u);
            const Ptr<Object_08936748_entry> entry = func_08938EF0(game, sub, handle);
            Class_08CD7B80_construct(game, buffer);
            libc_strcpy(game, address_of(iterator), owner + 0xCu);
            append_c_string_at_end(game, &iterator, text_08CA21B8);
            const u32 status = func_08B0C99C(game, buffer, address_of(iterator), 0u, 0u);
            if (static_cast<s32>(status) >= 0) {
                seek_file(game, buffer, 0u, entry->offset, 0u);
                const Ptr<Object_08936748_result> value = func_08937AF4(game, entry->f8);
                result = value;
                local_0[1] = entry->f8;
                local_0[0] = value;
                forward_value_with_flag(game, buffer, address_of(local_0[0]));
                close_and_release_file(game, buffer);
                out->f0 = entry->f8;
            }
            Class_08CD7B80_destroy(game, buffer);
        }
    }
    return result;
}

// Sets the vtable 0x08CC67C8 at self, destroys the object at self+4 when present, then tail-calls 0x08B64654(self).
GT_FUNCTION(0x08937BB8u, Class_08CC67C8_destroy_and_free, Void, (Game &game, Ptr<Object_08937B28> self)) {
    {
        GT_FRAME(0x10u);
        const Ptr<Object_08937B60_member> member = self->string_table;
        self->method_table = pointer_cast<Object_08937B28_0>(methods_08CC67C8);
        if (member != 0u) func_08938E48(game, member);
    }
    operator_delete(game, self);
}

// Sets the vtable 0x08CC67D8 at self, destroys the object at self+4 when present, then tail-calls 0x08B64654(self).
GT_FUNCTION(0x08937E78u, Class_08CC67D8_destroy_and_free, Void, (Game &game, Ptr<Object_08937DE8> self)) {
    {
        GT_FRAME(0x10u);
        const Ptr<Object_08937E20_member> member = self->name_table;
        self->method_table = methods_08CC67D8;
        if (member != 0u) func_08938E48(game, member);
    }
    operator_delete(game, self);
}

// Sets the vtable 0x08CC67E8 at self, initialises the member at self+0x28, clears the fields at +4 and +0xC..+0x24 and
// sets +8 to -1; returns -1.
GT_FUNCTION(0x08938554u, Class_08CC67E8_construct_2, Void, (Game &game, Ptr<Object_089382B0> self)) {
    GT_FRAME(0x10u);
    self->method_table = methods_08CC67E8;
    Class_08CC6808_construct_2(game, address_of(self->f28));
    self->records = 0xFFFFFFFFu;
    self->resource_base = 0u;
    self->f4 = 0u;
    self->base = 0u;
    self->symbol_header = 0u;
    self->entries = 0u;
    self->rows = 0u;
    self->chain = 0u;
    self->source_word = 0u;
}

// Sets the vtable 0x08CC67E8 at self, destroys the object at self+4 when present, then tail-calls 0x0893A068(self+0x28).
GT_FUNCTION(0x089385F4u, Class_08CC67E8_destroy, Word, (Game &game, Ptr<Object_089382B0> self)) {
    {
        GT_FRAME(0x10u);
        const Ptr<Object_08938AA4_1> member = self->f4;
        self->method_table = methods_08CC67E8;
        if (member != 0u) func_08938E48(game, member);
    }
    return Class_08CC6808_destroy(game, address_of(self->f28));
}

// Sets the vtable 0x08CC67F8 at self, initialises the member at self+0xA0, clears +4, +0x1C and the byte at +0x20, then
// tail-calls 0x08938E50(self).
GT_FUNCTION(0x08938E68u, Class_08CC67F8_construct, Void, (Game &game, Ptr<Object_08938E50> self)) {
    {
        GT_FRAME(0x10u);
        self->method_table = methods_08CC67F8;
        Class_08CC6808_construct_2(game, address_of(self->base));
        self->f4 = 0u;
        self->secondary_buffer = 0u;
        self->f20 = 0u;
    }
    func_08938E50(game, self);
}

// Sets the vtable 0x08CC67F8 at self, initialises the member at self+0xA0, clears +4, +0x1C and the byte at +0x20, then
// tail-calls 0x08938E50(self).
GT_FUNCTION(0x08938EACu, Class_08CC67F8_construct_2, Void, (Game &game, Ptr<Object_08938E50> self)) {
    {
        GT_FRAME(0x10u);
        self->method_table = methods_08CC67F8;
        Class_08CC6808_construct_2(game, address_of(self->base));
        self->f4 = 0u;
        self->secondary_buffer = 0u;
        self->f20 = 0u;
    }
    func_08938E50(game, self);
}

// Sets the vtable 0x08CC67F8 at self, calls 0x08938F18(self), 0x08938F50(self) and 0x0893A068(self+0xA0), then
// tail-calls 0x08B64654(self).
GT_FUNCTION(0x08938F88u, Class_08CC67F8_destroy_and_free, Void, (Game &game, Ptr<Object_08938E50> self)) {
    {
        GT_FRAME(0x10u);
        self->method_table = methods_08CC67F8;
        free_member_buffer_2(game, self);
        free_secondary_buffer(game, self);
        Class_08CC6808_destroy(game, address_of(self->base));
    }
    operator_delete(game, self);
}

// self (a0), index (a1): when the info word at self+4 has kind 1 at +8, returns the second word of entry index in the
// table at self+8; otherwise returns the word at +4 of the entry 0x08938EF0(self, index) gives.
GT_FUNCTION(0x08939898u, get_entry_second_word, Word, (Game &game, Ptr<Object_089382B0> self, u32 index)) {
    GT_FRAME(0x10u);
    const Ptr<Object_08938AA4_1> info = self->f4;
    const u32 kind = info->entry_count;
    if (kind != 1u) {
        const Ptr<Object_08939898_entry> entry = func_08938EF0(game, pointer_cast<Object_08938E50>(self), index);
        return entry->f4;
    } else {
        return self->records[index].f4;
    }
}

// self (a0), index (a1): when the info word at self+4 has kind 1 at +8, returns the first word of entry index in the
// table at self+8; otherwise returns the word at +0 of the entry 0x08938EF0(self, index) gives.
GT_FUNCTION(0x089398DCu, get_entry_first_word, Word, (Game &game, Ptr<Object_08938E50> self, u32 index)) {
    GT_FRAME(0x10u);
    const Ptr<Object_08938F18_member> info = self->f4;
    const u32 kind = info->f8;
    if (kind != 1u) {
        const Ptr<Object_089398DC_entry> entry = func_08938EF0(game, self, index);
        return entry->f0;
    } else {
        return self->entries[index].f0;
    }
}

// owner (car), level (a1), scale (a2), x (a3), y (t0): stores 1.0 into *scale and the owner's +0x748/+0x749 bytes into *x/*y
// when present, scales the +0x740 float by the table 0x08CF2990's +0x78 (resetting it in state 2), writes the level
// 0/1/2 into *level, and returns the scaled float in f0.
GT_FUNCTION(0x0893AE60u, get_scaled_value_and_level, Float, (Game &game, Ptr<Car> car, Ptr<Object_0893AE60_1> level, Ptr<float> scale, Ptr<u32> x, Ptr<u32> y)) {
    const Ptr<CarState> owner = car->state;
    if (scale != 0u) *scale = 1.0f;
    if (x != 0u) *x = static_cast<u32>(owner->stored_mode);
    if (y != 0u) *y = static_cast<u32>(owner->f749);
    constexpr u32 kTable = &g_wheel_curve_table;
    const float value = psp_mul(owner->stored_level, float_at(game, kTable + 0x78u));
    if (owner->stored_mode == 2) owner->stored_level = 0.0f;
    if (level != 0u) {
        u32 result = 0u;
        if (float_at(game, kTable + 0x80u) < value) result = 2u;
        else if (float_at(game, kTable + 0x7Cu) < value) result = 1u;
        level->f0 = result;
    }
    return value;
}

} // namespace gt::game
