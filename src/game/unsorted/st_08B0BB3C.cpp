// Structured rewrites of functions from 08B0BB3C on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/globals/08CD7.hpp"
#include "gt/globals/08D47.hpp"
#include "gt/types/08AC.hpp"
#include "gt/types/08B0.hpp"
#include "gt/types/shared.hpp"
#include "gt/functions/08B0.hpp"
#include "gt/functions/08B1.hpp"
#include "gt/functions/08B2.hpp"
#include "gt/functions/08B3.hpp"
#include "gt/functions/08B6.hpp"
#include "gt/functions/08C4.hpp"
#include "gt/game/typed.hpp"
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {

using namespace structured;

// (self, passed, object): starts a load into object (0x08B0C9AC with a header when self's byte +8 is set, else 0x08B0C99C),
// checks object's word +4; reads two 16-byte headers (0x08B0C650), the first must be 0x33627067 byte-swapped and the second
// holds the size; allocates the record 0x08B2B4D8(0x10, size), fills it with the eight header words, reads the payload into
// record+0x20 and runs 0x08B0B1F8(record); stores it at self+4 and clears self. 1 on success, 0 when object+4 is set or a
// read fails (after 0x08B0C778(object)).
GT_FUNCTION(0x08B0BB3Cu, load_table_from_file, Word, (Game &game, Ptr<Object_08B0B294> self, u32 passed, Ptr<Object_08AC0290_1> object)) {
    GT_FRAME(0x60u);
    GT_LOCAL(u32[2], local_0, 0u);
    GT_LOCAL(u32[2], local_8, 8u);
    GT_LOCAL(u32[2], local_10, 0x10u);
    GT_LOCAL(Object_08AC04B4_4, local_18, 0x18u);
    GT_LOCAL(u32[4], local_24, 0x24u);
    if (self->f8 != 0u) {
        const u32 length = self->length;
        const u32 data = self->fC;
        local_18.f0 = 1u;
        local_18.f4 = data;
        local_18.f8 = length;
        func_08B0C9AC(game, object, passed, &local_18);
    } else {
        func_08B0C99C(game, object, passed, 0u, 0u);
    }
    if (object->f4 != 0u) {
        return 0u;
    }
    local_10[0] = address_of(local_24[0]);
    local_10[1] = 0x10u;
    if (signed_of(forward_value_with_flag(game, object, address_of(local_10[0]))) < 0x10 ||
        __builtin_bswap32(local_24[0]) != 0x33627067u) {
        close_and_release_file(game, object);
        return 0u;
    }
    local_8[0] = frame.at(0x34u);
    local_8[1] = 0x10u;
    if (signed_of(forward_value_with_flag(game, object, address_of(local_8[0]))) < 0x10) {
        close_and_release_file(game, object);
        return 0u;
    }
    const Ptr<Object_08B0B1F8> record = allocate_aligned_with_retry(game, 0x10u, __builtin_bswap32(word(game, frame.at(0x3Cu))));
    const u32 word0 = local_24[0];
    const u32 word1 = local_24[1];
    const u32 word2 = local_24[2];
    const u32 word3 = local_24[3];
    const u32 word4 = word(game, frame.at(0x34u));
    const u32 word5 = word(game, frame.at(0x38u));
    const u32 word6 = word(game, frame.at(0x3Cu));
    const u32 word7 = word(game, frame.at(0x40u));
    record->header[1u] = word1;
    record->header[2u] = word2;
    record->header[3u] = word3;
    record->header[4u] = word4;
    record->header[5u] = word5;
    record->header[6u] = word6;
    record->header[7u] = word7;
    record->header[0u] = word0;
    const u32 payload = __builtin_bswap32(word(game, frame.at(0x3Cu))) - 0x20u;
    local_0[0] = record + 0x20u;
    local_0[1] = payload;
    forward_value_with_flag(game, object, address_of(local_0[0]));
    relocate_swapped_table(game, record, record);
    self->table = record;
    self->f0 = 0u;
    return 1u;
}

// (self, target): runs 0x08B0CC04(temp), then 0x08B0BB3C(self, target, temp); if that answers non-zero runs
// 0x08B0C778(temp) and answers 1, else 0. 0x08B0C808(temp) closes temp; returns the 0/1 answer.
GT_FUNCTION(0x08B0C174u, probe_table_file, Void, (Game &game, Ptr<Object_08B0B294> self, u32 target)) {
    GT_FRAME(0x130u);
    Class_08CD7B80_construct(game, frame.at(0u));
    const u32 found = load_table_from_file(game, self, target, frame.at(0u));
    if (found != 0u) {
        close_and_release_file(game, frame.at(0u));
    }
    Class_08CD7B80_destroy(game, frame.at(0u));
}

// (phase, priority): answers 0xFFFF; for phase 1 (or 0) with priority 0xFFFF tail-calls 0x08B34DA8 (or 0x08B34DA0)
// with 0x08D47454.
GT_FUNCTION(0x08B0C380u, run_static_object_phase, Void, (Game &game, u32 phase, u32 priority)) {
    if (phase == 1u) {
        if (priority == 0xFFFFu) func_08B34DA8(game, &g_critical_section);
        return;
    }
    if (phase == 0u && priority == 0xFFFFu) func_08B34DA0(game);
}

// (self, source): copies the three words of source (when non-null) to self+0x80..0x88 and points self+0x8C at them, else
// clears self+0x8C.
GT_FUNCTION(0x08B0DE84u, set_optional_three_words, Void, (Game &game, Ptr<Object_08AC0248_1> self, Ptr<Object_08AC04B4_4> source)) {
    u32 pointer = 0u;
    if (source != 0u) {
        const u32 third = source->f8;
        const u32 first = source->f0;
        const u32 second = source->f4;
        put(game, self + 0x88u, third);
        put(game, self + 0x80u, first);
        put(game, self + 0x84u, second);
        pointer = self + 0x80u;
    }
    put(game, self + 0x8Cu, pointer);
}

// (self): when the delegate at self+0x74 (function at +0x74, object at +0x78) is set, tail-calls it with the object and
// self as a1.
GT_FUNCTION(0x08B0DF18u, invoke_second_callback, Void, (Game &game, Ptr<Object_08B0DF18> self)) {
    const u32 callback = self->second_callback;
    if (callback != 0u) call_address(game, callback, {self->second_callback_arg, self});
}

// (self): constructor of the 0xF4-byte object: vtable 0x08CD7C38 at +0, base initialiser 0x08B28D34 on +4, two
// 0x08C4C7E0 sub-objects at +0x3C and +0x5C (each given self as a1), the field defaults, 0x08B0CE58 on +0xA8, more
// defaults up to +0xF4.
GT_FUNCTION(0x08B0E0CCu, Class_08CD7C38_construct_2, Word, (Game &game, Ptr<Object_08B0DC34> self)) {
    GT_FRAME(0x10u);
    self->method_table = methods_08CD7C38;
    RecursiveLock_reset(game, address_of(self->recursive_lock));
    self->recursive_lock.node.f0 = 0u;
    self->recursive_lock.node.f4 = 0u;
    self->recursive_lock.node.f8.count = 0u;
    func_08C4C7E0(game, self + 0x3Cu, self);
    put(game, self + 0x48u, 0u);
    put(game, self + 0x4Cu, 0u);
    put(game, self + 0x50u, 0u);
    put(game, self + 0x54u, 0u);
    put(game, self + 0x58u, 0u);
    func_08C4C7E0(game, self + 0x5Cu, self);
    put(game, self + 0x7Cu, 4u);
    put(game, self + 0x94u, 5u);
    put8(game, self + 0x68u, 0u);
    put(game, self + 0x6Cu, 0u);
    put(game, self + 0x70u, 0u);
    put(game, self + 0x74u, 0u);
    put(game, self + 0x78u, 0u);
    put(game, self + 0x8Cu, 0u);
    put(game, self + 0x90u, 0u);
    put(game, self + 0x98u, 0u);
    put(game, self + 0x9Cu, 0u);
    put(game, self + 0xA0u, 0u);
    put(game, self + 0xA4u, 0u);
    const u32 result = reset_fields_and_records(game, self + 0xA8u);
    self->fF4 = 0u;
    put8(game, self + 0xE8u, 0u);
    put8(game, self + 0xE9u, 0u);
    put(game, self + 0xECu, 0u);
    put(game, self + 0xF0u, 0u);
    return result;
}

// (self): like 08B0DF18 for the delegate at self+0x6C (function at +0x6C, object at +0x70).
GT_FUNCTION(0x08B0E498u, invoke_first_callback, Void, (Game &game, Ptr<Object_08B0E498> self)) {
    const u32 callback = self->first_callback;
    if (callback != 0u) call_address(game, callback, {self->first_callback_arg, self});
}

// (self, other): 0x08B34888(self+4); when other's +0x58 is self, bumps self+0x108, runs 0x08B1FBAC on the list at
// self+0xF8 with other+0x5C, copies other's +0xEC into self when non-zero, runs 0x08B1FC48, and if the list is empty
// calls self's virtual +0x24 with the byte at +0x68 (cleared first, kept in a register). Then 0x08B34B24(self+4); when
// the byte was set tail-calls 0x08B0DEB0(self).
GT_FUNCTION(0x08B0E5B8u, detach_child, Void, (Game &game, Ptr<Object_08AC0248_1> self, Ptr<Object_08AC0248_1> other)) {
    GT_FRAME(0x20u);
    const Ptr<Object_08ACD404_1> sub = address_of(self->lock);
    const Ptr<Object_08C3C65C> list = address_of(self->child_list);
    const Ptr<Object_0886B5A4> flag_address = other + 0x5Cu;
    RecursiveLock_acquire(game, sub);
    u32 value = 0u;
    if (self == word(game, other + 0x58u)) {
        self->child_list.f10 += 1u;
        if (is_node_in_list(game, pointer_cast<Object_08B1FBAC>(list), flag_address) != 0u) {
            const u32 extra = word(game, other + 0xECu);
            if (extra != 0u) put(game, self + 0xECu, extra);
            remove_node(game, pointer_cast<Object_08B1FC48>(list), pointer_cast<Object_08B1FC48_1>(flag_address));
            if (list->f4 == 0u) {
                value = u8_at(game, self + 0x68u);
                put8(game, self + 0x68u, 0u);
                call_virtual(game, self, 0x24u, {self});
            }
        }
    }
    RecursiveLock_release(game, sub);
    if (value != 0u) { frame.close(); fire_and_clear_callbacks(game, self); }
}

// (self): sets self's vtable to 0x08CD7C68 and self+0xF8's to 0x08CD7C98, runs 0x08B1FD74(self+0xF8) and
// 0x08B0DDDC(self), then tail-calls 0x08B64654(self).
GT_FUNCTION(0x08B0E964u, Class_08CD7C68_destroy_and_free, Void, (Game &game, Ptr<Object_08B0E85C> self)) {
    {
        GT_FRAME(0x10u);
        self->method_table = methods_08CD7C68;
        self->fF8.method_table = methods_08CD7C98;
        func_08B1FD74(game, address_of(self->fF8));
        func_08B0DDDC(game, address_of(self->method_table));
    }
    operator_delete(game, self);
}

// (x, y, z): builds a 0x100-byte scratch object at the frame with 0x08B0E0CC, resolves an object with 0x08B0EA48(scratch, x);
// when non-null, 0x08B0DD50(object, y, z) gives the result, then its virtual +0xC(object, 1), virtual +0x10(object) and
// 0x08B0EA58(object) run. 0x08B0DDF0(scratch) closes the scratch; returns the result (0 when object is null).
GT_FUNCTION(0x08B0EB48u, call_on_resolved_object, Word, (Game &game, Ptr<s8> x, u32 y, u32 z)) {
    GT_FRAME(0x110u);
    Class_08CD7C38_construct_2(game, frame.at(0u));
    const Ptr<Object_08AC0248_1> object = func_08B0EA48(game, frame.at(0u), x);
    u32 result = 0u;
    if (object != 0u) {
        result = forward_to_member_virtual(game, object, y, z);
        call_virtual(game, object, 0xCu, {object, 1u});
        call_virtual(game, object, 0x10u, {object});
        func_08B0EA58(game, object);
    }
    Class_08CD7C38_destroy(game, frame.at(0u));
    return result;
}

// (x, flag): builds a 0x100-byte scratch object at the frame with 0x08B0E0CC, resolves an object with 0x08B0EA48(scratch, x);
// when non-null, stores 8 (flag low byte 0) or 9 at object+0x7C, runs 0x08B0DE3C(object), then reads object+0xA8 as the
// result around 0x08B0EA58(object). 0x08B0DDF0(scratch) closes the scratch; returns the result (0x15 when no object).
GT_FUNCTION(0x08B0F06Cu, run_request_eight_or_nine, Word, (Game &game, u32 x, u32 flag_word)) {
    const u32 flag = flag_word & 0xFFu;
    GT_FRAME(0x110u);
    Class_08CD7C38_construct_2(game, frame.at(0u));
    const Ptr<Object_08AC0248_1> object = func_08B0EA48(game, frame.at(0u), x);
    const u32 kind = flag == 0u ? 8u : 9u;
    u32 result = 0x15u;
    if (object != 0u) {
        put(game, object + 0x7Cu, kind);
        call_slots_8_and_10(game, object);
        result = word(game, object + 0xA8u);
        func_08B0EA58(game, object);
    }
    Class_08CD7C38_destroy(game, frame.at(0u));
    return result;
}

} // namespace gt::game
