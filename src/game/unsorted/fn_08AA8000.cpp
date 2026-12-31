// Functions from 08AA8000 on, in address order.
#include "gt/globals/08CB3.hpp"
#include "gt/globals/08CB7.hpp"
#include "gt/globals/08CD4.hpp"
#include "gt/globals/08CD5.hpp"
#include "gt/globals/08CF6.hpp"
#include "gt/globals/08CFF.hpp"
#include "gt/globals/08D07.hpp"
#include "gt/globals/08D74.hpp"
#include "gt/types/08A6.hpp"
#include "gt/types/08AA.hpp"
#include "gt/types/08C0.hpp"
#include "gt/types/shared.hpp"
#include "gt/functions/08A5.hpp"
#include "gt/functions/08A6.hpp"
#include "gt/functions/08A7.hpp"
#include "gt/functions/08A9.hpp"
#include "gt/functions/08AA.hpp"
#include "gt/functions/08AB.hpp"
#include "gt/functions/08B3.hpp"
#include "gt/functions/08B6.hpp"
#include "gt/functions/08B8.hpp"
#include "gt/functions/08BE.hpp"
#include "gt/functions/08C2.hpp"
#include "gt/functions/08C3.hpp"
#include "gt/game/typed.hpp"

namespace gt::game {

using namespace structured;

// assign_held_reference_2 with other constants:
GT_FUNCTION(0x08AA8F1Cu, assign_held_member, Word, (Game &game, u32 owner, Ptr<Object_08AA8F1C_1> object)) {
    const u32 member = owner + 0x4u;
    if (member == object) return member;
    return gt_core_holder_reset(game, member, object->f0);
}

// 0x08AA8F38 (self = object): the word at +4 must be non-null (0x08CB30B0 names it); 0x08A71C1C(it) is an index into
// the word table at 0x08CFF7D8. v0 = that word.
GT_FUNCTION(0x08AA8F38u, read_table_entry, Word, (Game &game, Ptr<Object_08AA8F38> self)) {
    GT_FRAME(0x10u);
    const Ptr<Object_08A71B00> handle = self->stream;
    if (handle == 0u) gt_core_null_object_check(game);
    const u32 index = read_variable_length_number(game, handle);
    return table_named_entries[index];
}

GT_FUNCTION(0x08AA8F88u, func_08AA8F88, Void, (Game &game, Ptr<Object_08AA8F88> self, Ptr<Object_08AA1EAC_1> argument_value)) {
    const Ptr<Object_08AA1DE8> object = self->f4;
    {
        GT_FRAME(0x10u);
        if (object == 0u) gt_core_null_object_check(game);
    }
    func_08C313AC(game, object, argument_value);
}

GT_FUNCTION(0x08AA8FD0u, forward_three_to_held, Void, (Game &game, Ptr<Object_08AA1EA4_1> self, Ptr<Object_08AA1EA4_1> other, u32 first, u32 second)) {
    u32 target = 0u;
    {
        GT_FRAME(0x10u);
        target = self->target;
        if (target == 0u) gt_core_null_object_check(game);
    }
    func_08C313A4(game, target, other, first, second);
}

// ---- 0x08AA9028: obj = this->+4 (0x08A5BB7C(0x08CB30B0) when null); tail 0x08C3139C(obj, a1). ----
GT_FUNCTION(0x08AA9028u, func_08AA9028, Void, (Game &game, Ptr<Object_08AA9028> self, Ptr<u32> arg)) {
    GT_FRAME(0x10u);
    const u32 object = self->f4;
    if (object == 0u) gt_core_null_object_check(game);
    frame.close();
    func_08C3139C(game, object, arg);
}

// ---- 0x08AA90B8: the same member/assert shape, tail 0x08C3138C(obj, a1). ----
GT_FUNCTION(0x08AA90B8u, func_08AA90B8, Void, (Game &game, Ptr<Object_08AA90B8> self, Ptr<Object_08AA1DE8_1> arg)) {
    const Ptr<Object_08AA1DE8> object = self->f4;
    {
        GT_FRAME(0x10u);
        if (object == 0u) gt_core_null_object_check(game);
    }
    func_08C3138C(game, object, arg);
}

GT_FUNCTION(0x08AA9158u, func_08AA9158, Void, (Game &game, Ptr<Object_08AA9158> self, Ptr<Object_08AA1CF8_1> argument)) {
    const u32 object = self->f4;
    if (object == 0u) gt_core_null_object_check(game);
    func_08C3137C(game, object, argument);
}

// 0x08AA91A0 (self = a holder, a1, a2, a3): tail-calls 0x08C31374(member at +4, a1, a2, a3); a null member asserts with
// 0x08CB30B0.
GT_FUNCTION(0x08AA91A0u, forward_three_to_held_3, Void, (Game &game, Ptr<Object_08AA1C8C_1> self, Ptr<Object_08AA1C8C_1> second, u32 third, u32 fourth)) {
    Ptr<Object_08AA1C8C> member = 0u;
    {
        GT_FRAME(0x10u);
        member = self->member;
        if (member == 0u) gt_core_null_object_check(game);
    }
    func_08C31374(game, member, second, third, fourth);
}

GT_FUNCTION(0x08AA91F8u, func_08AA91F8, Void, (Game &game, Ptr<Object_08AA91F8> self, Ptr<Object_08AA1C2C_1> argument)) {
    const u32 object = self->f4;
    if (object == 0u) gt_core_null_object_check(game);
    func_08C3134C(game, object, argument);
}

GT_FUNCTION(0x08AA9240u, func_08AA9240, Void, (Game &game, Ptr<Object_08AA8F38> o, u32 x)) {
    const Ptr<Object_08A71B00> object = o->stream;
    if (object == 0u) {
        GT_FRAME(0x10u);
        gt_core_null_object_check(game);
    }
    func_08C312E4(game, object, x);
}

GT_FUNCTION(0x08AA9288u, func_08AA9288, Void, (Game &game, Ptr<Object_08AA9288> self, Ptr<Object_08AA1B84_1> argument)) {
    const u32 object = self->f4;
    if (object == 0u) gt_core_null_object_check(game);
    func_08C31344(game, object, argument);
}

// func_08AA92D0(this, x) -> func_08C3133C(the object at +0x4, x) (gt_core_null_object_check(message) when null).
GT_FUNCTION(0x08AA92D0u, func_08AA92D0, Void, (Game &game, Ptr<Object_08AA92D0> self, u32 x)) {
    const Ptr<Object_08AA1B3C> object = self->f4;
    if (object == 0u) {
        GT_FRAME(0x10u);
        gt_core_null_object_check(game);
    }
    func_08C3133C(game, object, x);
}

GT_FUNCTION(0x08AA9318u, func_08AA9318, Void, (Game &game, Ptr<Object_08AA9318> self, Ptr<u16> argument)) {
    const Ptr<Object_08AA1AD8> object = self->f4;
    if (object == 0u) gt_core_null_object_check(game);
    func_08C31334(game, object, argument);
}

// ---- 0x08AA9360: obj = this->+4 (checked); tail 0x08C3132C(obj, arg_word & 0xFFFF). ----
GT_FUNCTION(0x08AA9360u, forward_halfword_to_held, Void, (Game &game, Ptr<Object_08AA9360> self, u32 arg_word)) {
    GT_FRAME(0x10u);
    const Ptr<Object_08AA1A8C> object = self->held_object;
    const u32 arg = arg_word & 0xFFFFu;
    if (object == 0u) gt_core_null_object_check(game);
    frame.close();
    func_08C3132C(game, object, arg);
}

// ---- 0x08AA93A8: the same shape, tail 0x08C31324(obj, a1). ----
GT_FUNCTION(0x08AA93A8u, func_08AA93A8, Void, (Game &game, Ptr<Object_08AA93A8> self, Ptr<u16> arg)) {
    const Ptr<Object_08AA1A28> object = self->f4;
    {
        GT_FRAME(0x10u);
        if (object == 0u) gt_core_null_object_check(game);
    }
    func_08C31324(game, object, arg);
}

// ---- 0x08AA9438: the same shape, tail 0x08C24C48(obj, a1). ----
GT_FUNCTION(0x08AA9438u, func_08AA9438, Void, (Game &game, Ptr<Object_08AA9438> self, u32 arg)) {
    const Ptr<Object_08A71B00> object = self->f4;
    {
        GT_FRAME(0x10u);
        if (object == 0u) gt_core_null_object_check(game);
    }
    func_08C24C48(game, object, arg);
}

GT_FUNCTION(0x08AA94C8u, func_08AA94C8, Void, (Game &game, Ptr<Object_08AA94C8> self, u32 argument)) {
    const Ptr<Object_08AA1988> object = self->f4;
    if (object == 0u) gt_core_null_object_check(game);
    func_08C3130C(game, object, argument);
}

// ---- 0x08AA9558: obj = this->+4 (checked); tail 0x08C312FC(obj, a1). ----
GT_FUNCTION(0x08AA9558u, func_08AA9558, Void, (Game &game, Ptr<Object_08AA9558> self, Ptr<u8> arg)) {
    GT_FRAME(0x10u);
    const u32 object = self->f4;
    if (object == 0u) gt_core_null_object_check(game);
    frame.close();
    func_08C312FC(game, object, arg);
}

// ---- 0x08AA95A0: the same shape, tail 0x08C312F4(obj, arg_word & 0xFF). ----
GT_FUNCTION(0x08AA95A0u, forward_byte_to_held_2, Void, (Game &game, Ptr<Object_08AA95A0> self, u32 arg_word)) {
    const Ptr<Object_08AA18F0> object = self->held_object;
    const u32 arg = arg_word & 0xFFu;
    {
        GT_FRAME(0x10u);
        if (object == 0u) gt_core_null_object_check(game);
    }
    func_08C312F4(game, object, arg);
}

// 0x08AA9744 (a0 = the object): the vtable 0x08CD5358 at *this, 0x08C2FBF8 over the three words at +0x38 / +0x3C /
// +0x40 (sp is its scratch), then the vector at +0x38 freed with 0x08A5BC54 (its size from the word distance, rounded
// down to a multiple of four), the containers at +0x20 and +8 destroyed with their words at +8, and +4 with 0x08A5B9EC.
GT_FUNCTION(0x08AA9744u, destroy_string_range_containers, Word, (Game &game, Ptr<Object_08AA961C> self)) {
    GT_FRAME(0x20u);
    self->method_table = methods_08CD5358;
    const Ptr<Object_08AA961C_list> vector = self + 0x38u;
    release_string_range_2(game, vector->begin, vector->end);
    const Ptr<u32> begin = vector->begin;
    if (begin != 0u) {
        free_memory(game, begin);
    }
    const Ptr<Object_0896BF44> member = address_of(self->f20);
    erase_subtree_3(game, member, member->string_tree.parent.root);
    const Ptr<Object_0896BF44> other = self + 0x8u;
    destroy_string_tree_via_erase_str(game, other, other->string_tree.parent.root);
    return gt_core_holder_destroy(game, address_of(self->source_holder));
}

// 0x08AA98E4 (a0 = self): vtable 0x08CD5358, 0x08A71E28(self + 4), then three empty circular lists at +8, +0x20 and
// +0x38 (each {next+0 = 0, prev at +4 = its tail, its own next at +0xC / +0x10}); v0 = self + 8.
GT_FUNCTION(0x08AA98E4u, Class_08CD5358_construct, Word, (Game &game, Ptr<Object_08AA961C> self, u32 source)) {
    GT_FRAME(0x10u);
    self->method_table = methods_08CD5358;
     // the vtable also sits in v0 across the call
    func_08A71E28(game, address_of(self->source_holder), source);
    const Ptr<Object_0896BF44> head = self + 8u;
    const Ptr<Object_0896BF44> tail = address_of(self->f20);
    head->string_tree.entry.f0 = 0u;
    head->string_tree.rightmost.f0 = address_of(head->string_tree);
    head->string_tree.node_colour = 0u;
    head->string_tree.parent.root = 0u;
    head->string_tree.leftmost.leftmost = address_of(head->string_tree);
    tail->string_tree.rightmost.f0 = address_of(tail->string_tree);
    tail->string_tree.node_colour = 0u;
    tail->string_tree.entry.f0 = 0u;
    tail->string_tree.parent.root = 0u;
    tail->string_tree.leftmost.leftmost = address_of(tail->string_tree);
    self->f20.string_tree.entry.key = 0u;
    self->f20.string_tree.entry.fC = 0u;
    self->f20.string_tree.entry.f8 = 0u;
    return head;
}

// Class_08CD5358_construct_2(this): vtable 0x08CD5358, func_08A71E28(this + 4), the list heads at +0x8 (self-linked through +0xC) and +0x20 (through
// +0x24), +0x38 cleared.
GT_FUNCTION(0x08AA9960u, Class_08CD5358_construct_2, Void, (Game &game, Ptr<Object_08AA961C> self, u32 source)) {
    self->method_table = methods_08CD5358;
    {
        GT_FRAME(0x10u);
        (void)func_08A71E28(game, address_of(self->source_holder), source);
    }
    put(game, self + 28u, 0u);
    put(game, self + 24u, self + 12u);
    self->fC = 0u;
    put(game, self + 16u, 0u);
    put(game, self + 20u, self + 12u);
    self->f20.string_tree.rightmost.f0 = address_of(self->f20.string_tree);
    self->f20.string_tree.node_colour = 0u;
    self->f20.string_tree.entry.f0 = 0u;
    self->f20.string_tree.parent.root = 0u;
    self->f20.string_tree.leftmost.leftmost = address_of(self->f20.string_tree);
    self->f20.string_tree.entry.key = 0u;
    self->f20.string_tree.entry.fC = 0u;
    self->f20.string_tree.entry.f8 = 0u;
}

// 0x08AA9AC8 (a0 = an object, a1 = a second word): 0x08B85EB8 fills a block on the frame, 0x08C31E0C(a0 + 8, block) finds an
// entry; the block's first word minus 0xC is released (0x08B8542C) unless it is the sentinel 0x08D74FD0 or 0x08B60804 says it
// is still in use; v0 = the word at +0x14 of the entry, or 0 when the entry is the end marker a0 + 0xC.
GT_FUNCTION(0x08AA9AC8u, find_named_entry_value, Word, (Game &game, Ptr<Object_08AA8F38> self, u32 second)) {
    GT_FRAME(0x20u);
    GT_LOCAL(u32, block, 4u);
    String_from_text(game, pointer_cast<Object_08B85EB8>(&block), second, frame.at(1));
    const Ptr<Object_08C00B08_result> entry = find_entry_in_string_tree(game, address_of(self->map), address_of(block));
    const u32 node = block - 0xCu;
    if (node != &g_empty_string_sentinel) {
        const s32 order = static_cast<s32>(exchange_and_add(game, block - 4u, 0xFFFFFFFFu));
        if (order <= 0) String_free_block(game, node);
    }
    return self + 0xCu == entry ? 0u : u32(entry->f14);
}

GT_FUNCTION(0x08AA9D34u, write_key_stamp, Void, (Game &game, Ptr<Object_08AA9BEC> self, Ptr<u32> key)) {
    GT_FRAME(0x10u);
    const u32 value = get_or_assign_key_stamp(game, self, key);
    const Ptr<Object_08A71B00> object = self->key_stamp;
    if (object == 0u) gt_core_null_object_check(game);
    frame.close();
    write_variable_length_integer(game, object, value);
}

GT_FUNCTION(0x08AAB540u, func_08AAB540, Word, (Game &, Ptr<u32> first)) {
    return first;
}

// 0x08AAB548: obj = *a0 (table), idx = word(a0+4). If idx < word(table-0xC): word(a0+4) = idx+1; if word(table-4) >= 0,
// call 0x08B88FF8(a0) and reload table = *a0; v0 = (signed byte) table[idx]. Otherwise v0 = -1.
GT_FUNCTION(0x08AAB548u, func_08AAB548, Word, (Game &game, Ptr<Object_08AAB548> self)) {
    GT_FRAME(0x10u);
    u32 table = self->table;
    const u32 index = self->index;
    u32 value = 0xFFFFFFFFu;
    if (index < word(game, table - 0xCu)) {
        self->index = index + 1u;
        if (static_cast<s32>(word(game, table - 4u)) >= 0) {
            String_leak_hard(game, pointer_cast<u32>(self));
            table = self->table;
        }
        value = static_cast<u32>(static_cast<s32>(static_cast<s8>(static_cast<u32>(u8_at(game, (table + index))))));
    }
    return value;
}

// Refcounted assignment: the callee stores into *a0 from the object *source, then +4 is cleared; v0 is the callee's.
GT_FUNCTION(0x08AAB5B4u, assign_string_and_clear, Word, (Game &game, Ptr<Object_08AAB5B4> self, Ptr<u32> source)) {
    GT_FRAME(0x10u);
    const u32 result = String_copy(game, pointer_cast<Object_08B88F44>(self), source);
    self->f4 = 0u;
    return result;
}

// Constructors: func_08AAB5DC (the vtable 0x08D74FDC), Class_08CD7C08_construct_2 (Class_08CD7C38_construct, the vtable,
// Class_08CD7B68_construct_2(this + 0xF8), then init_pointer_and_callbacks), hStream_construct (SlotObject_construct, the vtable, 2 at +0x14,
// 0 at +0x18).
GT_FUNCTION(0x08AAB5DCu, func_08AAB5DC, Void, (Game &game, Ptr<u32> stream)) {
    constexpr u32 kVtable4FDC = &g_empty_string_table;
    *stream = kVtable4FDC;
}

// func_08AAB5DC with other constants:
GT_FUNCTION(0x08AAB5F0u, func_08AAB5F0, Word, (Game &game, Ptr<u32> self)) {
    constexpr u32 kVtable4FDC = &g_empty_string_table;
    *self = kVtable4FDC;
    return kVtable4FDC;
}

// append_formatted_value_2(self, value) -> self: gt_libc_sprintf formats value with the pattern at 0x08CB318C into a frame buffer, then
// String_append_text(self, buffer, gt_libc_strlen(buffer)).
GT_FUNCTION(0x08AAB604u, append_formatted_value_2, Word, (Game &game, u32 self, Ptr<Object_08A54104_1> value)) {
    GT_FRAME(0x30u);
    GT_LOCAL(u8, buffer, 0u);
    gt_libc_sprintf(game, address_of(buffer), text_08CB318C, value);
    const u32 length = gt_libc_strlen(game, address_of(buffer));
    String_append_text(game, self, &buffer, length);
    return self;
}

// String assign from a char*: v0 = the object.
GT_FUNCTION(0x08AAB654u, append_text_2, Word, (Game &game, u32 self, Ptr<u8> text, u32 count)) {
    GT_FRAME(0x10u);
    String_append_text(game, self, text, count);
    return self;
}

// 08AAB67C: appends a byte to a counted buffer whose header sits 0xC bytes below the pointer stored at a0; grows it first when
// needed (08B864EC), then writes the terminator byte from 0x08CB7430 after the new end.
GT_FUNCTION(0x08AAB67Cu, append_char, Word, (Game &game, Ptr<Object_08AAB67C> self, u32 ch_word)) {
    const u32 ch = ch_word & 0xFFu;
    {
        GT_FRAME(0x10u);
        const Ptr<u8> base0 = self->f0;
        const u32 size0 = word(game, base0 - 0xCu);
        const u32 cap = word(game, base0 - 8u);
        const u32 need = size0 + 1u;
        const bool grow = cap < need || static_cast<s32>(word(game, base0 - 4u)) > 0;
        if (grow) reserve_byte_string_capacity(game, pointer_cast<u32>(self), need);
        const Ptr<u8> base = self->f0;
        const u32 size = word(game, base - 0xCu);
        put8(game, base + size, ch);
        put(game, base - 4u, 0u);
        put(game, base - 0xCu, need);
        base[need] = g_narrow_string_terminator;
    }
    return self;
}

GT_FUNCTION(0x08AAB710u, append_text_3, Word, (Game &game, u32 self, u32 packed_colour)) {
    GT_FRAME(0x10u);
    append_byte_string_in_place(game, self, packed_colour);
    return self;
}

GT_FUNCTION(0x08AAB738u, assign_string_and_clear_2, Word, (Game &game, Ptr<Object_08AAB738> self, Ptr<u32> source)) {
    GT_FRAME(0x10u);
    const u32 result = String_copy(game, pointer_cast<Object_08B88F44>(self), source);
    self->f4 = 0u;
    return result;
}

// 0x08AAB7B0: the same with input_value's low byte zero-extended and 0x08CB3194.
GT_FUNCTION(0x08AAB7B0u, append_unsigned_byte, Void, (Game &game, u32 self, u32 input_value)) {
    GT_FRAME(0x30u);
    GT_LOCAL(u8, buffer, 0u);
    gt_libc_sprintf(game, address_of(buffer), text_08CB3194, input_value & 0xFFu);
    const u32 text = gt_libc_strlen(game, address_of(buffer));
    String_append_text(game, self, &buffer, text);
}

// 0x08AAB850: the same with input_value's low half zero-extended and 0x08CB3194.
GT_FUNCTION(0x08AAB850u, append_unsigned_short, Void, (Game &game, u32 self, u32 input_value)) {
    GT_FRAME(0x30u);
    GT_LOCAL(u8, buffer, 0u);
    gt_libc_sprintf(game, address_of(buffer), text_08CB3194, input_value & 0xFFFFu);
    const u32 text = gt_libc_strlen(game, address_of(buffer));
    String_append_text(game, self, &buffer, text);
}

// append_signed_int(out, x) -> out, set by String_append_text(out, text, its length) to x formatted with the
// format at 0x08CB3190 (gt_libc_sprintf / gt_libc_strlen).
GT_FUNCTION(0x08AAB8A0u, append_signed_int, Void, (Game &game, u32 out, u32 x)) {
    GT_FRAME(0x30u);
    GT_LOCAL(u8, local_0, 0u);
    (void)gt_libc_sprintf(game, address_of(local_0), text_08CB3190, x);
    const u32 length = gt_libc_strlen(game, address_of(local_0));
    (void)String_append_text(game, out, &local_0, length);
}

// 0x08AAB8F0: the same with input_value unchanged and 0x08CB3194.
GT_FUNCTION(0x08AAB8F0u, append_unsigned_int, Word, (Game &game, u32 self, u32 input_value)) {
    GT_FRAME(0x30u);
    GT_LOCAL(u8, buffer, 0u);
    gt_libc_sprintf(game, address_of(buffer), text_08CB3194, input_value);
    const u32 text = gt_libc_strlen(game, address_of(buffer));
    String_append_text(game, self, &buffer, text);
    return self;
}

// append_unsigned_long(this) -> this: a local made by gt_libc_sprintf(&local, 0x08CB31A0), gt_libc_strlen(&local) -> n, then
// String_append_text(this, &local, n).
GT_FUNCTION(0x08AAB98Cu, append_unsigned_long, Void, (Game &game, u32 self, u32, u32, u32)) {
    GT_FRAME(0x30u);
    GT_LOCAL(u8, local_0, 0u);
    (void)gt_libc_sprintf(game, address_of(local_0), text_08CB31A0);
    const u32 n = gt_libc_strlen(game, address_of(local_0));
    (void)String_append_text(game, self, &local_0, n);
}

// 0x08AABA34 (a0 = string object, a2/a3 = arguments): formats 0x08CB31B0 into a 0x50-byte frame buffer with the two
// arguments in a3/t0 (t1 repeats a3), then 0x08BEED1C(this, buffer, length). v0 = this.
GT_FUNCTION(0x08AABA34u, append_formatted_arguments, Word, (Game &game, u32 self, u32, u32 arg2, u32 arg3, u32, u32, u32, u32)) {
    GT_FRAME(0x50u);
    GT_LOCAL(u8, local_0, 0u);
    gt_libc_snprintf(game, address_of(local_0), 0x40u, text_08CB31B0, arg3, arg2, arg3);
    const u32 length = gt_libc_strlen(game, address_of(local_0));
    String_append_text(game, self, &local_0, length);
    return self;
}

// append_c_string_3(self, text) -> self: String_append_text(self, text, gt_libc_strlen(text)).
GT_FUNCTION(0x08AABA8Cu, append_c_string_3, Word, (Game &game, u32 self, Ptr<u8> text)) {
    GT_FRAME(0x10u);
    const u32 length = gt_libc_strlen(game, text);
    String_append_text(game, self, text, length);
    return self;
}

GT_FUNCTION(0x08AABAD4u, stUShort_the_class, Word, (Game &game)) {
    return g_st_ushort_class_handle;
}

GT_FUNCTION(0x08AABAE0u, stUShort_holder_class, Word, (Game &game)) {
    return stUShort_the_class(game);
}

GT_FUNCTION(0x08AABAE8u, stUShort_make_class, Word, (Game &game)) {
    GT_FRAME(0x10u);
    const u32 result = create_flagged_module(game);
    g_st_ushort_class_handle = result;
    return result;
}

GT_FUNCTION(0x08AABB0Cu, stUShort_forget_class, Word, (Game &game)) {
    g_st_ushort_class_handle = 0u;
    return ((data_st_u_short_class) & 0xFFFF0000u);
}

GT_FUNCTION(0x08AABB18u, stUShort_enlist_class, Word, (Game &game, u32 phase, u32 priority)) {
    static_cast<void>(game.rt);
    if (phase != 1u) {
        return 1u;
    }
    if (priority == 0xFFFFu) {
        return ClassRecord_enlist(game, &g_class_record_st_ushort, text_08CB31C0, 0x38u, 0x08AABAE8u, 0x08AABEF4u, 0x08AABB0Cu);
    }
    return 0xFFFFu;
}

GT_FUNCTION(0x08AABB74u, stUShort_take_if_class, Word, (Game &game, u32 out, Ptr<Object_08AABB74_1> source)) {
    GT_FRAME(0x10u);
    const u32 object = source->f0;
    if (object == 0u) return 0u;
    const u32 type = stUShort_holder_class(game);
    if (gt_game_isInstanceOf(game, object, type) == 0u) {
        return 0u;
    }
    gt_core_holder_reset(game, out, source->f0);
    return 1u;
}

GT_FUNCTION(0x08AABC8Cu, stUShort_holder_from, Word, (Game &game, u32 self, u32 argument_value)) {
    constexpr u32 kTableArgument = &g_empty_holder;
    {
        GT_FRAME(0x10u);
        Holder_copy_6(game, self, kTableArgument);
    }
    return stUShort_take_or_empty(game, self, argument_value);
}

// 0x08AABCCC: call 0x08A52AB0(a0, 0x08CF6ED8); tail 0x08AABBE0(a0, a1).
GT_FUNCTION(0x08AABCCCu, stUShort_holder_from_2, Word, (Game &game, u32 self, u32 other)) {
    {
        GT_FRAME(0x10u);
        Holder_copy_6(game, self, &g_empty_holder);
    }
    return stUShort_take_or_empty(game, self, other);
}

GT_FUNCTION(0x08AABD0Cu, func_08AABD0C, Word, (Game &game, u32 target, u32 source)) {
    return func_08A52AA0(game, target, source);
}

GT_FUNCTION(0x08AABD14u, func_08AABD14, Word, (Game &game, u32 target, u32 source)) {
    return func_08A52AA0(game, target, source);
}

GT_FUNCTION(0x08AABD1Cu, func_08AABD1C, Word, (Game &game, u32 target, u32 source)) {
    return Holder_copy_6(game, target, source);
}

GT_FUNCTION(0x08AABD24u, func_08AABD24, Word, (Game &game, u32 target, u32 source)) {
    return Holder_copy_6(game, target, source);
}

GT_FUNCTION(0x08AABD2Cu, stUShort_get_value, Word, (Game &game, Ptr<stUShort> output, u32, Ptr<Object_08AABD2C_2> field)) {
    // Builds the formatted text of the field's value and assigns it to the output string.
    GT_FRAME(0x20);
    GT_LOCAL(u32, local_0, 0u);
    Ptr<u16> value = field->f1C;
    if (value == 0) {
        const Ptr<Object_08AABD2C_node> node = field->node;
        if (node == 0) gt_core_null_object_check(game);
        value = node->fC;
    }
    assign_ushort_from_low_halfword(game, &local_0, *value);
    Holder_copy_3(game, output, &local_0);
    gt_core_holder_destroy(game, &local_0);
    return output;
}

GT_FUNCTION(0x08AABF00u, create_ushort, Word, (Game &game, u32 out)) {
    // Creates a named 0x38-byte object and returns it through a smart pointer assigned to a0.
    GT_FRAME(0x20u);
    GT_LOCAL(Object_08A69B3C, local_0, 0u);
    GT_LOCAL(u32, local_4, 4u);
    GT_LOCAL(u32, local_8, 8u);
    const Ptr<stUShort> object = allocate_memory(game, 0x38u, 4u);
    Symbol_from_text(game, &local_0, text_08CB322C);
    stType_construct_5(game, pointer_cast<Object_08A52660>(object), address_of(local_0));
    Symbol_release(game, &local_0.symbol);
    object->method_table = methods_of_stUShort;
    local_4 = object;
    Holder_copy_6(game, address_of(local_8), address_of(local_4));
    if (out != address_of(local_8)) gt_core_holder_reset(game, out, local_8);
    return gt_core_holder_destroy(game, &local_8);
}

GT_FUNCTION(0x08AABF9Cu, stUByte_the_class, Word, (Game &game)) {
    return g_st_ubyte_class_handle;
}

GT_FUNCTION(0x08AABFA8u, stUByte_holder_class, Word, (Game &game)) {
    return stUByte_the_class(game);
}

GT_FUNCTION(0x08AABFB0u, stUByte_make_class, Word, (Game &game)) {
    GT_FRAME(0x10u);
    const u32 result = create_flagged_module(game);
    g_st_ubyte_class_handle = result;
    return result;
}

GT_FUNCTION(0x08AABFD4u, stUByte_forget_class, Word, (Game &game)) {
    g_st_ubyte_class_handle = 0u;
    return ((data_st_u_byte_class) & 0xFFFF0000u);
}

GT_FUNCTION(0x08AABFE0u, stUByte_enlist_class, Word, (Game &game, u32 phase, u32 priority)) {
    static_cast<void>(game.rt);
    if (phase != 1u) {
        return 1u;
    }
    if (priority == 0xFFFFu) {
        return ClassRecord_enlist(game, &g_class_record_st_ubyte, text_08CB3240, 0x38u, 0x08AABFB0u, 0x08AAC3BCu, 0x08AABFD4u);
    }
    return 0xFFFFu;
}

} // namespace gt::game
