// Functions from 08880000 on, in address order.
#include "gt/globals/08C89.hpp"
#include "gt/globals/08CA0.hpp"
#include "gt/globals/08CBF.hpp"
#include "gt/globals/08CC1.hpp"
#include "gt/globals/08D75.hpp"
#include "gt/types/08AC.hpp"
#include "gt/types/08B4.hpp"
#include "gt/types/0886.hpp"
#include "gt/types/0887.hpp"
#include "gt/types/0888.hpp"
#include "gt/types/08BA.hpp"
#include "gt/types/shared.hpp"
#include "gt/functions/0886.hpp"
#include "gt/functions/0887.hpp"
#include "gt/functions/0888.hpp"
#include "gt/functions/0889.hpp"
#include "gt/functions/088F.hpp"
#include "gt/functions/08AC.hpp"
#include "gt/functions/08B3.hpp"
#include "gt/functions/08B4.hpp"
#include "gt/functions/08B6.hpp"
#include "gt/functions/08B7.hpp"
#include "gt/functions/08B8.hpp"
#include "gt/functions/08BA.hpp"
#include "gt/game/typed.hpp"

#include <bit>

namespace gt::game {

using namespace structured;

// a0 = the object (whose word at +0x74 is a resource), a1 / a2 = two arguments for the builders. Two probes refuse the
// call (their non-zero answer is returned). Otherwise a local holder is set up (0x08AC26D4), the word at self+0x38 is
// fetched and the tag of a2 selects a builder: MVAR walks it through 0x088852B4, SLOD / TWLM through the string
// helpers, ANIM sets bits 5..7 of a stack word and (when the fetched object is live) builds with it, and anything
// else builds nothing. Every temporary is destroyed (0x08AC26DC).
GT_FUNCTION(0x088800F4u, Class_08CC11C8_parse_mvar_slod_twlm_anim, Void, (Game &game, Ptr<Object_0887F704> self, u32 argument1, u32 argument2)) {
    GT_FRAME(0x80u);
    GT_LOCAL(u8, local_0, 0u);
    GT_LOCAL(Object_08AC28D0, local_4, 4u);
    GT_LOCAL(Object_08AC28D0, local_8, 8u);
    GT_LOCAL(Object_08AC2964_1, local_18, 0x18u);
    if (apply_setting_line(game, self->member_cell.f0 + 0x3Cu, argument1, argument2) != 0u) return;
    if (read_tagged_chunk(game, self->member_cell.f0 + 0x28u, argument1, argument2) != 0u) return;
    GT_LOCAL(Object_08AC26D4, holder, 0x14u);
    func_08AC26D4(game, &holder, 0u);
    const u32 fetched = get_child(game, pointer_cast<Object_0886A9A0>(self), 5u);
    const u32 live = find_object_in_tree_2(game, fetched);
    const u32 tag = func_08AC2690(game, argument2);
    if (tag == 0x4D564152u) {
        lookup_variable_stride_entry(game, address_of(local_4), argument2, 0u);
        read_value_or_default(game, &local_4, &local_18, 0u);
        func_08AC26DC(game);
        func_088852B4(game, self->member_cell.f0 + 4u, local_18.f0);
    } else if (tag > 0x4D564152u) {
        if (tag == 0x534C4F44u) {
            lookup_variable_stride_entry(game, frame.at(0xCu), argument2, 0u);
            store_value_with_fallback(game, frame.at(0xCu), &local_0, 0u);
            func_08AC26DC(game);
            lookup_variable_stride_entry(game, address_of(local_8), argument2, 1u);
            read_value_or_default(game, &local_8, &local_18, 0u);
            func_08AC26DC(game);
            const u32 has_value = local_0;
            const u32 stored = local_18.f0;
            const u32 argument = has_value != 0u ? stored : 0xFFFFFFFFu;
            set_optional_index(game, self->member_cell.f0 + 4u, argument);
        } else if (tag == 0x54574C4Du) {
            lookup_variable_stride_entry(game, frame.at(0x10u), argument2, 0u);
            store_value_with_fallback(game, frame.at(0x10u), &local_0, 1u);
            func_08AC26DC(game);
            func_08885288(game, self->member_cell.f0 + 4u, local_0);
        }
    } else if (tag == 0x414E494Du) {
        if (live != 0u) {
            GT_LOCAL(u32, object, 0x1Cu);
            object = (object & ~0xE0u) | 0x20u;
            func_0886F854(game);
            func_0886F894(game);
        }
    }
    func_08AC26DC(game);
}

// 08880330: object setup: vtable stores, a 0x78-byte sub-object at +0x70 and +0x74, one-time init of 0x08D75E10, then
// four 0886AAA4 registrations and a tail call into 0886AAA4 for the last one. The sub-object is read back from +0x74 before each.
GT_FUNCTION(0x08880330u, func_08880330, Void, (Game &game, Ptr<Object_0887F704> self, Ptr<u8> name, u32 index)) {
    u32 last_item;
    {
        GT_FRAME(0x20u);
        Class_08CBF710_construct_2(game, pointer_cast<Object_08854CAC>(self), name, index);
        self->method_table = pointer_cast<Object_08BA47E0>(methods_08CC11C8);
        self->secondary_method_table = methods_08CC1204;
        const Ptr<Object_0887F7C8_member> block = static_cast<u32>(operator_new(game, 0x78u));
        Class_08CC16E8_construct(game, address_of(block->source));
        Class_08CBF840_construct_2(game, block + 0x14u);
        Class_08CC16C0_construct_2(game, block + 0x28u);
        func_088710DC(game, block + 0x3Cu);
        Class_08CBF868_construct_2(game, block + 0x50u);
        Class_08CBF890_construct_2(game, address_of(block->f64));
        func_0886F8BC(game);
        self->member_cell.f0 = pointer_cast<Object_0887F704_member_cell_0>(block);
        const Ptr<s8> guard = &g_08D75E08;
        const Ptr<Object_08BA4900> shared = pointer_cast<Object_08BA4900>(&g_08D75E10);
        if (*guard == 0) {
            if (static_cast<u32>(cxa_guard_acquire(game, guard)) != 0u) {
                shared->method_table = methods_08CC1270;
                cxa_guard_release(game, pointer_cast<Object_08B64494>(guard));
            }
        }
        const Ptr<Object_0887F7C8_member> members = pointer_cast<Object_0887F7C8_member>(self->member_cell.f0);
        self->member_cell.member = pointer_cast<Object_0887F704_member>(shared);
        attach_child_by_kind(game, pointer_cast<Object_0886A9C0>(self), address_of(members->source));
        attach_child_by_kind(game, pointer_cast<Object_0886A9C0>(self), self->member_cell.f0 + 0x14u);
        attach_child_by_kind(game, pointer_cast<Object_0886A9C0>(self), self->member_cell.f0 + 0x28u);
        last_item = self->member_cell.f0 + 0x3Cu;
    }
    attach_child_by_kind(game, pointer_cast<Object_0886A9C0>(self), last_item);
}

// Class_08CC5AD0_query_member_if_present with other constants:
GT_FUNCTION(0x08880738u, call_if_member_present, Word, (Game &game, Ptr<Object_08880738> self)) {
    const u32 member = self->member;
    if (member == 0u) return 0u;
    return func_088FBBFC(game);
}

GT_FUNCTION(0x08880758u, func_08880758, Word, (Game &game, Ptr<Object_08880758> self)) {
    return call_if_member_present(game, self->member);
}

GT_FUNCTION(0x0888119Cu, func_0888119C, Word, (Game &game, Ptr<Object_0886AAA4_1> self, float x)) {
    return advance_task_start_state(game, self->target, self->source, x);
}

// initialize_member_block with other constants:
GT_FUNCTION(0x088811A8u, func_088811A8, Word, (Game &game, Ptr<Object_088811A8> self)) {
    self->f2C = 0u;
    self->f38 &= ~3u;
    self->f28 = 0u;
    self->method_table = methods_08CC13C0;
    for (const u32 offset : {0x0u, 0x4u, 0x8u, 0xCu, 0x10u, 0x14u, 0x18u, 0x30u, 0x34u}) put(game, self + offset, 0u);
    return methods_08CC13C0;
}

GT_FUNCTION(0x088811F8u, initialize_member_block, Void, (Game &game, Ptr<Object_088811F8> self)) {
    self->f2C = 0u;
    self->flags &= ~3u;
    self->f28 = 0u;
    self->method_table = methods_08CC13C0;
    for (const u32 offset : {0x0u, 0x4u, 0x8u, 0xCu, 0x10u, 0x14u, 0x18u, 0x30u, 0x34u}) put(game, self + offset, 0u);
}

// Constructor: vtable 0x08CC12A0u at +0; a member of 0x40u bytes from 0x08B62344, built by 0x088811F8u, at +0xCu.
// Its function-local static at 0x08D75E20u (guard byte 0x08D75E18u; first use: 0x08B6441C takes the guard, then vtable 0x08CC1378u and 0x08B64494 releases it)
// is stored at +0xCu+4. v0/v1 are 0x08D70000u unless a call left them.
GT_FUNCTION(0x08881248u, construct_member_and_static_handle, Void, (Game &game, Ptr<Object_08880468> self)) {
    GT_FRAME(0x10u);
    {
        func_0887E1E0(game, pointer_cast<Object_0887E1B0>(self));
    }
    self->method_table = methods_08CC12A0;
    const Ptr<Object_088811F8> member = static_cast<u32>(operator_new(game, 0x40u));
    initialize_member_block(game, member);
    self->listener_handle.f0 = member;
    const Ptr<Object_08881248_handle> handle = address_of(self->listener_handle);
    const Ptr<s8> guard = table_member_block_is_ready;
    const Ptr<u32> object = table_member_block_instance;
    const u32 flag = static_cast<u32>(*guard);
    if (flag == 0u) {
        const u32 acquired = static_cast<u32>(cxa_guard_acquire(game, guard));
        if (acquired != 0u) {
            *object = methods_08CC1378;
            cxa_guard_release(game, pointer_cast<Object_08B64494>(guard));
        }
    }
    handle->f4 = object;
}

// Drives `target` with the context object `context`. When flag bit 1 of the driven object is set, it is cleared (unless one of two
// checks says to stop). Then a scale is measured, a callback block is built on the stack for the device, and its counted objects are released.
GT_FUNCTION(0x088813A8u, submit_scaled_request_to_device, Void, (Game &game, Ptr<Object_088813A8> context, u32 target)) {
    GT_FRAME(0xC0u);
    const Ptr<Object_088813A8_object> object = context->fC;
    const u32 inner = context->inner;
    if ((object->flags & 2u) != 0u) {
        if (func_0886B120(game, inner) != 0u) return;
        if (func_0886BAEC(game, inner) != 0u) return;
        object->flags &= ~2u;
    }

    float scale = call_virtual(game, target, 0x1Cu, {target}).f0;
    scale = psp_mul(scale, get_value_unless_flagged(game, context->inner));
    const u32 device = context->fC->receiver;
    if (device == 0u) return;
    if (is_record_accepted(game, device) == 0u) return;

    // The callback block: func_08B8ED84 builds it at sp + 4 and the fields below overwrite what it left.
    for (u32 offset = 0x14u; offset <= 0x2Cu; offset += 4u) put(game, frame.at(offset), 0u);
    for (u32 offset = 0x58u; offset <= 0x80u; offset += 4u) put(game, frame.at(offset), 0u);
    func_08B8ED84(game, frame.at(0x04u));
    const Ptr<Object_088813A8_object> owner = context->fC;
    put(game, frame.at(0x30u), frame.at(0x14u));
    put(game, frame.at(0x34u), frame.at(0x58u));
    put(game, frame.at(0x38u), frame.at(0x04u));
    put_float(game, frame.at(0x4Cu), scale);
    for (u32 offset = 0x3Cu; offset <= 0x48u; offset += 4u) put(game, frame.at(offset), 0u);
    put(game, frame.at(0x50u), 0u);
    put8(game, frame.at(0x54u), 0u);
    put8(game, frame.at(0x55u), 0u);
    const u32 receiver = owner->receiver;
    call_virtual(game, receiver, 8u, {receiver, frame.at(0x30u), owner + 0x20u});

    release_block(game, word(game, frame.at(0x10u)));
    release_block(game, word(game, frame.at(0x08u)));
    destroy_shared_entry_range_2(game, word(game, frame.at(0x78u)), word(game, frame.at(0x7Cu)), frame.at(0x01u));
    const u32 second_list = word(game, frame.at(0x78u));
    if (second_list != 0u) gt_libc_free(game, second_list);
    release_block(game, word(game, frame.at(0x74u)));
    release_block(game, word(game, frame.at(0x6Cu)));
    release_block(game, word(game, frame.at(0x64u)));
    release_block(game, word(game, frame.at(0x5Cu)));
    release_block(game, word(game, frame.at(0x2Cu)));
    release_block(game, word(game, frame.at(0x24u)));
    destroy_shared_entry_range_2(game, word(game, frame.at(0x14u)), word(game, frame.at(0x18u)), frame.at(0x00u));
    const u32 first_list = word(game, frame.at(0x14u));
    if (first_list != 0u) gt_libc_free(game, first_list);
}

// 0x0888195C (a0 = needle): walks the 8-byte table at 0x08C898D0 (key at +8k, value at +4+8k), calling 0x08B7B8C4(needle)
// with each key; the matching entry's value comes back, or -1 when the table has none.
GT_FUNCTION(0x0888195Cu, lookup_table_value_by_name, Word, (Game &game, Ptr<u8> needle)) {
    GT_FRAME(0x10u);
    Ptr<u8> key = g_lookup_table_key;
    Ptr<Object_0888195C_pair_value> pair_value = &g_lookup_table_pair_value;
    while (key != 0u) {
        if (static_cast<u32>(libc_strcasecmp(game, needle, key)) == 0u) {
            return word(game, pair_value - 4u);
        }
        key = pair_value->key;
        ++pair_value;
    }
    return 0xFFFFFFFFu;
}

GT_FUNCTION(0x08881A4Cu, func_08881A4C, Void, (Game &)) {
}

GT_FUNCTION(0x08881A54u, func_08881A54, Word, (Game &)) {
    return 0u;
}

// func_XXXXXXXX (float_setter1): see float_setter1 (offset).
GT_FUNCTION(0x08881A5Cu, func_08881A5C, Void, (Game &game, Ptr<Object_0887E1B0> self, float value)) {
    const Ptr<Object_0888244C> pointer = pointer_cast<Object_0888244C>(self->f0.target);
    pointer->f16E8 = std::bit_cast<u32>(value);
}

// Class_08CC1460_replace_indexed_child(self, index, obj): c = self[0xC] (a table of words): the object c[index + 0x10] (word index * 4 + 0x40) gets its virtual slot 0x2C and the entry is cleared, v0 = c + 4 * index. Without obj that ends it (v0 = index < 2). Otherwise (index below 2) the entry becomes obj's slot 0x18 (obj); an empty entry ends it. Index 0: the entry e gets e's slot 8 (e, get_offset_table_value(6)), then the slot 0xC of the entry (e, 0x08CA052C, 0x8000FF00) and its slot 0x18 (e, 0x08BA5190);
// index 1 reads the entry self[0xC][0x44] instead: its slot 8 (e, get_offset_table_value(0xF)) and its slot 0x18 (e, 0x08BA5198). Then the entry's slot 0x14 (entry, self) and the tail call of its slot 0x28 (entry).
// Branches the compared cases do not take (checked against the asm by hand, branch targets and delay slots included): see the PR.
GT_FUNCTION(0x08881A68u, Class_08CC1460_replace_indexed_child, Word, (Game &game, Ptr<Object_08881A4C> self, u32 index, Ptr<Object_08881A68_2> obj)) {
    GT_FRAME(0x20u);
    const u32 offset = index << 2u;
    Ptr<Object_088737EC> table = self->first_table;
    u32 entry = word(game, table + offset + 0x40u);
    if (entry != 0u) {
        call_slot(game, entry, 0x2Cu, {entry});
        table = self->first_table;
        put(game, table + offset + 0x40u, 0u);
    }
    if (obj == 0u) {
        low_word_before(game, index < 2u ? 1u : 0u); return index < 2u ? 1u : 0u;  // the sltiu in the delay slot of the beqz
    }
    if (index < 2u) {
        const Ptr<Object_088737EC> target_table = self->first_table;  // read before the call (the jalr delay slot adds the offset)
        const u32 made = call_pointer(game, obj->method_table->f18, {obj}).v0;
        put(game, target_table + offset + 0x40u, made);
    }
    table = self->first_table;
    const u32 result = table + offset;
    if (word(game, table + offset + 0x40u) == 0u) return result;
    if (index == 0u) {
        const Ptr<Object_088853F0_1> e = table->container.f8[0u];
        const u32 handler = e->method_table->f8;
        const u32 made = get_offset_table_value(game, 6u);
        call_address(game, handler, {e, made});
        const Ptr<Object_088853F0_1> second = self->first_table->container.f8[0u];
        call_pointer(game, second->method_table->fC, {second, text_08CA052C, 0x8000FF00u});
        const Ptr<Object_088853F0_1> third = self->first_table->container.f8[0u];
        call_pointer(game, third->method_table->f18, {third, 0x08BA5190u});
    } else if (index == 1u) {
        const Ptr<Object_08AF7FF8_1> e = bits(table->container.fC);
        const Ptr<Object_088853F0_1> handler = e->header->base;
        const u32 made = get_offset_table_value(game, 0xFu);
        call_address(game, handler, {e, made});
        const Ptr<Object_08AF7FF8_1> second = bits(self->first_table->container.fC);
        call_pointer(game, word(game, second->header + 0x18u), {second, 0x08BA5198u});
    }
    const Ptr<Object_08881A68_current> current = word(game, self->first_table + offset + 0x40u);
    call_address(game, current->method_table->f14, {current, self});
    const Ptr<Object_08881A68_slots> slots = self->first_table + offset;
    const Ptr<Object_08881A68_last> last = slots->last;
    low_word_before(game, slots);
    return call_address(game, last->method_table->f28, {last}).v0;
}

// 0x08881CA4: v0 = 0; inner = [a0+0xC]; when [inner+0x16F0] < 0 return 0. Else obj = 0x0886B08C([a0+8]) and tail-call
// the slot at +0x34 of obj's vtable with (obj, [inner+0x16F0]).
GT_FUNCTION(0x08881CA4u, query_by_handle, Word, (Game &game, Ptr<Object_08881CA4> self)) {
    u32 obj;
    u32 target;
    u32 argument_value;
    {
        GT_FRAME(0x10u);
        const Ptr<Object_08881CA4_inner> inner = self->inner;
        if (static_cast<s32>(inner->status) < 0) return 0u;
        obj = func_0886B08C(game, self->handle);
        target = Ptr<Object_0886B08C_result>(obj)->f0->f34;
        argument_value = self->inner->status;
    }
    return call_pointer(game, target, {obj, argument_value}).v0;
}

GT_FUNCTION(0x08881D04u, func_08881D04, Void, (Game &game, Ptr<Object_0887E1B0> self, float value)) {
    const Ptr<Object_0888244C> inner = pointer_cast<Object_0888244C>(self->f0.target);
    inner->f16E4 = value;
}

// Sets bit 0 of the flags word.
GT_FUNCTION(0x08881D10u, func_08881D10, Word, (Game &game, Ptr<Object_08881D10> self, u32 enabled)) {
    const Ptr<Object_08881D10_owner> owner = self->owner;
    const u32 flags = (owner->flags & ~1u) | (enabled & 1u);
    owner->flags = flags;
    return flags;
}

GT_FUNCTION(0x08881D28u, func_08881D28, Void, (Game &game, Ptr<Object_08881D28> self, u32 enabled)) {
    const u32 value = self->fC;
    const u32 enabled_bit = enabled & 0xFFu;
    const u32 answer = ((word(game, value + 0x16ECu) & ~(1u << 1u)) | (((enabled_bit) & 1u) << 1u));
    put(game, value + 0x16ECu, answer);
}

GT_FUNCTION(0x08881D40u, set_entry_flag_byte, Void, (Game &game, Ptr<Object_0887E1B0> self, u32 index, u32 flag)) {
    const u32 value = flag & 0xFFu;
    if (index < 4u) {
        put8(game, self->f0.target + index * 184u + 0xDC4u, value);
        const Ptr<Object_0888244C> state = pointer_cast<Object_0888244C>(self->f0.target);
        const u32 flags = state->entry_flags | 0x20u;
        state->entry_flags = flags;
    }
}

// Sets or clears flag bit 7 of the owned object; when set, also resets two factors to 1.
GT_FUNCTION(0x08881DC4u, set_flag_and_reset_factors, Void, (Game &game, Ptr<Object_08881DC4> self, u32 enable_word)) {
    const u32 enable = enable_word & 0xFFu;
    Ptr<Object_08881DC4_again> target = self->target;
    target->flags &= ~0x80u;
    if (enable != 0u) {
        const Ptr<Object_08881DC4_again> again = self->target;
        again->flags |= 0x80u;
        self->target->fC6C = 1.0f;
        target = self->target;
        target->factor = 1.0f;
    }
}

// submit_source_if_ready(this, other): when is_handle_ready(this[3], this[2]) answers non-zero, the byte this[1][8] is set, e = get_child(this[1], 3) is non-null (the record at e + 0xC) with bit 3 of its word [1] set
// and other's virtual slot 0x24 answers a non-zero q: the tail call submit_source_with_optional_copy(this[3], q, bit 2 of record[1]). Every other path answers 0.
// Branches the routes do not take (checked against the asm by hand, reading the branch TARGETS): every early exit (is_handle_ready answering 0, the byte this[1][8] clear, no record from get_child, bit 3 clear, slot 0x24 answering 0), each an epilogue with v0 = 0. The compared cases all take the tail call.
GT_FUNCTION(0x08881F18u, submit_source_if_ready, Void, (Game &game, Ptr<Object_08881F18> self, Ptr<Object_08881F18_1> other)) {
    u32 query;
    u32 record_word;
    {
        GT_FRAME(0x10u);
        if (is_handle_ready(game, self->fC, self->handle) == 0u) return;
        const Ptr<Object_08881F18_target> target = self->target;
        const u32 flag = target->f20;
        if (flag == 0u) return;
        const Ptr<Object_08881F18_found> found = get_child(game, pointer_cast<Object_0886A9A0>(target), 3u);
        if (found == 0u) return;
        const Ptr<Object_08881F18_record> record = address_of(found->record);
        low_word_before(game, (record->flags >> 3) & 1u);
        const u32 answer = (record->flags >> 3) & 1u;
        if (answer == 0u) return;
        query = call_pointer(game, other->method_table->f24, {other}).v0;
        if (query == 0u) return;
        record_word = record->flags;
    }
    submit_source_with_optional_copy(game, self->fC, query, (record_word >> 2) & 1u);
}

// (state, context, holder): fills the holder's free 38-byte record at state+0x1710 with an id per name of the table at 0x08C8994C,
// then applies each non-negative id of the first record: entry 0 goes to 0x08B4E9D4(context), 1 and 2 set state+0x16E4, 2..5 set angles.
GT_FUNCTION(0x08882030u, apply_named_settings, Void, (Game &game, Ptr<Object_088737EC> state, Ptr<Object_088737EC> context, u32 holder)) {
    Frame frame(game, 0x40u);
    // The name walk below can run past the seven names into these slots (s0-s6, ra), so it reads the caller's registers.
    const Saved saved(game, frame, {{16u, 0x20u}, {17u, 0x24u}, {18u, 0x28u}, {19u, 0x2Cu}, {20u, 0x30u}, {21u, 0x34u}, {22u, 0x38u}, {31u, 0x3Cu}});
    if (holder == 0u) return;
    const u32 object = func_0886F8D4(game);
    if (object == 0u) return;

    u32 names[7];
    for (u32 i = 0u; i < 7u; ++i) names[i] = table_setting_names[i];
    for (u32 i = 0u; i < 7u; ++i) put(game, frame.at(i * 4u), names[i]);

    const u32 kind = func_0886F8DC(game);
    const Ptr<Object_08882030_ids> ids = state + 0x1710u + kind * 38u + 0xCu;
    if (ids->f0 == 0u) {
        const Ptr<Object_08882030_record> record = state + 0x1710u + func_0886F8DC(game) * 38u;
        if (record->fC.f0 == 0u) {
            record->fC.f0 = 1u;
            u32 lookup = 0u;  // the object's slot that turns a name into an id
            if (signed_of(call_virtual(game, object, 0x40u, {object}).v0) > 0) {
                lookup = 0x54u;
            } else if (signed_of(call_virtual(game, object, 0x44u, {object}).v0) > 0) {
                lookup = 0x60u;
            }
            if (lookup != 0u) {
                u32 out = record + 0xCu;
                for (u32 offset = 0u; offset != 0x48u; offset += 4u) {
                    const Ptr<s8> name = word(game, frame.at(offset));
                    if (name == 0u || *name == 0) break;
                    put16(game, out + 2u, call_virtual(game, object, lookup, {object, name}).v0);
                    out += 2u;
                }
            }
        }
    }

    for (u32 index = 0u; index < 7u; ++index) {
        const Ptr<s16> entry = address_of(ids->entries[index]);
        const s32 id = *entry;
        if (id < 0) continue;
        const u32 first = call_virtual(game, object, 0x94u, {object, static_cast<u32>(id)}).v0;
        const Ptr<Object_08882030_values> values = call_virtual(game, object, 0xC4u, {object, 0u, static_cast<u32>(*entry)}).v0;
        if (index >= 6u) continue;
        if (index == 0u) {
            func_08B4E9D4(game, context, first);
        } else if (index == 1u) {
            state->active_node = context->f28.f8[0u];
        } else {
            if (index == 2u) state->active_node = bits(values->active_node);
            const float radians_per_degree = float_of(0x3C8EFA35u);
            const u32 angles = state + index * 0x24u;
            state->f16E0 |= 8u;
            put_float(game, angles + 0x1018u, values->angle_degrees * radians_per_degree);
            const float second_angle = values->active_node;
            put(game, angles + 0x101Cu, 0u);
            put_float(game, angles + 0x1020u, second_angle * radians_per_degree);
        }
    }
}

// 0x088824F8 (a0 = object with a handler at +0xC, a1 = a block of four floats or 0): bit 0x10 of the handler's word 0x16E0 is set
// and the four floats go to the handler's 0xDA8 / 0xE60 / 0xF18 / 0xFD0; a null block clears the bit instead.
GT_FUNCTION(0x088824F8u, set_four_override_values, Word, (Game &game, Ptr<Object_088824F8> self, Ptr<Vector4> source)) {
    const Ptr<Object_088824F8_result> handler = self->handler;
    if (source == 0u) {
        const u32 flags = handler->flags;
        // `ins v0, zero, 4, 1`
        handler->flags = flags & ~0x10u;
        return flags & ~0x10u;
    }
    handler->flags |= 0x10u;
    self->handler->fDA8 = source->x;
    self->handler->fE60 = source->y;
    self->handler->fF18 = source->z;
    const float source_w = source->w;
    const Ptr<Object_088824F8_result> result = self->handler;
    ;  // v1 = the handler, as the third store's `lw v1, 0xC(a2)` leaves it
    self->handler->fFD0 = source_w;
    return result;
}

// 0x08882B20: looks a name (a2) up through a1's container (+0xC -> +0x4C), scans the found entry's list (+0x9C, count
// +0x98) for the first match (08B35FD8), then builds a 0x60-byte object with the matched entry's 3-float records
// copied into a vector, and wraps it in a 0x10-byte holder stored at a0+4. Any failure leaves a0's pair zeroed.
GT_FUNCTION(0x08882B20u, create_point_set_by_name, Void, (Game &game, Ptr<Object_08875418_1> out, Ptr<Object_08882B20_1> owner, Ptr<u8> name)) {
    GT_FRAME(0x70u);
    GT_LOCAL(Object_08BA5470_3, local_0, 0u);
    const auto zero = [&]() -> u32 {
        out->method_table = 0u;
        out->f4 = 0u;
        return out;
    };
    if (name == 0u || s8(*name) == 0) {
        (void)(zero());
        return;
    }
    const Ptr<Object_08882B20_container> container = owner->container;
    if (container->f4C == 0u) {
        (void)(zero());
        return;
    }
    const Ptr<Object_08882B20_lookup> lookup = func_0889DD64(game, container->f4C);
    if (lookup == 0u) {
        (void)(zero());
        return;
    }
    const u32 limit = lookup->limit;
    if (static_cast<s32>(limit) <= 0) {
        (void)(zero());
        return;
    }
    Ptr<u32> list = lookup->list;
    u32 index = 0u;
    Ptr<Object_08882B20_entry> entry = 0u;
    for (;;) {
        entry = *list;
        index += 1u;
        const u32 matched = gt_libc_strcmp(game, entry->name, name);
        ++list;
        if (matched == 0u) break;
        if (index == limit) {
            (void)(zero());
            return;
        }
    }
    const Ptr<Object_08882B20_container> source = owner->container;
    GT_LOCAL(Object_08B4B114_1, tmp, 0x10u);
    build_matrix4_from_quaternion_translation(game, address_of(source->quaternion), &tmp, float_at(game, source + 0x140u), float_at(game, source + 0x144u), float_at(game, source + 0x148u));
    const Ptr<Object_08BA5388> object = static_cast<u32>(operator_new(game, 0x60u));
    object->method_table = pointer_cast<Object_08BA53E8_table>(methods_08CC1488);
    const Ptr<Object_08BA51C0> vector = address_of(object->point_list);
    copy_matrix4_vfpu(game, object + 0x10u, address_of(tmp));
    object->point_list.begin = 0u;
    vector->end = 0u;
    vector->capacity = 0u;
    const u32 count = entry->count;
    const u32 wanted = (count << 1) + count;
    const Ptr<Object_08BA5240_1> end = vector->end;
    const Ptr<u8> begin = pointer_cast<u8>(object->point_list.begin);
    const u32 size = static_cast<u32>(static_cast<s32>(end - begin) >> 2);
    if (wanted < size) {
        erase_range(game, vector, begin + (wanted << 2), pointer_cast<u8>(end));
    } else {
        insert_n_words(game, vector, end, wanted - size, &local_0);
    }
    const u32 records = entry->count;
    out->method_table = object;
    if (static_cast<s32>(records) > 0) {
        u32 from = entry;
        u32 offset = 0u;
        u32 i = 0u;
        for (;;) {
            Ptr<u32> data = vector->begin;
            const float first_float = float_at(game, from + 0xCu);
            i += 1u;
            put_float(game, data + offset, first_float);
            data = vector->begin;
            put_float(game, offset + data + 0x4u, float_at(game, from + 0x10u));
            data = vector->begin;
            const float third = float_at(game, from + 0x14u);
            from += 0xCu;
            put_float(game, offset + data + 0x8u, third);
            if (!(static_cast<s32>(i) < static_cast<s32>(entry->count))) break;
            offset += 0xCu;
        }
        out->method_table = object;
    }
    const Ptr<Object_08BA53E8> holder = static_cast<u32>(operator_new(game, 0x10u));
    holder->f4 = 1u;
    holder->method_table = methods_08CC14A8;
    holder->f8 = 1u;
    holder->child = object;
    out->f4 = holder;
    ignore_variadic_arguments(game, out + 0x4u, object, object);
}

// 0x08882D4C: this->vtable = 0x08CC1460; 0x08882854(word(this + 0xC), word(this + 8)); member = word(this + 0x10); if member != 0:
// word(word(member))(member, word(this + 0xC)), then word(this + 0xC) = 0 and word(this + 0x10) = 0. Then this->vtable = 0x08CBF428.
GT_FUNCTION(0x08882D4Cu, release_block_handle_and_member, Word, (Game &game, Ptr<Object_0886FA90> self)) {
    GT_FRAME(0x10u);
    self->method_table = methods_08CC1460;
    release_block_and_handle(game, self->record_holder, self->content);
    const Ptr<Object_08870FBC_second_obj> member = self->second_obj;
    if (member != 0u) {
        call_pointer(game, *member->method_table, {member, self->record_holder});
        self->record_holder = 0u;
        self->second_obj = 0u;
    }
    self->method_table = methods_08CBF428;
    // The asm reloads v0 with the new vtable (lui/addiu) before the epilogue on both paths.
    return methods_08CBF428;
}

// ---------------------------------------------------------------------------------------------------
// 0x08883010 (a0 = object, a1 = out, key = a state selector or 0): 0x088818A0(key) yields the selector (negative
// returns 0). The object's member comes from the pointer at self+0xC: its word +0x4C through 0x0889DD64, then that
// answer's word +0x50. A ten-arm jump table (selectors 3..12) fills the string at frame+0 with a piece of the object
// or of that member (0x08BA5174), or with one of four pieces of the object's +0x130 block (0x0888233C). Then
// 0x08B4B114(object+0x130, out, object's 0x140/0x144/0x148 floats) produces the frame's x/y/z, selector 13 adds a
// transform through 0x08B4E734 / 0x08882E34, and 0x08B4E9D4(out, frame+0x10) applies the 4x4 matrix at frame+0x10
// (identity, its last column the x/y/z and 1.0). v0 = 1.
GT_FUNCTION(0x08883010u, get_named_point_transform, Word, (Game &game, Ptr<Object_0887E1B0> self, Ptr<Object_0887F37C_1> out, Ptr<u8> key)) {
    GT_FRAME(0x70u);
    GT_LOCAL(Vector3, local_0, 0u);
    u32 state = 0u;
    if (key != 0u) {
        state = find_string_index_in_table(game, key);
        if (signed_of(state) < 0) {
            return 0u;
        }
    }
    const Ptr<Object_0888244C> object = pointer_cast<Object_0888244C>(self->f0.target);
    Ptr<Object_08883010_member> member = 0u;
    const Ptr<Object_0889DD64> lookup = object->holder;
    if (lookup != 0u) {
        const Ptr<Object_08883010_found> found = func_0889DD64(game, lookup);
        if (found != 0u) member = found->member;
    }
    // The three words of D_08C89980 (zero in this image) land at frame + 0 / + 4 / + 8.
    bits(local_0.x) = g_named_point_x_bits;
    bits(local_0.y) = g_named_point_y_bits;
    bits(local_0.z) = g_named_point_z_bits;
    switch (state) {
    case 3u: (void)copy_vector3(game, &local_0, address_of(object->point_data.shapes[0u].f14)); break;
    case 4u: (void)copy_vector3(game, &local_0, address_of(object->point_data.shapes[2u].f14)); break;
    case 5u: (void)copy_vector3(game, &local_0, address_of(object->point_data.shapes[1u].f14)); break;
    case 6u: (void)copy_vector3(game, &local_0, address_of(object->point_data.shapes[3u].f14)); break;
    case 7u: (void)offset_position_by_rotated_half(game, &local_0, address_of(object->point_data), 0u, 1u); break;
    case 8u: (void)offset_position_by_rotated_half(game, &local_0, address_of(object->point_data), 2u, 1u); break;
    case 9u: (void)offset_position_by_rotated_half(game, &local_0, address_of(object->point_data), 1u, 0u); break;
    case 10u: (void)offset_position_by_rotated_half(game, &local_0, address_of(object->point_data), 3u, 0u); break;
    case 11u:
        if (member != 0u) (void)copy_vector3(game, &local_0, address_of(member->f34));
        break;
    case 12u:
        if (member != 0u) (void)copy_vector3(game, &local_0, address_of(member->fC4));
        break;
    default: break;
    }
    const Ptr<Vector3> position3 = object + 0x140u;
    build_matrix4_from_quaternion_translation(game, address_of(object->point_data), pointer_cast<Object_08B4B114_1>(out), position3->x, position3->y, position3->z);
    const float x = local_0.x;
    if (state == 13u) {
        copy_matrix4_vfpu(game, frame.at(0x10u), out);
        build_frame_from_plane(game, out, frame.at(0x10u), object + 0x164u);
    }
    const float y = local_0.y;
    const float z = local_0.z;
    put_float(game, frame.at(0x10u), 1.0f);
    put(game, frame.at(0x14u), 0u);
    put(game, frame.at(0x18u), 0u);
    put(game, frame.at(0x1Cu), 0u);
    put(game, frame.at(0x20u), 0u);
    put_float(game, frame.at(0x24u), 1.0f);
    put(game, frame.at(0x28u), 0u);
    put(game, frame.at(0x2Cu), 0u);
    put(game, frame.at(0x30u), 0u);
    put(game, frame.at(0x34u), 0u);
    put_float(game, frame.at(0x38u), 1.0f);
    put(game, frame.at(0x3Cu), 0u);
    put_float(game, frame.at(0x40u), x);
    put_float(game, frame.at(0x44u), y);
    put_float(game, frame.at(0x48u), z);
    put_float(game, frame.at(0x4Cu), 1.0f);
    func_08B4E9D4(game, out, frame.at(0x10u));
    return 1u;
}

// update_camera_record(self, other): re-aims the camera record c = self[0xC] (nothing, v0 = 0, when is_handle_ready(c, self[8]) answers 0 or the byte self[4][0x20] is 0). load_holder_by_kind(c, get_child(self[4], 5)); o = func_0886B080(self[8]) and the virtual slot 0x28 of o (o, c[0x16F0]) answering a non-zero n gives capture_values_from_source(c + 0x130, n, 1); apply_staged_values(c). A matrix m at sp + 0x60 is built from get_child(self[4], 4): copy_sixteen_words(m, func_088703AC(r)) when r is not 0, func_08B4E648(m) when it is; func_08B4E9D4(m, c). With (x, y, z) = c[0x140 .. 0x148] build_matrix4_from_quaternion_translation(c + 0x130, sp + 0xA0; f12 = x, f13 = y, f14 = z), build_frame_from_plane(sp + 0xE0, sp + 0xA0, c + 0x164), func_08B4E9D4(sp + 0xE0, m), build_plane_from_normal_point(sp + 0x30, sp + 0xE0) and the four floats at sp + 0x30 are copied to c + 0x164. sp[0x68] is clamped to -1.0f .. 1.0f; set_from_rotation_matrix(sp, m); the three floats c[0x140 ..] and sp[0x90 .. 0x9C] (sp[0x10 ..]) go through func_08B4BAF8(sp, sp + 0x20), add_vector4(sp + 0x20, sp + 0x20, sp + 0x10) and func_08B4B864(c + 0x130, sp), sp[0x20 .. 0x28] are written back to c[0x140 .. 0x148]. When c[0x4C] = e is not null: scaled_value = slot 0x1C of other (other) * get_value_unless_flagged(self[8]) goes to the record at sp + 0x30 (zero but sp[0x4C] = scaled_value) and the virtual slot 0xC of e (e, sp + 0x30, c + 0x54) runs.
// Branches the compared cases do not take (from `tools.decomp_gate coverage` of the fast gate, read against the asm by hand and by an independent read-only review, branch targets and delay slots included): `if (ctx.gpr[2] == 0u) return;`; `if (n != 0u) (void)call_set(rt, ctx, 0x0889F3A8u, {word(rt, self + 0xCu) + 0x130u, n, 1u});`; `if (r != 0u) {`; `else {`; `if (clamped_component < -1.0f) {`; `if (1.0f < clamped_component) put_float(rt, frame.at(0x68u), 1.0f);`; `if (e == 0u) return;`.
GT_FUNCTION(0x08883B7Cu, update_camera_record, Word, (Game &game, Ptr<Object_08883B7C> self, Ptr<Object_08883B7C_1> other)) {
    u32 result = 0u;
    GT_FRAME(0x150u);
    GT_LOCAL(Vector4, local_0, 0u);
    GT_LOCAL(Object_08B4BAB0_1, local_20, 0x20u);
    GT_LOCAL(Object_08B4B114_1, local_A0, 0xA0u);
    GT_LOCAL(Object_0887F37C_1, local_E0, 0xE0u);
    if ((result = is_handle_ready(game, self->fC, self->f8)) == 0u) return result;
    const u32 answer = self->f4->f20;
    result = answer;
    if (answer == 0u) return result;
    const u32 t = get_child(game, pointer_cast<Object_0886A9A0>(self->f4), 5u);
    load_holder_by_kind(game, pointer_cast<Object_088737EC>(self->fC), t);
    const Ptr<Object_08883B7C_o> o = func_0886B080(game, self->f8);
    const u32 slot = o->f0->f28;
    const Ptr<Object_0889DE44_2> n = call_pointer(game, slot, {o, self->fC->handle}).v0;
    if (n != 0u) (void)capture_values_from_source(game, address_of(self->fC->transform), n, 1u);
    apply_staged_values(game, self->fC);
    const u32 matrix = frame.at(0x60u);
    const u32 r = get_child(game, pointer_cast<Object_0886A9A0>(self->f4), 4u);
    if (r != 0u) {
        const Ptr<u32> converted = func_088703AC(game, r);
        copy_sixteen_words(game, matrix, converted);
    } else {
        func_08B4E648(game, matrix);
    }
    func_08B4E9D4(game, matrix, self->fC);
    Ptr<Object_088819D0> c = self->fC;
    build_matrix4_from_quaternion_translation(game, address_of(c->transform), &local_A0, float_at(game, c + 0x140u), float_at(game, c + 0x144u), float_at(game, c + 0x148u));
    build_frame_from_plane(game, &local_E0, address_of(local_A0), self->fC + 0x164u);
    func_08B4E9D4(game, address_of(local_E0), matrix);
    build_plane_from_normal_point(game, frame.at(0x30u), pointer_cast<Object_088822CC_1>(&local_E0));
    c = self->fC;
    for (u32 i = 0u; i != 4u; ++i) put(game, c + 0x164u + 4u * i, word(game, frame.at(0x30u + 4u * i)));
    float clamped_component = float_at(game, frame.at(0x68u));
    if (clamped_component < -1.0f) {
        clamped_component = -1.0f;
        put_float(game, frame.at(0x68u), -1.0f);
    }
    if (1.0f < clamped_component) put_float(game, frame.at(0x68u), 1.0f);
    set_from_rotation_matrix(game, pointer_cast<Object_0889FBA0>(&local_0), matrix);
    c = self->fC;
    bits(local_20.position.x) = word(game, c + 0x140u);
    bits(local_20.position.y) = word(game, c + 0x144u);
    put(game, frame.at(0x10u), word(game, frame.at(0x90u)));
    put(game, frame.at(0x14u), word(game, frame.at(0x94u)));
    bits(local_20.position.z) = word(game, c + 0x148u);
    put(game, frame.at(0x18u), word(game, frame.at(0x98u)));
    put(game, frame.at(0x1Cu), word(game, frame.at(0x9Cu)));
    bits(local_20.position.w) = 0u;
    func_08B4BAF8(game, &local_0, &local_20);
    add_vector4(game, &local_20.position.x, &local_20.position.x, frame.at(0x10u));
    func_08B4B864(game, self->fC + 0x130u, &local_0);
    put(game, self->fC + 0x140u, bits(local_20.position.x));
    put(game, self->fC + 0x144u, bits(local_20.position.y));
    put(game, self->fC + 0x148u, bits(local_20.position.z));
    const Ptr<Object_088819D0> answer_2 = self->fC;
    result = answer_2;
    const Ptr<Object_08881E10_holder> e = answer_2->holder;
    if (e == 0u) return result;
    const GuestResult scale = call_pointer(game, other->method_table->f1C, {other});
    float scaled_value = scale.f0;
    scaled_value = hot::psp_mul(scaled_value, get_value_unless_flagged(game, pointer_cast<Object_0886B0F8>(self->f8)));
    c = self->fC;
    put(game, frame.at(0x30u), 0u);
    put_float(game, frame.at(0x4Cu), scaled_value);
    put(game, frame.at(0x34u), 0u);
    put(game, frame.at(0x38u), 0u);
    put(game, frame.at(0x3Cu), 0u);
    put(game, frame.at(0x40u), 0u);
    put(game, frame.at(0x44u), 0u);
    put(game, frame.at(0x48u), 0u);
    put(game, frame.at(0x50u), 0u);
    put8(game, frame.at(0x54u), 0u);
    put8(game, frame.at(0x55u), 0u);
    const Ptr<Object_08881E10_holder> target = c->holder;
    return call_pointer(game, target->f0->fC, {target, frame.at(0x30u), c + 0x54u}).v0;
}

} // namespace gt::game
