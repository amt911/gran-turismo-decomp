// Structured rewrites of functions from 08B862D8 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_08B862D8 {

using namespace gt::game::structured;

// Destructor of an object (a0 = object): sets vtable 0x08CB7218, releases the string representation at +0x14 unless it is the
// shared empty one (0x08D74FD0), and frees the object with 0x08A780B0. Returns its answer in v0.
void func_08B862D8(Runtime &rt, AllegrexContext &ctx) {
    const u32 object = argument(ctx, 0);
    GuestFrame frame(ctx, 0x20u);
    const u32 data = word(rt, object + 0x14u);
    const u32 representation = data - 0xCu;
    put(rt, object, 0x08CB7218u);
    if (representation != 0x08D74FD0u) {
        const s32 remaining = signed_of(call(rt, ctx, 0x08B60804u, {data - 4u, 0xFFFFFFFFu}));
        if (remaining <= 0) call(rt, ctx, 0x08B8542Cu, {representation, frame.at(0u)});
    }
    call(rt, ctx, 0x08A780B0u, {object});
}

// Runs 0x08A535A4(a0, &holder, a2, a3, t0) with a stack holder built by 0x08A69B3C and released by 0x08A69D68.
// Returns whatever the last call leaves in v0.
void func_08B86BE8(Runtime &rt, AllegrexContext &ctx) {
    const u32 first = argument(ctx, 0);
    const u32 third = argument(ctx, 2);
    const u32 fourth = argument(ctx, 3);
    const u32 fifth = argument(ctx, 4);
    GuestFrame frame(ctx, 0x30u);
    const u32 holder = frame.at(0u);
    call(rt, ctx, 0x08A69B3Cu, {holder});
    call(rt, ctx, 0x08A535A4u, {first, holder, third, fourth, fifth});
    call(rt, ctx, 0x08A69D68u, {holder});
}

// Forwards the call to the object at a0+0x38: its vtable method at +0x124 (checked with 0x08A5BB7C when null), tail call.
// A null holder only calls the check and then continues with the null pointer, as the asm does.
void func_08B86CA8(Runtime &rt, AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x10u);
    const u32 holder = word(rt, argument(ctx, 0) + 0x38u);
    if (holder == 0u) call(rt, ctx, 0x08A5BB7Cu, {0x08C97DC4u});
    const u32 method = word(rt, word(rt, holder) + 0x124u);
    tail_call(ctx, method, {holder});
}

// Forwards the call to the object at a0+0x14: its vtable method at +0x120 (checked with 0x08A5BB7C when null), tail call.
void func_08B86D74(Runtime &rt, AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x10u);
    const u32 object = word(rt, argument(ctx, 0) + 0x14u);
    if (object == 0u) call(rt, ctx, 0x08A5BB7Cu, {0x08C97DC4u});
    const u32 method = word(rt, word(rt, object) + 0x120u);
    tail_call(ctx, method, {object});
}

// Tail call of the vtable method at +0xA0 of the object a0.
void func_08B87544(Runtime &rt, AllegrexContext &ctx) {
    const u32 object = argument(ctx, 0);
    const u32 method = word(rt, word(rt, object) + 0xA0u);
    tail_call(ctx, method, {object});
}

// Builds a 0x1C-byte record (0x08A5BC20, 0x08A98220) with table 0x08CB8CE8, stores a3 at +0x14 and t0 at +0x18, then
// passes it to 0x08A7C5C8(a0, &slot) with a shared pointer slot built by 0x08A5D414 and released by 0x08A5B9EC.
void func_08B8782C(Runtime &rt, AllegrexContext &ctx) {
    const u32 owner = argument(ctx, 0);
    const u32 count = argument(ctx, 3);
    const u32 extra = argument(ctx, 4);
    GuestFrame frame(ctx, 0x30u);
    const u32 scratch = frame.at(8u);
    const u32 slot = frame.at(4u);
    call(rt, ctx, 0x08A69B3Cu, {scratch});
    const u32 object = call(rt, ctx, 0x08A5BC20u, {0x1Cu, 4u});
    call(rt, ctx, 0x08A98220u, {object, scratch});
    put(rt, object, 0x08CB8CE8u);
    put(rt, object + 0x14u, count);
    put(rt, object + 0x18u, extra);
    call(rt, ctx, 0x08A69D68u, {scratch});
    put(rt, frame.at(0u), object);
    call(rt, ctx, 0x08A5D414u, {slot, frame.at(0u)});
    call(rt, ctx, 0x08A7C5C8u, {owner, slot});
    call(rt, ctx, 0x08A5B9ECu, {slot});
}

