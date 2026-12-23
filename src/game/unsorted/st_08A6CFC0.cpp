// Structured rewrites of functions from 08A6CFC0 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_08A6CFC0 {

using namespace gt::game::structured;

namespace {

// Appends each of the `count` words at `items` to the vector at +0x14 of the object in `holder`.
static void append_words_097(Runtime &rt, AllegrexContext &ctx, u32 holder, u32 count, u32 items) {
    for (u32 index = 0u; index != count; ++index) {
        const u32 item = items + index * 4u;
        const u32 object = word(rt, holder);
        give(ctx, object);
        if (object == 0u) call(rt, ctx, guest::null_object_check, {0x08CB0774u});
        const u32 vector = object + 0x14u;
        u32 end = word(rt, vector + 4u);
        const u32 capacity = word(rt, vector + 8u);
        give(ctx, capacity);
        if (end == capacity) {
            call(rt, ctx, 0x08B8A03Cu, {vector, end, item});
        } else {
            if (end != 0u) {
                call(rt, ctx, 0x08A76ABCu, {end, item, item});
                end = word(rt, vector + 4u);
            }
            put(rt, vector + 4u, end + 4u);
        }
    }
}

// Drops one use of the string whose characters start at `data` (the shared empty string is left alone).
static void release_string_097(Runtime &rt, AllegrexContext &ctx, u32 data, u32 scratch) {
    const u32 header = data - 0xCu;
    give(ctx, 0x08D74FD0u);
    if (header == 0x08D74FD0u) return;
    if (signed_of(call(rt, ctx, 0x08B60804u, {data - 4u, 0xFFFFFFFFu})) <= 0) {
        call(rt, ctx, 0x08B8542Cu, {header, scratch});
    }
}

// Compares the string at self+0x14 with the one the member's virtual +0xC returns and stores in `out` the boolean
// `difference > 0` (greater) or `difference < 1` (otherwise).
static void compare_strings_097(Runtime &rt, AllegrexContext &ctx, bool greater) {
    const u32 self = argument(ctx, 0);
    const u32 out = argument(ctx, 1);
    const u32 args = argument(ctx, 3);
    GuestFrame frame(ctx, 0x40u);
    const u32 result = frame.at(8u);
    const u32 member = word(rt, args);
    if (member == 0u) call(rt, ctx, guest::null_object_check, {0x08CB06B8u});
    call_virtual(rt, ctx, member, 0xCu, {frame.at(4u), member});
    const u32 own = word(rt, self + 0x14u);
    const u32 other = word(rt, frame.at(4u));
    const u32 own_length = word(rt, own - 0xCu);
    put(rt, frame.at(0xCu), own_length);
    const u32 other_length = word(rt, other - 0xCu);
    const u32 shorter = other_length < own_length ? frame.at(0x10u) : frame.at(0xCu);
    put(rt, frame.at(0x10u), other_length);
    s32 difference = signed_of(own_length - other_length);
    const u32 order = call(rt, ctx, guest::memcmp, {own, other, word(rt, shorter), shorter});
    if (order != 0u) difference = signed_of(order);
    const bool answer = greater ? difference > 0 : difference < 1;
    // holder_destroy gets the a1 the previous callee left.
    u32 leftover = call_full(rt, ctx, guest::new_bool_object, {result, answer ? 1u : 0u}).a1;
    if (out != result) leftover = call_full(rt, ctx, guest::holder_reset, {out, word(rt, result)}).a1;
    call(rt, ctx, guest::holder_destroy, {result, leftover});
    release_string_097(rt, ctx, word(rt, frame.at(4u)), frame.at(0u));
}

// Mode 3: calls virtual +0xE0 of the copy of `args` with the values of its second and third objects and what
// `value`'s virtual +0x110 makes of them, and stores that result in `out` as an integer object.
static void invoke_with_text_097(Runtime &rt, AllegrexContext &ctx, u32 args_name, u32 value_name) {
    const u32 out = argument(ctx, 0);
    const u32 value = argument(ctx, 1);
    const u32 mode = argument(ctx, 2);
    const u32 args = argument(ctx, 3);
    GuestFrame frame(ctx, 0x40u);
    give(ctx, 3u);
    if (mode != 3u) return;
    const u32 copy = frame.at(8u);
    call(rt, ctx, 0x08A76ABCu, {copy, args});
    const u32 key_object = word(rt, args + 4u);
    if (key_object == 0u) call(rt, ctx, guest::null_object_check, {args_name});
    const u32 key = call_virtual(rt, ctx, key_object, 0x3Cu, {key_object});
    const u32 source_object = word(rt, args + 8u);
    if (source_object == 0u) call(rt, ctx, guest::null_object_check, {args_name});
    const u32 source = call_virtual(rt, ctx, source_object, 0x3Cu, {source_object});
    u32 made = 0u;
    if (source != 0u) {
        const u32 text = call(rt, ctx, 0x08B6461Cu, {source, 0u});
        const u32 holder = frame.at(4u);
        call(rt, ctx, 0x08A71E70u, {holder, value});
        const u32 maker = word(rt, holder);
        if (maker == 0u) call(rt, ctx, guest::null_object_check, {value_name});
        made = call_virtual(rt, ctx, maker, 0x110u, {maker, text, source});
        call(rt, ctx, guest::holder_destroy, {holder});
        const u32 target = word(rt, copy);
        if (target == 0u) call(rt, ctx, guest::null_object_check, {args_name});
        const u32 table = word(rt, target);
        give(ctx, table);
        call(rt, ctx, word(rt, table + 0xE0u), {target, key, text, made});
        if (text != 0u) call(rt, ctx, 0x08B61FC0u, {text, made});
    }
    const u32 result = frame.at(0u);
    call(rt, ctx, guest::new_integer_object, {result, made});
    if (out != result) call(rt, ctx, guest::holder_reset, {out, word(rt, result)});
    call(rt, ctx, guest::holder_destroy, {result});
    call(rt, ctx, guest::holder_destroy, {copy});
}

} // namespace

