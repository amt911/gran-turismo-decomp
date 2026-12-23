// Structured rewrites of functions from 089A76A4 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_089A76A4 {

using namespace gt::game::structured;

namespace {

// The holder that 0x089AB370 puts at `holder` (with the function's own second argument) and the object in it.
static u32 fetch_object_066(Runtime &rt, AllegrexContext &ctx, u32 holder) {
    call(rt, ctx, 0x089AB370u, {holder, argument(ctx, 1)});
    const u32 object = word(rt, holder);
    if (object == 0u) call(rt, ctx, guest::null_object_check, {0x08CA50C4u});
    return object;
}

// Stores the new value held at `result` in `slot`, then destroys the two temporary holders.
static void return_value_066(Runtime &rt, AllegrexContext &ctx, u32 slot, u32 result, u32 holder) {
    if (slot != result) call(rt, ctx, guest::holder_reset, {slot, word(rt, result)});
    call(rt, ctx, guest::holder_destroy, {result});
    call(rt, ctx, guest::holder_destroy, {holder});
}

// Virtual +0x1B8 and +0x19C on the object in `holder`, if there is one.
static void notify_held_066(Runtime &rt, AllegrexContext &ctx, u32 holder) {
    const u32 first = word(rt, holder);
    if (first == 0u) return;
    call_virtual(rt, ctx, first, 0x1B8u, {first});
    const u32 target = word(rt, holder);
    if (target == 0u) call(rt, ctx, guest::null_object_check, {0x08CA4FA4u});
    call_virtual(rt, ctx, target, 0x19Cu, {target});
}

// Calls virtual +0xCC of the word at object + `member_offset` with two argument handles made from `value` and `object`.
// `stack` is the caller's 0x20 bytes of locals.
static void send_event_066(Runtime &rt, AllegrexContext &ctx, u32 stack, u32 object, u32 value, u32 member_offset) {
    const u32 object_source = stack, object_handle = stack + 0x4u;
    const u32 value_source = stack + 0x8u, value_handle = stack + 0xCu;
    const u32 result = stack + 0x14u, arguments = stack + 0x18u, arguments_end = stack + 0x20u;
    call(rt, ctx, 0x08A76AA0u, {result});
    for (u32 slot = arguments; slot != arguments_end; slot += 4u) call(rt, ctx, 0x08A76AA0u, {slot});

    put(rt, value_source, value);
    call(rt, ctx, 0x08A76AACu, {value_handle, value_source});
    call(rt, ctx, guest::holder_reset, {arguments, word(rt, value_handle)});
    call(rt, ctx, guest::holder_destroy, {value_handle});

    put(rt, object_source, object);
    call(rt, ctx, 0x08A76AACu, {object_handle, object_source});
    call(rt, ctx, guest::holder_reset, {arguments + 4u, word(rt, object_handle)});
    call(rt, ctx, guest::holder_destroy, {object_handle});

    const u32 member = word(rt, object + member_offset);
    if (member == 0u) call(rt, ctx, guest::null_object_check, {0x08CA4F34u});
    call_virtual(rt, ctx, member, 0xCCu, {member, result, 2u, arguments});

    for (u32 slot = arguments_end; slot != arguments;) {
        slot -= 4u;
        call(rt, ctx, guest::holder_destroy, {slot});
    }
    call(rt, ctx, guest::holder_destroy, {result});
}

} // namespace

