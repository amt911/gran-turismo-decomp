// Structured rewrites of functions from 08B8AA60 on, in address order (each was a register-style body before; same address, same behaviour).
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

// Fills `count` 24-byte records at `destination` (argument 0) with copies of the record at `source` (argument 2): two words
// and a vector of 16-bit values at +8. A null record cursor is skipped.
void func_08B8AA60(Runtime &rt, AllegrexContext &ctx) {
    u32 destination = argument(ctx, 0);
    const u32 count = argument(ctx, 1);
    const u32 source = argument(ctx, 2);
    GuestFrame frame(ctx, 0x30u);
    for (u32 index = 0u; index != count; ++index, destination += 0x18u) {
        if (destination == 0u) continue;
        const u32 low = word(rt, source), high = word(rt, source + 4u);
        put(rt, destination, low);
        put(rt, destination + 4u, high);
        copy_vector_137(rt, ctx, destination + 8u, source + 8u, frame.at(0u));
    }
}

// Uninitialized copy of the 24-byte records [first, last) to `destination` (two words and a deep-copied vector at +8);
// returns the destination cursor after the last record.
void func_08B8AF08(Runtime &rt, AllegrexContext &ctx) {
    u32 source = argument(ctx, 0);
    const u32 last = argument(ctx, 1);
    u32 destination = argument(ctx, 2);
    GuestFrame frame(ctx, 0x30u);
    for (; source != last; source += 0x18u, destination += 0x18u) {
        if (destination == 0u) continue;
        const u32 high = word(rt, source + 4u), low = word(rt, source);
        put(rt, destination + 4u, high);
        put(rt, destination, low);
        copy_vector_137(rt, ctx, destination + 8u, source + 8u, frame.at(0u));
    }
    give(ctx, destination);
}

// Insertion step of a sort of 24-byte records: moves the records before `last` (argument 0) up while `record` (argument 1)
// sorts before them (keys in the vector at +8), then stores `record` in the hole.
void func_08B8AFE8(Runtime &rt, AllegrexContext &ctx) {
    u32 hole = argument(ctx, 0);
    const u32 record = argument(ctx, 1);
    {
        GuestFrame frame(ctx, 0x20u);
        u32 previous = hole - 0x18u;
        while (call(rt, ctx, 0x08B8A72Cu,
                    {word(rt, record + 8u), word(rt, record + 0xCu), word(rt, previous + 8u), word(rt, previous + 0xCu)}) != 0u) {
            const u32 low = word(rt, previous), high = word(rt, previous + 4u);
            put(rt, hole, low);
            put(rt, hole + 4u, high);
            const u32 target = hole + 8u;
            const u32 moved = previous + 8u;
            hole = previous;
            previous -= 0x18u;
            if (target != moved) call(rt, ctx, 0x08B8AD88u, {target, moved});
        }
    }
    const u32 low = word(rt, record), high = word(rt, record + 4u);
    put(rt, hole, low);
    put(rt, hole + 4u, high);
    give(ctx, low);
    if (hole + 8u != record + 8u) tail_call(ctx, 0x08B8AD88u, {hole + 8u, record + 8u});
}

// Unguarded partition of the 24-byte records from `begin` to `end` around the record `pivot` (argument 2); returns the
// first record of the upper part.
void func_08B8B4A4(Runtime &rt, AllegrexContext &ctx) {
    u32 begin = argument(ctx, 0);
    u32 end = argument(ctx, 1);
    const u32 pivot = argument(ctx, 2);
    GuestFrame frame(ctx, 0x40u);
    while (true) {
        while (call(rt, ctx, 0x08B8A72Cu,
                    {word(rt, begin + 8u), word(rt, begin + 0xCu), word(rt, pivot + 8u), word(rt, pivot + 0xCu)}) != 0u) {
            begin += 0x18u;
        }
        end -= 0x18u;
        while (call(rt, ctx, 0x08B8A72Cu,
                    {word(rt, pivot + 8u), word(rt, pivot + 0xCu), word(rt, end + 8u), word(rt, end + 0xCu)}) != 0u) {
            end -= 0x18u;
        }
        if (!(begin < end)) break;

        // Swap the two records through a temporary on the stack.
        const u32 kept_low = word(rt, begin), kept_high = word(rt, begin + 4u);
        put(rt, frame.at(8u), kept_low);
        put(rt, frame.at(0xCu), kept_high);
        copy_vector_137(rt, ctx, frame.at(0x10u), begin + 8u, frame.at(1u));
        const u32 low = word(rt, end), high = word(rt, end + 4u);
        put(rt, begin, low);
        put(rt, begin + 4u, high);
        if (begin != end) call(rt, ctx, 0x08B8AD88u, {begin + 8u, end + 8u});
        const u32 saved_low = word(rt, frame.at(8u)), saved_high = word(rt, frame.at(0xCu));
        put(rt, end, saved_low);
        put(rt, end + 4u, saved_high);
        if (end + 8u != frame.at(0x10u)) call(rt, ctx, 0x08B8AD88u, {end + 8u, frame.at(0x10u)});
        drop_vector_137(rt, ctx, frame.at(0x10u), frame.at(0u));
        begin += 0x18u;
    }
    give(ctx, begin);
}

