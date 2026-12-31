// Structured rewrites of functions from 08893DD0 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/globals/08CC1.hpp"
#include "gt/types/0886.hpp"
#include "gt/types/0889.hpp"
#include "gt/types/088F.hpp"
#include "gt/types/shared.hpp"
#include "gt/functions/0889.hpp"
#include "gt/functions/0892.hpp"
#include "gt/functions/0894.hpp"
#include "gt/game/typed.hpp"
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {

using namespace structured;

// Copies the 0x24 bytes at src to the block word(object) points at (unaligned if either is), then returns src plus
// 0x08894020(word(dst+0x18), word(dst+0x1C), src+0x20, dst+0x20). object holds the destination block pointer.
GT_FUNCTION(0x08894264u, read_block_from_buffer, Void, (Game &game, Ptr<Object_08890448_1> object, Ptr<Object_08894264_1> src)) {
    GT_FRAME(0x10u);
    const Ptr<Object_088940EC_result> dst = object->f0;
    if (((src | dst) & 3u) != 0u) {
        for (u32 offset = 0u; offset < 0x20u; offset += 16u) {
            const u32 w0 = unaligned_word(game, src + offset);
            const u32 w1 = unaligned_word(game, src + offset + 4u);
            const u32 w2 = unaligned_word(game, src + offset + 8u);
            const u32 w3 = unaligned_word(game, src + offset + 12u);
            put(game, dst + offset, w0);
            put(game, dst + offset + 4u, w1);
            put(game, dst + offset + 8u, w2);
            put(game, dst + offset + 12u, w3);
        }
        dst->f20 = unaligned_word(game, src + 0x20u);
    } else {
        for (u32 offset = 0u; offset < 0x20u; offset += 16u) {
            const u32 w0 = word(game, src + offset);
            const u32 w1 = word(game, src + offset + 4u);
            const u32 w2 = word(game, src + offset + 8u);
            const u32 w3 = word(game, src + offset + 12u);
            put(game, dst + offset, w0);
            put(game, dst + offset + 4u, w1);
            put(game, dst + offset + 8u, w2);
            put(game, dst + offset + 12u, w3);
        }
        dst->f20 = src->f20;
    }
    func_08894020(game);
}

// Initialises the object's stream state: +0xC = 0x20, +0x8 = 0, +0x14 = byte-swapped word 0x14 from 0x08894B60(*object), resets
// the sub-objects at +0x1C and +0x3C via 0x0892B440, and clears +0x40 of the +0x1C one, +0x18 and +0x24.
GT_FUNCTION(0x08894E24u, reset_read_state, Void, (Game &game, Ptr<Object_08894B70> object)) {
    GT_FRAME(0x10u);
    object->buffer_offset = 0x20u;
    object->record_count = 0u;
    const Ptr<Object_08894E24_first> first = func_08894B60(game, object->header);
    const u32 raw = first->f14;
    const u32 swapped = (raw >> 24) | ((raw >> 8) & 0xFF00u) | ((raw << 8) & 0xFF0000u) | (raw << 24);
    object->mode = swapped;
    const Ptr<Object_08894E24_sub> sub = object->f1C;
    clear_input_state(game, pointer_cast<Object_0892B440>(sub));
    clear_input_state(game, address_of(sub->input_state));
    sub->f40 = 0u;
    object->is_done = 0u;
    object->repeat_count = 0u;
}

// Reads the next 32-byte record of the object's stream into dst; returns 1 on success, 0 when the stream is ended (+0x18)
// or exhausted (then 0x08894E10 runs on the object). object is the stream, dst the destination buffer.
GT_FUNCTION(0x088950E0u, read_next_record, Word, (Game &game, Ptr<Object_08894B70> object, Ptr<u8> dst)) {
    GT_FRAME(0x10u);
    u32 copied = 0u;
    if (object->is_done == 0u) {
        const Ptr<Object_08894B60> owner = object->header;
        const Ptr<Object_088950E0_answer> answer = func_08894B60(game, owner);
        const u32 raw = answer->fC;
        const u32 limit = (raw >> 24) | ((raw >> 8) & 0xFF00u) | ((raw << 8) & 0xFF0000u) | (raw << 24);
        const s32 count = signed_of(object->record_count);
        if (count < signed_of(limit)) {
            const Ptr<u8> src = object->buffer_offset + owner;
            u8 bytes[32];
            for (u32 i = 0u; i < 32u; ++i) bytes[i] = static_cast<u8>(src[i]);
            for (u32 i = 0u; i < 32u; ++i) dst[i] = bytes[i];
            const u32 offset = object->buffer_offset;
            const u32 next_count = object->record_count;
            object->record_count = next_count + 1u;
            object->buffer_offset = offset + 0x20u;
            copied = 1u;
        } else {
            func_08894E10(game, object);
            copied = 0u;
        }
    }
    return copied;
}

// Returns 1 when the object has a 0x6C field, its virtual +0x24 returns non-zero, and the 32 bytes of 0x0892BB10(field)
// pass 0x0892B538 and 0x0892B4B0 on object+0x100 with both signed halfwords +8 and +0xA of the buffer <= 0; else 0.
GT_FUNCTION(0x08896228u, update_input_state_check_halfwords, Word, (Game &game, Ptr<Object_08895E74> self)) {
    GT_FRAME(0x30u);
    u32 result = 0u;
    if (self->f6C != 0u) {
        const u32 answer = call_virtual(game, self, 0x24u, {self}).v0;
        if (answer != 0u) {
            const u32 source = func_0892BB10(game, self->f6C);
            const u32 buffer = frame.at(0u);
            if ((source & 3u) != 0u) {
                for (u32 offset = 0u; offset < 0x20u; offset += 8u) {
                    const u32 h0 = u16_at(game, source + offset);
                    const u32 h1 = u16_at(game, source + offset + 2u);
                    const u32 h2 = u16_at(game, source + offset + 4u);
                    const u32 h3 = u16_at(game, source + offset + 6u);
                    put16(game, buffer + offset, h0);
                    put16(game, buffer + offset + 2u, h1);
                    put16(game, buffer + offset + 4u, h2);
                    put16(game, buffer + offset + 6u, h3);
                }
            } else {
                for (u32 offset = 0u; offset < 0x20u; offset += 16u) {
                    const u32 w0 = word(game, source + offset);
                    const u32 w1 = word(game, source + offset + 4u);
                    const u32 w2 = word(game, source + offset + 8u);
                    const u32 w3 = word(game, source + offset + 12u);
                    put(game, buffer + offset, w0);
                    put(game, buffer + offset + 4u, w1);
                    put(game, buffer + offset + 8u, w2);
                    put(game, buffer + offset + 12u, w3);
                }
            }
            const Ptr<Object_08838DA8_1> next = address_of(self->f100);
            const u32 found = is_input_state_equal(game, next, buffer);
            if (found != 0u) {
                copy_input_state(game, next, buffer);
                if (s16_at(game, buffer + 8u) <= 0 && s16_at(game, buffer + 0xAu) <= 0) result = 1u;
            } else {
                copy_input_state(game, next, buffer);
            }
        }
    }
    return result;
}

// Clears the object's +0xF0 byte; if +0xEC is set, tail-calls 0x08894E10(object+0xB4), else calls 0x08894EC4(object+0xB4)
// and tail-calls 0x08894E8C(object+0xB4, word(object+0xF4)).
GT_FUNCTION(0x088963F0u, finish_stream, Void, (Game &game, Ptr<Object_0889605C> object)) {
    const Ptr<Object_08894B70> sub = address_of(object->source_buffer);
    if (object->state != 0u) {
        {
            GT_FRAME(0x10u);
            object->fF0 = 0u;
        }
        func_08894E10(game, sub);
        return;
    }
    u32 arg1 = 0u;
    {
        GT_FRAME(0x10u);
        object->fF0 = 0u;
        write_header_once(game, sub);
        arg1 = object->fF4;
    }
    set_seventh_word(game, sub, arg1);
}

// Delivers the object's pending events through notify(user, kind, object, a, b, &value): kind 0 for the +0xB0 value (then
// cleared) unless suspended (+0xA9 set, counts +0xAC), kind 1 when state +0xEC is 1 and +0xF1 is set (then cleared).
GT_FUNCTION(0x08896454u, Class_08CC1F60_deliver_pending_events, Void, (Game &game, Ptr<Object_08895E74> self, u32 a, u32 b, u32 notify, u32 user)) {
    GT_FRAME(0x30u);
    GT_LOCAL(u32, local_0, 0u);
    if (self->is_suspended != 0u) {
        self->fAC += 1u;
    } else {
        const u32 value = self->fB0;
        if (value != 0u) {
            local_0 = value;
            call_address(game, notify, {user, 0u, self, a, b, address_of(local_0)});
            self->fB0 = 0u;
        }
    }
    if (self->state == 1u && self->fF1 == 1u) {
        put(game, frame.at(4u), 0u);
        call_address(game, notify, {user, 1u, self, a, b, frame.at(4u)});
        self->fF1 = 0u;
    }
}

// Constructor of the object: base constructor 0x08898EE8, vtable 0x08CC1F60, the a1/a2 words at +0x58/+0x5C, two embedded
// members at +0x70 and +0xB4 built by 0x08895D88, flags cleared; returns 1.
GT_FUNCTION(0x08896970u, Class_08CC1F60_construct, Word, (Game &game, Ptr<Object_08895E74> self, u32 first, u32 second)) {
    GT_FRAME(0x10u);
    func_08898EE8(game, pointer_cast<Object_08898E64>(self));
    self->method_table = pointer_cast<Object_08895E74_0>(methods_08CC1F60);
    self->word_id = 0xFFFFFFFFu;
    self->f58 = first;
    self->f5C = second;
    self->f60 = 0u;
    self->f6C = 0u;
    Class_08CC1F30_construct_2(game, address_of(self->record_stream));
    self->is_flagged = 0u;
    self->is_suspended = 0u;
    self->fAC = 0u;
    self->fB0 = 0u;
    Class_08CC1F30_construct_2(game, address_of(self->dispatch_stream));
    self->is_ready = 1u;
    self->fFC = 0u;
    self->state = 0u;
    self->fF0 = 0u;
    self->counter = 0u;
    return 1u;
}

// Factory: kind = guest::type(key); if -1 returns 0; else calls table[kind] (table at self+4) with (word(self), key, a, b,
// flag & 0xFF), and when that returns an object calls 0x08897470(object+0x20, key) and returns the object.
GT_FUNCTION(0x08896CD8u, create_by_driver_type, Word, (Game &game, Ptr<u32> self, Ptr<Object_0885C1D0_3> key, u32 a, u32 b, u32 flag_word)) {
    const u32 flag = flag_word & 0xFFu;
    GT_FRAME(0x20u);
    const u32 kind = CarDriverParameter_type(game, key);
    if (kind == 0xFFFFFFFFu) {
        return 0u;
    }
    const Ptr<Object_088F8924> object = call_pointer(game, self[kind + 1u], {*self, key, a, b, flag}).v0;
    if (object != 0u) assign_from(game, address_of(object->f20), key);
    return object;
}

// Returns 0 unless self+0x40 (object) and self+0x34 are set; else tail-calls object's virtual +0x34 with (object,
// 0x0894D934(self+0x34), 0x0894CF58(self+0x34, a1)) and f12 passed on.
GT_FUNCTION(0x0889868Cu, Class_08CC20A8_forward_entry_type_and_value, Word, (Game &game, Ptr<Object_08865F04_2> self, u32 second, float value)) {
    if (word(game, self + 0x40u) == 0u || word(game, self + 0x34u) == 0u) {
        return 0u;
    }
    u32 first = 0u;
    u32 last = 0u;
    Ptr<Object_088984E4> object = 0u;
    u32 function = 0u;
    {
        GT_FRAME(0x30u);
        first = classify_entry_type(game, word(game, self + 0x34u), second);
        object = word(game, self + 0x40u);
        function = object->method_table->f34;
        last = get_entry_member_0c(game, word(game, self + 0x34u), second);
    }
    return call_address(game, function, {object, first, last}, {value}).v0;
}

} // namespace gt::game