// Sets up `object`: runs its virtual +0x108 on a temporary string, stores a new weak handle at +0x38 and registers
// its handlers and constant pairs.
void func_089A76A4(Runtime &rt, AllegrexContext &ctx) {
    const u32 object = argument(ctx, 0);
    GuestFrame frame(ctx, 0x80u);
    const u32 allocator = frame.at(0u);
    const u32 string = frame.at(4u);

    const u32 method = word(rt, word(rt, object) + 0x108u);
    call(rt, ctx, 0x08B85EB8u, {string, 0x08CA4F8Cu, frame.at(1u)});
    call_pointer(rt, ctx, method, {object, string});

    // Drop the string: the shared empty one is never released.
    const u32 text = word(rt, string);
    const u32 header = text - 0xCu;
    if (header != 0x08D74FD0u) {
        const s32 uses = signed_of(call(rt, ctx, 0x08B60804u, {text - 4u, 0xFFFFFFFFu}));
        if (uses <= 0) call(rt, ctx, 0x08B8542Cu, {header, allocator});
    }

    const u32 handle = call(rt, ctx, 0x08A76A94u);
    if (handle != 0u) call(rt, ctx, guest::object_retain_weak, {handle});
    const u32 previous = word(rt, object + 0x38u);
    if (previous != 0u) call(rt, ctx, guest::object_release_weak, {previous});
    put(rt, object + 0x38u, handle);

    call(rt, ctx, 0x08B8850Cu, {object, 0x08CF6F14u, 0x089A79F4u});
    call(rt, ctx, 0x08B8A004u, {object, 0x08CF6F24u, 0x089A6E24u});
    call(rt, ctx, 0x08B87108u, {object, 0x08CA4F9Cu, 0x089A7C00u});
    call(rt, ctx, 0x08B87108u, {object, 0x08CA4FACu, 0x089A8144u});
    call(rt, ctx, 0x08B87108u, {object, 0x08CA4FF0u, 0x089A7EFCu});
    call(rt, ctx, 0x08B87108u, {object, 0x08CA4FF8u, 0x089A7E7Cu});
    call(rt, ctx, 0x08B87108u, {object, 0x08CA5000u, 0x089A6964u});

    // Six named ranges, each given as two 8-byte constants copied to the stack.
    const u32 names[] = {0x08CA5008u, 0x08CA5014u, 0x08CA501Cu, 0x08CA5030u, 0x08CA5040u, 0x08CA5054u};
    for (u32 i = 0u; i < 6u; ++i) {
        const u32 high_source = 0x08C8C744u - i * 0x10u, low_source = high_source - 8u;
        const u32 high_copy = frame.at(0x68u - i * 0x10u), low_copy = frame.at(0x60u - i * 0x10u);
        const u32 high_first = word(rt, high_source), high_second = word(rt, high_source + 4u);
        const u32 low_first = word(rt, low_source), low_second = word(rt, low_source + 4u);
        put(rt, high_copy, high_first);
        put(rt, high_copy + 4u, high_second);
        put(rt, low_copy, low_first);
        put(rt, low_copy + 4u, low_second);
        const u32 add_range = i < 2u ? 0x08BF81FCu : 0x08BF8080u;
        call(rt, ctx, add_range, {object, names[i], high_copy, low_copy});
    }

    const u32 first = word(rt, 0x08C8C6E4u), second = word(rt, 0x08C8C6E4u + 4u);
    put(rt, frame.at(0x8u), first);
    put(rt, frame.at(0xCu), second);
    call(rt, ctx, 0x08BF7F14u, {object, 0x08CA5064u, frame.at(0x8u), 0u});
}

// If 0x089A717C(object, value) and 0x089A6EA4(object) accept, notifies the handle from 0x089A6FCC and sends `value`
// to the member at +0x28, then sets state 0.
void func_089A7A38(Runtime &rt, AllegrexContext &ctx) {
    const u32 object = argument(ctx, 0);
    const u32 value = argument(ctx, 1);
    GuestFrame frame(ctx, 0x40u);
    if (call(rt, ctx, 0x089A717Cu, {object, value}) == 0u) return;
    if (call(rt, ctx, 0x089A6EA4u, {object}) == 0u) return;
    const u32 holder = frame.at(0x10u);
    call(rt, ctx, 0x089A6FCCu, {holder, object});
    notify_held_066(rt, ctx, holder);
    if (word(rt, object + 0x28u) != 0u) send_event_066(rt, ctx, frame.at(0u), object, value, 0x28u);
    call(rt, ctx, 0x089A6EF0u, {object, 0u});
    call(rt, ctx, 0x089A6F84u, {object, 0u});
    call(rt, ctx, guest::holder_destroy, {holder});
}

// If 0x089A717C(object, value) accepts and 0x089A6EA4(object) is not 2, notifies the handle from 0x089A7024 and sends
// `value` to the member at +0x30, then sets state 2.
void func_089A7F7C(Runtime &rt, AllegrexContext &ctx) {
    const u32 object = argument(ctx, 0);
    const u32 value = argument(ctx, 1);
    GuestFrame frame(ctx, 0x40u);
    if (call(rt, ctx, 0x089A717Cu, {object, value}) == 0u) return;
    if (call(rt, ctx, 0x089A6EA4u, {object}) == 2u) return;
    const u32 holder = frame.at(0x10u);
    call(rt, ctx, 0x089A7024u, {holder, object});
    notify_held_066(rt, ctx, holder);
    if (word(rt, object + 0x30u) != 0u) send_event_066(rt, ctx, frame.at(0u), object, value, 0x30u);
    call(rt, ctx, 0x089A6EF0u, {object, 2u});
    call(rt, ctx, 0x089A6F84u, {object, 0u});
    call(rt, ctx, guest::holder_destroy, {holder});
}

