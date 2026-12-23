// Structured rewrites of functions from 08AA17F8 on, in address order (each was a register-style body before; same address, same behaviour).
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

// For kind 1 only: the object in `slot` makes a value through its virtual +0xC, `converter` and 0x08A6D2D4 turn it into
// a smart pointer that is stored in `target`, and the temporaries are released.
static void assign_converted_103(Runtime &rt, AllegrexContext &ctx, u32 converter) {
    const u32 target = argument(ctx, 0);
    const u32 kind = argument(ctx, 1);
    const u32 slot = argument(ctx, 2);
    GuestFrame frame(ctx, 0x20u);
    if (kind != 1u) {
        give(ctx, 1u);
        return;
    }
    const u32 object = word(rt, slot);
    if (object == 0u) call(rt, ctx, guest::null_object_check, {0x08CB2CD4u});
    const u32 source = frame.at(4u);
    call_virtual(rt, ctx, object, 0xCu, {source, object});
    const u32 converted = frame.at(8u);
    call(rt, ctx, converter, {converted, source});
    const u32 result = frame.at(0xCu);
    call(rt, ctx, 0x08A6D2D4u, {result, converted});
    if (target != result) call(rt, ctx, guest::holder_reset, {target, word(rt, result)});
    call(rt, ctx, guest::holder_destroy, {result});
    const u32 converted_data = word(rt, converted);
    give(ctx, 0x08D70000u);  // the upper half of the empty string's address
    release_string_103(rt, ctx, converted_data, frame.at(1u));
    release_string_103(rt, ctx, word(rt, source), frame.at(0u));
}

} // namespace

// For kind 1 (argument 1): the object in the slot (argument 2) makes a string through its virtual +0xC, 0x08B85EB8 derives
// a second one from it, that one is passed to 0x08A5CEB8 with line 0xA3, and both strings are released.
void func_08AA17F8(Runtime &rt, AllegrexContext &ctx) {
    const u32 kind = argument(ctx, 1);
    const u32 slot = argument(ctx, 2);
    GuestFrame frame(ctx, 0x20u);
    if (kind != 1u) {
        give(ctx, 1u);
        return;
    }
    const u32 object = word(rt, slot);
    if (object == 0u) call(rt, ctx, guest::null_object_check, {0x08CB28D0u});
    const u32 source = frame.at(8u);
    call_virtual(rt, ctx, object, 0xCu, {source, object});
    const u32 converted = frame.at(4u);
    call(rt, ctx, 0x08B85EB8u, {converted, word(rt, source), frame.at(2u)});
    call(rt, ctx, 0x08A5CEB8u, {0x08CB2A14u, 0x08CB2A78u, 0xA3u, 0x08C8FBDCu, converted});
    release_string_103(rt, ctx, word(rt, converted), frame.at(1u));
    const u32 source_data = word(rt, source);
    give(ctx, source_data);
    release_string_103(rt, ctx, source_data, frame.at(0u));
}

// Makes a 0x18-byte object (vtable 0x08CB6B88) around the value the holder's object (argument 1) returns from its virtual
// +0x5C, assigns it to the handle in argument 0 and returns that handle.
void func_08AA2178(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    const u32 holder = argument(ctx, 1);
    GuestFrame frame(ctx, 0x30u);
    const u32 source = frame.at(4u);
    const u32 object = word(rt, holder);
    const u32 pointer = frame.at(8u);
    if (object == 0u) call(rt, ctx, guest::null_object_check, {0x08CB2B50u});
    call_virtual(rt, ctx, object, 0x5Cu, {source, object});
    const u32 made = call(rt, ctx, 0x08A5BC20u, {0x18u, 4u});
    call(rt, ctx, 0x08A76ACCu, {made});
    put(rt, made, 0x08CB6B88u);
    call(rt, ctx, 0x08A6972Cu, {made + 0x14u, source});
    put(rt, frame.at(0u), made);
    call(rt, ctx, 0x08A76AB4u, {pointer, frame.at(0u)});
    call(rt, ctx, 0x08A76ABCu, {self, pointer});
    call(rt, ctx, guest::holder_destroy, {pointer});
    call(rt, ctx, 0x08A69D68u, {source});
    give(ctx, self);
}

// Takes what the holder's object (argument 1) returns from its virtual +0x4C, wraps it in a temporary smart pointer,
// assigns it to the handle in argument 0 and returns that handle.
void func_08AA2420(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    const u32 holder = argument(ctx, 1);
    GuestFrame frame(ctx, 0x20u);
    const u32 object = word(rt, holder);
    if (object == 0u) call(rt, ctx, guest::null_object_check, {0x08CB2B50u});
    const u32 value = call_virtual(rt, ctx, object, 0x4Cu, {object});
    const u32 pointer = frame.at(0u);
    call(rt, ctx, 0x08A5FA8Cu, {pointer, value});
    call(rt, ctx, 0x08A76ABCu, {self, pointer});
    call(rt, ctx, guest::holder_destroy, {pointer});
    give(ctx, self);
}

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

