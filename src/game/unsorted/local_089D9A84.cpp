// Functions that share the helpers of this file.
#include "gt/types/089D.hpp"
#include "gt/functions/089D.hpp"
#include "gt/game/typed.hpp"

#include <bit>
#include <cmath>

namespace gt::game {

using namespace structured;

namespace {

float add_single(float a, float b) {
    if (std::isnan(b)) return std::bit_cast<float>(std::bit_cast<u32>(b) | 0x00400000u);
    if (std::isnan(a)) return std::bit_cast<float>(std::bit_cast<u32>(a) | 0x00400000u);
    return a + b;
}

float add_single_first(float a, float b) {
    if (std::isnan(a)) return std::bit_cast<float>(std::bit_cast<u32>(a) | 0x00400000u);
    if (std::isnan(b)) return std::bit_cast<float>(std::bit_cast<u32>(b) | 0x00400000u);
    return a + b;
}

} // namespace

// 0x089D9A84 (a0 = this): 0x089D83F4 answers the float stored at +0x98 (and the word +0x94 is cleared), the virtual
// +0x1C8 answers a count, the count is walked from the index at +0xA4: the virtual +0x1D4 answers an object whose
// three floats at +0xC..+0x14 are summed onto the float at +0x98 and stored there; the walk stops when the float
// at +0x90 is below the sum. v0 ends as the last virtual's object pointer, or count - 1 when the walk reached the
// count, or the count itself when it was not above zero.
GT_FUNCTION(0x089D9A84u, find_part_at_position, Word, (Game &game, Ptr<Object_089D83F4> self)) {
    Ptr<Object_089DA370_1> result = 0u;
    GT_FRAME(0x30u);
    self->start_time = 0.0f;
    const float start = mInterpolator_get_start_delay(game, self);
    self->end_time = start;
    const Ptr<Object_089DA370_1> count = call_pointer(game, self->method_table->part_lookup_method, {self}).v0;
    self->index = 0u;
    Ptr<Object_089DA370_1> index = 0u;
    if (static_cast<s32>(count) > 0) {
        for (;;) {
            const float previous = self->end_time;
            const Ptr<Object_089D842C_table> vtable = self->method_table;
            const u32 flag = self->delay_flag;
            self->start_time = previous;
            const u32 object_slot = vtable->object_slot;
            Ptr<Object_089DA370_1> argument_value = index;
            if (flag != 0u) {
                const u32 answer = call_pointer(game, vtable->part_lookup_method, {self, index}).v0;
                argument_value = answer - index - 1u;
            }
            const Ptr<Object_089DA370_1> object = call_pointer(game, object_slot, {self, argument_value}).v0;
            const float sum = add_single_first(add_single_first(object->fC, object->f10),
                                               object->f14);
            const float value = add_single(previous, sum);
            self->end_time = value;
            if (self->current_time < value) {
                index = self->index;
                result = object;  // v0 stays the last virtual's answer
                break;
            }
            index = self->index + 1u;
            self->index = index;
            if (static_cast<s32>(index) >= static_cast<s32>(count)) {
                result = 0u;  // slt v0, s1, s3 left a zero
                break;
            }
        }
    } else {
        index = self->index;
        result = count;
    }
    if (count == index) {
        const Ptr<Object_089DA370_1> answer_2 = index - 1u;
        result = answer_2;
        self->index = answer_2;
    }
    return result;
}

} // namespace gt::game
