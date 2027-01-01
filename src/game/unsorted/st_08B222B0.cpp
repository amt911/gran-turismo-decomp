// Structured rewrites of functions from 08B222B0 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/globals/08CD9.hpp"
#include "gt/globals/08D68.hpp"
#include "gt/types/08B1.hpp"
#include "gt/types/08B2.hpp"
#include "gt/types/shared.hpp"
#include "gt/functions/08B1.hpp"
#include "gt/functions/08B2.hpp"
#include "gt/functions/08C4.hpp"
#include "gt/game/typed.hpp"
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {

using namespace structured;

// (self, first, second): constructs self: stores first at +0x2C and second at +0x30, builds the sub-objects at +4, +0x34 and +0x40,
// sets the vtable at +0x5C/+0x60 and clears +0x64..+0x6C; a non-zero second is then handed to 0x08B221B4(second, self).
GT_FUNCTION(0x08B222B0u, Class_08CD9538_construct_4, Void, (Game &game, Ptr<Object_0892B9DC> self, Ptr<Object_08B22204_1> first, Ptr<Object_0892B9DC_1> second)) {
    u32 child;
    {
        GT_FRAME(0x10u);
        self->method_table = methods_08CD9538;
        LightMutex_create(game, address_of(self->mutex));
        self->mutex.channel.waiters = pointer_cast<Object_08B34748_answer>(first);
        self->mutex.channel.f4 = pointer_cast<Object_08B34748_answer>(second);
        func_08C4FB18(game, self + 0x34u, self);
        Class_08CD95B0_construct(game, self + 0x40u);
        child = self->mutex.channel.f4;
        self->mutex.channel.node.f8.count = &g_default_packet;
        self->mutex.channel.node.f4 = &g_default_packet;
        self->mutex.channel.node.f8.interrupt_state = 0u;
        put(game, self + 0x68u, 0u);
        put(game, self + 0x6Cu, 0u);
    }
    if (child != 0u) append_object_node_locked(game, pointer_cast<Object_08B21AAC>(Ptr<Object_0892B9DC_1>(child)), pointer_cast<Object_08A18764>(self));
}

// (self): calls 0x08B219B0(self), then sets the vtable 0x08CD95C0 and clears the words at +4 and +8.
GT_FUNCTION(0x08B22C04u, Class_08CD95C0_construct, Void, (Game &game, Ptr<Object_08B22C04> self)) {
    GT_FRAME(0x10u);
    func_08B219B0(game, address_of(self->method_table));
    self->method_table = methods_08CD95C0;
    self->f8 = 0u;
    self->f4 = 0u;
}

// (text): text is a string object (data at +0, size at +8). Scans backwards from the last byte for '/', zeroes it and
// tail-calls 0x08B1CB80(text, slash address); without a slash the second argument is size - 1.
GT_FUNCTION(0x08B238C0u, remove_last_path_component, Void, (Game &game, Ptr<Object_08B1262C> text)) {
    const Ptr<u8> begin = text->buffer;
    const u32 end = begin + text->length;
    if (begin == end) {
        terminate_and_update_length(game, text);
        return;
    }
    const Ptr<s8> last = end - 1u;
    const s32 last_byte = *last;
    if (last_byte == 0x2F) {
        *last = 0u;
        terminate_and_update_length(game, text);
        return;
    }
    const u32 count = last - begin;
    u32 cursor = last;
    for (u32 steps = 0u; steps != count; ++steps) {
        --cursor;
        if (*Ptr<s8>{cursor} == 0x2F) {
            *Ptr<s8>{cursor} = 0u;
            terminate_and_update_length(game, text);
            return;
        }
    }
    terminate_and_update_length(game, text);
}

// Bit-stream writer (writer, value, count): stores the low `count` bits of value (count = signed byte; 0 writes nothing and
// returns 1) at the bit position byte(writer+0x84) of the pointer word(writer+0x80). Returns 0 when the stream end
// word(writer+0x78) is reached, otherwise saves position and pointer and returns 1.
GT_FUNCTION(0x08B278A0u, write_bits_2, Word, (Game &game, Ptr<Object_08B272A0> writer, u32 value, u32 count_byte)) {
    const s32 count = static_cast<s8>(count_byte & 0xFFu);
    if (count == 0) {
        return 1u;
    }
    Ptr<u8> pointer = writer->output_cursor;
    s32 position = s8(writer->bit_position);
    const u32 current = *pointer;
    const u32 end = writer->output_end;
    const u32 masked = value & ((1u << (static_cast<u32>(count) & 31u)) - 1u);
    const u32 below = current & ((1u << (static_cast<u32>(position) & 31u)) - 1u);
    const u32 shifted = masked << (static_cast<u32>(position) & 31u);
    if (pointer == end) {
        return 0u;
    }
    const s32 room = static_cast<s8>(8u - static_cast<u32>(position));
    *pointer = below | shifted;
    if (room >= count) {
        const s32 next = static_cast<s8>(count + position);
        pointer += static_cast<u32>(next >> 3);
        position = next & 7;
    } else {
        s32 remaining = static_cast<s8>(count - room);
        position = remaining & 7;
        u32 data = shifted;
        do {
            const Ptr<u8> next_pointer = address_of(pointer[1u]);
            remaining = static_cast<s8>(remaining - 8);
            data >>= 8;
            if (end < next_pointer) {
                return 0u;
            }
            *next_pointer = data;
            pointer = next_pointer;
        } while (remaining > 0);
        if (remaining == 0) {
            const Ptr<u8> after = address_of(pointer[1u]);
            if (end < after) {
                return 0u;
            }
            pointer = after;
        }
    }
    writer->bit_position = static_cast<u32>(position);
    writer->output_cursor = pointer;
    return 1u;
}

// (self, limit): the smaller (unsigned) of limit and word(self+0x60), which counts as 0xFFFF unless it is in [1, 0xFFFE].
GT_FUNCTION(0x08B28068u, clamp_to_size_limit, Word, (Game &game, Ptr<Object_08B272A0> self, u32 limit)) {
    u32 value = self->size_limit;
    if (0xFFFDu < value - 1u) value = 0xFFFFu;
    return limit < value ? limit : value;
}

// (self): calls 0x08B2B118(self); if it returns a non-null object, tail-calls the object's vtable slot 0x18 with
// (object, self), otherwise returns null.
GT_FUNCTION(0x08B2B188u, forward_to_accepting_object, Word, (Game &game, Ptr<Object_088A5450> self)) {
    u32 result = 0u;
    u32 object;
    {
        GT_FRAME(0x10u);
        object = (result = find_accepting_listed_object(game, self));
    }
    if (object == 0u) return result;
    const Ptr<Object_08B2B188_table> table = Ptr<Object_08B2B188_object>(object)->f0;
    low_word_before(game, table);
    return call_address(game, table->callback, {object, self}).v0;
}

} // namespace gt::game
