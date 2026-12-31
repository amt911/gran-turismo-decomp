// Functions that share the helpers of this file.
#include "gt/globals/08CB4.hpp"
#include "gt/types/08BF.hpp"
#include "gt/types/08C4.hpp"
#include "gt/functions/08B3.hpp"
#include "gt/functions/08B5.hpp"
#include "gt/functions/08BF.hpp"
#include "gt/functions/08C4.hpp"
#include "gt/game/typed.hpp"


namespace gt::game {

using namespace structured;

namespace {

s32 sar(s32 value, unsigned bits) { return value >> bits; }

} // namespace

// a0 = first, a1 = middle, a2 = last: an 8-byte-element rotation. Equal first/middle (or the same left/right
// sizes) ends in a tail call to 0x08BF95B0; otherwise 0x08BF8BD4 answers the number of chunks and each pass copies
// the elements of one side over the other (forward when the left side is smaller, backward otherwise) while the
// saved element goes in at the seam. v0 is not part of the answer (the original leaves whatever the calls left).
GT_FUNCTION(0x08BF95F0u, rotate_pair_range, Void, (Game &game, Ptr<Object_08BF95B0> first, Ptr<Object_08BF95B0_1> middle, u32 last)) {
    GT_FRAME(0x20u);
    if (middle == first || middle == last) return;  // nothing to rotate
    const s32 total = sar(static_cast<s32>(last - first), 3);
    const s32 left = sar(static_cast<s32>(middle - first), 3);
    const s32 rest = total - left;
    if (left == rest) {
        frame.close();
        return swap_pair_ranges(game, first, middle, middle);
    }
    const s32 chunks = static_cast<s32>(compute_gcd(game, static_cast<u32>(total), static_cast<u32>(left)));
    if (chunks > 0) {
        const u32 left_bytes = static_cast<u32>(left) << 3;
        const u32 right_bytes = static_cast<u32>(rest) << 3;
        const u32 guard2 = last - left_bytes;
        const bool forward = left < rest;
        Ptr<Object_08BF95B0> source = first;
        u32 guard1 = right_bytes + first;
        u32 passed = 0;
        for (;;) {
            const u32 saved_low = source->low;
            const u32 saved_high = source->high;
            Ptr<Object_08BF95B0> seam = source;
            const s32 count = forward ? rest / chunks : left / chunks - 1;
            if (count > 0) {
                Ptr<Object_08BF95B0> at = source;
                for (s32 step = 0;;) {
                    const bool skip = forward ? (guard1 < at) : (at < guard2);
                    const Ptr<Object_08BF95B0> other = forward ? (at - right_bytes) : (left_bytes + at);
                    ++step;
                    if (skip) {
                        at->low = other->low;
                        at->high = other->high;
                        at = other;
                    }
                    const Ptr<Object_08BF95B0> from = forward ? (left_bytes + at) : (at - right_bytes);
                    seam = from;
                    at->low = from->low;
                    at->high = from->high;
                    if (step == count) break;
                    at = from;
                }
            }
            seam->low = saved_low;
            ++source;
            guard1 += 8u;
            seam->high = saved_high;
            ++passed;
            if (static_cast<u32>(chunks) == passed) break;
        }
    }
}

// a0 = container (words +0 begin, +4 end, +8 capacity), a1 = position, a2 = an 8-byte value: inserts the value,
// shifting the elements from the end down to the position; when the buffer is full it grows through 0x08B35DA0 and
// rebuilds it through 0x08C47104 / 0x08C470F4 (0x08B5ADDC raises a length error past 0x1FFFFFFF elements).
// v0 = the value's first word, or the new capacity after a grow.
GT_FUNCTION(0x08C47C08u, insert_eight_byte_element_2, Void, (Game &game, Ptr<Object_08C47C08> container, Ptr<Object_08C470F4> position, u32 value)) {
    GT_FRAME(0x30u);
    GT_LOCAL(u32, local_4, 4u);
    GT_LOCAL(u32, local_8, 8u);
    const u32 end = container->end;
    if (end != container->capacity) {
        if (end != 0u) {
            for (u32 offset = 0u; offset < 8u; offset += 2u) {
                put16(game, end + offset, u16_at(game, end - 0x8u + offset));
            }
        }
        const u32 slot = container->end;
        container->end = slot + 0x8u;
        const u32 gap = slot - 0x8u - position;
        local_4 = unaligned_word(game, value);
        local_8 = unaligned_word(game, value + 0x4u);
        const s32 count = sar(static_cast<s32>(gap), 3);
        u32 destination = slot - 0x8u;
        u32 at = destination;
        if (count > 0) {
            for (s32 step = 0;;) {
                at -= 0x8u;
                for (u32 offset = 0u; offset < 8u; offset += 2u) {
                    put16(game, destination + offset, u16_at(game, at + offset));
                }
                ++step;
                if (step == count) break;
                destination -= 0x8u;
            }
        }
        put_unaligned(game, position, local_4);
        put_unaligned(game, position + 4u, local_8);
        return;
    }
    const Ptr<Object_08C470F4> begin = container->begin;
    const u32 used = static_cast<u32>(sar(static_cast<s32>(end - begin), 3));
    if (used == 0x1FFFFFFFu) throw_length_error(game, text_08CB4AD4);
    Ptr<Object_08C470F4> allocated = 0u;
    u32 bytes = 0u;
    if (used == 0u) {
        bytes = 8u;
        allocated = static_cast<u32>(gt_libc_malloc(game, bytes));
    } else {
        const u32 doubled = used << 1;
        if (doubled < used) {
            bytes = 0xFFFFFFF8u;
            allocated = static_cast<u32>(gt_libc_malloc(game, bytes));
        } else if (doubled != 0u) {
            bytes = doubled << 3;
            allocated = static_cast<u32>(gt_libc_malloc(game, bytes));
        }
    }
    const Ptr<Object_08C47C08_first_slot> first_slot = copy_eight_byte_records_2(game, container->begin, position, allocated);
    if (first_slot != 0u) {
        for (u32 offset = 0u; offset < 8u; offset += 2u) {
            put16(game, first_slot + offset, u16_at(game, value + offset));
        }
    }
    const u32 new_end = copy_eight_byte_records_2(game, position, container->end, address_of(first_slot->f8));
    func_08C470F4(game, container->begin, container->end);
    const Ptr<Object_08C470F4> old_begin = container->begin;
    const u32 new_capacity = allocated + bytes;
    if (old_begin != 0u) gt_libc_free(game, old_begin);
    container->capacity = new_capacity;
    container->end = new_end;
    container->begin = allocated;
}

} // namespace gt::game
