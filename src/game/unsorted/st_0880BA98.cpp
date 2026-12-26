// Structured rewrites of functions from 0880BA98 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/functions/0880.hpp"
#include "gt/functions/0881.hpp"
#include "gt/functions/0886.hpp"
#include "gt/functions/0896.hpp"
#include "gt/functions/089A.hpp"
#include "gt/functions/089B.hpp"
#include "gt/functions/08A5.hpp"
#include "gt/functions/08A7.hpp"
#include "gt/functions/08B2.hpp"
#include "gt/functions/08B3.hpp"
#include "gt/functions/08B6.hpp"
#include "gt/functions/08B7.hpp"
#include "gt/functions/08B8.hpp"
#include "gt/game/typed.hpp"
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_0880BA98 {

using namespace gt::game::structured;

namespace {

// The one-time set-up of a static holder: when the guard byte is clear and the guard is acquired, the holder gets its
// vtable and the guard is released. v0 is left as the original leaves it; `refused` is v0 when the guard is not acquired.
static void init_static_holder_301(Runtime &rt, AllegrexContext &ctx, u32 guard, u32 holder, u32 vtable, u32 refused) {
    if (s8_at(rt, guard) != 0) {
        give(ctx, 0x08D70000u);
    } else if (call(rt, ctx, 0x08B6441Cu, {guard}) != 0u) {
        put(rt, holder, vtable);
        give(ctx, vtable);
        call(rt, ctx, 0x08B64494u, {guard});
    } else {
        give(ctx, refused);
    }
}

} // namespace

} // namespace st_0880BA98
} // namespace gt::game

