// Functions that share the helpers of this file.
#include "gt/globals/08CC6.hpp"
#include "gt/globals/08CCD.hpp"
#include "gt/types/0892.hpp"
#include "gt/types/08AA.hpp"
#include "gt/types/08B1.hpp"
#include "gt/types/08BE.hpp"
#include "gt/types/shared.hpp"
#include "gt/functions/0890.hpp"
#include "gt/functions/0892.hpp"
#include "gt/functions/08A6.hpp"
#include "gt/functions/08AA.hpp"
#include "gt/functions/08B1.hpp"
#include "gt/functions/08B2.hpp"
#include "gt/functions/08BE.hpp"
#include "gt/game/typed.hpp"


namespace gt::game {

using namespace structured;

// init_record_defaults(this): the record takes its start values (flags, 1.0 floats, 0xDEADBEEF at +0x80 / +0x84, the rest cleared).
GT_FUNCTION(0x0890F878u, init_record_defaults, Word, (Game &game, Ptr<Object_0890F878> self)) {
    self->f2 = 1u;
    self->f29 = 0xFFu;
    self->f1 = 1u;
    self->f28 = 0xFFu;
    self->f2A = 0u;
    self->f2C = 0u;
    self->f8.f4 = 0u;
    self->f18.fC = 1.0f;
    self->f8.f0 = 0u;
    self->f18.f0 = 0u;
    self->f18.f4 = 0u;
    self->f18.f8 = 1.0f;
    self->f80 = 0xDEADBEEFu;
    self->f84 = 0xDEADBEEFu;
    self->f88 = 0u;
    self->fA4 = 0u;
    self->f8C = 0u;
    self->f90 = 0u;
    self->f94 = 0u;
    self->f98 = 0u;
    self->f9C = 0u;
    self->fA0 = 0u;
    return self + 0x88u;
}

// Class_08CC6000_construct_2(this, a, b, flag): base func_08925FE4(this, a), vtable 0x08CC6000, +0x8 = b, the members +0xC..+0x27
// and +0x1C..+0x2B cleared, byte +0x35 = flag, +0x2C = 5.0, +0x30 = 50.0, byte +0x34 = 0.
GT_FUNCTION(0x089214F0u, Class_08CC6000_construct_2, Word, (Game &game, Ptr<Object_08920468> self, u32 baseArg, Ptr<Object_0891FC34_3> b, u32 flag)) {
    GT_FRAME(0x10u);
    func_08925FE4(game, pointer_cast<Object_08925FE4>(self), baseArg);
    self->method_table = methods_08CC6000;
    self->f8 = b;
    for (const u32 offset : {12u, 24u, 16u, 20u, 28u, 40u, 32u, 36u}) put(game, self + offset, 0u);
    self->animated = flag;
    self->speed = 5.0f;
    self->f30 = 50.0f;
    self->f34 = 0u;
    return methods_08CC6000;
}

// Initializes the object's 26 sub-records, links its list head at +0x6C..+0x80, builds +0x84 and sets mode 1 via 08AACE40.
GT_FUNCTION(0x08AAD678u, func_08AAD678, Void, (Game &game, Ptr<Object_08AACE40> self)) {
    GT_FRAME(0x20u);
    for (u32 i = 0u; i < 26u; ++i) get_global_reference(game, self + 4u * i);
    self->f68.header.rightmost.f0 = address_of(self->f68.header);
    self->f68.header.entry.f0 = 0u;
    self->f68.header.node_colour = 0u;
    self->f68.header.parent.root = 0u;
    self->f68.header.leftmost.leftmost = address_of(self->f68.header);
    self->f68.header.entry.key = 0u;
    LightMutex_create(game, self + 0x84u);
    frame.close();
    register_or_release_records(game, self, 1u);
}

// 0x08B1B074: when the two fields at +0x28/+0x2C are both zero the function returns v0 unchanged; else it subtracts the
// callee's result from the length and tail-calls 0x08B2E2B8 when the remainder is positive (or zero with length left).
GT_FUNCTION(0x08B1B074u, sleep_for_remaining_time, Void, (Game &game, Ptr<Object_08B1B000> self, u32, u32 lowLength, u32 highLength)) {
    GT_FRAME(0x10u);
    const u32 field2C = self->start_high;
    if ((self->start_low | field2C) == 0u) return;
    const u64 result = get_elapsed_time(game, self);
    const u32 low = static_cast<u32>(result);
    const u32 high = static_cast<u32>(result >> 32);
    const u32 remainLow = lowLength - low;
    const u32 borrow = (lowLength < remainLow) ? 1u : 0u;
    const u32 remainHigh = highLength - high - borrow;
    if (static_cast<s32>(remainHigh) > 0 || (remainHigh == 0u && remainLow != 0u)) {
        frame.close();
        sleep_microseconds(game, remainLow);
        return;
    }
}

// Same record copy as 08BE65E0 (vtable 0x08CCDE00, +0..+0x2C); copies 0x30-byte records from [source, end) into destination.
GT_FUNCTION(0x08BECEACu, copy_30byte_record_range, Void, (Game &game, u32 source, Ptr<Object_08BE7828_1> end, Ptr<Object_08BECEAC_2> destination)) {
    if (source == end) return;
    Ptr<Object_08BECEAC_2> dst = destination;
    do {
        if (dst != 0u) {
            const float value0c = float_at(game, source + 0xCu);
            const float value10 = float_at(game, source + 0x10u);
            const u32 value04 = word(game, source + 4u);
            const u32 value08 = word(game, source + 8u);
            const float value14 = float_at(game, source + 0x14u);
            const float value18 = float_at(game, source + 0x18u);
            const float value1c = float_at(game, source + 0x1Cu);
            dst->f0[0u].f4 = value04;
            dst->f0[0u].f8 = value08;
            dst->f0[0u].fC = value0c;
            dst->f0[0u].f10 = value10;
            dst->f0[0u].f14 = value14;
            dst->f0[0u].f18 = value18;
            dst->f0[0u].f1C = value1c;
            dst->f0[0u].f0 = methods_08CCDE00;
            dst->f0[0u].f20 = float_at(game, source + 0x20u);
            dst->f0[0u].f24 = float_at(game, source + 0x24u);
            dst->f0[0u].f28 = float_at(game, source + 0x28u);
            dst->f0[0u].f2C = float_at(game, source + 0x2Cu);
        }
        source += 0x30u;
        ++dst;
    } while (source != end);
}

} // namespace gt::game
