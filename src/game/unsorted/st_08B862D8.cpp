// Structured rewrites of functions from 08B862D8 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/globals/08CB7.hpp"
#include "gt/globals/08CB8.hpp"
#include "gt/globals/08CBA.hpp"
#include "gt/globals/08D74.hpp"
#include "gt/types/08A6.hpp"
#include "gt/types/08A7.hpp"
#include "gt/types/089A.hpp"
#include "gt/types/08A5.hpp"
#include "gt/types/08A8.hpp"
#include "gt/types/08B8.hpp"
#include "gt/types/shared.hpp"
#include "gt/functions/0896.hpp"
#include "gt/functions/08A5.hpp"
#include "gt/functions/08A6.hpp"
#include "gt/functions/08A7.hpp"
#include "gt/functions/08A9.hpp"
#include "gt/functions/08B6.hpp"
#include "gt/functions/08B7.hpp"
#include "gt/functions/08B8.hpp"
#include "gt/game/typed.hpp"
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {

using namespace structured;

// Destructor of an object (a0 = object): sets vtable 0x08CB7218, releases the string representation at +0x14 unless it is the
// shared empty one (0x08D74FD0), and frees the object with 0x08A780B0. Returns its answer in v0.
GT_FUNCTION(0x08B862D8u, hException_destroy, Word, (Game &game, Ptr<hException> object)) {
    GT_FRAME(0x20u);
    const u32 data = object->f14;
    const u32 representation = data - 0xCu;
    object->method_table = methods_of_hException;
    if (representation != &g_empty_string_sentinel) {
        const s32 remaining = signed_of(exchange_and_add(game, data - 4u, 0xFFFFFFFFu));
        if (remaining <= 0) String_free_block(game, representation);
    }
    return SlotObject_destroy(game, pointer_cast<Object_0881C378>(object));
}

// Runs 0x08A535A4(a0, &holder, a2, a3, t0) with a stack holder built by 0x08A69B3C and released by 0x08A69D68.
// Returns whatever the last call leaves in v0.
GT_FUNCTION(0x08B86BE8u, define_member_by_name, Void, (Game &game, Ptr<Object_0881B068> first, u32 text, u32 third, u32 fourth, u32 fifth)) {
    GT_FRAME(0x30u);
    GT_LOCAL(Object_08A69B3C, holder, 0u);
    Symbol_from_text(game, &holder, text);
    define_member(game, first, &holder.symbol, third, fourth, fifth);
    Symbol_release(game, &holder.symbol);
}

// Forwards the call to the object at self+0x14: its vtable method at +0x120 (checked with 0x08A5BB7C when null), tail call.
GT_FUNCTION(0x08B86D74u, stRecord_byte_count, Word, (Game &game, Ptr<Object_08A54104_1> self)) {
    GT_FRAME(0x10u);
    const Ptr<Object_08A56358_result> object = self->object_ref;
    if (object == 0u) gt_core_null_object_check(game);
    const u32 method = object->method_table->f120;
    frame.close();
    return call_pointer(game, method, {object}).v0;
}

// Tail call of the vtable method at +0xA0 of the object a0.
GT_FUNCTION(0x08B87544u, hMap_set_item, Word, (Game &game, Ptr<Object_08A80F84> object)) {
    const u32 method = object->method_table->fA0;
    low_word_before(game, object->method_table);
    return call_address(game, method, {object}).v0;
}

// Builds a 0x1C-byte record (0x08A5BC20, 0x08A98220) with table 0x08CB8CE8, stores a3 at +0x14 and t0 at +0x18, then
// passes it to 0x08A7C5C8(a0, &slot) with a shared pointer slot built by 0x08A5D414 and released by 0x08A5B9EC.
GT_FUNCTION(0x08B8782Cu, register_two_value_member, Word, (Game &game, Ptr<Object_08808D54> owner, u32 text, u32, u32 count, u32 extra)) {
    GT_FRAME(0x30u);
    GT_LOCAL(u32, local_0, 0u);
    GT_LOCAL(Object_08A69B3C, scratch, 8u);
    GT_LOCAL(Object_08A7C5C8_1, slot, 4u);
    Symbol_from_text(game, &scratch, text);
    const Ptr<Object_08B87684> object = allocate_memory(game, 0x1Cu, 4u);
    Class_08CD4730_construct(game, address_of(object->method_table), address_of(scratch));
    object->method_table = methods_08CB8CE8;
    object->callback = count;
    object->handler = extra;
    Symbol_release(game, &scratch.symbol);
    local_0 = object;
    func_08A5D414(game, &slot.value_holder, address_of(local_0));
    call_method_with_resolved_value(game, owner, &slot);
    return gt_core_holder_destroy(game, &slot.value_holder);
}

// Destructor of an object (a0 = object): stores vtable 0x08CBAF98, destroys the members at +0x34, +0x30, +0x2C, +0x28, +0x24,
// +0x20 and +0x14 with 0x08A5B9EC, then tail-calls 0x08A780B0(object).
GT_FUNCTION(0x08B88374u, mRootTransition_destroy, Word, (Game &game, Ptr<mRootTransition> object)) {
    {
        GT_FRAME(0x10u);
        object->method_table = methods_of_mRootTransition;
        for (const u32 offset : {0x34u, 0x30u, 0x2Cu, 0x28u, 0x24u, 0x20u, 0x14u}) {
            gt_core_holder_destroy(game, object + offset);
        }
    }
    return SlotObject_destroy(game, pointer_cast<Object_0881C378>(object));
}

// Allocates a 0x14-byte object (0x08B62344) and initializes it with 0x08B88CD4(object, a0+0xC, a0+0x18); returns the object.
GT_FUNCTION(0x08B88D14u, Class_08CBCD30_create_object_from_two_fields, Word, (Game &game, Ptr<Object_08B88BA0> self)) {
    GT_FRAME(0x10u);
    const u32 owner = self->owner;
    const u32 object = static_cast<u32>(operator_new(game, 0x14u));
    Class_08CBCD48_construct(game, object, owner, self->f18);
    return object;
}

// Appends the string a1 to the string a0 (byte strings stored with their length at data-0xC, capacity at data-8, reference
// count at data-4): nothing for an empty a1; reserves with 0x08B864EC when capacity is short or the string is shared; copies
// the bytes (in place for one, else 0x08B79A88), clears the count, stores the new length and the terminator. Returns a0.
GT_FUNCTION(0x08B89054u, append_byte_string_in_place, Void, (Game &game, Ptr<Object_08B89054> self, Ptr<Object_08B89054_1> other)) {
    GT_FRAME(0x20u);
    const u32 length = word(game, other->f0 - 0xCu);
    if (length != 0u) {
        Ptr<u8> source = other->f0;
        Ptr<u8> data = self->f0;
        const u32 old_length = word(game, data - 0xCu);
        const u32 capacity = word(game, data - 8u);
        const u32 total = length + old_length;
        bool reserve = capacity < total;
        if (!reserve && signed_of(word(game, data - 4u)) > 0) reserve = true;
        if (reserve) {
            reserve_byte_string_capacity(game, pointer_cast<u32>(self), total);
            source = other->f0;
            data = self->f0;
        }
        const u32 current = word(game, data - 0xCu);
        const Ptr<Object_0880D054_2> end = data + current;
        if (length == 1u) {
            end->buffer[0u] = *source;
        } else {
            gt_libc_memcpy(game, end, source, length);
        }
        const Ptr<u8> representation = self->f0;
        put(game, representation - 4u, 0u);
        put(game, representation - 0xCu, total);
        representation[total] = g_narrow_string_terminator;
    }
}

// Copies 32-byte elements from [a0, a1) to a2 (each through 0x0896418C, plus the word at +0x10) when a2 is non-null.
// Returns the advanced destination.
GT_FUNCTION(0x08B89238u, copy_vec4_elements_with_word, Void, (Game &game, Ptr<Object_08B89238> begin, u32 end, Ptr<Object_08B89238_2> destination)) {
    GT_FRAME(0x10u);
    for (Ptr<Object_08B89238> source = begin; source != end; ++source, ++destination) {
        if (destination != 0u) {
            copy_vec4_over_default_2(game, destination, source);
            destination->f10 = source->f10;
        }
    }
}

// Finds the first position in [first, last) where the needle [needle, needle_end) matches under predicate(position, needle)
// (t0, non-zero on match). A one-character needle is a plain scan; a longer one scans for the first character, then checks
// the rest and retries after that match. Returns the position found, or last.
GT_FUNCTION(0x08B8D5D8u, search_subsequence, Word, (Game &game, u32 first, u32 last, u32 needle, u32 needle_end, u32 predicate)) {
    GT_FRAME(0x40u);
    GT_LOCAL(u32, local_0, 0u);
    GT_LOCAL(u32, local_4, 4u);
    if (first == last || needle == needle_end) {
        return first;
    }
    if (needle_end == needle + 1u) {
        u32 position = first;
        while (call_pointer(game, predicate, {position, needle}).v0 == 0u) {
            ++position;
            if (position == last) break;
        }
        return position;
    }
    u32 candidate = first;
    for (;;) {
        // scan for the first character
        while (call_pointer(game, predicate, {candidate, needle}).v0 == 0u) {
            ++candidate;
            if (candidate == last) {
                return candidate;
            }
        }
        // the first character is tested again; a failure walks on
        for (;;) {
            if (call_pointer(game, predicate, {candidate, needle}).v0 != 0u) break;
            ++candidate;
            if (candidate == last) {
                return candidate;
            }
        }
        if (candidate == last) {
            return candidate;
        }
        const u32 after = candidate + 1u;
        if (after == last) {
            return last;
        }
        local_0 = after;
        const u32 stop = (needle_end - (needle + 1u)) + after - 1u;
        local_4 = stop;
        u32 position = after;
        u32 character = needle + 1u;
        bool matched = true;
        for (;;) {
            if (call_pointer(game, predicate, {position, character}).v0 == 0u) {
                matched = false;
                break;
            }
            if (position == local_4) break;
            ++position;
            ++character;
            if (position == last) {
                return last;
            }
        }
        if (!matched) {
            candidate = local_0;
            continue;
        }
        return candidate;
    }
}

} // namespace gt::game
