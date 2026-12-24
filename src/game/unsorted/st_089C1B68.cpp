// Structured rewrites of functions from 089C1B68 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_089C1B68 {

using namespace gt::game::structured;

namespace {

// The body of 0x089C6CB0 and 0x089C6DA4, which differ only in which flag byte of the settings object they handle.
static void access_setting_flag_350(Runtime &rt, AllegrexContext &ctx, u32 flag_offset) {
    const u32 destination = argument(ctx, 0);
    const u32 context = argument(ctx, 1);
    const u32 mode = argument(ctx, 2);
    const u32 value_holder = argument(ctx, 3);
    GuestFrame frame(ctx, 0x20u);
    if (mode == 0u) {
        const u32 settings_holder = frame.at(4u);
        const u32 boxed = frame.at(8u);
        call(rt, ctx, 0x089C5850u, {settings_holder, context});
        const u32 settings = word(rt, settings_holder);
        if (settings == 0u) call(rt, ctx, guest::null_object_check, {0x08CA63A0u});
        call(rt, ctx, guest::new_bool_object, {boxed, u8_at(rt, settings + flag_offset)});
        if (destination != boxed) call(rt, ctx, guest::holder_reset, {destination, word(rt, boxed)});
        call(rt, ctx, guest::holder_destroy, {boxed});
        call(rt, ctx, guest::holder_destroy, {settings_holder});
        return;
    }
    if (mode != 1u) {
        give(ctx, 1u);
        return;
    }
    const u32 settings_holder = frame.at(0u);
    call(rt, ctx, 0x089C5850u, {settings_holder, context});
    const u32 settings = word(rt, settings_holder);
    if (settings == 0u) call(rt, ctx, guest::null_object_check, {0x08CA63A0u});
    const u32 value = word(rt, value_holder);
    if (value == 0u) call(rt, ctx, guest::null_object_check, {0x08CA6304u});
    const u32 flag = call_virtual(rt, ctx, value, 0x30u, {value});
    put8(rt, settings + flag_offset, flag);
    call(rt, ctx, guest::holder_destroy, {settings_holder});
}

// Destroys the elements of the {begin, end, capacity end} array at `array`, then frees its storage.
static void release_array_350(Runtime &rt, AllegrexContext &ctx, u32 array, u32 destroy_range, u32 scratch,
                              bool word_elements) {
    call(rt, ctx, destroy_range, {word(rt, array), word(rt, array + 4u), scratch});
    const u32 begin = word(rt, array);
    u32 bytes = word(rt, array + 8u) - begin;
    if (word_elements) bytes &= ~3u;
    give(ctx, begin);
    if (begin != 0u) call(rt, ctx, 0x08A5BC54u, {begin, bytes, 4u});
}

// The part 0x089CB164, 0x089CB2B4 and 0x089CB3F4 share: sets the two vtables, releases the four arrays and runs the
// base destructor. `scratch` is four bytes of the caller's stack, one for each array.
static void destroy_four_arrays_350(Runtime &rt, AllegrexContext &ctx, u32 object, u32 scratch) {
    put(rt, object, 0x08CC9FD8u);
    put(rt, object + 0x38u, 0x08CCA230u);
    give(ctx, 0x08CCA230u);
    release_array_350(rt, ctx, object + 0x150u, 0x08C01F00u, scratch + 3u, false);
    release_array_350(rt, ctx, object + 0x144u, 0x08C01F00u, scratch + 2u, false);
    release_array_350(rt, ctx, object + 0x138u, 0x08BEEA84u, scratch + 1u, true);
    release_array_350(rt, ctx, object + 0x12Cu, 0x08BEEA84u, scratch, true);
    call(rt, ctx, 0x08A0DD40u, {object});
}

} // namespace

// Copy of the object at a1 into the one at a0: base part, two 16-byte vectors, a float, +0xC4 and four flag bytes;
// +0xB0 is zeroed and +0xD0 reset to {0, 0, -1, -1}. A null source stops after the base copy.
void func_089C1B68(Runtime &rt, AllegrexContext &ctx) {
    const u32 object = argument(ctx, 0);
    const u32 source = argument(ctx, 1);
    GuestFrame frame(ctx, 0x30u);
    call(rt, ctx, 0x08A0F560u, {object, source});
    if (source == 0u) {
        give(ctx, source + 0x80u);
        return;
    }
    put(rt, object + 0x78u, 0u);
    for (u32 offset = 0x80u; offset <= 0x90u; offset += 0x10u) {
        const u32 to = object + offset, from = source + offset;
        if (to == from) continue;
        const u32 last = word(rt, from + 0xCu);
        const u32 first = word(rt, from);
        const u32 second = word(rt, from + 4u);
        const u32 third = word(rt, from + 8u);
        put(rt, to + 0xCu, last);
        put(rt, to + 4u, second);
        put(rt, to + 8u, third);
        put(rt, to, first);
    }
    put(rt, object + 0xA0u, word(rt, source + 0xA0u));

    put(rt, object + 0xBCu, 0u);
    put(rt, object + 0xB4u, 0u);
    put(rt, object + 0xB8u, 0u);
    put(rt, object + 0xB0u, 0u);

    const u32 flag_cb = u8_at(rt, source + 0xCBu);
    const u32 field_c4 = word(rt, source + 0xC4u);
    const u32 flag_c8 = u8_at(rt, source + 0xC8u);
    const u32 flag_c9 = u8_at(rt, source + 0xC9u);
    const u32 flag_ca = u8_at(rt, source + 0xCAu);
    put_float(rt, object + 0xC0u, 1.0f);
    put(rt, object + 0xC4u, field_c4);
    put8(rt, object + 0xC8u, flag_c8);
    put8(rt, object + 0xC9u, flag_c9);
    put8(rt, object + 0xCAu, flag_ca);
    put8(rt, object + 0xCBu, flag_cb);

    put_float(rt, object + 0xDCu, -1.0f);
    put(rt, object + 0xD0u, 0u);
    put(rt, object + 0xD4u, 0u);
    put_float(rt, object + 0xD8u, -1.0f);
    give(ctx, flag_c8);
}

