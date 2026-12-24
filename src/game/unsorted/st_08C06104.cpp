// Structured rewrites of functions from 08C06104 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_08C06104 {

using namespace gt::game::structured;

namespace {

// The member function stored at function when adjust is even, otherwise the virtual slot at (object + (adjust >> 1))[0] + function.
static u32 member_function_r423(Runtime &rt, u32 receiver, u32 adjust, u32 function) {
    if ((adjust & 1u) == 0u) return function;
    return word(rt, word(rt, receiver) + function);
}
// Releases the temporary string word at `block`: unless block == 0x08D74FD0, calls 0x08B60804(block - 4, -1) and, when that
// returns nothing positive, 0x08B8542C(block - 0xC, base).
static void release_string_r423(Runtime &rt, AllegrexContext &ctx, u32 block, u32 base) {
    if (block == 0x08D74FD0u) return;
    const u32 owner = block - 0xCu;
    if (signed_of(call(rt, ctx, 0x08B60804u, {block - 4u, 0xFFFFFFFFu})) > 0) return;
    call(rt, ctx, 0x08B8542Cu, {owner, base});
}

} // namespace

// Calls the member at self+0x14/+0x18 on holder[0] + (adjust >> 1) with (receiver, function), then the member at
// self+0x1C/+0x20 on its answer + (adjust >> 1) with (receiver, adjust), builds a string from the result at sp+4,
// assigns it to `out` and releases the temporary at sp+4. a0 = self, a1 = out, a2 = holder.
void func_08C06104(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    const u32 output = argument(ctx, 1);
    const u32 holder = argument(ctx, 2);
    GuestFrame frame(ctx, 0x20u);
    const u32 object = word(rt, holder);
    const u32 adjust = word(rt, self + 0x18u);
    const u32 function = word(rt, self + 0x14u);
    const u32 receiver = object + static_cast<u32>(signed_of(adjust) >> 1);
    const u32 answer = call_pointer(rt, ctx, member_function_r423(rt, receiver, adjust, function), {receiver, function});
    const u32 second_adjust = word(rt, self + 0x20u);
    const u32 second_function = word(rt, self + 0x1Cu);
    const u32 second_receiver = answer + static_cast<u32>(signed_of(second_adjust) >> 1);
    const u32 result = call_pointer(rt, ctx, member_function_r423(rt, second_receiver, second_adjust, second_function),
                                    {second_receiver, second_adjust});
    call(rt, ctx, 0x08B88F44u, {frame.at(4u), result});
    call(rt, ctx, 0x08BE9EECu, {frame.at(8u), frame.at(4u)});
    if (output != frame.at(8u)) call(rt, ctx, guest::holder_reset, {output, word(rt, frame.at(8u))});
    call(rt, ctx, guest::holder_destroy, {frame.at(8u)});
    release_string_r423(rt, ctx, word(rt, frame.at(4u)), frame.at(0u));
}

// Calls the member at self+0x14/+0x18 on object + (adjust >> 1) with (receiver, object, function), then tail-calls the
// member at self+0x24/+0x28 on its answer + (adjust >> 1) with (receiver, extra). a0 = self, a1 = object, a2 = extra.
void func_08C064C8(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    const u32 object = argument(ctx, 1);
    const u32 extra = argument(ctx, 2);
    u32 target;
    u32 receiver;
    {
        GuestFrame frame(ctx, 0x10u);
        const u32 adjust = word(rt, self + 0x18u);
        const u32 function = word(rt, self + 0x14u);
        const u32 first_receiver = object + static_cast<u32>(signed_of(adjust) >> 1);
        const u32 callee = member_function_r423(rt, first_receiver, adjust, function);
        const u32 answer = call_pointer(rt, ctx, callee, {first_receiver, object, function});
        const u32 second_adjust = word(rt, self + 0x28u);
        const u32 second_function = word(rt, self + 0x24u);
        receiver = answer + static_cast<u32>(signed_of(second_adjust) >> 1);
        if ((second_adjust & 1u) != 0u) {
            target = word(rt, word(rt, receiver) + second_function);
        } else {
            target = second_function;
        }
    }
    give(ctx, target);
    tail_call(ctx, target, {receiver, extra});
}

