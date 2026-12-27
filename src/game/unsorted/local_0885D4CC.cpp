// Functions that share the helpers of this file.
#include "gt/types/car_physics.hpp"
#include "gt/functions/0885.hpp"
#include "gt/functions/0888.hpp"
#include "gt/functions/0889.hpp"
#include "gt/functions/088A.hpp"
#include "gt/functions/0893.hpp"
#include "gt/functions/0895.hpp"
#include "gt/functions/08A6.hpp"
#include "gt/functions/08AB.hpp"
#include "gt/functions/08AC.hpp"
#include "gt/functions/08B2.hpp"
#include "gt/functions/08B3.hpp"
#include "gt/functions/08B7.hpp"
#include "gt/game/typed.hpp"


namespace gt::game {

using namespace structured;

// Returns CarParameter_target(self + 0x50) when the byte at +0x16 is set and the one at +0x17 is clear, else 0.
GT_FUNCTION(0x0885D4CCu, func_0885D4CC, Word, (Game &game, u32 self)) {
    if (u8_at(game, self + 0x16u) == 0u) return 0u;
    if (u8_at(game, self + 0x17u) != 0u) return 0u;
    Frame frame(game, 0x10u);
    return CarParameter_target(game, self + 0x50u);
}

// Initializes self: vtable 0x08CC1B78 at +0, the six arguments at +4..+0x18, and zeros at +0x34 and +0x1C..+0x2C.
GT_FUNCTION(0x0888E7BCu, func_0888E7BC, Word, (Game &game, u32 self, u32 first, u32 second, u32 third, u32 fourth, u32 fifth, u32 sixth)) {
    put(game, self, 0x08CC1B78u);
    put(game, self + 4u, first);
    put(game, self + 8u, second);
    put(game, self + 12u, third);
    put(game, self + 16u, fourth);
    put(game, self + 20u, fifth);
    put(game, self + 24u, sixth);
    put(game, self + 52u, 0u);
    put(game, self + 28u, 0u);
    put(game, self + 32u, 0u);
    put(game, self + 36u, 0u);
    put(game, self + 40u, 0u);
    put(game, self + 44u, 0u);
    return 0x08CC1B78u;
}

// Calls the virtual slot 0x74 of the object at source +0xB04 with (object, 1) and writes its float result to *out.
GT_FUNCTION(0x0889968Cu, func_0889968C, Word, (Game &game, u32 out, u32 source)) {
    Frame frame(game, 0x10u);
    const u32 holder = word(game, source + 0xB04u);
    const GuestResult result = call_virtual(game, holder, 0x74u, {holder, 1u});
    put_float(game, out, result.f0);
    return result.v0;
}

// Calls the virtual slot 0x74 of the object at source +0xB04 with (object, 0) and writes its float result to *out.
GT_FUNCTION(0x0889A054u, func_0889A054, Word, (Game &game, u32 out, u32 source)) {
    Frame frame(game, 0x10u);
    const u32 holder = word(game, source + 0xB04u);
    const GuestResult result = call_virtual(game, holder, 0x74u, {holder, 0u});
    put_float(game, out, result.f0);
    return result.v0;
}

// Fills a stack record from the object's +0x40/+0x44 pair through 089363FC and 08936584 and returns the byte at record +0x24.
GT_FUNCTION(0x089326F4u, func_089326F4, Word, (Game &game, u32 self)) {
    Frame frame(game, 0x40u);
    const GuestResult keyed = call_address(game, 0x089363FCu, {self});
    const u32 second = word(game, self + 0x40u);
    const u32 third = word(game, self + 0x44u);
    func_08936584(game, keyed.v0, keyed.a1, second, third, frame.at(0u));
    return u8_at(game, frame.at(0x24u));
}

// Writes to out[2] the two floats at self +0x13D0 divided by 19.6.
GT_FUNCTION(0x0895EDA0u, func_0895EDA0, Void, (Game &game, Ptr<CarRecord> self, Ptr<float> out)) {
    const float divisor = float_of(0x419CCCCDu);
    for (u32 index = 0u; index < 2u; ++index) out[index] = self->f13D0[index] / divisor;
}

// Feeds the 64-bit answer of 08B77BF4 (for the word at holder +4, holder being object +0x14) to 08B71EC8; v0 is what that leaves.
GT_FUNCTION(0x08A697F0u, func_08A697F0, Word, (Game &game, u32 object)) {
    Frame frame(game, 0x10u);
    const u32 holder = word(game, object + 0x14u);
    const u64 answer = func_08B77BF4(game, word(game, holder + 0x4u));
    return call_address(game, 0x08B71EC8u, {static_cast<u32>(answer), static_cast<u32>(answer >> 32)}).v0;
}

// Runs 08AB9BF4(self), then stores value at +0x18 and the vtable 0x08CD67A0.
GT_FUNCTION(0x08AC858Cu, func_08AC858C, Word, (Game &game, u32 self, u32 value)) {
    {
        Frame frame(game, 0x10u);
        func_08AB9BF4(game, self);
    }
    put(game, self + 0x18u, value);
    put(game, self, 0x08CD67A0u);
    return 0x08CD67A0u;
}

// Runs 08C7ADF0 under a 0x10 frame, then clears the byte 0x08D6916C.
GT_FUNCTION(0x08B322A0u, func_08B322A0, Void, (Game &game)) {
    {
        Frame frame(game, 0x10u);
        call_address(game, 0x08C7ADF0u, {});
    }
    put8(game, 0x08D6916Cu, 0u);
}

// Polls 08B2DE00 until it returns zero, waiting with 08B2E2B8(100000) between polls.
GT_FUNCTION(0x08B33AF4u, func_08B33AF4, Void, (Game &game)) {
    Frame frame(game, 0x10u);
    while (func_08B2DE00(game) != 0u) {
        func_08B2E2B8(game, 100000u);
    }
}

} // namespace gt::game
