// Functions that share the helpers of this file.
#include "gt/types/0887.hpp"
#include "gt/types/08AC.hpp"
#include "gt/types/08AD.hpp"
#include "gt/types/08BD.hpp"
#include "gt/types/shared.hpp"
#include "gt/functions/0887.hpp"
#include "gt/functions/08AC.hpp"
#include "gt/functions/08AD.hpp"
#include "gt/functions/08B2.hpp"
#include "gt/functions/08B3.hpp"
#include "gt/functions/08BD.hpp"
#include "gt/functions/08C3.hpp"
#include "gt/game/typed.hpp"
#include "gt/vector_math.hpp"

#include <cmath>

namespace gt::game {

using namespace structured;

namespace {

static void copy_vector_r46(Game &game, u32 to, u32 from) {
    const float z = float_at(game, from + 8u);
    const float y = float_at(game, from + 4u);
    const float x = float_at(game, from);
    put_float(game, to, x);
    put_float(game, to + 8u, z);
    put_float(game, to + 4u, y);
}

} // namespace

// Copies the float at source+4 and the vectors at source+0x14, +0x20, +0x2C into `object` (+0x6C, +0x48, +0x54, +0x60), calls
// virtual slot 0x18 of `source` and stores its float result at object+0x70.
GT_FUNCTION(0x08872548u, copy_state_from_source, Word, (Game &game, Ptr<Object_08872548> object, Ptr<Object_08872548_1> source)) {
    GT_FRAME(0x10u);
    copy_vector_r46(game, object + 0x48u, source + 0x14u);
    copy_vector_r46(game, object + 0x54u, source + 0x20u);
    copy_vector_r46(game, object + 0x60u, source + 0x2Cu);
    const float scalar = source->f4;
    object->f6C = scalar;
    // A callee that leaves f0 alone hands this value back.
    float_before(game, scalar);
    const Ptr<Object_08872548_table> table = source->method_table;
    low_word_before(game, table);
    const u32 method = table->method;
    high_word_before(game, method);
    low_word_before(game, table);
    const GuestResult result = call_address(game, method, {source});
    object->f70 = result.f0;
    return result.v0;
}

// Resets the object: its parts at +8, +0x30 and +0x460, the state fields around +0x2598 and the 0x400 bytes at +0x5C.
GT_FUNCTION(0x08AC6704u, reset_player_state, Word, (Game &game, Ptr<Object_08AC6704> object)) {
    GT_FRAME(0x10u);
    LightMutex_create(game, address_of(object->f8));
    RecursiveLock_reset(game, address_of(object->f8.channel));
    Class_08CD6690_construct_2(game, address_of(object->f460));
    object->f25B1 = 0u;
    object->f25B2 = 0u;
    object->f25A4 = 1.0f;
    object->f25B3 = 0u;
    object->f259C = 1.0f;
    object->f2598 = 0u;
    object->f25A0 = 0u;
    object->f25A8 = 0u;
    object->f25AC = 0u;
    object->f25B0 = 0u;
    object->f25B4 = 0u;
    object->f25B8 = 0u;
    object->f25BC = 0u;
    float_before(game, 1.0f);
    Class_08CD6708_construct(game, address_of(object->f25C0), object + 0x6A00u, 2u);
    object->f25E0 = 0xFFFFFFFFu;
    object->f25DC = 0u;
    object->f25E4 = 0u;
    const u64 cleared = gt_libc_memset(game, object + 0x5Cu, 0u, 0x400u);
    object->f4 = 0u;
    object->f0 = 0u;
    return static_cast<u32>(cleared);
}

// From the largest of the two sums at +0x10 and +0x20 of the accumulator makes two flags (+0x98, +0x99), and from the sum of squares
// and the count at +0x30 two RMS values (+0x90, +0x94); clears all three.
GT_FUNCTION(0x08AD47E4u, compute_rms_and_peak_flags, DoubleWord, (Game &game, Ptr<Object_08AD47E4> accumulator)) {
    const float limit = float_of(0x3F7FFC00u);
    const math::Vector peaks = math::load_vector(game, accumulator + 0x10u);
    accumulator->first_peak = math::larger(peaks.x, peaks.z);
    accumulator->second_peak = math::larger(peaks.y, peaks.w);
    const u32 first_flag = limit < accumulator->first_peak ? 1u : 0u;
    const u32 second_flag = limit < accumulator->second_peak ? 1u : 0u;
    accumulator->f98 = first_flag;
    accumulator->f99 = second_flag;
    const math::Vector sums = math::load_vector(game, accumulator + 0x20u);
    const float first_sum = sums.x + sums.z, second_sum = sums.y + sums.w;
    math::store(game, accumulator + 0x10u, math::Vector{});
    math::store(game, accumulator + 0x20u, math::Vector{});
    const float inverse = 1.0f / static_cast<float>(signed_of(accumulator->sample_count));
    accumulator->sample_count = 0u;
    accumulator->second_sum = std::sqrt(psp_mul(inverse, second_sum));
    accumulator->first_sum = std::sqrt(psp_mul(inverse, first_sum));
    return pair(bits_of(first_sum), second_flag);
}

// Sorts the 8-byte elements in [first, last): a short range goes to insertion_sort_int64; otherwise that sorts the first sixteen and
// insert_int64_in_order inserts every later one. Its second argument is what the previous call left in a1.
GT_FUNCTION(0x08BDB970u, insertion_sort_int64_range, Void, (Game &game, Ptr<Object_08BDB52C_1> first, Ptr<Object_08BDB740_1> last)) {
    if (static_cast<s32>(last - first) < 0x88) {
        insertion_sort_int64(game, first, last);
        return;
    }
    GT_FRAME(0x10u);
    Ptr<Object_08BDB970_cursor> cursor = address_of(first->cursor);
    u32 leftover = call_address(game, 0x08BDB8A0u, {first, cursor}).a1;
    while (last != cursor) {
        const Ptr<Object_08BDB970_cursor> element = cursor;
        const u32 low = element->low;
        const u32 high = element->f4;
        ++cursor;
        leftover = call_address(game, 0x08BDB52Cu, {element, leftover, low, high}).a1;
    }
}

} // namespace gt::game
