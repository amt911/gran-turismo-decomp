// Functions that share the helpers of this file.
#include "gt/globals/08D77.hpp"
#include "gt/types/08AD.hpp"
#include "gt/types/08AF.hpp"
#include "gt/types/08C3.hpp"
#include "gt/types/08C7.hpp"
#include "gt/types/shared.hpp"
#include "gt/functions/0893.hpp"
#include "gt/functions/08AD.hpp"
#include "gt/functions/08AF.hpp"
#include "gt/functions/08B3.hpp"
#include "gt/functions/08B6.hpp"
#include "gt/functions/08B7.hpp"
#include "gt/functions/08B8.hpp"
#include "gt/functions/08C3.hpp"
#include "gt/functions/08C7.hpp"
#include "gt/game/typed.hpp"


namespace gt::game {

using namespace structured;

// Passes the 64-bit entry of object (0x08930170, else 0x08930110) and field to 0x08930338; 0 when both give -1.
GT_FUNCTION(0x08930F10u, load_record_for_object, Word, (Game &game, Ptr<Object_08838DA8_1> object, Ptr<Object_08930338_2> field)) {
    GT_FRAME(0x10u);
    u64 entry = find_value_with_fallback(game, object);
    u32 low = static_cast<u32>(entry);
    u32 high = static_cast<u32>(entry >> 32);
    if (low == 0xFFFFFFFFu && high == 0xFFFFFFFFu) {
        entry = find_value_in_slot_38(game, object);
        low = static_cast<u32>(entry);
        high = static_cast<u32>(entry >> 32);
        if (low == 0xFFFFFFFFu && high == 0xFFFFFFFFu) return 0u;
    }
    return load_record_by_ids(game, low, high, field);
}

// a0 = object, a1 = record: sets the record's byte +0x5B, and when its signed halfword at +0xA is zero, locks the mutex
// at object + 0x40B0 (heap_lock), calls 0x08C3DBEC(object + 0x2A4, record) and tail-calls heap_unlock; v0 = 1.
GT_FUNCTION(0x08AD1E98u, flag_and_release_record, Word, (Game &game, Ptr<Object_08AD1518> self, Ptr<Object_08AD1BE4> record)) {
    const u32 mutex = self + 0x40B0u;
    GT_FRAME(0x10u);
    const s32 count = record->reference_count;
    record->f5B = 1u;
    if (count != 0) return 1u;
    gt_libc_page_heap_heap_lock(game, mutex);
    release_slot_2(game, self + 0x2A4u, record);
    frame.close();
    return static_cast<u32>(gt_libc_page_heap_heap_unlock(game, mutex));
}

// (range): the [begin, end) pair at *range is halved to one element: twice the number of halvings goes to 0x08C3EEE0 and
// 0x08C3E9B0 with (begin, end); an empty range returns immediately (v0 = 0).
GT_FUNCTION(0x08AF1124u, sort_by_float_key, Void, (Game &game, Ptr<Object_08AF10C4> range)) {
    GT_FRAME(0x10u);
    const Ptr<Object_08C3E8DC> begin = range->begin;
    const Ptr<Object_08C3E840_1> end = range->end;
    if (begin == end) return;
    s32 count = static_cast<s32>(end - begin) >> 3;
    u32 halvings = 0u;
    while (count != 1) {
        count >>= 1;
        ++halvings;
    }
    const u32 twice = halvings << 1u;
    introsort_by_float_key(game, pointer_cast<Object_08C3E840>(begin), end, twice);
    frame.close();
    return final_insertion_sort_by_float_key(game, begin, end);
}

// Calls 0x08B71BD0(a0, a1, 0, 0); a non-negative result tail-calls 0x08B6F1B8(a0, a1), a negative one calls it with a1's sign bit flipped
// and returns the 64-bit negation of that result.
GT_FUNCTION(0x08B6F300u, convert_double_to_int64, DoubleWord, (Game &game, u32 first, u32 second)) {
    GT_FRAME(0x10u);
    const u32 sign = compare_double_sign_or_threshold(game, first, second, 0u, 0u);
    if (signed_of(sign) >= 0) {
        frame.close();
        return convert_double_to_uint64(game, first, second);
    }
    const u32 flipped = second ^ 0x80000000u;
    const u64 magnitude = convert_double_to_uint64(game, first, flipped);
    const u32 low = 0u - static_cast<u32>(magnitude);
    const u32 high = 0u - static_cast<u32>(magnitude >> 32) - (low != 0u ? 1u : 0u);
    return pair(low, high);
}

// Scales the exponent of the high word of a double's bits into a 64-bit pair: (0, exponent) when positive, otherwise a
// one-hot low word or a shifted high word depending on the shift.
GT_FUNCTION(0x08B81D1Cu, compute_double_ulp, DoubleWord, (Game &game, u32, u32 high_bits)) {
    const u32 exponent = (high_bits & 0x7FF00000u) + 0xFCC00000u;
    if (static_cast<s32>(exponent) > 0) return pair(0u, exponent);
    const s32 shift = static_cast<s32>(0u - exponent) >> 20;
    if (shift < 0x14) return pair(0u, 0x80000u >> (static_cast<u32>(shift) & 31u));
    const u32 n = static_cast<u32>(shift) - 0x14u;
    const u32 low = static_cast<s32>(n) < 0x1F ? 1u << (~n & 31u) : 1u;
    return pair(low, 0u);
}

// Locks the guard at self + 8 when its flag word is non-negative: tail-calls 0x08C74458(self, a1, 0) when the flag is
// negative; otherwise increments the guard (unless self is the sentinel 0x08D77498) and returns self + 0xC.
GT_FUNCTION(0x08C7452Cu, share_or_clone_string_data, Word, (Game &game, Ptr<Object_08C74458> self, u32 selector)) {
    const u32 flag = self->share_state.reference_count;
    GT_FRAME(0x10u);
    if (static_cast<s32>(flag) < 0) {
        frame.close();
        return clone_string_data(game, self, selector, 0u);
    }
    if (self != &g_empty_string_rep) func_08B6085C(game, address_of(self->share_state), 1u);
    return self + 0xCu;
}

} // namespace gt::game
