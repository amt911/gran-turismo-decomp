// Functions that share the helpers of this file.
#include "gt/globals/08C9C.hpp"
#include "gt/globals/08CD9.hpp"
#include "gt/globals/08D68.hpp"
#include "gt/types/088F.hpp"
#include "gt/types/08B8.hpp"
#include "gt/types/08C0.hpp"
#include "gt/functions/088F.hpp"
#include "gt/functions/0896.hpp"
#include "gt/functions/089D.hpp"
#include "gt/functions/08B1.hpp"
#include "gt/functions/08B2.hpp"
#include "gt/functions/08B4.hpp"
#include "gt/functions/08B5.hpp"
#include "gt/functions/08B8.hpp"
#include "gt/functions/08C0.hpp"
#include "gt/functions/08C4.hpp"
#include "gt/game/typed.hpp"

#include <cmath>

namespace gt::game {

using namespace structured;

namespace {

// The PSP FPU multiply and add, keeping the first operand's NaN when both are NaN (as the original's SSE code does).
float psp_mul_first(float a, float b) {
    if ((std::isinf(a) && b == 0.0f) || (std::isinf(b) && a == 0.0f)) return float_of(0x7FC00000u);
    if (std::isnan(a)) return float_of(bits_of(a) | 0x00400000u);
    if (std::isnan(b)) return float_of(bits_of(b) | 0x00400000u);
    return a * b;
}
float psp_add_first(float a, float b) {
    if (std::isnan(a)) return float_of(bits_of(a) | 0x00400000u);
    if (std::isnan(b)) return float_of(bits_of(b) | 0x00400000u);
    return a + b;
}

// Reads a float field through the object's virtual table. When the object has the flag at +0x8C set, it first asks the
// slot at +0x1C8 for an adjusted index; then it asks the slot at +0x1D0 for the record and reads `field` from it.
float float_slot_field(Game &game, u32 object, u32 index, u32 field) {
    GT_FRAME(0x10u);
    const u32 table = word(game, object);
    const u32 reader = word(game, table + 0x1D0u);
    if (u8_at(game, object + 0x8Cu) != 0u) {
        const GuestResult result = call_pointer(game, word(game, table + 0x1C8u), {object, index});
        const u32 adjusted = result.v0 - index;
        low_word_before(game, adjusted);
        index = adjusted - 1u;
    } else {
        low_word_before(game, 0u);
    }
    const GuestResult result = call_address(game, reader, {object, index});
    return float_at(game, result.v0 + field);
}

// Initializes the common part of the object at `self`: stores the vtable, sets up the members at +4 and +0x2C, stores
// `first` at +0x38, and records the 64-bit value of func_08B2E05C plus the pair `low_add`, `high_add` at +0x40/+0x44.
// It ends by tail-calling append_node_locked_2 with 0x08D68C8C and self + 0x2C.
u32 init_shared(Game &game, u32 self, u32 first, u32 low_add, u32 high_add) {
    GT_FRAME(0x20u);
    const u32 inner = self + 0x2Cu;
    put(game, self, methods_08CD95E0);
    LightMutex_create(game, self + 4u);
    func_08C4FBF4(game, inner, self);
    put(game, self + 0x38u, first);
    const u64 value = func_08B2E05C(game);
    const u32 low_part = static_cast<u32>(value);
    const u32 high_part = static_cast<u32>(value >> 32);
    const u32 low = low_part + low_add;
    const u32 high = high_part + high_add + (low < low_part ? 1u : 0u);
    put(game, self + 0x40u, low);
    put(game, self + 0x44u, high);
    frame.close();
    return append_node_locked_2(game, &g_static_list_node, inner);
}

} // namespace

// a0 = object: fills two floats at frame[0] and frame[4] with 0x08B498AC(frame + 4, frame, object->0x34), then returns
// f0 = object->0x24 * frame[0] + object->0x28 * frame[4].
GT_FUNCTION(0x088F121Cu, compute_angle_weighted_sum, Float, (Game &game, Ptr<Object_088F121C> object)) {
    GT_FRAME(0x20u);
    GT_LOCAL(float, local_0, 0u);
    compute_sine_cosine(game, frame.at(4u), &local_0, object->angle);
    const float first = local_0;
    const float second = float_at(game, frame.at(4u));
    const float first_product = psp_mul_first(object->first_weight, first);
    const float second_product = psp_mul_first(object->second_weight, second);
    return psp_add_first(first_product, second_product);
}

// 0x089DA7D0: see float_slot_field; the float at +0x1C.
GT_FUNCTION(0x089DA7D0u, mInterpolator_getSlope, Float, (Game &game, Ptr<Object_089DA7D0> object, u32 index)) {
    return float_slot_field(game, object, index, 0x1Cu);
}

// Initializes the object at a0 with the shared initializer, using a1 as the first member and adding a2:a3 to the value
// from func_08B2E05C; returns through append_node_locked_2.
GT_FUNCTION(0x08B23BF0u, func_08B23BF0, Word, (Game &game, Ptr<Object_08B23BA8> self, u32 first, u32 low_add, u32 high_add)) {
    return init_shared(game, self, first, low_add, high_add);
}

// Initializes the object at a0 with the shared initializer, using a1 as the first member and adding a2:a3 to the value
// from func_08B2E05C; returns through append_node_locked_2.
GT_FUNCTION(0x08B23C8Cu, func_08B23C8C, Word, (Game &game, Ptr<Object_08B23BA8> self, u32 first, u32 low_add, u32 high_add)) {
    return init_shared(game, self, first, low_add, high_add);
}

// Stores in *out (argument 0) what 0x08B8D8B4 builds from at most `count` (argument 3) bytes of the string at `string` (argument 1)
// from `position` (argument 2). A position past the end goes to the out-of-range thrower 0x08B5AEDC.
GT_FUNCTION(0x08B8D96Cu, construct_substring, Void, (Game &game, Ptr<Object_08B8D96C> out, Ptr<Object_08B8D8B4_1> string, u32 position, u32 count)) {
    GT_FRAME(0x20u);
    const u32 data = string->f0;
    const u32 length = word(game, data - 0xCu);
    if (length < position) {
        throw_out_of_range(game, text_08C9C3CC);
        // It does not return. The original would go on with whatever registers it left, so no argument is passed.
        out->string_data = construct_narrow_string_from_range(game, text_08C9C3CC, string);
        return;
    }
    const u32 rest = length - position;
    if (!(count < rest)) count = rest;
    const u32 result = construct_narrow_string_from_range(game, data + position, data + count + position);
    out->string_data = result;
}

// 0x08C0D9E0: see copy_records.
GT_FUNCTION(0x08C0D9E0u, move_20_byte_record_tail, Void, (Game &game, Ptr<Object_08C0D9E0> source, Ptr<Object_08BF0C9C_1> end, Ptr<Object_08C0D9E0_2> dest)) {
    GT_FRAME(0x10u);
    if (source != end) {
        do {
            if (dest != 0u) {
                copy_vec4_over_default_2(game, dest, source);
                dest->f10 = source->f10;
            }
            ++source;
            ++dest;
        } while (end != source);
    }
}

} // namespace gt::game
