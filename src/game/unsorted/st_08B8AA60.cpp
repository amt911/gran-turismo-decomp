// Structured rewrites of functions from 08B8AA60 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/functions/08B3.hpp"
#include "gt/functions/08B5.hpp"
#include "gt/functions/08B8.hpp"
#include "gt/functions/08B9.hpp"
#include "gt/game/typed.hpp"
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_08B8AA60 {

using namespace gt::game::structured;

namespace {

// Copy-constructs at `vector` the vector of 16-bit values {begin, end, capacity end} found at `source`; returns its capacity end.
static u32 copy_vector_137(Runtime &rt, AllegrexContext &ctx, u32 vector, u32 source, u32 pad) {
    const u32 bytes = (word(rt, source + 4u) - word(rt, source)) & ~1u;
    put(rt, vector, 0u);
    put(rt, vector + 4u, 0u);
    put(rt, vector + 8u, 0u);
    const u32 storage = call(rt, ctx, 0x08A5BC20u, {bytes, 4u});
    const u32 capacity_end = storage + bytes;
    put(rt, vector, storage);
    put(rt, vector + 4u, storage);
    const u32 begin = word(rt, source);
    const u32 end = word(rt, source + 4u);
    put(rt, vector + 8u, capacity_end);
    const u32 filled_end = call(rt, ctx, 0x08B8A654u, {begin, end, storage, pad});
    put(rt, vector + 4u, filled_end);
    return capacity_end;
}

// Destroys the elements of the 16-bit vector at `vector` and frees its storage.
static void drop_vector_137(Runtime &rt, AllegrexContext &ctx, u32 vector, u32 pad) {
    call(rt, ctx, 0x08B8A644u, {word(rt, vector), word(rt, vector + 4u), pad});
    const u32 storage = word(rt, vector);
    const u32 bytes = static_cast<u32>(signed_of(word(rt, vector + 8u) - storage) >> 1) * 2u;
    give(ctx, storage);
    if (storage != 0u) call(rt, ctx, 0x08A5BC54u, {storage, bytes, 4u});
}

// Copy-constructs the 16-byte entries {value, block, value, block} of [source, end) at `destination`, retaining both blocks;
// a null destination cursor skips its entry. Returns the destination cursor after the last one.
static u32 copy_shared_entries_137(Runtime &rt, AllegrexContext &ctx, u32 source, u32 end, u32 destination) {
    for (; source != end; source += 0x10u, destination += 0x10u) {
        if (destination == 0u) continue;
        put(rt, destination, word(rt, source));
        const u32 first_block = word(rt, source + 4u);
        put(rt, destination + 4u, first_block);
        retain_block(rt, ctx, first_block);
        put(rt, destination + 8u, word(rt, source + 8u));
        const u32 second_block = word(rt, source + 0xCu);
        put(rt, destination + 0xCu, second_block);
        retain_block(rt, ctx, second_block);
    }
    return destination;
}

} // namespace

} // namespace st_08B8AA60
} // namespace gt::game

