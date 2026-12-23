// Structured rewrites of functions from 08BED6FC on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_08BED6FC {

using namespace gt::game::structured;

namespace {

// A pointer to member function applied to an object: `delta` >> 1 adjusts the object, and its low bit says that `offset` is a
// slot in the adjusted object's vtable instead of the function itself.
struct MemberCall_663 {
    u32 object;
    u32 function;
};
static MemberCall_663 member_call_663(Runtime &rt, u32 object, u32 offset, u32 delta) {
    const u32 adjusted = object + static_cast<u32>(signed_of(delta) >> 1);
    return {adjusted, (delta & 1u) != 0u ? word(rt, word(rt, adjusted) + offset) : offset};
}
// Drops the reference of the string whose character pointer is in `holder` (the shared empty string is left alone).
static void release_string_663(Runtime &rt, AllegrexContext &ctx, u32 holder, u32 scratch) {
    constexpr u32 empty_string = 0x08D74FD0u;
    const u32 text = word(rt, holder);
    const u32 header = text - 0xCu;
    if (header == empty_string) {
        give(ctx, empty_string);
        return;
    }
    if (signed_of(call(rt, ctx, 0x08B60804u, {text - 4u, 0xFFFFFFFFu})) <= 0) call(rt, ctx, 0x08B8542Cu, {header, scratch});
}

} // namespace

// Inserts `element` at `position` in a vector {begin, end, capacity} of 0x30-byte elements: appends in place when there is room
// and the position is the end, else 0x08BED390 does it. Returns the address of the inserted element.
void func_08BED6FC(Runtime &rt, AllegrexContext &ctx) {
    const u32 vector = argument(ctx, 0);
    const u32 position = argument(ctx, 1);
    const u32 element = argument(ctx, 2);
    GuestFrame frame(ctx, 0x10u);
    // The position as a byte offset (index * 0x30), kept because the storage may move.
    const u32 offset = (position - word(rt, vector)) & ~0xFu;
    const u32 end = word(rt, vector + 4u);
    const u32 capacity = word(rt, vector + 8u);
    if (end == capacity || position != end) {
        call(rt, ctx, 0x08BED390u, {vector, position, element, capacity});
    } else if (end == 0u) {
        put(rt, vector + 4u, 0x30u);
    } else {
        const u32 field_04 = word(rt, element + 4u);
        const u32 field_0C = word(rt, element + 0xCu);
        const u32 field_10 = word(rt, element + 0x10u);
        const u32 field_08 = word(rt, element + 8u);
        const u32 field_14 = word(rt, element + 0x14u);
        const u32 field_18 = word(rt, element + 0x18u);
        const u32 field_1C = word(rt, element + 0x1Cu);
        put(rt, end + 4u, field_04);
        put(rt, end + 8u, field_08);
        put(rt, end + 0xCu, field_0C);
        put(rt, end + 0x10u, field_10);
        put(rt, end + 0x14u, field_14);
        put(rt, end + 0x18u, field_18);
        put(rt, end + 0x1Cu, field_1C);
        put(rt, end, 0x08CCDE00u);  // vtable
        for (u32 field = 0x20u; field < 0x30u; field += 4u) put(rt, end + field, word(rt, element + field));
        put(rt, vector + 4u, word(rt, vector + 4u) + 0x30u);
    }
    give(ctx, word(rt, vector) + offset);
}

// Makes a 0x18-byte object (vtable 0x08CCE118, +0x14 = the fifth argument), wraps it in a counted pointer and hands that to
// 0x08A7C5C8 for `owner`.
void func_08BEEB08(Runtime &rt, AllegrexContext &ctx) {
    const u32 owner = argument(ctx, 0);
    const u32 value = argument(ctx, 4);
    GuestFrame frame(ctx, 0x30u);
    const u32 record = frame.at(8u);
    call(rt, ctx, 0x08A69B3Cu, {record});
    const u32 object = call(rt, ctx, 0x08A5BC20u, {0x18u, 4u});
    call(rt, ctx, 0x08A98220u, {object, record});
    put(rt, object, 0x08CCE118u);
    put(rt, object + 0x14u, value);
    call(rt, ctx, 0x08A69D68u, {record});
    put(rt, frame.at(0u), object);
    call(rt, ctx, 0x08A5D414u, {frame.at(4u), frame.at(0u)});
    call(rt, ctx, 0x08A7C5C8u, {owner, frame.at(4u)});
    call(rt, ctx, guest::holder_destroy, {frame.at(4u)});
}

// Stores in *out what 0x08BEEC3C answers for the other three arguments, and returns it.
void func_08BEECE8(Runtime &rt, AllegrexContext &ctx) {
    const u32 out = argument(ctx, 0);
    GuestFrame frame(ctx, 0x10u);
    const u32 result = call(rt, ctx, 0x08BEEC3Cu, {argument(ctx, 1), argument(ctx, 2), argument(ctx, 3)});
    put(rt, out, result);
}

