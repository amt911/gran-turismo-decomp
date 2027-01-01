// Functions that share the helpers of this file.
#include "gt/functions/08B7.hpp"
#include "gt/game/typed.hpp"

namespace gt::game {

using namespace structured;

namespace {

void swap_range(Game &game, u32 swaptype, u32 x, u32 y, u32 bytes) {
    if (swaptype <= 1u) {
        s32 count = static_cast<s32>(bytes / 4u);
        do {
            const u32 first = word(game, x);
            const u32 second = word(game, y);
            put(game, x, second);
            put(game, y, first);
            x += 4u;
            y += 4u;
        } while (--count > 0);
    } else {
        s32 count = static_cast<s32>(bytes);
        do {
            const u8 first = u8_at(game, x);
            const u8 second = u8_at(game, y);
            put8(game, x, second);
            put8(game, y, first);
            ++x;
            ++y;
        } while (--count > 0);
    }
}

void swap_one(Game &game, u32 swaptype, u32 x, u32 y, u32 size) {
    if (swaptype == 0u) {
        const u32 first = word(game, x);
        const u32 second = word(game, y);
        put(game, x, second);
        put(game, y, first);
        return;
    }
    swap_range(game, swaptype, x, y, size);
}

void vec_swap(Game &game, u32 swaptype, u32 x, u32 y, u32 bytes) {
    if (bytes != 0u) swap_range(game, swaptype, x, y, bytes);
}

s32 compare(Game &game, u32 function, u32 x, u32 y) {
    u32 answer = 0u;
    answer = call_address(game, function, {x, y}).v0;
    return static_cast<s32>(answer);
}

u32 median3(Game &game, u32 compare_at, u32 x, u32 y, u32 z) {
    if (compare(game, compare_at, x, y) < 0) {
        if (compare(game, compare_at, y, z) < 0) return y;
        return compare(game, compare_at, x, z) < 0 ? z : x;
    }
    if (compare(game, compare_at, y, z) > 0) return y;
    return compare(game, compare_at, x, z) < 0 ? x : z;
}

} // namespace

GT_FUNCTION(0x08B7A3BCu, quick_sort, Void, (Game &game, u32 base, u32 count, u32 size, u32 compare_at)) {
    GT_FRAME(0x60u);
    for (;;) {
        // SWAPINIT. The original re-tests only `size` when it jumps back here (base stays 4-aligned then, `size` times
        // the element count from the aligned base), so this is the same value on both entries.
        const u32 swaptype = ((base & 3u) != 0u || (size & 3u) != 0u) ? 2u : (size == 4u ? 0u : 1u);
        u32 swap_cnt = 0u;
        if (count < 7u) {
            {
                const u32 end = base + count * size;
                for (u32 position = base + size; position < end; position += size) {
                    u32 previous = position;
                    while (previous > base) {
                        const u32 before = previous - size;
                        if (compare(game, compare_at, before, previous) <= 0) break;
                        swap_one(game, swaptype, previous, before, size);
                        previous = before;
                    }
                }
            }
            return;
        }
        u32 middle = base + (count / 2u) * size;
        if (count >= 8u) {
            u32 low = base;
            u32 high = base + (count - 1u) * size;
            if (count >= 41u) {
                const u32 step = (count / 8u) * size;
                low = median3(game, compare_at, low, low + step, low + 2u * step);
                middle = median3(game, compare_at, middle - step, middle, middle + step);
                high = median3(game, compare_at, high - 2u * step, high - step, high);
            }
            middle = median3(game, compare_at, low, middle, high);
        }
        swap_one(game, swaptype, base, middle, size);
        u32 first_equal = base + size;   // pa
        u32 scan_low = base + size;      // pb
        u32 last_equal = base + (count - 1u) * size;  // pd
        u32 scan_high = last_equal;      // pc
        for (;;) {
            s32 result;
            while (scan_low <= scan_high && (result = compare(game, compare_at, scan_low, base)) <= 0) {
                if (result == 0) {
                    swap_cnt = 1u;
                    swap_one(game, swaptype, first_equal, scan_low, size);
                    first_equal += size;
                }
                scan_low += size;
            }
            while (scan_low <= scan_high && (result = compare(game, compare_at, scan_high, base)) >= 0) {
                if (result == 0) {
                    swap_cnt = 1u;
                    swap_one(game, swaptype, scan_high, last_equal, size);
                    last_equal -= size;
                }
                scan_high -= size;
            }
            if (scan_low > scan_high) break;
            swap_one(game, swaptype, scan_low, scan_high, size);
            swap_cnt = 1u;
            scan_low += size;
            scan_high -= size;
        }
        const u32 end = base + count * size;
        if (swap_cnt == 0u) {  // no element equalled the pivot: finish with an insertion sort
            {
                const u32 end = base + count * size;
                for (u32 position = base + size; position < end; position += size) {
                    u32 previous = position;
                    while (previous > base) {
                        const u32 before = previous - size;
                        if (compare(game, compare_at, before, previous) <= 0) break;
                        swap_one(game, swaptype, previous, before, size);
                        previous = before;
                    }
                }
            }
            return;
        }
        u32 span = scan_low - first_equal < first_equal - base ? scan_low - first_equal : first_equal - base;
        vec_swap(game, swaptype, base, scan_low - span, span);
        span = last_equal - scan_high < end - last_equal - size ? last_equal - scan_high : end - last_equal - size;
        vec_swap(game, swaptype, scan_low, end - span, span);
        u32 rest = scan_low - first_equal;
        if (rest > size) {
            // The original `jal`s itself; on a case the dispatcher runs whichever version is registered.
            if (size != 0u) (void)quick_sort(game, base, rest / size, size, compare_at);
        }
        rest = last_equal - scan_high;
        if (rest > size) {
            // Loop on the larger half instead of recursing; the original divides by `size` (a trap when it is 0).
            base = end - rest;
            count = size != 0u ? rest / size : 0u;
            continue;
        }
        return;
    }
}

} // namespace gt::game