// Destructor of an object (a0 = object): stores vtable 0x08CBAF98, destroys the members at +0x34, +0x30, +0x2C, +0x28, +0x24,
// +0x20 and +0x14 with 0x08A5B9EC, then tail-calls 0x08A780B0(object).
void func_08B88374(Runtime &rt, AllegrexContext &ctx) {
    const u32 object = argument(ctx, 0);
    {
        GuestFrame frame(ctx, 0x10u);
        put(rt, object, 0x08CBAF98u);
        for (const u32 offset : {0x34u, 0x30u, 0x2Cu, 0x28u, 0x24u, 0x20u, 0x14u}) {
            call(rt, ctx, 0x08A5B9ECu, {object + offset});
        }
    }
    tail_call(ctx, 0x08A780B0u, {object});
}

// Allocates a 0x14-byte object (0x08B62344) and initializes it with 0x08B88CD4(object, a0+0xC, a0+0x18); returns the object.
void func_08B88D14(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    GuestFrame frame(ctx, 0x10u);
    const u32 owner = word(rt, self + 0xCu);
    const u32 object = call(rt, ctx, 0x08B62344u, {0x14u});
    call(rt, ctx, 0x08B88CD4u, {object, owner, word(rt, self + 0x18u)});
    give(ctx, object);
}

// Appends the string a1 to the string a0 (byte strings stored with their length at data-0xC, capacity at data-8, reference
// count at data-4): nothing for an empty a1; reserves with 0x08B864EC when capacity is short or the string is shared; copies
// the bytes (in place for one, else 0x08B79A88), clears the count, stores the new length and the terminator. Returns a0.
void func_08B89054(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    const u32 other = argument(ctx, 1);
    GuestFrame frame(ctx, 0x20u);
    const u32 length = word(rt, word(rt, other) - 0xCu);
    if (length != 0u) {
        u32 source = word(rt, other);
        u32 data = word(rt, self);
        const u32 old_length = word(rt, data - 0xCu);
        const u32 capacity = word(rt, data - 8u);
        const u32 total = length + old_length;
        bool reserve = capacity < total;
        if (!reserve && signed_of(word(rt, data - 4u)) > 0) reserve = true;
        if (reserve) {
            call(rt, ctx, 0x08B864ECu, {self, total});
            source = word(rt, other);
            data = word(rt, self);
        }
        const u32 current = word(rt, data - 0xCu);
        const u32 end = data + current;
        if (length == 1u) {
            put8(rt, end, u8_at(rt, source));
        } else {
            call(rt, ctx, 0x08B79A88u, {end, source, length});
        }
        const u32 representation = word(rt, self);
        put(rt, representation - 4u, 0u);
        put(rt, representation - 0xCu, total);
        put8(rt, representation + total, u8_at(rt, 0x08CB7430u));
    }
    give(ctx, self);
}

// Copies 32-byte elements from [a0, a1) to a2 (each through 0x0896418C, plus the word at +0x10) when a2 is non-null.
// Returns the advanced destination.
void func_08B89238(Runtime &rt, AllegrexContext &ctx) {
    const u32 begin = argument(ctx, 0);
    const u32 end = argument(ctx, 1);
    u32 destination = argument(ctx, 2);
    GuestFrame frame(ctx, 0x10u);
    for (u32 source = begin; source != end; source += 0x20u, destination += 0x20u) {
        if (destination != 0u) {
            call(rt, ctx, 0x0896418Cu, {destination, source});
            put(rt, destination + 0x10u, word(rt, source + 0x10u));
        }
    }
    give(ctx, destination);
}

