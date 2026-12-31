// Structured rewrites of functions from 0889B4A8 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/globals/08C89.hpp"
#include "gt/globals/08CC2.hpp"
#include "gt/globals/08D75.hpp"
#include "gt/types/0889.hpp"
#include "gt/types/088A.hpp"
#include "gt/types/08BA.hpp"
#include "gt/types/shared.hpp"
#include "gt/functions/0889.hpp"
#include "gt/functions/088A.hpp"
#include "gt/functions/0891.hpp"
#include "gt/functions/0894.hpp"
#include "gt/functions/08AF.hpp"
#include "gt/functions/08B2.hpp"
#include "gt/functions/08B3.hpp"
#include "gt/functions/08B4.hpp"
#include "gt/functions/08B6.hpp"
#include "gt/functions/08BA.hpp"
#include "gt/game/typed.hpp"
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_0889B4A8 {

using namespace gt::game::structured;

namespace {

// Four predicates on the pair (first, second), packed as one byte: bit 0 comes from the first result itself, bits 1-3 say which others answered.
static u32 pair_flags_031(Runtime &rt, AllegrexContext &ctx, u32 first, u32 second) {
    const u32 base = call(rt, ctx, 0x088A4570u, {first, second});
    const u32 bit_1 = call(rt, ctx, 0x088A45B0u, {first, second}) != 0u ? 2u : 0u;
    const u32 bit_2 = call(rt, ctx, 0x088A45F0u, {first, second}) != 0u ? 4u : 0u;
    const u32 bit_3 = call(rt, ctx, 0x088A36C0u, {first, second}) != 0u ? 8u : 0u;
    return base | bit_1 | bit_2 | bit_3;
}

// Copies two shared pointers ({object, control block} each) from `from` to `to`, retaining both blocks.
static void copy_shared_pair_031(Runtime &rt, AllegrexContext &ctx, u32 to, u32 from) {
    for (u32 offset = 0u; offset < 0x10u; offset += 8u) {
        put(rt, to + offset, word(rt, from + offset));
        const u32 block = word(rt, from + offset + 4u);
        put(rt, to + offset + 4u, block);
        retain_block(rt, ctx, block);
    }
}

} // namespace

} // namespace st_0889B4A8
} // namespace gt::game

