// Structured rewrites of functions from 08B35DDC on, in address order (each was a register-style body before; same address, same behaviour).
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

// Allocates the low 32 bits of the signed product a0 * a1 with 0x08B35DA0 and, when the block is not null, clears it
// with 0x08B36018. Returns the block.
void func_08B35DDC(Runtime &rt, AllegrexContext &ctx) {
    const u32 first = argument(ctx, 0);
    const u32 second = argument(ctx, 1);
    GuestFrame frame(ctx, 0x10u);
    const u32 size = first * second;
    const u32 block = call(rt, ctx, guest::malloc, {size});
    if (block != 0u) call(rt, ctx, guest::memset, {block, 0u, size});
    give(ctx, block);
}

// Big number from a decimal string (context, digits, integer_length, total_length, first_value): starts at first_value and does
// number = number * 10 + digit through 0x08B81378 for the digits from index 9 on, skipping one character (the point) after the integer part.
void func_08B81488(Runtime &rt, AllegrexContext &ctx) {
    const u32 context = argument(ctx, 0);
    const u32 digits = argument(ctx, 1);
    const s32 integer_length = signed_of(argument(ctx, 2));
    const s32 total_length = signed_of(argument(ctx, 3));
    const u32 first_value = argument(ctx, 4);
    GuestFrame frame(ctx, 0x20u);

    const s32 words = signed_of(static_cast<u32>(total_length) + 8u) / 9;
    u32 size_class = 0u;
    if (words >= 2) {
        u32 capacity = 1u;
        do {
            capacity <<= 1;
            ++size_class;
        } while (signed_of(capacity) < words);
    }
    u32 number = call(rt, ctx, 0x08B82260u, {context, size_class});
    put(rt, number + 0x14u, first_value);
    put(rt, number + 0x10u, 1u);

    s32 consumed = 9;
    u32 cursor = digits + 10u;
    if (integer_length >= 10) {
        u32 position = digits + 9u;
        do {
            const u32 digit = static_cast<u32>(s8_at(rt, position)) - '0';
            number = call(rt, ctx, 0x08B81378u, {context, number, 10u, digit});
            ++consumed;
            ++position;
        } while (consumed != integer_length);
        cursor = position + 1u;
    }
    if (consumed < total_length) {
        const u32 end = cursor + static_cast<u32>(total_length - consumed);
        for (u32 position = cursor; position != end; ++position) {
            const u32 digit = static_cast<u32>(s8_at(rt, position)) - '0';
            number = call(rt, ctx, 0x08B81378u, {context, number, 10u, digit});
        }
    }
    give(ctx, number);
}

// Stores the color of the object at self + 8 in self + 0x2FC, fills the 0x80-byte buffer at self + 0x1E8 and points self + 0x30 at that object.
void func_088A3FF0(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    GuestFrame frame(ctx, 0x10u);
    const u32 inner = self + 8u;
    const u32 color = call(rt, ctx, guest::color, {inner});
    put(rt, self + 0x2FCu, color);
    call(rt, ctx, 0x088A60E8u, {inner, self + 0x1E8u, 0x80u});
    put(rt, self + 0x30u, inner);
}

// object (a0): calls 0x08B498AC with f12 / 2 to get two floats; stores them at +0 and +0xC, zeros at +4 and +8.
void func_08B4BDB0(Runtime &rt, AllegrexContext &ctx) {
    const float half_angle = psp_mul(float_argument(ctx, 0), 0.5f);
    GuestFrame frame(ctx, 0x20u);
    const u32 object = argument(ctx, 0);
    call(rt, ctx, 0x08B498ACu, {frame.at(0u), frame.at(4u)}, {half_angle});
    const float first = float_at(rt, frame.at(0u));
    const float second = float_at(rt, frame.at(4u));
    put(rt, object + 4u, 0u);
    put_float(rt, object + 0xCu, second);
    put_float(rt, object + 0u, first);
    put(rt, object + 8u, 0u);
}