// basic_string::replace(position, erase, count, fill): checks the new length, lets 0x08B8634C make room and writes `count`
// copies of the character. Returns the string.
void func_08BEFC38(Runtime &rt, AllegrexContext &ctx) {
    const u32 string = argument(ctx, 0);
    const u32 position = argument(ctx, 1);
    const u32 erase = argument(ctx, 2);
    const u32 count = argument(ctx, 3);
    const u32 fill = static_cast<u32>(static_cast<s32>(static_cast<s8>(argument(ctx, 4))));
    GuestFrame frame(ctx, 0x20u);
    const u32 length = word(rt, word(rt, string) - 0xCu);
    if (0x3FFFFFFCu - (length - erase) < count) call(rt, ctx, 0x08B5ADDCu, {0x08CA3938u});  // length error
    call(rt, ctx, 0x08B8634Cu, {string, position, erase, count});
    if (count != 0u) {
        const u32 destination = word(rt, string) + position;
        if (count == 1u) {
            put8(rt, destination, fill);
        } else {
            call(rt, ctx, guest::memset, {destination, fill, count});
        }
    }
    give(ctx, string);
}

// Runs two member functions of `self` (+0x14/+0x18, then +0x1C/+0x20) starting at the object *source, builds a string from the
// second answer and its word at +0x10, and assigns it to `destination`.
void func_08BF0784(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    const u32 destination = argument(ctx, 1);
    const u32 source = argument(ctx, 2);
    GuestFrame frame(ctx, 0x40u);
    const u32 delta = word(rt, self + 0x18u);
    const u32 base = word(rt, source);
    const u32 offset = word(rt, self + 0x14u);
    const MemberCall_663 first = member_call_663(rt, base, offset, delta);
    const u32 value = call_pointer(rt, ctx, first.function, {first.object, offset, base, delta});
    const u32 second_delta = word(rt, self + 0x20u);
    const MemberCall_663 second = member_call_663(rt, value, word(rt, self + 0x1Cu), second_delta);
    const u32 selected = call_pointer(rt, ctx, second.function, {second.object, value});
    const u32 local = frame.at(0x10u);
    call(rt, ctx, 0x0896418Cu, {local, selected});
    const u32 field_10 = word(rt, selected + 0x10u);
    put(rt, frame.at(0x20u), field_10);
    give(ctx, field_10);
    call(rt, ctx, 0x08BEFE64u, {frame.at(0u), local});
    if (destination != frame.at(0u)) call(rt, ctx, guest::holder_reset, {destination, word(rt, frame.at(0u))});
    call(rt, ctx, guest::holder_destroy, {frame.at(0u)});
}

// Fills `count` records of 0x24 bytes from `record` on with a copy of the 0x24-byte block (nine floats). A null record is skipped.
void func_08BF0FB4(Runtime &rt, AllegrexContext &ctx) {
    u32 record = argument(ctx, 0);
    const u32 count = argument(ctx, 1);
    const u32 block = argument(ctx, 2);
    for (u32 index = 0u; index != count; ++index, record += 0x24u) {
        if (record == 0u) continue;
        for (u32 offset = 0u; offset <= 0x20u; offset += 4u) put(rt, record + offset, word(rt, block + offset));
        give(ctx, block + 0x20u);
    }
}

// Asks *holder (virtual +0xFC) for a value, runs the member function at self+0x14/+0x18 on *objects and tail-calls the one at
// self+0x1C/+0x20 on its answer with that value.
void func_08BF1184(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    const u32 objects = argument(ctx, 2);
    const u32 holder = argument(ctx, 4);
    MemberCall_663 last{};
    u32 value = 0u;
    {
        GuestFrame frame(ctx, 0x10u);
        const u32 object = word(rt, holder);
        if (object == 0u) call(rt, ctx, guest::null_object_check, {0x08CA42E0u});
        value = call_virtual(rt, ctx, object, 0xFCu, {object});
        const u32 delta = word(rt, self + 0x18u);
        const u32 base = word(rt, objects);
        const u32 offset = word(rt, self + 0x14u);
        const MemberCall_663 first = member_call_663(rt, base, offset, delta);
        const u32 part = call_pointer(rt, ctx, first.function, {first.object, offset, base, first.function});
        const u32 second_delta = word(rt, self + 0x20u);
        last = member_call_663(rt, part, word(rt, self + 0x1Cu), second_delta);
    }
    tail_call(ctx, last.function, {last.object, value});
}