// Appends `count` words of `items` to one object's vector, then stores in `out` what 0x08AB37F0 builds from another.
// Arguments: out, unused, count, items.
void func_08A6CFC0(Runtime &rt, AllegrexContext &ctx) {
    const u32 out = argument(ctx, 0);
    const u32 count = argument(ctx, 2);
    const u32 items = argument(ctx, 3);
    GuestFrame frame(ctx, 0x40u);
    if (signed_of(count) <= 0) return;
    const u32 result = frame.at(0u), target = frame.at(4u), list = frame.at(8u);
    call(rt, ctx, 0x08A6C410u, {target});
    call(rt, ctx, 0x08A98A70u, {list});
    append_words_097(rt, ctx, list, count, items);
    const u32 object = word(rt, target);
    if (object == 0u) call(rt, ctx, guest::null_object_check, {0x08CB0754u});
    call(rt, ctx, 0x08AB37F0u, {result, object, count, items});
    if (out != result) call(rt, ctx, guest::holder_reset, {out, word(rt, result)});
    call(rt, ctx, guest::holder_destroy, {result});
    call(rt, ctx, guest::holder_destroy, {list});
    call(rt, ctx, guest::holder_destroy, {target});
}

// Like 0x08A6CFC0, but the result comes from 0x08AB398C, which takes the list itself. Arguments: out, unused, count, items.
void func_08A6D10C(Runtime &rt, AllegrexContext &ctx) {
    const u32 out = argument(ctx, 0);
    const u32 count = argument(ctx, 2);
    const u32 items = argument(ctx, 3);
    GuestFrame frame(ctx, 0x40u);
    if (signed_of(count) <= 0) return;
    const u32 result = frame.at(0u), target = frame.at(4u), list = frame.at(8u);
    call(rt, ctx, 0x08A6C410u, {target});
    call(rt, ctx, 0x08A98A70u, {list});
    append_words_097(rt, ctx, list, count, items);
    const u32 object = word(rt, target);
    if (object == 0u) call(rt, ctx, guest::null_object_check, {0x08CB0754u});
    call(rt, ctx, 0x08AB398Cu, {result, object, list});
    if (out != result) call(rt, ctx, guest::holder_reset, {out, word(rt, result)});
    call(rt, ctx, guest::holder_destroy, {result});
    call(rt, ctx, guest::holder_destroy, {list});
    call(rt, ctx, guest::holder_destroy, {target});
}

