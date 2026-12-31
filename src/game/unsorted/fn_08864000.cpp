// Functions from 08864000 on, in address order.
#include "gt/globals/08CBF.hpp"
#include "gt/globals/08CC5.hpp"
#include "gt/globals/08CD7.hpp"
#include "gt/globals/08CE2.hpp"
#include "gt/globals/08CFF.hpp"
#include "gt/globals/08D75.hpp"
#include "gt/types/08AF.hpp"
#include "gt/types/0885.hpp"
#include "gt/types/0886.hpp"
#include "gt/types/shared.hpp"
#include "gt/functions/0885.hpp"
#include "gt/functions/0886.hpp"
#include "gt/functions/0888.hpp"
#include "gt/functions/0889.hpp"
#include "gt/functions/088A.hpp"
#include "gt/functions/088C.hpp"
#include "gt/functions/088D.hpp"
#include "gt/functions/088E.hpp"
#include "gt/functions/088F.hpp"
#include "gt/functions/0890.hpp"
#include "gt/functions/08AB.hpp"
#include "gt/functions/08AC.hpp"
#include "gt/functions/08AF.hpp"
#include "gt/functions/08B2.hpp"
#include "gt/functions/08B3.hpp"
#include "gt/functions/08B4.hpp"
#include "gt/functions/08B6.hpp"
#include "gt/functions/08B7.hpp"
#include "gt/functions/08B8.hpp"
#include "gt/functions/08B9.hpp"
#include "gt/game/typed.hpp"
#include "gt/render/meshes.hpp"
#include "gt/render/video_memory.hpp"

#include <bit>

