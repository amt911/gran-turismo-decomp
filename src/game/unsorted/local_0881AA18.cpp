// Functions that share the helpers of this file.
#include "gt/types/0892.hpp"
#include "gt/types/08A9.hpp"
#include "gt/types/08AA.hpp"
#include "gt/types/08AB.hpp"
#include "gt/types/08AE.hpp"
#include "gt/types/shared.hpp"
#include "gt/functions/0881.hpp"
#include "gt/functions/088A.hpp"
#include "gt/functions/0892.hpp"
#include "gt/functions/089C.hpp"
#include "gt/functions/08A5.hpp"
#include "gt/functions/08A9.hpp"
#include "gt/functions/08AA.hpp"
#include "gt/functions/08AB.hpp"
#include "gt/functions/08AE.hpp"
#include "gt/functions/08B7.hpp"
#include "gt/functions/08C3.hpp"
#include "gt/game/typed.hpp"
#include "gt/vfpu.hpp"


namespace gt::game {

using namespace structured;

namespace {

// Converts a signed index to a soft double and, when negative, scales it by the double whose high word is given.
u64 convert_scaled(Game &game, s32 index, u32 multiplier_high) {
    GT_FRAME(0x10u);
    const u64 value = convert_int_to_double(game, static_cast<u32>(index));
    if (index < 0) {
        return double_add(game, static_cast<u32>(value), static_cast<u32>(value >> 32), 0u, multiplier_high);
    }
    return value;
}

} // namespace

// func_088A6C78() * 30 + 0x320.
GT_FUNCTION(0x0881AA18u, compute_scaled_count_size, Word, (Game &game)) {
    GT_FRAME(0x10u);
    const u32 value = func_088A6C78(game);
    return (value << 5) - (value << 1) + 0x320u;
}

// Looks up the object through func_08927120(source, x, y), then tail-calls its virtual +0x38 with the object and both floats.
GT_FUNCTION(0x08927B84u, forward_two_floats_to_object, Word, (Game &game, Ptr<Object_0891FC34_3> source, float x, float y)) {
    GT_FRAME(0x20u);
    const Ptr<Object_08927B84_object> object = func_08927120(game, source);
    const u32 target = object->method_table->f38;
    frame.close();
    low_word_before(game, object);
    return call_address(game, target, {object}, {x, y}).v0;
}

// Transforms (x, y, 1) by the 3x3 matrix at m (rows m, m+0xC, m+0x18) and stores the first two lanes at m+0x18 / m+0x1C.
GT_FUNCTION(0x089C3DA8u, translate_matrix, Void, (Game &game, u32 matrix, float x, float y)) {
    GT_FRAME(0x10u);
    GT_LOCAL(float, local_0, 0u);
    local_0 = x;
    put_float(game, frame.at(4u), y);
    vfpu::load_scalar(game.rt, game.ctx, 0x04u, matrix);
    vfpu::load_scalar(game.rt, game.ctx, 0x24u, matrix + 4u);
    vfpu::load_scalar(game.rt, game.ctx, 0x05u, matrix + 0xCu);
    vfpu::load_scalar(game.rt, game.ctx, 0x25u, matrix + 0x10u);
    vfpu::load_scalar(game.rt, game.ctx, 0x06u, matrix + 0x18u);
    vfpu::load_scalar(game.rt, game.ctx, 0x26u, matrix + 0x1Cu);
    vfpu::load_scalar(game.rt, game.ctx, 0x08u, address_of(local_0));
    vfpu::load_scalar(game.rt, game.ctx, 0x28u, frame.at(4u));
    vfpu::move_to(game.ctx, 0x3F800000u, 0x48u);
    vfpu::transform(game.ctx, 0x00u, 0x24u, 0x08u, 3u, 3u);
    vfpu::store_scalar(game.rt, game.ctx, 0x00u, matrix + 0x18u);
    vfpu::store_scalar(game.rt, game.ctx, 0x20u, matrix + 0x1Cu);
}

// Variadic forwarder: spills the six trailing argument registers, records that va_list at self + 0x24 and calls the virtual
// function at +0x20 with the arguments unchanged.
GT_FUNCTION(0x08A9E224u, call_with_variadic_arguments, Word, (Game &game, Ptr<Object_08A9E224> self, u32 first, u32 second, u32 third, u32 fourth,
                                               u32 fifth, u32 sixth, u32 seventh)) {
    GT_SHARED_FRAME(0x30u);
    const Ptr<Object_08A9E224_table> table = self->f0;
    const u32 variadic = frame.at(0x18u);
    put(game, variadic, second);
    put(game, variadic + 4u, third);
    put(game, variadic + 8u, fourth);
    put(game, variadic + 12u, fifth);
    put(game, variadic + 16u, sixth);
    put(game, variadic + 20u, seventh);
    self->f24 = variadic;
    return call_pointer(game, table->f20, {self, first, second, third, fourth, fifth, sixth, seventh}).v0;
}

// Tail-calls the virtual +0x58 of the object held at *holder, passing the object and the method address; v0 starts as the table.
GT_FUNCTION(0x08AA2854u, read_held_double_pair, DoubleWord, (Game &game, Ptr<Object_08AA2854> holder)) {
    GT_FRAME(0x10u);
    const Ptr<Object_08AA2854_object> object = holder->f0;
    if (object == 0u) gt_core_null_object_check(game);
    const Ptr<Object_08AA2854_table> table = object->method_table;
    const u32 method = table->method;
    frame.close();
    low_word_before(game, table);
    const GuestResult result = call_address(game, method, {object, method});
    return pair(result.v0, result.v1);
}

// Tail-calls the virtual +0x50 of the object held at *holder with the object; v1 starts as the table.
GT_FUNCTION(0x08AA28DCu, get_held_long, DoubleWord, (Game &game, Ptr<Object_08AA28DC> holder)) {
    GT_FRAME(0x10u);
    const Ptr<Object_08AA28DC_object> object = holder->f0;
    if (object == 0u) gt_core_null_object_check(game);
    const Ptr<Object_08AA28DC_table> table = object->method_table;
    const u32 method = table->method;
    frame.close();
    high_word_before(game, table);
    const GuestResult result = call_pointer(game, method, {object});
    return pair(result.v0, result.v1);
}

// Tail-calls the virtual +0x40 of the object held at *holder with the object; v1 starts as the table.
GT_FUNCTION(0x08AA29ECu, func_08AA29EC, DoubleWord, (Game &game, Ptr<Object_08AA29EC> holder)) {
    GT_FRAME(0x10u);
    const Ptr<Object_08AA29EC_object> object = holder->f0;
    if (object == 0u) gt_core_null_object_check(game);
    const Ptr<Object_08AA29EC_table> table = object->f0;
    const u32 method = table->method;
    frame.close();
    high_word_before(game, table);
    const GuestResult result = call_pointer(game, method, {object});
    return pair(result.v0, result.v1);
}

// Converts the signed halfword at self+0x14 to a soft double and, when it is negative, multiplies it by 7.5.
GT_FUNCTION(0x08AAFD80u, hUShort_to_double, DoubleWord, (Game &game, Ptr<hUShort> self)) {
    return convert_scaled(game, s16(self->f14), 0x40F00000u);
}

// Converts the signed byte at self+0x14 to a soft double and, when it is negative, multiplies it by 3.75.
GT_FUNCTION(0x08AB1504u, hUByte_to_double, DoubleWord, (Game &game, Ptr<hUByte> self)) {
    return convert_scaled(game, s8(self->f14), 0x40700000u);
}

// Constructor: sets up self with 0x08C3C654(self, base), then stores second at +0xC and third at +0x10.
GT_FUNCTION(0x08ABFD8Cu, construct_with_two_values, Void, (Game &game, Ptr<Object_0886B5A4> self, u32 base, u32 second, u32 third)) {
    GT_FRAME(0x10u);
    func_08C3C654(game, self, base);
    self->key[1u] = third;
    self->key[0u] = second;
}

// (word(a0 + 0x2094) + a1) / word(a0 + 0x2098), with the remainder subtracted from the divisor and the result clamped to
// word(a0 + 0x209C) - a1; 0 when the divisor is 0.
GT_FUNCTION(0x08AECFA4u, get_contiguous_readable_size, Word, (Game &game, Ptr<Object_08AECF9C> self, u32 offset)) {
    const u32 divisor = self->ring_size;
    if (divisor == 0u) return 0u;
    const u32 numerator = self->read_position + offset;
    const s32 span = signed_of(self->filled_count - offset);
    const s32 rem = remainder(signed_of(numerator), signed_of(divisor));
    const s32 available = signed_of(divisor - static_cast<u32>(rem));
    return static_cast<u32>(span < available ? span : available);
}

} // namespace gt::game