// Records float argument 0 as a whole percentage at +0xBC, adds a step chosen by that level to the counter at +0xC0 (while
// below 30000) and accumulates at +0xC4 a term from 0x08B499B8(float argument 1), scaled by float argument 2.
void func_088CF5F4(Runtime &rt, AllegrexContext &ctx) {
    const u32 object = argument(ctx, 0);
    const float phase = float_argument(ctx, 1);
    const float scale = float_argument(ctx, 2);
    const s32 level = gt::trunc_word(float_argument(ctx, 0) * 100.0f);
    GuestFrame frame(ctx, 0x20u);
    const u32 counter = word(rt, object + 0xC0u);
    const bool below_limit = signed_of(counter) < 0x7530;
    put(rt, object + 0xBCu, static_cast<u32>(level));
    if (!below_limit) {
        give(ctx, 0u);
    } else if (level >= static_cast<s32>(u8_at(rt, object + 0x48u))) {
        const u32 next = counter + u8_at(rt, object + 0x49u);
        put(rt, object + 0xC0u, next);
        give(ctx, next);
    } else if (level >= static_cast<s32>(u8_at(rt, object + 0x46u))) {
        const u32 next = counter + u8_at(rt, object + 0x47u);
        put(rt, object + 0xC0u, next);
        give(ctx, next);
    } else if (level < static_cast<s32>(u8_at(rt, object + 0x44u))) {
        put(rt, object + 0xC0u, counter + 0xAu);
        give(ctx, 1u);
    } else {
        const u32 next = counter + u8_at(rt, object + 0x45u);
        put(rt, object + 0xC0u, next);
        give(ctx, next);
    }
    const float total = float_at(rt, object + 0xC4u);
    const float wave = call_float(rt, ctx, 0x08B499B8u, {counter}, {phase});
    put_float(rt, object + 0xC4u, total + psp_mul(wave, scale) * float_of(0x3C88AB7Cu));
}

// object (a0): calls 0x08B498AC with f12 / 2; stores the two floats at +4 and +0xC, zeros at +0 and +8.
void func_08B4BEC8(Runtime &rt, AllegrexContext &ctx) {
    const float half_angle = psp_mul(float_argument(ctx, 0), 0.5f);
    GuestFrame frame(ctx, 0x20u);
    const u32 object = argument(ctx, 0);
    call(rt, ctx, 0x08B498ACu, {frame.at(0u), frame.at(4u)}, {half_angle});
    const float first = float_at(rt, frame.at(0u));
    const float second = float_at(rt, frame.at(4u));
    put(rt, object + 0u, 0u);
    put_float(rt, object + 0xCu, second);
    put_float(rt, object + 4u, first);
    put(rt, object + 8u, 0u);
}

// a0 = five floats: stores f12, f13 and 2 * f14, then at +8 the value (4/3 pi f14^3) * f12 and at +0xC pi * f14^2,
// both computed in double precision.
void func_088F63C8(Runtime &rt, AllegrexContext &ctx) {
    const u32 out = argument(ctx, 0);
    const float density = float_argument(ctx, 0);
    const float second = float_argument(ctx, 1);
    const float radius = float_argument(ctx, 2);
    GuestFrame frame(ctx, 0x20u);
    const float square = psp_mul(radius, radius);
    put_float(rt, out, density);
    put_float(rt, out + 4u, second);
    put_float(rt, out + 0x10u, radius + radius);

    const u64 cube = to_double_042(rt, ctx, psp_mul(radius, square));
    u64 volume = call_wide(rt, ctx, 0x08B71394u,
                           {static_cast<u32>(cube), static_cast<u32>(cube >> 32), 0x54442D18u, 0x400921FBu});  // * pi
    volume = call_wide(rt, ctx, 0x08B71394u,
                       {static_cast<u32>(volume), static_cast<u32>(volume >> 32), 0u, 0x40100000u});  // * 4.0
    volume = call_wide(rt, ctx, 0x08B71720u,
                       {static_cast<u32>(volume), static_cast<u32>(volume >> 32), 0u, 0x40080000u});  // / 3.0
    const u64 factor = to_double_042(rt, ctx, density);
    const u64 mass = call_wide(rt, ctx, 0x08B71394u,
                               {static_cast<u32>(volume), static_cast<u32>(volume >> 32), static_cast<u32>(factor),
                                static_cast<u32>(factor >> 32)});
    put_float(rt, out + 8u,
              call_float(rt, ctx, 0x08B71EC8u, {static_cast<u32>(mass), static_cast<u32>(mass >> 32)}));

    const u64 wide_square = to_double_042(rt, ctx, square);
    const u64 area = call_wide(rt, ctx, 0x08B71394u,
                               {static_cast<u32>(wide_square), static_cast<u32>(wide_square >> 32), 0x54442D18u,
                                0x400921FBu});
    put_float(rt, out + 0xCu,
              call_float(rt, ctx, 0x08B71EC8u, {static_cast<u32>(area), static_cast<u32>(area >> 32)}));
}

