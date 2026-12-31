// Structured rewrites of functions from 08B14E34 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/globals/08CD7.hpp"
#include "gt/globals/08CD9.hpp"
#include "gt/globals/08D51.hpp"
#include "gt/globals/08D61.hpp"
#include "gt/types/08AC.hpp"
#include "gt/types/08B1.hpp"
#include "gt/types/shared.hpp"
#include "gt/functions/08B0.hpp"
#include "gt/functions/08B1.hpp"
#include "gt/functions/08B2.hpp"
#include "gt/functions/08B3.hpp"
#include "gt/functions/08B7.hpp"
#include "gt/game/typed.hpp"
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {

using namespace structured;

// Rounds size up to 64 bytes and tail-calls the aligned allocator (0x08B2B4D8 when the flag byte is set, 0x08B35840 otherwise) for 64 bytes.
GT_FUNCTION(0x08B15490u, allocate_rounded_to_64, Word, (Game &game, u32 size_bytes, u32 allocator_flag)) {
    const u32 size = (size_bytes + 63u) & ~63u;
    const u32 allocator = (allocator_flag & 0xFFu) != 0u ? 0x08B2B4D8u : 0x08B35840u;
    return call_pointer(game, allocator, {64u, size}).v0;
}

// Runs 0x08B0CE58 and 0x08B15C84 on the frame temporary at sp, then 0x08B0EA48(frame, source). If a record comes back, it fills
// the temporary from the pair (a2), 0x08B0DE3C(record), copies the 0x3C bytes of record + 0xA8 into the object, and 0x08B0EA58(record).
// 0x08B159F4 runs on the temporary last; returns the object.
GT_FUNCTION(0x08B15CB8u, fetch_record_for_source, Void, (Game &game, Ptr<Object_08B15CB8> object, u32 source, Ptr<Object_08B15CB8_2> pair)) {
    GT_FRAME(0x150u);
    GT_LOCAL(Object_08B159BC, local_0, 0u);
    reset_fields_and_records(game, pointer_cast<Object_08B0CE58>(object));
    Class_08CD9088_construct(game, &local_0);
    const Ptr<Object_08AC0248_1> record = func_08B0EA48(game, address_of(local_0), source);
    if (record != 0u) {
        local_0.fF8.f28 = pair->f0;
        local_0.fF8.f2C = pair->f4;
        local_0.fF8.f14 = 1u;
        local_0.fF8.f30 = 0u;
        put(game, record + 0x7Cu, 0u);
        call_slots_8_and_10(game, record);
        u32 from = record + 0xA8u;
        Ptr<Object_08B15CB8> to = object;
        const u32 end = record + 0xD8u;
        do {
            to->f0 = word(game, from);
            to->f4 = word(game, from + 4u);
            to->f8 = word(game, from + 8u);
            to->fC = word(game, from + 0xCu);
            from += 0x10u;
            ++to;
        } while (from != end);
        to->f0 = word(game, from);
        to->f4 = word(game, from + 4u);
        to->f8 = word(game, from + 8u);
        func_08B0EA58(game, record);
    }
    Class_08CD9088_destroy(game, &local_0);
}

// Stores a record into target + 0xA8: when target + 0x7C is 1, 0x08B0CE58 builds it in the frame with words +0x10 = -1 and +0x14 = 0
// and the whole record is copied. Otherwise the provider's virtual +0xAC builds it at frame + 0x40 for (provider, target) and it is
// copied to the frame: a non-zero first word is stored alone, a zero one copies the whole record. Returns 1 when the whole record
// was stored, 0 when only the first word was.
GT_FUNCTION(0x08B16ECCu, store_result_record, Word, (Game &game, Ptr<Object_08B16ECC> provider, Ptr<Object_08B16ECC_1> target)) {
    GT_FRAME(0x90u);
    GT_LOCAL(Object_08B16ECC_from_copy_record, local_40, 0x40u);
    const auto copy_record = [&](Ptr<Object_08B16ECC_from_copy_record> from, Ptr<Object_08B16ECC_to_copy_record> to) {
        for (u32 i = 0u; i < 0x30u; i += 4u) put(game, to + i, word(game, from + i));
        to->f30 = from->f30;
        to->f34 = from->f34;
        to->f38 = from->f38;
    };
    if (target->kind == 1u) {
        reset_fields_and_records(game, frame.at(0u));
        put(game, frame.at(0x10u), 0xFFFFFFFFu);
        put(game, frame.at(0x14u), 0u);
        copy_record(frame.at(0u), address_of(target->result_record));
        return 1u;
    }
    const Ptr<Object_08B16ECC_vtable> vtable = provider->method_table;
    call_pointer(game, vtable->method, {address_of(local_40), provider, target});
    copy_record(&local_40, frame.at(0u));
    const u32 first = word(game, frame.at(0u));
    if (first != 0u) {
        target->result_record.f0 = first;
        return 0u;
    }
    copy_record(frame.at(0u), address_of(target->result_record));
    return 1u;
}

// Sets the object's vtable to 0x08CD91A0, initialises the six sub-objects at +0x18D4..+0x19B0 with 0x08B28BE0, then tail-calls
// 0x08B17FD8(object).
GT_FUNCTION(0x08B17118u, destroy_08cd91a0_subobjects, Word, (Game &game, Ptr<Object_08B17118> self)) {
    {
        GT_FRAME(0x10u);
        self->method_table = methods_08CD91A0;
        func_08B28BE0(game);
        func_08B28BE0(game);
        func_08B28BE0(game);
        func_08B28BE0(game);
        func_08B28BE0(game);
        func_08B28BE0(game);
    }
    return destroy_08cd9270_subobject(game, pointer_cast<Object_08B17F30>(self));
}

// Same as 0x08B17118: sets the vtable 0x08CD91A0, initialises the six sub-objects at +0x18D4..+0x19B0 with 0x08B28BE0, then
// tail-calls 0x08B17FD8(object).
GT_FUNCTION(0x08B17178u, Class_08CD91A0_destroy, Word, (Game &game, Ptr<Object_08B17118> self)) {
    {
        GT_FRAME(0x10u);
        self->method_table = methods_08CD91A0;
        func_08B28BE0(game);
        func_08B28BE0(game);
        func_08B28BE0(game);
        func_08B28BE0(game);
        func_08B28BE0(game);
        func_08B28BE0(game);
    }
    return destroy_08cd9270_subobject(game, pointer_cast<Object_08B17F30>(self));
}

// Locks 0x08D61100, stores 0x08D51100 at object + 0x10 and calls 0x08B181E0(object), then tail-calls the unlock 0x08B34B24.
GT_FUNCTION(0x08B17240u, set_field_and_run_locked, Void, (Game &game, Ptr<Object_08B17240> self)) {
    {
        GT_FRAME(0x10u);
        RecursiveLock_acquire(game, &g_recursive_lock);
        self->f10 = data_08D51100;
        inflate_file(game, self);
    }
    RecursiveLock_release(game, &g_recursive_lock);
}

// Installs the vtables 0x08CD91C8 at +0 and 0x08CD7C98 at +0xA0, calls 0x08B1FD74(self + 0xA0), then tail-calls 0x08B11918(self).
GT_FUNCTION(0x08B17CBCu, Class_08CD91C8_destroy, Void, (Game &game, Ptr<Object_08B179F0> self)) {
    {
        GT_FRAME(0x10u);
        self->method_table = methods_08CD91C8;
        self->fA0.method_table = methods_08CD7C98;
        func_08B1FD74(game, address_of(self->fA0));
    }
    destroy_base_object_and_members(game, pointer_cast<Object_08B11830>(self));
}

// Calls the virtual at vtable +0x1C (this, 0), hands the pair at this + 0x1860 + index * 8 (index at +0x1874) to 0x08B24D84(this, low, high),
// flips the index between 0 and 1, and tail-calls the virtual at vtable +0x18 (this).
GT_FUNCTION(0x08B180F4u, submit_pair_and_flip_index, Word, (Game &game, Ptr<Object_08B180F4> self)) {
    GT_FRAME(0x10u);
    const Ptr<Object_08B180F4_vtable> vtable = self->method_table;
    call_pointer(game, vtable->f1C, {self, 0u});
    const u32 record = self + self->record_index * 8u + 0x1860u;
    func_08B24D84(game, self, word(game, record + 4u), word(game, record + 8u));
    self->record_index = self->record_index ^ 1u;
    const Ptr<Object_08B180F4_vtable> vtable_after = self->method_table;
    frame.close();
    return call_address(game, vtable_after->f18, {self}).v0;
}

// Copies the pair source[0], source[4] and the byte source[8] to out; when the byte is set, tail-calls the virtual +0x18 of the
// object at source[0] with (object, source[4]); otherwise returns out.
GT_FUNCTION(0x08B18A58u, copy_handle_and_notify, Void, (Game &game, Ptr<Object_08B18A58> out, Ptr<Object_08B18A58> source)) {
    const Ptr<Object_08B18A58_object> object = source->target_object;
    const u32 second = source->f4;
    const u32 flag = source->f8;
    out->f8 = flag;
    out->target_object = object;
    out->f4 = second;
    if (flag == 0u) {
        return;
    }
    const Ptr<Object_08B18A58_vtable> vtable = object->method_table;
    call_address(game, vtable->method, {object, second});
}

// Returns the position after the first ':' in text (0x08B7C9E4(text, 0x3A)), or text itself when there is none.
GT_FUNCTION(0x08B18AE4u, skip_past_colon, Word, (Game &game, Ptr<u8> text)) {
    GT_FRAME(0x10u);
    const u32 found = find_last_char_3(game, text, 0x3Au);
    return found != 0u ? found + 1u : text.address;
}

// When a1 (the object) is non-null, tail-calls its virtual +0x1C with (object, word(a0 + 4)); otherwise returns with v0 untouched.
GT_FUNCTION(0x08B18BCCu, invoke_with_stored_value, Void, (Game &game, Ptr<Object_08B18BCC> holder, u32 object, u32 a2)) {
    if (object == 0u) return;
    call_slot(game, object, 0x1Cu, {object, holder->stored_value, a2});
}

} // namespace gt::game
