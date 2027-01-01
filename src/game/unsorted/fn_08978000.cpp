// Functions from 08978000 on, in address order.
#include "gt/globals/08C8B.hpp"
#include "gt/globals/08CA2.hpp"
#include "gt/globals/08CA3.hpp"
#include "gt/globals/08CBB.hpp"
#include "gt/globals/08CF6.hpp"
#include "gt/globals/08D74.hpp"
#include "gt/types/08BE.hpp"
#include "gt/types/0880.hpp"
#include "gt/types/0897.hpp"
#include "gt/types/shared.hpp"
#include "gt/functions/0896.hpp"
#include "gt/functions/0897.hpp"
#include "gt/functions/089A.hpp"
#include "gt/functions/089B.hpp"
#include "gt/functions/089C.hpp"
#include "gt/functions/089D.hpp"
#include "gt/functions/08A4.hpp"
#include "gt/functions/08A5.hpp"
#include "gt/functions/08A6.hpp"
#include "gt/functions/08A7.hpp"
#include "gt/functions/08B1.hpp"
#include "gt/functions/08B2.hpp"
#include "gt/functions/08B3.hpp"
#include "gt/functions/08B4.hpp"
#include "gt/functions/08B5.hpp"
#include "gt/functions/08B6.hpp"
#include "gt/functions/08B8.hpp"
#include "gt/functions/08BE.hpp"
#include "gt/game/typed.hpp"