// Allocates a 0x2C-byte block, constructs it from a1, a2, f12 and f13, and hands it to the holder at a0.
void func_089C3B74(Runtime &rt, AllegrexContext &ctx) {
    const u32 holder = argument(ctx, 0);
    const u32 first = argument(ctx, 1);
    const u32 second = argument(ctx, 2);
    const float first_float = float_argument(ctx, 0);
    const float second_float = float_argument(ctx, 1);
    GuestFrame frame(ctx, 0x40u);
    const u32 block = call(rt, ctx, 0x08A5BC20u, {0x2Cu, 4u});
    call(rt, ctx, 0x089C3684u, {block, first, second}, {first_float, second_float});
    put(rt, frame.at(0u), block);
    call(rt, ctx, 0x08965854u, {holder, frame.at(0u)});
}

// Script accessor of the settings flag byte at +0x44: mode (a2) 0 boxes it into the holder at a0, mode 1 sets it
// from the value object held at a3. Other modes return 1.
void func_089C6CB0(Runtime &rt, AllegrexContext &ctx) {
    access_setting_flag_350(rt, ctx, 0x44u);
}

// Script accessor of the settings flag byte at +0x45: mode (a2) 0 boxes it into the holder at a0, mode 1 sets it
// from the value object held at a3. Other modes return 1.
void func_089C6DA4(Runtime &rt, AllegrexContext &ctx) {
    access_setting_flag_350(rt, ctx, 0x45u);
}

// Replaces the node at object+0x2C with a new one holding two empty tree headers; the old node, if any, is first
// passed in a 0xC-byte record to 0x08B5C078 with object+0x30.
void func_089C843C(Runtime &rt, AllegrexContext &ctx) {
    const u32 object = argument(ctx, 0);
    GuestFrame frame(ctx, 0x10u);
    if (word(rt, object + 0x2Cu) != 0u) {
        const u32 record = call(rt, ctx, 0x08A5BC20u, {0xCu, 4u});
        give(ctx, record + 8u);
        if (record + 8u != 0u) {
            const u32 old_node = word(rt, object + 0x2Cu);
            put(rt, record + 8u, old_node);
            give(ctx, old_node);
        }
        call(rt, ctx, 0x08B5C078u, {record, object + 0x30u});
    }
    const u32 node = call(rt, ctx, 0x08B62344u, {0x30u});
    const u32 first_header = node + 4u;
    const u32 second_tree = node + 0x18u;
    const u32 second_header = node + 0x1Cu;
    put(rt, node + 0x14u, 0u);
    put(rt, node + 0x10u, first_header);
    put(rt, node + 4u, 0u);
    put(rt, node + 8u, 0u);
    put(rt, node + 0xCu, first_header);
    put(rt, second_tree + 0x10u, second_header);
    put(rt, second_tree + 4u, 0u);
    put(rt, second_tree + 0x14u, 0u);
    put(rt, second_tree + 8u, 0u);
    put(rt, second_tree + 0xCu, second_header);
    put(rt, object + 0x2Cu, node);
}

// Deleting destructor of the object at a0: releases its four arrays and base, then frees its 0x170 bytes.
void func_089CB164(Runtime &rt, AllegrexContext &ctx) {
    const u32 object = argument(ctx, 0);
    GuestFrame frame(ctx, 0x30u);
    destroy_four_arrays_350(rt, ctx, object, frame.at(0u));
    call(rt, ctx, 0x08A5BC54u, {object, 0x170u, 4u});
}

// Destructor of the object at a0: releases its four arrays and its base.
void func_089CB2B4(Runtime &rt, AllegrexContext &ctx) {
    const u32 object = argument(ctx, 0);
    GuestFrame frame(ctx, 0x30u);
    destroy_four_arrays_350(rt, ctx, object, frame.at(0u));
}