// Calls the member function held at +0x14/+0x18 of `object` on `target` (argument 1), then the one held at +0x1C/+0x20 on
// the object the first returned. Bit 0 of the second word marks a virtual function; the rest adjusts `this`.
void func_08B8CBD4(Runtime &rt, AllegrexContext &ctx) {
    const u32 object = argument(ctx, 0);
    const u32 target = argument(ctx, 1);
    GuestFrame frame(ctx, 0x10u);
    const u32 first_adjust = word(rt, object + 0x18u);
    const u32 first_entry = word(rt, object + 0x14u);
    const u32 first_self = target + static_cast<u32>(signed_of(first_adjust) >> 1);
    u32 first_function = first_entry;
    u32 pending = 0u;
    if ((first_adjust & 1u) != 0u) {
        pending = word(rt, first_self) + first_entry;  // the vtable slot, left in the result register
        first_function = word(rt, pending);
    }
    give(ctx, pending);
    const u32 result = call(rt, ctx, first_function, {first_self, target, first_entry, first_function});

    const u32 second_adjust = word(rt, object + 0x20u);
    const u32 second_self = result + static_cast<u32>(signed_of(second_adjust) >> 1);
    u32 second_function;
    if ((second_adjust & 1u) != 0u) {
        const u32 offset = word(rt, object + 0x1Cu);
        second_function = word(rt, word(rt, second_self) + offset);
    } else {
        second_function = word(rt, object + 0x1Cu);
    }
    call_pointer(rt, ctx, second_function, {second_self, result});
}

// Inserts the two-byte element at `element` before `position` in the vector `self` {begin, end, capacity end}, growing the
// storage when it is full.
void func_08B8D1C8(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    const u32 position = argument(ctx, 1);
    const u32 element = argument(ctx, 2);
    GuestFrame frame(ctx, 0x30u);
    u32 end = word(rt, self + 4u);
    if (end != word(rt, self + 8u)) {
        if (end != 0u) {
            put8(rt, end, u8_at(rt, end - 2u));
            put8(rt, end + 1u, u8_at(rt, end - 1u));
            end = word(rt, self + 4u);
        }
        u32 to = end - 2u;
        const u32 distance = to - position;
        put(rt, self + 4u, end + 2u);
        const s32 moves = signed_of(distance) >> 1;
        const u32 low = u8_at(rt, element);
        const u32 high = u8_at(rt, element + 1u);
        u32 result = distance;
        for (s32 done = 0; done < moves; ++done, to -= 2u) {
            put8(rt, to, u8_at(rt, to - 2u));
            result = u8_at(rt, to - 1u);
            put8(rt, to + 1u, result);
        }
        put8(rt, position, low);
        put8(rt, position + 1u, high);
        give(ctx, result);
        return;
    }
    u32 begin = word(rt, self);
    u32 count = static_cast<u32>(signed_of(end - begin) >> 1);
    if (count == 0x7FFFFFFFu) {
        give(ctx, 0x7FFFFFFFu);
        call(rt, ctx, 0x08B5ADDCu, {0x08C9BA58u});
        count = given_high(ctx);
    }
    u32 bytes = 2u;
    if (count != 0u) {
        const u32 doubled = count * 2u;
        bytes = doubled < count ? 0xFFFFFFFEu : doubled * 2u;
    }
    const u32 storage = call(rt, ctx, guest::malloc, {bytes});
    begin = word(rt, self);
    u32 slot = call(rt, ctx, 0x08B8CFA8u, {begin, position, storage, frame.at(2u)});
    if (slot != 0u) {
        put8(rt, slot, u8_at(rt, element));
        put8(rt, slot + 1u, u8_at(rt, element + 1u));
    }
    slot += 2u;
    const u32 new_end = call(rt, ctx, 0x08B8CFA8u, {position, word(rt, self + 4u), slot, frame.at(1u)});
    call(rt, ctx, 0x08B8CF98u, {word(rt, self), word(rt, self + 4u), frame.at(0u)});
    const u32 old_storage = word(rt, self);
    if (old_storage != 0u) call(rt, ctx, guest::free, {old_storage});
    put(rt, self + 8u, storage + bytes);
    put(rt, self + 4u, new_end);
    put(rt, self, storage);
    give(ctx, storage + bytes);
}