// object (a0): calls 0x08B498AC with f12 / 2; stores the two floats at +8 and +0xC, zeros at +0 and +4.
void func_08B4BFE0(Runtime &rt, AllegrexContext &ctx) {
    const float half_angle = psp_mul(float_argument(ctx, 0), 0.5f);
    GuestFrame frame(ctx, 0x20u);
    const u32 object = argument(ctx, 0);
    call(rt, ctx, 0x08B498ACu, {frame.at(0u), frame.at(4u)}, {half_angle});
    const float first = float_at(rt, frame.at(0u));
    const float second = float_at(rt, frame.at(4u));
    put(rt, object + 0u, 0u);
    put_float(rt, object + 0xCu, second);
    put_float(rt, object + 8u, first);
    put(rt, object + 4u, 0u);
}

// Calls 0x08B49D7C with f13 * f12 and writes six floats through arguments 0-5: two values scaled by f16 and f15 over f14,
// their doubles, and the constants 0.3 and 0.7.
void func_0895EE04(Runtime &rt, AllegrexContext &ctx) {
    const u32 first_out = argument(ctx, 0);
    const u32 second_out = argument(ctx, 1);
    const u32 first_double_out = argument(ctx, 2);
    const u32 second_double_out = argument(ctx, 3);
    const u32 low_out = argument(ctx, 4);
    const u32 high_out = argument(ctx, 5);
    const float divisor = float_argument(ctx, 2);
    const float first_factor = float_argument(ctx, 3);
    const float second_factor = float_argument(ctx, 4);
    const float input = psp_mul(float_argument(ctx, 1), float_argument(ctx, 0));
    GuestFrame frame(ctx, 0x30u);
    const float result = call_float(rt, ctx, 0x08B49D7Cu, {}, {input});
    const float doubled = result + result;
    const float low = float_of(0x3E99999Au);
    const float inverse = low / divisor;
    const float two = float_of(0x3FFFFFFFu);
    const float second_scaled = psp_mul(doubled, second_factor);
    const float first_scaled = psp_mul(doubled, first_factor);
    const float second = psp_mul(inverse, second_scaled / divisor);
    const float first = psp_mul(first_scaled / divisor, inverse);
    put_float(rt, first_out, first);
    put_float(rt, second_out, second);
    put_float(rt, first_double_out, psp_mul(float_at(rt, first_out), two));
    put_float(rt, second_double_out, psp_mul(float_at(rt, second_out), two));
    put_float(rt, low_out, low);
    put_float(rt, high_out, float_of(0x3F333333u));
}