// Assigns to the handle in argument 0 a float object holding the smallest result of virtual +0x54 over the `count`
// (argument 1) objects listed at argument 2; FLT_MAX when the list is empty.
void func_08AA3850(Runtime &rt, AllegrexContext &ctx) {
    const u32 target = argument(ctx, 0);
    const s32 count = signed_of(argument(ctx, 1));
    const u32 list = argument(ctx, 2);
    GuestFrame frame(ctx, 0x40u);
    float smallest = float_of(0x7F7FFFFFu);
    if (count > 0) {
        for (s32 index = 0; index != count; ++index) {
            const u32 object = word(rt, list + static_cast<u32>(index) * 4u);
            if (object == 0u) call(rt, ctx, guest::null_object_check, {0x08CB2BB8u});
            const float value = call_float(rt, ctx, word(rt, word(rt, object) + 0x54u), {object});
            if (!(smallest < value)) smallest = value;
        }
    }
    const u32 made = frame.at(0u);
    call(rt, ctx, guest::new_float_object, {made}, {smallest});
    const u32 pointer = word(rt, made);
    if (target != made) call(rt, ctx, guest::holder_reset, {target, pointer});
    call(rt, ctx, guest::holder_destroy, {made});
}

// Assigns to the handle in argument 0 a float object holding the largest result of virtual +0x54 over the `count`
// (argument 1) objects listed at argument 2, starting from the smallest normal float.
void func_08AA3928(Runtime &rt, AllegrexContext &ctx) {
    const u32 target = argument(ctx, 0);
    const s32 count = signed_of(argument(ctx, 1));
    const u32 list = argument(ctx, 2);
    GuestFrame frame(ctx, 0x40u);
    float largest = float_of(0x00800000u);
    if (count > 0) {
        for (s32 index = 0; index != count; ++index) {
            const u32 object = word(rt, list + static_cast<u32>(index) * 4u);
            if (object == 0u) call(rt, ctx, guest::null_object_check, {0x08CB2BB8u});
            const float value = call_float(rt, ctx, word(rt, word(rt, object) + 0x54u), {object});
            if (largest < value) largest = value;
        }
    }
    const u32 made = frame.at(0u);
    call(rt, ctx, guest::new_float_object, {made}, {largest});
    const u32 pointer = word(rt, made);
    if (target != made) call(rt, ctx, guest::holder_reset, {target, pointer});
    call(rt, ctx, guest::holder_destroy, {made});
}

// (target handle, kind, slot): for kind 1, assigns the slot object's value converted by 0x08AA4748 to the target.
void func_08AA4A54(Runtime &rt, AllegrexContext &ctx) {
    assign_converted_103(rt, ctx, 0x08AA4748u);
}

// (target handle, kind, slot): for kind 1, assigns the slot object's value converted by 0x08AA4850 to the target.
void func_08AA4B5C(Runtime &rt, AllegrexContext &ctx) {
    assign_converted_103(rt, ctx, 0x08AA4850u);
}

// Resizes the string vector at self + 0x1C to the count 0x08AA65E4 gives (nothing when it is 0), padding with empty
// strings, then fills each entry with the string 0x08AA6908 builds.
void func_08AA6B80(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    GuestFrame frame(ctx, 0x30u);
    const u32 count = call(rt, ctx, 0x08AA65E4u, {self});
    if (count == 0u) return;
    const u32 strings = self + 0x1Cu;
    const u32 end = word(rt, strings + 4u);
    const u32 begin = word(rt, self + 0x1Cu);
    const u32 size = static_cast<u32>(signed_of(end - begin) >> 2);
    const u32 filler = frame.at(4u);
    put(rt, filler, 0x08D74FD0u + 0xCu);
    if (count < size) {
        call(rt, ctx, 0x08C311E0u, {strings, begin + count * 4u, word(rt, self + 0x20u), begin});
    } else {
        call(rt, ctx, 0x08C30F28u, {strings, word(rt, self + 0x20u), count - size, filler});
    }
    release_string_103(rt, ctx, word(rt, filler), frame.at(1u));
    const u32 text = frame.at(8u);
    u32 index = 0u;
    do {
        const u32 entries = word(rt, self + 0x1Cu);
        call(rt, ctx, 0x08AA6908u, {text, self});
        call(rt, ctx, 0x08B855E0u, {entries + index * 4u, text});
        const u32 text_data = word(rt, text);
        ++index;
        release_string_103(rt, ctx, text_data, frame.at(0u));
    } while (count != index);
}

