// Structured rewrites of functions from 08AAAB6C on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/globals/08C8F.hpp"
#include "gt/globals/08C90.hpp"
#include "gt/globals/08CB3.hpp"
#include "gt/globals/08CB7.hpp"
#include "gt/globals/08CD5.hpp"
#include "gt/globals/08CF6.hpp"
#include "gt/globals/08D74.hpp"
#include "gt/types/0880.hpp"
#include "gt/types/08AA.hpp"
#include "gt/types/08AB.hpp"
#include "gt/types/shared.hpp"
#include "gt/functions/08A5.hpp"
#include "gt/functions/08A6.hpp"
#include "gt/functions/08A7.hpp"
#include "gt/functions/08AA.hpp"
#include "gt/functions/08AB.hpp"
#include "gt/functions/08B8.hpp"
#include "gt/functions/08C2.hpp"
#include "gt/functions/08C3.hpp"
#include "gt/game/typed.hpp"
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_08AAAB6C {

using namespace gt::game::structured;

namespace {

// Drops one use of the reference-counted string whose characters are at `data`; the shared empty string is left alone.
static void release_string_104(Runtime &rt, AllegrexContext &ctx, u32 data, u32 allocator) {
    const u32 header = data - 0xCu;
    if (header == &g_empty_string_sentinel) return;
    if (signed_of(call(rt, ctx, 0x08B60804u, {data - 4u, 0xFFFFFFFFu})) <= 0) call(rt, ctx, 0x08B8542Cu, {header, allocator});
}

} // namespace

} // namespace st_08AAAB6C
} // namespace gt::game

