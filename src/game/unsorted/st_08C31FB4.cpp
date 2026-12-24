// Structured rewrites of functions from 08C31FB4 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_08C31FB4 {

using namespace gt::game::structured;

namespace {

// Resolves a { entry, adjust } member function pointer on `object` (already adjusted): an odd adjust means `entry` is a
// vtable offset. The virtual case leaves the slot address in v0, as the original does.
static u32 member_function_669(Runtime &rt, AllegrexContext &ctx, u32 object, u32 adjust, u32 entry) {
    if ((adjust & 1u) == 0u) return entry;
    const u32 slot = word(rt, object) + entry;
    give(ctx, slot);
    return word(rt, slot);
}
// Compares two reference-counted strings (length at data - 0xC): negative when left sorts before right.
static s32 compare_strings_669(Runtime &rt, AllegrexContext &ctx, u32 left, u32 right, u32 left_length, u32 right_length) {
    const u32 shorter = right_length < left_length ? right_length : left_length;
    const s32 difference = signed_of(call(rt, ctx, guest::memcmp, {left, right, shorter}));
    return difference != 0 ? difference : signed_of(left_length - right_length);
}

} // namespace

// Reads two values from the source holder (virtual +0xD8, +0xDC), hands the first to 0x08C31A00(target, value) and
// tail-calls virtual +0x10C of the target's member at +4 with (second, first). a1 = target, a2 = source holder.
void func_08C31FB4(Runtime &rt, AllegrexContext &ctx) {
    const u32 target = argument(ctx, 1);
    const u32 source = argument(ctx, 2);
    u32 destination, method, first, second;
    {
        GuestFrame frame(ctx, 0x20u);
        u32 object = word(rt, source);
        if (object == 0u) call(rt, ctx, guest::null_object_check, {0x08CB30B8u});
        first = call_virtual(rt, ctx, object, 0xD8u, {object});
        call(rt, ctx, 0x08C31A00u, {target, first});
        object = word(rt, source);
        if (object == 0u) call(rt, ctx, guest::null_object_check, {0x08CB30B8u});
        second = call_virtual(rt, ctx, object, 0xDCu, {object, 0u});
        destination = word(rt, target + 4u);
        if (destination == 0u) call(rt, ctx, guest::null_object_check, {0x08CB30B0u});
        method = word(rt, word(rt, destination) + 0x10Cu);
    }
    give(ctx, method);
    tail_call(ctx, method, {destination, second, first});
}

// Calls the member function at this+0x14 on *a2, then the one at this+0x1C on its result to get a string, converts it
// with 0x08BE9EEC and stores the holder in a1. a0 = this.
void func_08C37320(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    const u32 output = argument(ctx, 1);
    const u32 holder = argument(ctx, 2);
    GuestFrame frame(ctx, 0x20u);
    const u32 adjust = word(rt, self + 0x18u);
    const u32 base = word(rt, holder);
    const u32 entry = word(rt, self + 0x14u);
    const u32 object = base + static_cast<u32>(signed_of(adjust) >> 1);
    const u32 getter = member_function_669(rt, ctx, object, adjust, entry);
    give(ctx, getter);
    const u32 answer = call(rt, ctx, getter, {object, entry, base});
    const u32 next_adjust = word(rt, self + 0x20u);
    const u32 next_object = answer + static_cast<u32>(signed_of(next_adjust) >> 1);
    const u32 next = member_function_669(rt, ctx, next_object, next_adjust, word(rt, self + 0x1Cu));
    give(ctx, (next_adjust & 1u) != 0u ? next_object : 0u);
    call(rt, ctx, next, {frame.at(4u), next_object, answer});
    call(rt, ctx, 0x08BE9EECu, {frame.at(8u), frame.at(4u)});
    if (output != frame.at(8u)) call(rt, ctx, guest::holder_reset, {output, word(rt, frame.at(8u))});
    call(rt, ctx, guest::holder_destroy, {frame.at(8u)});
    const u32 text = word(rt, frame.at(4u));
    const u32 block = text - 0xCu;
    if (block == 0x08D74FD0u) {
        give(ctx, 0x08D74FD0u);
        return;
    }
    if (signed_of(call(rt, ctx, 0x08B60804u, {text - 4u, 0xFFFFFFFFu})) > 0) return;
    call(rt, ctx, 0x08B8542Cu, {block, frame.at(0u)});
}

