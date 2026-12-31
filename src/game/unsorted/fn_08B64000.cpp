// Functions from 08B64000 on, in address order.
#include "gt/globals/08C96.hpp"
#include "gt/globals/08CB5.hpp"
#include "gt/globals/08CB6.hpp"
#include "gt/globals/08CDB.hpp"
#include "gt/globals/08CDC.hpp"
#include "gt/globals/08CE0.hpp"
#include "gt/globals/08CE1.hpp"
#include "gt/globals/08D72.hpp"
#include "gt/types/08B5.hpp"
#include "gt/types/08B6.hpp"
#include "gt/types/shared.hpp"
#include "gt/functions/08B3.hpp"
#include "gt/functions/08B5.hpp"
#include "gt/functions/08B6.hpp"
#include "gt/functions/08B7.hpp"
#include "gt/functions/08C5.hpp"
#include "gt/game/typed.hpp"
#include "gt/platform/threads.hpp"
#include "gt/game/stream_failure.hpp"

#include <bit>

namespace gt::game {

using namespace structured;

GT_FUNCTION(0x08B640F4u, func_08B640F4, Word, (Game &game, Ptr<u32> self)) {
    *self = methods_08CDC070;
    return methods_08CDC070;
}

GT_FUNCTION(0x08B64104u, Exception_destroy, Word, (Game &game, Ptr<u32> self)) {
    *self = methods_08CDC070;
    return methods_08CDC070;
}

GT_FUNCTION(0x08B64114u, Exception_destroy_and_free, Void, (Game &game, Ptr<u32> self)) {
    *self = methods_08CDC070;
    operator_delete(game, self);
}

GT_FUNCTION(0x08B64124u, func_08B64124, Word, (Game &game, Ptr<u32> self)) {
    *self = methods_08CDC088;
    return func_08B640F4(game, self);
}

GT_FUNCTION(0x08B64134u, BadException_destroy, Word, (Game &game, Ptr<u32> self)) {
    *self = methods_08CDC088;
    return func_08B640F4(game, self);
}

GT_FUNCTION(0x08B64144u, BadException_destroy_and_free, Void, (Game &game, Ptr<u32> self)) {
    *self = methods_08CDC088;
    {
        GT_FRAME(0x10u);
        func_08B640F4(game, self);
    }
    operator_delete(game, self);
}

// func_088CE8A4 with other constants:
GT_FUNCTION(0x08B64178u, func_08B64178, Word, (Game &game, Ptr<Object_08B64178> self)) {
    const u32 first = self->f0;
    const Ptr<Object_08B64178_second> second = word(game, first + 0xFFFFFFFCu);
    return second->f4;
}

// 0x08B64188: releases word(node) for every node of the list 0x08CE1F30 (next at +4), then clears the head.
GT_FUNCTION(0x08B64188u, delete_all_listed_mutexes, Void, (Game &game)) {
    GT_FRAME(0x10u);
    Ptr<Object_08B64188_node> node = g_mutex_list_head;
    while (node != 0u) {
        platform::delete_mutex(game, node->mutex);
        node = node->f4;
    }
    g_mutex_list_head = 0u;
}

// 0x08B641D0: platform::create_mutex(0x08CB5B6C, 0x200, 0, 0) makes the node stored at 0x08D721B8; the list head at 0x08CE1F30
// becomes the node (its word at +4 the old head), the head being empty first built by 0x08B77B1C(0x08B64188).
// v0 = 0x08D721B8.
GT_FUNCTION(0x08B641D0u, create_listed_mutex, Word, (Game &game)) {
    GT_FRAME(0x10u);
    const u32 node = platform::create_mutex(game, text_08CB5B6C, 0x200u, 0, 0u);
    g_listed_mutex = node;
    u32 head = g_mutex_list_head;
    if (head == 0u) {
        libc_atexit(game, 0x08B64188u);
        head = g_mutex_list_head;
    }
    g_mutex_list_head = &g_listed_mutex;
    g_08D721BC = head;
    return &g_listed_mutex;
}

GT_FUNCTION(0x08B64354u, func_08B64354, Word, (Game &game, Ptr<u32> self)) {
    *self = methods_08CDC0D0;
    return func_08B640F4(game, self);
}

GT_FUNCTION(0x08B64364u, RecursiveInit_destroy, Word, (Game &game, Ptr<u32> self)) {
    *self = methods_08CDC0D0;
    return func_08B640F4(game, self);
}

GT_FUNCTION(0x08B64374u, RecursiveInit_destroy_and_free, Void, (Game &game, Ptr<u32> self)) {
    *self = methods_08CDC0D0;
    {
        GT_FRAME(0x10u);
        func_08B640F4(game, self);
    }
    operator_delete(game, self);
}

// cxa_guard_release(this): the byte +1 decremented, the byte +0 = 1, then func_08B64344 (tail call).
GT_FUNCTION(0x08B64494u, cxa_guard_release, DoubleWord, (Game &game, Ptr<Object_08B64494> self)) {
    self->lock_count = static_cast<u8>(self->lock_count - 1u);
    self->is_initialized = 1u;
    return func_08B64344(game);
}

GT_FUNCTION(0x08B644ACu, func_08B644AC, Word, (Game &game, Ptr<Object_08B644AC> self)) {
    const u32 answer = self->f1 - 1u;
    self->f1 = answer;
    return static_cast<u32>(func_08B64344(game));
}

// ---- 0x08B645B4 ---- Calls the handler in a0, then 0x08B6459C.
GT_FUNCTION(0x08B645B4u, func_08B645B4, Void, (Game &game, u32 handler)) {
    GT_FRAME(0x10u);
    call_address(game, handler, {handler});
    func_08B6459C(game);
}

// ---- 0x08B645CC ---- Runs 0x08B645B4 with the handler held at 0x08CE0E08.
GT_FUNCTION(0x08B645CCu, func_08B645CC, Void, (Game &game)) {
    GT_FRAME(0x10u);
    func_08B645B4(game, methods_08CE0E08[0u]);
}

GT_FUNCTION(0x08B645E4u, func_08B645E4, Word, (Game &game, u32 value)) {
    const u32 result = methods_08CE0E54[0u];
    methods_08CE0E54[0u] = value;
    return result;
}

GT_FUNCTION(0x08B645F4u, func_08B645F4, Word, (Game &game, u32 value)) {
    const u32 result = methods_08CE0E08[0u];
    methods_08CE0E08[0u] = value;
    return result;
}

// func_08B64604(p): gt_libc_free(p) (the free) unless p is null (tail call).
// Branches the routes do not take (checked against the asm by hand, reading the branch targets): a null pointer (returns).
GT_FUNCTION(0x08B64604u, func_08B64604, Void, (Game &game, u32 ptr)) {
    if (ptr == 0u) return;
    gt_libc_free(game, ptr);
}

GT_FUNCTION(0x08B6461Cu, operator_new_array, Word, (Game &game, u32 byte_count)) {
    GT_FRAME(0x10u);
    return operator_new(game, byte_count);
}

// operator_delete(p): gt_libc_free(p) (the free) unless p is null (tail call).
// Branches the routes do not take (checked against the asm by hand): a null pointer (returns).
GT_FUNCTION(0x08B64654u, operator_delete, Void, (Game &game, u32 ptr)) {
    if (ptr == 0u) return;
    gt_libc_free(game, ptr);
}

GT_FUNCTION(0x08B64698u, Codecvt_do_encoding, Word, (Game &)) {
    return 1u;
}

GT_FUNCTION(0x08B646A0u, Codecvt_do_always_noconv, Word, (Game &)) {
    return 1u;
}

GT_FUNCTION(0x08B646D0u, Codecvt_do_max_length, Word, (Game &)) {
    return 1u;
}

GT_FUNCTION(0x08B646D8u, Codecvt_destroy_and_free, Void, (Game &game, Ptr<Object_08B646D8> self)) {
    {
        GT_FRAME(0x10u);
        self->method_table = methods_08CDC110;
        func_08B61BC8(game, address_of(self->global_word));
        self->method_table = methods_08CDB768;
        func_08B5C280(game, address_of(self->method_table));
    }
    operator_delete(game, self);
}

// Empty function: returns at once.
GT_FUNCTION(0x08B6474Cu, func_08B6474C, Void, (Game &)) {
}

GT_FUNCTION(0x08B64754u, func_08B64754, Void, (Game &)) {
}

// Constructor: the vtable at 0, whether name was non-zero as a flag at +4, then the value 0x08B5C230 returns at +8 (also v0).
GT_FUNCTION(0x08B6475Cu, Codecvt_construct_3, Word, (Game &game, Ptr<Object_08B646D8> self, u32 name)) {
    u32 result = 0u;
    const u32 flag = name != 0u ? 1u : 0u;
    GT_FRAME(0x10u);
    self->f4 = flag;
    self->method_table = methods_08CDC110;
    self->global_word = (result = get_or_init_global_word(game));
    return result;
}

// func_XXXXXXXX (init flagged): see init_flagged.
GT_FUNCTION(0x08B647C0u, Codecvt_construct_4, Word, (Game &game, Ptr<Object_08B646D8> self, u32 flagged)) {
    const u32 flag = flagged != 0u ? 1u : 0u;
    GT_FRAME(0x10u);
    self->f4 = flag;
    self->method_table = methods_08CDC110;
    const u32 result = get_or_init_global_word(game);
    self->global_word = result;
    return result;
}

GT_FUNCTION(0x08B64824u, Codecvt_construct, Word, (Game &game, Ptr<Object_08B646D8> self, u32 argument, u32 flag)) {
    u32 result = 0u;
    GT_FRAME(0x20u);
    {
        const u32 argument_slot = frame.at(0x0u);
        self->f4 = flag != 0u ? 1u : 0u;
        self->method_table = methods_08CDC110;
        put(game, argument_slot, argument);
        self->global_word = (result = func_08B61BD0(game));
    }
    return result;
}

GT_FUNCTION(0x08B64890u, Codecvt_construct_2, Word, (Game &game, Ptr<Object_08B646D8> self, u32 argument, u32 flag)) {
    u32 result = 0u;
    GT_FRAME(0x20u);
    {
        const u32 argument_slot = frame.at(0x0u);
        self->f4 = flag != 0u ? 1u : 0u;
        self->method_table = methods_08CDC110;
        put(game, argument_slot, argument);
        self->global_word = (result = func_08B61BD0(game));
    }
    return result;
}

GT_FUNCTION(0x08B648FCu, destroy_codecvt_byname_base, Word, (Game &game, Ptr<Object_08B648FC> self)) {
    {
        GT_FRAME(0x10u);
        self->method_table = methods_08CDC110;
        func_08B61BC8(game, address_of(self->f8));
        self->method_table = methods_08CDB768;
    }
    return func_08B5C280(game, address_of(self->method_table));
}

// 0x08B64968 (a0 = an object): writes the vtable 0x08CDC110, builds the member at +8 through 0x08B61BC8, swaps the vtable for
// 0x08CDB768 and tail-calls 0x08B5C280(object) with 0x08CDB768 left in v0.
GT_FUNCTION(0x08B64968u, Codecvt_destroy, Word, (Game &game, Ptr<Object_08B646D8> self)) {
    {
        GT_FRAME(0x10u);
        self->method_table = methods_08CDC110;
        func_08B61BC8(game, address_of(self->global_word));
        self->method_table = methods_08CDB768;
    }
    return func_08B5C280(game, address_of(self->method_table));
}

GT_FUNCTION(0x08B649D4u, ignore_characters, Word, (Game &game, Ptr<Object_08B5FE68> stream, s32 count)) {
    GT_FRAME(0x30u);
    GT_LOCAL(u8, local_0, 0u);

    if (count == 1) {
        return ignore_character(game, stream);
    }
    stream->f4 = 0u;
    forward_locale_digit_step(game, &local_0, pointer_cast<Object_08C55FDC_1>(stream), 1u);
    if (local_0 == 0u || count <= 0) {
        return stream;
    }
    return catching(game, [&]() -> u32 {
        const Ptr<Object_08B649D4_base> base = stream + word(game, stream->base_pointer - 0xCu);
        const Ptr<Object_08B649D4_buffer> buffer = base->buffer;

        // The byte at the get pointer, or the answer of slot 0x24 (underflow) when the window is empty.
        const auto current_byte = [&]() -> u32 {
            const Ptr<Object_08B649D4_at_> at = buffer->f8;
            if (at < buffer->end) return at->character;
            return call_pointer(game, buffer->vtable->f24, {buffer}).v0;
        };

        u32 current = current_byte();
        bool widened = false;
        for (;;) {
            const s32 skipped = static_cast<s32>(stream->f4);
            if (skipped < count && current != 0xFFFFFFFFu) {
                const Ptr<Object_08B649D4_at_> at = buffer->f8;
                const u32 end = buffer->end;
                const s32 available = static_cast<s32>(end - at);
                const s32 wanted = count - skipped;
                const s32 chunk = wanted < available ? wanted : available;
                if (chunk < 2) {
                    // Count the current byte and move to the next one.
                    stream->f4 = static_cast<u32>(skipped) + 1u;
                    u32 taken;
                    if (at < end) {
                        taken = at->character;
                        buffer->f8 = at + 1u;
                    } else {
                        taken = call_pointer(game, buffer->vtable->f28, {buffer}).v0;
                    }
                    current = taken + 1u == 0u ? 0xFFFFFFFFu : current_byte();
                    continue;
                }
                const Ptr<Object_08B649D4_at_> moved = at + static_cast<u32>(chunk);
                buffer->f8 = moved;
                stream->f4 = static_cast<u32>(skipped + chunk);
                if (!(moved < end)) {
                    current = call_pointer(game, buffer->vtable->f24, {buffer}).v0;
                    continue;
                }
                current = moved->character;
                if (skipped + chunk < count) continue;
            }
            if (count == 0x7FFFFFFF && current != 0xFFFFFFFFu) {
                widened = true;
                stream->f4 = 0x80000000u;
                continue;
            }
            break;
        }
        if (widened) stream->f4 = 0x7FFFFFFFu;
        if (current == 0xFFFFFFFFu) (void)Ios_clear(game, pointer_cast<Object_08C54CFC>(base), base->state_flags | 2u);
        return stream;
    }, [&](u32 exception) -> u32 {
        mark_stream(game, stream, exception);
        return stream;
    });
}

GT_FUNCTION(0x08B64CC0u, func_08B64CC0, Word, (Game &)) {
    return table_character_classes;
}

// Case flip by the table at +0x18: adds 0x20 to the character when bit 0 of its table entry is set.
GT_FUNCTION(0x08B64E44u, Ctype_do_tolower_one, Word, (Game &game, Ptr<Object_08B64E44> self, u32 code)) {
    const u32 table = self->table;
    const u32 character = static_cast<u32>(static_cast<s8>(code));
    const u32 flags = static_cast<u32>(static_cast<s8>(u8_at(game, table + (character & 0xFFu))));
    u32 result = character;
    if ((flags & 1u) != 0u) result = static_cast<u32>(static_cast<s8>(character + 0x20u));
    return result;
}

// Empty function: returns at once.
GT_FUNCTION(0x08B64F84u, func_08B64F84, Void, (Game &)) {
}

GT_FUNCTION(0x08B64F8Cu, func_08B64F8C, Void, (Game &)) {
}

// Ctype_do_tolower_one with other constants:
GT_FUNCTION(0x08B64F94u, Ctype_do_toupper_one, Word, (Game &game, Ptr<Object_08B64F94> self, u32 code)) {
    const u32 table = self->table;
    const u32 character = static_cast<u32>(static_cast<s8>(code));
    const u32 flags = static_cast<u32>(static_cast<s8>(u8_at(game, table + (character & 0xFFu))));
    u32 result = character;
    if ((flags & 2u) != 0u) result = static_cast<u32>(static_cast<s8>(character + 0xFFFFFFE0u));
    return result;
}

// Tree lookup for key a1, root at word(a0+0x14); a node's key is at +8, its children at +0x10 (keys at or above the node's)
// and +0x14 (below it, and the node is remembered). v0 is the node holding the key, else the last remembered node, else 0.
// Splice node a0 out of the tree whose head slot is a1: its +0xC child takes its place under its parent (+4, or the head slot
// when the node is the head), and the node becomes that child's +8 child.
// Mirror of rotate_tree_left on the +8 / +0xC links: node a0 is spliced out of the tree whose head slot is a1, its +8 child
// taking its place under its parent (+4, or the head slot when the node is the head); the node becomes that child's +0xC child.
GT_FUNCTION(0x08B64FC4u, destroy_ctype_byname_base, Word, (Game &game, Ptr<Object_08B64CD0> self)) {
    {
        GT_FRAME(0x10u);
        self->method_table = methods_08CDC170;
        func_08B61BC8(game, address_of(self->f8));
        const u32 flag = self->fC;
        if (flag != 0u) {
            const u32 member = self->buffer;
            if (member != 0u) operator_delete_array(game, member);
        }
    }
    return func_08B5C280(game, address_of(self->method_table));
}

GT_FUNCTION(0x08B65038u, Ctype_destroy, Word, (Game &game, Ptr<Object_08B64CD0> self)) {
    {
        GT_FRAME(0x10u);
        self->method_table = methods_08CDC170;
        func_08B61BC8(game, address_of(self->f8));
        const u32 flag = self->fC;
        if (flag != 0u) {
            const u32 member = self->buffer;
            if (member != 0u) operator_delete_array(game, member);
        }
    }
    return func_08B5C280(game, address_of(self->method_table));
}

// A copy of 0x08B6518C whose arguments are all one register lower: the object, a pointer, a flag byte and a boolean.
GT_FUNCTION(0x08B6526Cu, Ctype_construct_4, Word, (Game &game, Ptr<Object_08B64CD0> self, u32 pointer, u32 flag_byte, u32 boolean)) {
    const bool word_at_four = boolean != 0u;
    const bool flagged = (flag_byte & 0xFFu) != 0u;
    self->method_table = methods_08CDC170;
    self->enabled = word_at_four ? 1u : 0u;
    self->fC = (pointer != 0u && flagged) ? 1u : 0u;
    self->f10 = 0u;
    self->f14 = 0u;
    self->buffer = pointer != 0u ? pointer : func_08B64CC0(game);
    gt_libc_memset(game, address_of(self->f1D), 0u, 0x100u);
    self->f1C = 0u;
    const u32 result = gt_libc_memset(game, address_of(self->f11D), 0u, 0x100u);
    self->f21D = 0u;
    return result;
}

GT_FUNCTION(0x08B6543Cu, destroy_callback_list_and_reference, Void, (Game &game, Ptr<Object_08B6534C> self)) {
    {
        GT_FRAME(0x10u);
        {
            self->method_table = methods_08CDC1B8;
            invoke_event_callbacks(game, self, 0u);
            release_callback_list(game, self);
            const Ptr<Object_08B6543C_member> member = self->records;
            if (member != self + 0x24u) {
                if (member != 0u) operator_delete_array(game, member);
                self->records = 0u;
            }
        }
    }
    release_reference_3(game, address_of(self->locale));
}

GT_FUNCTION(0x08B654BCu, IosBase_destroy, Void, (Game &game, Ptr<Object_08B6534C> self)) {
    {
        GT_FRAME(0x10u);
        {
            self->method_table = methods_08CDC1B8;
            invoke_event_callbacks(game, self, 0u);
            release_callback_list(game, self);
            const Ptr<Object_08B6543C_member> member = self->records;
            if (member != self + 0x24u) {
                if (member != 0u) operator_delete_array(game, member);
                self->records = 0u;
            }
        }
    }
    release_reference_3(game, address_of(self->locale));
}

// IosBase_construct(this): vtable 0x08CDC1B8, the words 1..8 cleared, the eight pairs at +36 cleared, this[25] = 8, this[26] = this + 36; then
// retain_global_object_reference(this + 108) (tail call; v0 = 8 meanwhile).
GT_FUNCTION(0x08B65660u, IosBase_construct, Void, (Game &game, Ptr<Object_08B6534C> self)) {
    self->method_table = methods_08CDC1B8;
    for (u32 offset = 4u; offset <= 32u; offset += 4u) put(game, self + offset, 0u);
    for (u32 offset = 36u; offset != 100u; offset += 4u) put(game, self + offset, 0u);
    self->capacity = 8u;
    self->records = address_of(self->inline_records);
    retain_global_object_reference(game, address_of(self->locale));
}

// IosBase_construct with other constants:
GT_FUNCTION(0x08B656C4u, IosBase_construct_2, Void, (Game &game, Ptr<Object_08B6534C> self)) {
    self->method_table = methods_08CDC1B8;
    for (u32 offset = 4u; offset <= 32u; offset += 4u) put(game, self + offset, 0u);
    for (u32 offset = 36u; offset != 100u; offset += 4u) put(game, self + offset, 0u);
    self->capacity = 8u;
    self->records = address_of(self->inline_records);
    retain_global_object_reference(game, address_of(self->locale));
}

// 0x08B659B4: writes a printf conversion spec at a1 from the flags word at a0 + 0xC (no calls): '%', then '+' for 0x800, '#' for
// 0x400, then '.' and '*' with the byte modifier_byte as the precision when it is non-zero; the conversion is 'f' when flags & 0x104 == 4,
// 'e' / 'E' when it is 0x100, and 'g' / 'G' otherwise (upper case when 0x4000 is set). The string is NUL-terminated.
// v0 is the flags & 0x4000 (0x66 on the 'f' path) and v1 is the conversion (4 on the 'f' path), as the asm leaves them.
GT_FUNCTION(0x08B659B4u, build_float_format_spec, Void, (Game &game, Ptr<Object_08B659B4> spec, Ptr<Object_08B659B4_1> buffer, u32 modifier_byte)) {
    const s32 precision = static_cast<s8>(modifier_byte);
    const u32 flags = spec->flags;
    buffer->f0 = '%';
    Ptr<u8> p = address_of(buffer->f1);
    if ((flags & 0x800u) != 0u) {
        *p = '+';
        ++p;
    }
    if ((flags & 0x400u) != 0u) {
        *p = '#';
        ++p;
    }
    *p = '.';
    p[1u] = '*';
    Ptr<Object_08B659B4_conversion_at_> conversion_at = p + 2u;
    if (precision != 0) {
        p[2u] = static_cast<u32>(precision);
        conversion_at = p + 3u;
    }
    const u32 mask = flags & 0x104u;
    const bool upper = (flags & 0x4000u) != 0u;
    u32 conversion;
    if (mask == 0x4u) {
        conversion = 'f';
    } else if (mask == 0x100u) {
        conversion = upper ? 'E' : 'e';
    } else {
        conversion = upper ? 'G' : 'g';
    }
    conversion_at->conversion = conversion;
    conversion_at->f1 = 0u;
}

// ceil_float_2(x): ceilf for |x| below 2^23 and the pass-through of the larger ones (infinities and NaNs double: x + x). The "inexact" guard adds the huge constant D_08CB62AC to x and rounds
// only when the sum is positive; a fraction in (-1, 0) answers -0.0, one in (0, 1) answers 1.0, a zero stays. The result is in f0 (and f12).
// Branches the routes do not take (checked against the asm by hand, reading the branch TARGETS): everything but the ceiling of a positive non-integer below 2^23: an exponent of 23 or more (pass-through; above 0x7F7FFFFF the `add.s f12, f12, f12` doubling of infinities and NaNs), a fraction that is zero (the integer returns at once), a probe sum x + D_08CB62AC that is not above 0, negative values (no 0x800000 >> e added, only the mask), and |x| < 1 (exponent below 0): -0.0 for a negative x, 1.0 for a positive one, the zero stays.
GT_FUNCTION(0x08B661E8u, ceil_float_2, Float, (Game &game, float x)) {
    const u32 raw = bits_of(x);
    const u32 magnitude = raw & 0x7FFFFFFFu;
    const s32 exponent = static_cast<s32>(magnitude >> 23) - 0x7F;
    if (exponent >= 0x17) {
        if (0x7F7FFFFFu < magnitude) x = x + x;
    } else if (exponent >= 0) {
        const u32 fraction_mask = 0x7FFFFFu >> exponent;
        if ((raw & fraction_mask) != 0u) {
            const float probe = x + g_ceil_probe_offset;
            if (0.0f < probe) {
                u32 result = raw;
                if (static_cast<s32>(result) > 0) result += 0x800000u >> exponent;
                result &= ~fraction_mask;
                x = float_of(result);
            }
        }
    } else {
        const float probe = x + g_ceil_probe_offset;
        if (0.0f < probe) {
            if (static_cast<s32>(raw) < 0) x = float_of(0x80000000u);
            else if (magnitude != 0u) x = float_of(0x3F800000u);
        }
    }
    return x;
}

// compute_cosine_2(x): a second range-reduced wrapper, by quadrant. |x| (bit pattern) up to 0x3F490FD8 (pi / 4): compute_cosine_kernel(x, 0); a non-finite x answers x - x; otherwise reduce_angle_by_half_pi(&y) reduces x into
// y0, y1 and the quadrant n (v0); n & 3 selects compute_cosine_kernel(y0, y1) (0), -compute_sine_kernel(1, y0, y1) (1), -compute_cosine_kernel(y0, y1) (2) or compute_sine_kernel(1, y0, y1) (3). Result in result.
// Branches the routes do not take (checked against the asm by hand, reading the branch TARGETS): a non-finite x (result = x - x) and the quadrants 0 and 3 (no negation: the fall-through into compute_cosine_kernel and the `bnez` into compute_sine_kernel). The compared cases have the quadrants 1 and 2 only.
GT_FUNCTION(0x08B662C4u, compute_cosine_2, Float, (Game &game, float x)) {
    const u32 magnitude = bits_of(x) & 0x7FFFFFFFu;
    GT_FRAME(0x20u);
    GT_LOCAL(Object_08B6BAFC, local_0, 0u);
    if (!(static_cast<s32>(0x3F490FD8u) < static_cast<s32>(magnitude))) {
        return compute_cosine_kernel(game, x, 0.0f);
    }
    if (static_cast<s32>(0x7F7FFFFFu) < static_cast<s32>(magnitude)) {
        return x - x;
    }
    const u32 quadrant = reduce_angle_by_half_pi(game, &local_0, x) & 3u;
    const float y0 = local_0.x, y1 = local_0.y;
    if ((quadrant & 1u) != 0u) {
        float result = compute_sine_kernel(game, 1u, y0, y1);
        if (quadrant == 1u) result = -result;
        return result;
    } else {
        float result = compute_cosine_kernel(game, y0, y1);
        if (quadrant == 2u) result = -result;
        return result;
    }
}

GT_FUNCTION(0x08B663A4u, func_08B663A4, Float, (Game &, float value)) {
    const u32 answer = bits_of(value) & 0x7FFFFFFFu;
    return std::bit_cast<float>(answer);
}

GT_FUNCTION(0x08B664A0u, round_float, Float, (Game &, float input)) {
    u32 value = 0u;
    const u32 bits = std::bit_cast<u32>(input);
    const s32 exponent = static_cast<s32>(((bits >> 23) & 0xFFu) - 0x7Fu);
    const float result = input;
    if (exponent >= 0x17) {
        value = 0u;
        if (exponent == 0x80) return input + input;
        return result;
    }
    if (exponent < 0) {
        const u32 sign = bits & 0x80000000u;
        value = exponent == -1 ? (sign | 0x3F800000u) : sign;
        return std::bit_cast<float>(value);
    }
    const u32 shift = static_cast<u32>(exponent);
    const u32 fraction = 0x007FFFFFu >> shift;
    const u32 sum = bits + (0x00400000u >> shift);
    const u32 rounded = sum & ~fraction;
    value = rounded;
    if ((bits & fraction) != 0u) return std::bit_cast<float>(rounded);
    return result;
}

// compute_sine_2(x) (f12): the sine by range: |x| (bit pattern, sign cleared) up to 0x3F490FD8 (pi / 4): compute_sine_kernel(0, x, 0) (the sine kernel: an odd polynomial, x * z); a non-finite x (above 0x7F7FFFFF) answers x - x; otherwise
// reduce_angle_by_half_pi(&y) reduces x into y0, y1 (the stack) and the quadrant (v0 & 3): 0 -> kernel_sin(1, y0, y1) (compute_sine_kernel), 1 -> kernel_cos(y0, y1) (compute_cosine_kernel, the 1 - z/2 polynomial), 2 -> -kernel_sin(1, y0, y1), 3 -> -kernel_cos(y0, y1).
// The same shape as batch 81's compute_cosine_2 (the cosine by range) with the quadrants swapped, as sin and cos are. result is compared (ReturnKind::Float).
// Branches the routes do not take (checked against the asm by hand, reading the branch TARGETS): a non-finite x (x - x), the quadrants 0, 2 and 3 (compute_sine_kernel(1) plain / negated, compute_cosine_kernel negated): the compared cases take |x| below pi / 4 and quadrant 1.
GT_FUNCTION(0x08B66524u, compute_sine_2, Float, (Game &game, float x)) {
    const u32 magnitude = std::bit_cast<u32>(x) & 0x7FFFFFFFu;
    GT_FRAME(0x20u);
    GT_LOCAL(Object_08B6BAFC, local_0, 0u);
    if (!(signed_of(0x3F490FD8u) < signed_of(magnitude))) {
        return compute_sine_kernel(game, 0u, x, 0.0f);
    }
    if (signed_of(0x7F7FFFFFu) < signed_of(magnitude)) {
        return x - x;
    }
    const u32 quadrant = reduce_angle_by_half_pi(game, &local_0, x) & 3u;
    const float y0 = local_0.x, y1 = local_0.y;
    if ((quadrant & 1u) == 0u) {
        float result = compute_sine_kernel(game, 1u, y0, y1);
        if (quadrant == 2u) result = -result;
        return result;
    } else {
        float result = compute_cosine_kernel(game, y0, y1);
        if (quadrant == 3u) result = -result;
        return result;
    }
}

// compute_tangent_2(x): a sine / cosine of x split by range: for |x| (bit pattern) above 0x3F490FDA (pi / 4) a non-finite x answers x - x, otherwise reduce_angle_by_half_pi(&y, x, 0) reduces it into y0, y1 and the quadrant
// n (v0), then compute_tangent_kernel(1 - 2 * (n & 1), y0, y1) evaluates it; at or below pi / 4 the evaluation gets (1, x, 0). Result in f0.
// Branches the routes do not take (checked against the asm by hand, reading the branch TARGETS): |x| above pi/4: the non-finite test (f0 = x - x), reduce_angle_by_half_pi and the sign from the quadrant. The compared cases all have |x| at or below pi/4 (compute_tangent_kernel(1, x, 0)).
GT_FUNCTION(0x08B66604u, compute_tangent_2, Float, (Game &game, float x)) {
    const u32 magnitude = bits_of(x) & 0x7FFFFFFFu;
    const bool non_finite = static_cast<s32>(0x7F7FFFFFu) < static_cast<s32>(magnitude);
    const bool reduce = static_cast<s32>(0x3F490FDAu) < static_cast<s32>(magnitude);
    GT_FRAME(0x20u);
    GT_LOCAL(Object_08B6BAFC, local_0, 0u);
    u32 sign = 1u;
    float y0 = x, y1 = 0.0f;
    if (reduce) {
        if (non_finite) {
            return x - x;
        }
        const u32 quadrant = reduce_angle_by_half_pi(game, &local_0, x);
        y0 = local_0.x;
        y1 = local_0.y;
        sign = 1u - ((quadrant & 1u) << 1);
    }
    return compute_tangent_kernel(game, sign, y0, y1);
}

// --- 0x08B6683C: a two-operand 64-bit soft-float core of the statically linked runtime (FINDINGS: the 0x08B6xxxx range
// holds the "soft-float / 64-bit code", compute_arcsine_checked / compute_float_remainder_checked / convert_int64_to_float). a0/a1 is the first 64-bit operand,
// a2/a3 the second, and the global 0x08C96698 a mode: -1 leaves the work to 0x08B685B0 alone, 0 takes the plain rounding,
// 2 raises the exception. 0x08B685B0 rounds the two operands and returns the pair; the frame holds the record
// {+0 selector, +4 the constant table 0x08CB5E38, +8/+0xC operand one, +0x10/+0x14 operand two, +0x18/+0x1C the result
// pair, +0x20 the exception word} that 0x08B6E524 finishes. What the helpers do is read off their call sites (none of them
// is named here): 0x08B6E27C / 0x08B6E4FC test a pair (zero / equal), 0x08B71980 and 0x08B71BD0 an operand's sign,
// 0x08B71394 / 0x08B71A08 / 0x08B6E52C round, 0x08B71720 builds a seed pair, 0x08B77D40 gives the errno location. The
// constant pairs 0x08CB65E0 .. 0x08CB65FC are seeds and limits.
//
// Every exit answers the recorded pair: v0 = +0x18, v1 = +0x1C (or the initial 0x08B685B0 pair on the early returns).
GT_FUNCTION(0x08B6683Cu, compute_power_checked, DoubleWord, (Game &game, u32 first_low, u32 first_high, u32 second_low, u32 second_high)) {
    GT_FRAME(0x60u);
    GT_LOCAL(u32, local_0, 0u);
    GT_LOCAL(u32, local_4, 4u);
    GT_LOCAL(u32, local_8, 8u);
    GT_LOCAL(u32, local_C, 0xCu);
    GT_LOCAL(u32, local_10, 0x10u);
    GT_LOCAL(u32, local_14, 0x14u);
    GT_LOCAL(u32, local_18, 0x18u);
    GT_LOCAL(u32, local_1C, 0x1Cu);
    GT_LOCAL(u32, local_20, 0x20u);
    GT_LOCAL(u32, local_30, 0x30u);
    GT_LOCAL(u32, local_34, 0x34u);
    u32 low;
    u32 high;
    {
        const u64 rounded = compute_power_2(game, first_low, first_high, second_low, second_high);
        low = static_cast<u32>(rounded);
        high = static_cast<u32>(rounded >> 32);
    }
    const u32 mode = g_math_mode;
    const auto raise = [&](u32 value) {
        const Ptr<Object_08B6683C_where> where = get_thread_record(game);
        where->f0 = value;
    };
    // The record's tail: the exception word goes to errno when it is set, then the pair at +0x18 / +0x1C is the answer.
    const auto take_record = [&]() {
        if (local_20 == 0u) {
            low = local_18;
            high = local_1C;
            return;
        }
        // The exception word and the pair are read after 0x08B77D40, and all three before the store to errno.
        const Ptr<Object_08B6683C_where_v2> where = get_thread_record(game);
        const u32 error = local_20;
        low = local_18;
        high = local_1C;
        where->f0 = error;
    };
    // 0x08B6E524 says whether the record already carries the answer; otherwise the exception is EDOM / EINVAL.
    const auto finish_with_edom = [&]() {
        if (func_08B6E524(game) == 0u) raise(0x21u);
        take_record();
    };
    const auto raise_edom = [&]() {  // a mode of 2 in the records five and six: EDOM without asking 0x08B6E524
        raise(0x21u);
        take_record();
    };
    const auto finish_with_einval = [&]() {
        raise(0x22u);
        take_record();
    };
    const auto finish_with_check = [&]() {  // the 4-selector record re-tests the mode before the EINVAL
        if (func_08B6E524(game) != 0u) take_record();
        else finish_with_einval();
    };
    const auto finish_with_constant = [&]() {  // the seed pair at 0x08CB65E0 / 0x08CB65E4
        local_18 = g_08CB65E0;
        local_1C = g_08CB65E4;
        take_record();
    };
    const auto zero_then_edom = [&]() {
        local_18 = 0u;
        local_1C = 0u;
        finish_with_edom();
    };
    const auto build_record = [&](u32 selector) {
        local_0 = selector;
        local_4 = text_08CB5E38;
        local_8 = first_low;
        local_C = first_high;
        local_10 = second_low;
        local_14 = second_high;
        local_20 = 0u;
    };
    // The 4-selector record (an undefined shape): when the zero test passes, a mode of 2 raises EINVAL.
    const auto record_four = [&]() {
        if (compare_doubles_for_power(game, low, high, 0u, 0u) != 0u) return;
        if (func_08B6E27C(game, first_low, first_high) == 0u) return;
        if (func_08B6E27C(game, second_low, second_high) == 0u) return;
        build_record(4u);
        local_18 = 0u;
        local_1C = 0u;
        if (mode == 2u) finish_with_einval();
        else finish_with_check();
    };
    // The 3-selector record (a multiplication-like shape): the seed pair differs with the mode.
    const auto record_three = [&]() {
        build_record(3u);
        if (mode == 0u) {
            const u32 factor_low = g_power_factor_low;
            const u32 factor_high = g_power_factor_high;
            local_18 = g_08CB65E8;
            local_1C = g_08CB65EC;
            const u64 inner = multiply_doubles(game, second_low, second_high, factor_low, factor_high);
            if (static_cast<s32>(compare_double_sign_or_threshold(game, first_low, first_high, 0u, 0u)) >= 0) {
                finish_with_check();
                return;
            }
            const u64 probe = round_double_half_even(game, static_cast<u32>(inner), static_cast<u32>(inner >> 32));
            if (compare_double_zero_for_bool(game, static_cast<u32>(inner), static_cast<u32>(inner >> 32), static_cast<u32>(probe), static_cast<u32>(probe >> 32)) == 0u) {
                finish_with_check();
                return;
            }
            local_18 = g_08CB65F8;
            local_1C = g_08CB65FC;
            finish_with_check();
            return;
        }
        // The mode-dependent seed pair: the globals at 0x08C96690 / 0x08C96694 held on the frame at 0x30 / 0x34.
        local_30 = g_math_constant_low;
        local_34 = g_math_constant_high;
        local_18 = local_30;
        local_1C = local_34;
        const u64 inner = multiply_doubles(game, second_low, second_high, g_power_factor_low, g_power_factor_high);
        if (static_cast<s32>(compare_double_sign_or_threshold(game, first_low, first_high, 0u, 0u)) >= 0) {
            if (mode == 2u) finish_with_einval();
            else finish_with_check();
            return;
        }
        const u64 probe = round_double_half_even(game, static_cast<u32>(inner), static_cast<u32>(inner >> 32));
        if (compare_double_zero_for_bool(game, static_cast<u32>(inner), static_cast<u32>(inner >> 32), static_cast<u32>(probe), static_cast<u32>(probe >> 32)) == 0u) {
            if (mode == 2u) finish_with_einval();
            else finish_with_check();
            return;
        }
        local_18 = local_30;
        local_1C = local_34 ^ 0x80000000u;
        if (mode == 2u) finish_with_einval();
        else finish_with_check();
    };
    // The 1-selector record used when the operands are ordered: a zero mode copies the first operand, mode 2 the seed.
    const auto record_one_ordered = [&]() {
        if (compare_doubles_for_power(game, second_low, second_high, 0u, 0u) != 0u) return;
        build_record(1u);
        local_18 = first_low;
        local_1C = first_high;
        if (mode == 2u) finish_with_constant();
        else finish_with_edom();
    };
    const auto run = [&]() {
        if (mode == 0xFFFFFFFFu) return;
        if (is_double_nan(game, second_low, second_high) != 0u) return;
        if (is_double_nan(game, first_low, first_high) != 0u) {
            record_one_ordered();
            return;
        }
        if (compare_doubles_for_power(game, first_low, first_high, 0u, 0u) != 0u) {
            // The rounded pair came out non-zero: either a zero test on it, or the 1/3-selector records.
            if (func_08B6E27C(game, low, high) != 0u) {
                record_four();
                return;
            }
            if (func_08B6E27C(game, first_low, first_high) == 0u) {
                record_four();
                return;
            }
            if (func_08B6E27C(game, second_low, second_high) == 0u) {
                record_four();
                return;
            }
            if (is_double_nan(game, low, high) != 0u) {
                build_record(1u);  // record five: a seed pair from 0x08B71720, or zeros
                if (mode == 0u) {
                    zero_then_edom();
                    return;
                }
                const u64 seed = divide_doubles(game, 0u, 0u, 0u, 0u);
                local_18 = static_cast<u32>(seed);
                local_1C = static_cast<u32>(seed >> 32);
                if (mode != 2u) finish_with_edom();
                else raise_edom();
                return;
            }
            record_three();
            return;
        }
        if (compare_doubles_for_power(game, second_low, second_high, 0u, 0u) != 0u) {
            // The second operand is not a plain zero: test its zero-ness and sign before the 1-selector record.
            if (func_08B6E27C(game, second_low, second_high) == 0u) return;
            if (static_cast<s32>(compare_double_sign_or_threshold(game, second_low, second_high, 0u, 0u)) >= 0) return;
            build_record(1u);  // record six
            if (mode == 0u) {
                zero_then_edom();
                return;
            }
            local_18 = g_math_constant_low;
            local_1C = g_math_constant_high ^ 0x80000000u;
            if (mode != 2u) finish_with_edom();
            else raise_edom();
            return;
        }
        build_record(1u);  // record two: both operands zero, the seed pair stays zero
        local_18 = 0u;
        local_1C = 0u;
        if (mode == 0u) finish_with_edom();
        else finish_with_constant();
    };
    run();
    return pair(low, high);
}

// 0x08B66D54 (f12 = a value): 0x08B6A1AC(f12) answers result. With the mode word at 0x08C96698 not -1 and 0x08B6ECB0(f12)
// answering 0, 0x08B663A4(f12) is compared with the float at 0x08CB62B4: above it the 0x28-byte request at sp is built (1
// at +0, 0x08CB5E3C at +4, 0 at +0x20, then 0x08B70F28(f12)'s answer at +8 and +0x10, 1 at +0xC and +0x14, 0 at +0x18 and
// +0x1C) and 0x08B6E524(sp) decides, a mode of 2 skipping that call: the 0x21 case (mode 2 or a zero answer) puts 0x21 in
// the slot 0x08B77D40 answers, a non-zero word(sp + 0x20) overwrites it with that word, and 0x08B71EC8(word(sp + 0x18),
// word(sp + 0x1C)) finishes. f0 = result on the early exits, else its f0.
GT_FUNCTION(0x08B66D54u, compute_arccosine_checked, Float, (Game &game, float value)) {
    GT_FRAME(0x50u);
    GT_LOCAL(u32, local_0, 0u);
    GT_LOCAL(u32, local_4, 4u);
    GT_LOCAL(u32, local_8, 8u);
    GT_LOCAL(u32, local_C, 0xCu);
    GT_LOCAL(u32, local_10, 0x10u);
    GT_LOCAL(u32, local_14, 0x14u);
    GT_LOCAL(u32, local_18, 0x18u);
    GT_LOCAL(u32, local_1C, 0x1Cu);
    GT_LOCAL(u32, local_20, 0x20u);
    const float result = compute_arccosine_2(game, value);
    const u32 mode = g_math_mode;
    if (mode == 0xFFFFFFFFu) {
        return result;
    }
    if (func_08B6ECB0(game, value) != 0u) {
        return result;
    }
    const float probe = func_08B663A4(game, value);
    if (!(g_arccosine_probe_limit < probe)) {
        return result;
    }
    local_0 = 1u;
    local_4 = text_08CB5E3C;
    local_20 = 0u;
    const u64 argument = float_to_double(game, value);  // as a double
    const u32 low = static_cast<u32>(argument);
    const u32 high = static_cast<u32>(argument >> 32);
    local_8 = low;
    local_C = high;
    local_10 = low;
    local_14 = high;
    local_18 = 0u;
    local_1C = 0u;
    bool skipped = mode == 2u;
    if (!skipped) skipped = func_08B6E524(game) == 0u;
    if (skipped) {
        const Ptr<u32> slot = get_thread_record(game);
        *slot = 0x21u;
    }
    if (local_20 != 0u) {
        const Ptr<u32> slot = get_thread_record(game);
        *slot = local_20;
    }
    return double_to_float(game, local_18, local_1C);
}

// compute_arcsine_checked(f12 = x) -> f0: the libm wrapper with SVID error handling: r = compute_arcsine_2(x); unless the mode word at
// 0x08C96698 is -1 or func_08B6ECB0(x) (not finite) holds, an x above the bound 0x08CB62B8 (by func_08B663A4) raises an
// overflow exception record {type 1, name 0x08CB5E44, arg1 = arg2 = (double) x, retval 0, err 0} (float_to_double); in mode
// 2, or when func_08B6E524(&record) (matherr) does not handle it, errno (get_thread_record) = 0x21 (ERANGE); a nonzero
// record err is stored to errno too; the result is (float) retval (double_to_float).
GT_FUNCTION(0x08B66E88u, compute_arcsine_checked, Float, (Game &game, float x)) {
    GT_FRAME(0x50u);
    const float result = compute_arcsine_2(game, x);
    const u32 mode = g_math_mode;
    if (mode == 0xFFFFFFFFu || func_08B6ECB0(game, x) != 0u) {
        return result;
    }
    const float answer_2 = func_08B663A4(game, x);
    if (!(g_arcsine_probe_limit < answer_2)) {
        return result;
    }
    const u32 record = frame.at(0u);
    put(game, record, 1u);
    put(game, record + 4u, text_08CB5E44);
    put(game, record + 0x20u, 0u);
    const u64 both = float_to_double(game, x);
    const u32 low = static_cast<u32>(both);
    const u32 high = static_cast<u32>(both >> 32);
    put(game, record + 8u, low);
    put(game, record + 0x10u, low);
    put(game, record + 0xCu, high);
    put(game, record + 0x14u, high);
    put(game, record + 0x18u, 0u);
    put(game, record + 0x1Cu, 0u);
    if (mode == 2u || func_08B6E524(game) == 0u) *Ptr<u32>{get_thread_record(game)} = 0x21u;
    if (word(game, record + 0x20u) != 0u) {
        const Ptr<u32> error = get_thread_record(game);
        *error = word(game, record + 0x20u);
    }
    return double_to_float(game, word(game, record + 0x18u), word(game, record + 0x1Cu));
}

// libm two-argument wrapper with SVID error handling: returns compute_arctangent2_2(x, y). Unless the mode word at 0x08C96698 is -1
// or x or y is NaN (func_08B6ECB0), x = y = 0 raises a domain error record: in mode 2, or when matherr (func_08B6E524) does not
// handle it, errno = 0x21 (EDOM); a nonzero record err goes to errno too; the result is then the record's retval as a float.
GT_FUNCTION(0x08B66FBCu, compute_arctangent2_checked, Float, (Game &game, float x, float y)) {
    GT_FRAME(0x50u);
    const float result = compute_arctangent2_2(game, x, y);
    const u32 mode = g_math_mode;
    if (mode == 0xFFFFFFFFu) return result;
    if (func_08B6ECB0(game, y) != 0u) return result;
    if (func_08B6ECB0(game, x) != 0u) return result;
    if (!(y == 0.0f) || !(x == 0.0f)) return result;
    const u32 record = frame.at(0u);
    const u64 wide_x = float_to_double(game, x);
    put(game, record + 8u, static_cast<u32>(wide_x));
    put(game, record + 0xCu, static_cast<u32>(wide_x >> 32));
    const u64 wide_y = float_to_double(game, y);
    put(game, record + 0x10u, static_cast<u32>(wide_y));
    put(game, record + 0x14u, static_cast<u32>(wide_y >> 32));
    put(game, record, 1u);
    put(game, record + 4u, text_08CB5E4C);
    put(game, record + 0x20u, 0u);
    put(game, record + 0x18u, 0u);
    put(game, record + 0x1Cu, 0u);
    if (mode == 2u || func_08B6E524(game) == 0u) {
        const Ptr<u32> error = get_thread_record(game);
        *error = 0x21u;
    }
    if (word(game, record + 0x20u) != 0u) {
        const Ptr<Object_08B66FBC_error_v2> error = get_thread_record(game);
        const u32 code = word(game, record + 0x20u);
        const u32 retval_low = word(game, record + 0x18u);
        const u32 retval_high = word(game, record + 0x1Cu);
        error->f0 = code;
        return double_to_float(game, retval_low, retval_high);
    }
    const u32 retval_low = word(game, record + 0x18u);
    const u32 retval_high = word(game, record + 0x1Cu);
    return double_to_float(game, retval_low, retval_high);
}

// The libm power wrapper: r = raise_to_power(x, y), with SVID error handling around mode word 0x08C96698.
// Unless mode is -1 or y is NaN, fills exception record {type, name 0x08CB5E74, (double)x, (double)y, retval, err}
// and returns (float)retval (double_to_float); matherr (func_08B6E524) or errno (get_thread_record) gets EDOM 0x21/ERANGE 0x22.
GT_FUNCTION(0x08B67720u, raise_to_power_checked, Float, (Game &game, float x, float y)) {
    GT_FRAME(0x60u);
    const float result = raise_to_power(game, x, y);
    const u32 mode = g_math_mode;
    const auto is_nan = [&](float value) { return func_08B6ECB0(game, value) != 0u; };
    const auto is_finite = [&](float value) { return is_float_finite(game, value) != 0u; };
    const u32 record = frame.at(0u);
    const auto start = [&](u32 type) -> u64 {
        put(game, record, type);
        put(game, record + 4u, text_08CB5E74);
        put(game, record + 0x20u, 0u);
        const u64 x_bits = float_to_double(game, x);
        put(game, record + 8u, static_cast<u32>(x_bits));
        put(game, record + 0xCu, static_cast<u32>(x_bits >> 32));
        const u64 y_bits = float_to_double(game, y);
        put(game, record + 0x10u, static_cast<u32>(y_bits));
        put(game, record + 0x14u, static_cast<u32>(y_bits >> 32));
        return x_bits;
    };
    const auto retval = [&](u32 low, u32 high) {
        put(game, record + 0x18u, low);
        put(game, record + 0x1Cu, high);
    };
    const auto set_errno = [&](u32 value) { Ptr<Object_08B67720_given>(get_thread_record(game))->f0 = value; };
    // the end every case shares: matherr (unless `direct`) or errno, the record's own err, then (float) retval
    const auto finish = [&](bool use_matherr, u32 error) -> float {
        if (!use_matherr) {
            if (error != 0u) set_errno(error);
        } else if (func_08B6E524(game) == 0u) {
            set_errno(error);
        }
        const u32 err = word(game, record + 0x20u);
        if (err != 0u) {
            const Ptr<u32> errno_address = get_thread_record(game);
            *errno_address = word(game, record + 0x20u);
        }
        const u32 ret_low = word(game, record + 0x18u);
        const u32 ret_high = word(game, record + 0x1Cu);
        return double_to_float(game, ret_low, ret_high);
    };
    const auto huge_retval = [&](bool negative) {
        retval(g_math_constant_low, g_math_constant_high ^ (negative ? 0x80000000u : 0u));
    };
    if (mode == 0xFFFFFFFFu || is_nan(y)) return result;
    if (is_nan(x)) {
        if (!(y == 0.0f)) return result;
        const u64 x_bits = start(1u);
        retval(static_cast<u32>(x_bits), static_cast<u32>(x_bits >> 32));
        if (mode == 2u) {
            retval(g_08CB6618, g_08CB661C);
            return finish(false, 0u);
        }
        return finish(true, 0x21u);
    }
    if (x == 0.0f) {
        if (y == 0.0f) {
            start(1u);
            retval(0u, 0u);
            if (mode == 0u) return finish(true, 0x21u);
            retval(g_08CB6618, g_08CB661C);
            return finish(false, 0u);
        }
        if (!is_finite(y) || !(y < 0.0f)) return result;
        start(1u);
        if (mode == 0u) {
            retval(0u, 0u);
            return finish(true, 0x21u);
        }
        huge_retval(true);
        return finish(mode != 2u, 0x21u);
    }
    if (!is_finite(result) && is_finite(x) && is_finite(y)) {
        if (is_nan(result)) {
            start(1u);
            if (mode == 0u) {
                retval(0u, 0u);
                return finish(true, 0x21u);
            }
            const u64 division_bits = divide_doubles(game, 0u, 0u, 0u, 0u);
            retval(static_cast<u32>(division_bits), static_cast<u32>(division_bits >> 32));
            return finish(mode != 2u, 0x21u);
        }
        start(3u);
        u32 huge_low = 0u;
        u32 huge_high = 0u;
        if (mode == 0u) {
            retval(g_08CB6620, g_08CB6624);
        } else {
            huge_low = g_math_constant_low;
            huge_high = g_math_constant_high;
            retval(huge_low, huge_high);
        }
        const float half = psp_mul(y, g_power_half_scale);
        if (x < 0.0f) {
            const u64 half_bits = float_to_double(game, half);
            const u32 low = static_cast<u32>(half_bits);
            const u32 high = static_cast<u32>(half_bits >> 32);
            const u64 rounded = round_double_half_even(game, low, high);
            const u32 rounded_low = static_cast<u32>(rounded);
            const u32 rounded_high = static_cast<u32>(rounded >> 32);
            if (compare_double_zero_for_bool(game, low, high, rounded_low, rounded_high) != 0u) {
                if (mode == 0u) retval(g_08CB6628, g_08CB662C);
                else retval(huge_low, huge_high ^ 0x80000000u);
            }
        }
        return finish(mode != 2u, 0x22u);
    }
    if (!(result == 0.0f) || !is_finite(x) || !is_finite(y)) return result;
    start(4u);
    retval(0u, 0u);
    return finish(mode != 2u, 0x22u);
}

// compute_sine_and_cosine(f12 = angle, a0 = &sin, a1 = &cos): *a0 = compute_sine_2(angle), *a1 = compute_cosine_2(angle). f0 = the second result.
GT_FUNCTION(0x08B67C24u, compute_sine_and_cosine, Void, (Game &game, Ptr<float> sine_out, Ptr<float> cosine_out, float angle)) {
    GT_FRAME(0x20u);
    const float sine = compute_sine_2(game, angle);
    *sine_out = sine;
    const float cosine = compute_cosine_2(game, angle);
    *cosine_out = cosine;
}

// --- 0x08B67C70: a converted float through the state at 0x08C96698 ---------------------------------------------------------
// f12 = the value. 0x08B6BE8C converts it and that is the answer when the state is -1; otherwise the state must pass 0x08B6EC94 for
// the converted value and for the incoming one, and the buffer 0x08B70F28 answers goes twice into the frame. The word pair at
// 0x08C96690 / 0x08C96694 (the low word's sign flipped when the incoming value is not positive) or, for state 0, 0x08CB6630 /
// 0x08CB6634 and 0x08CB6638 / 0x08CB663C go to the frame's +0x18. For state 2 the error 0x22 is stored through 0x08B77D40 first.
// 0x08B6E524 either accepts the pair or rejects it (then the frame's word +0x20 is stored through 0x08B77D40, if set) and
// 0x08B71EC8 answers the pair as a float; f0 = that answer (or the converted value on the early returns).
GT_FUNCTION(0x08B67C70u, compute_hyperbolic_sine_checked, Float, (Game &game, float incoming)) {
    GT_FRAME(0x50u);
    GT_LOCAL(u32, local_0, 0u);
    GT_LOCAL(u32, local_4, 4u);
    GT_LOCAL(u32, local_8, 8u);
    GT_LOCAL(u32, local_C, 0xCu);
    GT_LOCAL(u32, local_10, 0x10u);
    GT_LOCAL(u32, local_14, 0x14u);
    GT_LOCAL(u32, local_18, 0x18u);
    GT_LOCAL(u32, local_1C, 0x1Cu);
    GT_LOCAL(u32, local_20, 0x20u);
    const float converted = compute_hyperbolic_sine(game, incoming);
    const u32 state = g_math_mode;
    if (state == 0xFFFFFFFFu) return converted;
    if (is_float_finite(game, converted) != 0u) return converted;
    if (is_float_finite(game, incoming) == 0u) return converted;
    local_0 = 3u;
    local_4 = text_08CB5E7C;
    local_20 = 0u;
    const u64 pair = float_to_double(game, incoming);
    local_8 = static_cast<u32>(pair);
    local_C = static_cast<u32>(pair >> 32);
    local_10 = static_cast<u32>(pair);
    local_14 = static_cast<u32>(pair >> 32);
    const bool positive = incoming > 0.0f;
    const auto answer = [&]() {
        return double_to_float(game, local_18, local_1C);
    };
    const auto store_error = [&](u32 value) { Ptr<Object_08B67C70_given>(get_thread_record(game))->f0 = value; };
    float result;
    if (state == 0u) {
        if (positive) {
            local_18 = g_08CB6630;
            local_1C = g_08CB6634;
        } else {
            local_18 = g_08CB6638;
            local_1C = g_08CB663C;
        }
        if (func_08B6E524(game) == 0u) {
            store_error(0x22u);
            if (local_20 != 0u) store_error(local_20);
            result = answer();
        } else if (local_20 == 0u) {
            result = answer();
        } else {
            store_error(local_20);
            result = answer();
        }
    } else {
        local_18 = g_math_constant_low;
        local_1C = positive ? g_math_constant_high : (g_math_constant_high ^ 0x80000000u);
        if (state != 2u) {
            if (func_08B6E524(game) == 0u) {
                store_error(0x22u);
                if (local_20 != 0u) store_error(local_20);
                result = answer();
            } else if (local_20 == 0u) {
                result = answer();
            } else {
                store_error(local_20);
                result = answer();
            }
        } else {
            store_error(0x22u);
            if (local_20 != 0u) store_error(local_20);
            result = answer();
        }
    }
    return result;
}

// asin of a double (given and returned as low word, high word), with the shape of fdlibm's: polynomial ratio for |x| < 0.5,
// a square root reduction above it, NaN for |x| > 1. The constants are a table at 0x08CB6640.
GT_FUNCTION(0x08B67E04u, compute_double_arcsine, DoubleWord, (Game &game, u32 low, u32 high)) {
    GT_FRAME(0x40u);
    const auto lo = [](u64 value) { return static_cast<u32>(value); };
    const auto hi = [](u64 value) { return static_cast<u32>(value >> 32); };
    const auto add = [&](u64 a, u64 b) { return double_add(game, lo(a), hi(a), lo(b), hi(b)); };
    const auto subtract = [&](u64 a, u64 b) { return subtract_doubles(game, lo(a), hi(a), lo(b), hi(b)); };
    const auto multiply = [&](u64 a, u64 b) { return multiply_doubles(game, lo(a), hi(a), lo(b), hi(b)); };
    const auto divide = [&](u64 a, u64 b) { return divide_doubles(game, lo(a), hi(a), lo(b), hi(b)); };
    const auto load = [&](Ptr<Object_08B67E04_address_load> address) {
        const u32 first = address->f0;
        const u32 second = address->f4;
        return pair(first, second);
    };
    const auto constant = [&](u32 offset) { return load(data_double_arcsine_table + offset); };

    const u64 x = pair(low, high);
    const s32 magnitude = static_cast<s32>(high & 0x7FFFFFFFu);
    if (magnitude > 0x3FEFFFFF) { // |x| >= 1
        if (((static_cast<u32>(magnitude) + 0xC0100000u) | low) == 0u) { // |x| == 1
            const u64 first = multiply(x, constant(0x00u));
            const u64 second = multiply(x, constant(0x08u));
            return add(first, second);
        }
        const u64 zero = subtract(x, x);
        return divide(zero, zero);
    }

    if (magnitude <= 0x3FDFFFFF) { // |x| < 0.5
        if (magnitude > 0x3E3FFFFF) {
            const u64 t = multiply(x, x);
            u64 p = multiply(t, constant(0x20u));
            p = add(p, constant(0x28u));
            p = multiply(t, p);
            p = subtract(p, constant(0x30u));
            p = multiply(t, p);
            p = add(p, constant(0x38u));
            p = multiply(t, p);
            p = subtract(p, constant(0x40u));
            p = multiply(t, p);
            p = add(p, constant(0x48u));
            const u64 numerator = multiply(t, p);
            u64 q = multiply(t, constant(0x50u));
            q = subtract(q, constant(0x58u));
            q = multiply(t, q);
            q = add(q, constant(0x60u));
            q = multiply(t, q);
            q = subtract(q, constant(0x68u));
            q = multiply(t, q);
            const u64 denominator = add(q, constant(0x18u));
            const u64 ratio = divide(numerator, denominator);
            const u64 product = multiply(x, ratio);
            return add(x, product);
        }
        // tiny x: return x when huge + x > one
        const u64 sum = add(x, constant(0x10u));
        const u64 one = constant(0x18u);
        const u32 order = compare_doubles(game, lo(sum), hi(sum), lo(one), hi(one));
        if (static_cast<s32>(order) > 0) return x;
    }

    const u64 absolute = func_08B6E268(game, low, high);
    const u64 one = constant(0x18u);
    const u64 complement = subtract(one, absolute);
    const u64 t = multiply(complement, constant(0x70u));
    u64 p = multiply(t, constant(0x20u));
    p = add(p, constant(0x28u));
    p = multiply(t, p);
    p = subtract(p, constant(0x30u));
    p = multiply(t, p);
    p = add(p, constant(0x38u));
    p = multiply(t, p);
    p = subtract(p, constant(0x40u));
    p = multiply(t, p);
    p = add(p, constant(0x48u));
    p = multiply(t, p);
    GT_LOCAL(Object_08B67E04_address_load, numerator_slot, 8u);
    numerator_slot.f0 = lo(p);
    const u64 q_first = constant(0x50u);
    numerator_slot.f4 = hi(p);
    u64 q = multiply(t, q_first);
    q = subtract(q, constant(0x58u));
    q = multiply(t, q);
    q = add(q, constant(0x60u));
    q = multiply(t, q);
    q = subtract(q, constant(0x68u));
    q = multiply(t, q);
    const u64 denominator = add(q, one);
    const u64 root = compute_double_square_root(game, lo(t), hi(t));
    GT_LOCAL(Object_08B67E04_address_load, root_slot, 0u);
    root_slot.f0 = lo(root);
    root_slot.f4 = hi(root);

    u64 result;
    if (magnitude > 0x3FEF3332) { // |x| > 0.975
        const u64 numerator = load(&numerator_slot);
        const u64 ratio = divide(numerator, denominator);
        const u64 product = multiply(load(&root_slot), ratio);
        const u64 sum = add(load(&root_slot), product);
        const u64 twice = add(sum, sum);
        const u64 corrected = subtract(twice, constant(0x08u));
        result = subtract(constant(0x00u), corrected);
    } else {
        const u32 root_high = root_slot.f4;
        const u64 numerator = load(&numerator_slot);
        const u64 truncated = pair(0u, root_high);
        const u64 ratio = divide(numerator, denominator);
        const u64 root_again = load(&root_slot);
        const u64 doubled_root = add(root_again, root_again);
        const u64 first = multiply(ratio, doubled_root);
        const u64 square = multiply(truncated, truncated);
        const u64 rest = subtract(t, square);
        const u64 divisor = add(load(&root_slot), truncated);
        const u64 correction = divide(rest, divisor);
        const u64 two = constant(0x78u);
        const u64 twice_correction = multiply(correction, two);
        const u64 low_part = add(twice_correction, constant(0x08u));
        const u64 high_part = subtract(first, low_part);
        const u64 twice_truncated = multiply(truncated, two);
        const u64 quarter_pi = constant(0x80u);
        const u64 q_part = add(twice_truncated, quarter_pi);
        const u64 difference = subtract(high_part, q_part);
        result = subtract(quarter_pi, difference);
    }
    if (static_cast<s32>(high) <= 0) return pair(lo(result), hi(result) ^ 0x80000000u);
    return result;
}

} // namespace gt::game