// When 0x08A69530 accepts the string made from `name`, looks up the object for it and hands it with `value` to 0x08B7C830 on
// `self`. Returns 1 when that happened, else 0.
void func_08A9FFD0(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    const u32 value = argument(ctx, 1);
    const u32 name = argument(ctx, 2);
    GuestFrame frame(ctx, 0x40u);
    const u32 text = frame.at(8u);
    call(rt, ctx, 0x08B85EB8u, {text, name, frame.at(1u)});
    const u32 accepted = call(rt, ctx, 0x08A69530u, {text});
    const u32 data = word(rt, text);
    if (data - 0xCu == 0x08D74FD0u) give(ctx, 0x08D74FD0u);
    release_string_102(rt, ctx, data, frame.at(0u));
    if (accepted == 0u) {
        give(ctx, 0u);
        return;
    }

    const u32 owner = frame.at(0xCu), found = frame.at(0x10u), key = frame.at(4u);
    call(rt, ctx, 0x08A9DD14u, {owner});
    call(rt, ctx, 0x08A6D2D4u, {found, 0x08CFF348u});
    const u32 handle = required_102(rt, ctx, word(rt, owner), 0x08CB277Cu);
    const u32 slot = call(rt, ctx, 0x08A9BD30u, {handle});
    const u32 object = required_102(rt, ctx, word(rt, slot), 0x08CB2784u);
    call(rt, ctx, 0x08A69B3Cu, {key, name});
    call(rt, ctx, 0x08A7BFD0u, {object, found, key});
    call(rt, ctx, 0x08A69D68u, {key});

    u32 done = 0u;
    const u32 pending = word(rt, found);
    if (pending != 0u) {
        done = 1u;
        const u32 made = call(rt, ctx, 0x08A6BFFCu, {pending});
        call(rt, ctx, 0x08B7C830u, {self, made, value});
    }
    call(rt, ctx, guest::holder_destroy, {found});
    call(rt, ctx, guest::holder_destroy, {owner});
    give(ctx, done);
}

// Reserves room for count (a1) entries of stride (a2) bytes (count padded to a multiple of four) in the object (a0): runs
// 0x08C3E138(object, count, stride), 0x08B2AE10(object + 0x1C, stride), 0x08B2B5E0(bytes), then tail-calls
// 0x08B2B760(object, answer, bytes, padded).
void func_08AD6854(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    const u32 count = argument(ctx, 1);
    const u32 stride = argument(ctx, 2);
    const u32 padded = (count + 3u) & ~3u;
    const u32 bytes = stride * padded;
    u32 answer = 0u;
    {
        GuestFrame frame(ctx, 0x20u);
        call(rt, ctx, 0x08C3E138u, {self, count, stride});
        call(rt, ctx, 0x08B2AE10u, {self + 0x1Cu, stride});
        answer = call(rt, ctx, 0x08B2B5E0u, {bytes});
        give(ctx, answer);
    }
    tail_call(ctx, 0x08B2B760u, {self, answer, bytes, padded});
}

} // namespace st_08B35DDC
} // namespace gt::game

GT_DECOMP(0x08B35DDCu, gt::game::st_08B35DDC::func_08B35DDC, gt::ReturnKind::Word);
GT_DECOMP(0x08B81488u, gt::game::st_08B35DDC::func_08B81488, gt::ReturnKind::Word);
GT_DECOMP(0x088A3FF0u, gt::game::st_08B35DDC::func_088A3FF0, gt::ReturnKind::Word);
GT_DECOMP(0x08B4BDB0u, gt::game::st_08B35DDC::func_08B4BDB0, gt::ReturnKind::Word);
GT_DECOMP(0x088CF5F4u, gt::game::st_08B35DDC::func_088CF5F4, gt::ReturnKind::Word);
GT_DECOMP(0x08B4BEC8u, gt::game::st_08B35DDC::func_08B4BEC8, gt::ReturnKind::Word);
GT_DECOMP(0x088F63C8u, gt::game::st_08B35DDC::func_088F63C8, gt::ReturnKind::Word);
GT_DECOMP(0x08B4BFE0u, gt::game::st_08B35DDC::func_08B4BFE0, gt::ReturnKind::Word);
GT_DECOMP(0x0895EE04u, gt::game::st_08B35DDC::func_0895EE04, gt::ReturnKind::Word);
GT_DECOMP(0x08A9FFD0u, gt::game::st_08B35DDC::func_08A9FFD0, gt::ReturnKind::Word);
GT_DECOMP(0x08AD6854u, gt::game::st_08B35DDC::func_08AD6854, gt::ReturnKind::Word);
