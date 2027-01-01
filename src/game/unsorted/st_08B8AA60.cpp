// Structured rewrites of functions from 08B8AA60 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/globals/08C9B.hpp"
#include "gt/types/0882.hpp"
#include "gt/types/08B8.hpp"
#include "gt/types/shared.hpp"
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
GT_FUNCTION(0x08B8AA60u, uninitialized_fill_records, Void, (Game &game, Ptr<Object_08B8AA60> destination, u32 count, Ptr<Object_08B8AA60_2> source)) {
    GT_FRAME(0x30u);
    for (u32 index = 0u; index != count; ++index, ++destination) {
        if (destination == 0u) continue;
        const u32 low = source->low;
        const u32 high = source->high;
        destination->f0 = low;
        destination->high = high;
        copy_vector_137(game.rt, game.ctx, destination + 8u, source + 8u, frame.at(0u));
    }
}

// Uninitialized copy of the 24-byte records [first, last) to `destination` (two words and a deep-copied vector at +8);
// returns the destination cursor after the last record.
GT_FUNCTION(0x08B8AF08u, uninitialized_copy_records, Word, (Game &game, Ptr<Object_08B8AF08> source, u32 last, Ptr<Object_08B8AF08_2> destination)) {
    GT_FRAME(0x30u);
    for (; source != last; ++source, ++destination) {
        if (destination == 0u) continue;
        const u32 high = source->high;
        const u32 low = source->low;
        destination->high = high;
        destination->low = low;
        copy_vector_137(game.rt, game.ctx, destination + 8u, source + 8u, frame.at(0u));
    }
    return destination;
}

// Insertion step of a sort of 24-byte records: moves the records before `last` (argument 0) up while `record` (argument 1)
// sorts before them (keys in the vector at +8), then stores `record` in the hole.
GT_FUNCTION(0x08B8AFE8u, insert_record_unguarded_2, Void, (Game &game, Ptr<Object_08B8AFE8> hole, Ptr<Object_08B8AFE8_1> record)) {
    {
        GT_FRAME(0x20u);
        u32 previous = hole - 0x18u;
        while (is_lexicographically_less(game, pointer_cast<u16>(record->key.begin), record->key.end, pointer_cast<u16>(Ptr<Object_08B8AFE8>(previous)->range.begin), Ptr<Object_08B8AFE8>(previous)->range.end) != 0u) {
            const u32 low = Ptr<Object_08B8AFE8>(previous)->f0;
            const u32 high = Ptr<Object_08B8AFE8>(previous)->f4;
            hole->f0 = low;
            hole->f4 = high;
            const Ptr<Object_088219F8> target = address_of(hole->range);
            const Ptr<Object_088219F8> moved = address_of(Ptr<Object_08B8AFE8>(previous)->range);
            hole = previous;
            previous -= 0x18u;
            if (target != moved) assign_halfword_vector(game, target, moved);
        }
    }
    const u32 low = record->low;
    const u32 high = record->f4;
    hole->f0 = low;
    hole->f4 = high;
    if (hole + 8u != record + 8u) assign_halfword_vector(game, address_of(hole->range), address_of(record->key));
}

// Unguarded partition of the 24-byte records from `begin` to `end` around the record `pivot` (argument 2); returns the
// first record of the upper part.
GT_FUNCTION(0x08B8B4A4u, partition_records, Word, (Game &game, Ptr<Object_08B8B4A4> begin, u32 end, Ptr<Object_08B8B4A4_2> pivot)) {
    GT_FRAME(0x40u);
    GT_LOCAL(Object_088219F8, local_10, 0x10u);
    while (true) {
        while (is_lexicographically_less(game, pointer_cast<u16>(begin->f8.begin), begin->f8.end, pivot->begin, pivot->fC) != 0u) {
            ++begin;
        }
        end -= 0x18u;
        while (is_lexicographically_less(game, pivot->begin, pivot->fC, pointer_cast<u16>(Ptr<Object_08B8B4A4_1>(end)->f8.begin), Ptr<Object_08B8B4A4_1>(end)->f8.end) != 0u) {
            end -= 0x18u;
        }
        if (!(begin < end)) break;

        // Swap the two records through a temporary on the stack.
        const u32 kept_low = begin->kept_low;
        const u32 kept_high = begin->kept_high;
        put(game, frame.at(8u), kept_low);
        put(game, frame.at(0xCu), kept_high);
        copy_vector_137(game.rt, game.ctx, address_of(local_10), begin + 8u, frame.at(1u));
        const u32 low = Ptr<Object_08B8B4A4_1>(end)->f0;
        const u32 high = Ptr<Object_08B8B4A4_1>(end)->f4;
        begin->kept_low = low;
        begin->kept_high = high;
        if (begin != end) assign_halfword_vector(game, address_of(begin->f8), address_of(Ptr<Object_08B8B4A4_1>(end)->f8));
        const u32 saved_low = word(game, frame.at(8u));
        const u32 saved_high = word(game, frame.at(0xCu));
        Ptr<Object_08B8B4A4_1>(end)->f0 = saved_low;
        Ptr<Object_08B8B4A4_1>(end)->f4 = saved_high;
        if (end + 8u != address_of(local_10)) assign_halfword_vector(game, address_of(Ptr<Object_08B8B4A4_1>(end)->f8), &local_10);
        drop_vector_137(game.rt, game.ctx, address_of(local_10), frame.at(0u));
        ++begin;
    }
    return begin;
}