// Reads a float from `source`, passes it through the member functions at self+0x14/+0x18 (on *holder) and self+0x1C/+0x20,
// makes a string of the answer and assigns it to `out`.
void func_08BF28C0(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    const u32 out = argument(ctx, 1);
    const u32 holder = argument(ctx, 2);
    const u32 source = argument(ctx, 4);
    GuestFrame frame(ctx, 0x30u);
    const float amount = call_float(rt, ctx, 0x08AA2898u, {source});
    const u32 delta = word(rt, self + 0x18u);
    const u32 base = word(rt, holder);
    const u32 offset = word(rt, self + 0x14u);
    const MemberCall_663 first = member_call_663(rt, base, offset, delta);
    const u32 part = call_pointer(rt, ctx, first.function, {first.object, delta, offset, first.function});
    const u32 second_delta = word(rt, self + 0x20u);
    const MemberCall_663 second = member_call_663(rt, part, word(rt, self + 0x1Cu), second_delta);
    const u32 value = call_pointer(rt, ctx, second.function, {second.object, part}, {amount});
    call(rt, ctx, 0x08B8C564u, {frame.at(0u), value});
    if (out != frame.at(0u)) call(rt, ctx, guest::holder_reset, {out, word(rt, frame.at(0u))});
    call(rt, ctx, guest::holder_destroy, {frame.at(0u)});
}

// Runs the member function at self+0x14/+0x18 on *holder, has the one at self+0x1C/+0x20 write a string from its answer,
// converts that string and assigns the result to `out`.
void func_08BF2C58(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    const u32 out = argument(ctx, 1);
    const u32 holder = argument(ctx, 2);
    GuestFrame frame(ctx, 0x20u);
    const u32 delta = word(rt, self + 0x18u);
    const u32 base = word(rt, holder);
    const u32 offset = word(rt, self + 0x14u);
    const MemberCall_663 first = member_call_663(rt, base, offset, delta);
    const u32 part = call_pointer(rt, ctx, first.function, {first.object, offset, base});
    const u32 second_delta = word(rt, self + 0x20u);
    const MemberCall_663 second = member_call_663(rt, part, word(rt, self + 0x1Cu), second_delta);
    const u32 text = frame.at(4u);
    const u32 converted = frame.at(8u);
    call_pointer(rt, ctx, second.function, {text, second.object, part});
    call(rt, ctx, 0x08BE9EECu, {converted, text});
    if (out != converted) call(rt, ctx, guest::holder_reset, {out, word(rt, converted)});
    call(rt, ctx, guest::holder_destroy, {converted});
    release_string_663(rt, ctx, text, frame.at(0u));
}

// Makes a 0x2C-byte bound-call object (vtable 0x08CCE4F8) holding the three pairs of words `first`, `second` and `third`, wraps
// it in a counted pointer and hands that to 0x08A7C5C8 for `out`.
void func_08BF3EA4(Runtime &rt, AllegrexContext &ctx) {
    const u32 out = argument(ctx, 0);
    const u32 first = argument(ctx, 2);
    const u32 second = argument(ctx, 3);
    const u32 third = argument(ctx, 4);
    GuestFrame frame(ctx, 0x50u);
    const u32 record = frame.at(8u);
    const u32 first_low = word(rt, first), first_high = word(rt, first + 4u);
    const u32 second_low = word(rt, second);
    const u32 third_low = word(rt, third);
    const u32 second_high = word(rt, second + 4u);
    const u32 third_high = word(rt, third + 4u);
    call(rt, ctx, 0x08A69B3Cu, {record});
    const u32 object = call(rt, ctx, 0x08A5BC20u, {0x2Cu, 4u});
    call(rt, ctx, 0x08A98220u, {object, record});
    put(rt, object, 0x08CCE4F8u);
    put(rt, object + 0x18u, first_high);
    put(rt, object + 0x14u, first_low);
    put(rt, object + 0x20u, second_high);
    put(rt, object + 0x1Cu, second_low);
    put(rt, object + 0x28u, third_high);
    put(rt, object + 0x24u, third_low);
    call(rt, ctx, 0x08A69D68u, {record, first_low});
    put(rt, frame.at(0u), object);
    call(rt, ctx, 0x08A5D414u, {frame.at(4u), frame.at(0u)});
    call(rt, ctx, 0x08A7C5C8u, {out, frame.at(4u)});
    call(rt, ctx, guest::holder_destroy, {frame.at(4u)});
}