// Gets a pair from 0x08AA2854(t0), calls the member function at this+0x14 on *a2 and tail-calls the one at this+0x1C
// on its result with (result, pair). a0 = this.
void func_08C38048(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    const u32 holder = argument(ctx, 2);
    const u32 key = argument(ctx, 4);
    u64 pair;
    u32 result, next_object, next;
    {
        GuestFrame frame(ctx, 0x20u);
        pair = call_wide(rt, ctx, 0x08AA2854u, {key});
        const u32 adjust = word(rt, self + 0x18u);
        const u32 base = word(rt, holder);
        const u32 entry = word(rt, self + 0x14u);
        const u32 object = base + static_cast<u32>(signed_of(adjust) >> 1);
        const u32 getter = member_function_669(rt, ctx, object, adjust, entry);
        result = call(rt, ctx, getter, {object, adjust, entry, getter});
        const u32 next_adjust = word(rt, self + 0x20u);
        give(ctx, next_adjust & 1u);
        next_object = result + static_cast<u32>(signed_of(next_adjust) >> 1);
        next = member_function_669(rt, ctx, next_object, next_adjust, word(rt, self + 0x1Cu));
    }
    tail_call(ctx, next, {next_object, result, static_cast<u32>(pair), static_cast<u32>(pair >> 32)});
}

// Gets a float from 0x08AA2898(t0), calls the member function at this+0x14 on *a2 and ends in the one at this+0x1C on
// its result with (result) and the float. a0 = this.
void func_08C38110(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    const u32 holder = argument(ctx, 2);
    const u32 key = argument(ctx, 4);
    float value;
    u32 result, next_object, next;
    {
        GuestFrame frame(ctx, 0x20u);
        value = call_float(rt, ctx, 0x08AA2898u, {key});
        const u32 adjust = word(rt, self + 0x18u);
        const u32 base = word(rt, holder);
        const u32 entry = word(rt, self + 0x14u);
        const u32 object = base + static_cast<u32>(signed_of(adjust) >> 1);
        const u32 getter = member_function_669(rt, ctx, object, adjust, entry);
        result = call(rt, ctx, getter, {object, adjust, entry, getter});
        const u32 next_adjust = word(rt, self + 0x20u);
        give(ctx, next_adjust & 1u);
        next_object = result + static_cast<u32>(signed_of(next_adjust) >> 1);
        next = member_function_669(rt, ctx, next_object, next_adjust, word(rt, self + 0x1Cu));
    }
    call(rt, ctx, next, {next_object, result}, {value});
}

// Gets a pair from 0x08AA28DC(t0), calls the member function at this+0x14 on *a2 and tail-calls the one at this+0x1C
// on its result with (result, pair). a0 = this.
void func_08C381C8(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    const u32 holder = argument(ctx, 2);
    const u32 key = argument(ctx, 4);
    u64 pair;
    u32 result, next_object, next;
    {
        GuestFrame frame(ctx, 0x20u);
        pair = call_wide(rt, ctx, 0x08AA28DCu, {key});
        const u32 adjust = word(rt, self + 0x18u);
        const u32 base = word(rt, holder);
        const u32 entry = word(rt, self + 0x14u);
        const u32 object = base + static_cast<u32>(signed_of(adjust) >> 1);
        const u32 getter = member_function_669(rt, ctx, object, adjust, entry);
        result = call(rt, ctx, getter, {object, adjust, entry, getter});
        const u32 next_adjust = word(rt, self + 0x20u);
        give(ctx, next_adjust & 1u);
        next_object = result + static_cast<u32>(signed_of(next_adjust) >> 1);
        next = member_function_669(rt, ctx, next_object, next_adjust, word(rt, self + 0x1Cu));
    }
    tail_call(ctx, next, {next_object, result, static_cast<u32>(pair), static_cast<u32>(pair >> 32)});
}

// Gets a pair from 0x08AA29EC(t0), calls the member function at this+0x14 on *a2 and tail-calls the one at this+0x1C
// on its result with (result, pair). a0 = this.
void func_08C384B8(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    const u32 holder = argument(ctx, 2);
    const u32 key = argument(ctx, 4);
    u64 pair;
    u32 result, next_object, next;
    {
        GuestFrame frame(ctx, 0x20u);
        pair = call_wide(rt, ctx, 0x08AA29ECu, {key});
        const u32 adjust = word(rt, self + 0x18u);
        const u32 base = word(rt, holder);
        const u32 entry = word(rt, self + 0x14u);
        const u32 object = base + static_cast<u32>(signed_of(adjust) >> 1);
        const u32 getter = member_function_669(rt, ctx, object, adjust, entry);
        result = call(rt, ctx, getter, {object, adjust, entry, getter});
        const u32 next_adjust = word(rt, self + 0x20u);
        give(ctx, next_adjust & 1u);
        next_object = result + static_cast<u32>(signed_of(next_adjust) >> 1);
        next = member_function_669(rt, ctx, next_object, next_adjust, word(rt, self + 0x1Cu));
    }
    tail_call(ctx, next, {next_object, result, static_cast<u32>(pair), static_cast<u32>(pair >> 32)});
}

