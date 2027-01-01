// Functions from 08C78000 on, in address order.
#include "gt/globals/08CDB.hpp"
#include "gt/globals/08CDC.hpp"
#include "gt/globals/08D72.hpp"
#include "gt/types/08C5.hpp"
#include "gt/types/08C7.hpp"
#include "gt/types/shared.hpp"
#include "gt/functions/08B5.hpp"
#include "gt/functions/08B6.hpp"
#include "gt/functions/08B7.hpp"
#include "gt/functions/08C5.hpp"
#include "gt/functions/08C7.hpp"
#include "gt/game/typed.hpp"

namespace gt::game {

using namespace structured;

// Forwards to the base at this + 0xC (see forward_to_base).
GT_FUNCTION(0x08C78278u, close_or_set_fail_state, Word, (Game &game, Ptr<Object_08C78278> object)) {
    u32 returned = 0u;
    u32 answer = 0u;
    {
        GT_FRAME(0x10u);
        const u32 base_object = object + 0xCu;
        {
            const u32 result = close_file_stream(game, base_object);
            answer = result; returned = answer;
        }
        if (answer != 0u) return returned;
    }
    const Ptr<Object_08C78278_base> base = object + word(game, object->method_table - 0xCu);
    return Ios_clear(game, pointer_cast<Object_08C54CFC>(base), base->flags | 4u);
}

// 0x08C782C4 (a0 = object): 0x08C78130(a0 + 4); a non-zero answer is the result, otherwise the object's subobject
// (base of *a0 at -0xC) sets bit 2 of its word at +0x14 and goes on in the tail call 0x08C54CFC.
GT_FUNCTION(0x08C782C4u, close_or_set_fail_state_2, Word, (Game &game, Ptr<u32> self)) {
    GT_FRAME(0x10u);
    const u32 found = close_file_stream(game, self + 4u);
    if (found != 0u) return found;
    const Ptr<Object_08C782C4_whole> whole = self + word(game, *self - 0xCu);
    frame.close();
    return Ios_clear(game, pointer_cast<Object_08C54CFC>(whole), whole->flags | 4u);
}

// Forwards to the base at this + 0x8 (see forward_to_base).
GT_FUNCTION(0x08C78310u, close_or_set_fail_state_3, Word, (Game &game, Ptr<Object_08C78310> object)) {
    u32 returned = 0u;
    u32 answer = 0u;
    {
        GT_FRAME(0x10u);
        const u32 base_object = object + 0x8u;
        {
            const u32 result = close_file_stream(game, base_object);
            answer = result; returned = answer;
        }
        if (answer != 0u) return returned;
    }
    const Ptr<Object_08C78310_base> base = object + word(game, object->method_table - 0xCu);
    return Ios_clear(game, pointer_cast<Object_08C54CFC>(base), base->flags | 4u);
}

// opens the buffer in `self->f4` with `mode` and 0x10u added; the virtual base gets 0 on success, else its f14 with bit 4 added
GT_FUNCTION(0x08C78574u, open_output_file, Word, (Game &game, Ptr<Object_08C78574> self, u32 name, u32 mode)) {
    {
        GT_FRAME(0x10u);
        {
            const u32 open_mode = mode | 0x10u;
            const bool opened = open_file_buffer(game, address_of(self->f4), name, open_mode) != 0u;
            const u32 vtable = self->method_table;
            const Ptr<Object_08C78574_object> base = self + word(game, vtable - 0xCu);
            frame.close();
            return Ios_clear(game, pointer_cast<Object_08C54CFC>(base), opened ? 0u : (base->flags | 4u));
        }
    }
}

// opens the buffer in `self->f8` with `mode` and 0x8u added; the virtual base gets 0 on success, else its f14 with bit 4 added
GT_FUNCTION(0x08C785D8u, open_input_file, Word, (Game &game, Ptr<Object_08C785D8> self, u32 name, u32 mode)) {
    {
        GT_FRAME(0x10u);
        {
            const u32 open_mode = mode | 0x8u;
            const bool opened = open_file_buffer(game, address_of(self->file_buffer), name, open_mode) != 0u;
            const u32 vtable = self->method_table;
            const Ptr<Object_08C785D8_object> base = self + word(game, vtable - 0xCu);
            frame.close();
            return Ios_clear(game, pointer_cast<Object_08C54CFC>(base), opened ? 0u : (base->flags | 4u));
        }
    }
}

// Initialises the object at a0: vtable 0x08CDC298 at +0, a member at +0x24 (0x08B61708), vtable 0x08CDBDF0 at +0x1C
// with a call on it (0x08B5D34C); then tail-calls 0x08B64654 with a0 = the object.
GT_FUNCTION(0x08C7863Cu, Filebuf_destroy_and_free, Void, (Game &game, Ptr<Object_08C7863C> self)) {
    {
        GT_FRAME(0x10u);
        self->method_table = methods_08CDC298;
        {
            close_file_stream(game, pointer_cast<Object_08C76AFC>(self));
        }
        func_08B61708(game, address_of(self->f24));
        self->method_table = methods_08CDBDF0;
        release_reference_3(game, address_of(self->reference));
    }
    operator_delete(game, self);
}

// 0x08C786B4: destructor-shaped — puts 0x08CDC298 at *a0, runs 0x08C78130(a0), releases a0+0x24, replaces the word with
// 0x08CDBDF0 and tail-calls 0x08B5D34C(a0+0x1C).
GT_FUNCTION(0x08C786B4u, Filebuf_destroy, Void, (Game &game, Ptr<Object_08C7863C> self)) {
    {
        GT_FRAME(0x10u);
        self->method_table = methods_08CDC298;
        close_file_stream(game, pointer_cast<Object_08C76AFC>(self));
        func_08B61708(game, address_of(self->f24));
        self->method_table = methods_08CDBDF0;
    }
    release_reference_3(game, address_of(self->reference));
}

// 0x08C78724 (a0 = an object of a virtual base): tail call 0x08C78744(this + *(*(this) - 0xC)).
GT_FUNCTION(0x08C78724u, func_08C78724, Void, (Game &game, Ptr<Object_08C78724> self)) {
    const u32 offset = word(game, self->method_table - 0xCu);
    Fstream_destroy_and_free(game, self + offset);
}

// 0x08C78738: `addiu self, self, -8`, then 0x08C78744(self - 8) — a second-base adjustment with nothing loaded (the offset
// member at -0xC of the first base is not read here). v0 is not written.
GT_FUNCTION(0x08C78738u, func_08C78738, Void, (Game &game, u32 self)) {
    Fstream_destroy_and_free(game, self - 8u);
}

// 0x08C787F8: the same destructor shape as Filebuf_destroy, calling the same helpers.
GT_FUNCTION(0x08C787F8u, destroy_file_stream, Void, (Game &game, Ptr<Object_08C5457C> self)) {
    {
        GT_FRAME(0x10u);
        self->method_table = methods_08CDC298;
        close_file_stream(game, pointer_cast<Object_08C76AFC>(self));
        func_08B61708(game, address_of(self->file_handle));
        self->method_table = methods_08CDBDF0;
    }
    release_reference_3(game, address_of(self->locale));
}

// Stream buffer self underflows, looking the lookup index up twice in source's container, then grows or fills
// through the element's virtuals (or resets the area); the element lands at +0x90 and each exit returns the last v0,
// except the +0x90 setup which answers -1.
GT_FUNCTION(0x08C78E68u, Filebuf_imbue, Word, (Game &game, Ptr<Object_08C76AFC> self, Ptr<Object_08C78E68_1> source)) {
    GT_FRAME(0x60u);
    Ptr<Object_08C76B7C_current> element = 0u;
    const auto lookup = [&](bool &found) -> u32 {
        const u32 index = LocaleId_index_of(game, &g_locale_facet_1);
        const Ptr<Object_08C78E68_table> table = source->f0;
        found = false;
        if (index >= table->count) return 0u;
        const u32 value = table->f4[index];
        found = value != 0u;
        return value;
    };
    const auto reset_area = [&]() -> u32 {
        if (terminate_output(game, self) == 0u) {
            self->host = 0u;
            return 0u;
        }
        const u32 stream = self->f78;
        self->f14 = 0u;
        self->fC = stream;
        self->f4 = stream;
        self->f8 = stream;
        self->f10 = 0u;
        self->f18 = 0u;
        self->host = element;
        return stream;
    };
    const auto throw_path = [&]() -> u32 {
        const u64 report = func_08B5A9FC(game);
        if (static_cast<u32>(report) == 0u) {
            self->host = element;
            return 0u;
        }
        return reset_area();
    };
    const auto fill_area = [&]() -> u32 {
        const Ptr<u8> base = self->f94;
        const Ptr<Object_08C76B7C_current> object = self->host;
        const u32 read = call_virtual(game, object, 0x1Cu, {object, self + 0x60u, base, self->f9C,
                                       self->f8 - self->f4}).v0;
        const Ptr<u8> position = base + read;
        self->f9C = position;
        u32 count = self->fA0 - position;
        if (count != 0u) {
            gt_libc_memmove(game, self->f94, position, count);
        } else {
            count = 0u;
        }
        const Ptr<u8> start = self->f94;
        const u32 stream = self->f78;
        const u32 w0 = self->f30[0u];
        const u32 w1 = self->f30[1u];
        const u32 w2 = self->f30[2u];
        const u32 w3 = self->f30[3u];
        const u32 w4 = self->f30[4u];
        const u32 w5 = self->f30[5u];
        self->fA0 = address_of(start[count]);
        self->fC = stream;
        self->f60[0u] = w0;
        self->f60[1u] = w1;
        self->f60[2u] = w2;
        self->f60[3u] = w3;
        self->f60[4u] = w4;
        self->f60[5u] = w5;
        self->f9C = start;
        self->f4 = stream;
        self->f8 = stream;
        self->f14 = 0u;
        self->f10 = 0u;
        self->f18 = 0u;
        self->f48[0u] = w0;
        self->f48[1u] = w1;
        self->f48[2u] = w2;
        self->f48[3u] = w3;
        self->f48[4u] = w4;
        self->f48[5u] = w5;
        self->host = element;
        return start + count;
    };
    const auto setup_area = [&]() -> u32 {
        call_virtual(game, self, 0x10u, {frame.at(0x20u), self, 0u, 0u, 1u, self->f2C});
        for (u32 i = 0u; i < 8u; ++i) put(game, frame.at(i * 4u), word(game, frame.at(0x20u + i * 4u)));
        const u32 first = word(game, frame.at(0x20u));
        if (first != 0xFFFFFFFFu || word(game, frame.at(0x24u)) != first) {
            self->host = element;
            return 0xFFFFFFFFu;
        }
        self->host = 0u;
        return 0xFFFFFFFFu;
    };
    const auto no_stream = [&](u32 pending) -> u32 {
        if (pending == 0u) {
            self->host = element;
            return 0u;
        }
        return reset_area();
    };

    bool first_found = false;
    lookup(first_found);
    if (!first_found) {
        element = 0u;
    } else {
        bool second_found = false;
        const Ptr<Object_08C76B7C_current> found = lookup(second_found);
        if (second_found) {
            element = found;
        } else {
            return throw_path();
        }
    }
    if (func_08B61534(game, self + 0x24u) == 0u) {
        self->host = element;
        return 0u;
    }
    if (self->is_buffered == 0u && self->f82 == 0u) {
        return no_stream(0u);
    }
    const Ptr<Object_08C76B7C_current> grower = self->host;
    if (grower == 0u) return throw_path();
    const u32 grown = call_virtual(game, grower, 0x14u, {grower}).v0;
    if (grown == 0xFFFFFFFFu) {
        self->host = 0u;
        return 0xFFFFFFFFu;
    }
    if (self->is_buffered == 0u) {
        return no_stream(self->f82);
    }
    const Ptr<Object_08C76B7C_current> stream_object = self->host;
    if (stream_object == 0u) return throw_path();
    const u32 stream_result = call_virtual(game, stream_object, 0x18u, {stream_object}).v0;
    if (stream_result == 0u) return fill_area();
    if (element == 0u) {
        self->host = element;
        return stream_result;
    }
    const u32 element_result = call_virtual(game, element, 0x18u, {element}).v0;
    if (element_result == 0u) return setup_area();
    self->host = element;
    return element_result;
}

GT_FUNCTION(0x08C79184u, func_08C79184, Word, (Game &game, Ptr<Object_08C79184> self)) {
    GT_FRAME(0x10u);
    const u32 value = func_08B61534(game, address_of(self->f2C));
    return value & 0xFFu;
}

GT_FUNCTION(0x08C791C0u, func_08C791C0, Word, (Game &game, Ptr<Object_08C791C0> self)) {
    GT_FRAME(0x10u);
    const u32 value = func_08B61534(game, address_of(self->f2C));
    return value & 0xFFu;
}

GT_FUNCTION(0x08C791FCu, func_08C791FC, Word, (Game &game, Ptr<Object_08C791FC> self)) {
    GT_FRAME(0x10u);
    const u32 value = func_08B61534(game, address_of(self->f28));
    return value & 0xFFu;
}

GT_FUNCTION(0x08C79238u, func_08C79238, Word, (Game &game, Ptr<Object_08C79238> self)) {
    GT_FRAME(0x10u);
    const u32 value = func_08B61534(game, address_of(self->f28));
    return value & 0xFFu;
}

GT_FUNCTION(0x08C79274u, func_08C79274, Word, (Game &game, Ptr<Object_08C79274> self)) {
    GT_FRAME(0x10u);
    const u32 value = func_08B61534(game, address_of(self->f30));
    return value & 0xFFu;
}

GT_FUNCTION(0x08C792B0u, func_08C792B0, Word, (Game &game, Ptr<Object_08C792B0> self)) {
    GT_FRAME(0x10u);
    const u32 value = func_08B61534(game, address_of(self->f30));
    return value & 0xFFu;
}

// --- lookups through a vtable that answer a float ----------------------------------------------------------------
// Own body (not copy_object_vtables): the asm passes the sub-object call a second argument, word(source + 0xC), which the
// shared helper does not pass. Final v1 = self + displacement, a0 = word(source + 8) as the asm leaves them.
GT_FUNCTION(0x08C7978Cu, func_08C7978C, Word, (Game &game, Ptr<Object_08C7978C> self, Ptr<Object_08C7978C_1> source)) {
    GT_FRAME(0x10u);
    const u32 primary = source->f0;
    const u32 source_sub = source->fC;
    const u32 primary_displacement = word(game, primary - 0xCu);
    self->f0 = primary;
    put(game, self + primary_displacement, source_sub);
    Filebuf_destroy(game, address_of(self->file_buffer));
    const u32 secondary = source->f4;
    const u32 last = source->f8;
    const u32 displacement = word(game, secondary - 0xCu);
    self->f0 = secondary;
    self->f4 = 0u;
    put(game, self + displacement, last);
    return secondary;
}

// 0x08C79814: the same adjustment, tail call 0x08C79828.
GT_FUNCTION(0x08C79814u, func_08C79814, Void, (Game &game, Ptr<u32> self)) {
    const u32 offset = word(game, *self - 0xCu);
    Ifstream_destroy(game, self + offset);
}

// 0x08C798E8: the same adjustment, tail call 0x08C798FC.
GT_FUNCTION(0x08C798E8u, func_08C798E8, Void, (Game &game, Ptr<u32> self)) {
    const u32 offset = word(game, *self - 0xCu);
    Ifstream_destroy_and_free(game, self + offset);
}

// A derived destructor: vtable stores, a member release at this + 0xAC, then a chain destructor.
GT_FUNCTION(0x08C798FCu, Ifstream_destroy_and_free, Void, (Game &game, Ptr<Object_08C79828> self)) {
    GT_FRAME(0x10u);
    self->f0 = methods_08CDC314;
    self->fAC.method_table = methods_08CDC328;
    Filebuf_destroy(game, address_of(self->filebuf));
    const Ptr<Object_08C798FC_base> base = pointer_cast<Object_08C798FC_base>(&g_ifstream_table);
    const u32 first = base->f4;
    const u32 second = base->f8;
    const u32 offset = word(game, first - 0xCu);
    self->f0 = first;
    put(game, self + offset, second);
    self->f4 = 0u;
    self->fAC.method_table = methods_08CDB088;
    destroy_callback_list_and_reference(game, address_of(self->fAC));
    frame.close();
    operator_delete(game, self);
}

// 0x08C799C4(self, source): makes self a copy of source: self->+0 = source->+0, and the two member object slots are
// copied at self + word(source->+X - 0xC) (X = 4 and 0); then construct_with_lookup_3(self + 4) and
// Ios_init(self + word(self->+0 - 0xC), self + 4).
GT_FUNCTION(0x08C799C4u, copy_construct_stream_member_slots, Word, (Game &game, Ptr<Object_08C799C4> self, Ptr<Object_08C799C4_1> source)) {
    GT_FRAME(0x20u);
    // The original loads the four fields and both member slot addresses before its first store.
    const u32 first = source->f0;
    const u32 second = source->f4;
    const u32 third = source->f8;
    const u32 fourth = source->fC;
    const Ptr<Object_08C799C4_second_slot> second_slot = self + word(game, second - 0xCu);
    const Ptr<Object_08C799C4_first_slot> first_slot = self + word(game, first - 0xCu);
    second_slot->f0 = third;
    self->f0 = first;
    first_slot->f0 = fourth;  // the delay slot of the call: stored before the callee runs
    // The first call leaves a0 = self + 4, a1 = source (untouched), a2 = first_slot, a3 = third, t0 = first, t1 = fourth.
    construct_with_lookup_3(game, address_of(self->f4));
    return Ios_init(game, self + word(game, self->f0 - 0xCu), self + 4u);
}

// 0x08C79EC4: the same adjustment, tail call 0x08C79ED8.
GT_FUNCTION(0x08C79EC4u, func_08C79EC4, Void, (Game &game, Ptr<u32> self)) {
    const u32 offset = word(game, *self - 0xCu);
    Ofstream_destroy(game, self + offset);
}

// 0x08C79F90: the same adjustment, tail call 0x08C79FA4.
GT_FUNCTION(0x08C79F90u, func_08C79F90, Void, (Game &game, Ptr<u32> self)) {
    const u32 offset = word(game, *self - 0xCu);
    Ofstream_destroy_and_free(game, self + offset);
}

// A derived constructor: two vtable stores, a base constructor at this + 4, an RTTI/offset word fix-up, then a base
// constructor at this + 0xA8 and a chain constructor.
GT_FUNCTION(0x08C79FA4u, Ofstream_destroy_and_free, Void, (Game &game, Ptr<Object_08C79A90> self)) {
    GT_FRAME(0x10u);
    self->method_table = methods_08CDC374;
    self->fA8.method_table = methods_08CDC388;
    Filebuf_destroy(game, address_of(self->filebuf));
    const Ptr<Object_08C79FA4_base> base = pointer_cast<Object_08C79FA4_base>(&g_ofstream_table);
    const u32 first = base->f4;
    const u32 second = base->f8;
    const u32 offset = word(game, first - 0xCu);
    self->method_table = first;
    put(game, self + offset, second);
    self->fA8.method_table = methods_08CDB088;
    destroy_callback_list_and_reference(game, address_of(self->fA8));
    frame.close();
    operator_delete(game, self);
}

// 0x08C7A064 (a0 = the destination, a1 = the source record): copy-constructor with vtable-relative field offsets - the four
// words the source's +0, +4, +8 and +0x10 objects hold at -0xC are the destinations' offsets, +4 is zeroed, then the words at
// source +0xC, +0x14, +0x18, +0x20 and +0x24 and the source's own first word are stored through those offsets;
// 0x08C771D4(&this[0xC]) and 0x08C54A7C(this + offset, &this[0xC]).
GT_FUNCTION(0x08C7A064u, copy_construct_stream_record_fields, Word, (Game &game, Ptr<Object_08C7A064> self, Ptr<Object_08C7A064_1> source)) {
    GT_FRAME(0x20u);
    // The asm reads the pointer words and offset_eighth before it zeroes self + 4, and the other three offsets after it.
    const u32 offset_eighth = word(game, source->f8 - 0xCu);
    const u32 first_word = source->f0;
    const u32 fourth_pointer = source->f4;
    const u32 tenth_pointer = source->f10;
    self->f4 = 0u;
    const u32 offset_tenth = word(game, tenth_pointer - 0xCu);
    const u32 offset_fourth = word(game, fourth_pointer - 0xCu);
    const u32 offset_first = word(game, first_word - 0xCu);
    const u32 value_24 = source->f24;
    const u32 value_c = source->fC;
    const u32 value_14 = source->f14;
    const u32 value_18 = source->f18;
    const u32 value_20 = source->f20;
    put(game, self + offset_eighth, value_c);
    put(game, self + offset_tenth + 8u, value_14);
    put(game, self + offset_fourth, value_18);
    self->f0 = first_word;
    put(game, self + offset_first, value_20);
    self->f8 = value_24;
    construct_with_lookup_3(game, address_of(self->fC));
    return Ios_init(game, self + word(game, self->f0 - 0xCu), self + 0xCu);
}

// Runs 0x08B65660 on the block at +0xB0 of the object, then writes the table at 0x08CDC420's entries into the object and
// the block (vtable words, and the sub-record words at the offsets the table gives), clears the block's +0x70..+0x84 fields,
// runs 0x08C771D4 on the +0xC record and answers 0x08C54A7C on the block with the record.
GT_FUNCTION(0x08C7A14Cu, construct_stream_with_cleared_block, Word, (Game &game, Ptr<Object_08C553B0> object)) {
    const Ptr<Object_08C78724> block = address_of(object->stream_block);
    const Ptr<Object_08C7863C> record = address_of(object->file_buffer);
    GT_FRAME(0x20u);
    IosBase_construct(game, pointer_cast<Object_08B6534C>(block));
    const Ptr<Object_08C7A14C_table> table = pointer_cast<Object_08C7A14C_table>(&g_file_stream_vtables);
    const u32 entry_a = table->f8;
    const u32 entry_b = table->f10;
    const u32 entry_c = table->f4;
    block->f74 = 0u;
    const Ptr<Object_08C7A14C_slot_a> slot_a = object + word(game, entry_a - 0xCu);
    object->f4 = 0u;
    const Ptr<Object_08C7A14C_slot_b> slot_b = object + word(game, entry_b - 0xCu);
    const Ptr<Object_08C7A14C_slot_c> slot_c = object + word(game, entry_c - 0xCu);
    const u32 w18 = table->f18;
    const u32 w0c = table->fC;
    const u32 w14 = table->f14;
    slot_a->f0 = w0c;
    slot_b->f8 = w14;
    slot_c->f0 = w18;
    object->method_table = methods_08CDC454;
    block->method_table = methods_08CDC47C;
    object->secondary_method_table = methods_08CDC468;
    block->f70 = 0u;
    block->f75 = 0u;
    block->f78 = 0u;
    block->f7C = 0u;
    block->f80 = 0u;
    block->f84 = 0u;
    construct_with_lookup_3(game, pointer_cast<Object_08C53F94>(record));
    return Ios_init(game, pointer_cast<Object_08B658FC>(block), record);
}

// Copies a record of pointers into another with its base-class offsets (the vtable word at each -0xC), then calls the three
// member functions in the asm order; the last call's result is returned.
GT_FUNCTION(0x08C7A274u, construct_open_stream_record_pointers, Word, (Game &game, Ptr<Object_08C7A274> self, Ptr<Object_08C7A274_1> x, u32 name, u32 fp)) {
    GT_FRAME(0x40u);
    GT_LOCAL(u32, local_0, 0u);

    const u32 p8 = x->f8;
    const u32 p4 = x->f4;
    const u32 p10 = x->f10;
    const u32 off_a = word(game, p8 - 0xCu);
    self->f4 = 0u;
    const Ptr<Object_08C7A274_dst_a> dst_a = self + off_a;
    const u32 off_b = word(game, p10 - 0xCu);
    const Ptr<Object_08C7A274_dst_b> dst_b = (self + 0x8u) + off_b;
    const u32 off_c = word(game, p4 - 0xCu);
    const Ptr<Object_08C7A274_dst_c> dst_c = self + off_c;
    const u32 vtable_for_a = x->vtable_for_a;
    const u32 vtable_for_b = x->vtable_for_b;
    const u32 vtable_for_c = x->vtable_for_c;
    dst_a->vtable_for_a = vtable_for_a;
    dst_b->vtable_for_b = vtable_for_b;
    self->f0 = p4;
    dst_c->vtable_for_c = vtable_for_c;
    local_0 = x + 0x4u;

    const u32 current_vtable = self->f0;
    const u32 member_vtable = x->member_vtable;
    const u32 base_offset = word(game, current_vtable - 0xCu);
    self->member_vtable = member_vtable;
    Ios_init(game, self + base_offset, 0u);

    const u32 xv = x->f0;
    const u32 a0_x20 = x->f20;
    const u32 a1_x24 = x->f24;
    const u32 vb = word(game, xv - 0xCu);
    self->f0 = xv;
    const Ptr<Object_08C7A274_dst_e> dst_e = self + vb;
    dst_e->f0 = a0_x20;
    self->member_vtable = a1_x24;
    construct_with_lookup_3(game, address_of(self->fC));

    const u32 v0_again = self->f0;
    const u32 a0_again = word(game, v0_again - 0xCu);
    Ios_init(game, self + a0_again, self + 0xCu);

    const Ptr<Object_08C53F94> r = open_file_buffer(game, address_of(self->fC), name, fp);
    const u32 v0_base = self->f0;
    const Ptr<Object_08C7A274_base> base = self + word(game, v0_base - 0xCu);
    if (r == 0u) {
        const u32 flags = base->f14 | 4u;
        return Ios_clear(game, pointer_cast<Object_08C54CFC>(base), flags);
    } else {
        return Ios_clear(game, pointer_cast<Object_08C54CFC>(base), 0u);
    }
}

// 0x08C7A710 (self = object): v0 = the word at -0xC of the object's vtable; self += v0; tail call 0x08C7A730.
GT_FUNCTION(0x08C7A710u, func_08C7A710, Void, (Game &game, Ptr<Object_08C78724> self)) {
    const u32 vtable = self->method_table;
    const u32 answer = word(game, vtable - 0xCu);
    const Ptr<Object_08C553B0> base_object = self + answer;
    Fstream_destroy(game, base_object);
}

// 0x08C7A724: tail call 0x08C7A730(self - 8).
GT_FUNCTION(0x08C7A724u, func_08C7A724, Void, (Game &game, u32 self)) {
    Fstream_destroy(game, self - 8u);
}

} // namespace gt::game
