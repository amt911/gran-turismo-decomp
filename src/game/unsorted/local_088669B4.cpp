// Functions that share the helpers of this file.
#include "gt/globals/08CE2.hpp"
#include "gt/globals/08CE6.hpp"
#include "gt/globals/08D6C.hpp"
#include "gt/globals/08D72.hpp"
#include "gt/types/0880.hpp"
#include "gt/types/088D.hpp"
#include "gt/types/088E.hpp"
#include "gt/types/089D.hpp"
#include "gt/types/08A0.hpp"
#include "gt/types/08AD.hpp"
#include "gt/types/08AF.hpp"
#include "gt/types/shared.hpp"
#include "gt/functions/0886.hpp"
#include "gt/functions/0889.hpp"
#include "gt/functions/088C.hpp"
#include "gt/functions/088E.hpp"
#include "gt/functions/0890.hpp"
#include "gt/functions/089C.hpp"
#include "gt/functions/089D.hpp"
#include "gt/functions/08A0.hpp"
#include "gt/functions/08A2.hpp"
#include "gt/functions/08AC.hpp"
#include "gt/functions/08AD.hpp"
#include "gt/functions/08AF.hpp"
#include "gt/functions/08B1.hpp"
#include "gt/functions/08B2.hpp"
#include "gt/functions/08B5.hpp"
#include "gt/functions/08B6.hpp"
#include "gt/functions/08B7.hpp"
#include "gt/functions/08BB.hpp"
#include "gt/functions/08C4.hpp"
#include "gt/game/typed.hpp"
#include "gt/platform/clock.hpp"
#include "gt/platform/threads.hpp"
#include "gt/vfpu.hpp"