namespace gt::game {

using namespace structured;

GT_FUNCTION(0x08978000u, mUpdateContext_holder_from, Void, (Game &game, Ptr<u32> out, u32 source)) {
    Holder_copy(game, out, &g_empty_holder);  // a holder that holds nothing
    mUpdateContext_take_or_empty(game, out, source);
}

// 0x08978040: the 0x08CF6ED8 selection, then the assign tail.
GT_FUNCTION(0x08978040u, mUpdateContext_holder_from_2, Word, (Game &game, Ptr<u32> self, u32 handle)) {
    {
        GT_FRAME(0x10u);
        Holder_copy(game, self, &g_empty_holder);
    }
    return mUpdateContext_take_or_empty(game, self, handle);
}

// 0x0897851C (a0 = self): two intrusive list heads at +0x184 and +0x18C, each initialised by 0x08BEDDC4 and made its own
// successor. v0 is the second call's.
GT_FUNCTION(0x0897851Cu, reset_two_holder_lists, Void, (Game &game, Ptr<Object_089771F4> self)) {
    const Ptr<Object_08BEDDC4> first = address_of(self->first_list);
    const Ptr<Object_08BEDDC4> second = address_of(self->second_list);
    GT_FRAME(0x10u);
    clear_reset_holder_list(game, first);
    self->first_list.next = pointer_cast<Object_08BEDDC4_next>(first);
    first->prev = first;
    clear_reset_holder_list(game, second);
    self->second_list.next = pointer_cast<Object_08BEDDC4_next>(second);
    second->prev = second;
}

// 0x08978574 (a0 = object): the number of links in the two rings at a0 + 0x18C and a0 + 0x184, added. v0 = the sum.
GT_FUNCTION(0x08978574u, count_ring_links, Word, (Game &game, Ptr<Object_089771F4> self)) {
    const Ptr<Object_089613A8> first_head = self + 0x18Cu;
    u32 first = 0u;
    Ptr<Object_089613A8> node = address_of(first_head->next->list_node);
    while (node != first_head) {
        node = address_of(node->next->list_node);
        first += 1u;
    }
    const Ptr<Object_089613A8> second_head = self + 0x184u;
    u32 second = 0u;
    node = address_of(second_head->next->list_node);
    while (node != second_head) {
        node = address_of(node->next->list_node);
        second += 1u;
    }
    return second + first;
}

// 0x089785BC (a0 = the object, a1 = a bit index): clears that bit of the bit vector at the object's +0x74 (its words +0x74, its count +0x80,
// with +0x7C / +0x78 folding in), a negative index only acting on -1 (the last bit); v0 is the mask, the index below the count for an
// out-of-range one, or -1 for another negative index.
GT_FUNCTION(0x089785BCu, clear_bit_2, Void, (Game &game, Ptr<Object_089771F4> self, u32 index)) {
    const auto clear_bit = [&](u32 bit, Ptr<u32> words, u32 biased) {
        const u32 sign = static_cast<u32>(static_cast<s32>(bit) >> 31) >> 27;
        const u32 negative = static_cast<s32>(bit) < 0 ? 1u : 0u;
        u32 word_index = negative == 0u ? bit : biased;
        const u32 position = (bit + sign) & 0x1Fu;
        u32 slot = words + (static_cast<u32>(static_cast<s32>(word_index) >> 5) << 2u);
        u32 low = position - sign;
        if (static_cast<s32>(low) < 0) {
            low += 0x20u;
            slot -= 4u;
        }
        const u32 mask = ~(1u << (low & 31u));
        *Ptr<u32>{slot} &= mask;
        return mask;
    };
    if (static_cast<s32>(index) >= 0) {
        const u32 base = self->signal_waiter.node.f4;
        const u32 count = self->signal_waiter.node.f8.interrupt_state + ((self->signal_waiter.node.f8.count - self->signal_waiter.node.f0) << 3u) - base;
        if (static_cast<s32>(index) < static_cast<s32>(count)) {
            const u32 bit = base + index;
            (void)(clear_bit(bit, self->signal_waiter.node.f0, bit + 0x1Fu));
        }
    } else {
        if (index == 0xFFFFFFFFu) {
            const u32 count = self->signal_waiter.node.f8.interrupt_state;
            (void)(clear_bit(count - 1u, self->signal_waiter.node.f8.count, count + 0x1Eu));
        }
    }
}

// MUpdateContext_leaveEventLoop(_, a, n, holder): the target mUpdateContext_holder_from makes for a gets the held object's value
// (virtual +0x3C, or -1 for n <= 0) through clear_bit_2.
GT_FUNCTION(0x089786D0u, MUpdateContext_leaveEventLoop, Void, (Game &game, u32, u32 a, u32 n, Ptr<Object_089786D0_3> holder)) {
    GT_FRAME(0x20u);
    GT_LOCAL(u32, local_0, 0u);
    u32 value = 0xFFFFFFFFu;
    if (static_cast<s32>(n) > 0) {
        const Ptr<Object_089786D0_held> held = holder->held;
        if (held == 0u) (void)gt_core_null_object_check(game);
        value = call_pointer(game, held->method_table->f3C, {held}).v0;
    }
    (void)mUpdateContext_holder_from(game, &local_0, a);
    const Ptr<Object_089771F4> target = local_0;
    if (target == 0u) (void)gt_core_null_object_check(game);
    (void)clear_bit_2(game, target, value);
    gt_core_holder_destroy(game, &local_0);
}

// dispatch_matching_events(self, key): under the lock at self + 0x20, move_matching_nodes(self + 0x18, key, &list) collects nodes into a
// frame list (a circular head at frame +0); then for each node, while the last bit of the bit vector at self + 0x74
// (begin word / bit at +0x74 / +0x78, end at +0x7C / +0x80) is set and the vector is not empty, the node's object (+8;
// gt_core_null_object_check(0x08CA2F7C) when 0) gets its virtual slot 0x108. clear_release_handle_holder_list(&list) frees the list.
GT_FUNCTION(0x0897876Cu, dispatch_matching_events, Void, (Game &game, Ptr<Object_089771F4> self, u32 key)) {
    GT_FRAME(0x30u);
    const u32 list = frame.at(0u);
    put(game, list, list);
    put(game, list + 4u, list);
    gt_libc_page_heap_heap_lock(game, self + 0x20u);
    move_matching_nodes(game, address_of(self->event_list), key, list);
    gt_libc_page_heap_heap_unlock(game, self + 0x20u);
    for (Ptr<Object_0897876C_node> node = word(game, list); node != list; node = node->f0) {
        const Ptr<Object_0897876C_end_word> end_word = self->signal_waiter.node.f8.count;
        const u32 end_bit = self->signal_waiter.node.f8.interrupt_state;
        if (self->signal_waiter.node.f0 == end_word && self->signal_waiter.node.f4 == end_bit) continue;
        const s32 last = signed_of(end_bit) - 1;
        u32 address = end_word + static_cast<u32>(((last < 0 ? last + 31 : last) >> 5) * 4);
        s32 bit = last % 32;
        if (bit < 0) {
            bit += 32;
            address -= 4u;
        }
        if (((*Ptr<u32>{address} >> bit) & 1u) == 0u) continue;
        const u32 object = node->f8;
        if (object == 0u) gt_core_null_object_check(game);
        call_virtual(game, object, 0x108u, {object});
    }
    clear_release_handle_holder_list(game, list);
}

// mUpdateContext_getEventLoopLevel(this) -> the free room: +0x80 + (+0x7C - +0x74) * 8 - +0x78.
GT_FUNCTION(0x089788A8u, mUpdateContext_getEventLoopLevel, Word, (Game &game, Ptr<Object_089788A8> self)) {
    const u32 value = (self->end_word - self->f74) << 3;
    return self->end_offset + value - self->begin_offset;
}

// queue_value(this, x): queues the value func_08973DA0 makes of x on +0x184 (a 12-byte node,
// func_08973DB0 / ListNode_hook).
GT_FUNCTION(0x089788CCu, queue_value, Void, (Game &game, Ptr<Object_089788CC> self, Ptr<Object_08973DD0> value)) {
    GT_FRAME(0x20u);
    GT_LOCAL(u32, local_0, 0u);
    GT_LOCAL(u32, local_4, 4u);
    local_0 = value;
    (void)func_08973DA0(game, &local_4, address_of(local_0));
    const u32 node = allocate_memory(game, 12u, 4u);
    if (node + 8u != 0u) (void)func_08973DB0(game, node + 8u, &local_4);
    (void)ListNode_hook(game, pointer_cast<Object_089613A8>(Ptr<Object_089788CC_node>(node)), address_of(self->list_hook));
    gt_core_holder_destroy(game, &local_4);
}

// 0x08978C74 (a0 = this): destructor: vtable 0x08CBB740, the four members at +0x19C..+0x1A8 released with 0x08A5B9EC (last
// first), the lists at +0x18C / +0x184 with 0x08BEDDC4, the buffer at +0x74 (end at +0x84, size rounded to words) freed with
// 0x08A5BC54, then 0x08B28BE0(+0x48), 0x08B28DC4(+0x20), 0x08BEDD64(+0x18), 0x08A780B0(this) and a tail call
// 0x08A5BC54(this, 0x210, 4).
GT_FUNCTION(0x08978C74u, mUpdateContext_destroy_and_free, Void, (Game &game, Ptr<mUpdateContext> self)) {
    {
        GT_FRAME(0x10u);
        self->method_table = pointer_cast<Object_08977674_0>(methods_of_mUpdateContext);
        u32 member = self + 0x1ACu;
        member -= 4u;
        for (u32 remaining = 4u; remaining != 0u; --remaining, member -= 4u) gt_core_holder_destroy(game, member);
        clear_reset_holder_list(game, address_of(self->third_list));
        clear_reset_holder_list(game, address_of(self->second_list));
        const u32 buffer = self->mutex.channel.node.f0;
        if (buffer != 0u) {
            free_memory(game, buffer);
        }
        func_08B28BE0(game);
        LightMutex_delete_mutex(game, self + 0x20u);
        clear_release_handle_holder_list(game, address_of(self->list));
        SlotObject_destroy(game, pointer_cast<Object_0881C378>(self));
    }
    free_memory(game, self);
}

// Assigns the word at `source` to `holder` unless `skip` is set or both are the same.
GT_FUNCTION(0x08979154u, mUpdateContext_device, Void, (Game &game, u32 holder, Ptr<Object_08979154_1> source, u32 skip)) {
    if (skip == 0u && holder != source) gt_core_holder_reset(game, holder, source->f0);
}

GT_FUNCTION(0x089797C0u, add_tick_callback, Word, (Game &game, u32 object, Ptr<Object_089797C0_1> end)) {
    GT_FRAME(0x10u);
    u32 cursor = object + 0x190u;
    u32 count = 0u;
    for (;;) {
        if (word(game, cursor + 0xCu) != 0u) {
            count += 1u;
            cursor += 4u;
            if (count == 4u) {
                count = 0xFFFFFFFFu;
                break;
            }
            continue;
        }
        cursor += 0xCu;
        if (cursor != end) gt_core_holder_reset(game, cursor, end->f0);
        break;
    }
    return count;
}

GT_FUNCTION(0x089798C0u, clear_tick_callback_slot, Void, (Game &game, u32 object, u32 index)) {
    GT_FRAME(0x20u);
    const u32 destination = object + index * 4u + 0x19Cu;
    GT_LOCAL(u32, slot, 0u);
    Holder_copy_2(game, address_of(slot), &g_empty_holder);
    if (destination != address_of(slot)) gt_core_holder_reset(game, destination, slot);
    gt_core_holder_destroy(game, &slot);
}

GT_FUNCTION(0x08979A20u, MUpdateContext_clearTickCallback, Word, (Game &game, u32, u32 source)) {
    GT_FRAME(0x20u);
    GT_LOCAL(u32, local_0, 0u);
    mUpdateContext_holder_from(game, &local_0, source);
    const Ptr<Object_089771F4> object = local_0;
    if (object == 0u) gt_core_null_object_check(game);
    clear_tick_callbacks(game, object);
    return gt_core_holder_destroy(game, &local_0);
}

// Script class setup of `self`: asks it (virtual +0x108) for the class of a given name, keeps a weak reference to that class
// at +0x38 and registers the class's attributes and methods by name.
GT_FUNCTION(0x08979D50u, mUpdateContext_register_members, Word, (Game &game, Ptr<Object_08808D54> self)) {
    struct Binding {
        u32 name;
        u32 handler;
    };
    GT_FRAME(0x50u);
    GT_LOCAL(Object_08BEE500_2, local_38, 0x38u);

    const u32 name_text = frame.at(4u);
    const u32 lookup_method = self->method_table->registration_method;
    String_from_text(game, name_text, text_08CA2F94, frame.at(1u));
    call_address(game, lookup_method, {self, name_text});
    const u32 text = word(game, name_text);
    const u32 header = text - 0xCu;
    if (header != &g_empty_string_sentinel) {
        if (signed_of(exchange_and_add(game, text - 4u, 0xFFFFFFFFu)) <= 0) String_free_block(game, header);
    }

    const Ptr<Object_08808D54> found = hObject_the_class(game);
    if (found != 0u) gt_core_object_retain_weak(game, found);
    const Ptr<Object_08808D54> previous = word(game, self + 0x38u);
    if (previous != 0u) gt_core_object_release_weak(game, previous);
    put(game, self + 0x38u, found);

    static const Binding attributes[] = {
        {text_08CA2FE8, 0x08978E78u}, {text_08CA2FFC, 0x08978F6Cu}, {text_08CA300C, 0x08979060u}};
    for (const Binding &attribute : attributes) register_attribute(game, self, attribute.name, attribute.handler, attribute.handler);
    register_attribute_with_one_handler(game, self, text_08CA301C, 0x08979154u, 0u);

    static const Binding first_methods[] = {
        {text_08CA3024, 0x08979174u}, {text_08CA3038, 0x08979240u}, {text_08CA3050, 0x0897930Cu}, {text_08CA3064, 0x08979410u},
        {text_08CA307C, 0x0897AFF0u}, {text_08CA3090, 0x089772B8u}, {text_08CA30A4, 0x08979514u}};
    for (const Binding &method : first_methods) register_native_method(game, self, method.name, method.handler);

    const u32 pair_low = method_08C8BE28[0u];
    const u32 pair_high = g_08C8BE2C;
    local_38.f0 = pair_low;
    local_38.f4 = pair_high;
    make_void_method_binding(game, self, text_08CA30B8, &local_38);

    static const Binding middle_methods[] = {
        {text_08CA30CC, 0x0897BFECu}, {text_08CA30DC, 0x089786D0u}, {text_08CA30EC, 0x0897AEE4u}, {text_08CA30F8, 0x0897AD70u},
        {text_08CA3108, 0x0897ABF8u}, {text_08CA3118, 0x0897AAB4u}, {text_08CA3120, 0x0897A9C4u}, {text_08CA3130, 0x0897A8BCu},
        {text_08CA3140, 0x0897A7BCu}, {text_08CA3150, 0x0897A588u}, {text_08CA315C, 0x0897A244u}, {text_08CA3168, 0x089780E0u},
        {text_08CA317C, 0x08978248u}, {text_08CA3190, 0x089795ACu}};
    for (const Binding &method : middle_methods) register_native_method(game, self, method.name, method.handler);

    register_named_method(game, self, text_08CA31A4, 0x08978080u);

    static const Binding last_methods[] = {
        {text_08CA31AC, 0x089772D0u}, {text_08CA31C4, 0x089772D8u}, {text_08CA31DC, 0x08979820u}, {text_08CA31EC, 0x08979910u},
        {text_08CA3200, 0x08979738u}, {text_08CA3218, 0x08979A20u}, {text_08CA322C, 0x0897837Cu}};
    for (const Binding &method : last_methods) register_native_method(game, self, method.name, method.handler);

    // Each of these takes two 64-bit values, copied to the stack from the constants.
    const auto bind_ranges = [&](u32 name, Ptr<Object_08979D50_first_source_bind_ranges> first_source, u32 first_slot, Ptr<Object_08979D50_second_source_bind_ranges> second_source, u32 second_slot) {
        const u32 first_high = first_source->f4;
        const u32 second_high = second_source->f4;
        const u32 first_low = first_source->f0;
        const u32 second_low = second_source->f0;
        put(game, frame.at(first_slot), first_low);
        put(game, frame.at(first_slot + 4u), first_high);
        put(game, frame.at(second_slot), second_low);
        put(game, frame.at(second_slot + 4u), second_high);
        return register_value_member_pair(game, self, name, frame.at(first_slot), frame.at(second_slot));
    };
    bind_ranges(text_08CA3238, pointer_cast<Object_08979D50_first_source_bind_ranges>(method_08C8BE20), 0x30u, pointer_cast<Object_08979D50_second_source_bind_ranges>(method_08C8BE18), 0x28u);
    bind_ranges(text_08CA3244, pointer_cast<Object_08979D50_first_source_bind_ranges>(method_08C8BE10), 0x20u, pointer_cast<Object_08979D50_second_source_bind_ranges>(method_08C8BE08), 0x18u);
    return bind_ranges(text_08CA324C, pointer_cast<Object_08979D50_first_source_bind_ranges>(method_08C8BE00), 0x10u, pointer_cast<Object_08979D50_second_source_bind_ranges>(method_08C8BDF8), 0x08u);
}

// Fills the string at `out` from the arguments: type 2 looks a value up by name, above 2 reads a course entry.
GT_FUNCTION(0x0897A244u, MUpdateContext_translate, Void, (Game &game, u32 out, u32, s32 type, Ptr<Object_0897A244_3> arguments)) {
    GT_FRAME(0x50u);
    const auto release = [&](Ptr<Object_0897A244_string_at_release> string_at, u32 scratch) {
        const u32 data = string_at->f0;
        const u32 rep = data - 12u;
        if (rep == &g_empty_string_sentinel) return;
        if (static_cast<s32>(exchange_and_add(game, data - 4u, 0xFFFFFFFFu)) <= 0) String_free_block(game, rep);
    };
    if (type == 2) {
        GT_LOCAL(u32, holder, 0x20u);
        mRootWindow_holder_from(game, address_of(holder), address_of(arguments->root_window));
        const Ptr<Object_08968668> object = holder;
        if (object == 0u) gt_core_null_object_check(game);
        const Ptr<Object_089B3448> table = resolve_translation_lookup_target(game, object);
        const Ptr<Object_0897A244_first> named = arguments->named.f0;
        const Ptr<Object_08968668> key = holder;
        const Ptr<Object_0897A244_second> second = address_of(arguments->named);
        if (named == 0u) gt_core_null_object_check(game);
        GT_LOCAL(Object_0897A244_string_at_release, text, 0x1Cu);
        call_pointer(game, named->method_table->fC, {address_of(text), named});
        const u32 found = call_with_joined_path(game, table, key, address_of(text));
        release(&text, frame.at(4u));
        if (found != 0u) {
            GT_LOCAL(Object_0897A244_string_at_release, name_string, 0x14u);
            GT_LOCAL(u32, value, 0x18u);
            String_from_text(game, pointer_cast<Object_08B85EB8>(&name_string), found, frame.at(6u));
            StringObject_make(game, &value, &name_string.f0);
            if (out != address_of(value)) gt_core_holder_reset(game, out, value);
            gt_core_holder_destroy(game, &value);
            release(&name_string, frame.at(3u));
        } else if (out != second) {
            gt_core_holder_reset(game, out, second->f0);
        }
        gt_core_holder_destroy(game, &holder);
    } else if (type < 3) {
    } else {
        GT_LOCAL(u32, holder, 0x10u);
        mWidget_holder_from(game, address_of(holder), address_of(arguments->root_window));
        const Ptr<Object_08968668> object = holder;
        if (object == 0u) gt_core_null_object_check(game);
        const Ptr<Object_0897A244_table> table = resolve_translation_lookup_target(game, object);
        gt_core_holder_destroy(game, &holder);
        const Ptr<Object_0897A244_first> first = arguments->named.f0;
        const Ptr<Object_08B487AC> courses = address_of(table->f120);
        if (first == 0u) gt_core_null_object_check(game);
        GT_LOCAL(Object_0897A244_string_at_release, first_text, 0x20u);
        const u32 second_slot = arguments + 8u;
        call_pointer(game, first->method_table->fC, {address_of(first_text), first});
        const Ptr<Object_0897A244_second_v2> second = arguments->f8;
        if (second == 0u) gt_core_null_object_check(game);
        GT_LOCAL(Object_0897A244_string_at_release, second_text, 0x24u);
        call_pointer(game, second->f0->fC, {address_of(second_text), second});
        const u32 found = find_value_for_key(game, courses, first_text.f0, second_text.f0);
        if (found != 0u) {
            GT_LOCAL(Object_0897A244_string_at_release, name_string, 8u);
            GT_LOCAL(u32, value, 0xCu);
            String_from_text(game, pointer_cast<Object_08B85EB8>(&name_string), found, frame.at(5u));
            StringObject_make(game, &value, &name_string.f0);
            if (out != address_of(value)) gt_core_holder_reset(game, out, value);
            gt_core_holder_destroy(game, &value);
            release(&name_string, frame.at(2u));
        } else if (second_slot != out) {
            gt_core_holder_reset(game, out, arguments->f8);
        }
        release(&second_text, frame.at(1u));
        release(&first_text, frame.at(0u));
    }
}

// Reads a record through 0x089C9C34 into a stack word, calls the record's hook (+0x108) and the slot object's method (+0xC)
// with the buffer, then unless the buffer's value equals 0x08D74FD0 calls 0x08B60804 (a1 = -1) and, when its result is
// <= 0, 0x08B8542C on the slot; 0x08A5B9EC on the buffer ends it. Does nothing when count <= 0.
GT_FUNCTION(0x0897A9C4u, MUpdateContext_loadGpbFromMC, Void, (Game &game, u32, u32, u32 count, Ptr<Object_0897A9C4_3> slot)) {
    GT_FRAME(0x30u);
    GT_LOCAL(u32, local_4, 4u);
    GT_LOCAL(u32, local_8, 8u);
    if (static_cast<s32>(count) > 0) {
        get_shared_manager_singleton(game, address_of(local_8));
        const Ptr<Object_0897A9C4_object> object = local_8;
        if (object == 0u) gt_core_null_object_check(game);
        const Ptr<Object_0897A9C4_slot_object> slot_object = slot->slot_object;
        const u32 hook = object->f0->f108;
        if (slot_object == 0u) gt_core_null_object_check(game);
        call_pointer(game, slot_object->method_table->fC, {address_of(local_4), slot_object});
        call_address(game, hook, {object, address_of(local_4)});
        const u32 value = local_4;
        const u32 record = value - 0x0Cu;
        if (record != &g_empty_string_sentinel) {
            const u32 sign = exchange_and_add(game, value - 4u, 0xFFFFFFFFu);
            if (static_cast<s32>(sign) <= 0) String_free_block(game, record);
        }
        gt_core_holder_destroy(game, &local_8);
    }
}

// 0x0897AEE4 (a0 = this, a1, a2 = a count, a3 = a member pointer): with a count above zero, the member's virtual +0xC
// fills a local at sp+0x10, 0x089C9C34 builds a local at sp+8 and 0x089C4C20 looks the count word up in it; a found entry
// goes to 0x08A44D9C(sp+4, entry, the count word, 1) into a local that is released. The sp+0x10 header is released last
// (0x08B60804 / 0x08B8542C). A non-positive count returns with v0 untouched.
GT_FUNCTION(0x0897AEE4u, MUpdateContext_loadFile, Void, (Game &game, u32 self, u32, u32 count, Ptr<Object_0897AEE4_3> member_pointer)) {
    GT_FRAME(0x30u);
    GT_LOCAL(u32, local_C, 0xCu);
    if (static_cast<s32>(count) <= 0) return;
    local_C = 0u;
    const Ptr<Object_0897AEE4_member> member = member_pointer->f0;
    if (member == 0u) gt_core_null_object_check(game);
    call_pointer(game, member->method_table->fC, {frame.at(0x10u), member});
    GT_LOCAL(u32, local, 8u);
    get_shared_manager_singleton(game, address_of(local));
    const u32 handle = local;
    if (handle == 0u) gt_core_null_object_check(game);
    const Ptr<Object_0880D054_2> found = load_file_data_and_size(game, handle, word(game, frame.at(0x10u)), &local_C);
    gt_core_holder_destroy(game, &local);
    if (found != 0u) {
        GT_LOCAL(u32, slot, 4u);
        create_blob_holder_2(game, &slot, found, local_C, 1u);
        if (self != address_of(slot)) gt_core_holder_reset(game, self, slot);
        gt_core_holder_destroy(game, &slot);
    }
    const u32 holder = word(game, frame.at(0x10u));
    const u32 inner = holder - 0xCu;
    if (inner != &g_empty_string_sentinel) {
        const u32 released = exchange_and_add(game, holder - 4u, 0xFFFFFFFFu);
        if (static_cast<s32>(released) <= 0) String_free_block(game, inner);
    }
}

GT_FUNCTION(0x0897B5C0u, pop_and_merge_entries, Word, (Game &game, Ptr<Object_089771F4> self, Ptr<Object_0897B5C0_1> out)) {
    constexpr u32 kAcceptSlot = 0x110u;
    GT_FRAME(0x20u);
    const Ptr<Object_089FD5AC> sentinel = address_of(self->event_list);
    const u32 lock = self + 0x20u;

    (void)gt_libc_page_heap_heap_lock(game, lock);
    u32 result = 0u;
    if (sentinel->head != sentinel) {
        Ptr<Object_089FD5AC> node = sentinel->tail;
        if (out != node + 8u) (void)gt_core_holder_reset(game, pointer_cast<Object_08A5BAD8>(out), node->f8);
        {
            Ptr<Object_089FD5AC> node = sentinel->tail;
            (void)func_08B5C094(game, pointer_cast<Object_08B5C094>(node));
            (void)gt_core_holder_destroy(game, address_of(node->f8));
            (void)free_memory(game, node);
        }
        result = 1u;
        while (sentinel->head != sentinel) {
            Ptr<Object_0897B5C0_object> object = out->f0;
            if (object == 0u) (void)gt_core_null_object_check(game);
            node = sentinel->tail;
            const u32 accepted = call_pointer(game, object->f0->f110, {object, node->f8, node}).v0;
            if (accepted == 0u) break;
            {
                Ptr<Object_089FD5AC> node = sentinel->tail;
                (void)func_08B5C094(game, pointer_cast<Object_08B5C094>(node));
                (void)gt_core_holder_destroy(game, address_of(node->f8));
                (void)free_memory(game, node);
            }
        }
    }
    (void)gt_libc_page_heap_heap_unlock(game, lock);
    return result;
}

GT_FUNCTION(0x0897BB18u, destroy_nodes_of_class_locked, Word, (Game &game, Ptr<Object_089771F4> self, u32 key)) {
    {
        GT_FRAME(0x10u);
        (void)gt_libc_page_heap_heap_lock(game, self + 0x20u);
        destroy_nodes_of_class(game, address_of(self->event_list), key);
    }
    return static_cast<u32>(gt_libc_page_heap_heap_unlock(game, self + 0x20u));
}

// ---- 0x0897BC08 ----
GT_FUNCTION(0x0897BC08u, run_nested_event_loop, Void, (Game &game, Ptr<Object_089771F4> self)) {
    GT_FRAME(0x20u);
    const Ptr<Object_0897B800_bits> stack = self + 0x74u;
    const Ptr<Object_0897B800_bits> begin_word = stack;       // +0
    const Ptr<Object_0897BC08_begin_bit> begin_bit = address_of(stack->begin_bit);   // +4
    const Ptr<Object_0897BC08_end_word> end_word = address_of(stack->end_word);    // +8
    const Ptr<Object_0897BC08_end_bit> end_bit = address_of(stack->end_bit);   // +0xC
    const Ptr<Object_0897BC08_limit> limit = address_of(stack->limit);    // +0x10

    u32 state = mKeyEvent_the_class(game);
    destroy_nodes_of_class_locked(game, self, state);

    const Ptr<u32> old_end = end_word->f0;
    if (old_end != limit->limit) {
        const u32 bit = self->signal_waiter.node.f8.interrupt_state;
        const u32 at = self->signal_waiter.node.f8.count;
        const u32 next = bit + 1u;
        self->signal_waiter.node.f8.interrupt_state = next;
        if (next == 0x20u) {
            self->signal_waiter.node.f8.interrupt_state = 0u;
            self->signal_waiter.node.f8.count = at + 4u;
        }
        Ptr<Object_0897876C_end_word>(at)->f0[0u] |= (1u << (bit & 31u));
    } else {
        const u32 size = ((self->signal_waiter.node.f8.count - self->signal_waiter.node.f0) << 3) + self->signal_waiter.node.f8.interrupt_state - begin_bit->f0;
        const u32 old_bit = end_bit->bit_index;
        const u32 capacity = size == 0u ? 0x3Fu : (size << 1) + 0x1Fu;
        const u32 bytes = (capacity >> 5) << 2;
        const Ptr<Object_0897BC08_begin_now> storage = allocate_memory(game, bytes, 4u);
        const Ptr<Object_0897BC08_begin_now> source = begin_word->begin_word;
        const u32 source_bit = begin_bit->f0;
        const s32 count = static_cast<s32>(((old_end - source) << 3) + old_bit - source_bit);
        u32 current = storage->f0[0u];
        u32 out = storage;
        u32 next_bit = 0u;  // the position of the pushed bit in *out
        u32 after = 1u;
        if (count > 0) {
            u32 in = source;
            u32 in_bit = source_bit;
            u32 out_bit = 0u;
            for (s32 done = 0; done != count;) {
                const u32 present = (1u << (in_bit & 31u)) & word(game, in);
                const u32 mask = 1u << (out_bit & 31u);
                if (present != 0u) {
                    current |= mask;
                } else {
                    current &= ~mask;
                }
                put(game, out, current);
                ++in_bit;
                ++done;
                u32 advanced = out_bit + 1u;
                after = out_bit + 2u;
                if (in_bit == 0x20u) {
                    in += 4u;
                    in_bit = 0u;
                }
                if (advanced == 0x20u) {
                    out += 4u;
                    current = word(game, out);
                    advanced = 0u;
                    after = 1u;
                }
                next_bit = advanced;
                out_bit = advanced;
            }
        }
        Ptr<u32> tail = out;
        if (after == 0x20u) {
            tail = out + 4u;
            after = 0u;
        }
        put(game, out, (1u << (next_bit & 31u)) | current);
        u32 to_bit = after;
        Ptr<u32> to = tail;
        const Ptr<u32> end_now = end_word->f0;
        const s32 rest = static_cast<s32>(((end_now - old_end) << 3) + end_bit->bit_index - old_bit);
        if (rest > 0) {
            Ptr<u32> in = old_end;
            u32 in_bit = old_bit;
            for (s32 done = 0; done != rest;) {
                const u32 present = (1u << (in_bit & 31u)) & *in;
                const u32 mask = 1u << (to_bit & 31u);
                if (present != 0u) {
                    *to = mask | *to;
                } else {
                    *to &= ~mask;
                }
                ++in_bit;
                ++done;
                ++to_bit;
                if (in_bit == 0x20u) {
                    ++in;
                    in_bit = 0u;
                }
                if (to_bit == 0x20u) {
                    ++to;
                    to_bit = 0u;
                }
            }
        }
        const Ptr<Object_0897BC08_begin_now> old_storage = begin_word->begin_word;
        end_bit->bit_index = to_bit;
        end_word->f0 = to;
        if (old_storage != 0u) {
            free_memory(game, old_storage);
        }
        limit->limit = storage + bytes;
        begin_word->begin_word = storage;
        begin_bit->f0 = 0u;
    }

    for (;;) {
        const s32 bit_count = static_cast<s32>(end_bit->bit_index);
        const Ptr<u32> word_pointer = end_word->f0;
        const s32 last = static_cast<s32>(static_cast<u32>(bit_count) - 1u);
        const s32 quotient_source = last < 0 ? static_cast<s32>(static_cast<u32>(bit_count) + 0x1Eu) : last;
        u32 at = static_cast<u32>(quotient_source >> 5) * 4u + word_pointer;
        s32 remainder = last % 32;
        if (remainder < 0) {
            remainder += 32;
            at -= 4u;
        }
        if ((*Ptr<u32>{at} & (1u << static_cast<u32>(remainder))) == 0u) break;
        process_queued_event_entries(game, self);
        dispatch_queued_events(game, self);
        if (u8_at(game, self + 0x88u) == 0u) {
            invoke_tick_callbacks(game, self);
            func_08977318(game, self);
        }
        if (u8_at(game, self + 0x88u) != 0u) reset_event_state(game, self);
        query_exit_game_flag(game);
    }
    const Ptr<u32> word_pointer = end_word->f0;
    const u32 popped = end_bit->bit_index - 1u;
    end_bit->bit_index = popped;
    if (popped == 0xFFFFFFFFu) {
        end_bit->bit_index = 0x1Fu;
        end_word->f0 = word_pointer - 4u;
    }
    state = mKeyEvent_the_class(game);
    destroy_nodes_of_class_locked(game, self, state);
    const Ptr<u32> end_now = end_word->f0;
    const Ptr<Object_0897BC08_begin_now> begin_now = begin_word->begin_word;
    if (begin_now != end_now || begin_bit->f0 != end_bit->bit_index) return;
    if (static_cast<s32>(count_ring_links(game, self)) <= 0) return;
    frame.close();
    reset_two_holder_lists(game, self);
}

} // namespace gt::game
