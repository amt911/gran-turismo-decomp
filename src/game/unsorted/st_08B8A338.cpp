// Structured rewrites of functions from 08B8A338 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/functions/0881.hpp"
#include "gt/functions/088A.hpp"
#include "gt/functions/08A5.hpp"
#include "gt/functions/08A6.hpp"
#include "gt/functions/08A7.hpp"
#include "gt/functions/08A9.hpp"
#include "gt/functions/08B6.hpp"
#include "gt/functions/08B7.hpp"
#include "gt/functions/08B8.hpp"
#include "gt/functions/08B9.hpp"
#include "gt/game/typed.hpp"
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_08B8A338 {

using namespace gt::game::structured;

namespace {

// Order of the (float key, signed tag) records at two addresses: by key, then by tag.
static bool record_less_430(Runtime &rt, u32 left, u32 right) {
    const float left_key = float_at(rt, left), right_key = float_at(rt, right);
    if (left_key < right_key) return true;
    if (right_key < left_key) return false;
    return s32_at(rt, left + 4u) < s32_at(rt, right + 4u);
}

} // namespace

} // namespace st_08B8A338
} // namespace gt::game

namespace gt::game {

using namespace structured;
using namespace st_08B8A338;

// Tears down the object in a1 (null: nothing): 0x0881A774, then 0x088A7548 on its thirty 8-byte slots from +0x43C downwards,
// then the tail call 0x08B64654(object).
GT_FUNCTION(0x08B8A338u, func_08B8A338, Void, (Game &game, u32, u32 object)) {
    if (object == 0u) return;
    {
        Frame frame(game, 0x10u);
        func_0881A774(game, object);
        const u32 slots = object + 0x354u;
        const u32 slots_end = object + 0x444u;
        if (slots != 0u) {
            u32 slot = slots_end - 8u;
            for (u32 i = 0u; i < 30u; ++i, slot -= 8u) func_088A7548(game, slot);
        }
    }
    func_08B64654(game, object);
}

// Writes `size` (t0) bytes from `source` (a3) at `offset` (a1) into the buffer of a0, after 0x08B8634C(a0, offset, a2, size) has
// made room. Returns a0.
GT_FUNCTION(0x08B8A43Cu, func_08B8A43C, Void, (Game &game, u32 object, u32 offset, u32 range, u32 source, u32 size)) {
    Frame frame(game, 0x20u);
    func_08B8634C(game, object, offset, range, size);
    if (size != 0u) {
        const u32 destination = word(game, object) + offset;
        if (size == 1u) {
            put8(game, destination, u8_at(game, source));
        } else {
            gt_libc_memcpy(game, destination, source, size);
        }
    }
}

// For each 24-byte record in [a0, a1): 0x08B8A644(begin of its buffer +8, end +0xC, a frame slot), then the buffer (when there is
// one) is freed with 0x08A5BC54(buffer, capacity end +0x10 - buffer rounded down to even, 4).
GT_FUNCTION(0x08B8A9E0u, func_08B8A9E0, Void, (Game &game, u32 record, u32 end)) {
    Frame frame(game, 0x20u);
    for (; record != end; record += 0x18u) {
        func_08B8A644(game, word(game, record + 8u), word(game, record + 0xCu));
        const u32 buffer = word(game, record + 8u);
        if (buffer != 0u) func_08A5BC54(game, buffer);
    }
}

// Makes a 0x18-byte object (vtable 0x08CBEB68, +0x14 = a3), wraps it in a smart pointer on the frame, hands that to
// 0x08A7C5C8(a0, pointer) and destroys the pointer.
GT_FUNCTION(0x08B8D470u, func_08B8D470, Word, (Game &game, u32 owner, u32 a1, u32, u32 value)) {
    Frame frame(game, 0x30u);
    const u32 name = frame.at(8u);
    const u32 holder = frame.at(4u);
    func_08A69B3C(game, name, a1);
    const u32 object = func_08A5BC20(game, 0x18u, 4u);
    func_08A98220(game, object, name);
    put(game, object, 0x08CBEB68u);
    put(game, object + 0x14u, value);
    func_08A69D68(game, name);
    put(game, frame.at(0u), object);
    func_08A5D414(game, holder, frame.at(0u));
    func_08A7C5C8(game, owner, holder);
    return gt_core_holder_destroy(game, holder);
}

// Deleting destructor of a0: calls virtual +4 of the child at +0x38 (when set), runs the base destructor 0x08A7D4E4 and frees the
// 0x3C bytes with 0x08A5BC54.
GT_FUNCTION(0x08B8E0D8u, func_08B8E0D8, Void, (Game &game, u32 object)) {
    {
        Frame frame(game, 0x10u);
        const u32 child = word(game, object + 0x38u);
        put(game, object, 0x08CBEDF8u);
        if (child != 0u) call_virtual(game, child, 4u, {child});
        put(game, object, 0x08CB7440u);
        func_08A7D4E4(game, object);
    }
    func_08A5BC54(game, object);
}

// Erases from a vector (a0, end at +4) of 8-byte elements: moves [a2, end) down to a1, calls 0x08B90DA0 on what is left over and
// pulls the end back. Returns a1.
GT_FUNCTION(0x08B90DB0u, func_08B90DB0, Void, (Game &game, u32 vector, u32 first, u32 last)) {
    Frame frame(game, 0x20u);
    const s32 count = signed_of(word(game, vector + 4u) - last) >> 3;
    u32 destination = first;
    u32 source = last;
    for (s32 i = 0; i < count; ++i, source += 8u, destination += 8u) {
        const u32 low = word(game, source), high = word(game, source + 4u);
        put(game, destination, low);
        put(game, destination + 4u, high);
    }
    func_08B90DA0(game, destination, word(game, vector + 4u));
    put(game, vector + 4u, word(game, vector + 4u) - ((last - first) & ~7u));
}

// Unguarded insertion into an ascending run of (float key, signed tag) records that ends at a0: the larger records move up one
// place and the record at a1 goes into the hole.
GT_FUNCTION(0x08B92A3Cu, func_08B92A3C, Void, (Game &game, u32 hole, u32 a1)) {
    const float key = float_at(game, a1);
    const u32 tag = word(game, a1 + 4u);
    for (;;) {
        const u32 previous = hole - 8u;
        const float previous_key = float_at(game, previous);
        u32 previous_tag;
        if (key < previous_key) {
            previous_tag = word(game, previous + 4u);
        } else {
            if (previous_key < key) break;
            previous_tag = word(game, previous + 4u);
            if (signed_of(tag) >= signed_of(previous_tag)) {
                break;
            }
        }
        const u32 previous_bits = word(game, previous);
        put(game, hole + 4u, previous_tag);
        put(game, hole, previous_bits);
        hole = previous;
    }
    put_float(game, hole, key);
    put(game, hole + 4u, tag);
}

// Quicksort partition of the (float key, signed tag) records in [a0, a1) around the pivot record at a2. Returns the cut.
GT_FUNCTION(0x08B92AA4u, func_08B92AA4, Word, (Game &game, u32 up, u32 down, u32 a2)) {
    const float pivot_key = float_at(game, a2);
    const s32 pivot_tag = s32_at(game, a2 + 4u);
    for (;;) {
        float up_key = float_at(game, up);
        while (up_key < pivot_key || (!(pivot_key < up_key) && s32_at(game, up + 4u) < pivot_tag)) {
            up += 8u;
            up_key = float_at(game, up);
        }
        for (;;) {
            down -= 8u;
            const float down_key = float_at(game, down);
            if (pivot_key < down_key) continue;
            if (down_key < pivot_key || pivot_tag >= s32_at(game, down + 4u)) break;
        }
        if (up >= down) break;
        const u32 low = word(game, down), high = word(game, down + 4u);
        const u32 up_tag = word(game, up + 4u);
        put(game, up, low);
        put(game, up + 4u, high);
        up += 8u;
        put(game, down + 4u, up_tag);
        put_float(game, down, up_key);
    }
    return up;
}

// Insertion sort of the (float key, signed tag) records in [a0, a1): a record below the first one shifts the whole run up and
// goes to the front, any other is inserted by 0x08B92A3C.
GT_FUNCTION(0x08B92C28u, func_08B92C28, Void, (Game &game, u32 first, u32 end)) {
    Frame frame(game, 0x30u);
    if (first == end) return;
    for (u32 next = first + 8u; next != end; next += 8u) {
        const float key = float_at(game, next);
        const float first_key = float_at(game, first);
        const u32 tag = word(game, next + 4u);
        bool to_front = key < first_key;
        if (!to_front && !(first_key < key)) {
            to_front = signed_of(tag) < s32_at(game, first + 4u);
        }
        if (to_front) {
            const s32 count = signed_of(next - first) >> 3;
            u32 source = next;
            for (s32 i = 0; i < count; ++i) {
                source -= 8u;
                const u32 low = word(game, source), high = word(game, source + 4u);
                put(game, source + 8u, low);
                put(game, source + 12u, high);
            }
            put(game, first + 4u, tag);
            put_float(game, first, key);
        } else {
            put(game, frame.at(4u), tag);
            put_float(game, frame.at(0u), key);
            func_08B92A3C(game, next, frame.at(0u));
        }
    }
}

// Final insertion sort of [a0, a1): up to 16 records go straight to 0x08B92C28; otherwise the first 16 are sorted by it and each
// later one is inserted with 0x08B92A3C.
GT_FUNCTION(0x08B92D1Cu, func_08B92D1C, Void, (Game &game, u32 first, u32 end)) {
    {
        Frame frame(game, 0x20u);
        if ((signed_of(end - first) >> 3) >= 17) {
            const u32 middle = first + 0x80u;
            func_08B92C28(game, first, middle);
            for (u32 next = middle; next != end; next += 8u) {
                const u32 high = word(game, next + 4u), low = word(game, next);
                put(game, frame.at(0u), low);
                put(game, frame.at(4u), high);
                func_08B92A3C(game, next, frame.at(0u));
            }
            return;
        }
    }
    func_08B92C28(game, first, end);
}

// Heap sort of the (float key, tag) records in [a0, a1): the top goes to the end and 0x08B92850 sifts the record it displaced
// into the smaller heap.
GT_FUNCTION(0x08B92DB0u, func_08B92DB0, Void, (Game &game, u32 first, u32 last)) {
    Frame frame(game, 0x30u);
    s32 bytes = signed_of(last - first);
    if ((bytes >> 3) < 2) {
        return;
    }
    s32 count;
    do {
        last -= 8u;
        const u32 tag = word(game, last + 4u);
        const float key = float_at(game, last);
        const u32 top_low = word(game, first);
        put(game, frame.at(4u), tag);
        put_float(game, frame.at(0u), key);
        const u32 top_high = word(game, first + 4u);
        put(game, last, top_low);
        put(game, last + 4u, top_high);
        bytes -= 8;
        count = bytes >> 3;
        func_08B92850(game, first, 0u, static_cast<u32>(count), frame.at(0u));
    } while (count >= 2);
}

// Introsort loop over the (float key, signed tag) records in [a0, a1) with depth limit a2: median-of-three pivot, partition by
// 0x08B92AA4, recurse on the right part and loop on the left; out of depth, tail call 0x08B92E58 (heap sort).
GT_FUNCTION(0x08B92F48u, func_08B92F48, Void, (Game &game, u32 first, u32 last, u32 depth_limit)) {
    {
        Frame frame(game, 0x30u);
        s32 count = signed_of(last - first) >> 3;
        if (count < 17) {
            return;
        }
        if (depth_limit == 0u) {
        } else {
            u32 depth = depth_limit;
            u32 rounds = 0u;
            for (;;) {
                const u32 middle = first + static_cast<u32>(count / 2) * 8u;
                const u32 final = last - 8u;
                --depth;
                u32 pivot;
                if (record_less_430(game, first, middle)) {
                    if (record_less_430(game, middle, final)) pivot = middle;
                    else pivot = record_less_430(game, first, final) ? final : first;
                } else {
                    if (record_less_430(game, first, final)) pivot = first;
                    else pivot = record_less_430(game, middle, final) ? final : middle;
                }
                const u32 high = word(game, pivot + 4u), low = word(game, pivot);
                put(game, frame.at(4u), high);
                put(game, frame.at(0u), low);
                const u32 cut = func_08B92AA4(game, first, last, frame.at(0u));
                func_08B92F48(game, cut, last, depth);
                last = cut;
                count = signed_of(last - first) >> 3;
                if (count < 17) {
                    return;
                }
                if (++rounds == depth_limit) {
                    break;
                }
            }
        }
    }
    func_08B92E58(game, first, last, last);
}

} // namespace gt::game
