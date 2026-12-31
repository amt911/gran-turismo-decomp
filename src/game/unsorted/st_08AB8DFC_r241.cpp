// Structured rewrites of functions from 08AB8DFC on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/globals/08D40.hpp"
#include "gt/types/08A1.hpp"
#include "gt/types/08AB.hpp"
#include "gt/types/shared.hpp"
#include "gt/functions/08AB.hpp"
#include "gt/functions/08AC.hpp"
#include "gt/functions/08B4.hpp"
#include "gt/game/typed.hpp"
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_08AB8DFC_r241 {

using namespace gt::game::structured;

namespace {

// Stack bytes 08ADE5A4 reserves for the entry list: one word per entry of the capacity at 0x08D4069C, 16-byte aligned.
static u32 entry_list_bytes_r241(Runtime &rt) {
    return (word(rt, &g_entry_capacity) * 4u + 0xFu) & ~0xFu;
}

} // namespace

} // namespace st_08AB8DFC_r241
} // namespace gt::game

namespace gt::game {

using namespace structured;
using namespace st_08AB8DFC_r241;

// blocks = a0 (row pointers), count = a1 (rows), floats = a2 (floats per row, groups of 8), stride = group_stride (in groups of
// 32 bytes), out_abs = t0, out_ratio = t1. Per row sums the squares of each 8-float group sum into a row total and keeps
// the best row total; tracks the min (f14) and max (f13) of the eight values of every group. Writes *out_abs =
// max(|max|, |min|) and *out_ratio = 0x08B49D7C(best / (floats * 8)), leaving the call result in v0.
GT_FUNCTION(0x08AB8DFCu, measure_block_peak_and_rms, Float, (Game &game, Ptr<u32> blocks, s32 count, u32 floats, u32 group_stride, Ptr<float> out_abs, Ptr<float> out_ratio)) {
    const u32 stride = group_stride * 32u;
    GT_FRAME(0x10u);
    float min_value = 0.0f;
    float max_value = 0.0f;
    float best_total = 0.0f;
    if (count > 0) {
        const s32 groups = static_cast<s32>(floats) >> 3;
        Ptr<u32> row = blocks;
        for (s32 r = 0; r != count; ++r, ++row) {
            float total = 0.0f;
            u32 at = *row;
            for (s32 g = 0; g < groups; ++g, at += stride) {
                const float x0 = float_at(game, at + 0x00u);
                const float x1 = float_at(game, at + 0x04u);
                const float x2 = float_at(game, at + 0x08u);
                const float x3 = float_at(game, at + 0x0Cu);
                const float x4 = float_at(game, at + 0x10u);
                const float x5 = float_at(game, at + 0x14u);
                const float x6 = float_at(game, at + 0x18u);
                const float x7 = float_at(game, at + 0x1Cu);
                const float max01 = (x0 < x1) ? x1 : x0;
                const float min01 = (x0 < x1) ? x0 : x1;
                const float min23 = (x2 < x3) ? x2 : x3;
                const float min03 = (min01 < min23) ? min01 : min23;
                const float max03 = (max01 < min23) ? min23 : max01;
                const float max45 = (x4 < x5) ? x5 : x4;
                float min45 = (x4 < x5) ? x4 : x5;
                const float min67 = (x6 < x7) ? x6 : x7;
                min45 = (min45 < min67) ? min45 : min67;
                const float max_low = (max45 < min67) ? min67 : max45;
                if (!(min_value < min03)) min_value = min03;
                if (max_value < max03) max_value = max03;
                if (!(min_value < min45)) min_value = min45;
                if (max_value < max_low) max_value = max_low;
                const float sum = ((x0 + x1) + (x2 + x3)) + ((x4 + x5) + (x6 + x7));
                total += sum * sum;
            }
              // the row cursor stays in v0, also through 0x08B49D7C if it leaves it
            if (best_total < total) best_total = total;
        }
    }
    const float abs_max = std::fabs(max_value);
    const float abs_min = std::fabs(min_value);
    *out_abs = (abs_max < abs_min) ? abs_min : abs_max;
    const s32 scaled = static_cast<s32>(floats << 3);
    const float ratio = sqrt_or_zero(game, best_total / static_cast<float>(scaled));
    *out_ratio = ratio;
    return ratio;
}

// Calls virtual slot +0x30 of the object with the three words, the low byte of the fourth, and two floats: 0 and `number`.
GT_FUNCTION(0x08ABA618u, func_08ABA618, Word, (Game &game, Ptr<Object_08ABA43C> object, u32 first, u32 second, u32 third, u32 flag_word, float number)) {
    const u32 flag = flag_word & 0xFFu;
    const Ptr<Object_08ABA600_vtable> table = object->method_table;
    const u32 method = table->first_method;
    low_word_before(game, table);  // v0 as the target finds it
    return call_address(game, method, {object, first, second, third, flag}, {0.0f, number}).v0;
}

// Stores in out_a/out_b (a2, a3) the word pair at +0x3FC/+0x400 of entry i (a1, 236 bytes each) of table a0
// when 0 <= i <= the signed count at +0x328; otherwise stores (0, 0). v0 keeps the last load or comparison.
GT_FUNCTION(0x08ACCB50u, get_entry_word_pair, Void, (Game &game, Ptr<Object_08ACCB50> table, s32 index, Ptr<Object_08A13B34_1> out_a, Ptr<u32> out_b)) {
      // left in v0 for a negative index
    if (index >= 0) {
        const u32 entry = table + static_cast<u32>(index) * 236u;
        if (signed_of(table->video_count) >= index) {
            const u32 first = word(game, entry + 0x3FCu);
            out_a->f0 = first;
            *out_b = word(game, entry + 0x400u);
            return;
        }
          // the failed bound test
    }
    out_a->f0 = 0u;
    *out_b = 0u;
}

} // namespace gt::game
