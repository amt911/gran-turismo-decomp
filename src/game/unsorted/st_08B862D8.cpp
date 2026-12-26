// Structured rewrites of functions from 08B862D8 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/functions/0896.hpp"
#include "gt/functions/08A5.hpp"
#include "gt/functions/08A6.hpp"
#include "gt/functions/08A7.hpp"
#include "gt/functions/08A9.hpp"
#include "gt/functions/08B6.hpp"
#include "gt/functions/08B7.hpp"
#include "gt/functions/08B8.hpp"
#include "gt/game/typed.hpp"
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {

using namespace structured;

// Destructor of an object (a0 = object): sets vtable 0x08CB7218, releases the string representation at +0x14 unless it is the
// shared empty one (0x08D74FD0), and frees the object with 0x08A780B0. Returns its answer in v0.
GT_FUNCTION(0x08B862D8u, func_08B862D8, Word, (Game &game, u32 object)) {
    Frame frame(game, 0x20u);
    const u32 data = word(game, object + 0x14u);
    const u32 representation = data - 0xCu;
    put(game, object, 0x08CB7218u);
    if (representation != 0x08D74FD0u) {
        const s32 remaining = signed_of(func_08B60804(game, data - 4u, 0xFFFFFFFFu));
        if (remaining <= 0) func_08B8542C(game, representation);
    }
    return func_08A780B0(game, object);
}

// Runs 0x08A535A4(a0, &holder, a2, a3, t0) with a stack holder built by 0x08A69B3C and released by 0x08A69D68.
// Returns whatever the last call leaves in v0.
GT_FUNCTION(0x08B86BE8u, func_08B86BE8, Void, (Game &game, u32 first, u32 a1, u32 third, u32 fourth, u32 fifth)) {
    Frame frame(game, 0x30u);
    const u32 holder = frame.at(0u);
    func_08A69B3C(game, holder, a1);
    func_08A535A4(game, first, holder, third, fourth, fifth);
    func_08A69D68(game, holder);
}

// Forwards the call to the object at a0+0x14: its vtable method at +0x120 (checked with 0x08A5BB7C when null), tail call.
GT_FUNCTION(0x08B86D74u, func_08B86D74, Word, (Game &game, u32 a0)) {
    Frame frame(game, 0x10u);
    const u32 object = word(game, a0 + 0x14u);
    if (object == 0u) gt_core_null_object_check(game);
    const u32 method = word(game, word(game, object) + 0x120u);
    frame.close();
    return call_pointer(game, method, {object}).v0;
}

// Tail call of the vtable method at +0xA0 of the object a0.
GT_FUNCTION(0x08B87544u, func_08B87544, Word, (Game &game, u32 object)) {
    const u32 method = word(game, word(game, object) + 0xA0u);
    low_word_before(game, word(game, object));
    return call_address(game, method, {object}).v0;
}

// Builds a 0x1C-byte record (0x08A5BC20, 0x08A98220) with table 0x08CB8CE8, stores a3 at +0x14 and t0 at +0x18, then
// passes it to 0x08A7C5C8(a0, &slot) with a shared pointer slot built by 0x08A5D414 and released by 0x08A5B9EC.
GT_FUNCTION(0x08B8782Cu, func_08B8782C, Word, (Game &game, u32 owner, u32 a1, u32, u32 count, u32 extra)) {
    Frame frame(game, 0x30u);
    const u32 scratch = frame.at(8u);
    const u32 slot = frame.at(4u);
    func_08A69B3C(game, scratch, a1);
    const u32 object = func_08A5BC20(game, 0x1Cu, 4u);
    func_08A98220(game, object, scratch);
    put(game, object, 0x08CB8CE8u);
    put(game, object + 0x14u, count);
    put(game, object + 0x18u, extra);
    func_08A69D68(game, scratch);
    put(game, frame.at(0u), object);
    func_08A5D414(game, slot, frame.at(0u));
    func_08A7C5C8(game, owner, slot);
    return gt_core_holder_destroy(game, slot);
}

// Destructor of an object (a0 = object): stores vtable 0x08CBAF98, destroys the members at +0x34, +0x30, +0x2C, +0x28, +0x24,
// +0x20 and +0x14 with 0x08A5B9EC, then tail-calls 0x08A780B0(object).
GT_FUNCTION(0x08B88374u, func_08B88374, Word, (Game &game, u32 object)) {
    {
        Frame frame(game, 0x10u);
        put(game, object, 0x08CBAF98u);
        for (const u32 offset : {0x34u, 0x30u, 0x2Cu, 0x28u, 0x24u, 0x20u, 0x14u}) {
            gt_core_holder_destroy(game, object + offset);
        }
    }
    return func_08A780B0(game, object);
}

// Allocates a 0x14-byte object (0x08B62344) and initializes it with 0x08B88CD4(object, a0+0xC, a0+0x18); returns the object.
GT_FUNCTION(0x08B88D14u, func_08B88D14, Word, (Game &game, u32 self)) {
    Frame frame(game, 0x10u);
    const u32 owner = word(game, self + 0xCu);
    const u32 object = static_cast<u32>(func_08B62344(game, 0x14u));
    func_08B88CD4(game, object, owner, word(game, self + 0x18u));
    return object;
}

// Appends the string a1 to the string a0 (byte strings stored with their length at data-0xC, capacity at data-8, reference
// count at data-4): nothing for an empty a1; reserves with 0x08B864EC when capacity is short or the string is shared; copies
// the bytes (in place for one, else 0x08B79A88), clears the count, stores the new length and the terminator. Returns a0.
GT_FUNCTION(0x08B89054u, func_08B89054, Void, (Game &game, u32 self, u32 other)) {
    Frame frame(game, 0x20u);
    const u32 length = word(game, word(game, other) - 0xCu);
    if (length != 0u) {
        u32 source = word(game, other);
        u32 data = word(game, self);
        const u32 old_length = word(game, data - 0xCu);
        const u32 capacity = word(game, data - 8u);
        const u32 total = length + old_length;
        bool reserve = capacity < total;
        if (!reserve && signed_of(word(game, data - 4u)) > 0) reserve = true;
        if (reserve) {
            func_08B864EC(game, self, total);
            source = word(game, other);
            data = word(game, self);
        }
        const u32 current = word(game, data - 0xCu);
        const u32 end = data + current;
        if (length == 1u) {
            put8(game, end, u8_at(game, source));
        } else {
            gt_libc_memcpy(game, end, source, length);
        }
        const u32 representation = word(game, self);
        put(game, representation - 4u, 0u);
        put(game, representation - 0xCu, total);
        put8(game, representation + total, u8_at(game, 0x08CB7430u));
    }
}

// Copies 32-byte elements from [a0, a1) to a2 (each through 0x0896418C, plus the word at +0x10) when a2 is non-null.
// Returns the advanced destination.
GT_FUNCTION(0x08B89238u, func_08B89238, Void, (Game &game, u32 begin, u32 end, u32 destination)) {
    Frame frame(game, 0x10u);
    for (u32 source = begin; source != end; source += 0x20u, destination += 0x20u) {
        if (destination != 0u) {
            func_0896418C(game, destination, source);
            put(game, destination + 0x10u, word(game, source + 0x10u));
        }
    }
}

// Finds the first position in [first, last) where the needle [needle, needle_end) matches under predicate(position, needle)
// (t0, non-zero on match). A one-character needle is a plain scan; a longer one scans for the first character, then checks
// the rest and retries after that match. Returns the position found, or last.
GT_FUNCTION(0x08B8D5D8u, func_08B8D5D8, Word, (Game &game, u32 first, u32 last, u32 needle, u32 needle_end, u32 predicate)) {
    Frame frame(game, 0x40u);
    if (first == last || needle == needle_end) {
        return first;
    }
    if (needle_end == needle + 1u) {
        u32 position = first;
        while (call_pointer(game, predicate, {position, needle}).v0 == 0u) {
            ++position;
            if (position == last) break;
        }
        return position;
    }
    u32 candidate = first;
    for (;;) {
        // scan for the first character
        while (call_pointer(game, predicate, {candidate, needle}).v0 == 0u) {
            ++candidate;
            if (candidate == last) {
                return candidate;
            }
        }
        // the first character is tested again; a failure walks on
        for (;;) {
            if (call_pointer(game, predicate, {candidate, needle}).v0 != 0u) break;
            ++candidate;
            if (candidate == last) {
                return candidate;
            }
        }
        if (candidate == last) {
            return candidate;
        }
        const u32 after = candidate + 1u;
        if (after == last) {
            return last;
        }
        put(game, frame.at(0u), after);
        const u32 stop = (needle_end - (needle + 1u)) + after - 1u;
        put(game, frame.at(4u), stop);
        u32 position = after;
        u32 character = needle + 1u;
        bool matched = true;
        for (;;) {
            if (call_pointer(game, predicate, {position, character}).v0 == 0u) {
                matched = false;
                break;
            }
            if (position == word(game, frame.at(4u))) break;
            ++position;
            ++character;
            if (position == last) {
                return last;
            }
        }
        if (!matched) {
            candidate = word(game, frame.at(0u));
            continue;
        }
        return candidate;
    }
}

} // namespace gt::game
