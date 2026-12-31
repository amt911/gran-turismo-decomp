// Structured rewrites of functions from 08C2A304 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/globals/08CB7.hpp"
#include "gt/globals/08CD4.hpp"
#include "gt/types/08AA.hpp"
#include "gt/functions/08A5.hpp"
#include "gt/functions/08A6.hpp"
#include "gt/functions/08A7.hpp"
#include "gt/functions/08A8.hpp"
#include "gt/functions/08B8.hpp"
#include "gt/functions/08C2.hpp"
#include "gt/functions/08C3.hpp"
#include "gt/game/typed.hpp"
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {

using namespace structured;

// Copies 0x0C-byte records from first up to end into out: each is prepared by 0x08A6972C, its word +4 is copied and
// 0x08A76ABC copies +8. Returns the output cursor; a zero destination skips the copy but still advances.
GT_FUNCTION(0x08C2C46Cu, copy_record_range_for_tail_shift, Void, (Game &game, Ptr<u32> begin, Ptr<u32> end, Ptr<u32> out)) {
    GT_FRAME(0x10u);
    u32 source = begin;
    u32 destination = out;
    if (begin != end) {
        do {
            if (destination != 0u) {
                Symbol_copy(game, destination, source);
                put(game, destination + 4u, word(game, source + 4u));
                Holder_copy_3(game, destination + 8u, source + 8u);
            }
            source += 0xCu;
            destination += 0xCu;
        } while (end != source);
    }
}

// Stores the vtable 0x08CD4610 at self, calls 0x08A86D24(self), then tail-calls 0x08A5BC54(self, 0x14, 4).
GT_FUNCTION(0x08C2D8E0u, Class_08CD4658_destroy_and_free, Void, (Game &game, Ptr<u32> self)) {
    {
        GT_FRAME(0x10u);
        *self = methods_08CD4610;
        func_08A86D24(game, self);
    }
    free_memory(game, self);
}

// Stores the vtable 0x08CB7440 at self, calls 0x08A7D4E4(self), then tail-calls 0x08A5BC54(self, 0x38, 4).
GT_FUNCTION(0x08C306D0u, stUShort_destroy_and_free, Void, (Game &game, Ptr<stUShort> self)) {
    {
        GT_FRAME(0x10u);
        self->method_table = methods_of_stType;
        hModule_destroy_2(game, pointer_cast<hModule>(self));
    }
    free_memory(game, self);
}

// Calls 0x08C31414(a2, a1) for a 64-bit result and tail-calls 0x08C317F4(a1, a1, v0, v1).
GT_FUNCTION(0x08C3181Cu, Class_08CD5508_convert_and_assign_doubleword, Word, (Game &game, Ptr<Object_08C313BC>, Ptr<Object_08AA1EA4_1> second, Ptr<Object_08AA2854> value)) {
    u32 low;
    u32 high;
    {
        GT_FRAME(0x10u);
        const u64 answer = func_08C31414(game, value);
        low = static_cast<u32>(answer);
        high = static_cast<u32>(answer >> 32);
    }
    return forward_three_and_return_self(game, second, second, low, high);
}

// Calls 0x08B8C5D4(a2, a1) for a float in f0 and tail-calls 0x08C31878(a1, f0).
GT_FUNCTION(0x08C318A0u, Class_08CD54E8_convert_and_assign_float, Word, (Game &game, Ptr<Object_08C313EC>, Ptr<Object_08AA9070> second, u32 value)) {
    float answer = 0.0f;
    {
        GT_FRAME(0x10u);
        answer = func_08B8C5D4(game, value);
    }
    return forward_float_and_return_self(game, second, answer);
}

// Calls 0x08C31504(a2, a1) for a 64-bit result and tail-calls 0x08C3197C(a1, a1, v0, v1).
GT_FUNCTION(0x08C319A4u, Class_08CD5448_convert_and_assign_doubleword, Word, (Game &game, Ptr<Object_08C313F4>, Ptr<Object_08AA1C8C_1> second, Ptr<Object_08AA29EC> value)) {
    u32 low;
    u32 high;
    {
        GT_FRAME(0x10u);
        const u64 answer = func_08C31504(game, value);
        low = static_cast<u32>(answer);
        high = static_cast<u32>(answer >> 32);
    }
    return forward_three_and_return_self_3(game, second, second, low, high);
}

// Calls 0x08C31474(a2, a1) and tail-calls 0x08C31B00(a1, result).
GT_FUNCTION(0x08C31B2Cu, Class_08CD5488_convert_and_assign_halfword, Word, (Game &game, Ptr<Object_08C313D4>, Ptr<Object_08AA9360> second, Ptr<Object_08AA2964> value)) {
    u32 answer;
    {
        GT_FRAME(0x10u);
        answer = convert_to_halfword_value(game, value);
    }
    return forward_halfword_and_return_self(game, second, answer);
}

// Calls 0x08C314BC(a2, a1) and tail-calls 0x08C31C08(a1, result).
GT_FUNCTION(0x08C31C34u, Class_08CD5468_convert_and_assign_byte, Word, (Game &game, Ptr<Object_08C313DC>, u32 second, Ptr<Object_08AA29A8> value)) {
    u32 answer;
    {
        GT_FRAME(0x10u);
        answer = convert_to_byte_value_2(game, value);
    }
    return forward_byte_and_return_self(game, second, answer);
}

// Calls 0x08B8C590(a2, a1) and tail-calls 0x08C31D10(a1, result).
GT_FUNCTION(0x08C31D3Cu, Class_08CD53C8_convert_and_assign_bool, Word, (Game &game, Ptr<Object_08C313E4>, Ptr<Object_08AA95A0> second, u32 value)) {
    u32 answer;
    {
        GT_FRAME(0x10u);
        answer = get_bool_value(game, value);
    }
    return forward_byte_and_return_self_2(game, second, answer);
}

} // namespace gt::game