namespace gt::game {

using namespace structured;
using namespace st_08B8AA60;

// Fills `count` 24-byte records at `destination` (argument 0) with copies of the record at `source` (argument 2): two words
// and a vector of 16-bit values at +8. A null record cursor is skipped.
GT_FUNCTION(0x08B8AA60u, func_08B8AA60, Void, (Game &game, u32 destination, u32 count, u32 source)) {
    Frame frame(game, 0x30u);
    for (u32 index = 0u; index != count; ++index, destination += 0x18u) {
        if (destination == 0u) continue;
        const u32 low = word(game, source), high = word(game, source + 4u);
        put(game, destination, low);
        put(game, destination + 4u, high);
        copy_vector_137(game.rt, game.ctx, destination + 8u, source + 8u, frame.at(0u));
    }
}

// Uninitialized copy of the 24-byte records [first, last) to `destination` (two words and a deep-copied vector at +8);
// returns the destination cursor after the last record.
GT_FUNCTION(0x08B8AF08u, func_08B8AF08, Word, (Game &game, u32 source, u32 last, u32 destination)) {
    Frame frame(game, 0x30u);
    for (; source != last; source += 0x18u, destination += 0x18u) {
        if (destination == 0u) continue;
        const u32 high = word(game, source + 4u), low = word(game, source);
        put(game, destination + 4u, high);
        put(game, destination, low);
        copy_vector_137(game.rt, game.ctx, destination + 8u, source + 8u, frame.at(0u));
    }
    return destination;
}

// Insertion step of a sort of 24-byte records: moves the records before `last` (argument 0) up while `record` (argument 1)
// sorts before them (keys in the vector at +8), then stores `record` in the hole.
GT_FUNCTION(0x08B8AFE8u, func_08B8AFE8, Void, (Game &game, u32 hole, u32 record)) {
    {
        Frame frame(game, 0x20u);
        u32 previous = hole - 0x18u;
        while (func_08B8A72C(game, word(game, record + 8u), word(game, record + 0xCu), word(game, previous + 8u), word(game, previous + 0xCu)) != 0u) {
            const u32 low = word(game, previous), high = word(game, previous + 4u);
            put(game, hole, low);
            put(game, hole + 4u, high);
            const u32 target = hole + 8u;
            const u32 moved = previous + 8u;
            hole = previous;
            previous -= 0x18u;
            if (target != moved) func_08B8AD88(game, target, moved);
        }
    }
    const u32 low = word(game, record), high = word(game, record + 4u);
    put(game, hole, low);
    put(game, hole + 4u, high);
    if (hole + 8u != record + 8u) func_08B8AD88(game, hole + 8u, record + 8u);
}

// Unguarded partition of the 24-byte records from `begin` to `end` around the record `pivot` (argument 2); returns the
// first record of the upper part.
GT_FUNCTION(0x08B8B4A4u, func_08B8B4A4, Word, (Game &game, u32 begin, u32 end, u32 pivot)) {
    Frame frame(game, 0x40u);
    while (true) {
        while (func_08B8A72C(game, word(game, begin + 8u), word(game, begin + 0xCu), word(game, pivot + 8u), word(game, pivot + 0xCu)) != 0u) {
            begin += 0x18u;
        }
        end -= 0x18u;
        while (func_08B8A72C(game, word(game, pivot + 8u), word(game, pivot + 0xCu), word(game, end + 8u), word(game, end + 0xCu)) != 0u) {
            end -= 0x18u;
        }
        if (!(begin < end)) break;

        // Swap the two records through a temporary on the stack.
        const u32 kept_low = word(game, begin), kept_high = word(game, begin + 4u);
        put(game, frame.at(8u), kept_low);
        put(game, frame.at(0xCu), kept_high);
        copy_vector_137(game.rt, game.ctx, frame.at(0x10u), begin + 8u, frame.at(1u));
        const u32 low = word(game, end), high = word(game, end + 4u);
        put(game, begin, low);
        put(game, begin + 4u, high);
        if (begin != end) func_08B8AD88(game, begin + 8u, end + 8u);
        const u32 saved_low = word(game, frame.at(8u)), saved_high = word(game, frame.at(0xCu));
        put(game, end, saved_low);
        put(game, end + 4u, saved_high);
        if (end + 8u != frame.at(0x10u)) func_08B8AD88(game, end + 8u, frame.at(0x10u));
        drop_vector_137(game.rt, game.ctx, frame.at(0x10u), frame.at(0u));
        begin += 0x18u;
    }
    return begin;
}

// Calls the member function held at +0x14/+0x18 of `object` on `target` (argument 1), then the one held at +0x1C/+0x20 on
// the object the first returned. Bit 0 of the second word marks a virtual function; the rest adjusts `this`.
GT_FUNCTION(0x08B8CBD4u, func_08B8CBD4, Word, (Game &game, u32 object, u32 target)) {
    Frame frame(game, 0x10u);
    const u32 first_adjust = word(game, object + 0x18u);
    const u32 first_entry = word(game, object + 0x14u);
    const u32 first_self = target + static_cast<u32>(signed_of(first_adjust) >> 1);
    u32 first_function = first_entry;
    u32 pending = 0u;
    if ((first_adjust & 1u) != 0u) {
        pending = word(game, first_self) + first_entry;  // the vtable slot, left in the result register
        first_function = word(game, pending);
    }
    low_word_before(game, pending);
    const u32 result = call_address(game, first_function, {first_self, target, first_entry, first_function}).v0;

    const u32 second_adjust = word(game, object + 0x20u);
    const u32 second_self = result + static_cast<u32>(signed_of(second_adjust) >> 1);
    u32 second_function;
    if ((second_adjust & 1u) != 0u) {
        const u32 offset = word(game, object + 0x1Cu);
        second_function = word(game, word(game, second_self) + offset);
    } else {
        second_function = word(game, object + 0x1Cu);
    }
    return call_pointer(game, second_function, {second_self, result}).v0;
}

// Inserts the two-byte element at `element` before `position` in the vector `self` {begin, end, capacity end}, growing the
// storage when it is full.
GT_FUNCTION(0x08B8D1C8u, func_08B8D1C8, Void, (Game &game, u32 self, u32 position, u32 element)) {
    Frame frame(game, 0x30u);
    u32 end = word(game, self + 4u);
    if (end != word(game, self + 8u)) {
        if (end != 0u) {
            put8(game, end, u8_at(game, end - 2u));
            put8(game, end + 1u, u8_at(game, end - 1u));
            end = word(game, self + 4u);
        }
        u32 to = end - 2u;
        const u32 distance = to - position;
        put(game, self + 4u, end + 2u);
        const s32 moves = signed_of(distance) >> 1;
        const u32 low = u8_at(game, element);
        const u32 high = u8_at(game, element + 1u);
        u32 result = distance;
        for (s32 done = 0; done < moves; ++done, to -= 2u) {
            put8(game, to, u8_at(game, to - 2u));
            result = u8_at(game, to - 1u);
            put8(game, to + 1u, result);
        }
        put8(game, position, low);
        put8(game, position + 1u, high);
        return;
    }
    u32 begin = word(game, self);
    u32 count = static_cast<u32>(signed_of(end - begin) >> 1);
    if (count == 0x7FFFFFFFu) {
        const u64 both = func_08B5ADDC(game, 0x08C9BA58u);
        count = static_cast<u32>(both >> 32);
    }
    u32 bytes = 2u;
    if (count != 0u) {
        const u32 doubled = count * 2u;
        bytes = doubled < count ? 0xFFFFFFFEu : doubled * 2u;
    }
    const u32 storage = static_cast<u32>(gt_libc_malloc(game, bytes));
    begin = word(game, self);
    u32 slot = func_08B8CFA8(game, begin, position, storage);
    if (slot != 0u) {
        put8(game, slot, u8_at(game, element));
        put8(game, slot + 1u, u8_at(game, element + 1u));
    }
    slot += 2u;
    const u32 new_end = func_08B8CFA8(game, position, word(game, self + 4u), slot);
    func_08B8CF98(game, word(game, self), word(game, self + 4u));
    const u32 old_storage = word(game, self);
    if (old_storage != 0u) gt_libc_free(game, old_storage);
    put(game, self + 8u, storage + bytes);
    put(game, self + 4u, new_end);
    put(game, self, storage);
}

// Destroys the 16-byte entries [first, last): releases the shared block at +0xC and then the one at +4 of each.
GT_FUNCTION(0x08B8F680u, func_08B8F680, Void, (Game &game, u32 entry, u32 last, u32)) {
    Frame frame(game, 0x20u);
    for (; entry != last; entry += 0x10u) {
        release_block(game, word(game, entry + 0xCu));
        release_block(game, word(game, entry + 4u));
    }
}

// Uninitialized copy of the 16-byte entries (two shared pointers) [first, last) to argument 2; returns the end of the copy.
GT_FUNCTION(0x08B8F7A0u, func_08B8F7A0, Word, (Game &game, u32 a0, u32 a1, u32 a2)) {
    return copy_shared_entries_137(game.rt, game.ctx, a0, a1, a2);
}

// Uninitialized copy of the 16-byte entries (two shared pointers) [first, last) to argument 2; returns the end of the copy.
GT_FUNCTION(0x08B8FFA8u, func_08B8FFA8, Void, (Game &game, u32 a0, u32 a1, u32 a2)) {
    (void)(copy_shared_entries_137(game.rt, game.ctx, a0, a1, a2));
}

// Uninitialized copy of the 16-byte entries (two shared pointers) [first, last) to argument 2; returns the end of the copy.
GT_FUNCTION(0x08B9045Cu, func_08B9045C, Void, (Game &game, u32 a0, u32 a1, u32 a2)) {
    (void)(copy_shared_entries_137(game.rt, game.ctx, a0, a1, a2));
}

} // namespace gt::game
