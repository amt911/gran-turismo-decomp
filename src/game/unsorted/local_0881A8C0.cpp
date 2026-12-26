// Functions that share the helpers of this file.
#include "gt/functions/0881.hpp"
#include "gt/functions/088A.hpp"
#include "gt/functions/088B.hpp"
#include "gt/functions/0893.hpp"
#include "gt/functions/0895.hpp"
#include "gt/functions/0896.hpp"
#include "gt/functions/0898.hpp"
#include "gt/functions/0899.hpp"
#include "gt/functions/089E.hpp"
#include "gt/functions/08AE.hpp"
#include "gt/functions/08B2.hpp"
#include "gt/functions/08BD.hpp"
#include "gt/game/typed.hpp"


namespace gt::game {

using namespace structured;

namespace {

void init_list_head(Game &game, u32 self) {
    const u32 link = self + 0xCu;
    put(game, self, 0u);
    put(game, self + 4u, 0u);
    put(game, self + 0x18u, link);
    put(game, self + 0x1Cu, 0u);
    put(game, self + 0xCu, 0u);
    put(game, self + 0x10u, 0u);
    put(game, self + 0x14u, link);
}
void build_slot_table(Game &game, u32 self, u32 first, u32 slots, u32 count_word) {
    put(game, self + 0xCu, 0u);
    put(game, self, slots);
    put(game, self + 4u, count_word);
    put(game, self + 8u, 0u);
    const s32 count = static_cast<s32>(count_word);
    if (count <= 0) return;
    u32 slot = slots;
    u32 record = first;
    for (s32 i = 0; i < count; ++i) {
        put(game, slot, record);
        slot += 4u;
        record += 48u;
    }
}

} // namespace

// The low nibble of byte (offset + 2) of the record 0x0881A840 returns for the arguments it passes on.
GT_FUNCTION(0x0881A8C0u, func_0881A8C0, Word, (Game &game, u32 first, u32 second, u32 third, u32 fourth, u32 offset)) {
    Frame frame(game, 0x10u);
    const u32 record = func_0881A840(game, first, second, third, fourth);
    return u8_at(game, record + offset + 0x2u) & 0xFu;
}

// With a child at this + 0x18, tail-calls 0x0893AD80(child) with the same output pointers; without one, writes zero
// to the word and four floats given.
GT_FUNCTION(0x088A3D88u, func_088A3D88, Float, (Game &game, u32 self, u32 out_word, u32 out_f1, u32 out_f2, u32 out_f3,
                                                u32 out_f4)) {
    const u32 child = word(game, self + 0x18u);
    if (child != 0u) return func_0893AD80(game, child, out_word, out_f1, out_f2, out_f3, out_f4);
    put(game, out_word, 0u);
    put_float(game, out_f1, 0.0f);
    put_float(game, out_f2, 0.0f);
    put_float(game, out_f3, 0.0f);
    put_float(game, out_f4, 0.0f);
    return 0.0f;
}

// Runs 0x0896275C on *self and then tail-calls 0x0896275C on *self + 0x10.
GT_FUNCTION(0x088AA698u, func_088AA698, Void, (Game &game, u32 self)) {
    Frame frame(game, 0x10u);
    func_0896275C(game, word(game, self));
    const u32 second = word(game, self) + 0x10u;
    frame.close();
    func_0896275C(game, second);
}

// Sets up a list head in self (a null pair at +0/+4, empty links at +0xC..+0x1C, the loop head at +0x14) and
// tail-calls 0x08B28D34 on self + 0x20.
GT_FUNCTION(0x088B07B8u, func_088B07B8, Void, (Game &game, u32 self)) {
    init_list_head(game, self);
    func_08B28D34(game, self + 0x20u);
}

// Same list-head setup as 0x088B07B8 and the same tail call on self + 0x20.
GT_FUNCTION(0x088B07E8u, func_088B07E8, Word, (Game &game, u32 self)) {
    init_list_head(game, self);
    return func_08B28D34(game, self + 0x20u);
}

// Bounds-checks index against the signed +8 count and index >= 0, then returns the low word of the accumulator
// (hi:lo) + index * word(object+0xC), with lo seeded from word(object+0x10); v0 = 0 when out of range.
GT_FUNCTION(0x0893A0D0u, func_0893A0D0, Word, (Game &game, u32 object, u32 index_word)) {
    const s32 index = static_cast<s32>(index_word);
    if (index < 0 || index >= static_cast<s32>(word(game, object + 8u))) return 0u;
    const u32 stride = word(game, object + 0xCu);
    const u32 low = word(game, object + 0x10u);
    return low + static_cast<u32>(index) * stride;
}

// Float helper: scales angle by 2*pi, squares radius, multiplies factor by the scaled angle and then angle by that
// product, divides by the squared radius and stores the results to *out_angle and *out_ratio.
GT_FUNCTION(0x0895EDD8u, func_0895EDD8, Void, (Game &game, u32 out_ratio, u32 out_angle, float factor, float radius,
                                               float angle)) {
    const float turned = psp_mul(angle, float_of(0x40C90FDBu));
    const float radius_sq = psp_mul(radius, radius);
    const float product = psp_mul(turned, factor);
    const float result = psp_mul(turned, product);
    put_float(game, out_angle, result);
    put_float(game, out_ratio, result / radius_sq);
}

// func_08961058 with other constants:
GT_FUNCTION(0x08961024u, func_08961024, Void, (Game &game, u32 self, u32 first, u32 slots, u32 count_word)) {
    build_slot_table(game, self, first, slots, count_word);
}

// func_08961058(this, first, slots, count): a table of `count` slots pointing at 48-byte records.
GT_FUNCTION(0x08961058u, func_08961058, Void, (Game &game, u32 self, u32 first, u32 slots, u32 count_word)) {
    build_slot_table(game, self, first, slots, count_word);
}

// Walks the circular list from the header's first word (a node equal to the header ends it) comparing wanted with
// each node's word +8; a match is tail-called in 0x08BDFFD0 with the node as its second argument.
GT_FUNCTION(0x08961374u, func_08961374, Void, (Game &game, u32 header, u32 wanted)) {
    u32 node = word(game, header);
    while (node != header) {
        const u32 value = word(game, node + 8u);
        if (wanted == value) {
            func_08BDFFD0(game, header, node);
            return;
        }
        node = word(game, node);
    }
}

// Tail-calls 0x08995064 on the object with floats built from its integer and float fields at +0x4A8, +0x4B8 and +0x4AC.
GT_FUNCTION(0x0898D9C0u, func_0898D9C0, Void, (Game &game, u32 self)) {
    const float first = static_cast<float>(s32_at(game, self + 0x4A8u));
    const float third = float_at(game, self + 0x4B8u);
    const float second = static_cast<float>(s32_at(game, self + 0x4ACu));
    func_08995064(game, self, first - third - second, second, first, 0.0f);
}

// Bounds-checks index against the signed +0x154 field and low against the +0x158 field, then returns the low
// word of the accumulator (hi:lo) + index * word(object+0x158) with lo seeded from low; -1 when either fails.
GT_FUNCTION(0x089E4DE0u, func_089E4DE0, Word, (Game &game, u32 object, u32 index_word, u32 low)) {
    const s32 index = static_cast<s32>(index_word);
    if (index < static_cast<s32>(word(game, object + 0x154u))) {
        const u32 stride = word(game, object + 0x158u);
        if (static_cast<s32>(low) < static_cast<s32>(stride)) return low + static_cast<u32>(index) * stride;
    }
    return 0xFFFFFFFFu;
}

// Returns the object address plus 0x20A0 plus (word at +0x2094 + addend) / (word at +0x2098), the unsigned remainder.
GT_FUNCTION(0x08AECFE4u, func_08AECFE4, Word, (Game &game, u32 object, u32 addend)) {
    const u32 divisor = word(game, object + 0x2098u);
    if (divisor == 0u) return 0u;
    const u32 offset = word(game, object + 0x2094u) + addend;
    return object + static_cast<u32>(remainder(signed_of(offset), signed_of(divisor))) + 0x20A0u;
}

// Returns the 64-bit result of 0x08B2DF58 plus 0x7E90.
GT_FUNCTION(0x08B2E030u, func_08B2E030, DoubleWord, (Game &game)) {
    Frame frame(game, 0x10u);
    const u64 result = func_08B2DF58(game);
    const u64 sum = result + 0x7E90u;
    return pair(static_cast<u32>(sum), static_cast<u32>(sum >> 32));
}

} // namespace gt::game