namespace gt::game {

using namespace structured;

namespace {

u32 store_word_and_call_08909628(Game &game, u32 object, u32 offset, u32 value) {
    put(game, object + offset, value);
    return func_08909628(game, object);
}

void store_float_and_call_08A238A8(Game &game, u32 object, u32 offset, float value) {
    put_float(game, object + offset, value);
    func_08A238A8(game, object);
}

namespace vfpu {
inline u32 read_scalar_bits(auto &context, u32 index) { return context.vfpu_scalar_bits(index); }
} // namespace vfpu

} // namespace

// Stores the five float arguments at 0x08CE2DF4 (f0..f4 at +0, +4, +8, +0xC, +0x10).
GT_FUNCTION(0x088669B4u, func_088669B4, Void, (Game &game, float first, float second, float third, float fourth, float fifth)) {
    g_08CE2E04 = fifth;
    g_08CE2DF4 = first;
    g_08CE2DF8 = second;
    g_08CE2DFC = third;
    g_08CE2E00 = fourth;
}

// Tail thunk: a0 points at the word holding the real object; calls 0x08892684 with that word.
GT_FUNCTION(0x088928F4u, func_088928F4, Void, (Game &game, Ptr<u32> holder)) {
    call_address(game, 0x08892684u, {*holder});
}

// Stores the low byte of a2 at 0x08CE6DE0 and returns the base address 0x08CE0000 in v0.
GT_FUNCTION(0x088C97A4u, func_088C97A4, Word, (Game &game, u32, u32, u32 value)) {
    g_08CE6DE0 = value & 0xFFu;
    return 0x08CE0000u;
}

// Forwards to the virtual at +0x18 of the object the holder a0 points at, with a1 masked to a byte; returns its pair.
GT_FUNCTION(0x088E43A8u, func_088E43A8, DoubleWord, (Game &game, Ptr<Object_088DE24C_2> holder, u32 value)) {
    const Ptr<Object_088EB410> object = holder->f0;
    high_word_before(game, object->f0);
    const GuestResult result = call_virtual(game, object, 0x18u, {object, value & 0xFFu});
    return pair(result.v0, result.v1);
}

// Stores a1 at a0 + 0xC, then tail calls func_08909628(a0).
GT_FUNCTION(0x089097E0u, func_089097E0, Word, (Game &game, Ptr<Object_08909628> object, u32 value)) {
    return store_word_and_call_08909628(game, object, 12u, value);
}

// Stores a1 at a0 + 0x10, then tail calls func_08909628(a0).
GT_FUNCTION(0x089097E8u, func_089097E8, Word, (Game &game, Ptr<Object_08909628> object, u32 value)) {
    return store_word_and_call_08909628(game, object, 16u, value);
}

// Stores a1 at a0 + 0x184, then tail calls func_089C4810(a0, a1).
GT_FUNCTION(0x089C48ACu, func_089C48AC, Word, (Game &game, Ptr<Object_08809BB0_1> object, u32 value)) {
    object->f178.fC = value;
    return func_089C4810(game, object, value);
}

// Stores the float f0 at a0 + 0x90, then tail calls func_089D9A84(a0).
GT_FUNCTION(0x089D9B88u, func_089D9B88, Word, (Game &game, Ptr<Object_089D83F4> object, float value)) {
    object->f90 = value;
    return func_089D9A84(game, object);
}

// Stores the float f0 at a0 + 0x13C, then tail calls func_08A075E4(a0).
GT_FUNCTION(0x08A07614u, func_08A07614, Word, (Game &game, Ptr<Object_08A075E4> object, float value)) {
    object->f130.fC = value;
    return func_08A075E4(game, object);
}

// Stores the float f0 at a0 + 0x74, then tail calls func_08A238A8(a0).
GT_FUNCTION(0x08A23944u, func_08A23944, Void, (Game &game, Ptr<Object_08A23838> object, float value)) {
    store_float_and_call_08A238A8(game, object, 0x74u, value);
}

// Stores the float f0 at a0 + 0x80, then tail calls func_08A238A8(a0).
GT_FUNCTION(0x08A2394Cu, func_08A2394C, Void, (Game &game, Ptr<Object_08A23838> object, float value)) {
    store_float_and_call_08A238A8(game, object, 0x80u, value);
}

// Stores the float f0 at a0 + 0x78, then tail calls func_08A238A8(a0).
GT_FUNCTION(0x08A23954u, func_08A23954, Void, (Game &game, Ptr<Object_08A23838> object, float value)) {
    store_float_and_call_08A238A8(game, object, 0x78u, value);
}

// Stores the float f0 at a0 + 0x84, then tail calls func_08A238A8(a0).
GT_FUNCTION(0x08A2395Cu, func_08A2395C, Void, (Game &game, Ptr<Object_08A23838> object, float value)) {
    store_float_and_call_08A238A8(game, object, 0x84u, value);
}

// Stores the float f0 at a0 + 0x7C, then tail calls func_08A238A8(a0).
GT_FUNCTION(0x08A23964u, func_08A23964, Void, (Game &game, Ptr<Object_08A23838> object, float value)) {
    store_float_and_call_08A238A8(game, object, 0x7Cu, value);
}

// Stores the float f0 at a0 + 0x88, then tail calls func_08A238A8(a0).
GT_FUNCTION(0x08A2396Cu, func_08A2396C, Void, (Game &game, Ptr<Object_08A23838> object, float value)) {
    store_float_and_call_08A238A8(game, object, 0x88u, value);
}

// Stores the float f0 at a0 + 0x70, then tail calls func_08A238A8(a0).
GT_FUNCTION(0x08A23974u, func_08A23974, Void, (Game &game, Ptr<Object_08A23838> object, float value)) {
    store_float_and_call_08A238A8(game, object, 0x70u, value);
}

// Stores a1 at a0 + 8, then tail calls func_08AC223C(a0).
GT_FUNCTION(0x08AC22ECu, func_08AC22EC, Void, (Game &game, Ptr<Object_08AC2204> object, Ptr<Object_08AC14E8_1> value)) {
    object->f8[0u] = value;
    func_08AC223C(game, object);
}

// Loads the float at a0 + 0x14, scales f1 and f2 by it, and tail calls func_08AD78C8(a0, f0, f1, f2).
GT_FUNCTION(0x08AD791Cu, func_08AD791C, Void, (Game &game, Ptr<Object_08AD77F0> object, float first, float second, float third)) {
    const float scale = object->f14;
    func_08AD78C8(game, object, first, psp_mul(scale, second), psp_mul(scale, third));
}

// Empty loop counting to the halfword at a0 + 0x2A; returns v0 = count + 1 (0 for count 0) and v1 = count.
GT_FUNCTION(0x08AF86BCu, func_08AF86BC, DoubleWord, (Game &game, Ptr<Object_08AF86BC> object)) {
    const u32 count = object->f2A;
    return pair(count == 0u ? 0u : count + 1u, count);
}

// Forwards to func_08C4D4EC(a0, f0) on a 0x10-byte frame and returns its word result.
GT_FUNCTION(0x08B19E4Cu, func_08B19E4C, Word, (Game &game, Ptr<Object_08B19E4C> object, float value)) {
    GT_FRAME(0x10u);
    return func_08C4D4EC(game, object, value);
}

// Tail jump to platform::get_system_time_wide with no arguments; returns its low and high result words.
GT_FUNCTION(0x08B2E05Cu, func_08B2E05C, DoubleWord, (Game &game)) {
    return platform::get_system_time_wide(game);
}

// Clears in the graphics state word at 0x08D6D078 every bit set in a0; returns the state base 0x08D6CE00 in v0.
GT_FUNCTION(0x08B57138u, func_08B57138, Word, (Game &game, u32 mask)) {
    render_state->texture_given = render_state->texture_given & ~mask;
    return &render_state;
}

// Stores a0 at 0x08D6D0C4 and returns the base address 0x08D70000 in v0.
GT_FUNCTION(0x08B57DE8u, func_08B57DE8, Word, (Game &game, u32 value)) {
    render_state->colour = value;
    return 0x08D70000u;
}

// The vector is already in the VFPU (C000); rounds to the nearest and returns the packed scalar bits.
GT_FUNCTION(0x08B57DF4u, func_08B57DF4, Word, (Game &game)) {
    ::gt::vfpu::load_half(game.ctx, 1u, 0x5BF8u);
    ::gt::vfpu::unary(game.ctx, 4u, 0u, 0u, 4u);
    ::gt::vfpu::scale(game.ctx, 0u, 0u, 1u, 4u);
    ::gt::vfpu::float_to_int(game.ctx, 16u, 0u, 0u, 23u, 4u);
    ::gt::vfpu::pack_ints(game.ctx, 0u, 0u, 0u, 4u);
    return vfpu::read_scalar_bits(game.ctx, 0u);
}

// Tail-calls platform::unlock_mutex with the word at 0x08D721B8 and 1, returning its 64-bit result.
GT_FUNCTION(0x08B64344u, func_08B64344, DoubleWord, (Game &game)) {
    low_word_before(game, 0x08D70000u);
    const GuestResult result = call_address(game, platform::stub::unlock_mutex, {g_08D721B8, 1u});
    return pair(result.v0, result.v1);
}

// Calls platform::libc_clock on a 0x10-byte frame and returns its low and high result words.
GT_FUNCTION(0x08B77A90u, func_08B77A90, DoubleWord, (Game &game)) {
    GT_FRAME(0x10u);
    const GuestResult result = call_address(game, platform::stub::libc_clock, {});
    return pair(result.v0, result.v1);
}

// Loop test of a byte fill of [a0, a1): while not at the end, loads the word at a2 into v0 and goes on at 0x08BB88F4,
// which stores it; when at the end v0 is left alone.
GT_FUNCTION(0x08BB88FCu, func_08BB88FC, Void, (Game &game, Ptr<s8> begin, u32 end, Ptr<u32> source)) {
    if (begin != end) {
        low_word_before(game, *source);
        call_address(game, 0x08BB88F4u, {begin, end, source});
    }
}

} // namespace gt::game
