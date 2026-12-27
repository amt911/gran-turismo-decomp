// Structured rewrites of functions from 08C2A304 on, in address order (each was a register-style body before; same address, same behaviour).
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
GT_FUNCTION(0x08C2C46Cu, func_08C2C46C, Void, (Game &game, Ptr<Object_08808608> begin, Ptr<Object_08808608> end, Ptr<Object_08808608> out)) {
    Frame frame(game, 0x10u);
    u32 source = begin;
    u32 destination = out;
    if (begin != end) {
        do {
            if (destination != 0u) {
                func_08A6972C(game, destination, source);
                put(game, destination + 4u, word(game, source + 4u));
                func_08A76ABC(game, destination + 8u, source + 8u);
            }
            source += 0xCu;
            destination += 0xCu;
        } while (end != source);
    }
}

// Stores the vtable 0x08CD4610 at self, calls 0x08A86D24(self), then tail-calls 0x08A5BC54(self, 0x14, 4).
GT_FUNCTION(0x08C2D8E0u, func_08C2D8E0, Void, (Game &game, Ptr<u32> self)) {
    {
        Frame frame(game, 0x10u);
        *self = 0x08CD4610u;
        func_08A86D24(game, self);
    }
    func_08A5BC54(game, self);
}

// Stores the vtable 0x08CB7440 at self, calls 0x08A7D4E4(self), then tail-calls 0x08A5BC54(self, 0x38, 4).
GT_FUNCTION(0x08C306D0u, func_08C306D0, Void, (Game &game, Ptr<Object_08AABD2C> self)) {
    {
        Frame frame(game, 0x10u);
        self->f0 = 0x08CB7440u;
        func_08A7D4E4(game, pointer_cast<Object_08A7D4E4>(self));
    }
    func_08A5BC54(game, self);
}

// Calls 0x08C31414(a2, a1) for a 64-bit result and tail-calls 0x08C317F4(a1, a1, v0, v1).
GT_FUNCTION(0x08C3181Cu, func_08C3181C, Word, (Game &game, Ptr<Object_08C313BC>, Ptr<Object_08AA1EA4_1> second, Ptr<Object_08AA2854> value)) {
    u32 low;
    u32 high;
    {
        Frame frame(game, 0x10u);
        const u64 answer = func_08C31414(game, value);
        low = static_cast<u32>(answer);
        high = static_cast<u32>(answer >> 32);
    }
    return func_08C317F4(game, second, second, low, high);
}

// Calls 0x08B8C5D4(a2, a1) for a float in f0 and tail-calls 0x08C31878(a1, f0).
GT_FUNCTION(0x08C318A0u, func_08C318A0, Word, (Game &game, Ptr<Object_08C313EC>, Ptr<Object_08AA9070> second, u32 value)) {
    float answer = 0.0f;
    {
        Frame frame(game, 0x10u);
        answer = func_08B8C5D4(game, value);
    }
    return func_08C31878(game, second, answer);
}

// Calls 0x08C31504(a2, a1) for a 64-bit result and tail-calls 0x08C3197C(a1, a1, v0, v1).
GT_FUNCTION(0x08C319A4u, func_08C319A4, Word, (Game &game, Ptr<Object_08C313F4>, Ptr<Object_08AA1C8C_1> second, Ptr<Object_08AA29EC> value)) {
    u32 low;
    u32 high;
    {
        Frame frame(game, 0x10u);
        const u64 answer = func_08C31504(game, value);
        low = static_cast<u32>(answer);
        high = static_cast<u32>(answer >> 32);
    }
    return func_08C3197C(game, second, second, low, high);
}

// Calls 0x08C31474(a2, a1) and tail-calls 0x08C31B00(a1, result).
GT_FUNCTION(0x08C31B2Cu, func_08C31B2C, Word, (Game &game, Ptr<Object_08C313D4>, Ptr<Object_08AA9360> second, Ptr<Object_08AA2964> value)) {
    u32 answer;
    {
        Frame frame(game, 0x10u);
        answer = func_08C31474(game, value);
    }
    return func_08C31B00(game, second, answer);
}

// Calls 0x08C314BC(a2, a1) and tail-calls 0x08C31C08(a1, result).
GT_FUNCTION(0x08C31C34u, func_08C31C34, Word, (Game &game, Ptr<Object_08C313DC>, u32 second, Ptr<Object_08AA29A8> value)) {
    u32 answer;
    {
        Frame frame(game, 0x10u);
        answer = func_08C314BC(game, value);
    }
    return func_08C31C08(game, second, answer);
}

// Calls 0x08B8C590(a2, a1) and tail-calls 0x08C31D10(a1, result).
GT_FUNCTION(0x08C31D3Cu, func_08C31D3C, Word, (Game &game, Ptr<Object_08C313E4>, Ptr<Object_08AA95A0> second, u32 value)) {
    u32 answer;
    {
        Frame frame(game, 0x10u);
        answer = func_08B8C590(game, value);
    }
    return func_08C31D10(game, second, answer);
}

} // namespace gt::game
