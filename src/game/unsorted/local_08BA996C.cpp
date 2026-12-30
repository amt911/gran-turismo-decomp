// Functions that share the helpers of this file.
#include "gt/globals/08CA0.hpp"
#include "gt/types/shared.hpp"
#include "gt/functions/08B3.hpp"
#include "gt/functions/08B5.hpp"
#include "gt/functions/08BA.hpp"
#include "gt/game/typed.hpp"

namespace gt::game {

using namespace structured;

namespace {

u32 shared_release(Game &game, u32 control) {
    const u32 strong = word(game, control + 4u);
    put(game, control + 4u, strong - 1u);
    if (strong != 1u) return 1u;
    call_pointer(game, word(game, word(game, control) + 8u), {control});
    const u32 weak = word(game, control + 8u);
    put(game, control + 8u, weak - 1u);
    if (weak != 1u) return 1u;
    return call_pointer(game, word(game, word(game, control) + 0xCu), {control}).v0;
}

void shared_assign(Game &game, u32 dest, u32 source) {
    const u32 object = word(game, source);
    const u32 previous = word(game, dest + 4u);
    put(game, dest, object);
    const u32 control = word(game, source + 4u);
    if (control == previous) return;
    if (control != 0u) {
                           put(game, control + 4u, word(game, control + 4u) + 1u);
                       }
    if (previous != 0u) shared_release(game, previous);
    put(game, dest + 4u, control);
}

struct HolderVectorHelpers {
    u32 copy_tail;           // 0x08BA9338: copies [a0, a1) to a2
    u32 fill_range;          // 0x08BA9388: assigns the holder at a2 to [a0, a1)
    u32 destroy_holder;      // 0x0888879C: releases the holder at a0
    u32 move_backward;       // 0x08BA91F8
    u32 move_forward;        // 0x08BA9248
    u32 copy_uninitialized;  // 0x08BA92E8
    u32 fill_uninitialized;  // 0x08BA9298
    u32 destroy_range;       // 0x08B8E594
};

void holder_vector_insert(Game &game, u32 vector, u32 position, u32 count, u32 value, const HolderVectorHelpers &h, u32 length_message) {
    constexpr u32 kMaxHolders = 0x1FFFFFFFu;
    constexpr u32 kNoBytes = 0xFFFFFFF8u;
    constexpr s32 kHolderShift = 3;
    constexpr u32 kHolderSize = 8u;
    GT_FRAME(0x60u);
    if (count == 0u) return;  // v0 is left as it came in
    const u32 end = word(game, vector + 4u);
    if (static_cast<u32>((static_cast<s32>(word(game, vector + 8u) - end) >> kHolderShift)) < count) {
        // No room: size + max(size, count) holders, then three range copies.
        const u32 begin = word(game, vector);
        const s32 size = (static_cast<s32>(end - begin) >> kHolderShift);
        if (kMaxHolders - static_cast<u32>(size) < count) {
            put(game, frame.at(8u), static_cast<u32>(size));
            throw_length_error(game, length_message);
            return;
        }
        const u32 more = static_cast<u32>(size) >= count ? static_cast<u32>(size) : count;  // movz picks the larger
        const u32 grown = static_cast<u32>(size) + more;
        u32 bytes = kNoBytes;
        u32 fresh = 0u;
        bool allocate = true;
        if (grown >= static_cast<u32>(size)) {
            bytes = grown << kHolderShift;
            allocate = grown != 0u;
        }
        if (allocate) fresh = static_cast<u32>(gt_libc_malloc(game, bytes));
        const u32 original_begin = word(game, vector);
        const u32 filled_to = call_address(game, h.copy_uninitialized, {original_begin, position, fresh, frame.at(3u)}).v0;
        call_address(game, h.fill_uninitialized, {filled_to, count, value, frame.at(2u)});
        const u32 copied_to = call_address(game, h.copy_uninitialized, {position, word(game, vector + 4u), filled_to + count * kHolderSize, frame.at(1u)}).v0;
        const u32 end_before = word(game, vector + 4u);
        const u32 begin_for_destroy = word(game, vector);
        call_address(game, h.destroy_range, {begin_for_destroy, end_before, frame.at(0u)});
        const u32 begin_after = word(game, vector);
        if (begin_after != 0u) gt_libc_free(game, begin_after);
        const u32 new_end = fresh + bytes;
        put(game, vector + 8u, new_end);
        put(game, vector + 4u, copied_to);
        put(game, vector, fresh);
        return;
    }
    // Room: a retained copy of the value on the frame, then either a backward shift or a move out and a fill.
    const u32 object = word(game, value);
    const u32 control = word(game, value + 4u);
    put(game, frame.at(0xCu), object);
    put(game, frame.at(0x10u), control);
    if (control != 0u) {
                           put(game, control + 4u, word(game, control + 4u) + 1u);
                       }
    const u32 end_now = word(game, vector + 4u);
      // subu v0, t0, s6
    const u32 after = static_cast<u32>((static_cast<s32>(end_now - position) >> kHolderShift));
    if (count < after) {
        call_address(game, h.copy_tail, {end_now - count * kHolderSize, end_now, end_now, frame.at(6u)});
        const u32 source = end_now - count * kHolderSize;
        const s32 moves = (static_cast<s32>(source - position) >> kHolderShift);
        put(game, vector + 4u, word(game, vector + 4u) + count * kHolderSize);
        for (s32 index = 0; index < moves; ++index) {
            const u32 step = (static_cast<u32>(index) + 1u) * kHolderSize;
            shared_assign(game, end_now - step, source - step);
        }
        call_address(game, h.fill_range, {position, position + count * kHolderSize, frame.at(0xCu)});
    } else {
        call_address(game, h.move_backward, {end_now, count - after, frame.at(0xCu), frame.at(5u)});
        const u32 moved = word(game, vector + 4u) + (count - after) * kHolderSize;
        put(game, vector + 4u, moved);
        call_address(game, h.move_forward, {position, end_now, moved, frame.at(4u)});
        const u32 moved_again = word(game, vector + 4u) + after * kHolderSize;
        put(game, vector + 4u, moved_again);
        call_address(game, h.fill_range, {position, end_now, frame.at(0xCu)});
    }
    call_address(game, h.destroy_holder, {frame.at(0xCu)});
}

} // namespace

// puts `count` copies of the holder `value` into `vector` at `position`
GT_FUNCTION(0x08BA996Cu, insert_vector_copies_2, Void, (Game &game, Ptr<Object_08B8EA8C> vector, Ptr<Object_08BA7AC8_1> position, u32 count, Ptr<Object_08BA996C_3> value)) {
    holder_vector_insert(game, vector, position, count, value, HolderVectorHelpers{0x08BA9338u, 0x08BA9388u, 0x0888879Cu, 0x08BA91F8u, 0x08BA9248u,
                                             0x08BA92E8u, 0x08BA9298u, 0x08B8E594u}, text_08CA0740);
}

} // namespace gt::game
