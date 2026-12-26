// Structured rewrites of functions from 08AA17F8 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/functions/08A5.hpp"
#include "gt/functions/08A6.hpp"
#include "gt/functions/08A7.hpp"
#include "gt/functions/08A8.hpp"
#include "gt/functions/08AA.hpp"
#include "gt/functions/08B3.hpp"
#include "gt/functions/08B8.hpp"
#include "gt/functions/08C3.hpp"
#include "gt/game/typed.hpp"
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_08AA17F8 {

using namespace gt::game::structured;

namespace {

// Drops one reference of the string whose characters start at `data` and frees it on the last one; the shared empty
// string is left alone. `scratch` is the stack byte the deallocator is handed.
static void release_string_103(Runtime &rt, AllegrexContext &ctx, u32 data, u32 scratch) {
    const u32 header = data - 0xCu;
    if (header == 0x08D74FD0u) return;
    if (signed_of(call(rt, ctx, 0x08B60804u, {data - 4u, 0xFFFFFFFFu})) <= 0) {
        call(rt, ctx, 0x08B8542Cu, {header, scratch});
    }
}

} // namespace

// Forwards to the virtual +0x58 of the object the holder (argument 0) points at.
void func_08AA2854(Runtime &rt, AllegrexContext &ctx) {
    u32 object, table, method;
    {
        const u32 holder = argument(ctx, 0);
        GuestFrame frame(ctx, 0x10u);
        object = word(rt, holder);
        if (object == 0u) call(rt, ctx, guest::null_object_check, {0x08CB2B50u});
        table = word(rt, object);
        method = word(rt, table + 0x58u);
    }
    give(ctx, table);
    tail_call(ctx, method, {object, method});
}

// Forwards to the virtual +0x40 of the object the holder (argument 0) points at.
void func_08AA29EC(Runtime &rt, AllegrexContext &ctx) {
    u32 object, method;
    {
        const u32 holder = argument(ctx, 0);
        GuestFrame frame(ctx, 0x10u);
        object = word(rt, holder);
        if (object == 0u) call(rt, ctx, guest::null_object_check, {0x08CB2B50u});
        method = word(rt, word(rt, object) + 0x40u);
    }
    give(ctx, method);
    tail_call(ctx, method, {object});
}

} // namespace st_08AA17F8
} // namespace gt::game