// Allocates a 0x14-byte object (0x08B62344) and initialises it (0x08C1A5EC) from the word at a0+0xC and the float at
// a0+0x18; returns the new object.
void func_08C1A760(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    GuestFrame frame(ctx, 0x10u);
    const u32 owner = word(rt, self + 0xCu);
    const u32 object = call(rt, ctx, 0x08B62344u, {0x14u});
    const float value = float_at(rt, self + 0x18u);
    call(rt, ctx, 0x08C1A5ECu, {object, owner}, {value});
    give(ctx, object);
}

// Inserts a copy of the 0xC-byte value at position in the vector {begin, end, capacity end}, doubling the storage when full.
void func_08C1FC90(Runtime &rt, AllegrexContext &ctx) {
    const u32 vector = argument(ctx, 0);
    const u32 position = argument(ctx, 1);
    const u32 value = argument(ctx, 2);
    GuestFrame frame(ctx, 0x30u);
    u32 end = word(rt, vector + 4u);
    if (end != word(rt, vector + 8u)) {
        if (end != 0u) {
            const u32 third = word(rt, end - 4u);
            const u32 second = word(rt, end - 8u);
            const u32 first = word(rt, end - 0xCu);
            put(rt, end + 8u, third);
            put(rt, end, first);
            put(rt, end + 4u, second);
            end = word(rt, vector + 4u);
        }
        const u32 last = end - 0xCu;
        const s32 moves = signed_of(last - position) / 12;
        put(rt, vector + 4u, end + 0xCu);
        const u32 third = word(rt, value + 8u);
        const u32 first = word(rt, value);
        const u32 second = word(rt, value + 4u);
        if (moves > 0) {
            u32 destination = last;
            for (s32 i = 0; i < moves; ++i) {
                const u32 source = destination - 0xCu;
                const u32 moved_first = word(rt, source);
                const u32 moved_second = word(rt, source + 4u);
                const u32 moved_third = word(rt, source + 8u);
                put(rt, destination, moved_first);
                put(rt, destination + 4u, moved_second);
                put(rt, destination + 8u, moved_third);
                destination = source;
            }
        }
        put(rt, position + 4u, second);
        put(rt, position, first);
        put(rt, position + 8u, third);
        give(ctx, first);
        return;
    }

    u32 size = static_cast<u32>(signed_of(end - word(rt, vector)) / 12);
    give(ctx, size);
    if (size == 0x15555555u) {
        call(rt, ctx, 0x08B5ADDCu, {0x08CB026Cu});
        size = given(ctx);
    }
    const u32 capacity = size == 0u ? 1u : size * 2u;
    const u32 bytes = size != 0u && capacity < size ? 0xFFFFFFFCu : capacity * 12u;
    const u32 storage = call(rt, ctx, 0x08A5BC20u, {bytes, 4u});
    const u32 slot = call(rt, ctx, 0x08C1FC50u, {word(rt, vector), position, storage, frame.at(2u)});
    if (slot != 0u) {
        const u32 third = word(rt, value + 8u);
        const u32 first = word(rt, value);
        const u32 second = word(rt, value + 4u);
        put(rt, slot + 8u, third);
        put(rt, slot, first);
        put(rt, slot + 4u, second);
    }
    const u32 new_end = call(rt, ctx, 0x08C1FC50u, {position, word(rt, vector + 4u), slot + 0xCu, frame.at(1u)});
    call(rt, ctx, 0x08C1FC40u, {word(rt, vector), word(rt, vector + 4u), frame.at(0u)});
    const u32 begin = word(rt, vector);
    const s32 words = signed_of(word(rt, vector + 8u) - begin) >> 2;
    if (begin != 0u) call(rt, ctx, 0x08A5BC54u, {begin, static_cast<u32>(words) * 4u, 4u});
    put(rt, vector + 8u, storage + bytes);
    put(rt, vector + 4u, new_end);
    put(rt, vector, storage);
    give(ctx, storage + bytes);
}