// Destroys the 16-byte entries [first, last): releases the shared block at +0xC and then the one at +4 of each.
void func_08B8F680(Runtime &rt, AllegrexContext &ctx) {
    u32 entry = argument(ctx, 0);
    const u32 last = argument(ctx, 1);
    GuestFrame frame(ctx, 0x20u);
    for (; entry != last; entry += 0x10u) {
        release_block(rt, ctx, word(rt, entry + 0xCu));
        release_block(rt, ctx, word(rt, entry + 4u));
    }
}

// Uninitialized copy of the 16-byte entries (two shared pointers) [first, last) to argument 2; returns the end of the copy.
void func_08B8F7A0(Runtime &rt, AllegrexContext &ctx) {
    give(ctx, copy_shared_entries_137(rt, ctx, argument(ctx, 0), argument(ctx, 1), argument(ctx, 2)));
}

// Uninitialized copy of the 16-byte entries (two shared pointers) [first, last) to argument 2; returns the end of the copy.
void func_08B8FFA8(Runtime &rt, AllegrexContext &ctx) {
    give(ctx, copy_shared_entries_137(rt, ctx, argument(ctx, 0), argument(ctx, 1), argument(ctx, 2)));
}

// Uninitialized copy of the 16-byte entries (two shared pointers) [first, last) to argument 2; returns the end of the copy.
void func_08B9045C(Runtime &rt, AllegrexContext &ctx) {
    give(ctx, copy_shared_entries_137(rt, ctx, argument(ctx, 0), argument(ctx, 1), argument(ctx, 2)));
}

} // namespace st_08B8AA60
} // namespace gt::game

GT_DECOMP(0x08B8AA60u, gt::game::st_08B8AA60::func_08B8AA60, gt::ReturnKind::Word);
GT_DECOMP(0x08B8AF08u, gt::game::st_08B8AA60::func_08B8AF08, gt::ReturnKind::Word);
GT_DECOMP(0x08B8AFE8u, gt::game::st_08B8AA60::func_08B8AFE8, gt::ReturnKind::Word);
GT_DECOMP(0x08B8B4A4u, gt::game::st_08B8AA60::func_08B8B4A4, gt::ReturnKind::Word);
GT_DECOMP(0x08B8CBD4u, gt::game::st_08B8AA60::func_08B8CBD4, gt::ReturnKind::Word);
GT_DECOMP(0x08B8D1C8u, gt::game::st_08B8AA60::func_08B8D1C8, gt::ReturnKind::Word);
GT_DECOMP(0x08B8F680u, gt::game::st_08B8AA60::func_08B8F680, gt::ReturnKind::Word);
GT_DECOMP(0x08B8F7A0u, gt::game::st_08B8AA60::func_08B8F7A0, gt::ReturnKind::Word);
GT_DECOMP(0x08B8FFA8u, gt::game::st_08B8AA60::func_08B8FFA8, gt::ReturnKind::Word);
GT_DECOMP(0x08B9045Cu, gt::game::st_08B8AA60::func_08B9045C, gt::ReturnKind::Word);
