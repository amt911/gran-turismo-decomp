// Functions from 08C54000 on, in address order.
#include "gt/globals/08C95.hpp"
#include "gt/globals/08CB5.hpp"
#include "gt/globals/08CDA.hpp"
#include "gt/globals/08CDB.hpp"
#include "gt/globals/08CDC.hpp"
#include "gt/types/08B5.hpp"
#include "gt/types/08B6.hpp"
#include "gt/types/08C5.hpp"
#include "gt/types/shared.hpp"
#include "gt/functions/08B5.hpp"
#include "gt/functions/08B6.hpp"
#include "gt/functions/08C5.hpp"
#include "gt/functions/08C7.hpp"
#include "gt/game/typed.hpp"
#include "gt/game/stream_failure.hpp"

namespace gt::game {

using namespace structured;

GT_FUNCTION(0x08C5400Cu, StdioFilebuf_construct, Word, (Game &game, Ptr<Object_08C53F94> self)) {
    GT_FRAME(0x10u);
    construct_with_lookup_2(game, self);
    self->method_table = methods_08CDAF38;
    return methods_08CDAF38;
}

GT_FUNCTION(0x08C5403Cu, StdioFilebuf_construct_2, Word, (Game &game, Ptr<Object_08C53F94> self)) {
    GT_FRAME(0x10u);
    construct_with_lookup_2(game, self);
    self->method_table = methods_08CDAF38;
    return methods_08CDAF38;
}

// Sets the object at a0 to vtable 0x08CDC298, calls 0x08C78130 on it and 0x08B61708 on its +0x24 part, then sets the vtable to
// 0x08CDBDF0 and tail-calls 0x08B5D34C on its +0x1C part.
GT_FUNCTION(0x08C5457Cu, destroy_file_stream_and_reference, Void, (Game &game, Ptr<Object_08C5457C> self)) {
    {
        GT_FRAME(0x10u);
        self->method_table = methods_08CDC298;
        close_file_stream(game, pointer_cast<Object_08C76AFC>(self));
        func_08B61708(game, address_of(self->file_handle));
        self->method_table = methods_08CDBDF0;
    }
    release_reference_3(game, address_of(self->locale));
}

// Sets the object at a0 to vtable 0x08CDC298, calls 0x08C78130 on it and 0x08B61708 on its +0x24 part, then sets the vtable to
// 0x08CDBDF0 and tail-calls 0x08B5D34C on its +0x1C part (same as destroy_file_stream_and_reference).
GT_FUNCTION(0x08C545ECu, StdioFilebuf_destroy, Void, (Game &game, Ptr<Object_08C53F94> self)) {
    {
        GT_FRAME(0x10u);
        self->method_table = methods_08CDC298;
        close_file_stream(game, pointer_cast<Object_08C76AFC>(self));
        func_08B61708(game, address_of(self->file));
        self->method_table = methods_08CDBDF0;
    }
    release_reference_3(game, address_of(self->reference));
}

// Getter: returns the word at +0x14 of a0.
GT_FUNCTION(0x08C5465Cu, func_08C5465C, Word, (Game &game, Ptr<Object_08C5465C> self)) {
    return self->f14;
}

GT_FUNCTION(0x08C54664u, func_08C54664, Word, (Game &game, Ptr<Object_08C54664> self)) {
    return self->f78;
}

GT_FUNCTION(0x08C5466Cu, func_08C5466C, Word, (Game &game, Ptr<Object_08C5466C> self)) {
    return self->f10;
}

GT_FUNCTION(0x08C54674u, func_08C54674, Void, (Game &game, Ptr<Object_08C54674> self)) {
    self->method_table = methods_08CDB088;
    destroy_callback_list_and_reference(game, pointer_cast<Object_08B6534C>(self));
}

GT_FUNCTION(0x08C54684u, Ios_destroy, Void, (Game &game, Ptr<Object_08C54674> self)) {
    self->method_table = methods_08CDB088;
    destroy_callback_list_and_reference(game, pointer_cast<Object_08B6534C>(self));
}

GT_FUNCTION(0x08C54694u, Ios_destroy_and_free, Void, (Game &game, Ptr<Object_08C54674> self)) {
    self->method_table = methods_08CDB088;
    {
        GT_FRAME(0x10u);
        destroy_callback_list_and_reference(game, pointer_cast<Object_08B6534C>(self));
    }
    operator_delete(game, self);
}

GT_FUNCTION(0x08C546C8u, func_08C546C8, Word, (Game &game, Ptr<Object_08C546C8> self)) {
    return self->f70;
}

// Swaps the field at +0x70, returning the old value.
GT_FUNCTION(0x08C546D0u, func_08C546D0, Word, (Game &game, Ptr<Object_08C546D0> object, u32 value)) {
    const u32 previous = object->f70;
    object->f70 = value;
    return previous;
}

GT_FUNCTION(0x08C54774u, func_08C54774, Word, (Game &, u32 first)) {
    return first;
}

// Ios_init(this, a1): initialize_format_state(this, a1), func_08C548C4(this, this + 0x6C); bytes this[0x74], this[0x75] = 0, this[0x70] = this[4] = 0;
// this[0x78] = a1; this[5] = the word at 0x08C95F64 (a1 set) or 0x08C95F70 (a1 null). v0 = that word.
// Branches the routes do not take (checked against the asm by hand, reading the branch targets): a null a1 (beqz to the other constant: 0x08C95F70; the delay slot `sw a1, 0x78(this)` runs on both paths).
GT_FUNCTION(0x08C54A7Cu, Ios_init, Word, (Game &game, Ptr<Object_08B658FC> self, u32 argument)) {
    GT_FRAME(0x10u);
    (void)initialize_format_state(game, self);
    (void)func_08C548C4(game, self, self + 0x6Cu);
    self->f74 = 0u;
    self->f75 = 0u;
    self->f70 = 0u;
    self->f10 = 0u;
    self->f78 = argument;
    const u32 value = word(game, argument != 0u ? data_ios_init_value_true.address : data_ios_init_value_false.address);
    self->f14 = value;
    return value;
}

// Returns 1 when the word at +0x14 of a0 is zero, else 0.
GT_FUNCTION(0x08C54BECu, func_08C54BEC, Word, (Game &game, Ptr<Object_08C54BEC> self)) {
    return self->f14 < 1u ? 1u : 0u;
}

// mWidget_get_active with other constants:
GT_FUNCTION(0x08C54BF8u, func_08C54BF8, Word, (Game &game, Ptr<Object_08C54BF8> self)) {
    return self->f14 & 1u;
}

// func_08AC2230 with other constants:
GT_FUNCTION(0x08C54C04u, func_08C54C04, Word, (Game &game, Ptr<Object_08C54C04> self)) {
    return (self->f14 >> 1) & 1u;
}

// True when bit 0 or 2 of the flags at +0x14 is set.
GT_FUNCTION(0x08C54C10u, func_08C54C10, Word, (Game &game, Ptr<Object_08C54C10> self)) {
    return (self->f14 & 0x5u) != 0u ? 1u : 0u;
}

// 0x08C54C20 (a0 = the answer, a1 = an object with a child at +0x78, a2 = a value): copy_shared_reference(a0, a1 + 0x6C),
// imbue_locale(sp + 4, a1, a2) with release_reference_3(sp + 4), func_08C548C4(a1, a2), and — when the child exists —
// copy_shared_reference(sp, child + 0x1C), the child's virtual +8(a1 = a2), assign_retain_release_reference(child + 0x1C, a2) and
// release_reference_3(sp). v0 = a0.
GT_FUNCTION(0x08C54C20u, imbue_stream_locale, Word, (Game &game, u32 self, Ptr<Object_08B6534C> holder, u32 value)) {
    GT_FRAME(0x30u);
    GT_LOCAL(Object_08B5C450, local_0, 0u);
    GT_LOCAL(Object_08B5C450, local_4, 4u);
    copy_shared_reference(game, self, address_of(holder->locale));
    imbue_locale(game, address_of(local_4), holder, value);
    release_reference_3(game, &local_4);
    func_08C548C4(game, holder, value);
    const Ptr<Object_08C54C20_child> child = holder->child;
    if (child != 0u) {
        copy_shared_reference(game, &local_0, address_of(child->locale));
        call_pointer(game, child->method_table->f8, {child, value});
        assign_retain_release_reference(game, address_of(child->locale), value);
        release_reference_3(game, &local_0);
    }
    return self;
}

// 0x08C54CFC: stores the bits at +0x14 (with bit 0 set when the word at +0x78 is 0) and throws (0x08B5AA30) when any of them is
// in the mask at +0x10; v0 = that intersection.
GT_FUNCTION(0x08C54CFCu, Ios_clear, Word, (Game &game, Ptr<Object_08C54CFC> object, u32 bits)) {
    object->state = object->stream_buffer == 0u ? (bits | 1u) : bits;
    const u32 value = object->state;
    const u32 result = object->mask & value;
    if (result != 0u) {
        GT_FRAME(0x10u);
        return throw_ios_failure(game, text_08CB57D0);
    }
    return result;
}

GT_FUNCTION(0x08C54D74u, func_08C54D74, Word, (Game &game, Ptr<Object_08C54D74> first, u32 second)) {
    (void)first;
    (void)second;
    first->f10 = second;
    return Ios_clear(game, pointer_cast<Object_08C54CFC>(first), first->f14);
}

// The stream state setters (a0 = the object, a1 = the bits): the exception mask is the word at +0x10, the state the word at +0x14.
// 0x08C54D8C ORs the bits into the state and calls 0x08B6250C when any of them is in the mask (v0 = the new state).
GT_FUNCTION(0x08C54D8Cu, set_state_bits, Word, (Game &game, Ptr<Object_08C54D8C> object, u32 bits)) {
    const u32 state = object->state | bits;
    const u32 value = bits & object->mask;
    object->state = state;
    if (value != 0u) {
        GT_FRAME(0x10u);
        return throw_again(game);
    }
    return state;
}

// Returns a0 unless bit 0 or 2 of the word at +0x14 is set.
GT_FUNCTION(0x08C54DC0u, func_08C54DC0, Word, (Game &game, Ptr<Object_08C54DC0> self)) {
    const u32 busy = self->f14 & 0x5u;
    return busy != 0u ? 0u : self.address;
}

// Whether any of bits 0 and 2 of the word at self+0x14 is set.
GT_FUNCTION(0x08C54DD4u, func_08C54DD4, Word, (Game &game, Ptr<Object_08C54DD4> self)) {
    const u32 flags = self->flags & 0x5u;
    return flags != 0u ? 1u : 0u;
}

GT_FUNCTION(0x08C54E74u, copy_stream_format, Word, (Game &game, Ptr<Object_08B6534C> self, Ptr<Object_08C54E74_1> source)) {
    GT_FRAME(0x30u);
    GT_LOCAL(Object_08B5C450, temporary, 0u);

    if (self == source) {
        return self;
    }

    const Ptr<Object_08B6543C_member> inline_records = address_of(self->inline_records);
    const s32 count = static_cast<s32>(source->count);
    Ptr<Object_08B6543C_member> records = inline_records;
    if (count >= 9) {
        records = static_cast<u32>(operator_new_array(game, static_cast<u32>(count) << 3));
        for (u32 i = 0u; i != source->count; ++i) {
            records[i].f0 = 0u;
            records[i].f4 = 0u;
        }
    }

    const Ptr<Object_08B6534C_node> holder = source->f18;
    if (holder != 0u) func_08B6085C(game, address_of(holder->reference_count), 1u);
    invoke_event_callbacks(game, self, 0u);
    const Ptr<Object_08B6543C_member> old_records = self->records;
    if (old_records != inline_records) {
        if (old_records != 0u) operator_delete_array(game, old_records);
        self->records = 0u;
    }
    release_callback_list(game, self);

    const s32 total = static_cast<s32>(source->count);
    self->callback_list = holder;
    if (total > 0) {
        const Ptr<Object_08C54E74_from> from = source->from;
        for (s32 i = 0; i != total; ++i) {
            records[i].f0 = from[i].f0;
            records[i].f4 = from[i].f4;
        }
    }
    self->records = records;
    self->capacity = static_cast<u32>(total);
    self->fC = source->fC;
    self->f8 = source->f8;
    self->f4 = source->f4;
    self->f70 = source->f70;

    if (source->f75 == 0u) {
                                               source->f74 = func_08C5477C(game, source, 0x20u);
                                               source->f75 = 1u;
                                           }
    if (self->f75 == 0u) {
                                             self->f74 = func_08C5477C(game, self, 0x20u);
                                             self->f75 = 1u;
                                         }
    self->f74 = source->f74;

    copy_shared_reference(game, &temporary, address_of(source->f6C));
    assign_retain_release_reference(game, address_of(self->locale), pointer_cast<Object_08B5D1E0_1>(&temporary));
    release_reference_3(game, &temporary);
    func_08C548C4(game, self, self + 0x6Cu);
    invoke_event_callbacks(game, self, 2u);
    self->f10 = source->f10;
    Ios_clear(game, pointer_cast<Object_08C54CFC>(self), self->f14);
    return self;
}

// 0x08C553B0 (a0 = a destination block, a1 = a record of six words): the words at +0, +4 and +0xC of the record are
// addresses, and the word at -0xC of each relocates a place inside the block (the compiler's "base of the subobject"):
// the record's +0x14 goes to that place of a1[0], the block's +4 is zeroed and its +8 keeps a1[0xC], the record's
// +0x10 goes at +8 of the place of a1[0xC], a1[4] to the block's +0 and a1[8] to the place of a1[4].
// v0 = the first of those places, v1 = the word from +0x14.
GT_FUNCTION(0x08C553B0u, install_vtable_pointers, Word, (Game &game, Ptr<Object_08C553B0> self, Ptr<Object_08C553B0_1> record)) {
    const u32 word_00 = record->f0;
    const u32 word_04 = record->f4;
    const u32 word_08 = record->f8;
    const u32 word_0C = record->fC;
    const u32 word_10 = record->f10;
    const u32 word_14 = record->f14;
    const Ptr<Object_08C553B0_result> place_00 = self + word(game, word_00 - 0xCu);
    const Ptr<Object_08C553B0_place_04> place_04 = self + word(game, word_04 - 0xCu);
    const Ptr<Object_08C553B0_place_0C> place_0C = self + word(game, word_0C - 0xCu);
    place_00->f0 = word_14;
    self->f4 = 0u;
    self->secondary_method_table = word_0C;
    place_0C->f8 = word_10;
    self->method_table = word_04;
    place_04->f0 = word_08;
    return place_00;
}

GT_FUNCTION(0x08C553FCu, func_08C553FC, Void, (Game &game, Ptr<u32> self)) {
    const u32 offset = word(game, *self - 0xCu);
    link_record_to_table_entries(game, self + offset);
}

GT_FUNCTION(0x08C55410u, func_08C55410, Void, (Game &game, u32 self)) {
    link_record_to_table_entries(game, self + 0xFFFFFFF8u);
}

// 0x08C5541C: links the 0xC-byte record `self` to the two entries of the table at 0x08CDB0E0 (their pointers are the table's
// words, relative to the entries' own +-0xC), sets the vtable 0x08CDB088 at +0xC, and tail-calls 0x08B6543C on self+0xC.
GT_FUNCTION(0x08C5541Cu, link_record_to_table_entries, Void, (Game &game, Ptr<Object_08C550E4> self)) {
    const Ptr<Object_08C5541C_table> table = pointer_cast<Object_08C5541C_table>(&g_stream_object_layout);
    const u32 first_link = table->first_link;
    const u32 second_link = table->second_link;
    const u32 second_entry_value = table->second_entry_value;
    const Ptr<Object_08C5541C_a1> first_entry = self + word(game, first_link - 0xCu);
    const Ptr<Object_08C5541C_a2> second_entry = self + word(game, second_link - 0xCu);
    const u32 first_entry_value = table->first_entry_value;
    self->member_method_table = first_link;
    first_entry->f8 = first_entry_value;
    self->f4 = 0u;
    self->main_method_table = second_link;
    second_entry->f0 = second_entry_value;
    self->part.method_table = methods_08CDB088;
    destroy_callback_list_and_reference(game, address_of(self->part));
}

GT_FUNCTION(0x08C55470u, func_08C55470, Void, (Game &game, Ptr<u32> self)) {
    const u32 offset = word(game, *self - 0xCu);
    destroy_and_delete(game, self + offset);
}

GT_FUNCTION(0x08C55484u, func_08C55484, Void, (Game &game, u32 self)) {
    destroy_and_delete(game, self + 0xFFFFFFF8u);
}

// Constructor of a class with virtual bases: installs the vtable pointers from the VTT.
GT_FUNCTION(0x08C55504u, install_virtual_base_vtables, Void, (Game &game, Ptr<Object_08C55504> self, Ptr<Object_08C55504_1> vtt)) {
    const u32 table1 = vtt->table1;
    const u32 table0 = vtt->table0;
    const u32 table3 = vtt->fC;
    const u32 offset1 = word(game, table1 - 0xCu);
    self->f4 = 0u;
    const Ptr<Object_08C55504_base1> base1 = self + offset1;
    const u32 offset3 = word(game, table3 - 0xCu);
    const u32 offset0 = word(game, table0 - 0xCu);
    const u32 table6 = vtt->f18;
    const u32 table2 = vtt->table2;
    const u32 table4 = vtt->f10;
    const u32 table5 = vtt->table5;
    const Ptr<Object_08C55504_base3> base3 = self + offset3;
    const Ptr<Object_08C55504_base0> base0 = self + offset0;
    base1->table2 = table2;
    base3->method_table = table4;
    self->table0 = table0;
    base0->f0 = table5;
    self->table6 = table6;
}

GT_FUNCTION(0x08C55560u, apply_manipulator, Word, (Game &game, Ptr<Object_08C55560> self, u32 function)) {
    {
        GT_FRAME(0x10u);
        const u32 table = self->method_table;
        low_word_before(game, table); call_address(game, function, {self + word(game, table - 0xCu)});
    }
    return self;
}

GT_FUNCTION(0x08C55594u, call_function_on_virtual_base, Word, (Game &game, Ptr<Object_08C55594> self, u32 function)) {
    {
        GT_FRAME(0x10u);
        const u32 table = self->method_table;
        low_word_before(game, table); call_address(game, function, {self + word(game, table - 0xCu)});
    }
    return self;
}

GT_FUNCTION(0x08C555C8u, func_08C555C8, Word, (Game &game, Ptr<u8> self)) {
    return *self;
}

GT_FUNCTION(0x08C555D0u, func_08C555D0, Word, (Game &game, Ptr<Object_08C555D0> self)) {
    return self->f4;
}

GT_FUNCTION(0x08C555D8u, read_line_with_lf_delimiter, Word, (Game &game, Ptr<Object_08B5FB4C> self, Ptr<u8> second, u32 third)) {
    u32 adjusted;
    {
        GT_FRAME(0x10u);
        adjusted = func_08C5477C(game, self + word(game, self->f0 - 0xCu), 0x0000000Au);
    }
    return get_line(game, self, second, third, adjusted);
}

// Sets a field of the virtual base; returns this.
GT_FUNCTION(0x08C55634u, func_08C55634, Word, (Game &game, Ptr<Object_08C55634> self, u32 value)) {
    const u32 table = self->method_table;
    const u32 offset = word(game, table - 0xCu);
    put(game, self + offset + 0x4u, value);
    return self;
}

// Stores value at +8 of the base at a0 plus the vtable offset -0xC; returns a0.
GT_FUNCTION(0x08C5564Cu, func_08C5564C, Word, (Game &game, Ptr<Object_08C5564C> self, u32 value)) {
    const u32 table = self->method_table;
    const Ptr<Object_08C5564C_base> base = self + word(game, table + 0xFFFFFFF4u);
    base->f8 = value;
    return self;
}

// Sets the basefield bits of the stream's flags from a numeric base (8, 10, 16; anything else clears them).
GT_FUNCTION(0x08C5573Cu, set_numeric_base, Word, (Game &game, Ptr<u32> stream, u32 base)) {
    const Ptr<Object_08C5573C_ios> ios = stream + word(game, *stream - 0xCu);
    u32 bits = 0x40u;
    if (base != 8u) {
        if (base == 0xAu) bits = 2u;
        else bits = base == 0x10u ? 8u : 0u;
    }
    ios->numeric_base = (ios->numeric_base & 0xFFFFFFB5u) | bits;
    return stream;
}

// Sets the bits bits in the state of the virtual base.
GT_FUNCTION(0x08C55788u, set_flag_bits, Word, (Game &game, Ptr<u32> self, u32 bits)) {
    const Ptr<Object_08C55788_base> base = self + word(game, *self - 0xCu);
    const u32 state = base->flags | bits;
    base->flags = state;
    return self;
}

// Clears the bits bits in the state of the virtual base.
GT_FUNCTION(0x08C557A8u, clear_flag_bits_2, Word, (Game &game, Ptr<u32> self, u32 bits)) {
    const u32 mask = ~bits;
    const Ptr<Object_08C557A8_base> base = self + word(game, *self - 0xCu);
    const u32 state = base->fC & mask;
    base->fC = state;
    return self;
}

// 0x08C55C24 (a0 = object, a1 = a source object, a2 = an argument): stores the source's vtable word at *this and its
// +4 word at this + vtable[-0xC], clears +4, then calls 0x08C54A7C(this + vtable[-0xC], a2, vtable).
GT_FUNCTION(0x08C55C24u, construct_object_from_source_vtable, Word, (Game &game, Ptr<Object_08C55C24> self, Ptr<Object_08C55C24_1> source, u32 argument_value)) {
    GT_FRAME(0x10u);
    const u32 vtable = source->method_table;
    const u32 second = source->f4;
    const u32 offset = word(game, vtable - 0xCu);
    self->method_table = vtable;
    put(game, self + offset, second);
    const u32 stored = self->method_table;
    self->f4 = 0u;
    const u32 inner = word(game, stored - 0xCu);
    return Ios_init(game, self + inner, argument_value);
}

// Like copy_pair_by_table_offset: copies the pair from a1, zeroes +4 of a0 and stores the second word at a0 + offset.
GT_FUNCTION(0x08C55D18u, install_vtable_pointers_2, Void, (Game &game, Ptr<Object_08C55D18> self, Ptr<Object_08C55D18_1> src)) {
    const u32 first = src->method_table;
    const u32 second = src->f4;
    const u32 offset = word(game, first - 0xCu);
    self->method_table = first;
    self->f4 = 0u;
    put(game, self + offset, second);
}

GT_FUNCTION(0x08C55D38u, func_08C55D38, Void, (Game &game, Ptr<Object_08C55D38> self)) {
    const u32 offset = word(game, self->method_table - 0xCu);
    destroy_stream_with_subobject(game, self + offset);
}

// 0x08C55D4C: vtable words at +0 and +8, a zero at +4, a tail call on this + 8 (v0 = this, v1 = the second vtable).
GT_FUNCTION(0x08C55D4Cu, destroy_stream_with_subobject, Void, (Game &game, Ptr<Object_08C55664> self)) {
    self->method_table = methods_08CDB174;
    self->sub.method_table = methods_08CDB088;
    self->f4 = 0u;
    destroy_callback_list_and_reference(game, self + 8u);
}

GT_FUNCTION(0x08C55D74u, func_08C55D74, Void, (Game &game, Ptr<Object_08C55D38> self)) {
    const u32 offset = word(game, self->method_table - 0xCu);
    destroy_and_delete_2(game, self + offset);
}

// Installs the vtables of a stream and its virtual base from the VTT.
GT_FUNCTION(0x08C55DD0u, install_vtable_pointers_3, Word, (Game &game, Ptr<Object_08C55DD0> self, Ptr<Object_08C55DD0_1> table)) {
    const u32 vtable = table->method_table;
    const u32 base_vtable = table->f4;
    const u32 offset = word(game, vtable - 0xCu);
    self->f0 = vtable;
    const Ptr<Object_08C55DD0_result> base = self + offset;
    self->f4 = 0u;
    base->base_method_table = base_vtable;
    return base;
}

// istream >> char*: reads one word into `out`, honouring the stream's width, and sets eof/fail bits.
GT_FUNCTION(0x08C561C8u, extract_word_to_buffer, Word, (Game &game, Ptr<u32> stream, u32 out)) {
    GT_FRAME(0x30u);
    GT_LOCAL(u8, local_0, 0u);
    const auto ios = [&]() { return stream + word(game, *stream - 0xCu); };
    forward_locale_digit_step(game, &local_0, pointer_cast<Object_08C55FDC_1>(stream), 0u);
    u32 state = 0u;
    s32 count = 0;
    if (local_0 == 0u) {
        state = 4u;
    } else {
        const Ptr<Object_08C561C8_base> base = ios();
        s32 width = static_cast<s32>(base->width);
        if (width <= 0) width = 0x7FFFFFFF;
        GT_LOCAL(Object_08B5C450, locale, 4u);
        catching(game, [&] {
            copy_shared_reference(game, &locale, address_of(base->locale));
            const Ptr<Object_08C561C8_ctype> ctype = [&] {
                const OnException leave([&] { release_reference_3(game, &locale); });
                return get_entry_for_locale_id(game, pointer_cast<Object_08B64C80>(&locale));
            }();
            release_reference_3(game, &locale);
            const Ptr<Object_08C561C8_buffer> buffer = word(game, ios() + 0x78u);
            const auto peek = [&]() -> u32 {
                const Ptr<Object_08C561C8_next> next = buffer->position;
                if (next < buffer->fC) return next->f0;
                return call_pointer(game, buffer->method_table->f24, {buffer}).v0;
            };
            const auto is_space = [&](u32 character) {
                const u32 table = ctype->method_table;
                return (u8_at(game, table + (character & 0xFFu)) & 0x8u) != 0u;
            };
            u32 character = peek();
            const s32 limit = width - 1;
            if (limit <= 0) {
                state = character == 0xFFFFFFFFu ? 2u : 0u;
            } else if (character == 0xFFFFFFFFu) {
                state = 2u;
            } else if (!is_space(character)) {
                s32 stored = 1;
                for (;;) {
                    *Ptr<u8>{out} = static_cast<u8>(character);
                    count = stored;
                    const Ptr<Object_08C561C8_next> next = buffer->position;
                    const bool buffered = next < buffer->fC;
                    ++out;
                    u32 taken = 0u;
                    if (buffered) {
                        taken = next->f0;
                        buffer->position = next + 1u;
                    } else {
                        taken = call_pointer(game, buffer->method_table->f28, {buffer}).v0;
                    }
                    character = taken == 0xFFFFFFFFu ? 0xFFFFFFFFu : peek();
                    if (!(stored < limit)) {
                        state = character == 0xFFFFFFFFu ? 2u : 0u;
                        break;
                    }
                    if (character == 0xFFFFFFFFu) {
                        state = 2u;
                        break;
                    }
                    ++stored;
                    if (is_space(character)) break;
                }
            }
            *Ptr<u8>{out} = 0u;
            put(game, ios() + 8u, 0u);
        }, [&](u32 exception) {
            mark_stream(game, stream, exception);
        });
        if (count == 0) state |= 4u;
    }
    if (state != 0u) {
        const Ptr<Object_08C561C8_target> target = ios();
        Ios_clear(game, pointer_cast<Object_08C54CFC>(target), target->f14 | state);
    }
    return stream;
}

// Tail call to 0x08C561C8 with the same arguments.
GT_FUNCTION(0x08C564A0u, func_08C564A0, Void, (Game &game, u32 stream, Ptr<u8> out)) {
    extract_word_to_buffer(game, stream, out);
}

GT_FUNCTION(0x08C564A8u, func_08C564A8, Word, (Game &game, u32 stream, Ptr<u8> out)) {
    return extract_word_to_buffer(game, stream, out);
}

// Reads one character from the stream's buffer; a -1 end marker sets the stream's state bits 1|2 and returns the
// stream, otherwise returns the character in *a1 (a1 = a0 when that path is taken).
GT_FUNCTION(0x08C564B0u, read_character, Word, (Game &game, Ptr<Object_08C564B0> self, Ptr<u8> out)) {
    GT_FRAME(0x20u);
    GT_LOCAL(u8, local_0, 0u);
    forward_locale_digit_step(game, &local_0, pointer_cast<Object_08C55FDC_1>(self), 0u);
    if (local_0 == 0u) {
        low_word_before(game, self); return self;
    }
    return catching(game, [&]() -> u32 {
        const u32 vtable = self->method_table;
        const Ptr<Object_08C564B0_base> base = self + word(game, vtable - 0xCu);
        const Ptr<Object_08C564B0_buffer> buffer = base->f78;
        const Ptr<Object_08C564B0_position> position = buffer->position;
        const u32 limit = buffer->limit;
        u32 ch;
        if (position < limit) {
            ch = position->character;
            buffer->position = position + 1u;
        } else {
            const u32 fn = buffer->method_table->f28;
            ch = call_pointer(game, fn, {buffer}).v0;
        }
        if (ch != 0xFFFFFFFFu) {
            *out = ch;
            return self;
        }
        const u32 vtable2 = self->method_table;
        const Ptr<Object_08C564B0_base2> base2 = self + word(game, vtable2 - 0xCu);
        Ios_clear(game, pointer_cast<Object_08C54CFC>(base2), base2->flags | 0x6u);
        return self;
    }, [&](u32 exception) -> u32 {
        mark_stream(game, self, exception);
        return self;
    });
}

// Tail call to 0x08C564B0 with the same arguments.
GT_FUNCTION(0x08C565E4u, func_08C565E4, Void, (Game &game, u32 self, Ptr<u8> out)) {
    read_character(game, self, out);
}

GT_FUNCTION(0x08C565ECu, func_08C565EC, Word, (Game &game, u32 self, Ptr<u8> out)) {
    return read_character(game, self, out);
}

// -------------------------------------------------------------------------------------------------------------------------
// 0x08C56A90 (a0 = object, a1 = a key, a2 = the value): clears the word at +4, then 0x08C55FDC(&byte, object, 1)
// decides. When the byte is set, the object at [object + vtable[-0xC] + 0x78] has its virtual +0x20 called with
// (it, key, value) and the answer stored at +4; when the answer is not the value, the same adjusted object's +0x14
// word (with bit 1 and bit 2 set) goes to 0x08C54CFC. v0 = the object on every path.
GT_FUNCTION(0x08C56A90u, write_characters, Word, (Game &game, Ptr<Object_08C56A90> self, u32 key, u32 value)) {
    GT_FRAME(0x20u);
    GT_LOCAL(u8, local_0, 0u);
    self->f4 = 0u;
    forward_locale_digit_step(game, &local_0, pointer_cast<Object_08C55FDC_1>(self), 1u);
    return catching(game, [&]() -> u32 {
        if (local_0 != 0u) {
            const Ptr<Object_08C56A90_adjusted> adjusted = self + word(game, self->method_table - 0xCu);
            const Ptr<Object_08C56A90_object> object = adjusted->f78;
            const u32 answer = call_pointer(game, object->method_table->f20, {object, key, value}).v0;
            self->f4 = answer;  // stored in the `beq` delay slot, so on both paths below
            if (value != answer) {
                const Ptr<Object_08C56A90_again> again = self + word(game, self->method_table - 0xCu);
                Ios_clear(game, pointer_cast<Object_08C54CFC>(again), again->f14 | 6u);
            }
        }
        return self;
    }, [&](u32 exception) -> u32 {
        mark_stream(game, self, exception);
        return self;
    });
}

// Reads from the reader at self until the delimiter byte, the reader's -1 or a failed push into the sink, counting the
// characters pushed and setting the sub-object flags when nothing was read or a push failed. self is the reader host,
// sink the byte sink and delimiter the delimiter byte; returns self.
GT_FUNCTION(0x08C56DDCu, read_into_sink_until_delimiter, Word, (Game &game, Ptr<Object_08C56DDC> self, Ptr<Object_08C56DDC_1> sink, u32 delimiter)) {
    GT_FRAME(0x30u);
    GT_LOCAL(u8, local_0, 0u);
    const u32 delimiter_byte = delimiter & 0xFFu;
    u32 flags = 0u;

    self->f4 = 0u;
    forward_locale_digit_step(game, &local_0, pointer_cast<Object_08C55FDC_1>(self), 1u);
    if (local_0 == 0u) {
        if (self->f4 == 0u) {
            const Ptr<Object_08C56DDC_sub> sub = self + word(game, self->method_table - 0xCu);
            Ios_clear(game, pointer_cast<Object_08C54CFC>(sub), sub->f14 | 4u);
        }
        return self;
    }

    catching(game, [&]() {
        const Ptr<Object_08C56DDC_reader> reader = word(game, self + word(game, self->method_table - 0xCu) + 0x78u);
        u32 character;
        if (reader->position < reader->end) {
            character = reader->position->character;
        } else {
            character = call_virtual(game, reader, 0x24u, {reader}).v0;
        }
        for (;;) {
            if (character == 0xFFFFFFFFu) {
                flags = 2u;
                break;
            }
            if (delimiter_byte == character) {
                flags = 0u;
                break;
            }
            const u32 byte = character & 0xFFu;
            const Ptr<Object_08C56DDC_current> current = sink->current;
            u32 pushed;
            if (current < sink->end) {
                current->f0 = byte;
                sink->current = sink->current + 1u;
                pushed = byte;
            } else {
                pushed = call_virtual(game, sink, 0x34u, {sink, byte}).v0;
            }
            if (pushed == 0xFFFFFFFFu) {
                flags = character == pushed ? 2u : 0u;
                break;
            }
            self->f4 += 1u;
            const Ptr<Object_08C56DDC_at_> at = reader->position;
            if (at < reader->end) {
                character = at->character;
                reader->position = at + 1u;
            } else {
                character = call_virtual(game, reader, 0x28u, {reader}).v0;
            }
            if (character != 0xFFFFFFFFu) {
                const Ptr<Object_08C56DDC_at_> next = reader->position;
                if (next < reader->end) {
                    character = next->character;
                } else {
                    character = call_virtual(game, reader, 0x24u, {reader}).v0;
                }
            }
            if (character == 0xFFFFFFFFu) {
                flags = 2u;
                break;
            }
        }
    }, [&](u32 exception) {
        mark_stream(game, self, exception);
        flags = 0u;
    });

    if (self->f4 == 0u) {
        const Ptr<Object_08C56DDC_sub_v2> sub = self + word(game, self->method_table - 0xCu);
        Ios_clear(game, pointer_cast<Object_08C54CFC>(sub), sub->f14 | flags | 4u);
    } else if (flags != 0u) {
        const Ptr<Object_08C56DDC_sub_v3> sub = self + word(game, self->method_table - 0xCu);
        Ios_clear(game, pointer_cast<Object_08C54CFC>(sub), sub->f14 | flags);
    }
    return self;
}

GT_FUNCTION(0x08C572C8u, read_until_newline, Word, (Game &game, Ptr<Object_08C57080> self, Ptr<u8> second, u32 third)) {
    u32 adjusted;
    {
        GT_FRAME(0x10u);
        adjusted = func_08C5477C(game, self + word(game, self->method_table - 0xCu), 0x0000000Au);
    }
    return read_until_delimiter(game, self, second, third, adjusted);
}

} // namespace gt::game