// Builds `count` temporary 8-byte entries from `source` (with `values`), passes them to the object's virtual +0x10C
// and frees them.
void func_089A90B4(Runtime &rt, AllegrexContext &ctx) {
    const u32 object = argument(ctx, 0);
    const u32 source = argument(ctx, 1);
    const u32 count = argument(ctx, 2);
    const u32 values = argument(ctx, 3);
    u32 entries = 0u;
    {
        GuestFrame frame(ctx, 0x20u);
        entries = call(rt, ctx, 0x08B6461Cu, {count * 8u});
        if (signed_of(count) > 0) {
            for (u32 index = 0u; index != count; ++index) {
                call(rt, ctx, 0x08B4AC54u, {entries + index * 8u, source + index * 8u, values});
            }
        }
        call_virtual(rt, ctx, object, 0x10Cu, {object, word(rt, 0x08C8CC10u), count, entries, 0u, 0u});
    }
    if (entries != 0u) tail_call(ctx, 0x08B61FC0u, {entries});
}

// Pushes a clip box (x, y, w, h floats) on the object's stack (top index +0x5C, boxes +0x58), intersected with the
// previous one, and applies it through virtual +0x144 when it is not empty.
void func_089AD2F8(Runtime &rt, AllegrexContext &ctx) {
    const u32 object = argument(ctx, 0);
    const u32 box = argument(ctx, 1);
    GuestFrame frame(ctx, 0x20u);
    if (call(rt, ctx, 0x089A8EA8u, {object, box}) == 0u) return;
    u32 top_index = word(rt, object + 0x5Cu) + 1u;
    put(rt, object + 0x5Cu, top_index);
    u32 boxes = 0u;
    if (signed_of(top_index) > 0) {
        boxes = word(rt, object + 0x58u);
        const u32 entry = boxes + top_index * 16u;
        const u32 previous = entry - 16u;
        const float x = float_at(rt, box);
        const float previous_x = float_at(rt, previous);
        const float left = previous_x < x ? x : previous_x;
        const float y = float_at(rt, box + 4u);
        const float previous_y = float_at(rt, previous + 4u);
        const float top = previous_y < y ? y : previous_y;
        const float previous_right = previous_x + float_at(rt, previous + 8u);
        const float box_right = x + float_at(rt, box + 8u);
        const float right = previous_right < box_right ? previous_right : box_right;
        const float previous_bottom = previous_y + float_at(rt, previous + 0xCu);
        const float box_bottom = y + float_at(rt, box + 0xCu);
        const float bottom = previous_bottom < box_bottom ? previous_bottom : box_bottom;
        float width = right - left;
        float height = bottom - top;
        if (width <= 0.0f || height <= 0.0f) {
            width = 0.0f;
            height = 0.0f;
        }
        put_float(rt, entry + 0xCu, height);
        put_float(rt, entry, left);
        put_float(rt, entry + 4u, top);
        put_float(rt, entry + 8u, width);
        top_index = word(rt, object + 0x5Cu);
        boxes = word(rt, object + 0x58u);
    } else {
        const u32 entry = word(rt, object + 0x58u) + top_index * 16u;
        if (entry != box) {
            const u32 height = word(rt, box + 0xCu);
            const u32 x = word(rt, box);
            const u32 y = word(rt, box + 4u);
            const u32 width = word(rt, box + 8u);
            put(rt, entry + 0xCu, height);
            put(rt, entry, x);
            put(rt, entry + 4u, y);
            put(rt, entry + 8u, width);
        }
        call_virtual(rt, ctx, object, 0x13Cu, {object});
        top_index = word(rt, object + 0x5Cu);
        boxes = word(rt, object + 0x58u);
    }
    const u32 current = boxes + top_index * 16u;
    give(ctx, top_index * 16u);
    if (!(0.0f < float_at(rt, current + 8u))) return;
    if (!(0.0f < float_at(rt, current + 0xCu))) return;
    call_virtual(rt, ctx, object, 0x144u, {object, current});
}

// Script property accessor for the flag byte at +0x200: mode 0 returns it in `slot` as an integer object, mode > 0
// sets it from the first item's virtual +0x3C.
void func_089ADB38(Runtime &rt, AllegrexContext &ctx) {
    const u32 slot = argument(ctx, 0);
    const s32 mode = signed_of(argument(ctx, 2));
    const u32 items = argument(ctx, 3);
    GuestFrame frame(ctx, 0x20u);
    const u32 result = frame.at(0u);
    const u32 holder = frame.at(4u);
    if (mode == 0) {
        const u32 object = fetch_object_066(rt, ctx, holder);
        const u32 info = word(rt, object + 0x14u);
        const u32 flag = u8_at(rt, info + 0x200u) != 0u ? 1u : 0u;
        call(rt, ctx, guest::new_integer_object, {result, flag});
        return_value_066(rt, ctx, slot, result, holder);
    } else if (mode > 0) {
        const u32 object = fetch_object_066(rt, ctx, holder);
        const u32 item = word(rt, items);
        const u32 info = word(rt, object + 0x14u);
        if (item == 0u) call(rt, ctx, guest::null_object_check, {0x08CA50BCu});
        const u32 flag = call_virtual(rt, ctx, item, 0x3Cu, {item}) != 0u ? 1u : 0u;
        put8(rt, info + 0x200u, flag);
        give(ctx, flag);
        call(rt, ctx, guest::holder_destroy, {holder});
    }
}

