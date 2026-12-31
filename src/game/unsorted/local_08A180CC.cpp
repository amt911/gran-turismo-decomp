// Functions that share the helpers of this file.
#include "gt/types/08A1.hpp"
#include "gt/types/08BD.hpp"
#include "gt/functions/08A1.hpp"
#include "gt/functions/08B3.hpp"
#include "gt/functions/08BD.hpp"
#include "gt/game/typed.hpp"


namespace gt::game {

using namespace structured;

// fit_layout(self, a1): fits a layout: get_rectangle_in_order(self, a1, &w0, &w1, &h0, &h1) gives two integer widths and two
// heights, get_size_maybe_transposed(self, a1, &width, &height) the available floats. When w0 + w1 (as a float) is positive and above
// width, both widths are scaled by width / (w0 + w1) (truncated); the heights likewise with height. self->+8 = w0,
// +0xC = width - w1, +0x10 = h0, +0x14 = height - h1 (floats); get_second_float_pair_oriented(self, a1, &x, &y), and self->+4 =
// (width - x) / self->+0->+0xC when that count is positive, else 0.
GT_FUNCTION(0x08A180CCu, fit_layout, Void, (Game &game, Ptr<Object_08A17C80> self, Ptr<Object_08966DA4> second)) {
    GT_FRAME(0x30u);
    GT_LOCAL(float, local_0, 0u);
    GT_LOCAL(float, local_4, 4u);
    GT_LOCAL(u32, local_8, 8u);
    GT_LOCAL(u32, local_C, 0xCu);
    GT_LOCAL(u32, local_10, 0x10u);
    GT_LOCAL(u32, local_14, 0x14u);
    GT_LOCAL(float, local_18, 0x18u);
    get_rectangle_in_order(game, pointer_cast<Object_08A17EBC>(self), second, address_of(local_8), address_of(local_C), address_of(local_10), address_of(local_14));
    get_size_maybe_transposed(game, self, second, &local_0, &local_4);
    const auto fit = [&](Ptr<u32> first_slot, Ptr<u32> second_slot, float limit, u32 &first, u32 &other) {
        first = *first_slot;
        other = *second_slot;
        const float total = static_cast<float>(signed_of(first + other));
        if (!(0.0f < total) || !(limit < total)) return;
        const float ratio = limit / total;
        other = truncated_word(psp_mul(ratio, static_cast<float>(signed_of(other))));
        first = truncated_word(psp_mul(ratio, static_cast<float>(signed_of(first))));
        *second_slot = other;
        *first_slot = first;
    };
    const float width = local_0;
    u32 w0;
    u32 w1;
    fit(&local_8, &local_C, width, w0, w1);
    const float height = local_4;
    u32 h0;
    u32 h1;
    fit(&local_10, &local_14, height, h0, h1);
    self->left = static_cast<float>(signed_of(w0));
    self->right = width - static_cast<float>(signed_of(w1));
    self->top = static_cast<float>(signed_of(h0));
    self->bottom = height - static_cast<float>(signed_of(h1));
    get_second_float_pair_oriented(game, self, second, address_of(local_18), frame.at(0x1Cu));
    const u32 count = self->answer->fC;
    float step = 0.0f;
    if (signed_of(count) > 0) {
        step = (local_0 - local_18) / static_cast<float>(signed_of(count));
    }
    self->step = step;
}

// Introsort loop over 8-byte records [first, last) with depth limit `limit`: under 0x88 bytes returns; a zero limit or
// the limit reached tail-calls 0x08BDAA80; each round picks a median pivot by key, splits with 0x08BDA6D8, recurses on
// the upper part and continues on the lower.
GT_FUNCTION(0x08BDABCCu, introsort_by_string, Void, (Game &game, Ptr<Object_08BDABCC> first, Ptr<Object_08BDA4F0> last, u32 limit)) {
    GT_FRAME(0x50u);
    if (signed_of(last - first) < 0x88) return;
    if (limit == 0u) {
        frame.close();
        call_address(game, 0x08BDAA80u, {first, last, last});
        return;
    }
    u32 depth = limit;
    put(game, frame.at(0x14u), 0u);
    for (;;) {
        const s32 count = signed_of(last - first) >> 3;
        const Ptr<Object_08BDABCC> middle = first + static_cast<u32>(count / 2) * 8u;
        const Ptr<u8> middle_key = middle->key;
        const Ptr<u8> first_key = first->key;
        put(game, frame.at(0x10u), last - 8u);
        const s32 first_middle = signed_of(static_cast<u32>(gt_libc_strcmp(game, first_key, middle_key)));
        depth -= 1u;
        Ptr<Object_08BDABCC> pivot = first;
        u32 last_key;
        if (first_middle < 0) {
            last_key = word(game, last - 8u);
            if (signed_of(static_cast<u32>(gt_libc_strcmp(game, middle_key, last_key))) < 0) {
                pivot = middle;
            } else if (signed_of(static_cast<u32>(gt_libc_strcmp(game, first_key, last_key))) < 0) {
                pivot = word(game, frame.at(0x10u));
            }
        } else {
            last_key = word(game, last - 8u);
            if (signed_of(static_cast<u32>(gt_libc_strcmp(game, first_key, last_key))) >= 0) {
                if (signed_of(static_cast<u32>(gt_libc_strcmp(game, middle_key, last_key))) < 0) {
                    pivot = word(game, frame.at(0x10u));
                } else {
                    pivot = middle;
                }
            }
        }
        const Ptr<u8> low = pivot->key;
        const u32 high = pivot->f4;
        put(game, frame.at(0u), low);
        const u32 rounds = word(game, frame.at(0x14u));
        put(game, frame.at(4u), high);
        put(game, frame.at(0x14u), rounds + 1u);
        const Ptr<Object_08BDA4F0> split = partition_pairs_by_string(game, pointer_cast<Object_08BDA6D8>(first), last, frame.at(0u), last_key);
        introsort_by_string(game, pointer_cast<Object_08BDABCC>(split), last, depth);
        if (signed_of(split - first) < 0x88) return;
        last = split;
        if (word(game, frame.at(0x14u)) == limit) {
            frame.close();
            return partial_sort_by_string(game, pointer_cast<Object_08BDA784>(first), last, last, split);
        }
    }
}

} // namespace gt::game
