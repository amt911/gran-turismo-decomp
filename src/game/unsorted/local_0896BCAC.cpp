// Functions that share the helpers of this file.
#include "gt/functions/0896.hpp"
#include "gt/functions/0897.hpp"
#include "gt/functions/0898.hpp"
#include "gt/functions/0899.hpp"
#include "gt/functions/089A.hpp"
#include "gt/functions/089B.hpp"
#include "gt/functions/08A4.hpp"
#include "gt/functions/08A7.hpp"
#include "gt/game/typed.hpp"

namespace gt::game {

using namespace structured;

namespace {

u32 ins(u32 base, u32 value, unsigned position, unsigned size) {
    const u32 low = size >= 32u ? 0xFFFFFFFFu : ((1u << size) - 1u);
    const u32 mask = low << position;
    return (base & ~mask) | ((value << position) & mask);
}

} // namespace

// 0x0896BCAC: constructor — vtable, a 128.0f pair at +0x78, a name/descriptor call, a wide flag word at +0xE0 and the float
// block at +0xA4..+0xDC; v0 is the +0xE0 word.
GT_FUNCTION(0x0896BCACu, func_0896BCAC, Word, (Game &game, u32 self)) {
    Frame frame(game, 0x10u);
    func_089BB804(game, self);
    put(game, self, 0x08CB92F8u);
    put(game, self + 0x38u, 0x08CB9530u);
    put_float(game, self + 0x70u + 0xCu, 128.0f);
    put_float(game, self + 0x70u + 0x8u, 128.0f);
    put(game, self + 0x70u + 0x4u, 0u);
    put(game, self + 0x70u, 0u);
    put(game, self + 0x80u, 0u);
    func_089B883C(game, self + 0x84u, self);
    func_0897D9C0(game, self + 0xA0u, 0x08CF6ED8u);
    u32 flags = ins(word(game, self + 0xE0u), 0u, 0u, 14u);
    flags |= 0x4000u;
    flags = ins(flags, 0u, 15u, 1u);
    flags |= 0x10000u;
    flags = ins(flags, 0u, 17u, 4u);
    flags = ins(flags, 2u, 21u, 2u);
    flags = ins(flags, 0u, 23u, 1u);
    flags |= 0x1000000u;
    flags = ins(flags, 0u, 25u, 1u);
    flags |= 0x04000000u;
    flags |= 0x8000000u;
    flags |= 0x10000000u;
    flags |= 0x20000000u;
    flags |= 0x40000000u;
    flags |= 0x80000000u;
    const u32 control = ins(word(game, self + 0xE4u), 0u, 0u, 9u);
    put(game, self + 0xE4u, control);
    put_float(game, self + 0xC8u, 1.0f);
    put(game, self + 0xCCu, 0x08D74FD0u + 0xCu);
    put_float(game, self + 0xD8u, 0.5f);
    put_float(game, self + 0xDCu, -22.5f);
    put(game, self + 0xE0u, flags);
    put_float(game, self + 0xA4u, 0.5f);
    put_float(game, self + 0xA8u, 0.5f);
    put(game, self + 0xACu, 0u);
    put(game, self + 0xB0u, 0u);
    put_float(game, self + 0xB4u, 1.0f);
    put_float(game, self + 0xB8u, 1.0f);
    put(game, self + 0xBCu, 0u);
    put(game, self + 0xC0u, 0u);
    put(game, self + 0xC4u, 0u);
    put(game, self + 0xD0u, 0u);
    put_float(game, self + 0xD4u, 0.5f);
    return flags;
}

// 0x08983CE8: fills the graphics state object at 0x08CF68E8 from a0 (position, four sub-matrices, flag bits) and hands it to
// three submit calls; v0 ends as the flag word at state+0x58 with bit 16 set from a0+0xA9.
GT_FUNCTION(0x08983CE8u, func_08983CE8, Word, (Game &game, u32 self, u32 arg1, u32 arg2, float in12, float in13, float in14, float in15)) {
    u32 result = 0u;
    u32 answer = 0u;
    Frame frame(game, 0x30u);
    const float high_x = in13 + in15;
    const float high_y = in12 + in14;
    const u32 state = word(game, 0x08CF68E8u);
    func_08A4D57C(game, state, word(game, self + 0x30u));
    put_float(game, state + 0x20u, float_at(game, self + 0xBCu));
    put_float(game, state + 0x24u, float_at(game, self + 0xC0u));
    put_float(game, state + 0x5Cu, float_at(game, self + 0x48u));
    const u32 first = func_08964254(game, self + 0x50u, 1.0f);
    put(game, state + 0x40u, first);
    put_float(game, state + 0x60u, float_at(game, self + 0x70u));
    const u32 second = func_08964254(game, self + 0x80u, 1.0f);
    put(game, state + 0x44u, second);
    put_float(game, state + 0x68u, float_at(game, self + 0xA0u));
    put_float(game, state + 0x64u, float_at(game, self + 0xA4u));
    u32 flags = word(game, state + 0x58u);
    flags = ins(flags, u8_at(game, self + 0x34u), 10u, 1u);
    put(game, state + 0x58u, flags);
    flags = ins(flags, u8_at(game, self + 0x35u), 11u, 1u);
    put(game, state + 0x58u, flags);
    flags = ins(flags, u8_at(game, self + 0x39u), 14u, 1u);
    put(game, state + 0x58u, flags);
    flags = ins(flags, u8_at(game, self + 0x36u), 9u, 1u);
    put(game, state + 0x58u, flags);
    const u32 third = func_08964254(game, self + 0x10u, 1.0f);
    put(game, state + 0x3Cu, third);
    flags = ins(word(game, state + 0x58u), u8_at(game, self + 0xA8u), 12u, 1u);
    put(game, state + 0x58u, flags);
    put_float(game, state + 0x50u, high_y);
    put_float(game, state + 0x54u, high_x);
    put_float(game, state + 0x48u, in12);
    put_float(game, state + 0x4Cu, in13);
    func_08A4CF58(game, state, 1u);
    const u32 slot = func_08A4CCE8(game, state, arg2);
    put8(game, state + 0x58u, slot);
    const u32 bits = word(game, state + 0x58u) | 0x100u;
    put(game, state + 0x58u, bits);
    func_08A4D79C(game, state, arg1, 0u, 0u, 0u);
    answer = ins(word(game, state + 0x58u), u8_at(game, self + 0xA9u), 16u, 1u); result = answer;
    put(game, state + 0x58u, answer);
    return result;
}

// 0x0899DBA8: constructor — vtable, a flag word at +0x13C, float setup, four sub-objects and a two-float stack pair; v0 is
// the +0x110 word it stores last.
GT_FUNCTION(0x0899DBA8u, func_0899DBA8, Word, (Game &game, u32 self)) {
    Frame frame(game, 0x20u);
    func_089A2528(game, self);
    const u32 flags = ins(word(game, self + 0x13Cu) | 3u, 0u, 2u, 5u);
    put(game, self, 0x08CCB5F8u);
    put(game, self + 0x38u, 0x08CCB850u);
    put(game, self + 0x13Cu, flags);
    put_float(game, self + 0x130u, 100.0f);
    put_float(game, self + 0x134u, 1.0f);
    put_float(game, self + 0x120u, 0.0f);
    put_float(game, self + 0x124u, 0.0f);
    put_float(game, self + 0x128u, 100.0f);
    put_float(game, self + 0x12Cu, 0.0f);
    put_float(game, self + 0x138u, 0.0f);
    put_float(game, self + 0x140u, 0.0f);
    put_float(game, self + 0x140u + 0x4u, 0.0f);
    put_float(game, self + 0x140u + 0x8u, 0.0f);
    put_float(game, self + 0x150u, 0.0f);
    put_float(game, self + 0x14Cu, 0.0f);
    put(game, self + 0x154u, 0u);
    put(game, self + 0x158u, 0u);
    put(game, self + 0x15Cu, 0u);
    func_08A76AA0(game, self + 0x160u);
    func_08A76AA0(game, self + 0x164u);
    func_08A76AA0(game, self + 0x168u);
    func_08A76AA0(game, self + 0x16Cu);
    put_float(game, frame.at(0x4u), 256.0f);
    put_float(game, frame.at(0x0u), 24.0f);
    func_0896A9C4(game, self, 0u, 0u, frame.at(0x4u), frame.at(0x0u));
    const u32 mode = ins(word(game, self + 0x110u), 0u, 0u, 1u);
    put(game, self + 0x110u, mode);
    put(game, self + 0xE0u, word(game, self + 0xE0u) | 0x20000u);
    return mode;
}

// 0x089B6584: constructor — vtable, four zeroed sub-objects, a byte flag block at +0x138 and a two-float stack pair;
// v0 is the +0x110 word it stores last.
GT_FUNCTION(0x089B6584u, func_089B6584, Word, (Game &game, u32 self)) {
    Frame frame(game, 0x20u);
    const u32 flags = self + 0x138u;
    func_089A2528(game, self);
    put(game, self, 0x08CCAC10u);
    put(game, self + 0x38u, 0x08CCAE6Cu);
    put(game, self + 0x120u, 0u);
    put(game, self + 0x124u, 0u);
    put(game, self + 0x128u, 0u);
    func_08A76AA0(game, self + 0x12Cu);
    func_08A76AA0(game, self + 0x130u);
    func_08A76AA0(game, self + 0x134u);
    put(game, flags + 0x8u, 1u);
    put8(game, flags + 0xCu, 1u);
    put(game, flags + 0x4u, 0u);
    put8(game, flags + 0xDu, 0u);
    put(game, self + 0x138u, 0u);
    put(game, self + 0x148u, 0u);
    put(game, self + 0x148u + 0x8u, 0u);
    put(game, self + 0x148u + 0x4u, 0u);
    put(game, self + 0x168u, 0u);
    put8(game, self + 0x15Au, 1u);
    put(game, self + 0x154u, 0u);
    put8(game, self + 0x158u, 0u);
    put8(game, self + 0x159u, 0u);
    put(game, self + 0x15Cu, 0u);
    put(game, self + 0x160u, 0u);
    put(game, self + 0x164u, 0u);
    put(game, self + 0x168u + 0x8u, 0u);
    put(game, self + 0x168u + 0x4u, 0u);
    put(game, self + 0x174u, 0u);
    put_float(game, frame.at(0x4u), 128.0f);
    put_float(game, frame.at(0x0u), 24.0f);
    func_0896A9C4(game, self, 0u, 0u, frame.at(0x4u), frame.at(0x0u));
    const u32 mode = ins(word(game, self + 0x110u), 0u, 0u, 1u);
    put(game, self + 0x110u, mode);
    put(game, self + 0xE0u, word(game, self + 0xE0u) | 0x20000u);
    put8(game, flags + 0xCu, 0u);
    return mode;
}

} // namespace gt::game