namespace gt::game {

using namespace structured;

GT_FUNCTION(0x088646E4u, split_buffers_and_assign_holder, Void, (Game &game, Ptr<Object_0885E498> self, u32 count, u32 height, u32 field_6c_value, u32 extra, u32 field_80)) {
    {
        GT_FRAME(0x10u);
        split_into_request_buffers(game, self->shared_objects, count, height, field_6c_value, extra, field_80);
    }
    const Ptr<Object_08863348> child = self->shared_objects;
    assign_holder_2(game, child->shared_object, address_of(child->request_buffers));
}

// Scales the two strides by a1 and tail calls.
GT_FUNCTION(0x08864718u, split_buffers_at_index, Void, (Game &game, Ptr<Object_08863348> self, u32 index)) {
    const u32 first = self->step_a;
    const u32 third = self->step_b;
    const u32 fourth = self->f80;
    const u32 second = self->f70;
    split_into_request_buffers(game, self, index, first * index, second, index * third, fourth);
}

GT_FUNCTION(0x08864A40u, reset_entry_members_and_assign_holder, Void, (Game &game, Ptr<Object_0885E4AC> self)) {
    {
        GT_FRAME(0x10u);
        reset_entry_members(game, self->state);
    }
    const Ptr<Object_0885F3C0> child = self->state;
    assign_holder_2(game, child->f5AC, address_of(child->holder));
}

// 0x08864A74 (a0 = object): a teardown — 0x088D9B1C on the word at +0x5AC of the object's first word with a1 = 1,
// then four calls on the object, then 0x0885F428 on it (a tail call).
GT_FUNCTION(0x08864A74u, tear_down_state, Void, (Game &game, Ptr<Object_0885E4AC> self)) {
    GT_FRAME(0x10u);
    process_reached_deadlines(game, self->state->f5AC, 1u);
    func_0885E4AC(game, self);
    reset_entry_members_and_assign_holder(game, self);
    reset_and_share_held_members(game, self);
    update_and_copy_four_fields(game, self);
    frame.close();
    func_0885F428(game, self);
}

GT_FUNCTION(0x088659D0u, carve_buffers_and_share_members, Void, (Game &game, Ptr<Object_0885E498> self, u32 count, u32 first_word, u32 second_word)) {
    {
        GT_FRAME(0x10u);
        carve_request_buffers(game, self->shared_objects, count, first_word, second_word);
    }
    const Ptr<Object_08863348> child = self->shared_objects;
    copy_shared_members(game, child->shared_object, address_of(child->shared_members));
}

// 08865DB8: allocates 0x46B0 bytes, runs the initialiser on the object, stores it at self, then fills the vtable slot
// once under the guard byte at 0x08D75228. Its own body: the last `lui $v0` leaves the high half of the slot address
// (0x08D70000), not 0x000A0000, and that value is v0 on the guard-already-set exit.
GT_FUNCTION(0x08865DB8u, Class_08CBF598_construct, Word, (Game &game, Ptr<Object_08865DB8> self)) {
    GT_FRAME(0x10u);
    const Ptr<s8> guard = &g_08D75228;
    const Ptr<u32> slot = &g_08D75260;
    const Ptr<Object_0885DD70> obj = static_cast<u32>(operator_new(game, 0x46B0u));
    construct_large_scheduler_object(game, obj);
    self->f0 = obj;
    u32 result = 0x08D70000u;
    if (*guard == 0) {
        const u32 answer = static_cast<u32>(cxa_guard_acquire(game, guard));
        result = answer;
        if (answer != 0u) {
            *slot = methods_08CBF598;
            result = static_cast<u32>(cxa_guard_release(game, pointer_cast<Object_08B64494>(guard)));
        }
    }
    self->slot = slot;
    return result;
}

// Class_08CBF5D8_construct_2 with other constants:
GT_FUNCTION(0x08865E54u, Class_08CBF5D8_construct, Void, (Game &game, Ptr<Object_08865E54> self)) {
    self->method_table = methods_08CBF5D8;
    self->f14 = 0xFFFFFFFFu;
    self->uses_state = 1u;
    self->f24 = 0u;
    for (const u32 offset : {4u, 8u, 12u, 16u}) put(game, self + offset, 0u);
    self->enabled = 1u;
    self->last_state_flags = 0u;
    self->state_value = 0u;
}

// Class_08CBF5D8_construct_2(this): vtable 0x08CBF5D8, +0x14 = -1, the bytes and words set to their start values.
GT_FUNCTION(0x08865E94u, Class_08CBF5D8_construct_2, Void, (Game &game, Ptr<Object_08865E54> self)) {
    self->method_table = methods_08CBF5D8;
    self->f14 = 0xFFFFFFFFu;
    self->uses_state = 1u;
    self->f24 = 0u;
    for (const u32 offset : {4u, 8u, 12u, 16u}) put(game, self + offset, 0u);
    self->enabled = 1u;
    self->last_state_flags = 0u;
    self->state_value = 0u;
}

GT_FUNCTION(0x08865ED4u, func_08865ED4, Word, (Game &game, Ptr<Object_08865E54> self)) {
    self->method_table = methods_08CBF5D8;
    return methods_08CBF5D8;
}

GT_FUNCTION(0x08865EE4u, Class_08CBF5D8_destroy, Word, (Game &game, Ptr<Object_08865E54> self)) {
    self->method_table = methods_08CBF5D8;
    return methods_08CBF5D8;
}

GT_FUNCTION(0x08865EF4u, Class_08CBF5D8_destroy_and_free, Void, (Game &game, Ptr<Object_08865E54> self)) {
    self->method_table = methods_08CBF5D8;
    operator_delete(game, self);
}

GT_FUNCTION(0x08865F30u, func_08865F30, Void, (Game &game, Ptr<Object_08865F30> self)) {
    self->f4 = 0u;
    self->f10 = 0u;
    self->f8 = 0u;
    self->fC = 0u;
}

GT_FUNCTION(0x08865F44u, func_08865F44, Word, (Game &game, Ptr<Object_08865F44> self)) {
    return self->is_available;
}

GT_FUNCTION(0x08865F4Cu, func_08865F4C, Void, (Game &game, Ptr<Object_08865F44> self)) {
    self->is_available = 0u;
}

GT_FUNCTION(0x08865F54u, func_08865F54, Void, (Game &game, Ptr<Object_08865F54> self)) {
    self->f18 = 1u;
}

GT_FUNCTION(0x08865F60u, func_08865F60, Word, (Game &game, Ptr<Object_08865F60> self)) {
    return self->f19;
}

GT_FUNCTION(0x08865F68u, func_08865F68, Void, (Game &game, Ptr<Object_08865F68> self)) {
    self->f19 = 0u;
}

GT_FUNCTION(0x08865F70u, func_08865F70, Void, (Game &game, Ptr<Object_08865F70> self)) {
    self->f19 = 1u;
}

// get_total_buffer_size() -> func_088666E8() + func_088A57FC() + 2 x func_088975C8(): a buffer size.
GT_FUNCTION(0x08866174u, get_total_buffer_size, Word, (Game &game)) {
    GT_FRAME(0x10u);
    const u32 a = func_088666E8(game);
    const u32 b = func_088A57FC(game);
    const u32 c = func_088975C8(game);
    return a + b + (c << 1);
}

// 0x088662A8 (a0 = object, a1, a2 = arguments): builds a value object at sp through create_car_parameter / func_088A6AB4, runs
// copy_record_out twice on it under the lock 0x08CE2DCC, destroys the temporaries and returns release_info_and_object's v0.
GT_FUNCTION(0x088662A8u, serialize_record_with_car_parameter, Word, (Game &game, Ptr<u8> self, u32 a1in, Ptr<Object_088661B8_2> a2in)) {
    GT_FRAME(0x60u);
    GT_LOCAL(Object_0881AFA0_1, sp, 0u);
    GT_LOCAL(Object_08866510_4, driver_parameter, 8u);
    gt_libc_memset(game, self, 0u, a1in);
    gt_libc_page_heap_heap_lock(game, &g_car_parameter_record_mutex);
    func_088666E8(game);
    const Ptr<u8> obj = serialize_record_2(game, a2in, pointer_cast<Object_08866830_1>(self));
    create_car_parameter(game, &sp, 0u);
    const Ptr<Object_088975D0_1> answer = func_088A6AB4(game, pointer_cast<Object_088661B8_3>(&sp), obj);
    Ptr<Object_088975D0_1> cursor = answer;
    Class_08CC1FF0_construct(game, &driver_parameter);
    CarDriverParameter_set_type(game, address_of(driver_parameter), 0xFFFFFFFFu);
    for (int n = 2; n > 0; --n) cursor = copy_record_out(game, pointer_cast<Object_088975D0>(&driver_parameter), cursor);
    gt_libc_page_heap_heap_unlock(game, &g_car_parameter_record_mutex);
    release_held_object_2(game, &driver_parameter);
    return release_info_and_object(game, &sp);
}

GT_FUNCTION(0x08866380u, func_08866380, Void, (Game &game, Ptr<u32> self)) {
    *self = 0u;
}

// func_08866388(this): +0x0 = 0. func_08865F70 / func_08865F54(this): the byte +0x19 / +0x18 = 1.
GT_FUNCTION(0x08866388u, func_08866388, Void, (Game &game, Ptr<u32> destination)) {
    *destination = 0u;
}

GT_FUNCTION(0x08866390u, func_08866390, Void, (Game &)) {
}

GT_FUNCTION(0x08866398u, func_08866398, Void, (Game &)) {
}

// allocate_buffer_and_reset_indices(this): get_total_buffer_size(this) -> n; +0x0 = allocate_with_retry(n << 6); the 64 words from +0x4 = -1.
GT_FUNCTION(0x088663A0u, allocate_buffer_and_reset_indices, Void, (Game &game, Ptr<Object_088663A0> self)) {
    GT_FRAME(0x10u);
    const u32 n = get_total_buffer_size(game);
    self->buffer = allocate_with_retry(game, n << 6);
    for (u32 k = 0u; k < 64u; ++k) self->indices[k] = 0xFFFFFFFFu;
}

GT_FUNCTION(0x088663ECu, free_buffer_and_clear_slots, Void, (Game &game, Ptr<Object_088663EC> self)) {
    GT_FRAME(0x10u);
    gt_libc_free(game, self->buffer[0u]);
    self->buffer[0u] = 0u;
    for (u32 slot = 1u; slot <= 0x40u; ++slot) self->buffer[slot] = 0xFFFFFFFFu;
}

// claim_buffer_slot(this, n) -> for n < 64 with the base +0x0 set: slot n (+0x4 + 4 n) = n, and the result is
// base + n x get_total_buffer_size(); else 0.
GT_FUNCTION(0x08866434u, claim_buffer_slot, Word, (Game &game, Ptr<Object_08866434> self, u32 n)) {
    const u32 base = self->base;
    if (base == 0u || n >= 64u) return 0u;
    self->slots[n] = n;
    GT_FRAME(0x10u);
    const u32 size = get_total_buffer_size(game);
    return base + n * size;
}

// set_name_2(this, const char *name): the 17-byte name field +0x22 cleared, then up to 16 characters of
// name copied in (libc_strncpy).
GT_FUNCTION(0x08866654u, set_name_2, Void, (Game &game, Ptr<Object_08866654> request, Ptr<u8> name)) {
    const Ptr<u8> field = address_of(request->name);
    {
        GT_FRAME(0x10u);
        (void)gt_libc_memset(game, field, 0u, 17u);
    }
    if (name == 0u) return;
    libc_strncpy(game, field, name, 16u);
}

// set_four_char_code(this, n): clears the four bytes +0x1C..+0x1F, then with n, libc_strncpy(this + 0x1C, n, 4)
// (tail call).
GT_FUNCTION(0x088666B4u, set_four_char_code, Void, (Game &game, Ptr<Object_088666B4> self, Ptr<u8> src)) {
    for (u32 k = 0u; k < 4u; ++k) self->four_char_code[k] = 0u;
    if (src == 0u) return;
    libc_strncpy(game, address_of(self->four_char_code[0u]), src, 4u);
}

GT_FUNCTION(0x088666E8u, func_088666E8, Word, (Game &)) {
    return 48u;
}

// 0x088666F0: copies the record at a1 into a0: words and bytes field by field, a 16-byte block from +0x18 to +0x22 after gt_libc_memset
// clears +0x22..+0x32, +0x1C..+0x1F from the word at +0x28, gt_libc_memset on +0x20 (fill -1, 2 bytes), then the bytes +0x2C and +0x2D
// go to +0x20 and +0x21. Returns a1 + 0x30 (v0), with v1 the byte at +0x2C.
GT_FUNCTION(0x088666F0u, deserialize_record, Word, (Game &game, Ptr<Object_08866510_2> dst, Ptr<Object_08866510> src)) {
    GT_FRAME(0x20u);
    dst->f0 = word(game, src);
    dst->f4 = src->f4;
    for (u32 i = 0; i < 4u; ++i) dst->f8[i] = src->f8[i];
    const u32 high = src->high;
    const u32 low = src->low;
    dst->high = high;
    dst->low = low;
    dst->f18 = src->f14;
    gt_libc_memset(game, address_of(dst->f22[0u]), 0u, 0x11u);
    u8 block[16];
    for (u32 i = 0; i < 16u; ++i) block[i] = src->f18[i];
    for (u32 i = 0; i < 16u; ++i) dst->f22[i] = block[i];
    for (u32 i = 0; i < 4u; ++i) put8(game, dst + 0x1Cu + i, 0u);
    dst->f1C = src->f28;
    gt_libc_memset(game, address_of(dst->f20), 0xFFFFFFFFu, 2u);
    const u32 byte2C = src->f2C;
    dst->f20 = byte2C;
    dst->f21 = src->f2D;
    return src + 0x30u;
}

// Copies the record at a0 to a1: words at +0x0, +0x4, +0x10, +0x14, +0x18 (to +0x0, +0x4, +0xC, +0x10, +0x14), bytes at +0x8..+0xB,
// the 16 bytes at +0x22 to +0x18, the word at +0x1C to +0x28, and the bytes at +0x20, +0x21 to +0x2C, +0x2D. v0 = a1 + 0x30, v1 = byte +0x21.
GT_FUNCTION(0x08866830u, serialize_record_2, Word, (Game &game, Ptr<Object_088661B8_2> src, Ptr<Object_08866830_1> dst)) {
    dst->f0 = src->f0;
    dst->f4 = src->f4;
    for (u32 i = 8u; i <= 0xBu; ++i) put8(game, dst + i, u8_at(game, src + i));
    const u32 w10 = src->f10;
    const u32 w14 = src->f14;
    dst->fC = w10;
    dst->f10 = w14;
    dst->f14 = src->f18;
    u8 block[16];
    for (u32 i = 0; i < 16u; ++i) block[i] = src->block[i];
    for (u32 i = 0; i < 16u; ++i) dst->block[i] = block[i];
    dst->f28 = src->f1C;
    dst->f2C = src->f20;
    const u32 flag_byte = static_cast<u32>(src->f21);
    dst->f2D = flag_byte;
    return dst + 0x30u;
}

GT_FUNCTION(0x088668F0u, func_088668F0, Word, (Game &)) {
    return 0u;
}

GT_FUNCTION(0x088668F8u, func_088668F8, Void, (Game &)) {
}

GT_FUNCTION(0x08866900u, func_08866900, Void, (Game &)) {
}

GT_FUNCTION(0x08866908u, func_08866908, Void, (Game &)) {
}

GT_FUNCTION(0x08866910u, func_08866910, Void, (Game &)) {
}

// func_08866918(): nothing.
GT_FUNCTION(0x08866918u, func_08866918, Void, (Game &)) {
}

// Class_08CBF5E8_update_nodes_and_age_meshes(this): call_other_method_on_all_nodes(this + 0x4584), then render::age_mesh_copies(1).
GT_FUNCTION(0x08866920u, Class_08CBF5E8_update_nodes_and_age_meshes, Word, (Game &game, Ptr<Object_0885DD70> self)) {
    {
        GT_FRAME(0x10u);
        (void)call_other_method_on_all_nodes(game, address_of(self->node_list));
    }
    return render::age_mesh_copies(game, 1u);
}

GT_FUNCTION(0x08866940u, func_08866940, Void, (Game &)) {
}

GT_FUNCTION(0x08866948u, func_08866948, Void, (Game &)) {
}

GT_FUNCTION(0x08866950u, func_08866950, Void, (Game &)) {
}

GT_FUNCTION(0x08866958u, func_08866958, Void, (Game &)) {
}

GT_FUNCTION(0x08866960u, func_08866960, Word, (Game &)) {
    return 0u;
}

GT_FUNCTION(0x08866968u, func_08866968, Void, (Game &)) {
}

GT_FUNCTION(0x08866970u, func_08866970, Word, (Game &game, Ptr<Object_08866970> self)) {
    return self->f3FCC;
}

GT_FUNCTION(0x08866978u, func_08866978, Void, (Game &game, Ptr<Object_08866978> self, u32 value)) {
    self->f3FCC = value;
}

GT_FUNCTION(0x088669D4u, func_088669D4, Word, (Game &)) {
    return 0u;
}

// 0x088669DC: v0 = func_088669D4(the word at +0).
GT_FUNCTION(0x088669DCu, forward_without_held_object, Word, (Game &game, u32)) {
    GT_FRAME(0x10u);
    return func_088669D4(game);
}

GT_FUNCTION(0x08866A9Cu, func_08866A9C, Word, (Game &game, Ptr<Object_08866A9C> self)) {
    const Ptr<Object_08866A9C_answer> answer = self->answer;
    const u32 value = answer->f5AC;
    return value != 0u ? answer + 0x45D4u : 0u;
}

// 0x08866AB0 (a0, a1, key): first = 0x08866A9C(a0, a1, key); 0 returns 0. second = slot 0x1C of first's vtable (first, key);
// 0 returns 0. Then slot 0x10 of second's vtable (second, a1); v0 = 1.
GT_FUNCTION(0x08866AB0u, find_by_key_and_apply, Word, (Game &game, Ptr<Object_08866A9C> self, u32 a1, u32 key)) {
    GT_FRAME(0x10u);
    const Ptr<Object_08866A9C_result> first = func_08866A9C(game, self);
    if (first == 0u) {
        low_word_before(game, 0u); return 0u;
    }
    const u32 second = call_pointer(game, first->method_table->f1C, {first, key}).v0;
    if (second == 0u) {
        low_word_before(game, 0u); return 0u;
    }
    call_slot(game, second, 0x10u, {second, a1});
    return 1u;
}

// 0x08866B24: v0 = func_08866960(the word at +0).
GT_FUNCTION(0x08866B24u, is_race_paused, Word, (Game &game, u32)) {
    GT_FRAME(0x10u);
    return func_08866960(game);
}

// Address 0x1C into the nested object, 0 without one.
GT_FUNCTION(0x08866CB0u, get_nested_member_address, Word, (Game &game, Ptr<Object_08866CB0> self)) {
    Ptr<Object_08866CB0_object> object = self->f0->f5AC;
    u32 result = 0u;
    if (object != 0u) result = object->f5C8 + 0x1Cu;
    return result;
}

// 0x08866DF8 (a0 = the object, f12 = the scale; v0 from the last call, unchanged without the +0x5AC child): the child's record (+0x5C8, holding an object at +0x1C and a name area at +0x1C
// of itself) is shown: unless the child's byte +0x5B7 is set the area is registered first (0x088FBB70 / 0x08867DE8). A parameter block on the frame (the three tables
// at +0x44A0 / +0x44DC / +0x44BC, the 0x088FC1B4 value, zeros and the scale at +0x24) is put through 0x08889D90 / 0x08889E74; with a pending request word +0x3F98 (none: end) its
// owner +0x3F9C (when set) gets 0x0890FDA4 with the scale. The record's object is asked virtual +8 (the area): when it holds, virtual +0xC (area, 0, 0) gives a second object whose
// virtual +8 decides whether its virtual +0xC(0) result (else 0) goes as the last argument of 0x0888A058(list, frame, 0x45D4 area, result).
GT_FUNCTION(0x08866DF8u, update_race_record_view, Void, (Game &game, Ptr<Object_0885DD70> object, float scale)) {
    GT_FRAME(0x60u);
    GT_LOCAL(u32[2], local_0, 0u);
    const Ptr<Object_08865F04_2> child = object->f5AC;
    if (child == 0u) return;
    const Ptr<Object_0888E77C_2> record = child->observer;
    const Ptr<Object_08867D0C_1> area = address_of(object->area);
    const Ptr<Object_088FBB70> source = address_of(object->player);
    const Ptr<Object_08867DE8_2> name = address_of(record->name);
    if (child->second_busy_flag == 0u) {
        const u32 value = get_member_of_flagged_object(game, source);
        build_race_session_data(game, object, pointer_cast<u32>(area), name, value);
    }
    const Ptr<Object_08889BB4> list = address_of(object->node_list);
    const u32 level = get_accepted_record_member(game, pointer_cast<Object_088FC1B4>(source));
    const u32 block = frame.at(8u);
    put(game, frame.at(0x14u), level);
    put(game, frame.at(8u), object + 0x44A0u);
    put(game, frame.at(0xCu), object + 0x44DCu);
    put(game, frame.at(0x10u), object + 0x44BCu);
    put(game, frame.at(0x18u), 0u);
    put(game, frame.at(0x1Cu), 0u);
    put(game, frame.at(0x20u), 0u);
    put_float(game, frame.at(0x24u), scale);
    put(game, frame.at(0x28u), 0u);
    put8(game, frame.at(0x2Cu), 0u);
    put8(game, frame.at(0x2Du), 0u);
    bind_member_slot_twenty(game, list, block, area);
    bind_member_slot_twenty_eight(game, list, block, area);
    Ptr<Object_0890F664_1> request = object->request;
    if (request == 0u) return;
    const Ptr<Object_0890F90C> owner = object->f3F9C;
    if (owner != 0u) {
        update_targets_from_list(game, owner, request, area, name, scale);
        request = object->request;
    }
    local_0[0] = request;
    local_0[1] = name;
    u32 last = 0u;
    const Ptr<Object_08866DF8_holder> holder = pointer_cast<Object_08866DF8_holder>(record->name.holder);
    if (call_pointer(game, holder->callback, {name}).v0 != 0u) {
        const Ptr<Object_08866DF8_second> second = call_pointer(game, word(game, record->name.holder + 0xCu), {name, 0u, 0u}).v0;
        if (second != 0u) {
            if (call_pointer(game, second->method_table->f8, {second}).v0 != 0u) {
                last = call_pointer(game, second->method_table->fC, {second, 0u}).v0;
            }
        }
    }
    build_request_for_each_node(game, list, address_of(local_0[0]), area, last);
}

// Class_08CBF5E8_update_race_screen(this, float dt): one frame of the race screen — the race (+0x5AC) steps (set_second_busy_flag), the
// frame step (1/60 unless paused or func_08866960 holds; doubled at a 222 MHz CPU clock, which
// func_08B2DC70 = scePowerGetCpuClockFrequencyInt reports) goes to the global 0x08CFFAAC and the race input
// (refresh_session_entry_slots, run_race_frame), then the screen updates (update_sorted_entry_list, +0x90's virtuals +0x30 / +0x14,
// update_race_action_state, update_race_record_view) and the fade +0x3FC4 moves by dt (direction +0x3FB9) within 0..1, passed to
// +0x3F98 (func_08AB86B8).
GT_FUNCTION(0x08866FBCu, Class_08CBF5E8_update_race_screen, Void, (Game &game, Ptr<Object_0885DD70> self, float dt)) {
    GT_FRAME(0x50u);
    (void)set_second_busy_flag(game, self->f5AC, 0u);
    float step = 0.0f;
    if (self->f5AC->first_busy_flag == 0u)
        step = func_08866960(game) != 0u ? 0.0f : std::bit_cast<float>(0x3C88AB86u);
    const bool slow = func_08B2DC70(game) == 222u;
    const u32 factor = slow ? 2u : 1u;
    const u32 input = frame.at(0u);
    put(game, g_global_manager + 24u, factor);
    put_float(game, input, hot::psp_mul(step, slow ? 2.0f : 1.0f));
    put(game, input + 12u, factor);
    put(game, input + 4u, 0u);
    put(game, input + 8u, 0u);
    put8(game, input + 16u, 0u);
    (void)refresh_session_entry_slots(game, self);
    (void)run_race_frame(game, self->f5AC, input);
    (void)update_sorted_entry_list(game, self);
    const Ptr<Object_08866FBC_again> view = self->view;
    put(game, frame.at(24u), frame.at(0u));
    put(game, frame.at(20u), self->request);
    put(game, frame.at(28u), 0u);
    (void)call_slot(game, view, 48u, {view, frame.at(20u), view});
    const Ptr<Object_08866FBC_again> again = self->view;
    (void)call_pointer(game, again->method_table->f14, {again});
    (void)update_race_action_state(game, address_of(self->f3F58));
    (void)update_race_record_view(game, self, dt);
    float speed = self->speed;
    if (self->speed_sign == 0u) speed = -speed;
    float fade = self->fade_accumulator + hot::psp_mul(speed, dt);
    if (fade < 0.0f) fade = 0.0f;
    else if (!(fade < 1.0f)) fade = 1.0f;
    self->fade = fade;
    self->fade_accumulator = fade;
    const Ptr<Object_0890F664_1> target = self->request;
    if (target != 0u) (void)func_08AB86B8(game, target, dt);
}

// Releases or rebuilds the owner's shared 0x42000-byte block (record 0x08CE2E0C), then sets up the owner's
// frame objects and counters and calls the work routine; `self` is the object owning the state at +0x98 and +0x5AC.
GT_FUNCTION(0x08867268u, Class_08CBF5E8_render_owner_view, Void, (Game &game, Ptr<Object_0885DD70> self)) {
    const Ptr<Object_08865F04_2> owner = self->f5AC;
    if (owner == 0u) return;
    GT_FRAME(0x170u);
    GT_LOCAL(u8, local_0, 0u);
    GT_LOCAL(Object_08AFD06C, local_7C, 0x7Cu);
    GT_LOCAL(Object_08AFD06C, local_98, 0x98u);
    GT_LOCAL(Object_08AFD06C, local_B4, 0xB4u);
    GT_LOCAL(Object_08AFD06C, local_D0, 0xD0u);
    constexpr u32 kRecord = &g_owner_view_record;
    record_current_time(game, owner);
    const Ptr<Object_08867D0C_1> source = address_of(self->area);
    bool work = false;
    if (self->f9C != 0u) work = func_088CE914(game, source) != 0u;
    if (!work) {
        const Ptr<Object_08869D04_1> current = self->current_view;
        if (current != 0u) free_lists_and_records(game, current);
        if (word(game, kRecord + 4u) == 0u) return;
        render::give_video_memory(game, word(game, kRecord));
        put(game, kRecord + 4u, 0u);
        put(game, kRecord, 0u);
        render::start_mesh_copies(game, 0u, 0u, 0x10u);
        return;
    }
    if (word(game, kRecord + 4u) != 0x42000u) {
        render::give_video_memory(game, word(game, kRecord));
        put(game, kRecord + 4u, 0u);
        put(game, kRecord, 0u);
        const u32 block = render::take_video_memory(game, 0x42000u);
        put(game, kRecord + 4u, 0x42000u);
        put(game, kRecord, block);
        render::start_mesh_copies(game, block, 0x42000u, 0x10u);
    }
    const u32 record = frame.at(0x44);
    func_0890B4FC(game);
    const u32 seed = func_08AFAA04(game);
    construct_viewport_bounds(game, frame.at(0xF0), seed, 0u);
    for (u32 index = 0u; index != 13u; ++index) put(game, record + index * 4u, word(game, frame.at(0xF0) + index * 4u));
    const float scale_factor = func_08ACF14C(game);
    const u32 counter = self->counter.f0;
    const u32 extra = self->extra;
    if (static_cast<s32>(counter) <= 0) {
        local_0 = 0u;
        fill_byte_range(game, self + 0x4014u + counter, self + 0x4015u, &local_0);
    }
    const u32 incremented = self->counter.deleter + 1u;
    self->counter.deleter = static_cast<s32>(incremented) < 0 ? incremented : 0u;
    self->counter.f0 = 1u;
    self->current_view->fE0 = 0u;
    if (extra != 0u) {
        const Ptr<Object_08869D04_1> current = self->current_view;
        func_08AF26C0(game, current->root, g_owner_view_b);
    }
    const Ptr<Object_0888E77C_2> owner_object = self->f5AC->observer;
    const u32 found = call_virtual(game, owner_object + 0x1Cu, 0xCu, {owner_object + 0x1Cu, 0u, 0u}).v0;
    if (found == 0u) return;
    if (call_virtual(game, found, 8u, {found}).v0 == 0u) return;
    const u32 item = call_virtual(game, found, 0xCu, {found, 0u}).v0;
    if (item == 0u) return;
    put(game, frame.at(0xC), methods_08CC58A8);
    put(game, frame.at(0x28), methods_08CD7168);
    put_float(game, frame.at(0x3C), 52.0f);
    put(game, frame.at(0x10), item);
    put(game, frame.at(0x2C), 0u);
    put(game, frame.at(0x30), 0u);
    put(game, frame.at(0x34), 0u);
    const float one = 1.0f;
    put_float(game, frame.at(0x38), one);
    put(game, frame.at(0x40), 0u);
    float x_value;
    float y_value;
    float a_value;
    float b_value;
    float extra_value;
    if (extra != 0u) {
        extra_value = g_owner_view_extra;
        x_value = g_owner_view_x;
        y_value = g_owner_view_y;
        a_value = g_owner_view_a;
        b_value = g_owner_view_b;
    } else {
        y_value = 0.0f;
        b_value = one;
        a_value = one;
        x_value = y_value;
        extra_value = one;
    }
    float ratio = psp_mul(a_value, scale_factor);
    ratio = ratio / b_value;
    const u32 object_a = frame.at(0x14);
    put_float(game, frame.at(0x24), extra_value);
    u32 active_object = 0u;
    put(game, frame.at(0x18), 0u);
    put(game, frame.at(0x1C), 0u);
    put(game, object_a, methods_08CD7200);
    put_float(game, frame.at(0x20), ratio);
    if (!(scale_factor == 0.0f)) {
        call_pointer(game, methods_08CD722C[0u], {object_a, 0u});
        active_object = object_a;
    }
    set_up_transformed_sources(game, frame.at(0x78), word(game, frame.at(0x44)), word(game, frame.at(0x48)), 0u, 0u, x_value, y_value, a_value, b_value, one, one);
    const u32 object_b = frame.at(0xC);
    put(game, frame.at(4), item);
    put(game, frame.at(8), object_b);
    set_up_screen_2(game, self, frame.at(4));
    render_view(game, self->current_view, record, active_object);
    self->current_view->count = 0u;
    copy_matrix4_vfpu(game, self + 0x4290u, self->current_view + 0x60u);
    copy_matrix4_vfpu(game, self + 0x4390u, self->current_view + 0xA0u);
    draw_item_labels(game, self, source);
    if (is_busy(game, self->f5AC) == 0u) func_08B2DBE0(game);
    apply_size_and_rectangle_2(game, &local_D0);
    apply_size_and_rectangle_2(game, &local_B4);
    apply_size_and_rectangle_2(game, &local_98);
    apply_size_and_rectangle_2(game, &local_7C);
    constexpr u32 kVtable = methods_08CD7310;
    put(game, object_a, kVtable);
    func_08AF484C(game, object_a);
    put(game, frame.at(0x28), kVtable);
    func_08AF484C(game, frame.at(0x28));
    put(game, object_b, kVtable);
    func_08AF484C(game, object_b);
}

} // namespace gt::game