// Destructor of the object at a0: releases its four arrays and its base.
void func_089CB3F4(Runtime &rt, AllegrexContext &ctx) {
    const u32 object = argument(ctx, 0);
    GuestFrame frame(ctx, 0x30u);
    destroy_four_arrays_350(rt, ctx, object, frame.at(0u));
}

// Static initialiser / finaliser of the global at 0x08CF4F40: a0 is 1 to construct or 0 to destroy, a1 the
// priority, which must be 0xFFFF.
void func_089CBF78(Runtime &rt, AllegrexContext &ctx) {
    const u32 phase = argument(ctx, 0);
    const u32 priority = argument(ctx, 1);
    give(ctx, 0xFFFFu);
    if (priority != 0xFFFFu) return;
    if (phase == 1u) {
        tail_call(ctx, 0x08B28DCCu, {0x08CF4F40u});
    } else if (phase == 0u) {
        tail_call(ctx, 0x08B28DC4u, {0x08CF4F40u});
    }
}

// Returns what 0x0896EFAC answers for (object, a1, record) if non-zero. Otherwise tries the key at record+0x28;
// if handled, copies object+0x198 to +0x1A8 and returns 1, else 0.
void func_089CD2C8(Runtime &rt, AllegrexContext &ctx) {
    const u32 object = argument(ctx, 0);
    const u32 event = argument(ctx, 1);
    const u32 record = argument(ctx, 2);
    GuestFrame frame(ctx, 0x10u);
    const u32 answer = call(rt, ctx, 0x0896EFACu, {object, event, record});
    if (answer != 0u) {
        give(ctx, answer);
        return;
    }
    const u32 key = word(rt, record + 0x28u);
    u32 handled = call(rt, ctx, 0x089CD228u, {object, key});
    if (handled == 0u) handled = call(rt, ctx, 0x089CC960u, {object, key});
    if (handled == 0u) {
        give(ctx, answer);
        return;
    }
    put(rt, object + 0x1A8u, word(rt, object + 0x198u));
    give(ctx, 1u);
}

// Builds the object at a0 from the resource named by 0x08C8CCC4 and bit 6 of the flags at a1+0x14C; without that
// resource only the vtable is set. Returns the object.
void func_089CD884(Runtime &rt, AllegrexContext &ctx) {
    const u32 object = argument(ctx, 0);
    const u32 source = argument(ctx, 1);
    GuestFrame frame(ctx, 0x20u);
    const u32 name = frame.at(4u);
    call(rt, ctx, 0x08B20920u, {name, 0x08C8CCC4u});
    const u32 resource = call(rt, ctx, 0x08B20968u, {name, bit_field(word(rt, source + 0x14Cu), 6u, 1u)});
    if (resource != 0u) {
        call(rt, ctx, 0x08B85EB8u, {object, resource, frame.at(0u)});
    } else {
        put(rt, object, 0x08D74FDCu);
    }
    give(ctx, object);
}

// Runs 0x089CDFC4 on a0 while holding the mutex at 0x08CF5134, and returns its result.
void func_089CDFF0(Runtime &rt, AllegrexContext &ctx) {
    const u32 object = argument(ctx, 0);
    GuestFrame frame(ctx, 0x10u);
    call(rt, ctx, guest::heap_lock, {0x08CF5134u});
    const u32 result = call(rt, ctx, 0x089CDFC4u, {object});
    call(rt, ctx, guest::heap_unlock, {0x08CF5134u});
    give(ctx, result);
}

} // namespace st_089C1B68
} // namespace gt::game

GT_DECOMP(0x089C1B68u, gt::game::st_089C1B68::func_089C1B68, gt::ReturnKind::Word);
GT_DECOMP(0x089C3B74u, gt::game::st_089C1B68::func_089C3B74, gt::ReturnKind::Word);
GT_DECOMP(0x089C6CB0u, gt::game::st_089C1B68::func_089C6CB0, gt::ReturnKind::Word);
GT_DECOMP(0x089C6DA4u, gt::game::st_089C1B68::func_089C6DA4, gt::ReturnKind::Word);
GT_DECOMP(0x089C843Cu, gt::game::st_089C1B68::func_089C843C, gt::ReturnKind::Word);
GT_DECOMP(0x089CB164u, gt::game::st_089C1B68::func_089CB164, gt::ReturnKind::Word);
GT_DECOMP(0x089CB2B4u, gt::game::st_089C1B68::func_089CB2B4, gt::ReturnKind::Word);
GT_DECOMP(0x089CB3F4u, gt::game::st_089C1B68::func_089CB3F4, gt::ReturnKind::Word);
GT_DECOMP(0x089CBF78u, gt::game::st_089C1B68::func_089CBF78, gt::ReturnKind::Word);
GT_DECOMP(0x089CD2C8u, gt::game::st_089C1B68::func_089CD2C8, gt::ReturnKind::Word);
GT_DECOMP(0x089CD884u, gt::game::st_089C1B68::func_089CD884, gt::ReturnKind::Word);
GT_DECOMP(0x089CDFF0u, gt::game::st_089C1B68::func_089CDFF0, gt::ReturnKind::Word);