namespace gt::game {

using namespace structured;
using namespace st_0889B4A8;

// The body shared by 0x0889F010 and 0x0889F1DC.
static void construct_holder_031(Game &game, u32 value, u32 owner, u32 source_pair_a, u32 source_pair_b, u32 option_word, u32 skip_flag) {
    const u32 self = value;
    const u32 first = owner;
    const u32 source_a = source_pair_a;
    const u32 source_b = source_pair_b;
    const u32 option = option_word & 0xFFu;
    const u32 skip_last_step = skip_flag & 0xFFu;
    {
        GT_FRAME(0x30u);
        put(game, self, methods_08CC2420);
        copy_shared_pair_031(game.rt, game.ctx, self + 4u, source_a);
        copy_shared_pair_031(game.rt, game.ctx, self + 0x14u, source_b);
        const u32 item = static_cast<u32>(operator_new(game, 0x3Cu));
        RecursiveLock_reset(game, item);
        put(game, item + 0x2Cu, 0u);
        put8(game, item + 0x30u, 0u);
        put(game, item + 0x34u, 0u);
        put(game, item + 0x38u, 0u);
        put(game, self + 0x24u, item);
        create_object_and_load_resources(game, self + 0x28u, first, source_a, source_b, option, self + 0x24u);
        Class_08CC5810_construct(game, self + 0x30u);
        if (skip_last_step != 0u) return;
    }
    func_08911D80(game, self + 0x30u, self + 0x24u, source_a, first);
}

// Resizes the list at self+0x8E0 to the length the link at self+0x20 asks for, then rebinds the +0x68 objects of the link and of
// the holders at self+0x30, +0x40 and +0x50. Returns 1.
GT_FUNCTION(0x0889B4A8u, resize_list_and_rebind, Void, (Game &game, Ptr<Object_0889A100> self)) {
    GT_FRAME(0x30u);
    GT_LOCAL(Object_08BAC5AC_2, local_0, 0u);
    Ptr<Object_0889A100_link> link = self->link;
    if (link != 0u) {
        const Ptr<Object_0889A100_head> owner = link->owner;
        if (owner != 0u) {
            const Ptr<Object_08BAC46C> list = address_of(self->list);
            const Ptr<Object_08BAC354_1> end = list->end;
            const Ptr<Object_08BAC45C> begin = pointer_cast<Object_08BAC45C>(self->list.begin);
            const u32 wanted = owner->wanted_count;
            const u32 count = static_cast<u32>(signed_of(end - begin) >> 5);
            local_0.f1C = 0u;
            if (wanted < count) {
                erase_slot_range(game, list, begin + wanted * 32u, end);
            } else {
                insert_n_elements(game, list, end, wanted - count, &local_0);
            }
        }
    }

    link = self->link;
    if (link != 0u) {
        const Ptr<Object_0889A100_head> owner = link->owner;
        if (owner != 0u) {
            const Ptr<Object_08AF7FF8_1> child = owner->child;
            if (child != 0u) {
                initialize_playback_state(game, child->header, child, &g_playback_state, 0xEu);
                child->bytecode = address_of(self->bytecode);
            }
        }
    }

    const Ptr<Object_0889B4A8_holder> holder = self->holder;
    if (holder != 0u) {
        const Ptr<Object_08AF7FF8_1> child = holder->child;
        if (child != 0u) {
            initialize_playback_state(game, child->header, child, 0u, 0u);
            child->bytecode = self + 0xB14u;
        }
    }

    for (u32 index = 0u; index < 2u; ++index) {
        const Ptr<Object_0889B4A8_entry> entry = self->entries[index].f0;
        if (entry == 0u) continue;
        const Ptr<Object_08AF7FF8_1> child = entry->child;
        if (child != 0u) initialize_playback_state(game, child->header, child, 0u, 0u);
    }
}

// Builds a record on the stack from (first, second, x, y, the float) plus the flag bytes of (x, y) and of (y, x), and hands it
// to 0x0889D6B8 together with target (argument 4). Does nothing when target or x is null.
GT_FUNCTION(0x0889D738u, invoke_callbacks_with_pair_flags, Word, (Game &game, u32 value, u32 a1, u32 key_x, u32 key_y, Ptr<Object_0889D6B8> target, float amount)) {
    const u32 first = value;
    const u32 second = a1;
    const u32 x = key_x;
    const u32 y = key_y;
    GT_FRAME(0x50u);
    if (target == 0u) return first;
    put(game, frame.at(0u), first);
    put(game, frame.at(4u), second);
    put_float(game, frame.at(0x10u), amount);
    put(game, frame.at(8u), x);
    put(game, frame.at(0xCu), y);
    put8(game, frame.at(0x14u), 0u);
    put8(game, frame.at(0x15u), 0u);
    if (x == 0u) return first;
    put8(game, frame.at(0x14u), pair_flags_031(game.rt, game.ctx, x, y));
    if (y != 0u) put8(game, frame.at(0x15u), pair_flags_031(game.rt, game.ctx, y, x));
    return invoke_callbacks_locked(game, target, frame.at(0u));
}

// Creates a locked-heap object with room for `count` 8-byte slots and stores it in out[0]; out[1] gets the address of a
// lazily initialised static at 0x08D75F00.
GT_FUNCTION(0x0889DA58u, create_callback_list, Void, (Game &game, Ptr<Object_0889D8A0> out, u32 count)) {
    constexpr Ptr<s8> guard = &g_locked_callback_list_is_ready;
    constexpr Ptr<u32> holder = &g_locked_callback_list;
    GT_FRAME(0x10u);
    const Ptr<Object_0889D8A0_object> object = static_cast<u32>(operator_new(game, 0x34u));
    LightMutex_create(game, address_of(object->channel));
    object->channel.channel.f4 = count;
    object->channel.channel.waiters = 0u;
    object->channel.channel.head = 0u;
    gt_libc_page_heap_heap_lock(game, object);
    const u32 slots = object->channel.channel.f4;
    if (slots != 0u) {
        const Ptr<Object_0889D8A0_slot> table = static_cast<u32>(operator_new_array(game, slots * 8u));
        object->channel.channel.waiters = pointer_cast<Object_08B34748_answer>(table);
    }
    gt_libc_page_heap_heap_unlock(game, object);
    out->f0 = object;
    if (*guard == 0 && static_cast<u32>(cxa_guard_acquire(game, guard)) != 0u) {
        *holder = methods_08CC23F0;
        cxa_guard_release(game, pointer_cast<Object_08B64494>(guard));
    }
    out->holder = holder;
}

// Constructor: (self, first, source_a, source_b, option, skip_last_step). Keeps two shared pointers from each source and a
// new 0x3C-byte object at self+0x24, then starts self+0x30.
GT_FUNCTION(0x0889F010u, func_0889F010, Void, (Game &game, Ptr<Object_0889DB2C> self, u32 first, Ptr<Object_0889C2C0_2> source_a, Ptr<Object_0889C2C0_2> source_b, u32 option, u32 skip_last_step)) {
    construct_holder_031(game, self, first, source_a, source_b, option, skip_last_step);
}

// Constructor: (self, first, source_a, source_b, option, skip_last_step). Same code as 0x0889F010.
GT_FUNCTION(0x0889F1DCu, construct_shared_item_holder, Void, (Game &game, Ptr<Object_0889DB2C> self, u32 first, Ptr<Object_0889C2C0_2> source_a, Ptr<Object_0889C2C0_2> source_b, u32 option, u32 skip_last_step)) {
    construct_holder_031(game, self, first, source_a, source_b, option, skip_last_step);
}

// Interpolates entry `index` of the two tables of self (+8 and +0xC) with the weights self+0x10 / +0x14 into the two outputs;
// when the entries' type bytes differ, the second table's values are copied instead. Returns that type byte.
GT_FUNCTION(0x088A045Cu, Class_08CC2590_interpolate_table_entry, Word, (Game &game, Ptr<Object_0889FC80> self, u32 index, u32 out_vector, u32 out_triple)) {
    GT_FRAME(0x60u);
    GT_LOCAL(Object_08BAD978, local_30, 0x30u);
    const u32 offset = index * 32u + 0x4F0u;
    const Ptr<Object_088A045C_entry_b> entry_b = self->right_object + offset;
    const Ptr<Object_088A09DC_1> table_a = self->left_object;
    local_30.f0 = out_vector;
    const Ptr<Object_088A045C_entry_a> entry_a = table_a + offset;
    put(game, frame.at(0x34u), out_triple);
    const Ptr<Object_088A045C_key_b> key_b = address_of(entry_b->key);
    const Ptr<Object_088A045C_key_a> key_a = address_of(entry_a->key);
    if (key_a->f1C != key_b->f1C) {
        store_four_floats(game, &local_30, key_b);
        store_three_floats(game, frame.at(0x34u), entry_b + 0x18u);
    } else {
        for (u32 i = 0u; i < 4u; ++i) put(game, frame.at(i * 4u), key_a->f0[i]);
        for (u32 i = 0u; i < 4u; ++i) put(game, frame.at(0x10u + i * 4u), key_b->f0[i]);
        const float blend = self->right_weight;
        interpolate_and_normalize(game, frame.at(0x20u), frame.at(0u), frame.at(0x10u), blend);
        for (u32 i = 0u; i < 4u; ++i) {
            const u32 component = word(game, frame.at(0x20u + i * 4u));
            put(game, local_30.f0 + i * 4u, component);
        }
        const float weight_b = self->right_weight;
        const float weight_a = self->left_weight;
        for (u32 i = 0u; i < 3u; ++i) {
            const float from_a = entry_a->key.f10[i];
            const float from_b = entry_b->key.f10[i];
            const Ptr<float> out = word(game, frame.at(0x34u));
            out[i] = psp_mul(weight_a, from_a) + psp_mul(weight_b, from_b);
        }
    }
    return key_b->f1C;
}

// Restarts the object that entry `index` of the s16 table (self+0x10) names, if its enable byte is set and its virtual
// +0x7C agrees; the list at self+0x54 is told before and after.
GT_FUNCTION(0x088A1BC8u, Class_08CC2800_restart_entry_object, Word, (Game &game, Ptr<Object_08891080_2> value, u32 entry_index)) {
    u32 result = 0u;
    const Ptr<Object_08891080_2> self = value;
    const u32 index = entry_index;
    u32 list;
    {
        GT_FRAME(0x10u);
        const Ptr<Object_088AF0F8> observer = self->observer;
        if (observer != 0u) call_virtual(game, observer, 0x14u, {observer, index});
        const Ptr<s16> entry_address = address_of(self->slot_map[index]);
        const s32 slot = *entry_address;
        if (slot < 0) return entry_address;
        const u32 enabled = self->slot_flags[slot];
        if (enabled == 0u) return enabled;
        const Ptr<Object_088A3654> object = self->entries + static_cast<u32>(slot) * 1072u;
        if ((result = call_virtual(game, object, 0x7Cu, {object, static_cast<u32>(slot)}).v0) == 0u) return result;
        unmark_car_slot(game, self->world, index);
        call_virtual(game, object, 0xE0u, {object, 0u});
        put(game, object + 0x1E0u, 0u);
        object->sub_object.f190.matrix.state.f0 = 0u;
        list = self->world;
    }
    return release_entry_by_index(game, list, index);
}

} // namespace gt::game

