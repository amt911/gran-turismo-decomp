// Functions that share the helpers of this file.
#include "gt/types/088C.hpp"
#include "gt/types/088F.hpp"
#include "gt/types/0890.hpp"
#include "gt/types/shared.hpp"
#include "gt/functions/088C.hpp"
#include "gt/functions/0890.hpp"
#include "gt/game/typed.hpp"

#include <bit>

namespace gt::game {

using namespace structured;

namespace {

u32 mips_hi(u32 dividend, u32 divisor) {
    if (divisor == 0u) return dividend;
    if (dividend == 0x80000000u && divisor == 0xFFFFFFFFu) return 0u;
    return static_cast<u32>(signed_of(dividend) % signed_of(divisor));
}

} // namespace

// update_ring_record_weights(self, n): a ring of 0x24 records of 0x24 bytes at self + 0x640 whose head index is self[0xB50]. i = (self[0xB50] + n) wrapped below 0x24 (one subtraction of 0x24, signed compare), j = i + 1 wrapped the same way; low = float self[0xB58], high = float self[0xB54]. A record's float x = r[0x18] is "inside" when low < x < high. The weights r_i[0x1C] and r_j[0x1C] move 2 % (0x3CA3D70A) of the way
// to 0.0 (inside) or 1.0 (outside) — r_i[0x1C] += ((inside_i ? 0 : 1) - r_i[0x1C]) * 0.02f, the same for r_j — and are clamped to [0, 1]. Then r_i[0x20] = 0.5f for n < 0x1F, ((1 - (n - 0x1E) / 5) * 0.5f) * 0.5f above and ((n / 0.0f) * 0.5f) * 0.5f for a negative n; when i is not a multiple of self[0x600] (mfhi of the signed div; a zero divisor leaves hi = i) r_i[0x20] = (1 - r_i[0x1C]) * that value.
// v0 = self[0x600], v1 = i % self[0x600] (the div's HI).
// Branches the compared cases do not take (from `tools.decomp_gate coverage` of the fast gate, read against the asm by hand, branch targets and delay slots included): `if (!(j < 0x24)) j = i - 0x23;`; `const bool inside_i = low < xi && xi < high;`; `const bool inside_j = low < xj && xj < high;`; `wi = wi + psp_mul((inside_i ? 0.0f : 1.0f) - wi, rate);`; `wj = wj + psp_mul((inside_j ? 0.0f : 1.0f) - wj, rate);`; `if (wi < 0.0f) wi = 0.0f;`; `if (1.0f < wi) wi = 1.0f;`; `if (wj < 0.0f) wj = 0.0f;`; `if (1.0f < wj) wj = 1.0f;`; `if (n < 0) {`
GT_FUNCTION(0x088CB9B0u, update_ring_record_weights, Void, (Game &game, Ptr<Object_088CB9B0> self, s32 n)) {
    s32 i = signed_of(self->window.start_index + static_cast<u32>(n));
    if (!(i < 0x24)) i -= 0x24;
    s32 j = i + 1;
    if (!(j < 0x24)) j = i - 0x23;
    const auto record = [&](s32 index) { return self + 0x640u + 36u * static_cast<u32>(index); };
    const Ptr<Object_088CB9B0_ri> ri = record(i);
    const Ptr<Object_088CB9B0_ri> rj = record(j);
    const Ptr<Object_088CB9B0_window> window = address_of(self->window);  // t0 of the asm
    const float low = window->low, high = window->high;
    const float xi = ri->f18, xj = rj->f18;
    const bool inside_i = low < xi && xi < high;
    const bool inside_j = low < xj && xj < high;
    const float rate = std::bit_cast<float>(0x3CA3D70Au);
    float wi = ri->weight;
    wi = wi + hot::psp_mul((inside_i ? 0.0f : 1.0f) - wi, rate);
    float wj = rj->weight;
    wj = wj + hot::psp_mul((inside_j ? 0.0f : 1.0f) - wj, rate);
    if (wi < 0.0f) wi = 0.0f;
    if (1.0f < wi) wi = 1.0f;
    if (wj < 0.0f) wj = 0.0f;
    if (1.0f < wj) wj = 1.0f;
    ri->weight = wi;
    rj->weight = wj;
    float scale;
    if (n < 0) {
        scale = hot::psp_mul(hot::psp_mul(static_cast<float>(n) / 0.0f, 0.5f), 0.5f);
    } else if (n < 0x1F) {
        scale = 0.5f;
    } else {
        scale = hot::psp_mul(hot::psp_mul(1.0f - static_cast<float>(n - 0x1E) / 5.0f, 0.5f), 0.5f);
    }
    ri->f20 = scale;
    const u32 divisor = self->divisor;
    const u32 remainder = mips_hi(static_cast<u32>(i), divisor);
    if (remainder != 0u) ri->f20 = hot::psp_mul(1.0f - wi, scale);
}

// locate_point_on_track_2(f12 = t, out, obj, arr): out = {x, y} floats, v0 = out. When t > 0 and not above obj[0x14] the search starts from t (f12 = t); otherwise (t <= 0 or obj[0x14] < t) a probe is made first: sp[0x14..0x1C] = arr[0..2] with sp[0x18] += 0.5f, sp[0x50] = 0, sp[0x54] = -1, cast_segment_down_to_floor(obj, sp + 0x20, sp + 0x14), sp[4] = sp[0x50], sp[8] = sp[0x54] and w = get_distance_along_track_2(obj, sp + 0x14, sp + 4) (f0, also stored at sp[0xC]); w < 0.0f gives out = {0.0f, -1.0f} and ends,
// otherwise t = w when 0.0f < w, else 0.0f. Then n = halfword obj[0x3C] (zero: out = {0, -1.0f}) and s = find_key_index_before_2(obj) (f12 = t); for i = 0, 1, ...: s = s - i (i even) or s + i (i odd), k = (s < 0 ? s + n : s) mod n, locate_point_between_rows_2(sp + 0xC, obj, arr, obj[0x60] + 40 * k, obj[0x60] + 40 * (k + 1) (0 added instead when k + 1 == n)) fills sp[0xC] and sp[0x10]; when 0.0f <= sp[0x10] the answer is out = {sp[0xC], sp[0x10]} and the loop ends; after n rounds (n re-read from obj[0x3C] every round) out = {0, -1.0f}.
// Branches the compared cases do not take (from `tools.decomp_gate coverage` of the fast gate, read against the asm by hand, branch targets and delay slots included): `if (t <= 0.0f || float_at(rt, obj + 0x14u) < t) {`; `for (u32 offset = 0u; offset != 0xCu; offset += 4u) put(rt, frame.at(0x14u) + offset, word(r...`; `if (w < 0.0f) {`; `t = (0.0f < w) ? float_at(rt, frame.at(0xCu)) : float_at(rt, frame.at(0u));`; `if (n != 0u) {`; `start = (round & 1u) == 0u ? start - round : start + round;`; `const u32 wrapped = signed_of(start) < 0 ? start + n : start;`; `const u32 next = base + ((n == k + 1u) ? 0u : 40u * (k + 1u));`; `if (0.0f <= found) {`; `if (!(signed_of(round) < signed_of(n))) break;`
GT_FUNCTION(0x08905300u, locate_point_on_track_2, Void, (Game &game, Ptr<Object_088FAC80> out, Ptr<Object_08903350> obj, Ptr<Object_08902C00_2> arr, float t)) {
    GT_FRAME(0x90u);
    GT_LOCAL(float, local_0, 0u);
    GT_LOCAL(Object_08904E08_2, local_4, 4u);
    GT_LOCAL(Object_08905000, local_C, 0xCu);
    GT_LOCAL(Object_088D2D10_1, local_20, 0x20u);
    if (t <= 0.0f || obj->period < t) {
        local_20.f34 = 0xFFFFFFFFu;
        local_20.f30 = 0u;
        for (u32 offset = 0u; offset != 0xCu; offset += 4u) put(game, frame.at(0x14u) + offset, word(game, arr + offset));
        put_float(game, frame.at(0x18u), float_at(game, frame.at(0x18u)) + 0.5f);
        cast_segment_down_to_floor(game, obj, &local_20, frame.at(0x14u));
        local_4.found = local_20.f30;
        local_4.key = local_20.f34;
        const float w = get_distance_along_track_2(game, obj, frame.at(0x14u), &local_4);
        local_C.f0 = w;
        if (w < 0.0f) {
            out->f0 = 0.0f;
            out->track_position = -1.0f;
            return;
        }
        local_0 = 0.0f;
        t = (0.0f < w) ? local_C.f0 : local_0;
    }
    u32 start = find_key_index_before_2(game, obj, t);
    u32 n = obj->record_count;
    if (n != 0u) {
        for (u32 round = 0u;;) {
            start = (round & 1u) == 0u ? start - round : start + round;
            const u32 wrapped = signed_of(start) < 0 ? start + n : start;
            const u32 k = mips_hi(wrapped, n);
            const Ptr<Object_08905000_3> base = obj->points;
            ++round;
            const Ptr<Object_08905000_3> current = base + 40u * k;
            const Ptr<Object_08905000_4> next = base + ((n == k + 1u) ? 0u : 40u * (k + 1u));
            locate_point_between_rows_2(game, &local_C, obj, address_of(arr->point), current, next);
            const float found = local_C.f4;
            if (0.0f <= found) {
                out->track_position = found;
                out->f0 = local_C.f0;
                return;
            }
            n = obj->record_count;
            if (!(signed_of(round) < signed_of(n))) break;
        }
    }
    out->track_position = -1.0f;
    out->f0 = 0.0f;
}

} // namespace gt::game