namespace gt::game {

using namespace structured;
using namespace st_08AAAB6C;

// Destructor: releases the string at +0x18, the member at +0x10 and the weak reference at +0xC, then the base and the
// 0x24-byte storage of the object.
GT_FUNCTION(0x08AAE7D4u, Class_08CD55E8_destroy_and_free, Void, (Game &game, Ptr<Object_08AAE250> self)) {
    GT_FRAME(0x20u);
    const u32 text = self->f18;
    self->method_table = methods_08CD55E8;
    release_string_104(game.rt, game.ctx, text, frame.at(0u));
    Symbol_release(game, address_of(self->symbol));
    const Ptr<Object_08AAE5F0> weak = self->weak_reference;
    if (weak != 0u) gt_core_object_release_weak(game, weak);
    func_08A5BB5C(game, address_of(self->method_table));
    free_memory(game, self);
}

// Destructor: destroys the elements of the vector at +0x3C and frees its storage, then tears down the member at +0x24 and
// the base of the object.
GT_FUNCTION(0x08AAEA28u, Class_08CD5618_destroy, Word, (Game &game, Ptr<Object_08AAE288> self)) {
    GT_FRAME(0x20u);
    const Ptr<Object_08AAEA28_elements> elements = address_of(self->elements);
    self->method_table = methods_08CD5618;
    destroy_element_holders(game, elements->f0, elements->count, frame.at(0u));
    const u32 begin = elements->f0;
    if (begin != 0u) free_memory(game, begin);
    const Ptr<Object_08C2AE10> member = address_of(self->tree);
    destroy_class_list_subtree(game, member, member->subtree);
    return destroy_buffer_symbol_owned(game, pointer_cast<Object_08AAE250>(self));
}

// Sets up the object: passes a formatted text to its virtual +0x108, replaces the weak reference at +0x38, and registers
// two pairs of callbacks and three handlers on it.
GT_FUNCTION(0x08AAF9C8u, hVoid_register_members, Word, (Game &game, Ptr<Object_08808D54> object)) {
    GT_FRAME(0x40u);
    GT_LOCAL(u32[2], local_8, 8u);
    GT_LOCAL(u32[2], local_10, 0x10u);
    GT_LOCAL(u32[2], local_18, 0x18u);
    const u32 text = frame.at(4u);
    const u32 method = object->method_table->registration_method;
    String_from_text(game, text, text_08CB3A60, frame.at(1u));
    call_address(game, method, {object, text});
    release_string_104(game.rt, game.ctx, word(game, text), frame.at(0u));

    const Ptr<Object_08808D54> handle = hObject_the_class(game);
    if (handle != 0u) gt_core_object_retain_weak(game, handle);
    const Ptr<Object_08808D54> old = word(game, object + 0x38u);
    if (old != 0u) gt_core_object_release_weak(game, old);

    // Each registration takes two {word, word} pairs copied to the frame, and their second words again in t0 and t1.
    u32 first_second = g_08C8FFF8;
    u32 other_second = g_08C8FFF0;
    u32 first_first = method_08C8FFF4[0u];
    u32 other_first = method_08C8FFEC[0u];
    put(game, object + 0x38u, handle);
    put(game, frame.at(0x20u), first_first);
    put(game, frame.at(0x24u), first_second);
    local_18[0] = other_first;
    local_18[1] = other_second;
    register_h_3(game, object, text_08CB3A68, frame.at(0x20u), address_of(local_18[0]));

    first_second = g_08C8FFE8;
    other_second = g_08C8FFE0;
    first_first = method_08C8FFE4[0u];
    other_first = method_08C8FFDC[0u];
    local_10[0] = first_first;
    local_10[1] = first_second;
    local_8[0] = other_first;
    local_8[1] = other_second;
    register_h_2(game, object, text_08CB3A70, address_of(local_10[0]), address_of(local_8[0]));

    register_member_with_extra_callback(game, object, table_08CF6FC0, 0x08AAF4F4u);
    register_member_with_extra_callback(game, object, table_08CF6F9C, 0x08AAF4FCu);
    return register_member_with_extra_callback(game, object, table_08CF6FC4, 0x08AAF504u);
}

// Makes a 0x18-byte object from the low half of argument 1 and stores it through 0x08A76AB4 into argument 0.
GT_FUNCTION(0x08AB022Cu, assign_ushort_from_low_halfword, Void, (Game &game, Ptr<u32> destination, u32 value_word)) {
    const u32 value = value_word & 0xFFFFu;
    GT_FRAME(0x20u);
    const Ptr<hUShort> object = allocate_memory(game, 0x18u, 4u);
    hUShort_construct(game, object, value);
    put(game, frame.at(0u), object);
    Holder_copy(game, destination, frame.at(0u));
}

// Makes a 0x18-byte object from the low byte of argument 1 and stores it through 0x08A76AB4 into argument 0.
GT_FUNCTION(0x08AB19B0u, construct_byte_value_holder, Void, (Game &game, Ptr<u32> destination, u32 value_word)) {
    const u32 value = value_word & 0xFFu;
    GT_FRAME(0x20u);
    const Ptr<hUByte> object = allocate_memory(game, 0x18u, 4u);
    hUByte_construct(game, object, value);
    put(game, frame.at(0u), object);
    Holder_copy(game, destination, frame.at(0u));
}

// Sets up the object: passes a formatted text to its virtual +0x108, replaces the weak reference at +0x38, registers its
// handlers and then every entry of a constant table of 0xC-byte entries, up to the terminating name.
GT_FUNCTION(0x08AB27D8u, hUByte_register_members, Word, (Game &game, Ptr<Object_08808D54> object)) {
    GT_FRAME(0x160u);
    const u32 text = frame.at(4u);
    const u32 method = object->method_table->registration_method;
    String_from_text(game, text, text_08CB3B58, frame.at(1u));
    call_address(game, method, {object, text});
    release_string_104(game.rt, game.ctx, word(game, text), frame.at(0u));

    const Ptr<Object_08808D54> handle = hObject_the_class(game);
    if (handle != 0u) gt_core_object_retain_weak(game, handle);
    const Ptr<Object_08808D54> old = word(game, object + 0x38u);
    if (old != 0u) gt_core_object_release_weak(game, old);
    put(game, object + 0x38u, handle);

    register_method_by_symbol(game, object, &g_method_symbol, 0x08AB1B70u);
    register_value_member_with_pair(game, object, table_member_registrations, 0x08AB186Cu);
    register_attribute(game, object, text_08CB3B60, 0x08AB1490u, 0x08AB1490u);

    const u32 table = frame.at(8u);
    for (u32 offset = 0u; offset < 0x138u; offset += 4u) put(game, table + offset, word(game, data_hubyte_member_entries + offset));
    for (Ptr<Object_08AB27D8_entry> entry = table; word(game, entry->f0) != g_empty_symbol; ++entry) {
        func_08C379F8(game, object, entry->f0, address_of(entry->f4));
    }
    return g_empty_symbol;
}

// Makes a 0x28-byte object from argument 1 and stores it through 0x08A70EC8 into argument 0.
GT_FUNCTION(0x08AB2F10u, hTextReader_new_object_for_2, Void, (Game &game, u32 destination, u32 source)) {
    GT_FRAME(0x20u);
    const Ptr<hTextReader> object = allocate_memory(game, 0x28u, 4u);
    hTextReader_construct(game, object, source);
    put(game, frame.at(0u), object);
    func_08A70EC8(game, destination, frame.at(0u));
}

// Reads a line from the reader (argument 1) into a new string (argument 0), up to and including the newline or until the
// reader answers -1. Returns the string.
GT_FUNCTION(0x08AB3330u, read_reader_line_into_string, Void, (Game &game, Ptr<Object_08AB3330> string, Ptr<Object_08A70D40> reader)) {
    GT_FRAME(0x30u);
    string->string_data = pointer_cast<u8>(&g_empty_string_table);
    u32 character;
    do {
        character = read_char_counting_lines(game, reader);
        if (character == 0xFFFFFFFFu) break;
        Ptr<u8> data = string->string_data;
        const u32 length = word(game, data - 0xCu) + 1u;
        // Grow when the capacity is too small or the buffer is shared.
        if (word(game, data - 8u) < length || s32_at(game, data - 4u) > 0) {
            reserve_byte_string_capacity(game, pointer_cast<u32>(string), length);
        }
        data = string->string_data;
        const Ptr<u8> end = data + word(game, data - 0xCu);
        const u32 terminator = g_narrow_string_terminator;
        *end = character;
        data = string->string_data;
        put(game, data - 4u, 0u);
        put(game, data - 0xCu, length);
        data[length] = terminator;
    } while (character != 0xAu);
}

// Destructor: releases the strings at +0x2C and +0x28, destroys the vector at +0x1C and frees its storage, then the base.
GT_FUNCTION(0x08AB5264u, Class_08CD5798_destroy, Word, (Game &game, Ptr<Object_08AB500C> self)) {
    GT_FRAME(0x30u);
    const Ptr<Object_08C37A54> elements = address_of(self->elements);
    const u32 second_text = self->second_text;
    self->method_table = methods_08CD5798;
    release_string_104(game.rt, game.ctx, second_text, frame.at(2u));
    release_string_104(game.rt, game.ctx, self->first_text, frame.at(1u));
    func_08C2BF24(game, elements->begin, elements->end);
    const Ptr<u8> begin = elements->begin;
    if (begin != 0u) free_memory(game, begin);
    return func_08A5BB5C(game, address_of(self->method_table));
}

// Makes a 0x20-byte object from argument 1 and stores it through 0x08A7026C into argument 0.
GT_FUNCTION(0x08AB5A08u, hBinaryWriter_new_object_for_2, Void, (Game &game, u32 destination, u32 source)) {
    GT_FRAME(0x20u);
    const Ptr<hBinaryWriter> object = allocate_memory(game, 0x20u, 4u);
    hBinaryWriter_construct(game, object, source);
    put(game, frame.at(0u), object);
    func_08A7026C(game, destination, frame.at(0u));
}

// Makes a 0x28-byte object from argument 1 and stores it through 0x08A70EC8 into argument 0.
GT_FUNCTION(0x08AB634Cu, hBinaryReader_new_object_for_2, Void, (Game &game, u32 destination, u32 source)) {
    GT_FRAME(0x20u);
    const Ptr<hBinaryReader> object = allocate_memory(game, 0x28u, 4u);
    hBinaryReader_construct(game, object, source);
    put(game, frame.at(0u), object);
    func_08A70EC8(game, destination, frame.at(0u));
}

} // namespace gt::game