// String "greater than": self (string at +0x14) against the string of the member in args[0]; boolean object to `out`.
void func_08A6DA50(Runtime &rt, AllegrexContext &ctx) {
    compare_strings_097(rt, ctx, true);
}

// String "less than or equal": self (string at +0x14) against the string of the member in args[0]; boolean object to `out`.
void func_08A6DD60(Runtime &rt, AllegrexContext &ctx) {
    compare_strings_097(rt, ctx, false);
}

// Character access (out, text holder, mode, args): in mode 1, stores the character of the text at the index given by
// args[0] as an integer object; an index out of range or another mode stores what 0x08A76AA0 builds.
void func_08A6DF48(Runtime &rt, AllegrexContext &ctx) {
    const u32 out = argument(ctx, 0);
    const u32 text_holder = argument(ctx, 1);
    const u32 mode = argument(ctx, 2);
    const u32 args = argument(ctx, 3);
    GuestFrame frame(ctx, 0x30u);
    give(ctx, 1u);
    if (mode == 1u) {
        const u32 index_object = word(rt, args);
        if (index_object == 0u) call(rt, ctx, guest::null_object_check, {0x08CB06B8u});
        const u32 index = call_virtual(rt, ctx, index_object, 0x3Cu, {index_object});
        const u32 source = word(rt, text_holder);
        if (source == 0u) call(rt, ctx, guest::null_object_check, {0x08CB06B8u});
        const u32 text = frame.at(0xCu);
        call_virtual(rt, ctx, source, 0xCu, {text, source});
        u32 data = word(rt, text);
        const u32 length = word(rt, data - 0xCu);
        give(ctx, index < length ? 1u : 0u);
        if (index < length) {
            const s32 uses = s32_at(rt, data - 0xCu + 8u);
            give(ctx, data + index);
            if (uses >= 0) {
                call(rt, ctx, 0x08B88FF8u, {text});
                data = word(rt, text);
                give(ctx, data + index);
            }
            const u32 character = u8_at(rt, data + index);
            const u32 result = frame.at(8u);
            call(rt, ctx, guest::new_integer_object, {result, character});
            if (out != result) call(rt, ctx, guest::holder_reset, {out, word(rt, result)});
            call(rt, ctx, guest::holder_destroy, {result});
            release_string_097(rt, ctx, word(rt, text), frame.at(0u));
            return;
        }
        release_string_097(rt, ctx, data, frame.at(0u));
    }
    const u32 nothing = frame.at(4u);
    call(rt, ctx, 0x08A76AA0u, {nothing});
    if (out != nothing) call(rt, ctx, guest::holder_reset, {out, word(rt, nothing)});
    call(rt, ctx, guest::holder_destroy, {nothing});
}

// (out, item, mode, args): mode 1 stores in `out` what 0x08A6F4D8 builds from args[0]; any other mode appends `item` to
// the vector at +0x14 of a new list object and stores that object in `out`.
void func_08A6F704(Runtime &rt, AllegrexContext &ctx) {
    const u32 out = argument(ctx, 0);
    const u32 item = argument(ctx, 1);
    const u32 mode = argument(ctx, 2);
    const u32 args = argument(ctx, 3);
    GuestFrame frame(ctx, 0x30u);
    const u32 holder = frame.at(0xCu);
    give(ctx, 1u);
    if (mode == 1u) {
        call(rt, ctx, 0x08A6C410u, {holder});
        const u32 unit = word(rt, holder);
        if (unit == 0u) call(rt, ctx, guest::null_object_check, {0x08CB0754u});
        const u32 object = word(rt, args);
        if (object == 0u) call(rt, ctx, guest::null_object_check, {0x08CB06B8u});
        const u32 table = word(rt, object);
        const u32 text = frame.at(4u), result = frame.at(8u);
        give(ctx, table);
        call(rt, ctx, word(rt, table + 0xCu), {text, object});
        call(rt, ctx, 0x08A6F4D8u, {result, unit, text});
        if (out != result) call(rt, ctx, guest::holder_reset, {out, word(rt, result)});
        call(rt, ctx, guest::holder_destroy, {result});
        release_string_097(rt, ctx, word(rt, text), frame.at(0u));
    } else {
        call(rt, ctx, 0x08A98A70u, {holder});
        const u32 object = word(rt, holder);
        if (object == 0u) call(rt, ctx, guest::null_object_check, {0x08CB0774u});
        const u32 vector = object + 0x14u;
        u32 end = word(rt, vector + 4u);
        const u32 capacity = word(rt, vector + 8u);
        give(ctx, capacity);
        if (end == capacity) {
            call(rt, ctx, 0x08B8A03Cu, {vector, end, item});
        } else {
            give(ctx, end + 4u);
            if (end != 0u) {
                call(rt, ctx, 0x08A76ABCu, {end, item});
                end = word(rt, vector + 4u);
                give(ctx, end + 4u);
            }
            put(rt, vector + 4u, end + 4u);
        }
        if (out != holder) call(rt, ctx, guest::holder_reset, {out, word(rt, holder)});
    }
    call(rt, ctx, guest::holder_destroy, {holder});
}