// Script property accessor through 0x089775D8 / 0x08977610: mode 0 returns the value in `slot` as a float object,
// mode > 0 sets it from the first item's virtual +0x54.
void func_089ADD40(Runtime &rt, AllegrexContext &ctx) {
    const u32 slot = argument(ctx, 0);
    const s32 mode = signed_of(argument(ctx, 2));
    const u32 items = argument(ctx, 3);
    GuestFrame frame(ctx, 0x20u);
    const u32 result = frame.at(0u);
    const u32 holder = frame.at(4u);
    if (mode == 0) {
        const u32 object = fetch_object_066(rt, ctx, holder);
        const float value = call_float(rt, ctx, 0x089775D8u, {word(rt, object + 0x14u)});
        call(rt, ctx, guest::new_float_object, {result}, {value});
        return_value_066(rt, ctx, slot, result, holder);
    } else if (mode > 0) {
        const u32 object = fetch_object_066(rt, ctx, holder);
        const u32 item = word(rt, items);
        const u32 info = word(rt, object + 0x14u);
        if (item == 0u) call(rt, ctx, guest::null_object_check, {0x08CA50BCu});
        const u32 method = word(rt, word(rt, item) + 0x54u);
        give(ctx, method);
        const float value = call_float(rt, ctx, method, {item});
        call(rt, ctx, 0x08977610u, {info}, {value});
        call(rt, ctx, guest::holder_destroy, {holder});
    }
}

// Script property accessor for the float at +0x170: mode 0 returns it in `slot` as a float object, mode > 0 sets it
// from the first item's virtual +0x54.
void func_089ADE38(Runtime &rt, AllegrexContext &ctx) {
    const u32 slot = argument(ctx, 0);
    const s32 mode = signed_of(argument(ctx, 2));
    const u32 items = argument(ctx, 3);
    GuestFrame frame(ctx, 0x20u);
    const u32 result = frame.at(0u);
    const u32 holder = frame.at(4u);
    if (mode == 0) {
        const u32 object = fetch_object_066(rt, ctx, holder);
        const u32 info = word(rt, object + 0x14u);
        call(rt, ctx, guest::new_float_object, {result}, {float_at(rt, info + 0x170u)});
        return_value_066(rt, ctx, slot, result, holder);
    } else if (mode > 0) {
        const u32 object = fetch_object_066(rt, ctx, holder);
        const u32 item = word(rt, items);
        const u32 info = word(rt, object + 0x14u);
        if (item == 0u) call(rt, ctx, guest::null_object_check, {0x08CA50BCu});
        const u32 method = word(rt, word(rt, item) + 0x54u);
        give(ctx, method);
        const float value = call_float(rt, ctx, method, {item});
        put_float(rt, info + 0x170u, value);
        call(rt, ctx, guest::holder_destroy, {holder});
    }
}

} // namespace st_089A76A4
} // namespace gt::game

GT_DECOMP(0x089A76A4u, gt::game::st_089A76A4::func_089A76A4, gt::ReturnKind::Word);
GT_DECOMP(0x089A7A38u, gt::game::st_089A76A4::func_089A7A38, gt::ReturnKind::Word);
GT_DECOMP(0x089A7F7Cu, gt::game::st_089A76A4::func_089A7F7C, gt::ReturnKind::Word);
GT_DECOMP(0x089A90B4u, gt::game::st_089A76A4::func_089A90B4, gt::ReturnKind::Word);
GT_DECOMP(0x089AD2F8u, gt::game::st_089A76A4::func_089AD2F8, gt::ReturnKind::Word);
GT_DECOMP(0x089ADB38u, gt::game::st_089A76A4::func_089ADB38, gt::ReturnKind::Word);
GT_DECOMP(0x089ADD40u, gt::game::st_089A76A4::func_089ADD40, gt::ReturnKind::Word);
GT_DECOMP(0x089ADE38u, gt::game::st_089A76A4::func_089ADE38, gt::ReturnKind::Word);
