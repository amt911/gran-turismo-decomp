// Structured rewrites of functions from 08B2068C on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/globals/08CD9.hpp"
#include "gt/globals/08D68.hpp"
#include "gt/types/08B2.hpp"
#include "gt/types/shared.hpp"
#include "gt/functions/08B1.hpp"
#include "gt/functions/08B2.hpp"
#include "gt/functions/08B6.hpp"
#include "gt/functions/08C4.hpp"
#include "gt/game/typed.hpp"
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_08B2068C {

using namespace gt::game::structured;

} // namespace st_08B2068C
} // namespace gt::game

namespace gt::game {

using namespace structured;
using namespace st_08B2068C;

// Moves the position at this[0] by delta inside [this[4], this[8]); with this[0xC] set it wraps around (this[0xD] flags
// outside), otherwise it clamps. Returns 1 when the position changed, 0 when the range is empty or the position stayed.
GT_FUNCTION(0x08B2068Cu, move_position_in_range, Word, (Game &game, Ptr<Object_08B2068C> self, u32 step)) {
    const s32 low = signed_of(self->position);
    const s32 high = signed_of(self->end);
    if (low == high) {
        return 0u;
    }
    const s32 old = signed_of(self->head);
    s32 position = static_cast<s32>(static_cast<u32>(old) + step);
    self->head = static_cast<u32>(position);
    if (self->flag_a != 0u) {
        self->out_of_range = (position < low || position >= high) ? 1u : 0u;
        const u32 length = static_cast<u32>(high) - static_cast<u32>(low);
        while (position < low) {
            position = static_cast<s32>(static_cast<u32>(position) + length);
            self->head = static_cast<u32>(position);
        }
        if (position >= high) {
            do {
                position = static_cast<s32>(static_cast<u32>(position) - length);
            } while (position >= high);
            self->head = static_cast<u32>(position);
        }
    } else {
        if (position < low) {
            position = low;
            self->head = static_cast<u32>(position);
        }
        if (position >= high) {
            position = high - 1;
            self->head = static_cast<u32>(position);
        }
    }
    return old != position ? 1u : 0u;
}

// Reads two consecutive values of the table at a0: returns v0 = 0x08B214D8(a0, 2*pair_index), v1 = 0x08B214D8(a0, 2*pair_index + 1).
GT_FUNCTION(0x08B2152Cu, get_bit_set_word_pair, DoubleWord, (Game &game, u32 self, u32 pair_index)) {
    const u32 index2 = pair_index * 2u;
    GT_FRAME(0x10u);
    const u32 low = get_bit_set_word(game, self, index2);
    const u32 high = get_bit_set_word(game, self, index2 + 1u);
    return pair(low, high);
}

// Raises the byte at object+4 to offset + count (signed) when lower, then for i in [0, count) calls 0x08B21410(source, base+i)
// and 0x08B21758(object, offset+i, result). v1 = offset + count, v0 = the comparison when count <= 0.
GT_FUNCTION(0x08B217ACu, copy_bit_range, Void, (Game &game, Ptr<Object_08B217AC> object, u32 source, s32 count, u32 base, u32 offset)) {
    GT_FRAME(0x20u);
    const u32 end = static_cast<u32>(count) + offset;
    const u32 lower = static_cast<s32>(object->f4) < static_cast<s32>(end) ? 1u : 0u;
    if (lower != 0u) object->f4 = end;
    if (count > 0) {
        for (u32 i = 0u; i != static_cast<u32>(count); ++i) {
            const u32 value = is_bit_set_2(game, source, base + i);
            set_bit_value_2(game, pointer_cast<Object_08B21758>(object), offset + i, value);
        }
    }
}

// Initializes the object at a0: vtable 0x08CD9538, member +4, +0x2C/+0x30 cleared, 0x08C4FB18(this+0x34, this) and
// 0x08C4FB30(this+0x40), the shared block 0x08D68B7C at +0x5C/+0x60 and zeros at +0x64..+0x6C; v0 = 0x08D68B7C.
GT_FUNCTION(0x08B21BF8u, Class_08CD9538_construct_2, Word, (Game &game, Ptr<Object_0892B9DC> self)) {
    GT_FRAME(0x10u);
    self->method_table = methods_08CD9538;
    LightMutex_create(game, address_of(self->mutex));
    self->mutex.channel.waiters = 0u;
    self->mutex.channel.f4 = 0u;
    func_08C4FB18(game, self + 0x34u, self);
    Class_08CD95B0_construct(game, self + 0x40u);
    self->mutex.channel.node.f8.count = &g_default_packet;
    put(game, self + 0x6Cu, 0u);
    self->mutex.channel.node.f4 = &g_default_packet;
    self->mutex.channel.node.f8.interrupt_state = 0u;
    put(game, self + 0x68u, 0u);
    return &g_default_packet;
}

// Installs both vtables, releases the part at +0x2C, then tail-calls 0x08B28DC4 on +0x4.
GT_FUNCTION(0x08B22AF0u, Class_08CD9588_destroy, Word, (Game &game, Ptr<Object_08B21AAC> self)) {
    {
        GT_FRAME(0x10u);
        self->method_table = methods_08CD9588;
        self->light_mutex.channel.waiters = pointer_cast<Object_08B34748_answer>(methods_08CD95A0);
        func_08B1FD74(game, self + 0x2Cu);
    }
    return LightMutex_delete_mutex(game, self + 4u);
}

// Sets the vtables 0x08CD9588 at +0 and 0x08CD95A0 at +0x2C, calls 0x08B1FD74 on +0x2C and 0x08B28DC4 on +4, then
// tail-jumps to 0x08B64654 with this as a0.
GT_FUNCTION(0x08B22B34u, Class_08CD9588_destroy_and_free, Void, (Game &game, Ptr<Object_08B21AAC> self)) {
    {
        GT_FRAME(0x10u);
        self->method_table = methods_08CD9588;
        self->light_mutex.channel.waiters = pointer_cast<Object_08B34748_answer>(methods_08CD95A0);
        func_08B1FD74(game, self + 0x2Cu);
        LightMutex_delete_mutex(game, self + 4u);
    }
    operator_delete(game, self);
}

// Stores the five arguments into the object at self, then records at out+2 the start index of each non-single group of
// 8-byte records in `records` (a record is in use while any of its four halfwords is nonzero); each entry is 4 bytes.
GT_FUNCTION(0x08B22B80u, index_record_groups, Void, (Game &game, Ptr<Object_08B22B80> self, u32 first, u32 second, Ptr<Object_08B22B80_3> out, Ptr<Object_08B22B80_4> records, u32 value)) {
    self->f10 = value;
    self->f0 = first;
    self->f4 = second;
    self->out = out;
    self->fC = records;
    u32 start = 0u;
    for (;;) {
        Ptr<Object_08B22B80_4> record = records + start * 8u;
        u32 next = start;
        u32 used;
        do {
            used = record->f0 | record->f2 | record->f4 | record->f6;
            ++next;
            ++record;
        } while (used != 0u);
        if (start + 1u == next) break;
        out->start = start;
        ++out;
        start = next;
    }
}

// Virtual call on the member object at self+4 (slot 0xC) if it is not null; v0 = the object, else v0 = 0.
GT_FUNCTION(0x08B22D68u, call_member_virtual_3, Word, (Game &game, Ptr<Object_08B22D68> self)) {
    const Ptr<Object_08B22D68_result> object = self->f4;
    if (object == 0u) return object;
    const Ptr<Object_08B22D68_vtable> vtable = object->method_table;
    const u32 method = vtable->method;
    low_word_before(game, vtable);
    return call_address(game, method, {object}).v0;
}

// Same as 0x08B22B80: stores the five arguments, then records at out+2 the start of each non-single group of 8-byte records.
GT_FUNCTION(0x08B22E20u, record_group_starts, Void, (Game &game, Ptr<Object_08B22E20> self, u32 first, u32 second, Ptr<Object_08B22E20_3> out, Ptr<Object_08B22E20_4> records, u32 value)) {
    self->f10 = value;
    self->f0 = first;
    self->f4 = second;
    self->out = out;
    self->fC = records;
    u32 start = 0u;
    for (;;) {
        Ptr<Object_08B22E20_4> record = records + start * 8u;
        u32 next = start;
        u32 used;
        do {
            used = record->f0 | record->f2 | record->f4 | record->f6;
            ++next;
            ++record;
        } while (used != 0u);
        if (start + 1u == next) break;
        out->start = start;
        ++out;
        start = next;
    }
}

// Stores vtable 0x08CD95E0, calls 0x08B1FA64(0x08D68C8C, this+0x2C) and tail-calls 0x08B28DC4 on this+4.
GT_FUNCTION(0x08B23D28u, func_08B23D28, Word, (Game &game, Ptr<Object_08B23BA8> self)) {
    {
        GT_FRAME(0x10u);
        self->method_table = methods_08CD95E0;
        remove_node_locked(game, &g_static_list_node, self + 0x2Cu);
    }
    return LightMutex_delete_mutex(game, self + 4u);
}

// Reads the halfword at a1 rounded down to even, shifted right arithmetically by 8 when a1 is odd; stores it at +4,
// the negated shift at +0x20, the next halfword address at +8 and a1 + length at +0xC (rounded up to even when length >= 0 and odd).
GT_FUNCTION(0x08B26B28u, init_halfword_reader, Void, (Game &game, Ptr<Object_08B24DA4> self, u32 start, u32 length)) {
    const u32 odd = start & 1u;
    const Ptr<Object_08B26B28_base> base = start - odd;
    const u32 shift = odd * 8u;
    const u32 end = start + length;
    const u32 next = (end + 1u) & ~1u;
    const s32 value = static_cast<s32>(base->f0) >> shift;
    self->buffer = static_cast<u32>(value);
    self->count = 0u - shift;
    self->ptr = base + 2u;
    self->end = end;
    if (static_cast<s32>(length) >= 0 && end != next) self->end = next;
}

} // namespace gt::game

