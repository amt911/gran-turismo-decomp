// Functions from 08B90000 on, in address order.
#include "gt/globals/08C9F.hpp"
#include "gt/globals/08CBF.hpp"
#include "gt/globals/08CC1.hpp"
#include "gt/globals/08CC3.hpp"
#include "gt/globals/08CC4.hpp"
#include "gt/globals/08CC6.hpp"
#include "gt/globals/08CD7.hpp"
#include "gt/globals/08D75.hpp"
#include "gt/types/0885.hpp"
#include "gt/types/0886.hpp"
#include "gt/types/0888.hpp"
#include "gt/types/088C.hpp"
#include "gt/types/088D.hpp"
#include "gt/types/08B3.hpp"
#include "gt/types/08B5.hpp"
#include "gt/types/08B8.hpp"
#include "gt/types/08B9.hpp"
#include "gt/types/08BA.hpp"
#include "gt/types/08BB.hpp"
#include "gt/types/shared.hpp"
#include "gt/functions/0885.hpp"
#include "gt/functions/0886.hpp"
#include "gt/functions/0888.hpp"
#include "gt/functions/0889.hpp"
#include "gt/functions/088C.hpp"
#include "gt/functions/088F.hpp"
#include "gt/functions/0890.hpp"
#include "gt/functions/0891.hpp"
#include "gt/functions/0892.hpp"
#include "gt/functions/08AC.hpp"
#include "gt/functions/08AD.hpp"
#include "gt/functions/08B0.hpp"
#include "gt/functions/08B1.hpp"
#include "gt/functions/08B2.hpp"
#include "gt/functions/08B3.hpp"
#include "gt/functions/08B5.hpp"
#include "gt/functions/08B6.hpp"
#include "gt/functions/08B8.hpp"
#include "gt/functions/08B9.hpp"
#include "gt/game/typed.hpp"

