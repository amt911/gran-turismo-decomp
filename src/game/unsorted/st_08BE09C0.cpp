// Structured rewrites of functions from 08BE09C0 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/globals/08CBF.hpp"
#include "gt/globals/08CC6.hpp"
#include "gt/globals/08CCD.hpp"
#include "gt/types/0896.hpp"
#include "gt/types/0897.hpp"
#include "gt/types/08BE.hpp"
#include "gt/types/shared.hpp"
#include "gt/functions/0896.hpp"
#include "gt/functions/089D.hpp"
#include "gt/functions/089F.hpp"
#include "gt/functions/08B2.hpp"
#include "gt/functions/08B3.hpp"
#include "gt/functions/08B6.hpp"
#include "gt/functions/08B8.hpp"
#include "gt/functions/08BE.hpp"
#include "gt/game/typed.hpp"
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_08BE09C0 {

using namespace gt::game::structured;

namespace {

// Copies the words at +4 / +8 and the five floats at +0xC..+0x1C of a record (all read before the first store).
// Returns the word read at +4.
static u32 copy_record_head_148(Runtime &rt, u32 to, u32 from) {
    const u32 field_4 = word(rt, from + 4u);
    const u32 field_8 = word(rt, from + 8u);
    float values[5];
    for (u32 i = 0u; i < 5u; ++i) values[i] = float_at(rt, from + 0xCu + i * 4u);
    put(rt, to + 4u, field_4);
    put(rt, to + 8u, field_8);
    for (u32 i = 0u; i < 5u; ++i) put_float(rt, to + 0xCu + i * 4u, values[i]);
    return field_4;
}

// Copies the four floats at +0x20..+0x2C of a record, one at a time.
static void copy_record_tail_148(Runtime &rt, u32 to, u32 from) {
    for (u32 offset = 0x20u; offset < 0x30u; offset += 4u) put_float(rt, to + offset, float_at(rt, from + offset));
}

// Assigns one sub-object through 0x089641C4 (skipped on self-assignment), then copies its word at +0x10.
static void assign_member_148(Runtime &rt, AllegrexContext &ctx, u32 to, u32 from) {
    if (to == from) return;
    call(rt, ctx, 0x089641C4u, {to, from});
    put(rt, to + 0x10u, word(rt, from + 0x10u));
}

// The function a bound member pointer (flags, entry) designates: bit 0 of the flags makes the entry an offset into the
// table found at the adjusted object; otherwise the entry is the function itself.
static u32 member_target_148(Runtime &rt, u32 self, u32 object, u32 flags) {
    if ((flags & 1u) == 0u) return word(rt, self + 0x30u);
    const u32 table = word(rt, object);
    return word(rt, table + word(rt, self + 0x30u));
}

} // namespace

} // namespace st_08BE09C0
} // namespace gt::game

