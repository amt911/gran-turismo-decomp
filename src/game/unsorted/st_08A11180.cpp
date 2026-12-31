// Structured rewrites of functions from 08A11180 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/globals/08C8E.hpp"
#include "gt/globals/08CA9.hpp"
#include "gt/globals/08D74.hpp"
#include "gt/types/0880.hpp"
#include "gt/types/08A1.hpp"
#include "gt/types/08AC.hpp"
#include "gt/types/shared.hpp"
#include "gt/functions/0896.hpp"
#include "gt/functions/089A.hpp"
#include "gt/functions/089B.hpp"
#include "gt/functions/08A1.hpp"
#include "gt/functions/08A5.hpp"
#include "gt/functions/08A7.hpp"
#include "gt/functions/08AC.hpp"
#include "gt/functions/08B1.hpp"
#include "gt/functions/08B2.hpp"
#include "gt/functions/08B3.hpp"
#include "gt/functions/08B6.hpp"
#include "gt/functions/08B8.hpp"
#include "gt/functions/08C1.hpp"
#include "gt/game/typed.hpp"
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_08A11180 {

using namespace gt::game::structured;

namespace {

// Copies the word pair at `source` (a table that starts at 0x08C8E180) to its mirror slot in the frame; returns the pair.
static std::pair<u32, u32> copy_pair_084(Runtime &rt, const GuestFrame &frame, u32 source) {
    const u32 low = word(rt, source);
    const u32 high = word(rt, source + 4u);
    const u32 slot = frame.at(source - method_08C8E178);
    put(rt, slot, low);
    put(rt, slot + 4u, high);
    return {low, high};
}

// Registers a binding that takes two stack copies of consecutive table pairs (`source` and the one below it).
static void bind_two_pairs_084(Runtime &rt, AllegrexContext &ctx, const GuestFrame &frame, u32 function, u32 object, u32 name,
                               u32 source) {
    const u32 first_high = copy_pair_084(rt, frame, source).second;
    const u32 second_high = copy_pair_084(rt, frame, source - 8u).second;
    call(rt, ctx, function,
         {object, name, frame.at(source - method_08C8E178), frame.at(source - method_08C8E180), first_high, second_high});
}

} // namespace

} // namespace st_08A11180
} // namespace gt::game

