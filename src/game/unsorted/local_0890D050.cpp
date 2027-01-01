// Functions that share the helpers of this file.
#include "gt/globals/08CA1.hpp"
#include "gt/globals/08CC5.hpp"
#include "gt/globals/08CD7.hpp"
#include "gt/globals/08D76.hpp"
#include "gt/types/0886.hpp"
#include "gt/types/08AF.hpp"
#include "gt/types/08BD.hpp"
#include "gt/types/shared.hpp"
#include "gt/functions/0890.hpp"
#include "gt/functions/08AF.hpp"
#include "gt/functions/08B6.hpp"
#include "gt/functions/08B8.hpp"
#include "gt/functions/08BD.hpp"
#include "gt/game/typed.hpp"

namespace gt::game {

using namespace structured;

namespace {

u32 decrement(Game &game, u32 address) {
    const u32 old = word(game, address);
    put(game, address, old - 1u);
    return old;
}

void release(Game &game, u32 slot_address) {
    const u32 control = word(game, slot_address);
    if (control == 0u) return;
    if (decrement(game, control + 4u) != 1u) return;
    {
        const u32 vtable = word(game, control);
        call_pointer(game, word(game, vtable + 8u), {control});
    }
    if (decrement(game, control + 8u) != 1u) return;
    {
        const u32 vtable = word(game, control);
        call_pointer(game, word(game, vtable + 0xCu), {control});
    }
}

void init_static(Game &game, u32 guard, u32 object, u32 vtable) {
    if (s8_at(game, guard) != 0) return;
    if (static_cast<u32>(cxa_guard_acquire(game, guard)) == 0u) return;
    put(game, object, vtable);
    cxa_guard_release(game, guard);
}

u32 new_plain_item(Game &game, u32 item) {
    put(game, item + 0xCu, 0u);
    put(game, item + 8u, 0u);
    put(game, item, methods_08CD7080);
    put_float(game, item + 0x1Cu, 1.0f);
    put8(game, item + 0x20u, 1u);
    put(game, item + 4u, 0u);
    put8(game, item + 0x14u, 0u);
    put8(game, item + 0x15u, 0u);
    put(game, item + 0x18u, 0u);
    return item;
}

} // namespace

GT_FUNCTION(0x0890D050u, func_0890D050, Void, (Game &game, Ptr<Object_08869D04_1> self)) {
    GT_FRAME(0x100u);
    const Ptr<Object_08AF1068_1> root = static_cast<u32>(operator_new(game, 8u));
    Class_08CD7138_construct_2(game, root, 0u, 0u);
    self->root = root;
    init_static(game, data_screen_component_guard_2, table_screen_component_methods, methods_08CC56D8);
    self->table = table_screen_component_methods;
    self->f8 = 0u;
    self->fC = 0u;

    constexpr u32 kGuard = data_08D769E0;
    constexpr u32 kShared = table_screen_component_shared_methods;
    constexpr u32 kSharedVtable = methods_08CC5708;

    Ptr<Object_08AF11A0> list = static_cast<u32>(operator_new(game, 0xCu));
    construct_list_state_holder(game, list);
    self->channels = list;
    init_static(game, kGuard, kShared, kSharedVtable);
    self->shared_table_1 = kShared;
    self->f18 = 0u;
    self->f1C = 0u;

    list = static_cast<u32>(operator_new(game, 0xCu));
    construct_list_state_holder(game, list);
    self->target_slot.f0 = list;
    init_static(game, kGuard, kShared, kSharedVtable);
    self->shared_table_2 = kShared;

    list = static_cast<u32>(operator_new(game, 0xCu));
    construct_list_state_holder(game, list);
    self->secondary_channels = list;
    init_static(game, kGuard, kShared, kSharedVtable);

    const Ptr<Object_08AF11A0> first_list = self->channels;
    self->shared_table_3 = kShared;
    self->fE8 = 2u;
    self->count = 0u;
    self->shared = 0u;
    self->entry_count = 0u;
    self->fE0 = 0u;
    self->fE4 = 0u;
    self->fEC = 1.0f;
    self->fFC = 0u;
    self->f100 = 0u;
    func_08AF11A0(game, first_list, text_08CA1744);

    u32 owner;
    u32 item;

    owner = self->channels;
    item = new_plain_item(game, static_cast<u32>(operator_new(game, 0x24u)));
    make_shared_box_3(game, frame.at(0xC0u), item);
    copy_counted_pointer(game, frame.at(0xC8u), frame.at(0xC0u));
    append_pool_record(game, owner, frame.at(0xC8u), 0x20u, 0u, 1u, 1u);
    release(game, frame.at(0xCCu));
    release(game, frame.at(0xC4u));

    owner = self->channels;
    {
        u32 first = frame.at(0xB0u);
        u32 second = frame.at(0xB8u);
        const Ptr<Object_08AF23FC> item = static_cast<u32>(operator_new(game, 0x18u));
        Class_08CD70E0_construct(game, item, 0u, 0u);
        make_shared_box_2(game, first, item);
        copy_counted_pointer(game, second, first);
    }
    append_pool_record(game, owner, frame.at(0xB8u), 8u, 0u, 1u, 1u);
    release(game, frame.at(0xBCu));
    release(game, frame.at(0xB4u));

    fill_three_bytes(game, self->channels, 0u);
    func_08AF11A0(game, self->target_slot.f0, text_08CA174C);

    owner = self->target_slot.f0;
    item = static_cast<u32>(operator_new(game, 0x24u));
    new_plain_item(game, item);
    make_shared_box_3(game, frame.at(0xA0u), item);
    copy_counted_pointer(game, frame.at(0xA8u), frame.at(0xA0u));
    append_pool_record(game, owner, frame.at(0xA8u), 0x20u, 0u, 1u, 1u);
    release(game, frame.at(0xACu));
    release(game, frame.at(0xA4u));

    owner = self->target_slot.f0;
    item = static_cast<u32>(operator_new(game, 0x28u));
    Ptr<Object_08AF219C>(item)->fC = 0u;
    Ptr<Object_08AF219C>(item)->f8 = 0u;
    Ptr<Object_08AF219C>(item)->f1C = 1.0f;
    Ptr<Object_08AF219C>(item)->scale = 25.0f;
    Ptr<Object_08AF219C>(item)->method_table = pointer_cast<Object_08BDB214_table>(methods_08CD7068);
    Ptr<Object_08AF219C>(item)->f4 = 0u;
    Ptr<Object_08AF219C>(item)->f14 = 0u;
    Ptr<Object_08AF219C>(item)->f15 = 0u;
    Ptr<Object_08AF219C>(item)->f18 = 0.0f;
    Ptr<Object_08AF219C>(item)->f24 = 0u;
    put(game, frame.at(0x90u), item);
    {
        u32 slot_address = frame.at(0x94u);
        const Ptr<Object_08BDB214> control = static_cast<u32>(operator_new(game, 0x10u));
        control->f4 = 1u;
        control->f8 = 1u;
        control->child = item;
        control->method_table = methods_08CC5750;
        put(game, slot_address, control);
        ignore_variadic_arguments(game, slot_address, item, item, 1u);
    }
    copy_counted_pointer(game, frame.at(0x98u), frame.at(0x90u));
    append_pool_record(game, owner, frame.at(0x98u), 0x20000u, 1u, 1u, 1u);
    release(game, frame.at(0x9Cu));
    release(game, frame.at(0x94u));

    owner = self->target_slot.f0;
    item = static_cast<u32>(operator_new(game, 0x28u));
    Ptr<Object_08AF219C>(item)->fC = 0u;
    Ptr<Object_08AF219C>(item)->f8 = 0u;
    Ptr<Object_08AF219C>(item)->f18 = float_of(0xBB160000u);
    Ptr<Object_08AF219C>(item)->f1C = float_of(0x3F7FFF00u);
    Ptr<Object_08AF219C>(item)->scale = 25.0f;
    Ptr<Object_08AF219C>(item)->method_table = pointer_cast<Object_08BDB214_table>(methods_08CD7068);
    Ptr<Object_08AF219C>(item)->f24 = 1u;
    Ptr<Object_08AF219C>(item)->f4 = 0u;
    Ptr<Object_08AF219C>(item)->f14 = 0u;
    Ptr<Object_08AF219C>(item)->f15 = 0u;
    put(game, frame.at(0x80u), item);
    {
        u32 slot_address = frame.at(0x84u);
        const Ptr<Object_08BDB214> control = static_cast<u32>(operator_new(game, 0x10u));
        control->f4 = 1u;
        control->f8 = 1u;
        control->child = item;
        control->method_table = methods_08CC5750;
        put(game, slot_address, control);
        ignore_variadic_arguments(game, slot_address, item, item, 1u);
    }
    copy_counted_pointer(game, frame.at(0x88u), frame.at(0x80u));
    append_pool_record(game, owner, frame.at(0x88u), 0x40000u, 2u, 0u, 0u);
    release(game, frame.at(0x8Cu));
    release(game, frame.at(0x84u));

    owner = self->target_slot.f0;
    {
        u32 first = frame.at(0x70u);
        u32 second = frame.at(0x78u);
        const Ptr<Object_08AF23FC> item = static_cast<u32>(operator_new(game, 0x18u));
        Class_08CD70E0_construct(game, item, 0u, 0u);
        make_shared_box_2(game, first, item);
        copy_counted_pointer(game, second, first);
    }
    append_shared_pool_record(game, owner, frame.at(0x78u), 0x800u, 1u, 1u);
    release(game, frame.at(0x7Cu));
    release(game, frame.at(0x74u));

    owner = self->target_slot.f0;
    {
        u32 first = frame.at(0x60u);
        u32 second = frame.at(0x68u);
        const Ptr<Object_08AF23FC> item = static_cast<u32>(operator_new(game, 0x18u));
        Class_08CD70E0_construct(game, item, 0u, 0u);
        make_shared_box_2(game, first, item);
        copy_counted_pointer(game, second, first);
    }
    append_pool_record(game, owner, frame.at(0x68u), 8u, 1u, 1u, 1u);
    release(game, frame.at(0x6Cu));
    release(game, frame.at(0x64u));

    owner = self->target_slot.f0;
    item = static_cast<u32>(operator_new(game, 0x20u));
    Ptr<Object_08AF22A4>(item)->fC = 0u;
    Ptr<Object_08AF22A4>(item)->f8 = 0u;
    Ptr<Object_08AF22A4>(item)->f4 = 0u;
    Ptr<Object_08AF22A4>(item)->depth_min = float_of(0xBB160000u);
    Ptr<Object_08AF22A4>(item)->depth_max = float_of(0x3F7FFF00u);
    Ptr<Object_08AF22A4>(item)->method_table = pointer_cast<Object_08BDB238_table>(methods_08CD7098);
    Ptr<Object_08AF22A4>(item)->f14 = 0u;
    Ptr<Object_08AF22A4>(item)->f15 = 0u;
    put(game, frame.at(0x50u), item);
    {
        u32 slot_address = frame.at(0x54u);
        const Ptr<Object_08BDB238> control = static_cast<u32>(operator_new(game, 0x10u));
        control->f4 = 1u;
        control->f8 = 1u;
        control->child = item;
        control->method_table = methods_08CC5768;
        put(game, slot_address, control);
        ignore_variadic_arguments(game, slot_address, item, item, 1u);
    }
    copy_counted_pointer(game, frame.at(0x58u), frame.at(0x50u));
    append_pool_record(game, owner, frame.at(0x58u), 1u, 2u, 0u, 0u);
    release(game, frame.at(0x5Cu));
    release(game, frame.at(0x54u));

    owner = self->target_slot.f0;
    {
        u32 first = frame.at(0x40u);
        u32 second = frame.at(0x48u);
        const Ptr<Object_08AF23FC> item = static_cast<u32>(operator_new(game, 0x18u));
        Class_08CD70E0_construct(game, item, 1u, 1u);
        make_shared_box_2(game, first, item);
        copy_counted_pointer(game, second, first);
    }
    append_shared_pool_record(game, owner, frame.at(0x48u), 0x10u, 0u, 0u);
    release(game, frame.at(0x4Cu));
    release(game, frame.at(0x44u));

    owner = self->target_slot.f0;
    {
        u32 first = frame.at(0x30u);
        u32 second = frame.at(0x38u);
        const Ptr<Object_08AF23C0> item = static_cast<u32>(operator_new(game, 0x14u));
        item->method_table = methods_08CD70B0;
        item->fC = 0u;
        item->f4 = 0u;
        item->f8 = 0u;
        make_shared_box(game, first, item);
        copy_counted_pointer(game, second, first);
    }
    append_pool_record(game, owner, frame.at(0x38u), 0x10000u, 0u, 1u, 1u);
    release(game, frame.at(0x3Cu));
    release(game, frame.at(0x34u));

    owner = self->target_slot.f0;
    {
        u32 first = frame.at(0x20u);
        u32 second = frame.at(0x28u);
        const Ptr<Object_08AF23C0> item = static_cast<u32>(operator_new(game, 0x14u));
        item->method_table = methods_08CD70B0;
        item->fC = 0u;
        item->f4 = 0u;
        item->f8 = 0u;
        make_shared_box(game, first, item);
        copy_counted_pointer(game, second, first);
    }
    append_shared_pool_record(game, owner, frame.at(0x28u), 0x400u, 0u, 0u);
    release(game, frame.at(0x2Cu));
    release(game, frame.at(0x24u));

    set_three_bytes(game, self->target_slot.f0, 0u, 1u, 1u);

    owner = self->target_slot.f0;
    {
        u32 first = frame.at(0x10u);
        u32 second = frame.at(0x18u);
        const Ptr<Object_08AF23C0> item = static_cast<u32>(operator_new(game, 0x14u));
        item->method_table = methods_08CD70B0;
        item->fC = 0u;
        item->f4 = 0u;
        item->f8 = 0u;
        make_shared_box(game, first, item);
        copy_counted_pointer(game, second, first);
    }
    append_shared_pool_record(game, owner, frame.at(0x18u), 0x2000u, 0u, 0u);
    release(game, frame.at(0x1Cu));
    release(game, frame.at(0x14u));

    func_08AF11A0(game, self->secondary_channels, text_08CA1754);

    owner = self->secondary_channels;
    {
        u32 first = frame.at(0u);
        u32 second = frame.at(8u);
        const Ptr<Object_08AF23C0> item = static_cast<u32>(operator_new(game, 0x14u));
        item->method_table = methods_08CD70B0;
        item->fC = 0u;
        item->f4 = 0u;
        item->f8 = 0u;
        make_shared_box(game, first, item);
        copy_counted_pointer(game, second, first);
    }
    append_shared_pool_record(game, owner, frame.at(8u), 0x2000u, 0u, 0u);
    release(game, frame.at(0xCu));
    release(game, frame.at(4u));

    fill_three_bytes(game, self->secondary_channels, 0u);
    reset_all_channels_and_continue(game, self);
}

} // namespace gt::game
