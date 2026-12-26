// Structured rewrites of functions from 08B35DDC on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/functions/088A.hpp"
#include "gt/functions/088C.hpp"
#include "gt/functions/088F.hpp"
#include "gt/functions/0895.hpp"
#include "gt/functions/08A5.hpp"
#include "gt/functions/08A6.hpp"
#include "gt/functions/08A7.hpp"
#include "gt/functions/08A9.hpp"
#include "gt/functions/08AD.hpp"
#include "gt/functions/08B2.hpp"
#include "gt/functions/08B3.hpp"
#include "gt/functions/08B4.hpp"
#include "gt/functions/08B7.hpp"
#include "gt/functions/08B8.hpp"
#include "gt/functions/08C3.hpp"
#include "gt/game/typed.hpp"
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_08B35DDC {

using namespace gt::game::structured;

namespace {

// The float widened to a double by 0x08B70F28, as the two words of the double.
static u64 to_double_042(Runtime &rt, AllegrexContext &ctx, float value) {
    const auto result = call_full(rt, ctx, 0x08B70F28u, {}, {value});
    return static_cast<u64>(result.v1) << 32 | result.v0;
}

// Returns `object` after reporting it (with the class name at `name`) when it is null.
static u32 required_102(Runtime &rt, AllegrexContext &ctx, u32 object, u32 name) {
    if (object == 0u) call(rt, ctx, guest::null_object_check, {name});
    return object;
}

// Releases the counted string whose characters start at `data` (header 0xC bytes below; the shared empty one stays). `scratch`
// is the second argument of the free.
static void release_string_102(Runtime &rt, AllegrexContext &ctx, u32 data, u32 scratch) {
    const u32 header = data - 0xCu;
    if (header == 0x08D74FD0u) return;
    if (signed_of(call(rt, ctx, 0x08B60804u, {data - 4u, 0xFFFFFFFFu})) <= 0) call(rt, ctx, 0x08B8542Cu, {header, scratch});
}

} // namespace

} // namespace st_08B35DDC
} // namespace gt::game

