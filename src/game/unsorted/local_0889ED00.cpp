// Functions that share the helpers of this file.
#include "gt/globals/08CC2.hpp"
#include "gt/globals/08CCD.hpp"
#include "gt/globals/08CCF.hpp"
#include "gt/globals/08D74.hpp"
#include "gt/types/0889.hpp"
#include "gt/types/0890.hpp"
#include "gt/types/0897.hpp"
#include "gt/types/089D.hpp"
#include "gt/types/089F.hpp"
#include "gt/types/08BE.hpp"
#include "gt/types/08C0.hpp"
#include "gt/types/08C1.hpp"
#include "gt/types/shared.hpp"
#include "gt/functions/0889.hpp"
#include "gt/functions/0897.hpp"
#include "gt/functions/089D.hpp"
#include "gt/functions/089F.hpp"
#include "gt/functions/08A0.hpp"
#include "gt/functions/08B2.hpp"
#include "gt/functions/08B3.hpp"
#include "gt/functions/08B6.hpp"
#include "gt/functions/08B8.hpp"
#include "gt/functions/08BE.hpp"
#include "gt/functions/08C0.hpp"
#include "gt/functions/08C1.hpp"
#include "gt/game/typed.hpp"

namespace gt::game {

using namespace structured;

namespace {

void descriptor_init(Runtime &rt, u32 desc, u32 vtable, u32 element) {
    put(rt, desc, vtable);
    put(rt, desc + 4u, &g_empty_string_table);
    put(rt, desc + 8u, 0xFFFFFFFFu);
    put(rt, desc + 0xCu, element);
}

void descriptor_release(Game &game, u32 desc, u32 empty_v0, u32 frame_argument) {
    const u32 data = word(game, desc + 4u);
    put(game, desc, methods_08CCD990);
    const u32 rep = data - 0xCu;
    if (rep == &g_empty_string_sentinel) {
        return;
    }
    const u32 count = exchange_and_add(game, data - 4u, 0xFFFFFFFFu);
    if (signed_of(count) > 0) return;
    String_free_block(game, rep);
}

u32 element_count(u32 begin, u32 end, unsigned shift, bool times_inverse) {
    const u32 scaled = static_cast<u32>(signed_of(end - begin) >> shift);
    return times_inverse ? scaled * 0xAAAAAAABu : scaled;
}

u32 release_counted(Game &game, u32 counted) {
    u32 old = word(game, counted + 4u);
    put(game, counted + 4u, old - 1u);
    if (old != 1u) return 1u;
    call_pointer(game, word(game, word(game, counted) + 8u), {counted});
    old = word(game, counted + 8u);
    put(game, counted + 8u, old - 1u);
    if (old != 1u) return 1u;
    return call_pointer(game, word(game, word(game, counted) + 0xCu), {counted}).v0;
}

} // namespace

// Class_08CC2420_destroy_and_free(self): a destructor. self[0] = 0x08CC2420; the object p = self[0x34], when not null, gets the slot 0 of its vtable (p, self[0x30]) and self[0x34] = self[0x30] = 0; release_shared_pointer(self + 0x28); m = self[0x24] (a mutex-like record): RecursiveLock_acquire(m); m[0x2C] == 0: RecursiveLock_release(m), the object q = m[0x38] (when not null) gets the slot 0 (q, m[0x34]) and m[0x34] = m[0x38] = 0,
// func_08B28BE0(m), operator_delete(m); else m[0x2C] is decremented and, when it reaches 0, a pending pair (m[0x34], m[0x38]) is taken out (both cleared) and pulse_first_waiter(m) runs when the byte m[0x30] is set; RecursiveLock_release(m); the taken pair's slot 8 / slot 0 (when not null) run. Then the counted blocks self[0x20], self[0x18], self[0x10] and self[8] are released (release_counted), self[0] = 0x08CC24F0 and
// the tail call operator_delete(self).
// Branches the compared cases do not take (checked against the asm by hand, branch targets and delay slots included): see the PR.
GT_FUNCTION(0x0889ED00u, Class_08CC2420_destroy_and_free, Void, (Game &game, Ptr<Object_0889DB2C> self)) {
    GT_FRAME(0x20u);
    self->method_table = pointer_cast<Object_08B8EB80_table>(methods_08CC2420);
    const Ptr<Object_0889ED00_listener> listener = self->view.f4;
    if (listener != 0u) {
        call_pointer(game, *listener->callback, {listener, self->view.f0});
        self->view.f4 = 0u;
        self->view.f0 = 0u;
    }
    release_shared_pointer(game, address_of(self->f28));
    const Ptr<Object_0889ED00_record> record = pointer_cast<Object_0889ED00_record>(self->f24.user);
    RecursiveLock_acquire(game, address_of(record->recursive_lock));
    if (record->recursive_lock.node.f0 == 0u) {
        RecursiveLock_release(game, address_of(record->recursive_lock));
        const Ptr<Object_0889ED00_pending> pending = record->recursive_lock.node.f8.interrupt_state;
        if (pending != 0u) {
            call_pointer(game, *pending->callback, {pending, record->recursive_lock.node.f8.count});
            record->recursive_lock.node.f8.interrupt_state = 0u;
            record->recursive_lock.node.f8.count = 0u;
        }
        func_08B28BE0(game);
        operator_delete(game, record);
    } else {
        const u32 remaining = record->recursive_lock.node.f0 - 1u;
        record->recursive_lock.node.f0 = remaining;
        Ptr<Object_0889ED00_first> first = 0u;
        Ptr<Object_0889ED00_pending> second = 0u;
        if (record->recursive_lock.node.f0 == 0u) {
            const Ptr<Object_0889ED00_first> pair = record->recursive_lock.node.f8.count;
            if (pair != 0u) {
                second = record->recursive_lock.node.f8.interrupt_state;
                first = pair;
                record->recursive_lock.node.f8.count = 0u;
                record->recursive_lock.node.f8.interrupt_state = 0u;
            }
            if (u8_at(game, record + 0x30u) != 0u) (void)pulse_first_waiter(game, address_of(record->recursive_lock));
        }
        RecursiveLock_release(game, address_of(record->recursive_lock));
        if (first != 0u) (void)call_pointer(game, first->method_table->f8, {first});
        if (second != 0u) (void)call_pointer(game, *second->callback, {second, first});
    }
    for (const u32 offset : {0x20u, 0x18u, 0x10u, 8u}) {
        const Ptr<Object_0889ED00_counted> counted = word(game, self + offset);
        if (counted != 0u) release_counted(game, counted);
    }
    self->method_table = pointer_cast<Object_08B8EB80_table>(methods_08CC24F0);
    operator_delete(game, self);
}

// Class_08CCDE20_read_element_vector(self, target): n = self[8], v = self[0xC] (elements of 0x30 bytes). n > 0: a default element t (Class_08CCF440_construct_2(t), t[0] = 0x08CCDE00, four zero words at t + 0x20) resizes v to n (n below the count: erase_48byte_element_range(v, begin + 48 n, end) erases the tail; else fill_insert_records(v, end, n - count, t) appends copies), t[0] = 0x08CCDE00 and func_089D6684(t);
// then for every i below n the descriptor {0x08CCDE38, the empty string data, -1, v[0] + 48 i} goes to the slot 8 of target's vtable (target, descriptor) and is released. n <= 0: v is made one element long (count below 2: fill_insert_records(v, end, 1 - count, t); else erase_48byte_element_range(v, begin + 0x30, end)) and Class_08CCDE38_read_named_block(descriptor with v[0], target, v[0]) runs once, then the descriptor is released.
// v0 is what the last release leaves: 0x08D74FD0 (loop) / 0x08CCD990 (single) for the empty string, else the last call's.
// Branches the compared cases do not take (checked against the asm by hand, branch targets and delay slots included): see the PR.
GT_FUNCTION(0x08BED9A0u, Class_08CCDE20_read_element_vector, Void, (Game &game, Ptr<Object_08BED9A0> self, Ptr<Object_08970758_1> target)) {
    GT_FRAME(0xB0u);
    const u32 n = self->count;
    if (signed_of(n) > 0) {
        const Ptr<Object_08BE5A78> vec = self->fC;
        GT_LOCAL(Object_089D76A8, temp, 0x44u);
        Class_08CCF440_construct_2(game, &temp);
        temp.element[0].f0 = methods_08CCDE00;
        bits(temp.element[0].f20) = 0u;
        bits(temp.element[0].f24) = 0u;
        bits(temp.element[0].f28) = 0u;
        bits(temp.element[0].f2C) = 0u;
        const Ptr<Object_08BE5F04_1> end = pointer_cast<Object_08BE5F04_1>(vec->end);
        const Ptr<Object_0897434C> begin = pointer_cast<Object_0897434C>(vec->begin);
        const u32 count = element_count(begin, end, 4u, true);
        if (n < count) {
            erase_48byte_element_range(game, vec, address_of(begin->elements[n]), end);
        } else {
            fill_insert_records(game, vec, pointer_cast<Object_08BE5F04>(end), n - count, pointer_cast<Object_08BE654C_2>(&temp));
        }
        temp.element[0].f0 = methods_08CCDE00;
        func_089D6684(game, &temp.element[0].f0);
        const u32 desc = frame.at(4u);
        for (u32 i = 0u; i != n; ++i) {
            const Ptr<Object_089FB5B4_vtable> vtable = target->method_table;
            descriptor_init(game, desc, methods_08CCDE38, self->fC->begin + 0x30u * i);
            call_pointer(game, vtable->read_method, {target, desc, vtable});
            descriptor_release(game, desc, &g_empty_string_sentinel, frame.at(1u));
        }
        return;
    }
    const Ptr<Object_08BE5A78> vec = self->fC;
    const u32 temp = frame.at(0x14u);
    Class_08CCF440_construct_2(game, temp);
    put(game, temp, methods_08CCDE00);
    put(game, frame.at(0x34u), 0u);
    put(game, frame.at(0x38u), 0u);
    put(game, frame.at(0x3Cu), 0u);
    put(game, frame.at(0x40u), 0u);
    const Ptr<Object_08BE5F04_1> end = pointer_cast<Object_08BE5F04_1>(vec->end);
    const Ptr<Object_0897434C> begin = pointer_cast<Object_0897434C>(vec->begin);
    const u32 count = element_count(begin, end, 4u, true);
    if (count >= 2u) {
        erase_48byte_element_range(game, vec, address_of(begin->elements[1u]), end);
    } else {
        fill_insert_records(game, vec, pointer_cast<Object_08BE5F04>(end), 1u - count, temp);
    }
    put(game, temp, methods_08CCDE00);
    func_089D6684(game, temp);
    const u32 desc = frame.at(4u);
    const Ptr<Object_0897434C> first = pointer_cast<Object_0897434C>(self->fC->begin);
    descriptor_init(game, desc, methods_08CCDE38, first);
    Class_08CCDE38_read_named_block(game, desc, target);
    descriptor_release(game, desc, methods_08CCD990, frame.at(0u));
}

// Class_08CCFCC8_read_element_list(self, target): the same with elements of 0x40 bytes (count = (end - begin) >> 6): the default element t has the vtable 0x08CCFC90 and two sub-objects at t + 0x20 / t + 0x30 (construct_with_default_record_2 each; destroyed after the resize by destroy_range_and_free in reverse order),
// the erase is erase_64byte_record_range(v, begin + 64 n, end), the append insert_40byte_element_copies(v, end, n - count, t), the descriptor vtable 0x08CCFCE0, the element pointer v[0] + 64 i, and for n <= 0 the single call is Class_08CCFCE0_read_matching_block(descriptor, target, v[0]) after v is made one element long (insert_40byte_element_copies(v, end, 1 - count, t) when it had fewer than 2, else erase_64byte_record_range(v, begin + 0x40, end)).
// Branches the compared cases do not take (checked against the asm by hand, branch targets and delay slots included): see the PR.
GT_FUNCTION(0x08C0D538u, Class_08CCFCC8_read_element_list, Void, (Game &game, Ptr<Object_08C0D538> self, Ptr<Object_08970758_1> target)) {
    GT_FRAME(0xD0u);
    GT_LOCAL(Object_089F9B34, local_84, 0x84u);
    const u32 n = self->element_count;
    if (signed_of(n) > 0) {
        const Ptr<Object_08BE5A78> vec = self->fC;
        GT_LOCAL(u32, temp, 0x54u);
        Class_08CCF440_construct_2(game, pointer_cast<Object_089D76A8>(&temp));
        temp = methods_08CCFC90;
        construct_with_default_record_2(game, frame.at(0x74u));
        construct_with_default_record_2(game, &local_84);
        const Ptr<Object_08BE7828_1> end = pointer_cast<Object_08BE7828_1>(vec->end);
        const Ptr<Object_08BE5988> begin = pointer_cast<Object_08BE5988>(vec->begin);
        const u32 count = element_count(begin, end, 6u, false);
        if (n < count) {
            erase_64byte_record_range(game, vec, begin + (n << 6u), pointer_cast<Object_08BE5CB8_2>(end));
        } else {
            insert_40byte_element_copies(game, vec, pointer_cast<Object_08BE7828>(end), n - count, pointer_cast<Object_08BE84CC_2>(&temp));
        }
        temp = methods_08CCFC90;
        destroy_range_and_free(game, &local_84);
        destroy_range_and_free(game, frame.at(0x74u));
        func_089D6684(game, &temp);
        const u32 desc = frame.at(4u);
        for (u32 i = 0u; i != n; ++i) {
            const Ptr<Object_089FB5B4_vtable> vtable = target->method_table;
            descriptor_init(game, desc, methods_08CCFCE0, self->fC->begin + (i << 6u));
            call_pointer(game, vtable->read_method, {target, desc, vtable});
            descriptor_release(game, desc, &g_empty_string_sentinel, frame.at(1u));
        }
        return;
    }
    const Ptr<Object_08BE5A78> vec = self->fC;
    GT_LOCAL(u32, temp, 0x14u);
    Class_08CCF440_construct_2(game, pointer_cast<Object_089D76A8>(&temp));
    temp = methods_08CCFC90;
    construct_with_default_record_2(game, frame.at(0x34u));
    construct_with_default_record_2(game, frame.at(0x44u));
    const Ptr<Object_08BE7828_1> end = pointer_cast<Object_08BE7828_1>(vec->end);
    const Ptr<Object_08BE5988> begin = pointer_cast<Object_08BE5988>(vec->begin);
    const u32 count = element_count(begin, end, 6u, false);
    if (count >= 2u) {
        erase_64byte_record_range(game, vec, begin + 0x40u, pointer_cast<Object_08BE5CB8_2>(end));
    } else {
        insert_40byte_element_copies(game, vec, pointer_cast<Object_08BE7828>(end), 1u - count, pointer_cast<Object_08BE84CC_2>(&temp));
    }
    temp = methods_08CCFC90;
    destroy_range_and_free(game, frame.at(0x44u));
    destroy_range_and_free(game, frame.at(0x34u));
    func_089D6684(game, &temp);
    const u32 desc = frame.at(4u);
    const Ptr<Object_08BE5988> first = pointer_cast<Object_08BE5988>(self->fC->begin);
    descriptor_init(game, desc, methods_08CCFCE0, first);
    Class_08CCFCE0_read_matching_block(game, desc, target);
    descriptor_release(game, desc, methods_08CCD990, frame.at(0u));
}

// Class_08CCFFA8_serialize_element_vector(self, target): the same with elements of 0x60 bytes (count = ((end - begin) >> 5) * 0xAAAAAAAB): the default element t has the vtable 0x08CCFF88, t[0x30] = t[0x50] = -1 and 1.0f at t + 0x20 / 0x24 / 0x28 / 0x2C / 0x40 / 0x44 / 0x48 / 0x4C, the erase is erase_entry_range(v, begin + 96 n, end), the append insert_60byte_element_copies(v, end, n - count, t),
// the descriptor vtable 0x08CCFFC0 with element v[0] + 96 i, and for n <= 0 the single call is Class_08CCFFC0_read_named_block(descriptor, target, v[0]).
// Branches the compared cases do not take (checked against the asm by hand, branch targets and delay slots included): see the PR.
GT_FUNCTION(0x08C11D08u, Class_08CCFFA8_serialize_element_vector, Void, (Game &game, Ptr<Object_08C11D08> self, Ptr<Object_08970758_1> target)) {
    GT_FRAME(0x110u);
    const auto fill_default = [&](Ptr<Object_089D76A8> temp) {
        Class_08CCF440_construct_2(game, temp);
        temp->element[0u].f40 = 1.0f;
        temp->element[0u].f0 = methods_08CCFF88;
        temp->element[0u].f50 = 0xFFFFFFFFu;
        temp->element[0u].f30 = 0xFFFFFFFFu;
        temp->element[0u].f2C = 1.0f;
        temp->element[0u].f28 = 1.0f;
        temp->element[0u].f24 = 1.0f;
        temp->element[0u].f20 = 1.0f;
        temp->element[0u].f4C = 1.0f;
        temp->element[0u].f48 = 1.0f;
        temp->element[0u].f44 = 1.0f;
    };
    const u32 n = self->count;
    if (signed_of(n) > 0) {
        const Ptr<Object_08BE6244> vec = self->vector;
        GT_LOCAL(Object_089D76A8, temp, 0x80u);
        fill_default(&temp);
        const Ptr<Object_08BE7730_1> end = vec->end;
        const Ptr<Object_08BE7730> begin = vec->begin;
        const u32 count = element_count(begin, end, 5u, true);
        if (n < count) {
            erase_entry_range(game, vec, begin + n * 0x60u, end);
        } else {
            insert_60byte_element_copies(game, vec, pointer_cast<Object_08BE7730>(end), n - count, pointer_cast<Object_08BE7AE0_2>(&temp));
        }
        temp.element[0].f0 = methods_08CCFF88;
        func_089D6684(game, &temp.element[0].f0);
        const u32 desc = frame.at(4u);
        for (u32 i = 0u; i != n; ++i) {
            const Ptr<Object_089FB5B4_vtable> vtable = target->method_table;
            descriptor_init(game, desc, methods_08CCFFC0, self->vector->begin + 0x60u * i);
            call_pointer(game, vtable->read_method, {target, desc, vtable});
            descriptor_release(game, desc, &g_empty_string_sentinel, frame.at(1u));
        }
        return;
    }
    const Ptr<Object_08BE6244> vec = self->vector;
    GT_LOCAL(Object_089D76A8, temp, 0x20u);
    fill_default(&temp);
    const Ptr<Object_08BE7730_1> end = vec->end;
    const Ptr<Object_08BE7730> begin = vec->begin;
    const u32 count = element_count(begin, end, 5u, true);
    if (count >= 2u) {
        erase_entry_range(game, vec, begin + 0x60u, end);
    } else {
        insert_60byte_element_copies(game, vec, pointer_cast<Object_08BE7730>(end), 1u - count, pointer_cast<Object_08BE7AE0_2>(&temp));
    }
    temp.element[0].f0 = methods_08CCFF88;
    func_089D6684(game, &temp.element[0].f0);
    const u32 desc = frame.at(4u);
    const Ptr<Object_08BE7730> first = self->vector->begin;
    descriptor_init(game, desc, methods_08CCFFC0, first);
    Class_08CCFFC0_read_named_block(game, desc, target);
    descriptor_release(game, desc, methods_08CCD990, frame.at(0u));
}

} // namespace gt::game
