// Structured rewrites of functions from 089C1B68 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/functions/0896.hpp"
#include "gt/functions/089C.hpp"
#include "gt/functions/08A0.hpp"
#include "gt/functions/08A5.hpp"
#include "gt/functions/08A9.hpp"
#include "gt/functions/08B2.hpp"
#include "gt/functions/08B3.hpp"
#include "gt/functions/08B5.hpp"
#include "gt/functions/08B6.hpp"
#include "gt/functions/08B8.hpp"
#include "gt/game/typed.hpp"
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_089C1B68 {

using namespace gt::game::structured;

namespace {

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

} // namespace st_089C1B68
} // namespace gt::game

namespace gt::game {

using namespace structured;
using namespace st_089C1B68;

// The body of 0x089C6CB0 and 0x089C6DA4, which differ only in which flag byte of the settings object they handle.
static u32 access_setting_flag_350(Game &game, u32 destination, u32 context, u32 mode, u32 value_holder, u32 flag_offset) {
    Frame frame(game, 0x20u);
    if (mode == 0u) {
        const u32 settings_holder = frame.at(4u);
        const u32 boxed = frame.at(8u);
        func_089C5850(game, settings_holder, context);
        const u32 settings = word(game, settings_holder);
        if (settings == 0u) gt_core_null_object_check(game);
        adhoc_new_bool_object(game, boxed, u8_at(game, settings + flag_offset));
        if (destination != boxed) gt_core_holder_reset(game, destination, word(game, boxed));
        gt_core_holder_destroy(game, boxed);
        return gt_core_holder_destroy(game, settings_holder);
    }
    if (mode != 1u) {
        return 1u;
    }
    const u32 settings_holder = frame.at(0u);
    func_089C5850(game, settings_holder, context);
    const u32 settings = word(game, settings_holder);
    if (settings == 0u) gt_core_null_object_check(game);
    const u32 value = word(game, value_holder);
    if (value == 0u) gt_core_null_object_check(game);
    const u32 flag = call_virtual(game, value, 0x30u, {value}).v0;
    put8(game, settings + flag_offset, flag);
    return gt_core_holder_destroy(game, settings_holder);
}

// Copy of the object at a1 into the one at a0: base part, two 16-byte vectors, a float, +0xC4 and four flag bytes;
// +0xB0 is zeroed and +0xD0 reset to {0, 0, -1, -1}. A null source stops after the base copy.
GT_FUNCTION(0x089C1B68u, func_089C1B68, Word, (Game &game, u32 object, u32 source)) {
    Frame frame(game, 0x30u);
    func_08A0F560(game, object, source);
    if (source == 0u) {
        return source + 0x80u;
    }
    put(game, object + 0x78u, 0u);
    for (u32 offset = 0x80u; offset <= 0x90u; offset += 0x10u) {
        const u32 to = object + offset, from = source + offset;
        if (to == from) continue;
        const u32 last = word(game, from + 0xCu);
        const u32 first = word(game, from);
        const u32 second = word(game, from + 4u);
        const u32 third = word(game, from + 8u);
        put(game, to + 0xCu, last);
        put(game, to + 4u, second);
        put(game, to + 8u, third);
        put(game, to, first);
    }
    put(game, object + 0xA0u, word(game, source + 0xA0u));

    put(game, object + 0xBCu, 0u);
    put(game, object + 0xB4u, 0u);
    put(game, object + 0xB8u, 0u);
    put(game, object + 0xB0u, 0u);

    const u32 flag_cb = u8_at(game, source + 0xCBu);
    const u32 field_c4 = word(game, source + 0xC4u);
    const u32 flag_c8 = u8_at(game, source + 0xC8u);
    const u32 flag_c9 = u8_at(game, source + 0xC9u);
    const u32 flag_ca = u8_at(game, source + 0xCAu);
    put_float(game, object + 0xC0u, 1.0f);
    put(game, object + 0xC4u, field_c4);
    put8(game, object + 0xC8u, flag_c8);
    put8(game, object + 0xC9u, flag_c9);
    put8(game, object + 0xCAu, flag_ca);
    put8(game, object + 0xCBu, flag_cb);

    put_float(game, object + 0xDCu, -1.0f);
    put(game, object + 0xD0u, 0u);
    put(game, object + 0xD4u, 0u);
    put_float(game, object + 0xD8u, -1.0f);
    return flag_c8;
}

// Allocates a 0x2C-byte block, constructs it from a1, a2, f12 and f13, and hands it to the holder at a0.
GT_FUNCTION(0x089C3B74u, func_089C3B74, Word, (Game &game, u32 holder, u32 first, u32 second, float first_float, float second_float)) {
    Frame frame(game, 0x40u);
    const u32 block = func_08A5BC20(game, 0x2Cu, 4u);
    func_089C3684(game, block, first, second, first_float, second_float);
    put(game, frame.at(0u), block);
    return func_08965854(game, holder, frame.at(0u));
}

// Script accessor of the settings flag byte at +0x44: mode (a2) 0 boxes it into the holder at a0, mode 1 sets it
// from the value object held at a3. Other modes return 1.
GT_FUNCTION(0x089C6CB0u, func_089C6CB0, Word, (Game &game, u32 destination, u32 context, u32 mode, u32 value_holder)) {
    return access_setting_flag_350(game, destination, context, mode, value_holder, 0x44u);
}

// Script accessor of the settings flag byte at +0x45: mode (a2) 0 boxes it into the holder at a0, mode 1 sets it
// from the value object held at a3. Other modes return 1.
GT_FUNCTION(0x089C6DA4u, func_089C6DA4, Word, (Game &game, u32 destination, u32 context, u32 mode, u32 value_holder)) {
    return access_setting_flag_350(game, destination, context, mode, value_holder, 0x45u);
}

// Replaces the node at object+0x2C with a new one holding two empty tree headers; the old node, if any, is first
// passed in a 0xC-byte record to 0x08B5C078 with object+0x30.
GT_FUNCTION(0x089C843Cu, func_089C843C, Void, (Game &game, u32 object)) {
    Frame frame(game, 0x10u);
    if (word(game, object + 0x2Cu) != 0u) {
        const u32 record = func_08A5BC20(game, 0xCu, 4u);
        if (record + 8u != 0u) {
            const u32 old_node = word(game, object + 0x2Cu);
            put(game, record + 8u, old_node);
        }
        func_08B5C078(game, record, object + 0x30u);
    }
    const u32 node = static_cast<u32>(func_08B62344(game, 0x30u));
    const u32 first_header = node + 4u;
    const u32 second_tree = node + 0x18u;
    const u32 second_header = node + 0x1Cu;
    put(game, node + 0x14u, 0u);
    put(game, node + 0x10u, first_header);
    put(game, node + 4u, 0u);
    put(game, node + 8u, 0u);
    put(game, node + 0xCu, first_header);
    put(game, second_tree + 0x10u, second_header);
    put(game, second_tree + 4u, 0u);
    put(game, second_tree + 0x14u, 0u);
    put(game, second_tree + 8u, 0u);
    put(game, second_tree + 0xCu, second_header);
    put(game, object + 0x2Cu, node);
}

// Deleting destructor of the object at a0: releases its four arrays and base, then frees its 0x170 bytes.
GT_FUNCTION(0x089CB164u, func_089CB164, Void, (Game &game, u32 object)) {
    Frame frame(game, 0x30u);
    destroy_four_arrays_350(game.rt, game.ctx, object, frame.at(0u));
    func_08A5BC54(game, object);
}

// Static initialiser / finaliser of the global at 0x08CF4F40: a0 is 1 to construct or 0 to destroy, a1 the
// priority, which must be 0xFFFF.
GT_FUNCTION(0x089CBF78u, func_089CBF78, Word, (Game &game, u32 phase, u32 priority)) {
    if (priority != 0xFFFFu) return 0xFFFFu;
    if (phase == 1u) {
        return func_08B28DCC(game, 0x08CF4F40u);
    } else if (phase == 0u) {
        return func_08B28DC4(game, 0x08CF4F40u);
    }
    return 0xFFFFu;
}

// Returns what 0x0896EFAC answers for (object, a1, record) if non-zero. Otherwise tries the key at record+0x28;
// if handled, copies object+0x198 to +0x1A8 and returns 1, else 0.
GT_FUNCTION(0x089CD2C8u, func_089CD2C8, Word, (Game &game, u32 object, u32 event, u32 record)) {
    Frame frame(game, 0x10u);
    const u32 answer = func_0896EFAC(game, object, event, record);
    if (answer != 0u) {
        return answer;
    }
    const u32 key = word(game, record + 0x28u);
    u32 handled = func_089CD228(game, object, key);
    if (handled == 0u) handled = func_089CC960(game, object, key);
    if (handled == 0u) {
        return answer;
    }
    put(game, object + 0x1A8u, word(game, object + 0x198u));
    return 1u;
}

// Builds the object at a0 from the resource named by 0x08C8CCC4 and bit 6 of the flags at a1+0x14C; without that
// resource only the vtable is set. Returns the object.
GT_FUNCTION(0x089CD884u, func_089CD884, Void, (Game &game, u32 object, u32 source)) {
    Frame frame(game, 0x20u);
    const u32 name = frame.at(4u);
    func_08B20920(game, name, 0x08C8CCC4u);
    const u32 resource = func_08B20968(game, name, bit_field(word(game, source + 0x14Cu), 6u, 1u));
    if (resource != 0u) {
        func_08B85EB8(game, object, resource, frame.at(0u));
    } else {
        put(game, object, 0x08D74FDCu);
    }
}

// Runs 0x089CDFC4 on a0 while holding the mutex at 0x08CF5134, and returns its result.
GT_FUNCTION(0x089CDFF0u, func_089CDFF0, Word, (Game &game, u32 object)) {
    Frame frame(game, 0x10u);
    gt_libc_page_heap_heap_lock(game, 0x08CF5134u);
    const u32 result = func_089CDFC4(game, object);
    gt_libc_page_heap_heap_unlock(game, 0x08CF5134u);
    return result;
}

} // namespace gt::game

GT_DECOMP(0x089CB2B4u, gt::game::st_089C1B68::func_089CB2B4, gt::ReturnKind::Word);
GT_DECOMP(0x089CB3F4u, gt::game::st_089C1B68::func_089CB3F4, gt::ReturnKind::Word);