namespace gt::game {

using namespace structured;
using namespace st_0880BA98;

// Under the lock of `self`: passes `value` to 0x0886978C for the member at +0x30.
GT_FUNCTION(0x0880BA98u, func_0880BA98, Void, (Game &game, u32 self, u32 value)) {
    {
        Frame frame(game, 0x10u);
        gt_libc_page_heap_heap_lock(game, self);
        func_0886978C(game, self + 0x30u, value);
    }
    gt_libc_page_heap_heap_unlock(game, self);
}

// Under the lock of `self`: calls 0x08869BB4 on the member at +0x30 with the words at the two slots and the float scale.
GT_FUNCTION(0x0880BAD8u, func_0880BAD8, Void, (Game &game, u32 self, u32 first_slot, u32 second_slot, float scale)) {
    {
        Frame frame(game, 0x20u);
        gt_libc_page_heap_heap_lock(game, self);
        func_08869BB4(game, self + 0x30u, word(game, first_slot), word(game, second_slot), scale);
    }
    gt_libc_page_heap_heap_unlock(game, self);
}

// Under the lock of `self`: calls 0x08869B28 on the member at +0x30 with the words at the two slots and the float angle.
GT_FUNCTION(0x0880BB94u, func_0880BB94, Void, (Game &game, u32 self, u32 first_slot, u32 second_slot, float angle)) {
    {
        Frame frame(game, 0x20u);
        gt_libc_page_heap_heap_lock(game, self);
        func_08869B28(game, self + 0x30u, word(game, first_slot), word(game, second_slot), angle);
    }
    gt_libc_page_heap_heap_unlock(game, self);
}

// Binds `self` to `source`: sets up the members at +0x28 and +0x30, records the source at +0x204 and resets +0x200.
GT_FUNCTION(0x0880BFC8u, func_0880BFC8, Word, (Game &game, u32 self, u32 source)) {
    {
        Frame frame(game, 0x10u);
        func_08B28DCC(game, self);
        const u32 value = func_089BD4DC(game, source);
        func_0880BEC4(game, self + 0x28u, value);
        func_08869988(game, self + 0x30u);
        put(game, self + 0x204u, source);
        put(game, self + 0x200u, 0u);
    }
    return func_08A76AA0(game, self + 0x208u);
}

// Looks up `text` (a leading '/' skipped) from the object at self+4, copies the found data to `out`, at most `limit`
// bytes when `limit` is not negative, and returns the number of bytes copied.
GT_FUNCTION(0x0880D054u, func_0880D054, Word, (Game &game, u32 self, u32 text, u32 out, u32 limit)) {
    Frame frame(game, 0x30u);
    const u32 skip = s8_at(game, text) == '/' ? 1u : 0u;
    const u32 base = word(game, self + 4u);
    func_08B85EB8(game, frame.at(4u), text + skip, frame.at(1u));
    const u32 data = func_089A3348(game, base, frame.at(4u), frame.at(2u), frame.at(8u));

    // Releases the temporary string: its header is 0xC below the characters, the use count 4 below; the empty one is static.
    const u32 characters = word(game, frame.at(4u));
    const u32 header = characters - 0xCu;
    if (header != 0x08D74FD0u) {
        const s32 uses = signed_of(func_08B60804(game, characters - 4u, 0xFFFFFFFFu));
        if (uses <= 0) func_08B8542C(game, header);
    }

    u32 size = word(game, frame.at(8u));
    if (signed_of(limit) >= 0 && limit < size) {
        size = limit;
        put(game, frame.at(8u), size);
    }
    gt_libc_memcpy(game, out, data, size);
    if (u8_at(game, frame.at(2u)) != 0u) gt_libc_free(game, data);
    return word(game, frame.at(8u));
}

// When `count` is positive: gets a temporary owner handle from 0x0880F0C0, asks the object at *slot (virtual +0x3C) for a
// value, stores it at +0x290 of the owner's member at +0xE8 and destroys the handle.
GT_FUNCTION(0x0880F1F4u, func_0880F1F4, Void, (Game &game, u32, u32 first, s32 count, u32 slot)) {
    Frame frame(game, 0x20u);
    if (count <= 0) return;
    func_0880F0C0(game, frame.at(0u), first);
    const u32 owner = word(game, frame.at(0u));
    if (owner == 0u) gt_core_null_object_check(game);
    const u32 object = word(game, slot);
    const u32 target = word(game, owner + 0xE8u);
    if (object == 0u) gt_core_null_object_check(game);
    const u32 result = call_virtual(game, object, 0x3Cu, {object}).v0;
    put(game, target + 0x290u, result);
    gt_core_holder_destroy(game, frame.at(0u));
}

// Destructor step of a node: restores its two vtables, destroys the object held at +0xE8/+0xEC and goes on in 0x0896BC0C.
GT_FUNCTION(0x0880F5C8u, func_0880F5C8, Word, (Game &game, u32 self)) {
    {
        Frame frame(game, 0x10u);
        put(game, self, 0x08CB97A8u);
        put(game, self + 0x38u, 0x08CB99E0u);
        const u32 holder = word(game, self + 0xECu);
        if (holder != 0u) {
            call_virtual(game, holder, 0u, {holder, word(game, self + 0xE8u)});
            put(game, self + 0xECu, 0u);
            put(game, self + 0xE8u, 0u);
        }
    }
    return func_0896BC0C(game, self);
}

// Constructor of the node at `self`: sets its vtables, creates and initialises its 0x2E0-byte state (+0xE8) and points
// +0xEC at the static holder of that state.
GT_FUNCTION(0x0880FCD8u, func_0880FCD8, Void, (Game &game, u32 self)) {
    Frame frame(game, 0x10u);
    func_0896BDF8(game, self);
    put(game, self, 0x08CB97A8u);
    put(game, self + 0x38u, 0x08CB99E0u);
    const u32 state = static_cast<u32>(func_08B62344(game, 0x2E0u));
    put(game, state, 0u);
    put(game, state + 4u, 0u);
    put8(game, state + 8u, 0u);
    put8(game, state + 9u, 0u);
    put(game, state + 0x10u, 0u);
    put(game, state + 0x238u, 0u);
    put(game, state + 0x234u, 0u);
    put(game, state + 0x230u, 0u);
    put(game, state + 0x244u, 0u);
    put(game, state + 0x240u, 0u);
    put(game, state + 0x26Cu, 0xFFFFFFFFu);
    put(game, state + 0x290u, 0x005B8D7Fu);
    put16(game, state + 0x2CAu, 4u);
    put_float(game, state + 0x2D4u, 1.0f);
    put(game, state + 0x23Cu, 0u);
    put(game, state + 0x270u, 0u);
    put(game, state + 0x274u, 0u);
    put(game, state + 0x278u, 0u);
    put(game, state + 0x294u, 0u);
    put16(game, state + 0x2C8u, 0u);
    func_08A76AA0(game, state + 0x2D8u);
    put(game, self + 0xE8u, state);
    init_static_holder_301(game.rt, game.ctx, 0x08D75108u, 0x08D75110u, 0x08CBCFE8u, 0u);
    put(game, self + 0xECu, 0x08D75110u);
}

// Packs the arguments (registers and four stack words) into a 0x20-byte record and hands it to 0x08818168.
GT_FUNCTION(0x08818210u, func_08818210, Void, (Game &game, u32 self, u32 first, u32 second, u32, u32 flag, u32 extra, u32 last)) {
    Frame frame(game, 0xB0u);
    const u32 record = frame.at(0u);
    put8(game, record + 4u, 3u);
    const u32 stack_kind = word(game, frame.at(0xB0u));
    const u32 stack_value = u8_at(game, frame.at(0xB4u));
    const u32 stack_flag = u8_at(game, frame.at(0xB8u));
    put8(game, record + 5u, stack_kind);
    const u32 stack_word = word(game, frame.at(0xBCu));
    put(game, record, first);
    put(game, record + 8u, stack_value);
    put8(game, record + 0xCu, stack_flag);
    put(game, record + 0x10u, second);
    put8(game, record + 0x14u, flag);
    put(game, record + 0x18u, last);
    put(game, record + 0x1Cu, stack_word);
    func_08818168(game, self, record);
}

// When `count` is at least 4: looks up a node for `key`, gets the values of the four objects listed at `parts` (the third
// is optional) and passes them all with the node's record to 0x08818264.
GT_FUNCTION(0x0881829Cu, MCalendar_putRunLicenseEvent, Void, (Game &game, u32, u32 key, s32 count, u32 parts)) {
    Frame frame(game, 0x30u);
    if (count < 4) return;
    func_08817FCC(game, frame.at(0u), key);
    const u32 node = word(game, frame.at(0u));
    if (node == 0u) gt_core_null_object_check(game);
    const u32 record = func_08817A54(game, node);
    gt_core_holder_destroy(game, frame.at(0u));

    const u32 first_part = word(game, parts);
    if (first_part == 0u) gt_core_null_object_check(game);
    const u32 first = call_virtual(game, first_part, 0x44u, {first_part}).v0;

    const u32 second_part = word(game, parts + 4u);
    if (second_part == 0u) gt_core_null_object_check(game);
    const u32 second = call_virtual(game, second_part, 0x44u, {second_part}).v0;

    const u32 optional_part = word(game, parts + 8u);
    u32 optional = 0u;
    if (optional_part != 0u) optional = call_virtual(game, optional_part, 0x44u, {optional_part}).v0;

    const u32 last_part = word(game, parts + 0xCu);
    if (last_part == 0u) gt_core_null_object_check(game);
    const u32 last = call_virtual(game, last_part, 0x3Cu, {last_part}).v0;

    func_08818264(game, record, word(game, record), first, second, optional, last);
}

} // namespace gt::game