// Reserves room for a1 words in the vector a0 {begin, end, capacity end}: more than 0x3FFFFFFF elements reports through
// 0x08B5ADDC(0x08CB02C0); when the capacity is smaller it allocates a new block (0x08A5BC20), moves the elements
// (0x08B856F4), destroys the old range (0x08B856B0), frees the old block (0x08A5BC54) and stores the new pointers.
void func_08C219C4(Runtime &rt, AllegrexContext &ctx) {
    const u32 vector = argument(ctx, 0);
    const u32 count = argument(ctx, 1);
    GuestFrame frame(ctx, 0x30u);
    if (0x3FFFFFFFu < count) call(rt, ctx, 0x08B5ADDCu, {0x08CB02C0u});
    const u32 begin = word(rt, vector);
    const u32 capacity = static_cast<u32>(signed_of(word(rt, vector + 8u) - begin) >> 2);
    give(ctx, capacity < count ? 1u : 0u);
    if (!(capacity < count)) return;
    const u32 end = word(rt, vector + 4u);
    const u32 bytes = count << 2;
    const u32 size_words = static_cast<u32>(signed_of(end - begin) >> 2);
    const u32 fresh = call(rt, ctx, 0x08A5BC20u, {bytes, 4u});
    call(rt, ctx, 0x08B856F4u, {begin, end, fresh, frame.at(0x0u)});
    call(rt, ctx, 0x08B856B0u, {word(rt, vector), word(rt, vector + 4u), frame.at(0x1u)});
    const u32 old = word(rt, vector);
    const u32 old_words = static_cast<u32>(signed_of(word(rt, vector + 8u) - old) >> 2);
    if (old != 0u) call(rt, ctx, 0x08A5BC54u, {old, old_words << 2, 4u});
    const u32 new_end = fresh + (size_words << 2);
    put(rt, vector + 8u, fresh + bytes);
    put(rt, vector + 4u, new_end);
    put(rt, vector, fresh);
    give(ctx, new_end);
}

// Builds a 0x24-byte object for `owner` (second argument), copies into it the two words of `range` (third) and of `pair`
// (fourth), wraps it in a holder and hands that holder to the first argument.
void func_08C28418(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    const u32 owner = argument(ctx, 1);
    const u32 range = argument(ctx, 2);
    const u32 pair = argument(ctx, 3);
    GuestFrame frame(ctx, 0x40u);
    const u32 range_second = word(rt, range + 4u);
    const u32 range_first = word(rt, range);
    const u32 pair_first = word(rt, pair);
    const u32 pair_second = word(rt, pair + 4u);
    const u32 object = call(rt, ctx, 0x08A5BC20u, {0x24u, 4u});
    call(rt, ctx, 0x08A80214u, {object, owner});
    put(rt, object, 0x08CD4180u);
    u32 function = range_first;
    u32 second_field = range_second;
    if (range_first == 0x08B867ACu) {
        if (range_second == 0u) {
            function = 0x08B867ACu;
            second_field = 0u;
        } else if (range_first == 0u) {
            function = 0x08B867ACu;
        }
    }
    put(rt, object + 0x18u, second_field);
    put(rt, object + 0x14u, function);
    put(rt, object + 0x20u, pair_second);
    put(rt, object + 0x1Cu, pair_first);
    put(rt, frame.at(0u), object);
    call(rt, ctx, 0x08A5D414u, {frame.at(4u), frame.at(0u), function, 0x08B84000u});
    call(rt, ctx, 0x08A7C5C8u, {self, frame.at(4u)});
    call(rt, ctx, guest::holder_destroy, {frame.at(4u)});
}

} // namespace st_08C06104
} // namespace gt::game

GT_DECOMP(0x08C06104u, gt::game::st_08C06104::func_08C06104, gt::ReturnKind::Word);
GT_DECOMP(0x08C064C8u, gt::game::st_08C06104::func_08C064C8, gt::ReturnKind::Word);
GT_DECOMP(0x08C1A760u, gt::game::st_08C06104::func_08C1A760, gt::ReturnKind::Word);
GT_DECOMP(0x08C1FC90u, gt::game::st_08C06104::func_08C1FC90, gt::ReturnKind::Word);
GT_DECOMP(0x08C219C4u, gt::game::st_08C06104::func_08C219C4, gt::ReturnKind::Word);
GT_DECOMP(0x08C28418u, gt::game::st_08C06104::func_08C28418, gt::ReturnKind::Word);
