// Functions from 088B0000 on, in address order.
#include "gt/globals/08CC2.hpp"
#include "gt/globals/08CC3.hpp"
#include "gt/globals/08D75.hpp"
#include "gt/types/0886.hpp"
#include "gt/types/0889.hpp"
#include "gt/types/088A.hpp"
#include "gt/types/088B.hpp"
#include "gt/types/08A5.hpp"
#include "gt/types/08AC.hpp"
#include "gt/types/08BB.hpp"
#include "gt/types/shared.hpp"
#include "gt/functions/088A.hpp"
#include "gt/functions/088B.hpp"
#include "gt/functions/088D.hpp"
#include "gt/functions/08AC.hpp"
#include "gt/functions/08AF.hpp"
#include "gt/functions/08B3.hpp"
#include "gt/functions/08B5.hpp"
#include "gt/functions/08B6.hpp"
#include "gt/functions/08B9.hpp"
#include "gt/functions/08BA.hpp"
#include "gt/functions/08BB.hpp"
#include "gt/game/typed.hpp"

namespace gt::game {

using namespace structured;

GT_FUNCTION(0x088B0520u, purge_unlinked_entries, Void, (Game &game, Ptr<Object_08869D10_1> container)) {
    constexpr u32 kEmptyStringRep = data_08D75298;
    GT_FRAME(0x40u);
    const Ptr<Object_08ACD404_1> mutex = container + 0x20u;
    const Ptr<Object_08B5F174> end = address_of(container->fC);

    RecursiveLock_acquire(game, mutex);
    for (;;) {
        const Ptr<Object_08B5F174> first = find_first_unlinked_node(game, container);
        if (first == end) break;
        const Ptr<Object_088B0520_node> node = unlink_tree_node_and_rebalance(game, first, end);

        const Ptr<Object_088B0520_holder> holder = node->f18;
        if (holder != 0u) {
            const u32 count = holder->f8;
            holder->f8 = count - 1u;
            if (count == 1u) {
                const Ptr<Object_088B0520_table> table = holder->f0;
                call_pointer(game, table->fC, {holder});
            }
        }

        const u32 characters = node->f10;
        const u32 rep = characters - 0xCu;
        if (rep != kEmptyStringRep) {
            if (static_cast<s32>(exchange_and_add(game, characters - 4u, 0xFFFFFFFFu)) <= 0) {
                free_memory_3(game, rep);
            }
        }
        gt_libc_free(game, node);
        container->fC.f10.f0 -= 1u;
    }
    RecursiveLock_release(game, mutex);
}

// Processes a wall entry's state: loads its source list, updates handles and
// reference-counted blocks, then walks entries until a request is submitted.
GT_FUNCTION(0x088B0C18u, load_next_listed_entry, Word, (Game &game, Ptr<Object_088AFBA4> self)) {
    GT_FRAME(0x40u);
    const Ptr<u32> state_address = address_of(self->f4);
    lock_weak_reference(game, frame.at(0x10u), self);
    (void)call_virtual(game, self, 0xCu, {self, 0u});

    const u32 state = self->f4;
    Ptr<Object_08AC0248_1> result = 0xDFu;
    bool run_loop = false;
    bool query = false;
    Ptr<Object_08AC04B4_4> index = 0u;
    if (state == 0u) {
        u32 source = self->f38;
        bool loaded = call_virtual(game, source, 8u, {source}).v0 != 0u;
        if (loaded) {
            source = self->f38;
            const u32 count = call_virtual(game, source, 0xCu, {source}).v0;
            const Ptr<Object_08AC04B4_4> last = count - 1u;
            const u32 object = self->f38;
            self->f58.fC = last;
            loaded = call_virtual(game, object, 0x10u, {object, last}).v0 != 0u;
        }
        if (loaded) {
            source = self->f38;
            const Ptr<Object_088B0638_1> name = call_virtual(game, source, 8u, {source}).v0;
            source = self->f38;
            const u32 data = call_virtual(game, source, 0x10u, {source, self->f58.fC}).v0;
            get_shared_value_by_key(game, frame.at(0x8u), name, data);

            const u32 handle = word(game, frame.at(0x8u));
            u32 block = word(game, frame.at(0xCu));
            self->f50 = handle;
            if (block != self->f54) {
                if (block != 0u) retain_block(game, block);
                const u32 previous = self->f54;
                if (previous != 0u) release_block(game, previous);
                self->f54 = block;
                block = word(game, frame.at(0xCu));
            }
            if (block != 0u) release_block(game, block);

            if (self->f50 != 0u) {
                const u32 object = self->f38;
                (void)call_virtual(game, object, 0x30u, {object, self + 0x50u});
                const u32 pending = self->f48.f4;
                self->f48.f0 = 0u;
                self->f48.f4 = 0u;
                if (pending != 0u) release_block(game, pending);
            }
            result = pointer_cast<Object_08AC0248_1>(self->f48.f0);
            if (self->f48.f0 != 0u) {
                source = self->f38;
                const Ptr<Object_088B0818> first = call_virtual(game, source, 8u, {source}).v0;
                source = self->f38;
                const u32 second = call_virtual(game, source, 0x10u, {source, self->f58.fC}).v0;
                set_shared_value_by_key(game, first, second, address_of(self->f48));
                query = true;
            }
        } else {
            query = true;
        }
        if (query) {
            result = pointer_cast<Object_08AC0248_1>(self->f48.f0);
            if (self->f48.f0 != 0u) {
                source = self->f38;
                (void)call_virtual(game, source, 0x30u, {source, self + 0x48u});
                self->f58.fC = 0u;
                index = 0u;
                run_loop = true;
            }
        }
    } else if (state == 0xDFu) {
        const u32 status = drive_thread_handler_and_frame_slots(game, self);
        self->f58.f8 = status;
        clear_child_and_word(game, self);
        run_loop = true;
    }

    if (run_loop) {
        bool at_status = state == 0xDFu;
        bool submitted = false;
        for (;;) {
            if (at_status) {
                if (self->f58.f8 != 2u) break;
                index = self->f58.fC + 1u;
                self->f58.fC = index;
            }
            const u32 source = self->f38;
            const u32 count = call_virtual(game, source, 0xCu, {source}).v0;
            if (!(static_cast<s32>(index) < static_cast<s32>(count))) break;

            const Ptr<Object_08AC0248_1> first_entry = pointer_cast<Object_08AC0248_1>(self->f48.f0);
            const u32 first_block = first_entry->f4.f8;
            first_entry->f4.f4 = 0u;
            if (first_block != 0u) {
                release_block(game, first_block);
                first_entry->f4.f8 = 0u;
            }

            const Ptr<Object_08AC0248_1> second_entry = pointer_cast<Object_08AC0248_1>(self->f48.f0);
            const u32 second_block = second_entry->f4.f10;
            second_entry->f4.fC = 0u;
            if (second_block != 0u) {
                release_block(game, second_block);
                second_entry->f4.f10 = 0u;
            }

            const u32 object = self->f38;
            const u32 label = call_virtual(game, object, 0x10u, {object, self->f58.fC}).v0;
            construct_normalized_path(game, frame.at(0x4u), label);
            (void)assign_shared_string(game, address_of(self->f58), frame.at(0x4u));
            const u32 text = word(game, frame.at(0x4u));
            const u32 rep = text - 0xCu;
            if (rep != data_08D75298) {
                const s32 left = static_cast<s32>(exchange_and_add(game, text - 4u, 0xFFFFFFFFu));
                if (left <= 0) free_memory_3(game, rep);
            }
            const u32 current = self->f58.f0;
            if (word(game, current - 0xCu) != 0u) {
                *state_address = 0xDFu;
                result = start_voice(game, self, 0u, current, 1u, 0u, frame.at(0x10u));
                submitted = true;
                break;
            }
            at_status = true;
        }
        if (!submitted) {
            const u32 flag = (self->f58.f8 ^ 1u) != 0u ? 1u : 0u;
            Ptr<Object_08AC0248_1> entry = pointer_cast<Object_08AC0248_1>(self->f48.f0);
            entry->f4.f14 = (entry->f4.f14 & ~2u) | (flag << 1);
            entry = pointer_cast<Object_08AC0248_1>(self->f48.f0);
            (void)call_virtual(game, entry, 8u, {entry});
            entry = pointer_cast<Object_08AC0248_1>(self->f48.f0);
            const Ptr<Object_08AC0248_1> flags = entry->f4.f14 | 1u;
            entry->f4.f14 = pointer_cast<Object_08B34748_answer>(flags);
            result = flags;
        }
    }

    const u32 held = word(game, frame.at(0x14u));
    if (held == 0u) return result;
    if (!count_down(game, held + 4u)) return 1u;
    (void)call_virtual(game, held, 8u, {held});
    if (!count_down(game, held + 8u)) return 1u;
    return call_virtual(game, held, 0xCu, {held}).v0;
}

GT_FUNCTION(0x088B11D4u, Class_08CC2F78_construct, Void, (Game &game, Ptr<Object_088AFB34> self)) {
    const u32 aligned = self->f18 & ~3u;
    self->f0 = pointer_cast<Object_08BA3C50_answer>(methods_08CC2F78);
    self->f18 = aligned;
    self->f28 = 0u;
    for (const u32 offset : {4u, 8u, 0xCu, 0x10u, 0x14u, 0x1Cu, 0x20u, 0x24u}) put(game, self + offset, 0u);
}

GT_FUNCTION(0x088B1214u, Class_08CC2F78_construct_2, Void, (Game &game, Ptr<Object_088AFB34> self)) {
    const u32 aligned = self->f18 & ~3u;
    self->f0 = pointer_cast<Object_08BA3C50_answer>(methods_08CC2F78);
    self->f18 = aligned;
    self->f28 = 0u;
    for (const u32 offset : {4u, 8u, 0xCu, 0x10u, 0x14u, 0x1Cu, 0x20u, 0x24u}) put(game, self + offset, 0u);
}

// 088B1254: constructor of a two-part record. a0 = the object, a1 and a2 = two sources; each source's word at +4 is a
// counted pointer (its count at +4 is bumped). v0 ends as the vtable word 0x08D752A4.
GT_FUNCTION(0x088B1254u, Class_08CC2FC0_construct_2, Word, (Game &game, Ptr<Object_088B0418> self, Ptr<Object_088B1254_1> first, Ptr<Object_088B1254_2> second)) {
    GT_FRAME(0x10u);
    Class_08CC3000_construct_2(game, pointer_cast<Object_08AC0640>(self));
    self->f30 = 0x088B0C18u;
    self->f0 = pointer_cast<Object_08B97770_answer>(methods_08CC2FC0);
    self->f20 = 0u;
    self->f24 = 0u;
    self->f28 = 0u;
    self->f2C = 0u;
    self->f34 = 0u;
    self->f38 = first->f0;
    const Ptr<Object_088B0418_first_block> first_ref = first->f4;
    self->f3C = first_ref;
    if (first_ref != 0u) {
        first_ref->f4 += 1u;
    }
    self->f48 = second->f0;
    const Ptr<Object_088B0418_second_block> second_ref = second->f4;
    self->f4C = second_ref;
    if (second_ref != 0u) {
        second_ref->f4 += 1u;
    }
    self->f58 = table_08D752A4;
    self->f5C = 0u;
    self->f50 = 0u;
    self->f54 = 0u;
    return table_08D752A4;
}

GT_FUNCTION(0x088B1330u, func_088B1330, Word, (Game &)) {
    return 0u;
}

GT_FUNCTION(0x088B1338u, func_088B1338, Void, (Game &)) {
}

GT_FUNCTION(0x088B1340u, func_088B1340, Word, (Game &)) {
    return 4u;
}

GT_FUNCTION(0x088B1348u, func_088B1348, Word, (Game &game, u32 object)) {
    return func_088B18A8(game, object);
}

// construct_08cc30d0_pair_object(_, a, b) -> a new 8-byte object (operator_new) constructed by Class_08CC30D0_construct_2(object, a, b).
GT_FUNCTION(0x088B1350u, construct_08cc30d0_pair_object, Word, (Game &game, u32, u32 a, Ptr<Object_08865F04_2> b)) {
    GT_FRAME(0x10u);
    const Ptr<Object_088984E4> object = static_cast<u32>(operator_new(game, 8u));
    (void)Class_08CC30D0_construct_2(game, object, a, b);
    return object;
}

GT_FUNCTION(0x088B13A4u, call_object_virtual, Void, (Game &game, u32, Ptr<Object_088B13A4_1> object)) {
    if (object == 0u) return;
    const u32 handler = object->f0->f4;
    call_address(game, handler, {object});
}

GT_FUNCTION(0x088B13C4u, func_088B13C4, Word, (Game &game)) {
    return func_088B18B8(game);
}

// 0x088B13CC (a0 = object, a1 = a byte): builds the block {0x08CC3020, 7, byte a1} on the frame and calls the virtual
// at +0x30 of the object's vtable (word(a0)) with (that object, the object's +4 word, the block).
GT_FUNCTION(0x088B13CCu, send_kind_seven_message, Word, (Game &game, Ptr<Object_088B13CC> self, u32 value)) {
    GT_FRAME(0x20u);
    const Ptr<Object_088B13CC_object> object = self->f0;
    put8(game, frame.at(8u), static_cast<u8>(value));
    put(game, frame.at(4u), 7u);
    put(game, frame.at(0u), methods_08CC3020);
    const u32 target = object->f0->f30;
    return call_pointer(game, target, {object, self->f4, frame.at(0u)}).v0;
}

// 0x088B1418 (a0 = a holder): three words of a record on the stack (0x08CC3040, 6, -1) and the virtual at +0x30 of
// *(*a0) with a0 = *a0, a1 = a0[1], a2 = the record and a3 = *(*a0).
GT_FUNCTION(0x088B1418u, send_default_kind_six_message, Word, (Game &game, Ptr<Object_088B1418> object)) {
    GT_FRAME(0x20u);
    const u32 sp = frame.at(0u);
    const Ptr<Object_088B1418_inner> inner = object->f0;
    const u32 second = object->f4;
    put(game, sp, methods_08CC3040);
    put(game, sp + 4u, 6u);
    put(game, sp + 8u, 0xFFFFFFFFu);
    const Ptr<Object_088B1418_self> self = inner->f0;
    return call_pointer(game, self->f30, {inner, second, sp, self}).v0;
}

// Messages (send_message): send_kind_one_message (0x08CC3090, kind 1), send_kind_two_message (0x08CC3080, kind 2).
GT_FUNCTION(0x088B1468u, send_kind_one_message, Word, (Game &game, Ptr<Object_088B1468> self, u32 flag)) {
    GT_FRAME(0x20u);
    put8(game, frame.at(8u), static_cast<u8>(flag));
    put(game, frame.at(4u), 1u);
    put(game, frame.at(0u), methods_08CC3090);
    const Ptr<Object_088B1468_target> target = self->f0;
    return call_pointer(game, target->f0->f30, {target, self->f4, frame.at(0u)}).v0;
}

GT_FUNCTION(0x088B14B4u, send_kind_two_message, Word, (Game &game, Ptr<Object_088B14B4> self, u32 flag)) {
    GT_FRAME(0x20u);
    put8(game, frame.at(8u), static_cast<u8>(flag));
    put(game, frame.at(4u), 2u);
    put(game, frame.at(0u), methods_08CC3080);
    const Ptr<Object_088B14B4_target> target = self->f0;
    return call_pointer(game, target->f0->f30, {target, self->f4, frame.at(0u)}).v0;
}

// send_kind_three_message(this, a, b, c) -> the target's (+0x0) virtual +0x30(+0x4, the message {0x08CC3070, 3, b, c}).
GT_FUNCTION(0x088B1500u, send_kind_three_message, Void, (Game &game, Ptr<Object_088B1500> self, u32, u32 message_argument, u32 message_extra)) {
    GT_FRAME(0x20u);
    const u32 message = frame.at(0u);
    put(game, message + 8u, message_argument);
    put(game, message + 12u, message_extra);
    put(game, message + 4u, 3u);
    put(game, message, methods_08CC3070);
    const Ptr<Object_088B1500_target> target = self->f0;
    call_pointer(game, target->f0->f30, {target, self->f4, message});
}

// 0x088B160C: the same with the block {0x08CC3050, 5, word a1}.
GT_FUNCTION(0x088B160Cu, send_kind_five_message, Word, (Game &game, Ptr<Object_088B160C> self, u32 value)) {
    GT_FRAME(0x20u);
    const Ptr<Object_088B160C_object> object = self->f0;
    put(game, frame.at(8u), value);
    put(game, frame.at(4u), 5u);
    put(game, frame.at(0u), methods_08CC3050);
    const u32 target = object->f0->f30;
    return call_pointer(game, target, {object, self->f4, frame.at(0u)}).v0;
}

// func_088B16D4(this) -> the word at +0x2E0 of the object at +0x4.
GT_FUNCTION(0x088B16D4u, func_088B16D4, Word, (Game &game, Ptr<Object_088984E4> self)) {
    return self->f4->f2DC.f4;
}

GT_FUNCTION(0x088B17A0u, func_088B17A0, Void, (Game &)) {
}

GT_FUNCTION(0x088B1888u, get_offset_lookup_result, Word, (Game &game, Ptr<Object_088B1888> record)) {
    GT_FRAME(0x10u);
    return func_088B3D20(game, record) + 0x49u;
}

GT_FUNCTION(0x088B18A8u, func_088B18A8, Word, (Game &game, u32 object)) {
    return get_offset_lookup_result(game, object);
}

GT_FUNCTION(0x088B18B0u, func_088B18B0, Word, (Game &game)) {
    return func_088B4390(game);
}

GT_FUNCTION(0x088B18B8u, func_088B18B8, Word, (Game &game)) {
    return func_088B18B0(game);
}

GT_FUNCTION(0x088B1930u, func_088B1930, Void, (Game &)) {
}

GT_FUNCTION(0x088B1994u, func_088B1994, Word, (Game &game, Ptr<Object_088984E4> self, u32 key, Ptr<Object_088B16E0_2> out)) {
    return copy_class_entry_settings(game, self->f4, key, out);
}

// func_088B199C(this) -> the +0x324 of +0x4.
GT_FUNCTION(0x088B199Cu, func_088B199C, Word, (Game &game, Ptr<Object_088B199C> owner)) {
    return owner->f4->f324;
}

GT_FUNCTION(0x088B19A8u, func_088B19A8, Word, (Game &game, Ptr<Object_088984E4> self, u32 source, u32 count, float scale)) {
    return compute_element_speed_kmh(game, self->f4, source, count, scale);
}

GT_FUNCTION(0x088B19B0u, func_088B19B0, Word, (Game &game, Ptr<Object_088984E4> self, u32 value)) {
    const Ptr<Object_088B16E0> inner = self->f4;
    inner->f2FC = value;
    return self->f4;
}

// Virtual call on the second argument, with the two arguments swapped.
GT_FUNCTION(0x088B19BCu, func_088B19BC, Word, (Game &game, Ptr<Object_088984E4> other, Ptr<Object_088B19BC_1> self)) {
    const Ptr<Object_088B19BC_vtable> vtable = self->f0;
    low_word_before(game, vtable);
    return call_address(game, vtable->f34, {self, other}).v0;
}

// Field 0x8u of the object at +0x4.
GT_FUNCTION(0x088B19D4u, func_088B19D4, Word, (Game &game, Ptr<Object_088B19D4> self)) {
    const Ptr<Object_088B19D4_object> object = self->f4;
    return object->f8;
}

GT_FUNCTION(0x088B19E0u, func_088B19E0, Word, (Game &game, Ptr<Object_088984E4> self, u32 index)) {
    return func_088B18C0(game, self->f4, index);
}

// Pointer arithmetic: func_088B19E8 (the object at +0x4, + 0x10), func_088970D4 (*this + 0x8C),
// func_089624F4 (this + 8).
GT_FUNCTION(0x088B19E8u, func_088B19E8, Word, (Game &game, Ptr<Object_088B199C> owner)) {
    return owner->f4 + 0x10u;
}

GT_FUNCTION(0x088B19F4u, func_088B19F4, Word, (Game &game, Ptr<Object_088B199C> self)) {
    const Ptr<Object_088B19F4_kept_v1> inner = self->f4;
    return u8_at(game, inner + 0x328u);
}

GT_FUNCTION(0x088B1A00u, func_088B1A00, Word, (Game &game, Ptr<Object_088B1A00> self)) {
    const Ptr<Object_088B1A00_inner> inner = self->f4;
    return inner->f329;
}

// func_088B1A0C(this) -> the word at +0x2F8 of the object at +0x4.
GT_FUNCTION(0x088B1A0Cu, func_088B1A0C, Word, (Game &game, Ptr<Object_088984E4> self)) {
    return self->f4->f2F8;
}

GT_FUNCTION(0x088B1A18u, func_088B1A18, Word, (Game &game, Ptr<Object_088984E4> self)) {
    const Ptr<Object_088B16E0> inner = self->f4;
    return u8_at(game, inner + 0x32Au);
}

GT_FUNCTION(0x088B1A88u, func_088B1A88, Word, (Game &game, Ptr<Object_088984E4> self, u32 source)) {
    return load_settings_from_buffer(game, self->f4, source);
}

GT_FUNCTION(0x088B1B5Cu, func_088B1B5C, Word, (Game &game, Ptr<Object_088984E4> self)) {
    return release_child_and_reset(game, self->f4);
}

GT_FUNCTION(0x088B1B64u, Class_08CC30A0_update_item_flags, Void, (Game &game, Ptr<Object_088B16E0> self, Ptr<Object_088B1B64_1> argument_value)) {
    // Calls the update of every item of the list at +0x2E4.
    GT_FRAME(0x20u);
    Ptr<Object_08BB0C98_1> cursor = self->f2E4.f0;
    if (cursor == self->f2EC) return;
    do {
        const Ptr<Object_088B44A4> item = cursor->f0[0u];
        ++cursor;
        const u32 owner = item->f14;
        const u32 found = get_type_four_status(game, item);
        get_entry_data(game, item->f10, item->f14);
        clear_byte_or_set_bit(game, argument_value, owner, found);
    } while (self->f2EC != cursor);
}

GT_FUNCTION(0x088B1C8Cu, func_088B1C8C, Word, (Game &game, Ptr<Object_088984E4> self, Ptr<u8> buffer)) {
    return save_settings_to_buffer(game, self->f4, buffer);
}

// Forwards the member at +4, source and the object.
GT_FUNCTION(0x088B21A0u, func_088B21A0, Word, (Game &game, Ptr<Object_088984E4> self, Ptr<Object_088B1F60_2> source)) {
    const Ptr<Object_088B16E0> member = self->f4;
    return initialize_from_source_record(game, member, self, source);
}

GT_FUNCTION(0x088B21B4u, read_flagged_record_from_stream, Void, (Game &game, Ptr<Object_088B16E0> self, u32 index, u32 argument_value)) {
    // If the slot's bit is set, tail-calls on the slot's 0x400-byte record.
    if (static_cast<s32>(index) < 0) return;
    const Ptr<Object_08BB0C58_1> table = address_of(self->f2DC);
    const s32 count = static_cast<s32>(table->f4);
    if (!(static_cast<s32>(index) < count)) return;
    const Ptr<Object_088B1A90_map> bits = pointer_cast<Object_088B1A90_map>(self->f2F0.f0);
    const u32 flags = bits[index >> 5].f0;
    const u32 mask = 1u << (index & 0x1F);
    if ((flags & mask) == 0) return;
    read_from_stream_2(game, table->f0 + (index << 10), argument_value);
}

GT_FUNCTION(0x088B2230u, func_088B2230, Void, (Game &game, Ptr<Object_088984E4> self, u32 index, u32 value)) {
    read_flagged_record_from_stream(game, self->f4, index, value);
}

GT_FUNCTION(0x088B2304u, func_088B2304, Word, (Game &game, Ptr<Object_088984E4> self)) {
    return reseed_and_reset_items(game, self->f4);
}

// Destructor: frees the four buffers, destroys the 1 KiB element array backwards and frees the object.
GT_FUNCTION(0x088B230Cu, Class_08CC30A0_destroy_and_free, Void, (Game &game, Ptr<Object_088B16E0> self)) {
    {
        GT_FRAME(0x20u);
        Ptr<Object_08BB0C98_1> buffer = self->f310.f8.f0;
        self->f0 = pointer_cast<Object_088B3DE8_table>(methods_08CC30A0);
        self->f4 = methods_08CC30B8;
        if (buffer != 0u) operator_delete_array(game, buffer);
        self->f310.f8.f4 = 0u;
        buffer = pointer_cast<Object_08BB0C98_1>(self->f310.f0);
        self->f310.f8.f0 = 0u;
        if (buffer != 0u) operator_delete_array(game, buffer);
        self->f310.f4 = 0u;
        buffer = pointer_cast<Object_08BB0C98_1>(self->f2F0.f0);
        self->f310.f0 = 0u;
        if (buffer != 0u) operator_delete_array(game, buffer);
        self->f2F0.f4 = 0u;
        buffer = self->f2E4.f0;
        self->f2F0.f0 = 0u;
        if (buffer != 0u) operator_delete_array(game, buffer);
        self->f2E4.f4 = 0u;
        const Ptr<Object_08BB0C58_1> array = address_of(self->f2DC);
        const Ptr<Object_088B4740> elements = pointer_cast<Object_088B4740>(self->f2DC.f0);
        self->f2E4.f0 = 0u;
        if (elements != 0u) {
            u32 element = elements + (word(game, elements - 4u) << 10);
            if (elements != element) {
                do {
                    element -= 0x400u;
                    call_address(game, word(game, Ptr<Object_088B4740>(element)->f0), {element});
                } while (array->f0 != element);
            }
            operator_delete_array(game, element - 4u);
        }
        array->f4 = 0u;
        array->f0 = 0u;
        func_08AF20E8(game, address_of(self->f4));
        self->f0 = pointer_cast<Object_088B3DE8_table>(methods_08CC31A0);
    }
    operator_delete(game, self);
}

GT_FUNCTION(0x088B26B4u, func_088B26B4, Word, (Game &game, Ptr<Object_088984E4> self)) {
    return redraw_pending_text_timed(game, self->f4);
}

// Class_08CC30D0_destroy with other constants:
GT_FUNCTION(0x088B26BCu, destroy_member_and_clear, Word, (Game &game, Ptr<Object_088B26BC> self)) {
    GT_FRAME(0x10u);
    const Ptr<Object_088B26BC_member> member = self->f4;
    self->f0 = methods_08CC30D0;
    if (member != 0u) call_pointer(game, member->f0->f4, {member});
    self->f4 = 0u;
    self->f0 = methods_08CC3138;
    return methods_08CC3138;
}

GT_FUNCTION(0x088B2714u, Class_08CC30D0_destroy, Word, (Game &game, Ptr<Object_088984E4> self)) {
    GT_FRAME(0x10u);
    const Ptr<Object_088B16E0> member = self->f4;
    self->f0 = pointer_cast<Object_08898570_vtable>(methods_08CC30D0);
    if (member != 0u) call_pointer(game, member->f0->f4, {member});
    self->f4 = 0u;
    self->f0 = pointer_cast<Object_08898570_vtable>(methods_08CC3138);
    return methods_08CC3138;
}

// read_flagged_record_from_stream with other constants:
GT_FUNCTION(0x088B2814u, write_flagged_record_to_stream, Void, (Game &game, Ptr<Object_088B16E0> self, u32 index, u32 argument_value)) {
    // If the slot's bit is set, tail-calls on the slot's 0x400-byte record.
    if (static_cast<s32>(index) < 0) return;
    const Ptr<Object_08BB0C58_1> table = address_of(self->f2DC);
    const s32 count = static_cast<s32>(table->f4);
    if (!(static_cast<s32>(index) < count)) return;
    const Ptr<Object_088B1A90_map> bits = pointer_cast<Object_088B1A90_map>(self->f2F0.f0);
    const u32 flags = bits[index >> 5].f0;
    const u32 mask = 1u << (index & 0x1F);
    if ((flags & mask) == 0) return;
    write_to_stream_2(game, table->f0 + (index << 10), argument_value);
}

GT_FUNCTION(0x088B2890u, func_088B2890, Void, (Game &game, Ptr<Object_088984E4> self, u32 index, u32 value)) {
    write_flagged_record_to_stream(game, self->f4, index, value);
}

// The signed byte for an index whose bit is set in the bitmap, or -1.
GT_FUNCTION(0x088B2898u, get_flagged_index_byte, Word, (Game &game, Ptr<Object_088B2898> self, u32 index)) {
    const s32 signed_index = static_cast<s32>(index);
    const u32 inverse_words = (~index) >> 5;
    u32 shift = (inverse_words << 5) + 0x20u;
    u32 address = self->f2F0;
    if (signed_index < 0) {
        address = address - (inverse_words << 2) - 4u;
    } else {
        address += (index >> 5) << 2;
        shift = index & 0x1Fu;
    }
    s32 result = -1;
    if ((word(game, address) & (1u << (shift & 0x1Fu))) != 0u && signed_index >= 0 &&
        signed_index < static_cast<s32>(self->f314)) {
        const auto byte = static_cast<s8>(self->f310[index]);
        if (byte >= 0) result = byte;
    }
    return static_cast<u32>(result);
}

GT_FUNCTION(0x088B2924u, func_088B2924, Word, (Game &game, Ptr<Object_088B2924> self, u32 index)) {
    return get_flagged_index_byte(game, self->f4, index);
}

// get_present_element_2 with other constants:
GT_FUNCTION(0x088B292Cu, get_present_element, Word, (Game &game, Ptr<Object_088B292C> self, u32 index)) {
    const u32 negated_words = ~index >> 5;
    u32 entry = self->f2F0;
    u32 shift;
    if (static_cast<s32>(index) < 0) {
        entry = entry - (negated_words << 2) - 0x4u;
        shift = (negated_words << 5) + 0x20u;
    } else {
        entry += (index >> 5) << 2;
        shift = index & 0x1Fu;
    }
    const u32 present = word(game, entry) & (1u << (shift & 31u));
    u32 element = 0u;
    if (present != 0u) element = self->f2DC + (index << 10);
    return element;
}

// Address of element `index` (1 KiB each) when its presence bit is set, else 0.
GT_FUNCTION(0x088B2994u, get_present_element_2, Word, (Game &game, Ptr<Object_088B16E0> self, u32 index)) {
    const u32 negated_words = ~index >> 5;
    u32 entry = self->f2F0.f0;
    u32 shift;
    if (static_cast<s32>(index) < 0) {
        entry = entry - (negated_words << 2) - 0x4u;
        shift = (negated_words << 5) + 0x20u;
    } else {
        entry += (index >> 5) << 2;
        shift = index & 0x1Fu;
    }
    const u32 present = word(game, entry) & (1u << (shift & 31u));
    Ptr<Object_088B4740> element = 0u;
    if (present != 0u) element = self->f2DC.f0 + (index << 10);
    return element;
}

// func_088B29FC(self = self): a forwarder: tail jump to get_present_element_2(self[4]) (the load is in the delay slot).
GT_FUNCTION(0x088B29FCu, func_088B29FC, Word, (Game &game, Ptr<Object_088984E4> self, u32 index)) {
    return get_present_element_2(game, self->f4, index);
}

// Takes element `index` of the pool if it is free: constructs it, appends it to the list and marks it used.
GT_FUNCTION(0x088B2A04u, acquire_pool_element, Word, (Game &game, Ptr<Object_088B16E0> self, s32 index, Ptr<Object_088B2A04_2> argument_value)) {
    GT_FRAME(0x20u);
    const Ptr<Object_08BB0C58_1> pool = address_of(self->f2DC);
    if (index < 0 || index >= static_cast<s32>(pool->f4)) {
        return 0u;
    }
    const Ptr<Object_088B2A04_bitmap> bitmap = address_of(self->f2F0);
    const Ptr<Object_088B1A90_map> bits = pointer_cast<Object_088B1A90_map>(self->f2F0.f0);
    const u32 number = static_cast<u32>(index);
    if ((bits[number >> 5].f0 & (1u << (number & 31u))) != 0u) {
        return 0u;
    }
    reset_buffer_if_dirty(game, address_of(self->f310), 0u);
    const Ptr<Object_088B4894> element = pool->f0 + (number << 10);
    initialize_from_config(game, element, argument_value);
    const Ptr<Object_08BB0C98_1> end = self->f2EC;
    end->f0[0u] = element;
    self->f2EC = end + 4u;
    const Ptr<Object_088B2A04_slot> slot = bitmap->f0 + ((number >> 5) << 2);
    slot->f0 |= (1u << (number & 31u));
    return element;
}

GT_FUNCTION(0x088B2B44u, func_088B2B44, Word, (Game &game, Ptr<Object_088984E4> self, u32 index, Ptr<Object_088B2A04_2> record)) {
    return acquire_pool_element(game, self->f4, index, record);
}

GT_FUNCTION(0x088B2B4Cu, forward_to_flagged_slot, Void, (Game &game, Ptr<Object_088B16E0> self, u32 index, Ptr<Object_088B2B4C_2> argument_value)) {
    // If the slot's bit is set, tail-calls on the slot's 0x400-byte record.
    if (static_cast<s32>(index) < 0) return;
    const Ptr<Object_08BB0C58_1> table = address_of(self->f2DC);
    const s32 count = static_cast<s32>(table->f4);
    if (!(static_cast<s32>(index) < count)) return;
    const Ptr<Object_088B1A90_map> bits = pointer_cast<Object_088B1A90_map>(self->f2F0.f0);
    const u32 flags = bits[index >> 5].f0;
    const u32 mask = 1u << (index & 0x1F);
    if ((flags & mask) == 0) return;
    dispatch_slot_record_to_listener(game, table->f0 + (index << 10), argument_value);
}

GT_FUNCTION(0x088B2BC8u, func_088B2BC8, Void, (Game &game, Ptr<Object_088984E4> self, u32 index, Ptr<Object_088B2B4C_2> record)) {
    forward_to_flagged_slot(game, self->f4, index, record);
}

// get_present_element_2 with other constants:
GT_FUNCTION(0x088B2BD0u, get_present_element_3, Word, (Game &game, Ptr<Object_088B16E0> self, u32 index)) {
    const u32 negated_words = ~index >> 5;
    u32 entry = self->f2F0.f0;
    u32 shift;
    if (static_cast<s32>(index) < 0) {
        entry = entry - (negated_words << 2) - 0x4u;
        shift = (negated_words << 5) + 0x20u;
    } else {
        entry += (index >> 5) << 2;
        shift = index & 0x1Fu;
    }
    const u32 present = word(game, entry) & (1u << (shift & 31u));
    Ptr<Object_088B4740> element = 0u;
    if (present != 0u) element = self->f2DC.f0 + (index << 10);
    return element;
}

GT_FUNCTION(0x088B2C38u, func_088B2C38, Word, (Game &game, Ptr<Object_088984E4> self, u32 index)) {
    return get_present_element_3(game, self->f4, index);
}

GT_FUNCTION(0x088B2C40u, func_088B2C40, Word, (Game &game, Ptr<Object_088984E4> self, u32 index)) {
    return get_present_element_3(game, self->f4, index);
}

// Releases slot `index`: if its bit is set, tears the 1 KiB block down, links it into the free list and clears the bit.
GT_FUNCTION(0x088B2C48u, release_slot_3, Void, (Game &game, Ptr<Object_088B16E0> self, s32 index)) {
    GT_FRAME(0x30u);
    GT_LOCAL(Object_08BB0DF4_3, local_0, 0u);
    if (index < 0) return;
    const Ptr<Object_08BB0C58_1> pool = address_of(self->f2DC);
    if (!(index < static_cast<s32>(pool->f4))) {
        return;
    }
    const Ptr<Object_088B2A04_bitmap> used = address_of(self->f2F0);
    // the index is not negative here, so the original's negative-index bit address is never taken
    const u32 slot = static_cast<u32>(index);
    const Ptr<Object_088B1A90_map> bits = self->f2F0.f0 + ((slot >> 5u) << 2u);
    const u32 mask = 1u << (slot & 0x1Fu);
    if ((bits->f0 & mask) == 0u) {
        return;
    }
    reset_buffer_if_dirty(game, address_of(self->f310), 0u);
    const u32 offset = slot << 10u;
    const Ptr<Object_088B2C48_list> list = address_of(self->f2E4);
    func_088B4638(game);
    const u32 block = offset + pool->f0;
    const Ptr<Object_08BB0C98_1> tail = self->f2EC;
    const Ptr<Object_08BB0C98_1> head = self->f2E4.f0;
    local_0.f0 = block;
    const Ptr<Object_08BB0C98_1> end = remove_words_equal_to(game, head, tail, &local_0);
    self->f2EC = end;
    const u32 size = list->f4;
    if (end != self->f2E4.f0 + (size << 2u)) end->f0[0u] = 0u;
    const Ptr<Object_088B2A04_slot> target = used->f0 + ((slot >> 5u) << 2u);
    const u32 keep = ~(1u << (slot & 0x1Fu));
    target->f0 &= keep;
}

GT_FUNCTION(0x088B2DA8u, func_088B2DA8, Void, (Game &game, Ptr<Object_088984E4> self, u32 index)) {
    release_slot_3(game, self->f4, index);
}

// 0x088B2DB0 (a0 = an owner, a1 = an index, a2 = a value): when the index is non-negative and below the count at +0x2E0 and
// bit (index & 31) of the owner's table at +0x2F0 is set, 0x088B4F3C(table at +0x2DC + index * 0x400, value) runs and its
// answer is v0, else 0.
GT_FUNCTION(0x088B2DB0u, apply_message_to_slot, Word, (Game &game, Ptr<Object_088B16E0> self, s32 index, Ptr<Object_088B2DB0_2> value)) {
    GT_FRAME(0x10u);
    const Ptr<Object_08BB0C58_1> table = address_of(self->f2DC);
    if (index < 0 || !(index < static_cast<s32>(table->f4))) {
        return 0u;
    }
    const Ptr<Object_088B1A90_map> bits = self->f2F0.f0 + (static_cast<u32>(index) >> 5) * 4u;
    if ((bits->f0 & (1u << (static_cast<u32>(index) & 31u))) == 0u) {
        return 0u;
    }
    return apply_message(game, table->f0 + (static_cast<u32>(index) << 10), value);
}

// Class_08CC30D0_apply_message_to_slot(self) -> apply_message_to_slot(the object at +0x4).
GT_FUNCTION(0x088B2E4Cu, Class_08CC30D0_apply_message_to_slot, Word, (Game &game, Ptr<Object_088984E4> self, u32 index, Ptr<Object_088B2DB0_2> value)) {
    const Ptr<Object_088B16E0> object = self->f4;
    GT_FRAME(0x10u);
    return apply_message_to_slot(game, object, index, value);
}

// --- 0x088B2E68: constructor of a fixed-capacity pool (a0 this, a1 capacity, a2 owner) ---------------------------------
// Two vtables at +0/+4, zero at +8; the block at +0x2DC holds the capacity at +4 and a 4 + capacity*0x400 byte array of
// 0x400-byte items built with 0x088B4DB4 at +0; +0x2E4 holds a capacity-word array (0x08B6461C), +0x2F0 a
// ((capacity+31)>>5)-word bit array. The words at +0x2F8..+0x330 are then set (flags 1, 0x10000, 0x1330E, the mode byte 2
// at +0x329, the owner at +0x324), 0x088B3FC4(this+0x310, capacity) runs, 0x08BB0C58(this+0x2CC, +0x2DC, sp+4) and
// 0x08BB0C78(+0x2E4, +0x2E4 + capacity*4, sp) register the ranges, +0x2EC mirrors +0x2E4 and 0x08B36018 clears the bit
// array (v0 is its answer).
GT_FUNCTION(0x088B2E68u, construct_fixed_capacity_pool, Word, (Game &game, Ptr<Object_088B16E0> self, u32 capacity, u32 owner)) {
    GT_FRAME(0x30u);
    GT_LOCAL(Object_08BB0C78_2, local_0, 0u);
    GT_LOCAL(Object_08BB0C58_2, local_4, 4u);
    const Ptr<Object_08BB0C58_1> block = address_of(self->f2DC);
    self->f0 = pointer_cast<Object_088B3DE8_table>(methods_08CC30A0);
    self->f4 = methods_08CC30B8;
    self->f8 = 0u;
    block->f0 = 0u;
    block->f4 = 0u;
    if (capacity != 0u) {
        block->f4 = capacity;
        const Ptr<Object_088B2E68_storage> storage = static_cast<u32>(operator_new_array(game, (capacity << 10) + 4u));
        storage->f0 = capacity;
        const Ptr<Object_088B4398> items = address_of(storage->f4);
        u32 item = items;
        for (u32 built = 0u; built != capacity; ++built) {
            Class_08CC31B8_construct_2(game, item);
            item += 0x400u;
        }
        block->f0 = items;
    }
    const Ptr<Object_088B2C48_list> words_base = address_of(self->f2E4);
    words_base->f0 = 0u;
    words_base->f4 = 0u;
    if (capacity != 0u) {
        words_base->f4 = capacity;
        words_base->f0 = static_cast<u32>(operator_new_array(game, capacity << 2));
    }
    const Ptr<Object_088B2A04_bitmap> bits_base = address_of(self->f2F0);
    bits_base->f0 = 0u;
    bits_base->f4 = 0u;
    if (capacity != 0u) {
        bits_base->f4 = capacity;
        bits_base->f0 = static_cast<u32>(operator_new_array(game, ((capacity + 0x1Fu) >> 5) << 2));
    }
    self->f2FC = 1u;
    self->f304 = 0x10000u;
    self->f30C = 0u;
    self->f300 = 0u;
    self->f308 = 0x1330Eu;
    self->f2F8 = 0u;
    allocate_byte_and_bit_arrays(game, address_of(self->f310), capacity);
    put8(game, self + 0x329u, 2u);
    put(game, self + 0x324u, owner);
    put8(game, self + 0x328u, 0u);
    put(game, self + 0x32Cu, 0u);
    put(game, self + 0x330u, 0u);
    local_4.f0 = 0u;
    fill_pool_inline_words(game, address_of(self->f2CC[0u]), block, &local_4);
    local_0.f0 = 0u;
    const u32 count = words_base->f4;
    const Ptr<Object_08BB0C98_1> words = words_base->f0;
    clear_pool_pointer_array(game, address_of(words->f0[0u]), words + (count << 2), &local_0);
    self->f2EC = words_base->f0;
    const u32 result = gt_libc_memset(game, pointer_cast<u8>(bits_base->f0), 0u, ((bits_base->f4 + 0x1Fu) >> 5) << 2);
    put8(game, self + 0x32Au, 0u);
    return result;
}

// 0x088B301C
GT_FUNCTION(0x088B301Cu, construct_embedded_pool_object, Word, (Game &game, Ptr<Object_088B16E0> self, u32 count, u32 extra)) {
    GT_FRAME(0x30u);
    GT_LOCAL(Object_08BB0C78_2, local_0, 0u);
    GT_LOCAL(Object_08BB0C58_2, local_4, 4u);
    const Ptr<Object_08BB0C58_1> elements = address_of(self->f2DC);
    const Ptr<Object_088B2C48_list> pointers = address_of(self->f2E4);
    const Ptr<Object_088B2A04_bitmap> bits = address_of(self->f2F0);
    self->f0 = pointer_cast<Object_088B3DE8_table>(methods_08CC30A0);
    self->f4 = methods_08CC30B8;
    self->f8 = 0u;
    elements->f0 = 0u;
    elements->f4 = 0u;
    if (count != 0u) {
        elements->f4 = count;
        const Ptr<Object_088B301C_block> block = static_cast<u32>(operator_new_array(game, (count << 10) + 4u));
        block->f0 = count;
        for (u32 index = 0u; index != count; ++index) Class_08CC31B8_construct_2(game, block + 4u + index * 0x400u);
        elements->f0 = address_of(block->f4);
    }
    pointers->f0 = 0u;
    pointers->f4 = 0u;
    if (count != 0u) {
        pointers->f4 = count;
        pointers->f0 = static_cast<u32>(operator_new_array(game, count << 2));
    }
    bits->f0 = 0u;
    bits->f4 = 0u;
    if (count != 0u) {
        bits->f4 = count;
        bits->f0 = static_cast<u32>(operator_new_array(game, ((count + 0x1Fu) >> 5) << 2));
    }
    self->f2FC = 1u;
    self->f304 = 0x10000u;
    self->f30C = 0u;
    self->f300 = 0u;
    self->f308 = 0x0001330Eu;
    self->f2F8 = 0u;
    allocate_byte_and_bit_arrays(game, address_of(self->f310), count);
    put8(game, self + 0x329u, 2u);
    put(game, self + 0x324u, extra);
    put8(game, self + 0x328u, 0u);
    put(game, self + 0x32Cu, 0u);
    put(game, self + 0x330u, 0u);
    local_4.f0 = 0u;
    fill_pool_inline_words(game, address_of(self->f2CC[0u]), elements, &local_4);
    const Ptr<Object_08BB0C98_1> first = pointers->f0;
    local_0.f0 = 0u;
    clear_pool_pointer_array(game, address_of(first->f0[0u]), first + (pointers->f4 << 2), &local_0);
    self->f2EC = pointers->f0;
    const u32 result = gt_libc_memset(game, pointer_cast<u8>(bits->f0), 0u, ((bits->f4 + 0x1Fu) >> 5) << 2);
    put8(game, self + 0x32Au, 0u);
    return result;
}

// destroy_fixed_capacity_pool(this = a0): the destructor: vtables 0x08CC30A0 then 0x08CC30B8 at +0/+4, the blocks at +0x318,
// +0x310, +0x2F0 and +0x2E4 released through 0x08B61FC0 (their +4 words cleared), then the vector at +0x2DC: its
// count at -4 gives the end, each 0x400-byte element from the last down to the first goes through its virtual 0,
// and the block at (first element - 4) is released; +0x2DC/+0x2E0 cleared, 0x08AF20E8(+4) runs, vtable 0x08CC31A0.
GT_FUNCTION(0x088B31D0u, destroy_fixed_capacity_pool, Word, (Game &game, Ptr<Object_088B31D0> self)) {
    GT_FRAME(0x20u);
    self->f0 = methods_08CC30A0;
    self->f4 = methods_08CC30B8;
    u32 member = self->f318;
    if (member != 0u) (void)operator_delete_array(game, member);
    self->f31C = 0u;
    member = self->f310;
    self->f318 = 0u;
    if (member != 0u) (void)operator_delete_array(game, member);
    self->f314 = 0u;
    member = self->f2F0;
    self->f310 = 0u;
    if (member != 0u) (void)operator_delete_array(game, member);
    self->f2F4 = 0u;
    member = self->f2E4;
    self->f2F0 = 0u;
    if (member != 0u) (void)operator_delete_array(game, member);
    self->f2E8 = 0u;
    const Ptr<Object_088B31D0_block> start = self->f2DC;
    self->f2E4 = 0u;
    if (start != 0u) {
        const Ptr<Object_088B31D0_block> end = start + (word(game, start - 4u) << 10);
        Ptr<Object_088B31D0_block> block = end;
        if (start != end) {
            u32 element = end - 0x400u;
            for (;;) {
                call_pointer(game, word(game, Ptr<Object_088B31D0_block>(element)->f0), {element});
                if (self->f2DC == element) break;
                element -= 0x400u;
            }
            block = element;
        }
        operator_delete_array(game, block - 4u);
    }
    self->f2E0 = 0u;
    self->f2DC = 0u;
    func_08AF20E8(game, address_of(self->f4));
    self->f0 = methods_08CC31A0;
    return methods_08CC31A0; // asm: lui/addiu $v0 = 0x08CC31A0 is the last write to v0 on every path
}

GT_FUNCTION(0x088B3D20u, func_088B3D20, Word, (Game &, Ptr<Object_088B1888> record)) {
    const u32 value = ((record + 0x1Fu) >> 5) << 2;
    return record + value + 6u;
}

// 0x088B3D38 (a0 = a source, a1 = a destination sink): write_four_bytes(sink, frame) with the source's count at +4
// stored at the frame first; each of that many entries (the word at +0 plus the index) goes through
// write_record_byte_returning_writer(sink, entry); then write_bytes_and_advance(sink, word at +8, ((word at +0xC + 0x1F) >> 5) << 2),
// write_record_byte_returning_writer(sink, +0x12) and write_record_byte_void(that answer, +0x13). v0 = the last answer.
GT_FUNCTION(0x088B3D38u, write_to_stream, Void, (Game &game, Ptr<Object_088B3D38> self, u32 sink)) {
    GT_FRAME(0x20u);
    put(game, frame.at(0u), self->f4);  // the delay slot of the call below
    write_four_bytes(game, sink, frame.at(0u));
    // the count is read again after each call
    for (u32 index = 0u; index < self->f4; ++index) write_record_byte_returning_writer(game, sink, self->f0 + index);
    const u32 span = self->f8.f4;
    write_bytes_and_advance(game, sink, self->f8.f0, ((span + 0x1Fu) >> 5) << 2);
    const u32 record = write_record_byte_returning_writer(game, sink, self + 0x12u);
    write_record_byte_void(game, record, self + 0x13u);
}

} // namespace gt::game