// Inserts the 0x28-byte record `source` at `position` in a vector {begin, end, capacity}: appends in place when there is room
// and the position is the end, else 0x08BF5120 does it. Returns the address of the inserted element.
void func_08BF5450(Runtime &rt, AllegrexContext &ctx) {
    const u32 vector = argument(ctx, 0);
    const u32 position = argument(ctx, 1);
    const u32 source = argument(ctx, 2);
    GuestFrame frame(ctx, 0x10u);
    // The position as a byte offset (index * 0x28), kept because the storage may move.
    const u32 offset = (position - word(rt, vector)) & ~7u;
    const u32 end = word(rt, vector + 4u);
    const u32 capacity = word(rt, vector + 8u);
    if (end == capacity || end != position) {
        call(rt, ctx, 0x08BF5120u, {vector, position, source, capacity});
    } else if (end == 0u) {
        put(rt, vector + 4u, 0x28u);
    } else {
        const u32 field_04 = word(rt, source + 4u);
        const u32 field_0C = word(rt, source + 0xCu);
        const u32 field_10 = word(rt, source + 0x10u);
        const u32 field_08 = word(rt, source + 8u);
        const u32 field_14 = word(rt, source + 0x14u);
        const u32 field_18 = word(rt, source + 0x18u);
        const u32 field_1C = word(rt, source + 0x1Cu);
        put(rt, end + 4u, field_04);
        put(rt, end + 8u, field_08);
        put(rt, end + 0xCu, field_0C);
        put(rt, end + 0x10u, field_10);
        put(rt, end + 0x14u, field_14);
        put(rt, end + 0x18u, field_18);
        put(rt, end + 0x1Cu, field_1C);
        const u32 field_24 = word(rt, source + 0x24u);
        const u32 field_20 = word(rt, source + 0x20u);
        put(rt, end, 0x08CCE6E0u);  // vtable
        put(rt, end + 0x24u, field_24);
        put(rt, end + 0x20u, field_20);
        put(rt, vector + 4u, word(rt, vector + 4u) + 0x28u);
    }
    give(ctx, word(rt, vector) + offset);
}

// Runs the member function at self+0x14/+0x18 on *holder, then the one at self+0x1C/+0x20 on its answer, makes a string of
// that, converts it and assigns the result to `out`.
void func_08BF6B98(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    const u32 out = argument(ctx, 1);
    const u32 holder = argument(ctx, 2);
    GuestFrame frame(ctx, 0x20u);
    const u32 delta = word(rt, self + 0x18u);
    const u32 base = word(rt, holder);
    const u32 offset = word(rt, self + 0x14u);
    const MemberCall_663 first = member_call_663(rt, base, offset, delta);
    const u32 part = call_pointer(rt, ctx, first.function, {first.object, offset, base});
    const u32 second_delta = word(rt, self + 0x20u);
    const MemberCall_663 second = member_call_663(rt, part, word(rt, self + 0x1Cu), second_delta);
    const u32 value = call_pointer(rt, ctx, second.function, {second.object, second_delta, part});
    const u32 text = frame.at(4u);
    const u32 converted = frame.at(8u);
    call(rt, ctx, 0x08B88F44u, {text, value});
    call(rt, ctx, 0x08BE9EECu, {converted, text});
    if (out != converted) call(rt, ctx, guest::holder_reset, {out, word(rt, converted)});
    call(rt, ctx, guest::holder_destroy, {converted});
    release_string_663(rt, ctx, text, frame.at(0u));
}

} // namespace st_08BED6FC
} // namespace gt::game

GT_DECOMP(0x08BED6FCu, gt::game::st_08BED6FC::func_08BED6FC, gt::ReturnKind::Word);
GT_DECOMP(0x08BEEB08u, gt::game::st_08BED6FC::func_08BEEB08, gt::ReturnKind::Word);
GT_DECOMP(0x08BEECE8u, gt::game::st_08BED6FC::func_08BEECE8, gt::ReturnKind::Word);
GT_DECOMP(0x08BEFC38u, gt::game::st_08BED6FC::func_08BEFC38, gt::ReturnKind::Word);
GT_DECOMP(0x08BF0784u, gt::game::st_08BED6FC::func_08BF0784, gt::ReturnKind::Word);
GT_DECOMP(0x08BF0FB4u, gt::game::st_08BED6FC::func_08BF0FB4, gt::ReturnKind::Word);
GT_DECOMP(0x08BF1184u, gt::game::st_08BED6FC::func_08BF1184, gt::ReturnKind::Word);
GT_DECOMP(0x08BF28C0u, gt::game::st_08BED6FC::func_08BF28C0, gt::ReturnKind::Word);
GT_DECOMP(0x08BF2C58u, gt::game::st_08BED6FC::func_08BF2C58, gt::ReturnKind::Word);
GT_DECOMP(0x08BF3EA4u, gt::game::st_08BED6FC::func_08BF3EA4, gt::ReturnKind::Word);
GT_DECOMP(0x08BF5450u, gt::game::st_08BED6FC::func_08BF5450, gt::ReturnKind::Word);
GT_DECOMP(0x08BF6B98u, gt::game::st_08BED6FC::func_08BF6B98, gt::ReturnKind::Word);