// Introsort loop over 24-byte elements {word, word, vector at +8} compared by their vectors (0x08B8A72C):
// [a0, a1) with depth a2. Up to 16 elements returns 1; at depth 0 falls back to heap sort 0x08B8BC08; otherwise copies the
// median of first/middle/last to a frame element, partitions with 0x08B8B4A4, frees the copy, recurses on the upper part
// with depth - 1 and loops on the lower one. a3 is only passed through (v0 at the heap sort fallback).
void func_08B8BF44(Runtime &rt, AllegrexContext &ctx) {
    const u32 first = argument(ctx, 0);
    u32 last = argument(ctx, 1);
    const u32 limit = argument(ctx, 2);
    const u32 extra = argument(ctx, 3);
    GuestFrame frame(ctx, 0x60u);
    const auto count_between = [](u32 high, u32 low) {
        return static_cast<u32>(signed_of(high - low) >> 3) * 0xAAAAAAABu;
    };
    u32 count = count_between(last, first);
    if (signed_of(count) < 17) {
        give(ctx, 1u);
        return;
    }
    if (limit == 0u) {
        call(rt, ctx, 0x08B8BC08u, {first, last, last, extra});
        return;
    }
    const auto less = [&](u32 left, u32 right) {
        return call(rt, ctx, 0x08B8A72Cu, {word(rt, left + 8u), word(rt, left + 0xCu), word(rt, right + 8u), word(rt, right + 0xCu)}) != 0u;
    };
    u32 depth = limit;
    u32 iterations = 0u;
    for (;;) {
        const u32 half = static_cast<u32>(signed_of(count + (count >> 31)) >> 1);
        const u32 middle = first + half * 24u;
        const u32 tail = last - 0x18u;
        --depth;
        u32 pivot;
        if (less(first, middle)) {
            if (less(middle, tail)) pivot = middle;
            else if (less(first, tail)) pivot = tail;
            else pivot = first;
        } else {
            if (less(first, tail)) pivot = first;
            else if (less(middle, tail)) pivot = tail;
            else pivot = middle;
        }
        const u32 pivot_copy = frame.at(8u);
        put(rt, pivot_copy + 4u, word(rt, pivot + 4u));
        put(rt, pivot_copy, word(rt, pivot));
        const u32 bytes = (word(rt, pivot + 0xCu) - word(rt, pivot + 8u)) & ~1u;
        const u32 block = call(rt, ctx, 0x08A5BC20u, {bytes, 4u});
        const u32 capacity = block + bytes;
        const u32 vector = frame.at(0x10u);
        put(rt, vector, block);
        put(rt, vector + 4u, block);
        put(rt, vector + 8u, capacity);
        const u32 end = call(rt, ctx, 0x08B8A654u, {word(rt, pivot + 8u), word(rt, pivot + 0xCu), block, frame.at(1u)});
        put(rt, vector + 4u, end);
        const u32 split = call(rt, ctx, 0x08B8B4A4u, {first, last, pivot_copy, capacity});
        call(rt, ctx, 0x08B8A644u, {word(rt, vector), word(rt, vector + 4u), frame.at(0u)});
        const u32 begin = word(rt, vector);
        if (begin != 0u) {
            const u32 size = static_cast<u32>(signed_of(word(rt, vector + 8u) - begin) >> 1) << 1;
            call(rt, ctx, 0x08A5BC54u, {begin, size, 4u});
        }
        call(rt, ctx, 0x08B8BF44u, {split, last, depth, split});
        count = count_between(split, first);
        last = split;
        give(ctx, count);
        if (signed_of(count) < 17) return;
        ++iterations;
        if (limit == iterations) {
            call(rt, ctx, 0x08B8BC08u, {first, last, last, split});
            return;
        }
    }
}

