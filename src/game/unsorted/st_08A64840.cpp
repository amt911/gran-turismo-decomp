// Structured rewrites of functions from 08A64840 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/globals/08CB0.hpp"
#include "gt/globals/08CD2.hpp"
#include "gt/globals/08CD3.hpp"
#include "gt/globals/08CF6.hpp"
#include "gt/globals/08CFF.hpp"
#include "gt/globals/08D74.hpp"
#include "gt/types/0880.hpp"
#include "gt/types/08A6.hpp"
#include "gt/types/shared.hpp"
#include "gt/functions/08A5.hpp"
#include "gt/functions/08A6.hpp"
#include "gt/functions/08A7.hpp"
#include "gt/functions/08AA.hpp"
#include "gt/functions/08B6.hpp"
#include "gt/functions/08B8.hpp"
#include "gt/functions/08BE.hpp"
#include "gt/game/typed.hpp"
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {

using namespace structured;

// Constructor-like initialiser: sets vtable 0x08CD2B38 at self, runs 0x08A64554(self), then tail-calls 0x08A5BB84(self, 0xC).
GT_FUNCTION(0x08A64840u, Class_08CD2B38_destroy_and_free, Void, (Game &game, Ptr<u32> self)) {
    {
        GT_FRAME(0x10u);
        *self = methods_08CD2B38;
        destroy_shared_symbol_base_object(game, pointer_cast<Object_08A619C8>(self));
    }
    free_memory_2(game, self);
}

// Constructor-like initialiser: 0x08A644FC(self, 0x11, arg1), then vtable 0x08CD2B38 at self.
GT_FUNCTION(0x08A64898u, Class_08CD2B38_construct, Void, (Game &game, Ptr<u32> self, u32 second)) {
    GT_FRAME(0x10u);
    Class_08CD2868_construct(game, pointer_cast<Object_08A644FC>(self), 0x11u, second);
    *self = methods_08CD2B38;
}

// Constructor-like initialiser: 0x08A644FC(self, 2, arg1), then vtable 0x08CD28E0 at self.
GT_FUNCTION(0x08A64B44u, Class_08CD28E0_construct, Void, (Game &game, Ptr<Object_08A64AEC> self, u32 second)) {
    GT_FRAME(0x10u);
    Class_08CD2868_construct(game, pointer_cast<Object_08A644FC>(self), 2u, second);
    self->method_table = methods_08CD28E0;
}

// Sets vtable 0x08CD29A8 at self, destroys the members at self+0x18 and self+0xC, builds self+8, then sets vtable 0x08CD3638.
GT_FUNCTION(0x08A65494u, Class_08CD29A8_destroy, Word, (Game &game, Ptr<Object_08A62518> self)) {
    GT_FRAME(0x10u);
    self->method_table = methods_08CD29A8;
    gt_core_holder_destroy(game, address_of(self->core_holder));
    destroy_symbol_vector(game, self + 0xCu);
    Symbol_release(game, address_of(self->symbol));
    self->method_table = methods_08CD3638;
    return methods_08CD3638;
}

// Sets vtable 0x08CD2A48 at self, builds self+0x18 and self+0x14, destroys self+8, then sets vtable 0x08CD3638.
GT_FUNCTION(0x08A65894u, Class_08CD2A48_destroy, Word, (Game &game, Ptr<Object_08A625E8> self)) {
    GT_FRAME(0x10u);
    self->method_table = methods_08CD2A48;
    Symbol_release(game, self + 0x18u);
    Symbol_release(game, self + 0x14u);
    destroy_symbol_vector(game, address_of(self->symbols));
    self->method_table = methods_08CD3638;
    return methods_08CD3638;
}

// Sets vtable 0x08CD2E08 at self, builds self+8, sets vtable 0x08CD3638, then tail-calls 0x08A5BB84(self, 0x14).
GT_FUNCTION(0x08A66D24u, Class_08CD2E08_destroy_and_free, Void, (Game &game, Ptr<Object_08A61778> self)) {
    {
        GT_FRAME(0x10u);
        self->method_table = methods_08CD2E08;
        destroy_symbol_vector(game, address_of(self->symbol_vector));
        self->method_table = methods_08CD3638;
    }
    free_memory_2(game, self);
}

// Object initialiser: calls 0x08B85EB8(sp+4, 0x08CB0428), virtual slot 0x108 of self's vtable, 0x08A701B8, stores the result
// at self+0x38 (releasing the old weak reference) and registers four pairs of handlers.
GT_FUNCTION(0x08A69208u, hTextWriter_register_members, Word, (Game &game, Ptr<Object_08808D54> self)) {
    GT_FRAME(0x20u);
    const u32 buffer = frame.at(4u);
    const Ptr<Object_0880FA20_table> table = self->method_table;
    const u32 method = table->registration_method;
    String_from_text(game, buffer, text_08CB0428, frame.at(0x1u));
    call_pointer(game, method, {self, buffer});
    const u32 slot_value = word(game, frame.at(4u));
    const u32 body = slot_value - 0xCu;
    if (body != &g_empty_string_sentinel) {
        const u32 remaining = exchange_and_add(game, slot_value - 4u, 0xFFFFFFFFu);
        if (static_cast<s32>(remaining) <= 0) String_free_block(game, body);
    }
    const Ptr<Object_08808D54> object = hStreamWriter_the_class(game);
    if (object != 0u) gt_core_object_retain_weak(game, object);
    const Ptr<Object_08808D54> old = word(game, self + 0x38u);
    if (old != 0u) gt_core_object_release_weak(game, old);
    put(game, self + 0x38u, object);
    register_method_by_symbol(game, self, &g_method_symbol, 0x08A69144u);
    register_value_member_with_pair(game, self, table_member_registrations, 0x08A68FF4u);
    register_native_method(game, self, text_08CB0434, 0x08A69420u);
    return register_native_method(game, self, text_08CB0440, 0x08A6933Cu);
}

// Handler (a0, a1, mode=a2, holder=a3): returns 1 unless mode == 1; then fills sp+8 via 0x08A68F54, checks it and the holder's
// object, calls virtual slot 0xC into sp+4, passes it to 0x08A68E00, releases the sp+4 object and destroys sp+8.
GT_FUNCTION(0x08A6933Cu, adhoc_init_265208_writeLine, Word, (Game &game, u32, u32 arg1, u32 mode, Ptr<Object_08A6933C_3> holder)) {
    GT_FRAME(0x30u);
    if (mode != 1u) return 1u;
    GT_LOCAL(u32, target, 8u);
    GT_LOCAL(Object_08A68E00_1, value, 4u);
    hTextWriter_holder_from(game, address_of(target), arg1);
    const Ptr<Object_08A68D78> handle = target;
    if (handle == 0u) gt_core_null_object_check(game);
    const Ptr<Object_08A6933C_object> object = holder->f0;
    if (object == 0u) gt_core_null_object_check(game);
    const Ptr<Object_08A6933C_table> table = object->method_table;
    const u32 method = table->fC;
    call_pointer(game, method, {address_of(value), object});
    write_line(game, handle, &value);
    const u32 data = value.f0;
    const u32 header = data - 0xCu;
    if (header != &g_empty_string_sentinel) {
        const u32 answer = exchange_and_add(game, data - 4u, 0xFFFFFFFFu);
        if (static_cast<s32>(answer) <= 0) String_free_block(game, header);
    }
    return gt_core_holder_destroy(game, &target);
}

// Handler (a0, source, mode=a2, holder=a3): returns 1 unless mode == 1; then fills sp+8 via 0x08A68F54, checks it and the holder's
// object, calls virtual slot 0xC into sp+4, normalises the object if the word at -4 is non-negative, passes the byte at sp+4
// to 0x08A68D78, releases the sp+4 object and destroys sp+8.
GT_FUNCTION(0x08A69420u, adhoc_init_265208_writeChar, Word, (Game &game, u32, u32 source, u32 mode, Ptr<Object_08A69420_3> holder)) {
    GT_FRAME(0x30u);
    if (mode != 1u) return 1u;
    GT_LOCAL(u32, target, 8u);
    GT_LOCAL(u32, value, 4u);
    hTextWriter_holder_from(game, address_of(target), source);
    const Ptr<Object_08A68D78> handle = target;
    if (handle == 0u) gt_core_null_object_check(game);
    const Ptr<Object_08A69420_object> object = holder->f0;
    if (object == 0u) gt_core_null_object_check(game);
    const Ptr<Object_08A69420_table> table = object->method_table;
    const u32 method = table->method;
    call_pointer(game, method, {address_of(value), object});
    Ptr<s8> data = value;
    if (static_cast<s32>(word(game, data - 4u)) >= 0) {
        String_leak_hard(game, &value);
        data = value;
    }
    func_08A68D78(game, handle, static_cast<u32>(*data));
    const u32 slot_value = value;
    const u32 body = slot_value - 0xCu;
    if (body != &g_empty_string_sentinel) {
        const u32 remaining = exchange_and_add(game, slot_value - 4u, 0xFFFFFFFFu);
        if (static_cast<s32>(remaining) <= 0) String_free_block(game, body);
    }
    return gt_core_holder_destroy(game, &target);
}

// Message handler: logs object with 0x08CFF060, releases the object's body (word at object+4 minus 0xC, not 0x08D74FD0)
// and then calls 0x08A69528(object, 0xC) when object is not null; v0 is 0x08D70000 for a null object.
GT_FUNCTION(0x08A69CBCu, remove_and_free_name_entry, Void, (Game &game, Ptr<Object_08A69528> object)) {
    GT_FRAME(0x20u);
    erase_entry_by_name(game, pointer_cast<Object_08AACD84>(&g_name_registry), object);
    if (object != 0u) {
        const Ptr<u8> buffer = object->name_buffer;
        const u32 body = buffer - 0xCu;
        if (body != &g_empty_string_sentinel) {
            const u32 remaining = exchange_and_add(game, buffer - 4u, 0xFFFFFFFFu);
            if (static_cast<s32>(remaining) <= 0) String_free_block(game, body);
        }
        func_08A69528(game, object);
    }
}

// Moves the object's record at self+0x1C into a local slot (initially the shared empty body + 0xC) via 0x08BEEF60, releases
// the slot's body (not 0x08D74FD0), then clears self+0x20.
GT_FUNCTION(0x08A6AFBCu, clear_buffer, Void, (Game &game, Ptr<hStringStream> self)) {
    GT_FRAME(0x20u);
    const u32 slot = frame.at(4u);
    put(game, slot, &g_empty_string_table);
    swap_strings(game, slot, address_of(self->buffer));
    const u32 slot_value = word(game, slot);
    const u32 body = slot_value - 0xCu;
    if (body != &g_empty_string_sentinel) {
        const u32 remaining = exchange_and_add(game, slot_value - 4u, 0xFFFFFFFFu);
        if (static_cast<s32>(remaining) <= 0) String_free_block(game, body);
    }
    self->position = 0u;
}

} // namespace gt::game