namespace gt::game {

using namespace structured;
using namespace st_08A11180;

// Script-binding setup of the object in a0: asks its virtual +0x108 for a name, swaps the weak handle at +0x38 and
// registers the object's named members and handlers.
GT_FUNCTION(0x08A11180u, mActor_register_members, Word, (Game &game, Ptr<Object_08808D54> object)) {
    Frame frame(game, 0x100u);
    const u32 name_slot = frame.at(4u);
    const u32 method = object->method_table->registration_method;
    String_from_text(game, name_slot, text_08CA97A4, frame.at(1u));
    call_pointer(game, method, {object, name_slot});

    const u32 text = word(game, name_slot);
    const u32 rep = text - 0xCu;
    if (rep != &g_empty_string_sentinel) {
        const s32 uses = signed_of(exchange_and_add(game, text - 4u, 0xFFFFFFFFu));
        if (uses <= 0) String_free_block(game, rep);
    }

    const Ptr<Object_08808D54> handle = mNode_the_class(game);
    if (handle != 0u) gt_core_object_retain_weak(game, handle);
    const Ptr<Object_08808D54> previous = word(game, object + 0x38u);
    if (previous != 0u) gt_core_object_release_weak(game, previous);
    put(game, object + 0x38u, handle);

    static constexpr u32 value_names[] = {text_08CA97C4, text_08CA95FC, text_08CA960C, text_08CA97D0, text_08CA97D8,
                                          text_08CA9614, text_08CA961C, text_08CA97E0, text_08CA97E8, text_08CA97F4};
    u32 source = data_08C8E260;
    for (const u32 name : value_names) {
        const auto [low, high] = copy_pair_084(game, frame, source);
        register_native_void_method(game, object, name, frame.at(source - method_08C8E178));
        source -= 8u;
    }

    bind_two_pairs_084(game.rt, game.ctx, frame, 0x08C14C48u, object, text_08CA96BC, method_08C8E210);
    bind_two_pairs_084(game.rt, game.ctx, frame, 0x08C14C48u, object, text_08CA96D4, method_08C8E200);
    bind_two_pairs_084(game.rt, game.ctx, frame, 0x08C14F40u, object, text_08CA96E4, method_08C8E1F0);
    bind_two_pairs_084(game.rt, game.ctx, frame, 0x08C14F40u, object, text_08CA96FC, method_08C8E1E0);
    register_attribute_with_one_handler(game, object, text_08CA97FC, 0x08A10358u, 0u);
    register_attribute_with_one_handler(game, object, text_08CA9808, 0x08A103E0u, 0u);
    bind_two_pairs_084(game.rt, game.ctx, frame, 0x08C14DC4u, object, text_08CA9814, method_08C8E1D0);
    bind_two_pairs_084(game.rt, game.ctx, frame, 0x08C14DC4u, object, text_08CA9824, method_08C8E1C0);
    bind_two_pairs_084(game.rt, game.ctx, frame, 0x08C14DC4u, object, text_08CA9834, method_08C8E1B0);
    bind_two_pairs_084(game.rt, game.ctx, frame, 0x08C14DC4u, object, text_08CA9844, method_08C8E1A0);
    register_attribute(game, object, text_08CA9604, 0x08A10468u, 0x08A10468u);
    bind_two_pairs_084(game.rt, game.ctx, frame, 0x08C14C48u, object, text_08CA9854, data_08C8E190);
    const auto [low, high] = copy_pair_084(game, frame, method_08C8E180);
    return register_actor_property_with_pair(game, object, text_08CA985C, 0u, frame.at(8u));
}

// Event handler: when a2 is 2, builds three holders from a3, stores the first field into the target's +0x1C and swaps
// the target's weak handle at +0x20.
GT_FUNCTION(0x08A11A98u, assign_target_value_and_weak_handle, Word, (Game &game, u32, u32 target_reference, u32 kind, Ptr<Object_08A11A98_3> source)) {
    GT_FRAME(0x30u);
    if (kind != 2u) {
        return 2u;
    }
    GT_LOCAL(u32, target_holder, 0u);
    GT_LOCAL(u32, value_holder, 4u);
    GT_LOCAL(u32, handle_holder, 8u);
    mActivateEvent_holder_from_2(game, address_of(target_holder), target_reference);
    mRenderContext_holder_from(game, &value_holder, pointer_cast<Object_089AB2C4_1>(source));
    mWidget_holder_from(game, address_of(handle_holder), address_of(source->weak_handle));

    u32 target = target_holder;
    u32 value = value_holder;
    if (target == 0u) {
        gt_core_null_object_check(game);
        value = value_holder;
    }
    Ptr<Object_08A11A98_target>(target)->f1C = value;

    target = target_holder;
    u32 handle = handle_holder;
    if (target == 0u) {
        gt_core_null_object_check(game);
        handle = handle_holder;
    }
    if (handle != 0u) gt_core_object_retain_weak(game, handle);
    const u32 previous = Ptr<Object_08A11A98_target_v2>(target)->f20;
    if (previous != 0u) gt_core_object_release_weak(game, previous);
    Ptr<Object_08A11A98_target_v2>(target)->f20 = handle;
    gt_core_holder_destroy(game, &handle_holder);
    gt_core_holder_destroy(game, &value_holder);
    return gt_core_holder_destroy(game, &target_holder);
}

// Script-binding setup of the object in a0: asks its virtual +0x108 for a name, replaces the weak handle at +0x38 and
// installs two (name, getter, setter) bindings.
GT_FUNCTION(0x08A123E8u, mStream_register_members, Word, (Game &game, Ptr<Object_08808D54> object)) {
    GT_FRAME(0x20u);
    const u32 name_slot = frame.at(4u);
    const u32 method = object->method_table->registration_method;
    String_from_text(game, name_slot, text_08CA9930, frame.at(1u));
    call_pointer(game, method, {object, name_slot});

    const u32 text = word(game, name_slot);
    const u32 rep = text - 0xCu;
    if (rep != &g_empty_string_sentinel) {
        const s32 uses = signed_of(exchange_and_add(game, text - 4u, 0xFFFFFFFFu));
        if (uses <= 0) String_free_block(game, rep);
    }

    const Ptr<Object_08808D54> handle = hObject_the_class(game);
    if (handle != 0u) gt_core_object_retain_weak(game, handle);
    const Ptr<Object_08808D54> previous = word(game, object + 0x38u);
    if (previous != 0u) gt_core_object_release_weak(game, previous);
    put(game, object + 0x38u, handle);
    register_attribute(game, object, text_08CA997C, 0x08A122E0u, 0x08A12218u);
    return register_attribute(game, object, text_08CA9988, 0x08A12364u, 0x08A12190u);
}

// Loads something for `this` (a0) from the request in a1: builds or looks up a buffer and hands it to virtual +0x1C.
// Returns 1 when accepted (or when the work is only started), 0 otherwise.
GT_FUNCTION(0x08A12658u, Class_08CD03E0_load_by_request, Word, (Game &game, Ptr<Object_08A1256C> self, Ptr<u32> request)) {
    GT_FRAME(0xA0u);
    GT_LOCAL(u8, owned_flag, 0u);
    GT_LOCAL(u32, size_slot, 4u);
    u32 buffer;
    if (self->f10 != 0u) {
        if (self->f11 == 0u) {
            queue_named_target(game, request, self);
            create_pending_singleton(game);
            return 1u;
        }
        const u32 built = frame.at(0x50u);
        const u32 record = frame.at(8u);
        request_file_with_zero_pair_2(game, built, *request, 1u);
        for (u32 offset = 0u; offset < 0x3Cu; offset += 4u) put(game, record + offset, word(game, built + offset));
        if (word(game, record) != 0u) {
            return 0u;
        }
        buffer = word(game, record + 0x20u);
        size_slot = word(game, record + 0x10u);
        owned_flag = 1u;
    } else {
        const Ptr<Object_0880BEB0_1> archive = self->archive;
        if (archive == 0u) {
            return 0u;
        }
        buffer = lookup_unit_entry_by_key(game, archive, request, &owned_flag, &size_slot);
        if (buffer == 0u) {
            return 0u;
        }
    }
    if (call_virtual(game, self, 0x1Cu, {self, buffer, size_slot, owned_flag}).v0 != 0u) {
        return 1u;
    }
    if (owned_flag != 0u) gt_libc_free(game, buffer);
    return 0u;
}

// Orders two records (a0, a1): by the word at +4, then by the ratios (+8 * +0xC) / +0x10, cross-multiplied. Returns 0
// when a0 comes first, 1 otherwise. 0x08A128FC first works on a stack copy of a1.
GT_FUNCTION(0x08A129ECu, is_not_before_advanced, Word, (Game &game, Ptr<Object_08A128E0> record, Ptr<Object_08A128E0> other)) {
    GT_FRAME(0x30u);
    GT_LOCAL(Object_08A128E0, copy, 0u);
    const u32 field_0 = other->f0;
    const u32 field_4 = other->f4;
    const u32 field_C = other->fC;
    const u32 field_10 = other->limit;
    const u32 field_8 = other->f8;
    copy.f0 = field_0;
    copy.f4 = field_4;
    copy.fC = field_C;
    copy.f8 = field_8;
    copy.limit = field_10;
    advance_wrapping_accumulator(game, &copy);

    const u32 key = record->f4;
    const u32 other_key = copy.f4;
    if (key < other_key) {
        return 0u;
    }
    if (other_key < key) {
        return 1u;
    }
    const u64 product = static_cast<u64>(record->f8) * record->fC;
    const u64 other_product = static_cast<u64>(copy.f8) * copy.fC;
    const u64 left = product * copy.limit;
    const u64 right = other_product * record->limit;
    return left < right ? 0u : 1u;
}

// Allocates and clears the work memory of the object in a0, sized by the rate at +0x1B8, splits it into three areas and
// initialises the queues and the device that use them.
GT_FUNCTION(0x08A12E88u, initialize_work_memory, Void, (Game &game, Ptr<Object_08A12AE0> object)) {
    u32 ring_area;
    {
        GT_FRAME(0x20u);
        const u32 rate = word(game, object + 0x1B8u);
        put(game, object + 0x54u, 0x110u);
        const u32 first_size = (rate * 20u + 0x3Fu) & ~0x3Fu;
        const u32 second_size = rate * 0x88000u;
        const u32 total = first_size + second_size + 0x00100400u;
        object->lock.node.f8.interrupt_state = 0x1E0u;
        put(game, object + 0x50u, 0x200u);
        put(game, object + 0x4Cu, 0x110u);
        put(game, object + 0x1BCu, 0x00088000u);
        const Ptr<Object_08ACCF00> allocated = allocate_aligned_with_retry(game, 0x40u, total);
        object->lock.node.f8.count = allocated;
        gt_libc_memset(game, pointer_cast<u8>(allocated), 0u, total);

        const Ptr<Object_08ACCF00> block = object->lock.node.f8.count;
        const u32 count = word(game, object + 0x1B8u);
        const Ptr<u8> second_area = block + first_size;
        ring_area = second_area + second_size;
        set_buffer(game, object + 0x5Cu, block, 0x14u, count);
        put(game, object + 0x58u, second_area);
        set_buffer(game, object + 0xA0u, ring_area, 0x2008u, 0x80u);
        initialize_entries_with_slices(game, block, word(game, object + 0x1B8u), word(game, object + 0x58u), word(game, object + 0x1BCu));
    }
    clear_buffer_and_entry_words(game, ring_area, 0x80u, 0u, 0x2000u);
}

// Sets the flag byte (flag_word) at +0x1F4 of the object in a0, clearing +0x1F5 with it, between 0x08B34888 and 0x08B34B24 on
// its member at +0x10.
GT_FUNCTION(0x08A13604u, set_first_status_flag, Void, (Game &game, Ptr<Object_08A13604> self, u32 flag_word)) {
    const u32 flag = flag_word & 0xFFu;
    const Ptr<Object_08ACD404_1> guard = address_of(self->lock);
    {
        GT_FRAME(0x10u);
        RecursiveLock_acquire(game, guard);
        self->first_status_flag = flag;
        if (flag == 0u) self->f1F5 = 0u;
    }
    RecursiveLock_release(game, guard);
}

// Returns the byte at +0x1F7 of the object in a0, read between 0x08B34888 and 0x08B34B24 on its member at +0x10.
GT_FUNCTION(0x08A13A30u, Class_08CD0418_read_locked_flag_byte, Word, (Game &game, Ptr<Object_08A12AE0> self)) {
    const Ptr<Object_08ACD404_1> guard = address_of(self->lock);
    GT_FRAME(0x10u);
    RecursiveLock_acquire(game, guard);
    const u32 value = u8_at(game, self + 0x1F7u);
    RecursiveLock_release(game, guard);
    return value;
}

// Passes the amount in f12 to 0x08ACD174 for the member at +0x240 when the byte at +0x1F6 is set, between 0x08B34888
// and 0x08B34B24 on the member at +0x10.
GT_FUNCTION(0x08A13A7Cu, Class_08CD0418_set_entry_values_if_enabled, Word, (Game &game, Ptr<Object_08A12AE0> self, float amount)) {
    const Ptr<Object_08ACD404_1> guard = address_of(self->lock);
    {
        GT_FRAME(0x20u);
        RecursiveLock_acquire(game, guard);
        const u32 enabled = u8_at(game, self + 0x1F6u);
        if (enabled != 0u) set_all_entry_values(game, address_of(self->stream_control), amount);
    }
    return static_cast<u32>(RecursiveLock_release(game, guard));
}

} // namespace gt::game