namespace gt::game {

using namespace structured;
using namespace st_08B35DDC;

// Stores the color of the object at self + 8 in self + 0x2FC, fills the 0x80-byte buffer at self + 0x1E8 and points self + 0x30 at that object.
GT_FUNCTION(0x088A3FF0u, func_088A3FF0, Void, (Game &game, u32 self)) {
    Frame frame(game, 0x10u);
    const u32 inner = self + 8u;
    const u32 color = CarParameter_color(game, inner);
    put(game, self + 0x2FCu, color);
    func_088A60E8(game, inner, self + 0x1E8u, 0x80u);
    put(game, self + 0x30u, inner);
}

// Records float argument 0 as a whole percentage at +0xBC, adds a step chosen by that level to the counter at +0xC0 (while
// below 30000) and accumulates at +0xC4 a term from 0x08B499B8(float argument 1), scaled by float argument 2.
GT_FUNCTION(0x088CF5F4u, func_088CF5F4, Void, (Game &game, u32 object, float f0, float phase, float scale)) {
    const s32 level = gt::trunc_word(f0 * 100.0f);
    Frame frame(game, 0x20u);
    const u32 counter = word(game, object + 0xC0u);
    const bool below_limit = signed_of(counter) < 0x7530;
    put(game, object + 0xBCu, static_cast<u32>(level));
    if (!below_limit) {
    } else if (level >= static_cast<s32>(u8_at(game, object + 0x48u))) {
        const u32 next = counter + u8_at(game, object + 0x49u);
        put(game, object + 0xC0u, next);
    } else if (level >= static_cast<s32>(u8_at(game, object + 0x46u))) {
        const u32 next = counter + u8_at(game, object + 0x47u);
        put(game, object + 0xC0u, next);
    } else if (level < static_cast<s32>(u8_at(game, object + 0x44u))) {
        put(game, object + 0xC0u, counter + 0xAu);
    } else {
        const u32 next = counter + u8_at(game, object + 0x45u);
        put(game, object + 0xC0u, next);
    }
    const float total = float_at(game, object + 0xC4u);
    const float wave = func_08B499B8(game, phase);
    put_float(game, object + 0xC4u, total + psp_mul(wave, scale) * float_of(0x3C88AB7Cu));
}

// a0 = five floats: stores f12, f13 and 2 * f14, then at +8 the value (4/3 pi f14^3) * f12 and at +0xC pi * f14^2,
// both computed in double precision.
GT_FUNCTION(0x088F63C8u, func_088F63C8, Void, (Game &game, u32 out, float density, float second, float radius)) {
    Frame frame(game, 0x20u);
    const float square = psp_mul(radius, radius);
    put_float(game, out, density);
    put_float(game, out + 4u, second);
    put_float(game, out + 0x10u, radius + radius);

    const u64 cube = to_double_042(game.rt, game.ctx, psp_mul(radius, square));
    u64 volume = func_08B71394(game, static_cast<u32>(cube), static_cast<u32>(cube >> 32), 0x54442D18u, 0x400921FBu);  // * pi
    volume = func_08B71394(game, static_cast<u32>(volume), static_cast<u32>(volume >> 32), 0u, 0x40100000u);  // * 4.0
    volume = func_08B71720(game, static_cast<u32>(volume), static_cast<u32>(volume >> 32), 0u, 0x40080000u);  // / 3.0
    const u64 factor = to_double_042(game.rt, game.ctx, density);
    const u64 mass = func_08B71394(game, static_cast<u32>(volume), static_cast<u32>(volume >> 32), static_cast<u32>(factor), static_cast<u32>(factor >> 32));
    put_float(game, out + 8u,
              func_08B71EC8(game, static_cast<u32>(mass), static_cast<u32>(mass >> 32)));

    const u64 wide_square = to_double_042(game.rt, game.ctx, square);
    const u64 area = func_08B71394(game, static_cast<u32>(wide_square), static_cast<u32>(wide_square >> 32), 0x54442D18u, 0x400921FBu);
    put_float(game, out + 0xCu,
              func_08B71EC8(game, static_cast<u32>(area), static_cast<u32>(area >> 32)));
}

// Calls 0x08B49D7C with f13 * f12 and writes six floats through arguments 0-5: two values scaled by f16 and f15 over f14,
// their doubles, and the constants 0.3 and 0.7.
GT_FUNCTION(0x0895EE04u, func_0895EE04, Void,
            (Game &game, u32 first_out, u32 second_out, u32 first_double_out, u32 second_double_out, u32 low_out, u32 high_out, float f0, float f1, float divisor, float first_factor, float second_factor)) {
    const float input = psp_mul(f1, f0);
    Frame frame(game, 0x30u);
    const float result = func_08B49D7C(game, input);
    const float doubled = result + result;
    const float low = float_of(0x3E99999Au);
    const float inverse = low / divisor;
    const float two = float_of(0x3FFFFFFFu);
    const float second_scaled = psp_mul(doubled, second_factor);
    const float first_scaled = psp_mul(doubled, first_factor);
    const float second = psp_mul(inverse, second_scaled / divisor);
    const float first = psp_mul(first_scaled / divisor, inverse);
    put_float(game, first_out, first);
    put_float(game, second_out, second);
    put_float(game, first_double_out, psp_mul(float_at(game, first_out), two));
    put_float(game, second_double_out, psp_mul(float_at(game, second_out), two));
    put_float(game, low_out, low);
    put_float(game, high_out, float_of(0x3F333333u));
}

// When 0x08A69530 accepts the string made from `name`, looks up the object for it and hands it with `value` to 0x08B7C830 on
// `self`. Returns 1 when that happened, else 0.
GT_FUNCTION(0x08A9FFD0u, func_08A9FFD0, Void, (Game &game, u32 self, u32 value, u32 name)) {
    Frame frame(game, 0x40u);
    const u32 text = frame.at(8u);
    func_08B85EB8(game, text, name, frame.at(1u));
    const u32 accepted = func_08A69530(game, text);
    const u32 data = word(game, text);
    release_string_102(game.rt, game.ctx, data, frame.at(0u));
    if (accepted == 0u) {
        return;
    }

    const u32 owner = frame.at(0xCu), found = frame.at(0x10u), key = frame.at(4u);
    func_08A9DD14(game, owner);
    func_08A6D2D4(game, found, 0x08CFF348u);
    const u32 handle = required_102(game.rt, game.ctx, word(game, owner), 0x08CB277Cu);
    const u32 slot = func_08A9BD30(game, handle);
    const u32 object = required_102(game.rt, game.ctx, word(game, slot), 0x08CB2784u);
    func_08A69B3C(game, key, name);
    func_08A7BFD0(game, object, found, key);
    func_08A69D68(game, key);

    const u32 pending = word(game, found);
    if (pending != 0u) {
        const u32 made = func_08A6BFFC(game, pending);
        func_08B7C830(game, self, made, value);
    }
    gt_core_holder_destroy(game, found);
    gt_core_holder_destroy(game, owner);
}

// Reserves room for count (a1) entries of stride (a2) bytes (count padded to a multiple of four) in the object (a0): runs
// 0x08C3E138(object, count, stride), 0x08B2AE10(object + 0x1C, stride), 0x08B2B5E0(bytes), then tail-calls
// 0x08B2B760(object, answer, bytes, padded).
GT_FUNCTION(0x08AD6854u, func_08AD6854, Void, (Game &game, u32 self, u32 count, u32 stride)) {
    const u32 padded = (count + 3u) & ~3u;
    const u32 bytes = stride * padded;
    u32 answer = 0u;
    {
        Frame frame(game, 0x20u);
        func_08C3E138(game, self);
        func_08B2AE10(game, self + 0x1Cu, stride);
        answer = func_08B2B5E0(game, bytes);
    }
    func_08B2B760(game, self, answer, bytes, padded);
}

// Allocates the low 32 bits of the signed product a0 * a1 with 0x08B35DA0 and, when the block is not null, clears it
// with 0x08B36018. Returns the block.
GT_FUNCTION(0x08B35DDCu, gt_libc_calloc, Word, (Game &game, u32 first, u32 second)) {
    Frame frame(game, 0x10u);
    const u32 size = first * second;
    const u32 block = static_cast<u32>(gt_libc_malloc(game, size));
    if (block != 0u) gt_libc_memset(game, block, 0u, size);
    return block;
}

// object (a0): calls 0x08B498AC with f12 / 2 to get two floats; stores them at +0 and +0xC, zeros at +4 and +8.
GT_FUNCTION(0x08B4BDB0u, func_08B4BDB0, Void, (Game &game, u32 object, float f0)) {
    const float half_angle = psp_mul(f0, 0.5f);
    Frame frame(game, 0x20u);
    func_08B498AC(game, frame.at(0u), frame.at(4u), half_angle);
    const float first = float_at(game, frame.at(0u));
    const float second = float_at(game, frame.at(4u));
    put(game, object + 4u, 0u);
    put_float(game, object + 0xCu, second);
    put_float(game, object + 0u, first);
    put(game, object + 8u, 0u);
}

// object (a0): calls 0x08B498AC with f12 / 2; stores the two floats at +4 and +0xC, zeros at +0 and +8.
GT_FUNCTION(0x08B4BEC8u, func_08B4BEC8, Void, (Game &game, u32 object, float f0)) {
    const float half_angle = psp_mul(f0, 0.5f);
    Frame frame(game, 0x20u);
    func_08B498AC(game, frame.at(0u), frame.at(4u), half_angle);
    const float first = float_at(game, frame.at(0u));
    const float second = float_at(game, frame.at(4u));
    put(game, object + 0u, 0u);
    put_float(game, object + 0xCu, second);
    put_float(game, object + 4u, first);
    put(game, object + 8u, 0u);
}

// object (a0): calls 0x08B498AC with f12 / 2; stores the two floats at +8 and +0xC, zeros at +0 and +4.
GT_FUNCTION(0x08B4BFE0u, func_08B4BFE0, Void, (Game &game, u32 object, float f0)) {
    const float half_angle = psp_mul(f0, 0.5f);
    Frame frame(game, 0x20u);
    func_08B498AC(game, frame.at(0u), frame.at(4u), half_angle);
    const float first = float_at(game, frame.at(0u));
    const float second = float_at(game, frame.at(4u));
    put(game, object + 0u, 0u);
    put_float(game, object + 0xCu, second);
    put_float(game, object + 8u, first);
    put(game, object + 4u, 0u);
}

// Big number from a decimal string (context, digits, integer_length, total_length, first_value): starts at first_value and does
// number = number * 10 + digit through 0x08B81378 for the digits from index 9 on, skipping one character (the point) after the integer part.
GT_FUNCTION(0x08B81488u, func_08B81488, Word,
            (Game &game, u32 context, u32 digits, s32 integer_length, s32 total_length, u32 first_value)) {
    Frame frame(game, 0x20u);

    const s32 words = signed_of(static_cast<u32>(total_length) + 8u) / 9;
    u32 size_class = 0u;
    if (words >= 2) {
        u32 capacity = 1u;
        do {
            capacity <<= 1;
            ++size_class;
        } while (signed_of(capacity) < words);
    }
    u32 number = func_08B82260(game, context, size_class);
    put(game, number + 0x14u, first_value);
    put(game, number + 0x10u, 1u);

    s32 consumed = 9;
    u32 cursor = digits + 10u;
    if (integer_length >= 10) {
        u32 position = digits + 9u;
        do {
            const u32 digit = static_cast<u32>(s8_at(game, position)) - '0';
            number = func_08B81378(game, context, number, 10u, digit);
            ++consumed;
            ++position;
        } while (consumed != integer_length);
        cursor = position + 1u;
    }
    if (consumed < total_length) {
        const u32 end = cursor + static_cast<u32>(total_length - consumed);
        for (u32 position = cursor; position != end; ++position) {
            const u32 digit = static_cast<u32>(s8_at(game, position)) - '0';
            number = func_08B81378(game, context, number, 10u, digit);
        }
    }
    return number;
}

} // namespace gt::game