namespace gt::game {

using namespace structured;

GT_FUNCTION(0x08B907C4u, clear_eleven_words_2, Void, (Game &game, Ptr<Object_08B907C4> base)) {
    for (u32 offset = 0u; offset <= 0x28u; offset += 4u) put(game, base + offset, 0u);
}

// Constructor of a large object at `self`: sets its tables and default values, builds its members and registers the
// scheduler sources in the list at +0x4584. Takes the object pointer and returns nothing.
GT_FUNCTION(0x08B907F8u, construct_large_scheduler_object, Void, (Game &game, Ptr<Object_0885DD70> self)) {
    GT_FRAME(0x40u);
    GT_LOCAL(u8, local_0, 0u);
    Class_08CD6B88_construct_2(game, pointer_cast<Object_08ACFF80>(self));
    self->f0 = methods_08CBF5E8;
    self->secondary_method_table = methods_08CBF654;
    self->f68 = 0x00996000u;
    self->f6C = 0x00065800u;
    self->f70 = 0x00010000u;
    self->f74 = 0x80u;
    self->f78 = 0x000F0000u;
    self->f8C = 0x00020000u;
    self->f7C = 0u;
    self->f80 = 0u;
    self->f84 = 0u;
    self->f88 = 0u;
    self->view = 0u;
    self->listener = 0u;
    self->current_view = 0u;
    self->f9C = 0u;
    Class_08CD9588_construct_2(game, address_of(self->fA0));
    construct_input_object_with_shared_table(game, self + 0xD8u);
    Class_08CD9560_construct_2(game, address_of(self->f340));
    put(game, self + 0x5A0u, 0u);
    put(game, self + 0x5A4u, 0u);
    self->f5A8 = 0u;
    self->f5A9 = 0u;
    self->f5AA = 0u;
    self->f5AC = 0u;
    self->f5B0 = 0u;
    self->f5B8 = 0u;
    func_08896CB0(game, self + 0x5BCu);
    construct_large_object_member(game, address_of(self->f5CC));
    self->f5F0 = 0u;
    self->f5F4 = 0u;
    self->f5F8 = 0u;
    self->f5FC = 0u;
    Class_08CC1D78_construct_2(game, address_of(self->session));
    for (u32 unit = 0u; unit < 2u; ++unit) reset_all_entries(game, address_of(self->areas[unit]));
    self->area_index = 0u;
    self->table = 0u;
    self->f3F54 = 0u;
    Class_08CBF5D8_construct_2(game, address_of(self->f3F58));
    Class_08CC1D48_construct_2(game, address_of(self->f3F80));
    Class_08CC1DD8_construct(game, address_of(self->section));
    Class_08CC1DA8_construct_2(game, address_of(self->f3F90));
    self->speed_sign = 1u;
    self->f3FC8 = 1u;
    self->fade_accumulator = 1.0f;
    self->f3FAC = 1.0f;
    self->f3FB0 = 1.0f;
    self->speed = 1.0f;
    self->fade = 1.0f;
    self->request = 0u;
    self->f3F9C = 0u;
    self->f3FA0 = 0u;
    self->f3FA4 = 0u;
    self->f3FA8 = 0u;
    self->f3FB4 = 0u;
    self->f3FB8 = 0u;
    self->extra = 0u;
    self->f3FD0 = 0u;
    self->f3FD8 = 0u;
    self->f3FD9 = 0u;
    self->f3FDA = 0u;
    self->f3FDB = 0u;
    {
        VisibleRegisters visible(game);
        visible.set(0u, self + 0x3FDCu);
        visible.set(1u, 0u);
        visible.set(6u, self);
        construct_contact_world(game, self + 0x3FDCu, 0u, 0u, 0u);
    }
    make_object_with_static(game, address_of(self->f3FE4), address_of(self->f3FDC));
    for (u32 record = 0u; record < 4u; ++record) {
        self->f3FEC[record].f0 = 0u;
        self->f3FEC[record].f4 = 0u;
    }
    self->counter.f0 = 0u;
    self->counter.deleter = 0u;
    local_0 = 0u;
    fill_byte_range(game, self + 0x4014u, self + 0x4018u, &local_0);
    self->f4018 = 0u;
    self->f4019 = 0u;
    func_08866388(game, address_of(self->f401C));
    self->behind.end = 0u;
    self->f4278 = 0u;
    self->behind.begin = 0u;
    self->ahead.begin = 0u;
    self->ahead.end = 0u;
    self->f4284 = 0u;
    func_08B8ED84(game, address_of(self->f4490));
    self->f44A8 = 0u;
    self->shared_entry_range.end = 0u;
    self->shared_entry_range.begin = 0u;
    func_08B8ED84(game, address_of(self->f44AC));
    func_08B8ED84(game, address_of(self->f44BC));
    func_08B8ED84(game, address_of(self->f44CC));
    clear_eleven_words_2(game, address_of(self->f44DC));
    func_08B8ED84(game, address_of(self->f4508));
    func_0890F1B0(game, address_of(self->held_shared_block));
    self->name.method_table = pointer_cast<Object_08AF1274_1_0>(methods_08CD70F8);
    self->f4528.end = 0u;
    self->f4528.f8 = 0u;
    self->f4528.begin = 0u;
    reserve_word_capacity(game, address_of(self->f4528), 8u);
    self->method_table = methods_08CBF440;
    construct_container_in_large_object(game, address_of(self->f4538), self + 0x4534u);
    self->f4554.method_table = pointer_cast<Object_0888832C_1_0>(methods_08CBF4B8);
    self->f4558.method_table = pointer_cast<Object_0888832C_2_0>(methods_08CBF4E8);
    Class_08CC18E0_construct_2(game, address_of(self->f455C), address_of(self->f4554), address_of(self->f4558), self + 0x4540u);
    const Ptr<Object_08889BB4> list = address_of(self->node_list);
    create_default_object_pair_2(game, list);
    self->player.first_method_table = methods_08CC4250;
    self->player.second_method_table = methods_08CC4264;
    self->player.f4 = 0u;
    self->player.f0 = pointer_cast<Object_088FBB70_0>(methods_08CC4200);
    self->f459C = 0u;
    self->f45A0 = 0u;
    func_088F2AF8(game, address_of(self->f45A4));
    construct_value_part(game, address_of(self->f45B4), self + 0x4598u);
    construct_2512_byte_target(game, address_of(self->f45C4));
    self->area.method_table = pointer_cast<Object_088CD73C_table>(methods_08CC3660);
    self->area.owner = 0u;
    Class_08CC5890_construct(game, self + 0x45DCu, 1u);
    self->f4620 = 1u;
    self->f4624 = 52.0f;
    self->f462C = float_of(0x3FE38E39u);  // 16/9
    self->f4658.f0 = methods_08CC6838;
    self->f45F8 = 0u;
    self->f45F9 = 0u;
    self->f45FA = 0u;
    self->f460C = 0u;
    self->f4610 = 0u;
    self->f4614 = 0u;
    self->f4618 = 0u;
    self->f461C = 0u;
    self->f4628 = 0u;
    self->f4630 = 0u;
    self->f4634 = 0u;
    self->f4638 = 0u;
    self->f463C = 0u;
    self->f4640 = 0u;
    self->f4644 = 0u;
    self->f4648 = 0u;
    self->f464C = 0u;
    self->f4650 = 0u;
    self->f4651 = 0u;
    self->f4652 = 0u;
    self->f4653 = 0u;
    self->f4654 = 0u;
    self->f4658.f4 = 0u;
    self->f4658.f8 = 0u;
    self->f4658.fC = 0u;
    self->f4658.f10 = 0u;
    LightMutex_create(game, address_of(self->light_mutex));
    self->f4658.f0 = methods_08CC6850;
    self->light_mutex.channel.waiters = 0u;
    self->light_mutex.channel.f4 = 0u;
    self->light_mutex.channel.tail = 0u;
    func_08889BB4(game, list, self + 0x4594u);
    for (const u32 member : {0x458Cu, 0x4538u, 0x45B4u, 0x45A4u, 0x45C4u}) append_list_node(game, list, self + member);
    const Ptr<Object_088CB414> source_a = get_driving_line_disp_flags(game);
    append_list_node(game, list, pointer_cast<Object_08889D4C_1>(source_a));
    const u32 source_b = get_forwarded_static_instance(game);
    append_list_node(game, list, source_b);
    const u32 source_c = func_088C7F64(game);
    append_list_node(game, list, source_c);
    const u32 source_d = get_static_zero_flag_instance(game);
    append_list_node(game, list, source_d);
    gt_libc_memset(game, address_of(self->session_entry_slots[0u].f0), 0u, 0x140u);
    self->f45FB = 0u;
    for (u32 index = 0u; index < 4u; ++index) {
        self->voice_weights[index] = 0.0f;
        self->f3E7C[index] = 0u;
        self->pending_counts[index] = 0xFFFFFFFFu;
        self->slot_flags[index] = 0u;
    }
    clear_record_table(game, self);
    reserve_eight_byte_elements(game, self + 0x4270u, 4u);
    reserve_eight_byte_elements(game, self + 0x427Cu, 4u);
}

GT_FUNCTION(0x08B90D88u, func_08B90D88, Word, (Game &game, u32)) {
    return func_088668F0(game);
}

GT_FUNCTION(0x08B90D90u, func_08B90D90, Void, (Game &game, u32)) {
    func_088668F8(game);
}

GT_FUNCTION(0x08B90D98u, func_08B90D98, Void, (Game &game, u32)) {
    func_08866900(game);
}

GT_FUNCTION(0x08B90DA0u, func_08B90DA0, Void, (Game &, Ptr<Object_08B90DA0> cursor, u32 last)) {
    while (cursor != last) ++cursor;
}

// The entry of a secondary base: `this` moved to the whole object, then the function itself.
GT_FUNCTION(0x08B90E48u, Class_08CBF5E8_destroy_from_part, Void, (Game &game, u32 self)) {
    Class_08CBF5E8_destroy(game, self - 0x64u);
}

// Destructor of a large object, entered through the adjustor thunk of its base at +0x64: stores each member's base vtable,
// drops the shared holders, gives the owned buffers back to their allocators and runs the member and base destructors.
GT_FUNCTION(0x08B90E50u, Class_08CBF5E8_destroy, Void, (Game &game, Ptr<Object_0885DD70> self)) {
    GT_FRAME(0x30u);
    // A {data, owner} pair: the owner's first virtual gives the data back.
    const auto free_owned = [&](u32 slot) {
        const Ptr<Object_08B90E50_owner> owner = pointer_cast<Object_08B90E50_owner>(Ptr<Object_08889BB4>(slot)->deleter);
        if (owner == 0u) return;
        call_pointer(game, *owner->f0, {owner, Ptr<Object_08889BB4>(slot)->f0});
        Ptr<Object_08889BB4>(slot)->deleter = 0u;
        Ptr<Object_08889BB4>(slot)->f0 = 0u;
    };
    // A vector's storage, after its allocator has seen the range.
    const auto delete_block = [&](u32 block) {
        if (block != 0u) gt_libc_free(game, block);
    };

    const u32 first_begin = self->behind.begin;
    const u32 first_end = self->behind.end;
    self->f0 = methods_08CBF5E8;
    self->secondary_method_table = methods_08CBF654;
    erase_eight_byte_element_range(game, address_of(self->behind), first_begin, first_end);
    erase_eight_byte_element_range(game, address_of(self->ahead), pointer_cast<Object_08B90DA0>(self->ahead.begin), self->ahead.end);

    const Ptr<Object_08B90E50_holder_4578> last_holder = pointer_cast<Object_08B90E50_holder_4578>(self->light_mutex.channel.f4);
    self->f4658.f0 = methods_08CC6850;
    release_block(game, last_holder);
    self->f4658.f0 = methods_08CC6838;
    const Ptr<Object_08B90E50_member_4658> member_4658 = address_of(self->f4658);
    LightMutex_delete_mutex(game, member_4658 + 0x18u);
    release_block(game, member_4658->f10);
    release_block(game, member_4658->f8);

    release_reference_range_2(game, self->area.f8.f0, self->area.f8.deleter, frame.at(7u));
    delete_block(self->area.f8.f0);
    self->area.method_table = pointer_cast<Object_088CD73C_table>(methods_08CBF368);
    Class_08CC3B48_destroy(game, address_of(self->f45C4));
    self->f45B4.method_table = methods_08CC3F08;
    free_owned(self + 0x45BCu);
    self->f45A4.method_table = methods_08CC3BF8;
    self->f45B4.method_table = methods_08CBF518;
    free_owned(self + 0x45ACu);

    self->f45A4.method_table = methods_08CBF518;
    const Ptr<Object_088FBB70> member_458c = address_of(self->player);
    member_458c->first_method_table = methods_08CC4250;
    member_458c->second_method_table = methods_08CC4264;
    const Ptr<Object_08B90E50_holder_4578> holder_45a0 = self->f45A0;
    self->player.f0 = pointer_cast<Object_088FBB70_0>(methods_08CC4200);
    release_block(game, holder_45a0);
    self->player.f0 = pointer_cast<Object_088FBB70_0>(methods_08CBF518);
    member_458c->second_method_table = methods_08CBF560;
    member_458c->first_method_table = methods_08CBF548;
    free_owned(self + 0x4584u);

    const Ptr<Object_08B90E50_holder_4578> holder_4578 = pointer_cast<Object_08B90E50_holder_4578>(self->f455C.child_block.f0);
    self->f455C.method_table = methods_08CC18E0;
    release_block(game, holder_4578);
    const Ptr<Object_088870B8> member_455c = address_of(self->f455C);
    release_object_block_range_2(game, pointer_cast<Object_088875CC>(member_455c->element_list.begin), member_455c->element_list.end, frame.at(6u));
    delete_block(member_455c->element_list.begin);

    self->f455C.method_table = methods_08CBF518;
    self->f4558.method_table = pointer_cast<Object_0888832C_2_0>(methods_08CBF500);
    const u32 begin_4544 = self->f4538.entries.begin;
    self->f4554.method_table = pointer_cast<Object_0888832C_1_0>(methods_08CBF4D0);
    const u32 end_4544 = self->f4538.entries.end;
    self->f4538.method_table = methods_08CC1950;
    self->f4538.secondary_method_table = methods_08CC198C;
    release_object_block_range(game, begin_4544, end_4544, frame.at(5u));
    delete_block(self->f4538.entries.begin);

    const u32 begin_4528 = self->f4528.begin;
    self->f4538.secondary_method_table = methods_08CBF578;
    const u32 end_4528 = self->f4528.end;
    self->f4538.method_table = methods_08CBF518;
    self->method_table = methods_08CBF4A0;
    self->name.method_table = pointer_cast<Object_08AF1274_1_0>(methods_08CD70F8);
    func_08B8E4D0(game, begin_4528, end_4528);
    delete_block(self->f4528.begin);

    self->name.method_table = pointer_cast<Object_08AF1274_1_0>(methods_08CD7118);
    release_held_and_shared_block(game, address_of(self->held_shared_block));
    const Ptr<Object_088D8B20_1> member_4508 = address_of(self->f4508);
    release_block(game, self->f4508.second_previous.previous);
    release_block(game, member_4508->first_previous.previous);

    destroy_shared_entry_range_2(game, self->shared_entry_begin, self->shared_entry_count, frame.at(3u));
    delete_block(self->shared_entry_begin);
    const Ptr<Object_08B90E50_member_44ec> member_44ec = address_of(self->f44EC);
    const Ptr<Object_08B907C4> member_44dc = address_of(self->f44DC);
    release_block(game, self->block);
    release_block(game, member_44ec->block_handle);
    release_block(game, member_44dc->fC);
    release_block(game, member_44dc->f4);
    const Ptr<Object_088D8B20_1> member_44cc = address_of(self->f44CC);
    release_block(game, self->f44CC.second_previous.previous);
    release_block(game, member_44cc->first_previous.previous);
    const Ptr<Object_088D8B20_1> member_44bc = address_of(self->f44BC);
    release_block(game, self->f44BC.second_previous.previous);
    release_block(game, member_44bc->first_previous.previous);
    const Ptr<Object_08B90E50_member_44a0> member_44a0 = address_of(self->shared_entry_range);
    const Ptr<Object_088D8B20_1> member_44ac = address_of(self->f44AC);
    release_block(game, self->f44AC.second_previous.previous);
    release_block(game, member_44ac->first_previous.previous);

    destroy_shared_entry_range_2(game, member_44a0->begin, member_44a0->end, frame.at(2u));
    delete_block(member_44a0->begin);
    const Ptr<Object_088D8B20_1> member_4490 = address_of(self->f4490);
    release_block(game, self->f4490.second_previous.previous);
    release_block(game, member_4490->first_previous.previous);

    func_08B8E584(game, self->ahead.begin, self->ahead.end);
    delete_block(self->ahead.begin);
    func_08B8E584(game, self->behind.begin, self->behind.end);
    delete_block(self->behind.begin);

    func_08866398(game);
    const u32 pairs = self + 0x3FECu;
    if (pairs != 0u) {
        for (u32 slot = self + 0x400Cu; slot != pairs;) {
            slot -= 8u;
            free_owned(slot);
        }
    }
    free_owned(self + 0x3FE4u);
    free_owned(self + 0x3FDCu);
    release_object_and_payload(game, address_of(self->f3F90));
    release_handle_2(game, address_of(self->section));
    free_owned(self + 0x3F80u);
    Class_08CBF5D8_destroy(game, address_of(self->f3F58));
    free_owned(self + 0x600u);
    Class_08CC58E0_destroy(game, address_of(self->f5CC));

    u32 element = self + 0x340u;
    const Ptr<Object_0892B974> elements = self + 0xD8u;
    Class_08CD9560_destroy(game, element);
    if (elements != 0u) {
        while (element != elements) {
            element -= 0x268u;
            call_pointer(game, word(game, Ptr<Object_08B21A98>(element)->method_table), {element});
        }
    }
    Class_08CD9588_destroy(game, address_of(self->fA0));
    self->secondary_method_table = methods_08CBF428;
    func_08ACFFC4(game, pointer_cast<Object_08ACFF80>(self));
}

// The entry of a secondary base: `this` moved to the whole object, then the function itself.
GT_FUNCTION(0x08B91AE8u, func_08B91AE8, Void, (Game &game, u32 self)) {
    Class_08CBF5E8_destroy_and_delete(game, self - 0x64u);
}

// Deleting-style destructor reached through a secondary base (this = a0 - 0x64): releases the reference-counted
// members, hands the owned buffers back and destroys the sub-objects in reverse order of construction.
GT_FUNCTION(0x08B91AF0u, Class_08CBF5E8_destroy_and_delete, Void, (Game &game, Ptr<Object_0885DD70> self)) {
    GT_FRAME(0x30);

    // Drops a shared control block: strong count at +4, weak count at +8, virtual hooks at +8 and +0xC.
    const auto release = [&](Ptr<Object_08B90E50_holder_4578> block) {
        if (block == 0) return;
        const u32 strong = block->strong_count;
        block->strong_count = strong - 1u;
        if (strong != 1u) return;
        call_pointer(game, block->method_table->f8, {block});
        const u32 weak = block->weak_count;
        block->weak_count = weak - 1u;
        if (weak != 1u) return;
        call_pointer(game, block->method_table->fC, {block});
    };
    // Returns the {data, deleter} pair_value at `pair_value` through the deleter's first virtual and clears it.
    const auto drop = [&](Ptr<Object_08889BB4> pair_value) {
        const Ptr<Object_08BBB6C8> deleter = pair_value->deleter;
        if (deleter == 0) return;
        call_pointer(game, *deleter->method_table, {deleter, pair_value->f0});
        pair_value->deleter = 0;
        pair_value->f0 = 0;
    };
    const auto free_if_set = [&](u32 buffer) {
        if (buffer != 0) gt_libc_free(game, buffer);
    };

    const u32 first_a = self->behind.begin;
    const u32 last_a = self->behind.end;
    self->f0 = methods_08CBF5E8;
    self->secondary_method_table = methods_08CBF654;
    erase_eight_byte_element_range(game, address_of(self->behind), first_a, last_a);
    const u32 first_b = self->ahead.begin;
    const u32 last_b = self->ahead.end;
    erase_eight_byte_element_range(game, address_of(self->ahead), first_b, last_b);

    const Ptr<Object_08B90E50_holder_4578> block_469c = pointer_cast<Object_08B90E50_holder_4578>(self->light_mutex.channel.f4);
    self->f4658.f0 = methods_08CC6850;
    release(block_469c);
    self->f4658.f0 = methods_08CC6838;
    LightMutex_delete_mutex(game, self + 0x4670u);
    release(self->f4658.f10);
    release(self->f4658.f8);

    release_reference_range_2(game, self->area.f8.f0, self->area.f8.deleter, frame.at(7));
    free_if_set(self->area.f8.f0);
    self->area.method_table = pointer_cast<Object_088CD73C_table>(methods_08CBF368);
    Class_08CC3B48_destroy(game, address_of(self->f45C4));

    self->f45B4.method_table = methods_08CC3F08;
    drop(self + 0x45BCu);
    self->f45A4.method_table = methods_08CC3BF8;
    self->f45B4.method_table = methods_08CBF518;
    drop(self + 0x45ACu);

    self->f45A4.method_table = methods_08CBF518;
    self->player.first_method_table = methods_08CC4250;
    self->player.second_method_table = methods_08CC4264;
    const Ptr<Object_08B90E50_holder_4578> block_45a0 = self->f45A0;
    self->player.f0 = pointer_cast<Object_088FBB70_0>(methods_08CC4200);
    release(block_45a0);
    self->player.f0 = pointer_cast<Object_088FBB70_0>(methods_08CBF518);
    self->player.second_method_table = methods_08CBF560;
    self->player.first_method_table = methods_08CBF548;
    drop(address_of(self->node_list));

    const Ptr<Object_08B90E50_holder_4578> block_4578 = pointer_cast<Object_08B90E50_holder_4578>(self->f455C.child_block.f0);
    self->f455C.method_table = methods_08CC18E0;
    release(block_4578);
    release_object_block_range_2(game, pointer_cast<Object_088875CC>(self->f455C.element_list.begin), self->f455C.element_list.end, frame.at(6));
    free_if_set(self->f455C.element_list.begin);
    self->f455C.method_table = methods_08CBF518;

    self->f4558.method_table = pointer_cast<Object_0888832C_2_0>(methods_08CBF500);
    const u32 first_c = self->f4538.entries.begin;
    self->f4554.method_table = pointer_cast<Object_0888832C_1_0>(methods_08CBF4D0);
    const u32 last_c = self->f4538.entries.end;
    self->f4538.method_table = methods_08CC1950;
    self->f4538.secondary_method_table = methods_08CC198C;
    release_object_block_range(game, first_c, last_c, frame.at(5));
    free_if_set(self->f4538.entries.begin);

    const u32 first_d = self->f4528.begin;
    self->f4538.secondary_method_table = methods_08CBF578;
    const u32 last_d = self->f4528.end;
    self->f4538.method_table = methods_08CBF518;
    self->method_table = methods_08CBF4A0;
    self->name.method_table = pointer_cast<Object_08AF1274_1_0>(methods_08CD70F8);
    func_08B8E4D0(game, first_d, last_d);
    free_if_set(self->f4528.begin);
    self->name.method_table = pointer_cast<Object_08AF1274_1_0>(methods_08CD7118);

    release_held_and_shared_block(game, address_of(self->held_shared_block));
    release(pointer_cast<Object_08B90E50_holder_4578>(self->f4508.second_previous.previous));
    release(pointer_cast<Object_08B90E50_holder_4578>(self->f4508.first_previous.previous));

    destroy_shared_entry_range_2(game, self->shared_entry_begin, self->shared_entry_count, frame.at(3));
    free_if_set(self->shared_entry_begin);
    release(self->block);
    release(self->f44EC.block_handle);
    release(self->f44DC.fC);
    release(self->f44DC.f4);
    release(pointer_cast<Object_08B90E50_holder_4578>(self->f44CC.second_previous.previous));
    release(pointer_cast<Object_08B90E50_holder_4578>(self->f44CC.first_previous.previous));
    release(pointer_cast<Object_08B90E50_holder_4578>(self->f44BC.second_previous.previous));
    release(pointer_cast<Object_08B90E50_holder_4578>(self->f44BC.first_previous.previous));
    release(pointer_cast<Object_08B90E50_holder_4578>(self->f44AC.second_previous.previous));
    release(pointer_cast<Object_08B90E50_holder_4578>(self->f44AC.first_previous.previous));

    destroy_shared_entry_range_2(game, self->shared_entry_range.begin, self->shared_entry_range.end, frame.at(2));
    free_if_set(self->shared_entry_range.begin);
    release(pointer_cast<Object_08B90E50_holder_4578>(self->f4490.second_previous.previous));
    release(pointer_cast<Object_08B90E50_holder_4578>(self->f4490.first_previous.previous));

    func_08B8E584(game, self->ahead.begin, self->ahead.end);
    free_if_set(self->ahead.begin);
    func_08B8E584(game, self->behind.begin, self->behind.end);
    free_if_set(self->behind.begin);

    func_08866398(game);
    const u32 entries = self + 0x3FECu;
    if (entries != 0) {
        for (u32 entry = self + 0x400Cu; entry != entries;) {
            entry -= 8u;
            const Ptr<Object_08B91AF0_deleter> deleter = pointer_cast<Object_08B91AF0_deleter>(Ptr<Object_08889BB4>(entry)->deleter);
            if (deleter == 0) continue;
            call_pointer(game, *deleter->f0, {deleter, Ptr<Object_08889BB4>(entry)->f0});
            Ptr<Object_08889BB4>(entry)->deleter = 0;
            Ptr<Object_08889BB4>(entry)->f0 = 0;
        }
    }
    drop(address_of(self->f3FE4));
    drop(address_of(self->f3FDC));

    release_object_and_payload(game, address_of(self->f3F90));
    release_handle_2(game, address_of(self->section));
    drop(address_of(self->f3F80));
    Class_08CBF5D8_destroy(game, address_of(self->f3F58));
    drop(address_of(self->session));
    Class_08CC58E0_destroy(game, address_of(self->f5CC));

    Class_08CD9560_destroy(game, address_of(self->f340));
    const Ptr<Object_0892B974> array = self + 0xD8u;
    if (array != 0) {
        for (u32 element = self + 0x340u; element != array;) {
            element -= 0x268u;
            call_pointer(game, word(game, Ptr<Object_08B21A98>(element)->method_table), {element});
        }
    }
    Class_08CD9588_destroy(game, address_of(self->fA0));
    self->secondary_method_table = methods_08CBF428;
    func_08ACFFC4(game, pointer_cast<Object_08ACFF80>(self));
    operator_delete(game, self);
}

GT_FUNCTION(0x08B92974u, fill_pair_range, Void, (Game &game, Ptr<Object_08B92974> dest, Ptr<Object_08B8E770_1> end, Ptr<Object_08B92974_2> source)) {
    while (dest != end) {
        const u32 answer = source->low_value;
        const u32 value = source->high_value;
        dest->pair_array[0u].f0 = answer;
        dest->pair_array[0u].f4 = value;
        ++dest;
    }
}

// 0x08B92B58: copies 8-byte elements from [a0, a1) to a2, skipping a null destination; v0 = a2 + (a1 - a0).
GT_FUNCTION(0x08B92B58u, uninitialized_copy_pairs, Word, (Game &game, Ptr<Object_08B92974> src, u32 end, Ptr<Object_08B92974> dst)) {
    while (src != end) {
        const Ptr<Object_08B92974> next = src + 8u;
        if (dst != 0u) {
            const u32 high = src->pair_array[0u].f4;
            const u32 low = src->pair_array[0u].f0;
            dst->pair_array[0u].f4 = high;
            dst->pair_array[0u].f0 = low;
        }
        src = next;
        ++dst;
    }
    return dst;
}

// 0x08B92BC0: same 8-byte copy as 0x08B92B58 (from [a0, a1) to a2, null destination skipped).
GT_FUNCTION(0x08B92BC0u, uninitialized_copy_pairs_2, Void, (Game &game, Ptr<Object_08B92974> src, Ptr<Object_08B8E770_1> end, Ptr<Object_08B92BC0_2> dst)) {
    while (src != end) {
        const Ptr<Object_08B92974> next = src + 8u;
        if (dst != 0u) {
            const u32 high = src->pair_array[0u].f4;
            const u32 low = src->pair_array[0u].f0;
            dst->high_word = high;
            dst->f0 = low;
        }
        src = next;
        ++dst;
    }
}

// Inserts `count` copies of the 8-byte value at `value` before `position` in the vector at `vector`
// (begin, end, end of storage). Shifts the tail in place when there is room; otherwise reallocates,
// copies the parts across, frees the old block and updates the vector. Returns the new storage end.
GT_FUNCTION(0x08B931BCu, insert_pair_copies, Void, (Game &game, Ptr<Object_08B931BC> vector, Ptr<Object_08B92974> position, u32 count, Ptr<Object_08B92B90_2> value)) {
    GT_FRAME(0x50u);
    const u32 count_slot = frame.at(0x20u);
    put(game, count_slot, count);
    if (count == 0u) return;

    const Ptr<Object_08B8E770_1> finish = vector->finish;
    const u32 room = static_cast<u32>(signed_of(vector->capacity - finish) >> 3);
    if (room >= count) {
        GT_LOCAL(Object_08B92974_2, value_copy, 0xCu);
        const u32 value_low = value->low_value;
        const u32 value_high = value->high_value;
        const u32 after = static_cast<u32>(signed_of(finish - position) >> 3);
        value_copy.low_value = value_low;
        value_copy.high_value = value_high;
        if (count < after) {
            copy_eight_byte_records(game, finish - count * 8u, finish, pointer_cast<Object_08B8E770_2>(finish));
            const u32 inserted = word(game, count_slot);
            const Ptr<Object_08B931BC_from> tail_start = finish - inserted * 8u;
            const Ptr<Object_08B8E770_1> new_finish = vector->finish + inserted * 8u;
            const s32 moved = signed_of(tail_start - position) >> 3;
            vector->finish = new_finish;
            u32 from = tail_start;
            u32 to = finish;
            for (s32 copied = 0; copied < moved; ++copied) {
                from -= 8u;
                to -= 8u;
                Ptr<Object_08B8E770_1>(to)->f0 = Ptr<Object_08B931BC_from>(from)->f0;
                Ptr<Object_08B8E770_1>(to)->f4 = Ptr<Object_08B931BC_from>(from)->f4;
            }
            fill_pair_range(game, position, position + word(game, count_slot) * 8u, &value_copy);
        } else {
            fill_n_pairs_2(game, pointer_cast<Object_08B92BF8>(finish), count - after, pointer_cast<Object_08B92BF8_2>(&value_copy));
            const u32 added = (word(game, count_slot) - after) * 8u;
            const Ptr<Object_08B8E770_1> new_finish = vector->finish + added;
            vector->finish = new_finish;
            uninitialized_copy_pairs_2(game, position, finish, pointer_cast<Object_08B92BC0_2>(new_finish));
            vector->finish = vector->finish + after * 8u;
            fill_pair_range(game, position, finish, &value_copy);
        }
        return;
    }

    Ptr<Object_08B92974> start = vector->f0;
    u32 size = static_cast<u32>(signed_of(finish - start) >> 3);
    put(game, frame.at(8u), size);
    u32 requested = count;
    if (0x1FFFFFFFu - size < count) {
        throw_length_error(game, text_08C9F600);
    }
    const u32 grow = word(game, size < requested ? count_slot : frame.at(8u));
    const u32 length = size + grow;
    u32 bytes = 0u;
    Ptr<Object_08B92974> block = 0u;
    Ptr<Object_08B92974> old_start = start;
    if (length < size) {
        bytes = 0xFFFFFFF8u;
    } else if (length != 0u) {
        bytes = length * 8u;
    }
    if (length < size || length != 0u) {
        block = gt_libc_malloc(game, bytes);
        old_start = vector->f0;
    }
    const u32 copied = uninitialized_copy_pairs(game, old_start, position, block);
    fill_n_pairs(game, copied, word(game, count_slot), value);
    const u32 inserted_end = word(game, count_slot) * 8u + copied;
    const Ptr<Object_08B8E770_1> new_finish = uninitialized_copy_pairs(game, position, vector->finish, inserted_end);
    func_08B8E584(game, vector->f0, vector->finish);
    const u32 storage_end = block + bytes;
    if (vector->f0 != 0u) {
        gt_libc_free(game, vector->f0);
    }
    vector->capacity = storage_end;
    vector->finish = new_finish;
    vector->f0 = block;
}

GT_FUNCTION(0x08B934E0u, func_08B934E0, Word, (Game &game)) {
    GT_FRAME(0x10u);
    {
        if (g_static_type_info_is_ready->is_initialized == 0u && static_cast<u32>(cxa_guard_acquire(game, pointer_cast<s8>(&g_static_type_info_is_ready))) != 0u) {
            g_08D752B0 = data_static_type_info_table;
            g_08D752AC = data_shared_type_name;
            g_static_type_info_record->f0 = 0u;
            cxa_guard_release(game, &g_static_type_info_is_ready);
        }
        return &g_static_type_info_record;
    }
}

GT_FUNCTION(0x08B93554u, free_memory_3, Void, (Game &game, u32 ptr)) {
    gt_libc_free(game, ptr);
}

GT_FUNCTION(0x08B93888u, Class_08CBF6E8_destroy, Word, (Game &game, Ptr<u32> self)) {
    *self = methods_08CBF6E8;
    return methods_08CBF6E8;
}

GT_FUNCTION(0x08B93898u, Class_08CBF6E8_destroy_and_free, Void, (Game &game, Ptr<u32> self)) {
    *self = methods_08CBF6E8;
    operator_delete(game, self);
}

GT_FUNCTION(0x08B938A8u, func_08B938A8, Word, (Game &game, Ptr<u32> self)) {
    *self = methods_08CBF6E8;
    return methods_08CBF6E8;
}

GT_FUNCTION(0x08B938B8u, func_08B938B8, Void, (Game &)) {
}

GT_FUNCTION(0x08B938C0u, func_08B938C0, Void, (Game &)) {
}

GT_FUNCTION(0x08B938C8u, func_08B938C8, Void, (Game &)) {
}

GT_FUNCTION(0x08B938D0u, func_08B938D0, Void, (Game &)) {
}

GT_FUNCTION(0x08B938D8u, func_08B938D8, Void, (Game &)) {
}

GT_FUNCTION(0x08B938E0u, func_08B938E0, Word, (Game &game, Ptr<u32> self)) {
    *self = methods_08CBF6A8;
    return methods_08CBF6A8;
}

GT_FUNCTION(0x08B938F0u, func_08B938F0, Void, (Game &game, Ptr<u32> self)) {
    *self = methods_08CBF6A8;
    operator_delete(game, self);
}

GT_FUNCTION(0x08B93978u, func_08B93978, Void, (Game &game, Ptr<u32> self)) {
    *self = methods_08CBF6E8;
    operator_delete(game, self);
}

GT_FUNCTION(0x08B93988u, func_08B93988, Word, (Game &game, Ptr<u32> self)) {
    *self = methods_08CBF6A8;
    return methods_08CBF6A8;
}

GT_FUNCTION(0x08B93998u, func_08B93998, Void, (Game &game, Ptr<u32> self)) {
    *self = methods_08CBF6A8;
    operator_delete(game, self);
}

GT_FUNCTION(0x08B939ECu, func_08B939EC, Void, (Game &)) {
}

GT_FUNCTION(0x08B939F4u, func_08B939F4, Void, (Game &)) {
}

GT_FUNCTION(0x08B939FCu, func_08B939FC, Word, (Game &)) {
    return 1u;
}

GT_FUNCTION(0x08B93A04u, func_08B93A04, Void, (Game &)) {
}

GT_FUNCTION(0x08B93A0Cu, func_08B93A0C, Void, (Game &)) {
}

GT_FUNCTION(0x08B93A14u, func_08B93A14, Void, (Game &)) {
}

GT_FUNCTION(0x08B93A1Cu, func_08B93A1C, Word, (Game &)) {
    return 0u;
}

GT_FUNCTION(0x08B93A24u, func_08B93A24, Void, (Game &game, Ptr<Object_0886B5A4> self, Ptr<Object_08854CAC> value)) {
    func_08B1FD24(game, self, pointer_cast<Object_08B1FD24_1>(value));
}

GT_FUNCTION(0x08B93A2Cu, Class_08CBF758_destroy, Word, (Game &game, Ptr<Object_08B93A2C> self)) {
    self->method_table = methods_08CBF758;
    return func_08B1FD74(game, pointer_cast<Object_08B1F928>(self));
}

GT_FUNCTION(0x08B93A3Cu, Class_08CBF758_destroy_and_free, Void, (Game &game, Ptr<Object_08B93A2C> self)) {
    self->method_table = methods_08CBF758;
    {
        GT_FRAME(0x10u);
        func_08B1FD74(game, pointer_cast<Object_08B1F928>(self));
    }
    operator_delete(game, self);
}

GT_FUNCTION(0x08B93A70u, Class_08CBF758_construct, Void, (Game &game, Ptr<Object_08B93A2C> self)) {
    GT_FRAME(0x10u);
    func_08B1FD44(game, pointer_cast<Object_08B1FD44>(self));
    self->method_table = methods_08CBF758;
}

GT_FUNCTION(0x08B93AA0u, func_08B93AA0, Void, (Game &game, Ptr<Object_0886AF24> self, Ptr<Object_0886BD50_1> clock)) {
    update_frame(game, self, clock);
}

GT_FUNCTION(0x08B93AA8u, func_08B93AA8, Word, (Game &game, Ptr<Object_0886BA50> self, Ptr<Object_0886BA50_1> a1)) {
    return apply_vector_to_target(game, self, a1);
}

// 0x08B93AB0: signed binary-tree lookup: walks the tree at self+8 comparing the node key at +0x10 with [object];
// v0 = the last node it moved left from, or 0 when the tree is empty.
GT_FUNCTION(0x08B93AB0u, find_lower_bound_node, Word, (Game &game, Ptr<Object_08B93AB0> self, Ptr<Object_08B93AB0_1> object)) {
    Ptr<Object_08B5F174> node = pointer_cast<Object_08B5F174>(self->tree.parent.root);
    Ptr<Object_08B5F174> result = address_of(self->tree);
    if (node != 0u) {
        const u32 key = object->key;
        for (;;) {
            if (static_cast<s32>(node->entry.f0) < static_cast<s32>(key)) {
                node = node->rightmost.f0;
            } else {
                result = node;
                node = node->leftmost.leftmost;
            }
            if (node == 0u) break;
        }
    }
    return result;
}

// 0x08B93AE8 (a0 = a tree header, a1 = a pointer to the key): the lower-bound walk of a binary tree (the key at node + 0x10,
// children at +8 and +0xC) and the address of the first node not below the key (a0 + 4 when the tree is empty). v0 = that.
GT_FUNCTION(0x08B93AE8u, find_lower_bound_node_2, Word, (Game &game, Ptr<Object_089BA6E8_2> self, Ptr<u32> a1)) {
    Ptr<Object_08B93AE8_result> position = address_of(self->member_list);
    Ptr<Object_08B93AE8_result> node = self->member_list.f4;
    if (node != 0u) {
        const s32 key = static_cast<s32>(*a1);
        while (node != 0u) {
            if (static_cast<s32>(node->key) < key) {
                node = node->fC;
            } else {
                position = node;
                node = node->f8;
            }
        }
    }
    return position;
}

// String_construct_characters(out, s, n): as String_from_text with func_08B93C20: out = func_08B93C20(s, end, n, s), end = s + gt_libc_strlen(s, -1) or -1 for a null
// s. Branches the routes do not take (checked against the asm by hand, reading the branch targets): a null string (end = -1).
GT_FUNCTION(0x08B93CD8u, String_construct_characters, Void, (Game &game, Ptr<Object_08B93CD8> out, Ptr<u8> s, u32 n)) {
    GT_FRAME(0x10u);
    u32 end = 0xFFFFFFFFu;
    if (s != 0u) end = s + gt_libc_strlen(game, s);
    const u32 answer = func_08B93C20(game, s, end);
    out->string_data = answer;
}

// free_tree_nodes_recursively(tree, node) / free_subtree(tree, node): see erase_tree (each calls itself).
// Branches the routes do not take (checked against the asm by hand, reading the branch targets): a null node (returns at once, v0 untouched).
GT_FUNCTION(0x08B93D3Cu, free_tree_nodes_recursively, Void, (Game &game, u32 tree, Ptr<Object_08B93D3C_1> node)) {
    if (node == 0u) return;
    GT_FRAME(0x10u);
    do {
        (void)free_tree_nodes_recursively(game, tree, node->child);
        const Ptr<Object_08B93D3C_1> next = node->next;
        gt_libc_free(game, node);
        node = next;
    } while (node != 0u);
}

} // namespace gt::game