// (reverse flag, source holder, length or -1 for the object's own, string): grows the string with 0x08B86598 and copies
// `length` bytes of the object's buffer (virtual +0xDC) to the string's tail, backwards when the flag is set.
void func_08AA71CC(Runtime &rt, AllegrexContext &ctx) {
    const u32 reverse = argument(ctx, 0) & 0xFFu;
    const u32 holder = argument(ctx, 1);
    u32 length = argument(ctx, 2);
    const u32 string = argument(ctx, 3);
    GuestFrame frame(ctx, 0x20u);
    const u32 object = word(rt, holder);
    if (object == 0u) return;
    give(ctx, 0xFFFFFFFFu);
    if (length == 0xFFFFFFFFu) length = call_virtual(rt, ctx, object, 0xD8u, {object, object});
    if (length == 0u) return;
    call(rt, ctx, 0x08B86598u, {string, length, 0u});
    u32 data = word(rt, string);
    if (s32_at(rt, data - 4u) >= 0) {
        call(rt, ctx, 0x08B88FF8u, {string});
        data = word(rt, string);
    }
    const u32 size = word(rt, data - 0xCu);
    const u32 source_object = word(rt, holder);
    const u32 tail = data + size - length;
    if (source_object == 0u) call(rt, ctx, guest::null_object_check, {0x08CB2F34u});
    const u32 source = call_virtual(rt, ctx, source_object, 0xDCu, {source_object, 0u});
    u32 index = 0u;
    do {
        const u32 byte = u8_at(rt, source + index);
        const u32 position = reverse != 0u ? length - 1u - index : index;
        put8(rt, tail + position, byte);
        ++index;
    } while (length != index);
    give(ctx, source + length - 1u);
}

// (table, key string): finds the key in the map at table + 0x20 (first through 0x08C315C4, then by lower bound), inserting
// it when missing. A first-lookup hit returns its stamp; otherwise the entry gets the table's stamp (+0x34), returned.
void func_08AA9BEC(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    const u32 key = argument(ctx, 1);
    GuestFrame frame(ctx, 0x50u);
    const u32 map = self + 0x20u;
    const u32 end = self + 0x24u;
    const u32 stamp = word(rt, map + 0x14u);
    const u32 found = call(rt, ctx, 0x08C315C4u, {map, key});
    if (end != found) {
        give(ctx, word(rt, found + 0x14u));
        return;
    }
    const u32 node = call(rt, ctx, 0x08C31F14u, {map, key});
    const u32 copy = frame.at(0xCu);
    if (end != node) {
        const u32 key_data = word(rt, key);
        const u32 key_length = word(rt, key_data - 0xCu);
        put(rt, frame.at(4u), key_length);
        const u32 node_length = word(rt, word(rt, node + 0x10u) - 0xCu);
        put(rt, frame.at(8u), node_length);
        const u32 shorter = node_length < key_length ? frame.at(8u) : frame.at(4u);
        s32 order = signed_of(key_length - node_length);
        const u32 compared = word(rt, shorter);
        const s32 difference = signed_of(call(rt, ctx, guest::memcmp, {key_data, word(rt, node + 0x10u), compared}));
        if (difference != 0) order = difference;
        if (order >= 0) {
            put(rt, node + 0x14u, stamp);
            give(ctx, stamp);
            return;
        }
    }
    call(rt, ctx, 0x08B88F44u, {copy, key});
    put(rt, frame.at(0x10u), 0u);
    const u32 inserted = call(rt, ctx, 0x08C33C44u, {map, node, copy});
    release_string_103(rt, ctx, word(rt, copy), frame.at(0u));
    put(rt, inserted + 0x14u, stamp);
    give(ctx, stamp);
}

} // namespace st_08AA17F8
} // namespace gt::game

GT_DECOMP(0x08AA17F8u, gt::game::st_08AA17F8::func_08AA17F8, gt::ReturnKind::Word);
GT_DECOMP(0x08AA2178u, gt::game::st_08AA17F8::func_08AA2178, gt::ReturnKind::Word);
GT_DECOMP(0x08AA2420u, gt::game::st_08AA17F8::func_08AA2420, gt::ReturnKind::Word);
GT_DECOMP(0x08AA2854u, gt::game::st_08AA17F8::func_08AA2854, gt::ReturnKind::Word);
GT_DECOMP(0x08AA29ECu, gt::game::st_08AA17F8::func_08AA29EC, gt::ReturnKind::Word);
GT_DECOMP(0x08AA3850u, gt::game::st_08AA17F8::func_08AA3850, gt::ReturnKind::Word);
GT_DECOMP(0x08AA3928u, gt::game::st_08AA17F8::func_08AA3928, gt::ReturnKind::Word);
GT_DECOMP(0x08AA4A54u, gt::game::st_08AA17F8::func_08AA4A54, gt::ReturnKind::Word);
GT_DECOMP(0x08AA4B5Cu, gt::game::st_08AA17F8::func_08AA4B5C, gt::ReturnKind::Word);
GT_DECOMP(0x08AA6B80u, gt::game::st_08AA17F8::func_08AA6B80, gt::ReturnKind::Word);
GT_DECOMP(0x08AA71CCu, gt::game::st_08AA17F8::func_08AA71CC, gt::ReturnKind::Word);
GT_DECOMP(0x08AA9BECu, gt::game::st_08AA17F8::func_08AA9BEC, gt::ReturnKind::Word);
