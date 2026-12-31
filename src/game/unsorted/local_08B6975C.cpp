// Functions that share the helpers of this file.
#include "gt/globals/08C96.hpp"
#include "gt/globals/08CB6.hpp"
#include "gt/types/08B6.hpp"
#include "gt/functions/08B6.hpp"
#include "gt/functions/08B7.hpp"
#include "gt/game/typed.hpp"


namespace gt::game {

using namespace structured;

namespace {

struct Dbl {
    u32 lo;
    u32 hi;
};
Dbl split_double(u64 value) { return {static_cast<u32>(value), static_cast<u32>(value >> 32)}; }
void put_dbl(Game &game, u32 address, Dbl value) {
    put(game, address, value.lo);
    put(game, address + 4u, value.hi);
}
Dbl dbl_const(Game &game, u32 address) { return {word(game, address), word(game, address + 4u)}; }
Dbl dbl_sub(Game &game, Dbl a, Dbl b) { return split_double(subtract_doubles(game, a.lo, a.hi, b.lo, b.hi)); }
Dbl dbl_add(Game &game, Dbl a, Dbl b) { return split_double(double_add(game, a.lo, a.hi, b.lo, b.hi)); }
Dbl dbl_mul(Game &game, Dbl a, Dbl b) { return split_double(multiply_doubles(game, a.lo, a.hi, b.lo, b.hi)); }
s32 exponent_of(u32 high) { return static_cast<s32>((high << 1) >> 21); }

} // namespace

// Reduces a double (low, high) modulo pi/2 into out (16 bytes) and returns the quadrant.
GT_FUNCTION(0x08B6975Cu, reduce_angle_modulo_half_pi, Word, (Game &game, u32 low, u32 high, Ptr<Object_08B6975C_2> out)) {
    const Dbl x{low, high};
    const s32 sign_word = static_cast<s32>(high);
    const u32 ix = (high << 1) >> 1;
    Frame frame(game, 0x70u);
    if (!(0x3FE921FBu < ix)) {
        out->low_word = x.lo;
        out->f4 = x.hi;
        put(game, frame.at(0x2Cu), 0u);
        out->f8 = 0u;
        out->fC = 0u;
        return word(game, frame.at(0x2Cu));
    }
    if (!(0x4002D97Bu < ix)) {
        if (sign_word > 0) {
            const Dbl z = dbl_sub(game, x, dbl_const(game, data_08CB67C8));
            if (ix == 0x3FF921FBu) {
                put(game, frame.at(0x2Cu), 1u);
                const Dbl first = dbl_sub(game, z, dbl_const(game, data_08CB67D8));
                const Dbl second = dbl_sub(game, first, dbl_const(game, data_08CB67E0));
                put_dbl(game, out, second);
                const Dbl tail = dbl_sub(game, first, second);
                put_dbl(game, out + 8u, dbl_sub(game, tail, dbl_const(game, data_08CB67E0)));
            } else {
                const Dbl small = dbl_const(game, data_08CB67D0);
                put(game, frame.at(0x2Cu), 1u);
                const Dbl reduced = dbl_sub(game, z, small);
                put_dbl(game, out, reduced);
                const Dbl tail = dbl_sub(game, z, reduced);
                put_dbl(game, out + 8u, dbl_sub(game, tail, small));
            }
        } else {
            const Dbl z = dbl_add(game, x, dbl_const(game, data_08CB67C8));
            if (ix == 0x3FF921FBu) {
                put(game, frame.at(0x2Cu), 0xFFFFFFFFu);
                const Dbl first = dbl_add(game, z, dbl_const(game, data_08CB67D8));
                const Dbl second = dbl_add(game, first, dbl_const(game, data_08CB67E0));
                put_dbl(game, out, second);
                const Dbl tail = dbl_sub(game, first, second);
                put_dbl(game, out + 8u, dbl_add(game, tail, dbl_const(game, data_08CB67E0)));
            } else {
                const Dbl small = dbl_const(game, data_08CB67D0);
                put(game, frame.at(0x2Cu), 0xFFFFFFFFu);
                const Dbl reduced = dbl_add(game, z, small);
                put_dbl(game, out, reduced);
                const Dbl tail = dbl_sub(game, z, reduced);
                put_dbl(game, out + 8u, dbl_add(game, tail, small));
            }
        }
        return word(game, frame.at(0x2Cu));
    }
    if (!(0x413921FBu < ix)) {
        const Dbl magnitude = split_double(func_08B6E268(game, x.lo, x.hi));
        const Dbl scaled = dbl_mul(game, magnitude, dbl_const(game, data_08CB67E8));
        const Dbl rounded = dbl_add(game, scaled, dbl_const(game, data_08CB67F0));
        const u32 whole = convert_double_to_int(game, rounded.lo, rounded.hi);
        put(game, frame.at(0x2Cu), whole);
        const Dbl count = split_double(convert_int_to_double(game, whole));
        put_dbl(game, frame.at(0x30u), count);
        const Dbl piece = dbl_mul(game, Dbl{word(game, frame.at(0x30u)), word(game, frame.at(0x34u))}, dbl_const(game, data_08CB67F8));
        Dbl remainder = dbl_add(game, magnitude, piece);
        Dbl tail_term = dbl_mul(game, Dbl{word(game, frame.at(0x30u)), word(game, frame.at(0x34u))}, dbl_const(game, data_08CB67D0));
        const u32 frame_quadrant = word(game, frame.at(0x2Cu));
        bool refine = true;
        if (static_cast<s32>(frame_quadrant) < 0x20) {
            refine = ix == word(game, data_quadrant_reference_values + (frame_quadrant << 2) - 4u);
        }
        if (!refine) {
            put_dbl(game, out, dbl_sub(game, remainder, tail_term));
        } else {
            Dbl y0 = dbl_sub(game, remainder, tail_term);
            out->low_word = y0.lo;
            out->f4 = y0.hi;
            const s32 exponent = static_cast<s32>(ix) >> 20;
            if (!(exponent - exponent_of(y0.hi) < 0x11)) {
                const Dbl second_piece = dbl_mul(game, Dbl{word(game, frame.at(0x30u)), word(game, frame.at(0x34u))}, dbl_const(game, data_08CB67D8));
                const Dbl w2 = dbl_sub(game, remainder, second_piece);
                put(game, frame.at(0x20u), w2.lo);
                put(game, frame.at(0x24u), w2.hi);
                const Dbl second_tail = dbl_mul(game, Dbl{word(game, frame.at(0x30u)), word(game, frame.at(0x34u))}, dbl_const(game, data_08CB67E0));
                const Dbl step1 = dbl_sub(game, remainder, Dbl{word(game, frame.at(0x20u)), word(game, frame.at(0x24u))});
                const Dbl step2 = dbl_sub(game, step1, second_piece);
                const Dbl step3 = dbl_sub(game, second_tail, step2);
                y0 = dbl_sub(game, Dbl{word(game, frame.at(0x20u)), word(game, frame.at(0x24u))}, step3);
                out->low_word = y0.lo;
                out->f4 = y0.hi;
                remainder = Dbl{word(game, frame.at(0x20u)), word(game, frame.at(0x24u))};
                tail_term = step3;
                if (!(exponent - exponent_of(y0.hi) < 0x32)) {
                    const Dbl third_piece = dbl_mul(game, Dbl{word(game, frame.at(0x30u)), word(game, frame.at(0x34u))}, dbl_const(game, data_08CB6800));
                    const Dbl w3 = dbl_sub(game, Dbl{word(game, frame.at(0x20u)), word(game, frame.at(0x24u))}, third_piece);
                    const Dbl third_tail = dbl_mul(game, Dbl{word(game, frame.at(0x30u)), word(game, frame.at(0x34u))}, dbl_const(game, data_08CB6808));
                    const Dbl first_step = dbl_sub(game, Dbl{word(game, frame.at(0x20u)), word(game, frame.at(0x24u))}, w3);
                    const Dbl second_step = dbl_sub(game, first_step, third_piece);
                    const Dbl third_step = dbl_sub(game, third_tail, second_step);
                    y0 = dbl_sub(game, w3, third_step);
                    out->low_word = y0.lo;
                    out->f4 = y0.hi;
                    remainder = w3;
                    tail_term = third_step;
                }
            }
        }
        const Dbl stored{out->low_word, out->f4};
        const Dbl delta = dbl_sub(game, remainder, stored);
        const Dbl y1 = dbl_sub(game, delta, tail_term);
        out->f8 = y1.lo;
        out->fC = y1.hi;
        if (sign_word < 0) {
            out->f8 = y1.lo;
            out->fC = y1.hi ^ 0x80000000u;
            out->low_word = stored.lo;
            out->f4 = stored.hi ^ 0x80000000u;
            put(game, frame.at(0x2Cu), 0u - word(game, frame.at(0x2Cu)));
        }
        return word(game, frame.at(0x2Cu));
    }
    if (!(0x7FEFFFFFu < ix)) {
        const s32 exponent = static_cast<s32>((ix >> 20)) - 0x416;
        const Dbl scale = dbl_const(game, data_08CB6810);
        Dbl value{x.lo, ix - (static_cast<u32>(exponent) << 20)};
        put(game, frame.at(0x28u), static_cast<u32>(exponent));
        for (u32 index = 0u; index != 2u; ++index) {
            const u32 whole = convert_double_to_int(game, value.lo, value.hi);
            const Dbl chunk = split_double(convert_int_to_double(game, whole));
            put(game, frame.at(index * 8u), chunk.lo);
            put(game, frame.at(index * 8u + 4u), chunk.hi);
            const Dbl rest = dbl_sub(game, value, chunk);
            value = dbl_mul(game, rest, scale);
        }
        put(game, frame.at(0x10u), value.lo);
        put(game, frame.at(0x14u), value.hi);
        u32 pointer = frame.at(0x10u);
        u32 terms = 3u;
        for (;;) {
            const u32 zero_test = compare_doubles_for_power(game, word(game, pointer), word(game, pointer + 4u), 0u, 0u);
            pointer -= 8u;
            if (zero_test != 0u) break;
            terms -= 1u;
        }
        const u32 result = reduce_large_double_angle(game, frame.at(0u), out, word(game, frame.at(0x28u)), terms, 2u, data_08C96078);
        put(game, frame.at(0x2Cu), result);
        if (sign_word < 0) {
            const u32 out8 = out->f8;
            const u32 out4 = out->f4;
            const u32 outc = out->fC;
            out->f8 = out8;
            const u32 negated = 0u - word(game, frame.at(0x2Cu));
            const u32 out0 = out->low_word;
            out->fC = outc ^ 0x80000000u;
            put(game, frame.at(0x2Cu), negated);
            out->low_word = out0;
            out->f4 = out4 ^ 0x80000000u;
        }
        return word(game, frame.at(0x2Cu));
    }
    const Dbl nan = dbl_sub(game, x, x);
    out->low_word = nan.lo;
    put(game, frame.at(0x2Cu), 0u);
    out->f4 = nan.hi;
    out->f8 = nan.lo;
    out->fC = nan.hi;
    return word(game, frame.at(0x2Cu));
}

} // namespace gt::game
