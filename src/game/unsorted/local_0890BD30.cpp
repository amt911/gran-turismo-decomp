// Functions that share the helpers of this file.
#include "gt/globals/08CA1.hpp"
#include "gt/globals/08CC5.hpp"
#include "gt/globals/08CD7.hpp"
#include "gt/globals/08D76.hpp"
#include "gt/types/0886.hpp"
#include "gt/types/08AF.hpp"
#include "gt/types/shared.hpp"
#include "gt/functions/0890.hpp"
#include "gt/functions/08AF.hpp"
#include "gt/functions/08B6.hpp"
#include "gt/functions/08B8.hpp"
#include "gt/functions/08BD.hpp"
#include "gt/game/typed.hpp"

#include <bit>

namespace gt::game {

using namespace structured;

namespace {

u32 allocate(Game &game, u32 size) {
    return static_cast<u32>(operator_new(game, size));
}

bool own_count_down(Game &game, u32 address) {
    const u32 old = word(game, address);
    put(game, address, old - 1u);
    return old == 1u;
}

void release_box(Game &game, u32 box) {
    if (box == 0u || !own_count_down(game, box + 4u)) return;
    const u32 table = word(game, box);
    const u32 destroy = word(game, table + 8u);
    (void)call_pointer(game, destroy, {box});
    if (!own_count_down(game, box + 8u)) return;
    const u32 weak_table = word(game, box);
    const u32 free_it = word(game, weak_table + 0xCu);
    (void)call_pointer(game, free_it, {box});
}

void build_static_once(Game &game, u32 guard, u32 instance, u32 vtable) {
    if (s8_at(game, guard) != 0) return;
    if (static_cast<u32>(cxa_guard_acquire(game, guard)) == 0u) return;
    if (instance != 0u) put(game, instance, vtable);
    cxa_guard_release(game, guard);
}

u32 make_box(Game &game, u32 vtable, u32 object) {
    const u32 box = allocate(game, 0x10u);
    put(game, box + 4u, 1u);
    put(game, box + 8u, 1u);
    put(game, box + 0xCu, object);
    put(game, box, vtable);
    return box;
}

u32 make_record_24(Game &game) {
    const u32 object = allocate(game, 0x24u);
    put(game, object + 4u, 0u);
    put(game, object + 8u, 0u);
    put(game, object + 0xCu, 0u);
    put(game, object, methods_08CD7080);
    put_float(game, object + 0x1Cu, 1.0F);
    put8(game, object + 0x20u, 1u);
    put8(game, object + 0x14u, 0u);
    put8(game, object + 0x15u, 0u);
    put(game, object + 0x18u, 0u);
    return object;
}

u32 make_record_14(Game &game, u32 pair) {
    const u32 object = allocate(game, 0x14u);
    put(game, object, methods_08CD70B0);
    put(game, object + 0xCu, 0u);
    put(game, object + 4u, 0u);
    put(game, object + 8u, 0u);
    make_shared_box(game, pair, object);
    return object;
}

} // namespace

// 0x0890BD30: see the file comment.
GT_FUNCTION(0x0890BD30u, construct_screen_component, Void, (Game &game, Ptr<Object_08869D04_1> self)) {
    GT_FRAME(0x100u);
    GT_LOCAL(Object_08AF188C_1, local_38, 0x38u);
    GT_LOCAL(u32, local_54, 0x54u);
    GT_LOCAL(Object_08AF188C_1, local_58, 0x58u);
    GT_LOCAL(Object_08AF188C_1, local_68, 0x68u);
    GT_LOCAL(u32, local_84, 0x84u);
    GT_LOCAL(Object_08AF188C_1, local_88, 0x88u);
    GT_LOCAL(u32, local_94, 0x94u);
    GT_LOCAL(Object_08AF188C_1, local_98, 0x98u);
    GT_LOCAL(Object_08AF188C_1, local_A8, 0xA8u);
    GT_LOCAL(Object_08AF188C_1, local_B8, 0xB8u);
    GT_LOCAL(Object_08AF188C_1, local_C8, 0xC8u);
    // 0x0890BD3C: this[0] = an 8-byte holder whose record Class_08CD7138_construct_2 builds.
    const Ptr<Object_08AF1068_1> holder = allocate(game, 8u);
    Class_08CD7138_construct_2(game, holder, 0u, 0u);
    self->root = holder;

    // 0x0890BD7C: this[4] = the static 0x08D769F0 behind the guard byte 0x08D769E8 (vtable 0x08CC56D8).
    build_static_once(game, data_screen_component_guard_2, table_screen_component_methods, methods_08CC56D8);
    self->table = table_screen_component_methods;

    // 0x0890BDC8: this[8] and this[0xC] zero; this[0x10] = a 0xC-byte table holder; this[0x14] = the static
    // 0x08D769F4 behind the same guard byte 0x08D769E0 (vtable 0x08CC5708).
    self->f8 = 0u;
    self->fC = 0u;
    const Ptr<Object_08AF11A0> holder10 = allocate(game, 0xCu);
    construct_list_state_holder(game, holder10);
    self->channels = holder10;
    build_static_once(game, data_08D769E0, table_screen_component_shared_methods, methods_08CC5708);
    self->shared_table_1 = table_screen_component_shared_methods;

    // 0x0890BE38: this[0x18]/this[0x1C] zero, this[0x20] = a second 0xC-byte holder, then the guard expanded again
    // for this[0x24] = the static 0x08D769F4.
    self->f18 = 0u;
    self->f1C = 0u;
    const Ptr<Object_08AF11A0> holder20 = allocate(game, 0xCu);
    construct_list_state_holder(game, holder20);
    self->target_slot.f0 = holder20;
    build_static_once(game, data_08D769E0, table_screen_component_shared_methods, methods_08CC5708);
    self->shared_table_2 = table_screen_component_shared_methods;

    // 0x0890BE9C: this[0x28] = a third 0xC-byte holder, this[0x2C] = the static again through a third expansion.
    const Ptr<Object_08AF11A0> holder28 = allocate(game, 0xCu);
    construct_list_state_holder(game, holder28);
    self->secondary_channels = holder28;
    build_static_once(game, data_08D769E0, table_screen_component_shared_methods, methods_08CC5708);
    self->shared_table_3 = table_screen_component_shared_methods;

    // 0x0890BEF0: the scalar members, then func_08AF11A0 on the table this[0x10] with handler 0x08CA1744.
    self->fE8 = 2u;
    self->count = 0u;
    self->shared = 0u;
    self->entry_count = 0u;
    self->fE0 = 0u;
    self->fE4 = 0u;
    self->fEC = 1.0F;
    self->fFC = 0u;
    self->f100 = 0u;
    func_08AF11A0(game, self->channels, text_08CA1744);

    // 0x0890BF40: a 0x24-byte record registered in this[0x10] (mask 0x20, value 0, flags 1/1) through two temporary
    // shared_ptrs: +0xC0 carries the record with box 0x08CC5738 (make_shared_box_3) and +0xC8 its counted copy.
    const Ptr<Object_08AF11A0> container10 = self->channels;
    const Ptr<Object_08AF2238> record6 = make_record_24(game);
    make_shared_box_3(game, frame.at(0xC0u), record6);
    copy_counted_pointer(game, pointer_cast<Object_08BDB2C0>(&local_C8), frame.at(0xC0u));
    append_pool_record(game, container10, &local_C8, 0x20u, 0u, 1u, 1u);
    release_box(game, local_C8.shared_value);
    release_box(game, word(game, frame.at(0xC4u)));

    // 0x0890C084: a 0x18-byte record (Class_08CD70E0_construct, vtable 0x08CD70E0) registered in this[0x10] (mask 8, value 0,
    // flags 1/1); box 0x08CC5780 at +0xB0, copy at +0xB8.
    const Ptr<Object_08AF23FC> record7 = allocate(game, 0x18u);
    Class_08CD70E0_construct(game, record7, 0u, 0u);
    make_shared_box_2(game, frame.at(0xB0u), record7);
    copy_counted_pointer(game, pointer_cast<Object_08BDB2C0>(&local_B8), frame.at(0xB0u));
    append_pool_record(game, container10, &local_B8, 8u, 0u, 1u, 1u);
    release_box(game, local_B8.shared_value);
    release_box(game, word(game, frame.at(0xB4u)));
    // 0x0890C1AC: the holder's bytes +0x311..+0x313 cleared, then func_08AF11A0 on this[0x20] with 0x08CA174C.
    fill_three_bytes(game, container10, 0u);
    func_08AF11A0(game, self->target_slot.f0, text_08CA174C);

    // 0x0890C1D0: another 0x24-byte record, this time in this[0x20] (mask 0x20, value 0, flags 1/1); box 0x08CC5738
    // at +0xA0, copy at +0xA8.
    const Ptr<Object_08AF11A0> container20 = self->target_slot.f0;
    const Ptr<Object_08AF2238> record8 = make_record_24(game);
    make_shared_box_3(game, frame.at(0xA0u), record8);
    copy_counted_pointer(game, pointer_cast<Object_08BDB2C0>(&local_A8), frame.at(0xA0u));
    append_pool_record(game, container20, &local_A8, 0x20u, 0u, 1u, 1u);
    release_box(game, local_A8.shared_value);
    release_box(game, word(game, frame.at(0xA4u)));

    // 0x0890C31C: a 0x28-byte record with vtable 0x08CD7068 (1.0 at +0x1C, 25.0 at +0x20, byte +0x24 = 0) in
    // this[0x20] (mask 0x20000, value 1, flags 1/1). Its box 0x08CC5750 is built by hand: pair +0x90, box +0x94,
    // the varargs hook ignore_variadic_arguments, the counted copy at +0x98.
    const Ptr<Object_08AF219C> record9 = allocate(game, 0x28u);
    record9->fC = 0u;
    record9->f8 = 0u;
    record9->f1C = 1.0F;
    record9->scale = 25.0F;
    record9->method_table = pointer_cast<Object_08BDB214_table>(methods_08CD7068);
    record9->f14 = 0u;
    record9->f15 = 0u;
    record9->f18 = 0.0f;
    record9->f24 = 0u;
    record9->f4 = 0u;
    put(game, frame.at(0x90u), record9);
    local_94 = make_box(game, methods_08CC5750, record9);
    ignore_variadic_arguments(game, address_of(local_94), record9, record9, 1u);
    copy_counted_pointer(game, pointer_cast<Object_08BDB2C0>(&local_98), frame.at(0x90u));
    append_pool_record(game, container20, &local_98, 0x20000u, 1u, 1u, 1u);
    release_box(game, local_98.shared_value);
    release_box(game, local_94);

    // 0x0890C4A8: a second 0x28-byte record, same vtable 0x08CD7068, floats 0xBB160000 / 0x3F7FFF00 / 25.0 and
    // byte +0x24 = 1, in this[0x20] (mask 0x40000, value 2, flags 0/0); pair +0x80, box 0x08CC5750 at +0x84,
    // copy at +0x88.
    const Ptr<Object_08AF219C> record10 = allocate(game, 0x28u);
    record10->fC = 0u;
    record10->f8 = 0u;
    record10->f4 = 0u;
    record10->f18 = std::bit_cast<float>(0xBB160000u);
    record10->f1C = std::bit_cast<float>(0x3F7FFF00u);
    record10->scale = 25.0F;
    record10->method_table = pointer_cast<Object_08BDB214_table>(methods_08CD7068);
    record10->f24 = 1u;
    record10->f14 = 0u;
    record10->f15 = 0u;
    put(game, frame.at(0x80u), record10);
    local_84 = make_box(game, methods_08CC5750, record10);
    ignore_variadic_arguments(game, address_of(local_84), record10, record10, 1u);
    copy_counted_pointer(game, pointer_cast<Object_08BDB2C0>(&local_88), frame.at(0x80u));
    append_pool_record(game, container20, &local_88, 0x40000u, 2u, 0u, 0u);
    release_box(game, local_88.shared_value);
    release_box(game, local_84);

    // 0x0890C63C: a 0x18-byte record (Class_08CD70E0_construct with both bytes zero) through append_shared_pool_record in this[0x20]
    // (mask 0x800, flags 1/1); box 0x08CC5780 at +0x70, copy at +0x78.
    const Ptr<Object_08AF23FC> record11 = allocate(game, 0x18u);
    Class_08CD70E0_construct(game, record11, 0u, 0u);
    make_shared_box_2(game, frame.at(0x70u), record11);
    copy_counted_pointer(game, frame.at(0x78u), frame.at(0x70u));
    append_shared_pool_record(game, container20, frame.at(0x78u), 0x800u, 1u, 1u);
    release_box(game, word(game, frame.at(0x7Cu)));
    release_box(game, word(game, frame.at(0x74u)));

    // 0x0890C764: the same 0x18-byte record through append_pool_record (mask 8, value 1, flags 1/1); box at +0x60,
    // copy at +0x68.
    const Ptr<Object_08AF23FC> record12 = allocate(game, 0x18u);
    Class_08CD70E0_construct(game, record12, 0u, 0u);
    make_shared_box_2(game, frame.at(0x60u), record12);
    copy_counted_pointer(game, pointer_cast<Object_08BDB2C0>(&local_68), frame.at(0x60u));
    append_pool_record(game, container20, &local_68, 8u, 1u, 1u, 1u);
    release_box(game, local_68.shared_value);
    release_box(game, word(game, frame.at(0x64u)));

    // 0x0890C890: a 0x20-byte record with vtable 0x08CD7098 (floats 0xBB160000 / 0x3F7FFF00, bytes +0x14/+0x15
    // zero) in this[0x20] (mask 1, value 2, flags 0/0); pair +0x50, box 0x08CC5768 at +0x54, copy at +0x58.
    const Ptr<Object_08AF22A4> record13 = allocate(game, 0x20u);
    record13->fC = 0u;
    record13->f8 = 0u;
    record13->f4 = 0u;
    record13->depth_min = std::bit_cast<float>(0xBB160000u);
    record13->depth_max = std::bit_cast<float>(0x3F7FFF00u);
    record13->method_table = pointer_cast<Object_08BDB238_table>(methods_08CD7098);
    record13->f14 = 0u;
    record13->f15 = 0u;
    put(game, frame.at(0x50u), record13);
    local_54 = make_box(game, methods_08CC5768, record13);
    ignore_variadic_arguments(game, address_of(local_54), record13, record13, 1u);
    copy_counted_pointer(game, pointer_cast<Object_08BDB2C0>(&local_58), frame.at(0x50u));
    append_pool_record(game, container20, &local_58, 1u, 2u, 0u, 0u);
    release_box(game, local_58.shared_value);
    release_box(game, local_54);

    // 0x0890CA18: a 0x18-byte record (Class_08CD70E0_construct with bytes +0x14/+0x15 = 1) through append_shared_pool_record (mask 0x10,
    // flags 0/0); box at +0x40, copy at +0x48.
    const Ptr<Object_08AF23FC> record14 = allocate(game, 0x18u);
    Class_08CD70E0_construct(game, record14, 1u, 1u);
    make_shared_box_2(game, frame.at(0x40u), record14);
    copy_counted_pointer(game, frame.at(0x48u), frame.at(0x40u));
    append_shared_pool_record(game, container20, frame.at(0x48u), 0x10u, 0u, 0u);
    release_box(game, word(game, frame.at(0x4Cu)));
    release_box(game, word(game, frame.at(0x44u)));

    // 0x0890CB40: a 0x14-byte record with vtable 0x08CD70B0 in this[0x20] (mask 0x10000, value 0, flags 1/1);
    // its box 0x08CC5798 (make_shared_box) at +0x30, copy at +0x38.
    const Ptr<Object_08AF23C0> record15 = make_record_14(game, frame.at(0x30u));
    copy_counted_pointer(game, pointer_cast<Object_08BDB2C0>(&local_38), frame.at(0x30u));
    append_pool_record(game, container20, &local_38, 0x10000u, 0u, 1u, 1u);
    release_box(game, local_38.shared_value);
    release_box(game, word(game, frame.at(0x34u)));

    // 0x0890CC70: the same 0x14-byte record through append_shared_pool_record (mask 0x400, flags 0/0); box at +0x20, copy at
    // +0x28. Then set_three_bytes(this[0x20], 0, 1, 1).
    const Ptr<Object_08AF23C0> record16 = make_record_14(game, frame.at(0x20u));
    copy_counted_pointer(game, frame.at(0x28u), frame.at(0x20u));
    append_shared_pool_record(game, container20, frame.at(0x28u), 0x400u, 0u, 0u);
    release_box(game, word(game, frame.at(0x2Cu)));
    release_box(game, word(game, frame.at(0x24u)));
    set_three_bytes(game, container20, 0u, 1u, 1u);

    // 0x0890CDAC: the same 0x14-byte record through append_shared_pool_record (mask 0x2000, flags 0/0); box at +0x10, copy at
    // +0x18. Then func_08AF11A0 on this[0x28] with 0x08CA1754.
    const Ptr<Object_08AF23C0> record17 = make_record_14(game, frame.at(0x10u));
    copy_counted_pointer(game, frame.at(0x18u), frame.at(0x10u));
    append_shared_pool_record(game, container20, frame.at(0x18u), 0x2000u, 0u, 0u);
    release_box(game, word(game, frame.at(0x1Cu)));
    release_box(game, word(game, frame.at(0x14u)));
    func_08AF11A0(game, self->secondary_channels, text_08CA1754);

    // 0x0890CEE8: the same 0x14-byte record through append_shared_pool_record (mask 0x2000, flags 0/0) in this[0x28]; box at
    // the frame base +0x0, copy at +0x8. Then the holder's bytes cleared and the final pass reset_all_channels_and_continue(this).
    const Ptr<Object_08AF11A0> container28 = self->secondary_channels;
    const Ptr<Object_08AF23C0> record18 = make_record_14(game, frame.at(0x0u));
    copy_counted_pointer(game, frame.at(0x8u), frame.at(0x0u));
    append_shared_pool_record(game, container28, frame.at(0x8u), 0x2000u, 0u, 0u);
    release_box(game, word(game, frame.at(0xCu)));
    release_box(game, word(game, frame.at(0x4u)));
    fill_three_bytes(game, container28, 0u);
    reset_all_channels_and_continue(game, self);
}

} // namespace gt::game