// Destructor: sets vtable 0x08CD5E30, destroys the holder at +0xC and the base, then tail-calls 0x08A5BC54(this, 0x14, 4).
void func_08C3BDB0(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    {
        GuestFrame frame(ctx, 0x10u);
        give(ctx, 0x08CD5E30u);
        put(rt, self, 0x08CD5E30u);
        call(rt, ctx, guest::holder_destroy, {self + 0xCu});
        call(rt, ctx, 0x08A5BB5Cu, {self});
    }
    tail_call(ctx, 0x08A5BC54u, {self, 0x14u, 4u});
}

// Constructor: base 0x08B1E334(this, a1, a2 & 0xFF), vtable 0x08CD1DB8, field_14 = 0, then tail-calls 0x08B1E1C0(this).
void func_08C3C1F4(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    {
        GuestFrame frame(ctx, 0x10u);
        call(rt, ctx, 0x08B1E334u, {self, argument(ctx, 1), argument(ctx, 2) & 0xFFu});
        put(rt, self, 0x08CD1DB8u);
        put(rt, self + 0x14u, 0u);
    }
    give(ctx, 0x08CD1DB8u);
    tail_call(ctx, 0x08B1E1C0u, {self});
}

// Tail-calls virtual +8 of the object at this+0x14; returns 0 when there is none. a0 = this.
void func_08C3CEDC(Runtime &rt, AllegrexContext &ctx) {
    const u32 child = word(rt, argument(ctx, 0) + 0x14u);
    if (child == 0u) {
        give(ctx, 0u);
        return;
    }
    const u32 table = word(rt, child);
    give(ctx, table);
    tail_call(ctx, word(rt, table + 8u), {child});
}

// Erases [first, end_of_range) from the buffer: moves the tail down and shrinks the length at +4 by the span in
// whole words. a0 = object, a1 = first, a2 = end of the erased range. Returns first.
void func_08C3D0C8(Runtime &rt, AllegrexContext &ctx) {
    const u32 object = argument(ctx, 0);
    const u32 first = argument(ctx, 1);
    const u32 second = argument(ctx, 2);
    GuestFrame frame(ctx, 0x10u);
    call(rt, ctx, guest::memmove, {first, second, word(rt, object + 4u) - second});
    const u32 span = (second - first) & ~3u;
    put(rt, object + 4u, word(rt, object + 4u) - span);
    give(ctx, first);
}

} // namespace st_08C31FB4
} // namespace gt::game

GT_DECOMP(0x08C31FB4u, gt::game::st_08C31FB4::func_08C31FB4, gt::ReturnKind::Word);
GT_DECOMP(0x08C37320u, gt::game::st_08C31FB4::func_08C37320, gt::ReturnKind::Word);
GT_DECOMP(0x08C38048u, gt::game::st_08C31FB4::func_08C38048, gt::ReturnKind::Word);
GT_DECOMP(0x08C38110u, gt::game::st_08C31FB4::func_08C38110, gt::ReturnKind::Word);
GT_DECOMP(0x08C381C8u, gt::game::st_08C31FB4::func_08C381C8, gt::ReturnKind::Word);
GT_DECOMP(0x08C384B8u, gt::game::st_08C31FB4::func_08C384B8, gt::ReturnKind::Word);
GT_DECOMP(0x08C3BDB0u, gt::game::st_08C31FB4::func_08C3BDB0, gt::ReturnKind::Word);
GT_DECOMP(0x08C3C1F4u, gt::game::st_08C31FB4::func_08C3C1F4, gt::ReturnKind::Word);
GT_DECOMP(0x08C3CEDCu, gt::game::st_08C31FB4::func_08C3CEDC, gt::ReturnKind::Word);
GT_DECOMP(0x08C3D0C8u, gt::game::st_08C31FB4::func_08C3D0C8, gt::ReturnKind::Word);