namespace gt::game {

using namespace structured;
using namespace st_08BE09C0;

// Runs the bound member function of a0 (+0x28 object, +0x30/+0x34 member pointer) with a1 published at +0x18 meanwhile,
// holding the shared block at +0x2C. Returns the word at +0x1C as the call left it.
GT_FUNCTION(0x08BE09C0u, invoke_bound_method_with_value, Word, (Game &game, Ptr<Object_08BE09C0> self, u32 value)) {
    GT_FRAME(0x10u);
    const u32 block = self->block;
    retain_block(game, block);
    const u32 flags = self->f34;
    self->f18 = value;
    self->fE = 0u;
    self->f1C = 0u;
    const u32 base = self->base;
    const u32 object = base + static_cast<u32>(signed_of(flags) >> 1);
    const u32 target = member_target_148(game, self, object, flags);
    call_pointer(game, target, {object, base, flags});
    self->f18 = 0u;
    const u32 result = self->f1C;
    release_block(game, block);
    return result;
}

// Runs the bound member function of a0 (+0x28 object, +0x30/+0x34 member pointer) with a1 published at +0x18 meanwhile,
// holding the shared block at +0x2C. Returns the word at +0x1C as the call left it.
GT_FUNCTION(0x08BE0FC4u, invoke_bound_method_with_value_2, Word, (Game &game, Ptr<Object_08BE0FC4> self, u32 value)) {
    GT_FRAME(0x10u);
    const u32 block = self->block;
    retain_block(game, block);
    const u32 flags = self->f34;
    self->f18 = value;
    self->fE = 0u;
    self->f1C = 0u;
    const u32 base = self->base;
    const u32 object = base + static_cast<u32>(signed_of(flags) >> 1);
    const u32 target = member_target_148(game, self, object, flags);
    call_pointer(game, target, {object, base, flags});
    self->f18 = 0u;
    const u32 result = self->f1C;
    release_block(game, block);
    return result;
}

// Runs the bound member function of a0 (+0x28 object, +0x30/+0x34 member pointer), holding the shared block at +0x2C.
// Returns the word at +0x1C as the call left it.
GT_FUNCTION(0x08BE16D0u, invoke_bound_method_2, Word, (Game &game, Ptr<Object_08BE16D0> self)) {
    GT_FRAME(0x10u);
    const u32 block = self->block;
    retain_block(game, block);
    const u32 flags = self->f34;
    self->fE = 0u;
    self->f1C = 0u;
    const u32 base = self->base;
    const u32 object = base + static_cast<u32>(signed_of(flags) >> 1);
    const u32 target = member_target_148(game, self, object, flags);
    call_pointer(game, target, {object, flags, base});
    const u32 result = self->f1C;
    release_block(game, block);
    return result;
}

// Destructor of a0: drops one use of the object at +0x10 (its count is at +0x2C), tearing it down when it had none,
// and leaves the base vtable in a0.
GT_FUNCTION(0x08BE38CCu, Class_08CC68A8_destroy, Word, (Game &game, Ptr<Object_08BE068C> self)) {
    GT_FRAME(0x20u);
    const Ptr<Object_08961EF0_owner> object = self->owner;
    self->method_table = methods_08CC68A8;
    RecursiveLock_acquire(game, address_of(object->lock));
    if (object->lock.node.f0 == 0u) {
        const Ptr<Object_08BE38CC_member> member = object + 0x34u;
        RecursiveLock_release(game, address_of(object->lock));
        const u32 owner = member->owner;
        if (owner != 0u) {
            call_virtual(game, owner, 0u, {owner, object->lock.node.f8.count});
            member->owner = 0u;
            object->lock.node.f8.count = 0u;
        }
        func_08B28BE0(game);
        operator_delete(game, object);
    } else {
        u32 block = 0u;
        u32 owner = 0u;
        object->lock.node.f0 -= 1u;
        if (object->lock.node.f0 == 0u) {
            const u32 held = object->lock.node.f8.count;
            if (held != 0u) {
                owner = object->lock.node.f8.interrupt_state;
                block = held;
                object->lock.node.f8.count = 0u;
                object->lock.node.f8.interrupt_state = 0u;
            }
            if (u8_at(game, object + 0x30u) != 0u) pulse_first_waiter(game, address_of(object->lock));
        }
        RecursiveLock_release(game, address_of(object->lock));
        if (block != 0u) call_virtual(game, block, 8u, {block});
        if (owner != 0u) call_virtual(game, owner, 0u, {owner, block});
    }
    self->method_table = methods_08CBF488;
    return methods_08CBF488;
}

// Builds a 0x6C-byte object (from a record made out of a1, plus a2 and a3) into the shared pointer at a0
// (object, control block), then releases the temporary record's shared block.
GT_FUNCTION(0x08BE449Cu, make_shared_object, Void, (Game &game, Ptr<Object_08BE449C> out, u32 source, u32 third, u32 fourth)) {
    GT_FRAME(0x30u);
    const u32 record = frame.at(0u);
    copy_and_add_ref(game, record, source);
    const Ptr<Object_08962918> object = static_cast<u32>(operator_new(game, 0x6Cu));
    initialize_shared_object(game, object, record, third);
    out->f0 = object;
    const Ptr<Object_08BE41F4> control = static_cast<u32>(operator_new(game, 0x10u));
    control->f4 = 1u;
    control->method_table = methods_08CC6940;
    control->f8 = 1u;
    control->child = object;
    out->control_block = control;
    if (control == 0u && object != 0u) {
        destroy_shared_object(game, object);
        operator_delete(game, object);
    }
    ignore_variadic_arguments(game, out + 4u, object, object);
    release_block(game, word(game, record + 4u));
}

// Sets up a0 from a1 (through a temporary record) and a2, releases the record's shared block and makes the list head
// at a0 + 0x98 empty. Returns that head.
GT_FUNCTION(0x08BE45C4u, construct_shared_pool_owner, Void, (Game &game, Ptr<Object_08BE45C4> self, u32 source, u32 third)) {
    GT_FRAME(0x20u);
    const u32 record = frame.at(0u);
    copy_and_add_ref(game, record, source);
    copy_and_add_ref(game, pointer_cast<Object_08BE43B0>(self), record);
    const Ptr<Object_08B2C2E0> member = address_of(self->member);
    Class_08CDA710_construct(game, member, self->f0, third);
    self->largest_free_block_size = get_largest_free_block_size(game, member);
    RecursiveLock_reset(game, address_of(self->lock));
    release_block(game, word(game, record + 4u));
    const Ptr<Object_08BE427C> head = self + 0x98u;
    head->next = head;
    head->prev = head;
}

// Erase of 0x40-byte records in the vector a0 (end at +4): moves [a2, end) down to a1, finishes with 0x08BE5988 and
// pulls the end back by the erased bytes. Returns a1.
GT_FUNCTION(0x08BE5CB8u, erase_64byte_record_range, Void, (Game &game, Ptr<Object_08BE5A78> self, Ptr<Object_08BE5988> destination, Ptr<Object_08BE5CB8_2> source)) {
    GT_FRAME(0x40u);
    const s32 count = signed_of(self->end - source) >> 6;
    u32 to = destination;
    if (count > 0) {
        Ptr<Object_08BE5CB8_2> from = source;
        for (s32 i = 0; i != count; ++i) {
            copy_record_head_148(game, to, from);
            assign_element_vector_and_word(game, to + 0x20u, address_of(from->f20));
            assign_element_vector_and_word(game, to + 0x30u, address_of(from->f30));
            ++from;
            to += 0x40u;
        }
    }
    destroy_64_byte_elements(game, to, self->end, frame.at(0u));
    const u32 erased = (source - destination) & ~0x3Fu;
    self->end = self->end - erased;
}

// Fills the 0x30-byte records of [a0, a1) with the record at a2 (+0 is left alone).
GT_FUNCTION(0x08BE5F04u, fill_48_byte_records, Void, (Game &game, Ptr<Object_08BE5F04> first, Ptr<Object_08BE5F04_1> last, u32 source)) {
    for (Ptr<Object_08BE5F04> record = first; record != last; ++record) {
        (void)(copy_record_head_148(game, record, source));
        copy_record_tail_148(game, record, source);
    }
}

// Uninitialised copy of the 0x30-byte records [a0, a1) to a2, giving each the vtable 0x08CCDE00 (a null destination is
// skipped). Returns the end of the destination.
GT_FUNCTION(0x08BE64BCu, copy_48_byte_range_returning_end, Word, (Game &game, u32 from, u32 last, u32 to)) {
    for (; from != last; from += 0x30u, to += 0x30u) {
        if (to == 0u) continue;
        copy_record_head_148(game, to, from);
        put(game, to, methods_08CCDE00);
        copy_record_tail_148(game, to, from);
    }
    return to;
}

// Resizes the vector of 0x30-byte entries at a0 + 0xA8 to a1 entries: 0x08BE5A78 cuts the tail, 0x08BE6708 appends
// copies of a default entry built on the stack.
GT_FUNCTION(0x08BE6A8Cu, mVectorInterpolator_resize_entries, Word, (Game &game, Ptr<mVectorInterpolator> self, u32 size)) {
    const Ptr<Object_08BE5A78> vector = address_of(self->elements);
    GT_FRAME(0x40u);
    const u32 entry = frame.at(0u);
    Class_08CCF440_construct_2(game, entry);
    const Ptr<Object_08BE5A78_1> first = pointer_cast<Object_08BE5A78_1>(self->elements.begin);
    const Ptr<Object_0897434C> end = pointer_cast<Object_0897434C>(vector->end);
    // (end - first) / 0x30: an exact division by 3 of the count of 0x10-byte units
    const u32 count = static_cast<u32>(signed_of(end - first) >> 4) * 0xAAAAAAABu;
    put(game, entry, methods_08CCDE00);
    for (u32 offset = 0x20u; offset < 0x30u; offset += 4u) put(game, entry + offset, 0u);
    if (size < count) {
        erase_48byte_element_range(game, vector, first + size * 0x30u, end);
    } else {
        fill_insert_records(game, vector, pointer_cast<Object_08BE5F04>(end), size - count, entry);
    }
    put(game, entry, methods_08CCDE00);
    return func_089D6684(game, entry);
}

// Fills the 0x60-byte records of [a0, a1) with the record at a2: the head fields and the two sub-objects at +0x20 and
// +0x40.
GT_FUNCTION(0x08BE7730u, assign_60byte_record_range, Void, (Game &game, Ptr<Object_08BE7730> first, Ptr<Object_08BE7730_1> last, u32 source)) {
    GT_FRAME(0x30u);
    for (Ptr<Object_08BE7730> record = first; record != last; ++record) {
        (void)(copy_record_head_148(game, record, source));
        assign_member_148(game.rt, game.ctx, record + 0x20u, source + 0x20u);
        assign_member_148(game.rt, game.ctx, record + 0x40u, source + 0x40u);
    }
}

} // namespace gt::game