// Calls the member function held at +0x14/+0x18 of `object` on `target` (argument 1), then the one held at +0x1C/+0x20 on
// the object the first returned. Bit 0 of the second word marks a virtual function; the rest adjusts `this`.
GT_FUNCTION(0x08B8CBD4u, Class_08CBE9C8_call_chained_member_functions, Word, (Game &game, Ptr<Object_08B8CBD4> object, u32 target)) {
    GT_FRAME(0x10u);
    const u32 first_adjust = object->f18;
    const u32 first_entry = object->first_entry;
    const Ptr<Object_08B8CBD4_first_self> first_self = target + static_cast<u32>(signed_of(first_adjust) >> 1);
    u32 first_function = first_entry;
    Ptr<Object_08B8CBD4_pending> pending = 0u;
    if ((first_adjust & 1u) != 0u) {
        pending = first_self->method_table + first_entry;  // the vtable slot, left in the result register
        first_function = pending->f0;
    }
    low_word_before(game, pending);
    const u32 result = call_address(game, first_function, {first_self, target, first_entry, first_function}).v0;

    const u32 second_adjust = object->f20;
    const Ptr<Object_08B8CBD4_second_self> second_self = result + static_cast<u32>(signed_of(second_adjust) >> 1);
    u32 second_function;
    if ((second_adjust & 1u) != 0u) {
        const u32 offset = object->offset;
        second_function = word(game, second_self->method_table + offset);
    } else {
        second_function = object->offset;
    }
    return call_pointer(game, second_function, {second_self, result}).v0;
}

// Inserts the two-byte element at `element` before `position` in the vector `self` {begin, end, capacity end}, growing the
// storage when it is full.
GT_FUNCTION(0x08B8D1C8u, insert_byte_pair, Void, (Game &game, Ptr<Object_08B8D1C8> self, Ptr<Object_08B8D1C8_1> position, Ptr<Object_08B8D1C8_2> element)) {
    GT_FRAME(0x30u);
    Ptr<Object_08B8CF98_1> end = self->f4;
    if (end != self->capacity) {
        if (end != 0u) {
            end->f0 = u8_at(game, end - 2u);
            end->f1 = u8_at(game, end - 1u);
            end = self->f4;
        }
        u32 to = end - 2u;
        const u32 distance = to - position;
        self->f4 = end + 2u;
        const s32 moves = signed_of(distance) >> 1;
        const u32 low = element->low_byte;
        const u32 high = element->f1;
        u32 result = distance;
        for (s32 done = 0; done < moves; ++done, to -= 2u) {
            Ptr<Object_08B8D1C8_to>(to)->f0 = u8_at(game, to - 2u);
            result = u8_at(game, to - 1u);
            Ptr<Object_08B8D1C8_to>(to)->f1 = result;
        }
        position->low_byte = low;
        position->high_byte = high;
        return;
    }
    Ptr<Object_08B8CF98> begin = self->begin;
    u32 count = static_cast<u32>(signed_of(end - begin) >> 1);
    if (count == 0x7FFFFFFFu) {
        const u64 both = throw_length_error(game, text_08C9BA58);
        count = static_cast<u32>(both >> 32);
    }
    u32 bytes = 2u;
    if (count != 0u) {
        const u32 doubled = count * 2u;
        bytes = doubled < count ? 0xFFFFFFFEu : doubled * 2u;
    }
    const Ptr<Object_08B8CF98> storage = static_cast<u32>(gt_libc_malloc(game, bytes));
    begin = self->begin;
    Ptr<Object_08B8CF98> slot = func_08B8CFA8(game, pointer_cast<Object_08B8CFA8>(begin), position, storage);
    if (slot != 0u) {
        slot->f0 = element->low_byte;
        slot->f1 = element->f1;
    }
    ++slot;
    const Ptr<Object_08B8CF98_1> new_end = func_08B8CFA8(game, pointer_cast<Object_08B8CFA8>(position), self->f4, slot);
    func_08B8CF98(game, self->begin, self->f4);
    const Ptr<Object_08B8CF98> old_storage = self->begin;
    if (old_storage != 0u) gt_libc_free(game, old_storage);
    self->capacity = storage + bytes;
    self->f4 = new_end;
    self->begin = storage;
}

// Destroys the 16-byte entries [first, last): releases the shared block at +0xC and then the one at +4 of each.
GT_FUNCTION(0x08B8F680u, destroy_shared_entry_range, Void, (Game &game, Ptr<Object_08B8F680> entry, u32 last, u32)) {
    GT_FRAME(0x20u);
    for (; entry != last; ++entry) {
        release_block(game, entry->fC);
        release_block(game, entry->f4);
    }
}

// Uninitialized copy of the 16-byte entries (two shared pointers) [first, last) to argument 2; returns the end of the copy.
GT_FUNCTION(0x08B8F7A0u, uninitialized_copy_shared_entries, Word, (Game &game, u32 a0, u32 last, Ptr<Object_08B8F680> destination)) {
    return copy_shared_entries_137(game.rt, game.ctx, a0, last, destination);
}

// Uninitialized copy of the 16-byte entries (two shared pointers) [first, last) to argument 2; returns the end of the copy.
GT_FUNCTION(0x08B8FFA8u, uninitialized_copy_shared_entries_2, Void, (Game &game, Ptr<Object_088E884C_1> a0, Ptr<Object_08B8F680> last, u32 destination)) {
    (void)(copy_shared_entries_137(game.rt, game.ctx, a0, last, destination));
}

// Uninitialized copy of the 16-byte entries (two shared pointers) [first, last) to argument 2; returns the end of the copy.
GT_FUNCTION(0x08B9045Cu, uninitialized_copy_shared_entries_3, Void, (Game &game, u32 a0, u32 last, u32 destination)) {
    (void)(copy_shared_entries_137(game.rt, game.ctx, a0, last, destination));
}

} // namespace gt::game
