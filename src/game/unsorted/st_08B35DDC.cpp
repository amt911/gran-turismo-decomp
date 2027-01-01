// Structured rewrites of functions from 08B35DDC on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/globals/08CB2.hpp"
#include "gt/globals/08CFF.hpp"
#include "gt/globals/08D74.hpp"
#include "gt/types/08A6.hpp"
#include "gt/types/088A.hpp"
#include "gt/types/088C.hpp"
#include "gt/types/088F.hpp"
#include "gt/types/08AD.hpp"
#include "gt/types/08B8.hpp"
#include "gt/types/shared.hpp"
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
    if (header == &g_empty_string_sentinel) return;
    if (signed_of(call(rt, ctx, 0x08B60804u, {data - 4u, 0xFFFFFFFFu})) <= 0) call(rt, ctx, 0x08B8542Cu, {header, scratch});
}

} // namespace

} // namespace st_08B35DDC
} // namespace gt::game

namespace gt::game {

using namespace structured;
using namespace st_08B35DDC;

// Stores the color of the object at self + 8 in self + 0x2FC, fills the 0x80-byte buffer at self + 0x1E8 and points self + 0x30 at that object.
GT_FUNCTION(0x088A3FF0u, cache_car_color_and_name, Void, (Game &game, Ptr<Object_088A3654> self)) {
    GT_FRAME(0x10u);
    const Ptr<Object_0881AFA0_1> inner = address_of(self->car_parameter);
    const u32 color = CarParameter_color(game, inner);
    bits(self->sub_object.f190.matrix.fC8[33u]) = color;
    copy_car_short_name_2(game, inner, self + 0x1E8u, 0x80u);
    self->sub_object.car_parameters = pointer_cast<Object_088A5928>(inner);
}

// Records float argument 0 as a whole percentage at +0xBC, adds a step chosen by that level to the counter at +0xC0 (while
// below 30000) and accumulates at +0xC4 a term from 0x08B499B8(float argument 1), scaled by float argument 2.
GT_FUNCTION(0x088CF5F4u, accumulate_rate_statistics, Void, (Game &game, Ptr<Object_088CEA34> object, float rate, float phase, float scale)) {
    const s32 level = gt::trunc_word(rate * 100.0f);
    GT_FRAME(0x20u);
    const u32 counter = object->current_index;
    const bool below_limit = signed_of(counter) < 0x7530;
    object->rate_level = static_cast<u32>(level);
    if (!below_limit) {
    } else if (level >= static_cast<s32>(object->third_level_threshold)) {
        const u32 next = counter + object->third_level_increment;
        object->current_index = next;
    } else if (level >= static_cast<s32>(object->second_level_threshold)) {
        const u32 next = counter + object->second_level_increment;
        object->current_index = next;
    } else if (level < static_cast<s32>(object->first_level_threshold)) {
        object->current_index = counter + 0xAu;
    } else {
        const u32 next = counter + object->first_level_increment;
        object->current_index = next;
    }
    const float total = object->rate_total;
    const float wave = compute_sine(game, phase);
    object->rate_total = total + psp_mul(wave, scale) * float_of(0x3C88AB7Cu);
}

// a0 = five floats: stores f12, f13 and 2 * f14, then at +8 the value (4/3 pi f14^3) * f12 and at +0xC pi * f14^2,
// both computed in double precision.
GT_FUNCTION(0x088F63C8u, init_sphere_properties, Void, (Game &game, Ptr<Object_088F63C8> out, float density, float second, float radius)) {
    GT_FRAME(0x20u);
    const float square = psp_mul(radius, radius);
    out->density = density;
    out->f4 = second;
    out->diameter = radius + radius;

    const u64 cube = to_double_042(game.rt, game.ctx, psp_mul(radius, square));
    u64 volume = multiply_doubles(game, static_cast<u32>(cube), static_cast<u32>(cube >> 32), 0x54442D18u, 0x400921FBu);  // * pi
    volume = multiply_doubles(game, static_cast<u32>(volume), static_cast<u32>(volume >> 32), 0u, 0x40100000u);  // * 4.0
    volume = divide_doubles(game, static_cast<u32>(volume), static_cast<u32>(volume >> 32), 0u, 0x40080000u);  // / 3.0
    const u64 factor = to_double_042(game.rt, game.ctx, density);
    const u64 mass = multiply_doubles(game, static_cast<u32>(volume), static_cast<u32>(volume >> 32), static_cast<u32>(factor), static_cast<u32>(factor >> 32));
    out->mass = double_to_float(game, static_cast<u32>(mass), static_cast<u32>(mass >> 32));

    const u64 wide_square = to_double_042(game.rt, game.ctx, square);
    const u64 area = multiply_doubles(game, static_cast<u32>(wide_square), static_cast<u32>(wide_square >> 32), 0x54442D18u, 0x400921FBu);
    out->area = double_to_float(game, static_cast<u32>(area), static_cast<u32>(area >> 32));
}

// Calls 0x08B49D7C with f13 * f12 and writes six floats through arguments 0-5: two values scaled by f16 and f15 over f14,
// their doubles, and the constants 0.3 and 0.7.
GT_FUNCTION(0x0895EE04u, compute_root_scaled_coefficients, Void,
            (Game &game, Ptr<float> first_out, Ptr<float> second_out, Ptr<float> first_double_out, Ptr<float> second_double_out, Ptr<float> low_out, Ptr<float> high_out, float scale_in, float input_value, float divisor, float first_factor, float second_factor)) {
    const float input = psp_mul(input_value, scale_in);
    GT_FRAME(0x30u);
    const float result = sqrt_or_zero(game, input);
    const float doubled = result + result;
    const float low = float_of(0x3E99999Au);
    const float inverse = low / divisor;
    const float two = float_of(0x3FFFFFFFu);
    const float second_scaled = psp_mul(doubled, second_factor);
    const float first_scaled = psp_mul(doubled, first_factor);
    const float second = psp_mul(inverse, second_scaled / divisor);
    const float first = psp_mul(first_scaled / divisor, inverse);
    *first_out = first;
    *second_out = second;
    *first_double_out = psp_mul(*first_out, two);
    *second_double_out = psp_mul(*second_out, two);
    *low_out = low;
    *high_out = float_of(0x3F333333u);
}

// When 0x08A69530 accepts the string made from `name`, looks up the object for it and hands it with `value` to 0x08B7C830 on
// `self`. Returns 1 when that happened, else 0.
GT_FUNCTION(0x08A9FFD0u, copy_string_global_by_name, Void, (Game &game, Ptr<u8> self, u32 value, u32 name)) {
    GT_FRAME(0x40u);
    GT_LOCAL(u32, text, 8u);
    String_from_text(game, pointer_cast<Object_08B85EB8>(&text), name, frame.at(1u));
    const u32 accepted = forward_to_global_object(game, &text);
    const u32 data = text;
    release_string_102(game.rt, game.ctx, data, frame.at(0u));
    if (accepted == 0u) {
        return;
    }

    GT_LOCAL(u32, owner, 0xCu);
    GT_LOCAL(u32, found, 0x10u);
    GT_LOCAL(Object_08A69B3C, key, 4u);
    acquire_initialized_instance(game, address_of(owner));
    StringObject_make(game, &found, &g_global_string_object);
    const u32 handle = required_102(game.rt, game.ctx, owner, text_08CB277C);
    const Ptr<u32> slot = get_third_member_after_lock_2(game, handle);
    const u32 object = required_102(game.rt, game.ctx, *slot, text_08CB2784);
    Symbol_from_text(game, &key, name);
    lookup_named_value_by_key(game, object, address_of(found), address_of(key));
    Symbol_release(game, &key.symbol);

    const Ptr<Object_08A6BFFC> pending = found;
    if (pending != 0u) {
        const Ptr<u8> made = func_08A6BFFC(game, pending);
        libc_strncpy(game, self, made, value);
    }
    gt_core_holder_destroy(game, &found);
    gt_core_holder_destroy(game, &owner);
}

// Reserves room for count (a1) entries of stride (a2) bytes (count padded to a multiple of four) in the object (a0): runs
// 0x08C3E138(object, count, stride), 0x08B2AE10(object + 0x1C, stride), 0x08B2B5E0(bytes), then tail-calls
// 0x08B2B760(object, answer, bytes, padded).
GT_FUNCTION(0x08AD6854u, create_element_pool_2, Void, (Game &game, Ptr<Object_08AD6334> self, u32 count, u32 stride)) {
    const u32 padded = (count + 3u) & ~3u;
    const u32 bytes = stride * padded;
    u32 answer = 0u;
    {
        GT_FRAME(0x20u);
        Class_08CD6FA8_construct(game, self);
        construct_bitset_for_pool(game, address_of(self->allocation_bitmap), stride);
        answer = allocate_with_retry(game, bytes);
    }
    initialize_pool_2(game, pointer_cast<Object_08AD68C8>(self), answer, bytes, padded);
}

// Allocates the low 32 bits of the signed product a0 * a1 with 0x08B35DA0 and, when the block is not null, clears it
// with 0x08B36018. Returns the block.
GT_FUNCTION(0x08B35DDCu, gt_libc_calloc, Word, (Game &game, u32 first, u32 second)) {
    GT_FRAME(0x10u);
    const u32 size = first * second;
    const Ptr<u8> block = static_cast<u32>(gt_libc_malloc(game, size));
    if (block != 0u) gt_libc_memset(game, block, 0u, size);
    return block;
}

// object (a0): calls 0x08B498AC with f12 / 2 to get two floats; stores them at +0 and +0xC, zeros at +4 and +8.
GT_FUNCTION(0x08B4BDB0u, set_rotation_about_x, Void, (Game &game, Ptr<Vector4> object, float angle)) {
    const float half_angle = psp_mul(angle, 0.5f);
    GT_FRAME(0x20u);
    GT_LOCAL(float, local_0, 0u);
    GT_LOCAL(float, local_4, 4u);
    compute_sine_cosine(game, address_of(local_0), &local_4, half_angle);
    const float first = local_0;
    const float second = local_4;
    object->y = 0.0f;
    object->w = second;
    object->x = first;
    object->z = 0.0f;
}

// object (a0): calls 0x08B498AC with f12 / 2; stores the two floats at +4 and +0xC, zeros at +0 and +8.
GT_FUNCTION(0x08B4BEC8u, set_rotation_about_y, Void, (Game &game, Ptr<Vector4> object, float angle)) {
    const float half_angle = psp_mul(angle, 0.5f);
    GT_FRAME(0x20u);
    GT_LOCAL(float, local_0, 0u);
    GT_LOCAL(float, local_4, 4u);
    compute_sine_cosine(game, address_of(local_0), &local_4, half_angle);
    const float first = local_0;
    const float second = local_4;
    object->x = 0.0f;
    object->w = second;
    object->y = first;
    object->z = 0.0f;
}

// object (a0): calls 0x08B498AC with f12 / 2; stores the two floats at +8 and +0xC, zeros at +0 and +4.
GT_FUNCTION(0x08B4BFE0u, set_rotation_about_z, Void, (Game &game, Ptr<Vector4> object, float angle)) {
    const float half_angle = psp_mul(angle, 0.5f);
    GT_FRAME(0x20u);
    GT_LOCAL(float, local_0, 0u);
    GT_LOCAL(float, local_4, 4u);
    compute_sine_cosine(game, address_of(local_0), &local_4, half_angle);
    const float first = local_0;
    const float second = local_4;
    object->x = 0.0f;
    object->w = second;
    object->z = first;
    object->y = 0.0f;
}

// Big number from a decimal string (context, digits, integer_length, total_length, first_value): starts at first_value and does
// number = number * 10 + digit through 0x08B81378 for the digits from index 9 on, skipping one character (the point) after the integer part.
GT_FUNCTION(0x08B81488u, convert_decimal_to_big_integer, Word,
            (Game &game, Ptr<Object_08B35E30> context, Ptr<Object_08B81488_1> digits, s32 integer_length, s32 total_length, u32 first_value)) {
    GT_FRAME(0x20u);

    const s32 words = signed_of(static_cast<u32>(total_length) + 8u) / 9;
    u32 size_class = 0u;
    if (words >= 2) {
        u32 capacity = 1u;
        do {
            capacity <<= 1;
            ++size_class;
        } while (signed_of(capacity) < words);
    }
    Ptr<Object_08B81378_1> number = allocate_block_of_class(game, context, size_class);
    number->f14[0u] = first_value;
    number->count = 1u;

    s32 consumed = 9;
    Ptr<s8> cursor = address_of(digits->fA);
    if (integer_length >= 10) {
        u32 position = digits + 9u;
        do {
            const u32 digit = static_cast<u32>(*Ptr<s8>{position}) - '0';
            number = multiply_add_big_integer(game, context, number, 10u, digit);
            ++consumed;
            ++position;
        } while (consumed != integer_length);
        cursor = address_of(Ptr<s8>{position}[1u]);
    }
    if (consumed < total_length) {
        const u32 end = cursor + static_cast<u32>(total_length - consumed);
        for (u32 position = cursor; position != end; ++position) {
            const u32 digit = static_cast<u32>(*Ptr<s8>{position}) - '0';
            number = multiply_add_big_integer(game, context, number, 10u, digit);
        }
    }
    return number;
}

} // namespace gt::game
