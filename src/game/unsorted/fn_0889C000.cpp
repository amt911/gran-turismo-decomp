// Functions from 0889C000 on, in address order.
#include "gt/types/0889.hpp"
#include "gt/types/088A.hpp"
#include "gt/types/0890.hpp"
#include "gt/types/08B3.hpp"
#include "gt/types/08B8.hpp"
#include "gt/types/shared.hpp"
#include "gt/functions/0889.hpp"
#include "gt/functions/088A.hpp"
#include "gt/functions/088C.hpp"
#include "gt/functions/0891.hpp"
#include "gt/functions/08B3.hpp"
#include "gt/functions/08B7.hpp"
#include "gt/game/typed.hpp"

#include <bit>
#include <cmath>

namespace gt::game {

using namespace structured;

// True when flag bit 0 is set, or the two points at +0x60 and +0x6C are equal.
GT_FUNCTION(0x0889D240u, is_flagged_or_points_equal, Word, (Game &game, Ptr<Object_0889D240> self)) {
    u32 result = 1u;
    if ((self->flags & 1u) == 0u) {
        if (!(self->point_x == self->other_point_x) ||
            !(self->point_y == self->other_point_y) ||
            !(self->point_z == self->other_point_z))
            result = 0u;
    }
    return result;
}

GT_FUNCTION(0x0889D2A0u, func_0889D2A0, Word, (Game &game, Ptr<Object_0889D2A0> self)) {
    return self->f2;
}

// 0x0889D2A8: kind = 0x0889D2A0(self); the jump table at 0x08C89C28 maps 0 -> 0, 16 and 17 -> 2, 32 and 33 -> 1, every other
// index below 0x22 -> 3 (and so does an index above); v0 = that.
GT_FUNCTION(0x0889D2A8u, get_kind_category, Word, (Game &game, Ptr<Object_0889D2A0> self)) {
    GT_FRAME(0x10u);
    const u32 kind = func_0889D2A0(game, self);
    u32 result = 3u;
    if (kind < 0x22u) {
        if (kind == 0u) result = 0u;
        else if (kind == 16u || kind == 17u) result = 2u;
        else if (kind == 32u || kind == 33u) result = 1u;
    }
    return result;
}

// Copies an RGB triple from a0+0x64 into a1 with alpha 0.
GT_FUNCTION(0x0889D30Cu, get_color, Word, (Game &game, Ptr<Object_0889D30C> self, Ptr<Object_0889D30C_1> out)) {
    const u8 red = self->red;
    out->red = red;
    const u8 green = self->green;
    out->green = green;
    const u8 blue = self->blue;
    out->f3 = 0u;
    out->blue = blue;
    return out;
}

GT_FUNCTION(0x0889D330u, func_0889D330, Void, (Game &)) {
}

// 0x0889D338 (a0 = object, a1 = delta, a2 = threshold): relocates the object's pointer fields — a non-zero field below the
// threshold is left alone, any other gets the delta added. +0x50 leads to a chain (its +0xEC, then that node's +8, +0x10,
// +0x18, +0x20), +0x9C and +0xA0 to counted arrays whose entries (and each entry's +4) are relocated the same way.
GT_FUNCTION(0x0889D338u, relocate_moved_object_pointers, Void, (Game &game, Ptr<Object_0889D338> object, u32 delta, u32 threshold)) {
    const auto relocate = [&](Ptr<Object_0889D338> base, u32 offset) {
        const u32 value = word(game, base + offset);
        if (value != 0u && !(value < threshold)) put(game, base + offset, delta + value);
    };
    for (const u32 offset : {0x1Cu, 0x24u, 0x2Cu, 0x34u, 0x3Cu, 0x44u, 0x4Cu}) relocate(object, offset);

    Ptr<Object_0889D338_node> node = object->node;
    if (node != 0u) {
        if (!(node < threshold)) {
            object->node = delta + node;
            node = delta + node;
        }
        Ptr<Object_0889D338_chain> inner = node->inner_chain;
        if (inner != 0u) {
            if (!(inner < threshold)) {
                node->inner_chain = delta + inner;
                node = object->node;
            }
            Ptr<Object_0889D338_chain> chain = node->inner_chain;
            for (const u32 offset : {0x08u, 0x10u, 0x18u}) {
                const u32 value = word(game, chain + offset);
                if (!(value < threshold)) {
                    put(game, chain + offset, delta + value);
                    node = object->node;
                    chain = node->inner_chain;
                }
            }
            const u32 last = chain->last;
            if (!(last < threshold)) chain->last = delta + last;
        }
    }

    relocate(object, 0x54u);
    relocate(object, 0x60u);

    const Ptr<Object_0889D338_slot> table = object->slot_table;
    if (table != 0u && !(table < threshold)) {
        object->slot_table = delta + table;
        // The count is read again after every entry: a relocated word can be the count itself.
        bool more = signed_of(object->count) > 0;
        for (u32 i = 0u; more; ++i) {
            const Ptr<Object_0889D338_slot> slot = object->slot_table + i * 4u;
            const u32 value = slot->f0;
            if (!(value < threshold)) slot->f0 = delta + value;
            const Ptr<Object_0889D338_entry> entry = object->slot_table[i].f0;
            const u32 field = entry->f4;
            if (!(field < threshold)) entry->f4 = delta + field;
            more = static_cast<s32>(i + 1u) < signed_of(object->count);
        }
    }

    const Ptr<Object_0889D338_cursor> list = object->cursor_list;
    if (list != 0u) {
        // Unlike +0x9C, a list below the threshold is not moved but is still walked.
        if (!(list < threshold)) object->cursor_list = delta + list;
        Ptr<Object_0889D338_cursor> cursor = object->cursor_list;
        const Ptr<Object_0889D338_head> head = cursor->head;
        if (!(head < threshold)) {
            cursor->head = delta + head;
            cursor = object->cursor_list;
            bool more = signed_of(cursor->count) > 0;
            for (u32 i = 0u; more; ++i) {
                const Ptr<Object_0889D338_head> slot = cursor->head + i * 4u;
                const u32 value = slot->f0;
                if (!(value < threshold)) {
                    slot->f0 = delta + value;
                    cursor = object->cursor_list;
                }
                const Ptr<Object_0889D338_entry_v2> entry = cursor->head[i].f0;
                const u32 field = entry->f4;
                if (!(field < threshold)) {
                    entry->f4 = delta + field;
                    cursor = object->cursor_list;
                }
                more = static_cast<s32>(i + 1u) < signed_of(cursor->count);
            }
        }
    }
}

// 0x0889D6B8 (holder = object, a1 = argument): calls every (function, argument) pair of the 8-byte entries of the array at
// +0x28 of the object holder points at — the count at +0x30 is re-read after each call and the array base too — then
// 0x08B3457C on it (a tail call).
GT_FUNCTION(0x0889D6B8u, invoke_callbacks_locked, Word, (Game &game, Ptr<Object_0889D6B8> holder, u32 argument_value)) {
    const Ptr<Object_0889D6B8_self> self = holder->self;
    GT_FRAME(0x10u);
    gt_libc_page_heap_heap_lock(game, self);
    for (u32 index = 0u; index < self->slot_count; ++index) {
        const Ptr<Object_0889D6B8_slot> slot = self->slots + (index << 3u);
        const u32 handler_argument = slot->handler_argument;
        const u32 handler = slot->handler;
        low_word_before(game, slot); call_address(game, handler, {handler_argument, argument_value});
    }
    frame.close();
    return static_cast<u32>(gt_libc_page_heap_heap_unlock(game, self));
}

// append_callback_pair(this, a, b): under the lock of the object +0x0: appends the pair (a, b) to its array (+0x28, count +0x30, capacity
// +0x2C) when there is room; the lock released (tail call).
GT_FUNCTION(0x0889D8A0u, append_callback_pair, Void, (Game &game, Ptr<Object_0889D8A0> self, u32 a, u32 b)) {
    const Ptr<Object_0889D8A0_object> object = self->f0;
    {
        GT_FRAME(0x10u);
        (void)gt_libc_page_heap_heap_lock(game, object);
    }
    const u32 count = object->channel.channel.head;
    const u32 capacity = object->channel.channel.f4;
    if (count < capacity) {
        object->channel.channel.head = count + 1u;
        const Ptr<Object_0889D8A0_slot> slot = object->channel.channel.waiters + (count << 3);
        slot->f4 = b;
        slot->f0 = a;
    }
    gt_libc_page_heap_heap_unlock(game, object);
}

GT_FUNCTION(0x0889DB2Cu, func_0889DB2C, Void, (Game &)) {
}

GT_FUNCTION(0x0889DB34u, func_0889DB34, Void, (Game &)) {
}

// Class_08CC2420_update_vector_and_length(this, _, x): when the virtual +0x20 holds and x's virtual +0x30 doesn't, x's virtual +0x10
// fills +0x38 and +0x44 = get_weighted_squared_length(this + 0x30); otherwise +0x38..+0x44 are cleared.
GT_FUNCTION(0x0889DBACu, Class_08CC2420_update_vector_and_length, Void, (Game &game, Ptr<Object_0889DB2C> self, u32 a1, Ptr<Object_0889DBAC_2> x)) {
    GT_FRAME(0x10u);
    bool fill = call_pointer(game, self->method_table->f20, {self, a1}).v0 != 0u;
    if (fill) fill = call_pointer(game, x->f0->f30, {x}).v0 == 0u;
    if (fill) {
        (void)call_slot(game, x, 0x10u, {x, self + 0x38u});
        const float value = get_weighted_squared_length(game, address_of(self->view));
        self->vector.w = value;
    } else {
        for (const u32 offset : {0x38u, 0x40u, 0x3Cu, 0x44u}) put(game, self + offset, 0u);
    }
}

GT_FUNCTION(0x0889DD0Cu, func_0889DD0C, Word, (Game &, u32 self)) {
    return self + 4u;
}

// Class_08CC2420_test_member_null_and_flag(this) -> 1 when this->ptr24's word at +0x2C is 0 and the byte at +0x70 of the object
// held at +0x28 is set.
GT_FUNCTION(0x0889DD14u, Class_08CC2420_test_member_null_and_flag, Word, (Game &game, Ptr<Object_0889DB2C> self)) {
    u32 result = 0u;
    if (self->f24.user->lock.node.f0 == 0u) {
        GT_FRAME(0x10u);
        result = func_08899E34(game, address_of(self->f28)) != 0u ? 1u : 0u;
    }
    return result;
}

// func_088A3710 with other constants:
GT_FUNCTION(0x0889DD54u, func_0889DD54, Word, (Game &game, Ptr<Object_0889DB2C> self, u32 value)) {
    return func_08899E44(game, address_of(self->f28), value);
}

GT_FUNCTION(0x0889DD5Cu, func_0889DD5C, Word, (Game &)) {
    return 0u;
}

GT_FUNCTION(0x0889DD64u, func_0889DD64, Word, (Game &game, Ptr<Object_0889DD64> self)) {
    return get_nested_value(game, address_of(self->f28));
}

GT_FUNCTION(0x0889DD6Cu, func_0889DD6C, Word, (Game &)) {
    return 0u;
}

GT_FUNCTION(0x0889DD74u, func_0889DD74, Word, (Game &game, Ptr<Object_0889DB2C> self)) {
    return func_08913524(game, address_of(self->view));
}

// The member at self+0x3698, or null when its word at +8 is zero.
GT_FUNCTION(0x0889DD7Cu, func_0889DD7C, Word, (Game &game, Ptr<Object_0889DD7C> self)) {
    const Ptr<Object_0886FA90> member = address_of(self->block);
    const Ptr<Object_0886AF24> content = member->content;
    return content != 0u ? member.address : 0u;
}

GT_FUNCTION(0x0889DD8Cu, func_0889DD8C, Void, (Game &)) {
}

GT_FUNCTION(0x0889DD94u, func_0889DD94, Void, (Game &game, Ptr<Object_0889DD7C> self, Ptr<Object_0889DB3C_1> source, Ptr<Object_08899D84> value)) {
    Class_08CC2420_advance_clock_if_ready(game, address_of(self->f4), source, value);
}

GT_FUNCTION(0x0889DD9Cu, func_0889DD9C, Void, (Game &game, Ptr<Object_0889DD7C> self, u32 first, Ptr<Object_0889DBAC_2> second)) {
    Class_08CC2420_update_vector_and_length(game, address_of(self->f4), first, second);
}

// Class_08CC29A8_forward_to_member_2 with other constants:
GT_FUNCTION(0x0889DDB4u, Class_08CC2460_forward_to_member, Word, (Game &game, Ptr<Object_0889DD7C> self)) {
    const Ptr<Object_0889DB2C> member = address_of(self->f4);
    {
                  GT_FRAME(0x10u);
                  {
                      const u32 result = Class_08CC2420_test_member_null_and_flag(game, member);
                      return result;
                  }
              }
}

GT_FUNCTION(0x0889DDD0u, func_0889DDD0, Word, (Game &game, Ptr<Object_0889DD7C> self, u32 value)) {
    return func_0889DD54(game, address_of(self->f4), value);
}

GT_FUNCTION(0x0889DDD8u, func_0889DDD8, Word, (Game &game, Ptr<Object_0889DD7C>)) {
    return func_0889DD5C(game);
}

// func_0888EB6C with other constants:
GT_FUNCTION(0x0889DDE0u, func_0889DDE0, Word, (Game &game, Ptr<Object_0889DD7C> self)) {
    return func_0889DD74(game, address_of(self->f4));
}

// get_vector with other constants:
GT_FUNCTION(0x0889DDE8u, Class_08CC2420_get_vector, Void, (Game &game, Ptr<Object_0889DB2C> self, Ptr<Object_0889DDE8_1> dest)) {
    const Ptr<Vector4> source = address_of(self->vector);
    const float x = source->x;
    const float y = source->y;
    const float z = source->z;
    const float w = source->w;
    dest->x = bits_of(x);
    dest->y = bits_of(y);
    dest->z = bits_of(z);
    dest->w = bits_of(w);
}

GT_FUNCTION(0x0889DE10u, func_0889DE10, Void, (Game &game, Ptr<Object_0889DD7C> self, Ptr<Object_0889DDE8_1> dest)) {
    Class_08CC2420_get_vector(game, address_of(self->f4), dest);
}

// prepare_held_objects(this): prepare_held_object(+0x28), then func_08911780(+0x30).
GT_FUNCTION(0x0889DE18u, prepare_held_objects, Word, (Game &game, Ptr<Object_0889DD64> self)) {
    {
        GT_FRAME(0x10u);
        (void)prepare_held_object(game, address_of(self->f28));
    }
    return func_08911780(game, address_of(self->f30));
}

// self, second, b, c, flag: checks the virtual +0x20 on self, +0x60/+0x5C on c and +0x30 on b;
// unless the direct path is taken, builds an identity transform and calls 0x0889DEE4(b, ...); ends with 0x0889A968.
GT_FUNCTION(0x0889E01Cu, Class_08CC2420_apply_visibility_texture_colour, Void, (Game &game, Ptr<Object_0889DB2C> self, Ptr<Object_08881E10_1> second, u32 b, u32 c, u32 flag_word)) {
    const u32 flag = flag_word & 0xFFu;
    GT_FRAME(0x60u);
    GT_LOCAL(float[3], local_0, 0u);
    if (call_virtual(game, self, 0x20u, {self}).v0 == 0u) return;
    const u32 kind_code = call_virtual(game, c, 0x60u, {c}).v0;
    const u32 flags = call_virtual(game, c, 0x5Cu, {c}).v0;
    const u32 mode_word = call_virtual(game, b, 0x30u, {b}).v0;
    if (mode_word != 0u && (flags & 0x800u) == 0u) return;
    u32 pass_flag = 1u;
    if (flag != 0u) pass_flag = flags & 1u;
    u32 flag_out = 0u;
    if ((flags & 0x400u) != 0u && flag != 0u) {
        if (kind_code == 1u && call_virtual(game, b, 0xFCu, {b}).v0 != 0u) flag_out = 1u;
    } else {
        call_virtual(game, c, 0x10u, {c, frame.at(0x18u)});
        bool bright = false;
        if (kind_code == 1u) bright = mode_word != 0u || call_virtual(game, b, 0x34u, {b}).v0 == 0u;
        float near_value, mid_value, low_value;
        if (bright) {
            near_value = float_of(0x40200000u);
            mid_value = float_of(0x3D4CCCCDu);
            low_value = 1.0f;
        } else {
            near_value = mid_value = low_value = float_of(0x3E4CCCCDu);
        }
        float floor_value = 0.0f;
        if (flag == 0u) floor_value = float_of(0x3DCCCCCDu);
        put(game, frame.at(0xCu), word(game, frame.at(0x18u)));
        put(game, frame.at(0x14u), word(game, frame.at(0x20u)));
        put(game, frame.at(0x10u), word(game, frame.at(0x1Cu)));
        const float x = low_value < floor_value ? floor_value : low_value;
        const float y = mid_value < floor_value ? floor_value : mid_value;
        if (!(near_value < floor_value)) floor_value = near_value;
        local_0[0] = x;
        local_0[1] = y;
        local_0[2] = floor_value;
        const u32 result = is_point_inside_box(game, b, frame.at(0xCu), &local_0[0]);
        pass_flag = (result ^ 1u) & pass_flag;
        if (flag != 0u && kind_code == 1u && call_virtual(game, b, 0xFCu, {b}).v0 != 0u) flag_out = 1u;
    }
    apply_source_texture_and_colour(game, address_of(self->f28), second, b, flag_out, flag, (flags >> 4u) & 1u, pass_flag);
}

// Fills self from the getters of source (virtual slots) after read_values_and_flags: id pair, floats, halves, packed flags,
// vector pair, counted arrays, sub-object blocks, and with extended the 24-bit field, byte and name (libc_strncpy).
GT_FUNCTION(0x0889F3A8u, capture_values_from_source, Void, (Game &game, Ptr<Object_0888233C_1> self, Ptr<Object_0889DE44_2> source, u32 extended)) {
    extended &= 0xFFu;
    GT_FRAME(0x70u);
    read_values_and_flags(game, self, source);
    const auto get = [&](u32 slot) { return call_virtual(game, source, slot, {source}); };
    const auto get_table = [&](u32 slot) { return call_virtual(game, source, slot, {source, source->vtable}); };
    const auto method = [&](u32 object, u32 slot, std::initializer_list<u32> arguments) {
        return call_virtual(game, object, slot, arguments);
    };
    const auto insert = [&](Ptr<u32> address, u32 value, unsigned position, unsigned size) {
        const u32 mask = (size == 32u ? 0xFFFFFFFFu : ((1u << size) - 1u)) << position;
        *address = (*address & ~mask) | ((value << position) & mask);
    };
    const auto field = [&](Ptr<u32> address, unsigned position, unsigned size) {
        return (*address >> position) & ((1u << size) - 1u);
    };
    const GuestResult id = get(0x54u);
    self->id_first = id.v0;
    self->id_second = id.v1;
    constexpr u32 kFloats[][2] = {{0x58u, 0x58u}, {0x5Cu, 0x5Cu}, {0x60u, 0x60u}, {0x64u, 0x64u}, {0x68u, 0x68u},
                                  {0x6Cu, 0x6Cu}, {0x70u, 0x70u}, {0x7Cu, 0x74u}, {0x90u, 0x78u}, {0xE0u, 0x7Cu},
                                  {0xE4u, 0x80u}, {0xE8u, 0x84u}, {0xECu, 0x88u}};
    for (const auto &entry : kFloats) put_float(game, self + entry[1], get(entry[0]).f0);
    self->fAB4 = get(0x80u).v0;
    self->fAB6 = get(0x84u).v0;
    const Ptr<u32> flags = address_of(self->fAB8);
    const Ptr<u32> counts = address_of(self->counts);
    insert(flags, get(0x98u).v0, 0u, 10u);
    insert(flags, get_table(0x94u).v0, 25u, 1u);
    insert(flags, get_table(0xB4u).v0, 10u, 4u);
    insert(flags, get_table(0xB8u).v0, 14u, 7u);
    insert(flags, get_table(0xBCu).v0, 21u, 4u);
    for (unsigned bit = 26u; bit < 32u; ++bit) insert(flags, get_table(0xC0u + (bit - 26u) * 4u).v0, bit, 1u);
    insert(counts, get_table(0xD8u).v0, 0u, 1u);
    insert(counts, get_table(0xDCu).v0, 1u, 1u);
    insert(counts, get_table(0xFCu).v0, 2u, 1u);
    self->f8C = get(0xF0u).f0;
    method(source, 0x2Cu, {source, frame.at(0x30u), frame.at(0x3Cu)});
    self->f98 = float_at(game, frame.at(0x3Cu));
    self->f94 = float_at(game, frame.at(0x44u));
    self->f90 = -float_at(game, frame.at(0x38u));
    self->f9C = float_at(game, frame.at(0x40u));
    put(game, frame.at(0x2Cu), 4u);
    const u32 count78 = get(0x78u).v0;
    const u32 limit78 = word(game, frame.at(0x2Cu));
    put(game, frame.at(0x28u), count78);
    const bool less78 = signed_of(count78) < signed_of(limit78);
    const u32 ptr78 = frame.at(less78 ? 0x28u : 0x2Cu);
    insert(counts, less78 ? count78 : limit78, 3u, 3u);
    for (u32 index = 0u; index < field(counts, 3u, 3u); ++index) {
        put_float(game, self + 0xB8u + index * 4u, method(source, 0x74u, {source, index}).f0);
    }
    put(game, frame.at(0x24u), 4u);
    const u32 countA0 = call_virtual(game, source, 0xA0u, {source, ptr78}).v0;
    const u32 limitA0 = word(game, frame.at(0x24u));
    put(game, frame.at(0x20u), countA0);
    const bool lessA0 = signed_of(countA0) < signed_of(limitA0);
    const u32 ptrA0 = frame.at(lessA0 ? 0x20u : 0x24u);
    insert(counts, lessA0 ? countA0 : limitA0, 6u, 3u);
    for (u32 index = 0u; index < field(counts, 6u, 3u); ++index) {
        put_float(game, self + 0xC8u + index * 4u, method(source, 0x9Cu, {source, index}).f0);
    }
    put(game, frame.at(0x1Cu), 4u);
    const u32 countAC = call_virtual(game, source, 0xACu, {source, ptrA0}).v0;
    const u32 limitAC = word(game, frame.at(0x1Cu));
    put(game, frame.at(0x18u), countAC);
    const bool lessAC = signed_of(countAC) < signed_of(limitAC);
    const u32 ptrAC = frame.at(lessAC ? 0x18u : 0x1Cu);
    insert(counts, lessAC ? countAC : limitAC, 9u, 4u);
    for (u32 index = 0u; index < field(counts, 9u, 4u); ++index) {
        method(source, 0xA8u, {source, self + 0x138u + index * 0x10u, index});
    }
    put(game, frame.at(0x14u), 4u);
    const u32 count3C = call_virtual(game, source, 0x3Cu, {source, ptrAC}).v0;
    const u32 limit3C = word(game, frame.at(0x14u));
    put(game, frame.at(0x10u), count3C);
    const bool less3C = signed_of(count3C) < signed_of(limit3C);
    const u32 ptr3C = frame.at(less3C ? 0x10u : 0x14u);
    insert(counts, less3C ? count3C : limit3C, 13u, 3u);
    for (u32 index = 0u; index < field(counts, 13u, 3u); ++index) {
        const Ptr<Object_088A84B0_1> part = method(source, 0x40u, {source, index}).v0;
        if (part != 0u) capture_values_from_object(game, address_of(self->parts[index]), part);
        const Ptr<Object_088CDD7C_1> shape = method(source, 0x44u, {source, index}).v0;
        if (shape != 0u) copy_values_from_object(game, address_of(self->shapes[index]), shape);
        put_float(game, self + 0x4E8u + index * 4u, method(source, 0xA4u, {source, index}).f0);
    }
    put(game, frame.at(0xCu), 0x20u);
    const u32 countF4 = call_virtual(game, source, 0xF4u, {source, ptr3C}).v0;
    const u32 limitF4 = word(game, frame.at(0xCu));
    put(game, frame.at(0x8u), countF4);
    const bool lessF4 = signed_of(countF4) < signed_of(limitF4);
    const u32 ptrF4 = frame.at(lessF4 ? 0x8u : 0xCu);
    insert(counts, lessF4 ? countF4 : limitF4, 16u, 6u);
    for (u32 index = 0u; index < field(counts, 16u, 6u); ++index) {
        const u32 entry = self + 0x4F0u + index * 0x20u;
        put8(game, entry + 0x24u, method(source, 0xF8u, {source, index, entry + 8u, entry + 0x18u}).v0);
    }
    const u32 sub = source + 4u;
    put(game, frame.at(0x4u), 8u);
    const u32 countSub = method(sub, 8u, {sub, ptrF4}).v0;
    const u32 limitSub = word(game, frame.at(0x4u));
    put(game, frame.at(0x0u), countSub);
    const bool lessSub = signed_of(countSub) < signed_of(limitSub);
    insert(counts, lessSub ? countSub : limitSub, 22u, 4u);
    for (u32 index = 0u; index < field(counts, 22u, 4u); ++index) {
        const Ptr<u8> block = method(sub, 0xCu, {sub, index}).v0;
        const Ptr<u8> to = self + 0x8F8u + index * 0x30u;
        for (u32 offset = 0u; offset < 0x30u; ++offset) to[offset] = block[offset];
    }
    put8(game, self + 0xAC0u, get(0x100u).v0);
    method(source, 0x8Cu, {source, self + 0xA0u});
    method(source, 0x110u, {source, self + 0xA78u, source->vtable});
    if (extended == 0u) return;
    insert(address_of(self->fAC0), get(0x108u).v0, 8u, 24u);
    self->fAC4 = get_table(0x10Cu).v0;
    const Ptr<u8> name = get(0x104u).v0;
    libc_strncpy(game, address_of(self->name), name, 0x10u);
}

// Whether either object (+8, +0xC) has bit 0 of its flags (+0x48).
GT_FUNCTION(0x0889FC80u, Class_08CC2590_is_either_flag_bit0_set, Word, (Game &game, Ptr<Object_0889FC80> self)) {
    Ptr<Object_088A09DC_1> object = self->left_object;
    u32 result = 0u;
    if ((object->f48 & 1u) != 0u) {
        result = 1u;
    } else {
        object = self->right_object;
        if ((object->f48 & 1u) != 0u) result = 1u;
    }
    return result;
}

// Whether either object (+8, +0xC) has bit 1 of its flags (+0x48).
GT_FUNCTION(0x0889FCB4u, Class_08CC2590_is_either_flag_bit1_set, Word, (Game &game, Ptr<Object_0889FC80> self)) {
    Ptr<Object_088A09DC_1> object = self->left_object;
    u32 result = 0u;
    if (((object->f48 >> 1) & 1u) != 0u) {
        result = 1u;
    } else {
        object = self->right_object;
        if (((object->f48 >> 1) & 1u) != 0u) result = 1u;
    }
    return result;
}

// Gives the negated view axis in a1 and the position (with a zero middle) in a2.
GT_FUNCTION(0x0889FCE8u, Class_08CC2590_get_view_axis_and_position, Void, (Game &game, Ptr<Object_0889FC80> self, Ptr<Object_0889FCE8_1> axis, Ptr<Object_0889FCE8_2> position)) {
    axis->x = self->left_object->f98 ^ 0x80000000u;
    axis->y = self->left_object->f9C ^ 0x80000000u;
    axis->z = self->left_object->f90 ^ 0x80000000u;
    const u32 x = self->left_object->f98;
    position->y = 0u;
    position->x = x;
    const Ptr<Object_088A09DC_1> object = self->left_object;
    const u32 z = object->view_z;
    position->z = z;
}

// Bit field of a word in the object at self+0x8.
GT_FUNCTION(0x0889FD38u, func_0889FD38, Word, (Game &game, Ptr<Object_0889FC80> self)) {
    const Ptr<Object_088A09DC_1> object = self->left_object;
    const u32 flags = object->f48;
    return (flags >> 2u) & 0x1u;
}

// Bit field of a word in the object at self+0x8.
GT_FUNCTION(0x0889FD48u, func_0889FD48, Word, (Game &game, Ptr<Object_0889FC80> self)) {
    const Ptr<Object_088A09DC_1> object = self->left_object;
    const u32 flags = object->f48;
    return (flags >> 3u) & 0x1u;
}

// Bit field of a word in the object at self+0x8.
GT_FUNCTION(0x0889FD58u, func_0889FD58, Word, (Game &game, Ptr<Object_0889FC80> self)) {
    const Ptr<Object_088A09DC_1> object = self->left_object;
    const u32 flags = object->f48;
    return (flags >> 4u) & 0x1u;
}

// Weighted sum of one field of the two objects at +8 and +0xC.
GT_FUNCTION(0x0889FD68u, Class_08CC2590_get_blended_value, Float, (Game &game, Ptr<Object_0889FC80> self)) {
    const Ptr<Object_088A09DC_1> left = self->left_object;
    const Ptr<Object_088A09DC_1> right = self->right_object;
    const float rightWeight = self->right_weight;
    const float leftValue = left->f44;
    const float rightValue = right->f44;
    const float leftWeight = self->left_weight;
    const float rightTerm = hot::psp_mul(rightValue, rightWeight);
    const float leftTerm = hot::psp_mul(leftValue, leftWeight);
    return leftTerm + rightTerm;
}

// Class_08CC2590_get_unit_pair() -> the pair (1.0f, 1.0f) through the stack.
GT_FUNCTION(0x0889FD90u, Class_08CC2590_get_unit_pair, DoubleWord, (Game &)) {
    return pair(std::bit_cast<u32>(1.0f), std::bit_cast<u32>(1.0f));
}

// Bit field of a word in the object at self+0xC.
GT_FUNCTION(0x0889FDB4u, func_0889FDB4, Word, (Game &game, Ptr<Object_0889FC80> self)) {
    const Ptr<Object_088A09DC_1> object = self->right_object;
    const u32 flags = object->fABC;
    return (flags >> 22u) & 0xfu;
}

// Bit field of a word in the object at self+0x8.
GT_FUNCTION(0x0889FDE0u, func_0889FDE0, Word, (Game &game, Ptr<Object_0889FC80> self)) {
    const Ptr<Object_088A09DC_1> object = self->left_object;
    const u32 flags = object->fABC;
    return (flags >> 13u) & 0x7u;
}

// Address of element a1 (28 bytes each) of the array at +0x18.
GT_FUNCTION(0x0889FDF0u, func_0889FDF0, Word, (Game &, Ptr<Object_0889FC80> owner, u32 index)) {
    return (index << 5u) - (index << 2u) + owner + 0x18u;
}

// Address of element a1 (20 bytes each) of the array at +0x88.
GT_FUNCTION(0x0889FE08u, func_0889FE08, Word, (Game &, Ptr<Object_0889FC80> owner, u32 index)) {
    return (index << 2u) + (index << 4u) + owner + 0x88u;
}

// Weighted sum of one field of the two objects at +8 and +0xC.
GT_FUNCTION(0x0889FE30u, Class_08CC2590_get_blended_value_2, Float, (Game &game, Ptr<Object_0889FC80> self)) {
    const Ptr<Object_088A09DC_1> left = self->left_object;
    const Ptr<Object_088A09DC_1> right = self->right_object;
    const float rightWeight = self->right_weight;
    const float leftValue = left->f58;
    const float rightValue = right->f58;
    const float leftWeight = self->left_weight;
    const float rightTerm = hot::psp_mul(rightWeight, rightValue);
    const float leftTerm = hot::psp_mul(leftWeight, leftValue);
    return leftTerm + rightTerm;
}

// Class_08CC2590_get_blended_value_2 with other constants:
GT_FUNCTION(0x0889FE58u, Class_08CC2590_get_blended_value_3, Float, (Game &game, Ptr<Object_0889FC80> self)) {
    const Ptr<Object_088A09DC_1> left = self->left_object;
    const Ptr<Object_088A09DC_1> right = self->right_object;
    const float rightWeight = self->right_weight;
    const float leftValue = left->f5C;
    const float rightValue = right->f5C;
    const float leftWeight = self->left_weight;
    const float rightTerm = hot::psp_mul(rightWeight, rightValue);
    const float leftTerm = hot::psp_mul(leftWeight, leftValue);
    return leftTerm + rightTerm;
}

GT_FUNCTION(0x0889FE80u, Class_08CC2590_get_blended_value_4, Float, (Game &game, Ptr<Object_0889FC80> self)) {
    const Ptr<Object_088A09DC_1> left = self->left_object;
    const Ptr<Object_088A09DC_1> right = self->right_object;
    const float rightWeight = self->right_weight;
    const float leftValue = left->f60;
    const float rightValue = right->f60;
    const float leftWeight = self->left_weight;
    const float rightTerm = hot::psp_mul(rightWeight, rightValue);
    const float leftTerm = hot::psp_mul(leftWeight, leftValue);
    return leftTerm + rightTerm;
}

GT_FUNCTION(0x0889FEA8u, Class_08CC2590_get_blended_value_5, Float, (Game &game, Ptr<Object_0889FC80> self)) {
    const Ptr<Object_088A09DC_1> left = self->left_object;
    const Ptr<Object_088A09DC_1> right = self->right_object;
    const float rightWeight = self->right_weight;
    const float leftValue = left->f64;
    const float rightValue = right->f64;
    const float leftWeight = self->left_weight;
    const float rightTerm = hot::psp_mul(rightWeight, rightValue);
    const float leftTerm = hot::psp_mul(leftWeight, leftValue);
    return leftTerm + rightTerm;
}

GT_FUNCTION(0x0889FED0u, Class_08CC2590_get_blended_value_6, Float, (Game &game, Ptr<Object_0889FC80> self)) {
    const Ptr<Object_088A09DC_1> left = self->left_object;
    const Ptr<Object_088A09DC_1> right = self->right_object;
    const float rightWeight = self->right_weight;
    const float leftValue = left->f68;
    const float rightValue = right->f68;
    const float leftWeight = self->left_weight;
    const float rightTerm = hot::psp_mul(rightWeight, rightValue);
    const float leftTerm = hot::psp_mul(leftWeight, leftValue);
    return leftTerm + rightTerm;
}

GT_FUNCTION(0x0889FEF8u, Class_08CC2590_get_blended_value_7, Float, (Game &game, Ptr<Object_0889FC80> self)) {
    const Ptr<Object_088A09DC_1> left = self->left_object;
    const Ptr<Object_088A09DC_1> right = self->right_object;
    const float rightWeight = self->right_weight;
    const float leftValue = left->f6C;
    const float rightValue = right->f6C;
    const float leftWeight = self->left_weight;
    const float rightTerm = (std::isnan(rightWeight) ? std::bit_cast<float>(std::bit_cast<u32>(rightWeight) | 0x00400000u) : hot::psp_mul(rightWeight, rightValue));
    const float leftTerm = (std::isnan(leftWeight) ? std::bit_cast<float>(std::bit_cast<u32>(leftWeight) | 0x00400000u) : hot::psp_mul(leftWeight, leftValue));
    return std::isnan(leftTerm) ? leftTerm : leftTerm + rightTerm;
}

GT_FUNCTION(0x0889FF20u, Class_08CC2590_get_blended_value_8, Float, (Game &game, Ptr<Object_0889FC80> self)) {
    const Ptr<Object_088A09DC_1> left = self->left_object;
    const Ptr<Object_088A09DC_1> right = self->right_object;
    const float rightWeight = self->right_weight;
    const float leftValue = left->f70;
    const float rightValue = right->f70;
    const float leftWeight = self->left_weight;
    const float rightTerm = hot::psp_mul(rightWeight, rightValue);
    const float leftTerm = hot::psp_mul(leftWeight, leftValue);
    return leftTerm + rightTerm;
}

// Weighted sum (+0x10, +0x14) of float index of the two tables at +8 and +0xC.
GT_FUNCTION(0x0889FF48u, Class_08CC2590_get_blended_table_value, Float, (Game &game, Ptr<Object_0889FC80> self, u32 index)) {
    const u32 offset = index << 2;
    const Ptr<Object_0889FF48_first> first = self->left_object + offset;
    const Ptr<Object_0889FF48_second> second = self->right_object + offset;
    const float a = first->fB8;
    const float second_weight = self->right_weight;
    const float b = second->fB8;
    const float first_weight = self->left_weight;
    const float weighted = hot::psp_mul(second_weight, b);
    return hot::psp_mul(first_weight, a) + weighted;
}

// Bit field of a word in the object at self+0x8.
GT_FUNCTION(0x0889FF7Cu, func_0889FF7C, Word, (Game &game, Ptr<Object_0889FC80> self)) {
    const Ptr<Object_088A09DC_1> object = self->left_object;
    const u32 flags = object->fABC;
    return (flags >> 3u) & 0x7u;
}

GT_FUNCTION(0x0889FF8Cu, Class_08CC2590_get_blended_value_9, Float, (Game &game, Ptr<Object_0889FC80> self)) {
    const Ptr<Object_088A09DC_1> left = self->left_object;
    const Ptr<Object_088A09DC_1> right = self->right_object;
    const float rightWeight = self->right_weight;
    const float leftValue = left->f74;
    const float rightValue = right->f74;
    const float leftWeight = self->left_weight;
    const float rightTerm = hot::psp_mul(rightWeight, rightValue);
    const float leftTerm = hot::psp_mul(leftWeight, leftValue);
    return leftTerm + rightTerm;
}

// func_089316D0 with other constants:
GT_FUNCTION(0x0889FFB4u, func_0889FFB4, Word, (Game &game, Ptr<Object_0889FC80> self)) {
    const Ptr<Object_088A09DC_1> inner = self->right_object;
    return u16_at(game, inner + 0xAB4u);
}

GT_FUNCTION(0x0889FFC0u, func_0889FFC0, Word, (Game &game, Ptr<Object_0889FC80> self)) {
    const Ptr<Object_088A09DC_1> inner = self->right_object;
    return u16_at(game, inner + 0xAB6u);
}

// Bit field of a word in the object at self+0x8.
GT_FUNCTION(0x0889FFCCu, func_0889FFCC, Word, (Game &game, Ptr<Object_0889FC80> self)) {
    const Ptr<Object_088A09DC_1> object = self->left_object;
    const u32 flags = object->fABC;
    return (flags >> 26u) & 0x7u;
}

// Weighted sum of two six-float records into `out`.
GT_FUNCTION(0x0889FFDCu, Class_08CC2590_get_blended_six_floats, Void, (Game &game, Ptr<Object_0889FC80> self, Ptr<Object_0889FFDC_1> out)) {
    const Ptr<Object_088A09DC_1> first = self->left_object;
    const Ptr<Object_088A09DC_1> second = self->right_object;
    const float second_weight = self->right_weight;
    const float first_weight = self->left_weight;
    // every product before the sums, as the original: with two NaNs the first operand's stays
    const float first_0 = (std::isnan(first_weight) ? std::bit_cast<float>(std::bit_cast<u32>(first_weight) | 0x00400000u)
                                                    : hot::psp_mul(first_weight, first->fA0));
    const float second_0 = (std::isnan(second_weight) ? std::bit_cast<float>(std::bit_cast<u32>(second_weight) | 0x00400000u)
                                                      : hot::psp_mul(second_weight, second->fA0));
    const float first_5 = (std::isnan(first_weight) ? std::bit_cast<float>(std::bit_cast<u32>(first_weight) | 0x00400000u)
                                                    : hot::psp_mul(first_weight, first->fB4));
    const float second_5 = (std::isnan(second_weight) ? std::bit_cast<float>(std::bit_cast<u32>(second_weight) | 0x00400000u)
                                                      : hot::psp_mul(second_weight, second->fB4));
    const float first_1 = (std::isnan(first_weight) ? std::bit_cast<float>(std::bit_cast<u32>(first_weight) | 0x00400000u)
                                                    : hot::psp_mul(first_weight, first->fA4));
    const float second_1 = (std::isnan(second_weight) ? std::bit_cast<float>(std::bit_cast<u32>(second_weight) | 0x00400000u)
                                                      : hot::psp_mul(second_weight, second->fA4));
    const float first_2 = (std::isnan(first_weight) ? std::bit_cast<float>(std::bit_cast<u32>(first_weight) | 0x00400000u)
                                                    : hot::psp_mul(first_weight, first->fA8));
    const float second_2 = (std::isnan(second_weight) ? std::bit_cast<float>(std::bit_cast<u32>(second_weight) | 0x00400000u)
                                                      : hot::psp_mul(second_weight, second->fA8));
    const float first_3 = (std::isnan(first_weight) ? std::bit_cast<float>(std::bit_cast<u32>(first_weight) | 0x00400000u)
                                                    : hot::psp_mul(first_weight, first->fAC));
    const float second_3 = (std::isnan(second_weight) ? std::bit_cast<float>(std::bit_cast<u32>(second_weight) | 0x00400000u)
                                                      : hot::psp_mul(second_weight, second->fAC));
    const float first_4 = (std::isnan(first_weight) ? std::bit_cast<float>(std::bit_cast<u32>(first_weight) | 0x00400000u)
                                                    : hot::psp_mul(first_weight, first->fB0));
    const float second_4 = (std::isnan(second_weight) ? std::bit_cast<float>(std::bit_cast<u32>(second_weight) | 0x00400000u)
                                                      : hot::psp_mul(second_weight, second->fB0));
    const float sum_0 = (std::isnan(first_0) ? std::bit_cast<float>(std::bit_cast<u32>(first_0) | 0x00400000u) : first_0 + second_0);
    const float sum_1 = (std::isnan(first_1) ? std::bit_cast<float>(std::bit_cast<u32>(first_1) | 0x00400000u) : first_1 + second_1);
    const float sum_2 = (std::isnan(first_2) ? std::bit_cast<float>(std::bit_cast<u32>(first_2) | 0x00400000u) : first_2 + second_2);
    const float sum_3 = (std::isnan(first_3) ? std::bit_cast<float>(std::bit_cast<u32>(first_3) | 0x00400000u) : first_3 + second_3);
    const float sum_4 = (std::isnan(first_4) ? std::bit_cast<float>(std::bit_cast<u32>(first_4) | 0x00400000u) : first_4 + second_4);
    const float sum_5 = (std::isnan(first_5) ? std::bit_cast<float>(std::bit_cast<u32>(first_5) | 0x00400000u) : first_5 + second_5);
    out->sum_0 = sum_0;
    out->sum_5 = sum_5;
    out->sum_1 = sum_1;
    out->sum_2 = sum_2;
    out->sum_3 = sum_3;
    out->sum_4 = sum_4;
}

} // namespace gt::game