// Initialises the object `self`: takes a new object for +0x38 (weak reference) and registers three named entries.
void func_08A70820(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    GuestFrame frame(ctx, 0x20u);
    const u32 table = word(rt, self);
    const u32 name = frame.at(4u);
    const u32 method = word(rt, table + 0x108u);
    give(ctx, table);
    call(rt, ctx, 0x08B85EB8u, {name, 0x08CB0964u, frame.at(1u)});
    call(rt, ctx, method, {self, name});
    release_string_097(rt, ctx, word(rt, name), frame.at(0u));
    const u32 created = call(rt, ctx, 0x08A76A94u);
    if (created != 0u) call(rt, ctx, guest::object_retain_weak, {created});
    const u32 old = word(rt, self + 0x38u);
    give(ctx, old);
    if (old != 0u) call(rt, ctx, guest::object_release_weak, {old});
    put(rt, self + 0x38u, created);
    call(rt, ctx, 0x08B87108u, {self, 0x08CB0974u, 0x08A705F8u});
    call(rt, ctx, 0x08B87108u, {self, 0x08CB097Cu, 0x08A704C8u});
    call(rt, ctx, 0x08B878E8u, {self, 0x08CB0984u, 0x08A7051Cu, 0x08A7051Cu});
}

// Script method (out, value, mode, args), mode 3 only: see invoke_with_text_097.
void func_08A71370(Runtime &rt, AllegrexContext &ctx) {
    invoke_with_text_097(rt, ctx, 0x08CB098Cu, 0x08CB09F4u);
}

// The same method as 0x08A71370 for another class (other class names for the null checks).
void func_08A71F70(Runtime &rt, AllegrexContext &ctx) {
    invoke_with_text_097(rt, ctx, 0x08CB0A60u, 0x08CB0A94u);
}

} // namespace st_08A6CFC0
} // namespace gt::game

GT_DECOMP(0x08A6CFC0u, gt::game::st_08A6CFC0::func_08A6CFC0, gt::ReturnKind::Word);
GT_DECOMP(0x08A6D10Cu, gt::game::st_08A6CFC0::func_08A6D10C, gt::ReturnKind::Word);
GT_DECOMP(0x08A6DA50u, gt::game::st_08A6CFC0::func_08A6DA50, gt::ReturnKind::Word);
GT_DECOMP(0x08A6DD60u, gt::game::st_08A6CFC0::func_08A6DD60, gt::ReturnKind::Word);
GT_DECOMP(0x08A6DF48u, gt::game::st_08A6CFC0::func_08A6DF48, gt::ReturnKind::Word);
GT_DECOMP(0x08A6F704u, gt::game::st_08A6CFC0::func_08A6F704, gt::ReturnKind::Word);
GT_DECOMP(0x08A70820u, gt::game::st_08A6CFC0::func_08A70820, gt::ReturnKind::Word);
GT_DECOMP(0x08A71370u, gt::game::st_08A6CFC0::func_08A71370, gt::ReturnKind::Word);
GT_DECOMP(0x08A71F70u, gt::game::st_08A6CFC0::func_08A71F70, gt::ReturnKind::Word);