namespace gt::game {

using namespace structured;
using namespace st_08AA17F8;

// For kind 1 only: the object in `slot` makes a value through its virtual +0xC, `converter` and 0x08A6D2D4 turn it into
// a smart pointer that is stored in `target`, and the temporaries are released.
static void assign_converted_103(Game &game, u32 target, u32 kind, u32 slot, u32 converter) {
    Frame frame(game, 0x20u);
    if (kind != 1u) {
        return;
    }
    const u32 object = word(game, slot);
    if (object == 0u) gt_core_null_object_check(game);
    const u32 source = frame.at(4u);
    call_virtual(game, object, 0xCu, {source, object});
    const u32 converted = frame.at(8u);
    call_address(game, converter, {converted, source});
    const u32 result = frame.at(0xCu);
    func_08A6D2D4(game, result, converted);
    if (target != result) gt_core_holder_reset(game, target, word(game, result));
    gt_core_holder_destroy(game, result);
    const u32 converted_data = word(game, converted);
      // the upper half of the empty string's address
    release_string_103(game.rt, game.ctx, converted_data, frame.at(1u));
    release_string_103(game.rt, game.ctx, word(game, source), frame.at(0u));
}

// For kind 1 (argument 1): the object in the slot (argument 2) makes a string through its virtual +0xC, 0x08B85EB8 derives
// a second one from it, that one is passed to 0x08A5CEB8 with line 0xA3, and both strings are released.
GT_FUNCTION(0x08AA17F8u, adhoc_init_29CDAC_ErrorAbort, Void, (Game &game, u32, u32 kind, u32 slot)) {
    Frame frame(game, 0x20u);
    if (kind != 1u) {
        return;
    }
    const u32 object = word(game, slot);
    if (object == 0u) gt_core_null_object_check(game);
    const u32 source = frame.at(8u);
    call_virtual(game, object, 0xCu, {source, object});
    const u32 converted = frame.at(4u);
    func_08B85EB8(game, converted, word(game, source), frame.at(2u));
    func_08A5CEB8(game, 0x08CB2A14u, 0x08CB2A78u, 0xA3u, 0x08C8FBDCu, converted);
    release_string_103(game.rt, game.ctx, word(game, converted), frame.at(1u));
    const u32 source_data = word(game, source);
    release_string_103(game.rt, game.ctx, source_data, frame.at(0u));
}

// Makes a 0x18-byte object (vtable 0x08CB6B88) around the value the holder's object (argument 1) returns from its virtual
// +0x5C, assigns it to the handle in argument 0 and returns that handle.
GT_FUNCTION(0x08AA2178u, func_08AA2178, Void, (Game &game, u32 self, u32 holder)) {
    Frame frame(game, 0x30u);
    const u32 source = frame.at(4u);
    const u32 object = word(game, holder);
    const u32 pointer = frame.at(8u);
    if (object == 0u) gt_core_null_object_check(game);
    call_virtual(game, object, 0x5Cu, {source, object});
    const u32 made = func_08A5BC20(game, 0x18u, 4u);
    func_08A76ACC(game, made);
    put(game, made, 0x08CB6B88u);
    func_08A6972C(game, made + 0x14u, source);
    put(game, frame.at(0u), made);
    func_08A76AB4(game, pointer, frame.at(0u));
    func_08A76ABC(game, self, pointer);
    gt_core_holder_destroy(game, pointer);
    func_08A69D68(game, source);
}

// Takes what the holder's object (argument 1) returns from its virtual +0x4C, wraps it in a temporary smart pointer,
// assigns it to the handle in argument 0 and returns that handle.
GT_FUNCTION(0x08AA2420u, func_08AA2420, Void, (Game &game, u32 self, u32 holder)) {
    Frame frame(game, 0x20u);
    const u32 object = word(game, holder);
    if (object == 0u) gt_core_null_object_check(game);
    const u32 value = call_virtual(game, object, 0x4Cu, {object}).v0;
    const u32 pointer = frame.at(0u);
    func_08A5FA8C(game, pointer, value);
    func_08A76ABC(game, self, pointer);
    gt_core_holder_destroy(game, pointer);
}

// Assigns to the handle in argument 0 a float object holding the smallest result of virtual +0x54 over the `count`
// (argument 1) objects listed at argument 2; FLT_MAX when the list is empty.
GT_FUNCTION(0x08AA3850u, Math_min, Word, (Game &game, u32 target, s32 count, u32 list)) {
    Frame frame(game, 0x40u);
    float smallest = float_of(0x7F7FFFFFu);
    if (count > 0) {
        for (s32 index = 0; index != count; ++index) {
            const u32 object = word(game, list + static_cast<u32>(index) * 4u);
            if (object == 0u) gt_core_null_object_check(game);
            const float value = call_pointer(game, word(game, word(game, object) + 0x54u), {object}).f0;
            if (!(smallest < value)) smallest = value;
        }
    }
    const u32 made = frame.at(0u);
    adhoc_new_float_object(game, made, smallest);
    const u32 pointer = word(game, made);
    if (target != made) gt_core_holder_reset(game, target, pointer);
    return gt_core_holder_destroy(game, made);
}

// Assigns to the handle in argument 0 a float object holding the largest result of virtual +0x54 over the `count`
// (argument 1) objects listed at argument 2, starting from the smallest normal float.
GT_FUNCTION(0x08AA3928u, Math_max, Word, (Game &game, u32 target, s32 count, u32 list)) {
    Frame frame(game, 0x40u);
    float largest = float_of(0x00800000u);
    if (count > 0) {
        for (s32 index = 0; index != count; ++index) {
            const u32 object = word(game, list + static_cast<u32>(index) * 4u);
            if (object == 0u) gt_core_null_object_check(game);
            const float value = call_pointer(game, word(game, word(game, object) + 0x54u), {object}).f0;
            if (largest < value) largest = value;
        }
    }
    const u32 made = frame.at(0u);
    adhoc_new_float_object(game, made, largest);
    const u32 pointer = word(game, made);
    if (target != made) gt_core_holder_reset(game, target, pointer);
    return gt_core_holder_destroy(game, made);
}

// (target handle, kind, slot): for kind 1, assigns the slot object's value converted by 0x08AA4748 to the target.
GT_FUNCTION(0x08AA4A54u, adhoc_init_2A0468_GetDirName, Void, (Game &game, u32 target, u32 kind, u32 slot)) {
    assign_converted_103(game, target, kind, slot, 0x08AA4748u);
}

// (target handle, kind, slot): for kind 1, assigns the slot object's value converted by 0x08AA4850 to the target.
GT_FUNCTION(0x08AA4B5Cu, adhoc_init_2A0468_GetBaseName, Void, (Game &game, u32 target, u32 kind, u32 slot)) {
    assign_converted_103(game, target, kind, slot, 0x08AA4850u);
}

// Resizes the string vector at self + 0x1C to the count 0x08AA65E4 gives (nothing when it is 0), padding with empty
// strings, then fills each entry with the string 0x08AA6908 builds.
GT_FUNCTION(0x08AA6B80u, func_08AA6B80, Void, (Game &game, u32 self)) {
    Frame frame(game, 0x30u);
    const u32 count = func_08AA65E4(game, self);
    if (count == 0u) return;
    const u32 strings = self + 0x1Cu;
    const u32 end = word(game, strings + 4u);
    const u32 begin = word(game, self + 0x1Cu);
    const u32 size = static_cast<u32>(signed_of(end - begin) >> 2);
    const u32 filler = frame.at(4u);
    put(game, filler, 0x08D74FD0u + 0xCu);
    if (count < size) {
        func_08C311E0(game, strings, begin + count * 4u, word(game, self + 0x20u));
    } else {
        func_08C30F28(game, strings, word(game, self + 0x20u), count - size, filler);
    }
    release_string_103(game.rt, game.ctx, word(game, filler), frame.at(1u));
    const u32 text = frame.at(8u);
    u32 index = 0u;
    do {
        const u32 entries = word(game, self + 0x1Cu);
        func_08AA6908(game, text, self);
        func_08B855E0(game, entries + index * 4u, text);
        const u32 text_data = word(game, text);
        ++index;
        release_string_103(game.rt, game.ctx, text_data, frame.at(0u));
    } while (count != index);
}

// (reverse flag, source holder, length or -1 for the object's own, string): grows the string with 0x08B86598 and copies
// `length` bytes of the object's buffer (virtual +0xDC) to the string's tail, backwards when the flag is set.
GT_FUNCTION(0x08AA71CCu, func_08AA71CC, Void, (Game &game, u32 a0, u32 holder, u32 length, u32 string)) {
    const u32 reverse = a0 & 0xFFu;
    Frame frame(game, 0x20u);
    const u32 object = word(game, holder);
    if (object == 0u) return;
    if (length == 0xFFFFFFFFu) length = call_virtual(game, object, 0xD8u, {object, object}).v0;
    if (length == 0u) return;
    func_08B86598(game, string, length, 0u);
    u32 data = word(game, string);
    if (s32_at(game, data - 4u) >= 0) {
        func_08B88FF8(game, string);
        data = word(game, string);
    }
    const u32 size = word(game, data - 0xCu);
    const u32 source_object = word(game, holder);
    const u32 tail = data + size - length;
    if (source_object == 0u) gt_core_null_object_check(game);
    const u32 source = call_virtual(game, source_object, 0xDCu, {source_object, 0u}).v0;
    u32 index = 0u;
    do {
        const u32 byte = u8_at(game, source + index);
        const u32 position = reverse != 0u ? length - 1u - index : index;
        put8(game, tail + position, byte);
        ++index;
    } while (length != index);
}

// (table, key string): finds the key in the map at table + 0x20 (first through 0x08C315C4, then by lower bound), inserting
// it when missing. A first-lookup hit returns its stamp; otherwise the entry gets the table's stamp (+0x34), returned.
GT_FUNCTION(0x08AA9BECu, func_08AA9BEC, Word, (Game &game, u32 self, u32 key)) {
    Frame frame(game, 0x50u);
    const u32 map = self + 0x20u;
    const u32 end = self + 0x24u;
    const u32 stamp = word(game, map + 0x14u);
    const u32 found = func_08C315C4(game, map, key);
    if (end != found) {
        return word(game, found + 0x14u);
    }
    const u32 node = func_08C31F14(game, map, key);
    const u32 copy = frame.at(0xCu);
    if (end != node) {
        const u32 key_data = word(game, key);
        const u32 key_length = word(game, key_data - 0xCu);
        put(game, frame.at(4u), key_length);
        const u32 node_length = word(game, word(game, node + 0x10u) - 0xCu);
        put(game, frame.at(8u), node_length);
        const u32 shorter = node_length < key_length ? frame.at(8u) : frame.at(4u);
        s32 order = signed_of(key_length - node_length);
        const u32 compared = word(game, shorter);
        const s32 difference = signed_of(gt_libc_memcmp(game, key_data, word(game, node + 0x10u), compared));
        if (difference != 0) order = difference;
        if (order >= 0) {
            put(game, node + 0x14u, stamp);
            return stamp;
        }
    }
    func_08B88F44(game, copy, key);
    put(game, frame.at(0x10u), 0u);
    const u32 inserted = func_08C33C44(game, map, node, copy);
    release_string_103(game.rt, game.ctx, word(game, copy), frame.at(0u));
    put(game, inserted + 0x14u, stamp);
    return stamp;
}

} // namespace gt::game

GT_DECOMP(0x08AA2854u, gt::game::st_08AA17F8::func_08AA2854, gt::ReturnKind::Word);
GT_DECOMP(0x08AA29ECu, gt::game::st_08AA17F8::func_08AA29EC, gt::ReturnKind::Word);