// Finds the first position in [first, last) where the needle [needle, needle_end) matches under predicate(position, needle)
// (t0, non-zero on match). A one-character needle is a plain scan; a longer one scans for the first character, then checks
// the rest and retries after that match. Returns the position found, or last.
void func_08B8D5D8(Runtime &rt, AllegrexContext &ctx) {
    const u32 first = argument(ctx, 0);
    const u32 last = argument(ctx, 1);
    const u32 needle = argument(ctx, 2);
    const u32 needle_end = argument(ctx, 3);
    const u32 predicate = argument(ctx, 4);
    GuestFrame frame(ctx, 0x40u);
    if (first == last || needle == needle_end) {
        give(ctx, first);
        return;
    }
    if (needle_end == needle + 1u) {
        u32 position = first;
        while (call_pointer(rt, ctx, predicate, {position, needle}) == 0u) {
            ++position;
            if (position == last) break;
        }
        give(ctx, position);
        return;
    }
    u32 candidate = first;
    for (;;) {
        // scan for the first character
        while (call_pointer(rt, ctx, predicate, {candidate, needle}) == 0u) {
            ++candidate;
            if (candidate == last) {
                give(ctx, candidate);
                return;
            }
        }
        // the first character is tested again; a failure walks on
        for (;;) {
            if (call_pointer(rt, ctx, predicate, {candidate, needle}) != 0u) break;
            ++candidate;
            if (candidate == last) {
                give(ctx, candidate);
                return;
            }
        }
        if (candidate == last) {
            give(ctx, candidate);
            return;
        }
        const u32 after = candidate + 1u;
        if (after == last) {
            give(ctx, last);
            return;
        }
        put(rt, frame.at(0u), after);
        const u32 stop = (needle_end - (needle + 1u)) + after - 1u;
        put(rt, frame.at(4u), stop);
        u32 position = after;
        u32 character = needle + 1u;
        bool matched = true;
        for (;;) {
            if (call_pointer(rt, ctx, predicate, {position, character}) == 0u) {
                matched = false;
                break;
            }
            if (position == word(rt, frame.at(4u))) break;
            ++position;
            ++character;
            if (position == last) {
                give(ctx, last);
                return;
            }
        }
        if (!matched) {
            candidate = word(rt, frame.at(0u));
            continue;
        }
        give(ctx, candidate);
        return;
    }
}

} // namespace st_08B862D8
} // namespace gt::game

GT_DECOMP(0x08B862D8u, gt::game::st_08B862D8::func_08B862D8, gt::ReturnKind::Word);
GT_DECOMP(0x08B86BE8u, gt::game::st_08B862D8::func_08B86BE8, gt::ReturnKind::Word);
GT_DECOMP(0x08B86CA8u, gt::game::st_08B862D8::func_08B86CA8, gt::ReturnKind::Word);
GT_DECOMP(0x08B86D74u, gt::game::st_08B862D8::func_08B86D74, gt::ReturnKind::Word);
GT_DECOMP(0x08B87544u, gt::game::st_08B862D8::func_08B87544, gt::ReturnKind::Word);
GT_DECOMP(0x08B8782Cu, gt::game::st_08B862D8::func_08B8782C, gt::ReturnKind::Word);
GT_DECOMP(0x08B88374u, gt::game::st_08B862D8::func_08B88374, gt::ReturnKind::Word);
GT_DECOMP(0x08B88D14u, gt::game::st_08B862D8::func_08B88D14, gt::ReturnKind::Word);
GT_DECOMP(0x08B89054u, gt::game::st_08B862D8::func_08B89054, gt::ReturnKind::Word);
GT_DECOMP(0x08B89238u, gt::game::st_08B862D8::func_08B89238, gt::ReturnKind::Word);
GT_DECOMP(0x08B8BF44u, gt::game::st_08B862D8::func_08B8BF44, gt::ReturnKind::Word);
GT_DECOMP(0x08B8D5D8u, gt::game::st_08B862D8::func_08B8D5D8, gt::ReturnKind::Word);
