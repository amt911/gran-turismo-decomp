// Functions that share the helpers of this file.
#include "gt/types/car_physics.hpp"
#include "gt/functions/0889.hpp"
#include "gt/functions/088D.hpp"
#include "gt/functions/0893.hpp"
#include "gt/functions/0895.hpp"
#include "gt/functions/08A5.hpp"
#include "gt/functions/08A7.hpp"
#include "gt/functions/08A8.hpp"
#include "gt/functions/08A9.hpp"
#include "gt/functions/08AA.hpp"
#include "gt/functions/08AB.hpp"
#include "gt/functions/08BD.hpp"
#include "gt/functions/08BF.hpp"
#include "gt/functions/08C1.hpp"
#include "gt/functions/08C3.hpp"
#include "gt/functions/08C4.hpp"
#include "gt/functions/08C7.hpp"
#include "gt/game/typed.hpp"

namespace gt::game {

using namespace structured;

namespace {

u32 sext(u32 value, unsigned bits) {
    const unsigned shift = 32u - bits;
    return static_cast<u32>(static_cast<s32>(value << shift) >> shift);
}

} // namespace

// func_088D46B8 with other constants:
GT_FUNCTION(0x08893250u, func_08893250, Word, (Game &game, u32 a0)) {
    return sext(u8_at(game, a0 + 0x3u), 8u);
}

GT_FUNCTION(0x088D46B8u, func_088D46B8, Word, (Game &game, u32 a0)) {
    return sext(u8_at(game, a0 + 0x78u), 8u);
}

GT_FUNCTION(0x08932790u, func_08932790, Word, (Game &game, u32 a0)) {
    return sext(u8_at(game, a0 + 0x10u), 8u);
}

// func_08A5D910 with other constants:
GT_FUNCTION(0x089518FCu, func_089518FC, Word, (Game &game, Ptr<u16> a0)) {
    return sext(*a0, 16u);
}

GT_FUNCTION(0x0895190Cu, func_0895190C, Word, (Game &game, Ptr<Object_0895190C> a0)) {
    return sext(a0->f2, 16u);
}

GT_FUNCTION(0x08A5D908u, func_08A5D908, Word, (Game &game, u32 a0)) {
    return sext(u8_at(game, a0 + 0x18u), 8u);
}

// func_08C46D6C with other constants:
GT_FUNCTION(0x08A5D910u, func_08A5D910, Word, (Game &game, u32 a0)) {
    return sext(u16_at(game, a0 + 0x18u), 16u);
}

GT_FUNCTION(0x08A5F528u, func_08A5F528, Word, (Game &game, u32 a0)) {
    return sext(u8_at(game, a0 + 0x14u), 8u);
}

GT_FUNCTION(0x08A5F530u, func_08A5F530, Word, (Game &game, u32 a0)) {
    return sext(u16_at(game, a0 + 0x14u), 16u);
}

GT_FUNCTION(0x08A72E54u, func_08A72E54, Word, (Game &game, u32 a0)) {
    return sext(u16_at(game, a0 + 0x14u), 16u);
}

GT_FUNCTION(0x08A72E68u, func_08A72E68, Word, (Game &game, u32 a0)) {
    return sext(u8_at(game, a0 + 0x14u), 8u);
}

GT_FUNCTION(0x08A72E70u, func_08A72E70, Word, (Game &game, u32 a0)) {
    return sext(u16_at(game, a0 + 0x14u), 16u);
}

GT_FUNCTION(0x08A72E78u, func_08A72E78, Word, (Game &game, u32 a0)) {
    return sext(u16_at(game, a0 + 0x14u), 16u);
}

GT_FUNCTION(0x08A82C58u, func_08A82C58, Word, (Game &game, u32 a0)) {
    return sext(u8_at(game, a0 + 0x18u), 8u);
}

GT_FUNCTION(0x08A82C60u, func_08A82C60, Word, (Game &game, u32 a0)) {
    return sext(u16_at(game, a0 + 0x18u), 16u);
}

GT_FUNCTION(0x08A855FCu, func_08A855FC, Word, (Game &game, u32 a0)) {
    return sext(u8_at(game, a0 + 0x14u), 8u);
}

GT_FUNCTION(0x08A85604u, func_08A85604, Word, (Game &game, u32 a0)) {
    return sext(u16_at(game, a0 + 0x14u), 16u);
}

// func_08893250 with other constants:
GT_FUNCTION(0x08A95BC8u, func_08A95BC8, Word, (Game &game, u32 a0)) {
    return sext(u8_at(game, a0 + 0x14u), 8u);
}

GT_FUNCTION(0x08A95BDCu, func_08A95BDC, Word, (Game &game, u32 a0)) {
    return sext(u8_at(game, a0 + 0x14u), 8u);
}

GT_FUNCTION(0x08A95BE4u, func_08A95BE4, Word, (Game &game, u32 a0)) {
    return sext(u8_at(game, a0 + 0x14u), 8u);
}

GT_FUNCTION(0x08A95BECu, func_08A95BEC, Word, (Game &game, u32 a0)) {
    return sext(u8_at(game, a0 + 0x14u), 8u);
}

GT_FUNCTION(0x08A974DCu, func_08A974DC, Word, (Game &game, u32 a0)) {
    return sext(u8_at(game, a0 + 0x14u), 8u);
}

GT_FUNCTION(0x08AAFD28u, func_08AAFD28, Word, (Game &game, u32 a0)) {
    return sext(u8_at(game, a0 + 0x14u), 8u);
}

GT_FUNCTION(0x08AAFD30u, func_08AAFD30, Word, (Game &game, u32 a0)) {
    return sext(u16_at(game, a0 + 0x14u), 16u);
}

GT_FUNCTION(0x08AB14ACu, func_08AB14AC, Word, (Game &game, u32 a0)) {
    return sext(u8_at(game, a0 + 0x14u), 8u);
}

// func_08C728BC with other constants:
GT_FUNCTION(0x08AB5508u, func_08AB5508, Word, (Game &game, u32 a0, u32 a1)) {
    return func_08C37AD4(game, a0, sext(a1, 8u));
}

GT_FUNCTION(0x08BDB0C4u, func_08BDB0C4, Word, (Game &game, u32 a0)) {
    return sext(u8_at(game, a0 + 0x10u), 8u);
}

GT_FUNCTION(0x08BF340Cu, func_08BF340C, Word, (Game &game, u32 a0)) {
    return sext(u16_at(game, a0 + 0x120u), 16u);
}

GT_FUNCTION(0x08BF341Cu, func_08BF341C, Word, (Game &game, u32 a0)) {
    return sext(u16_at(game, a0 + 0x122u), 16u);
}

GT_FUNCTION(0x08BF342Cu, func_08BF342C, Word, (Game &game, u32 a0)) {
    return sext(u16_at(game, a0 + 0x124u), 16u);
}

GT_FUNCTION(0x08BF343Cu, func_08BF343C, Word, (Game &game, u32 a0)) {
    return sext(u16_at(game, a0 + 0x126u), 16u);
}

GT_FUNCTION(0x08BF344Cu, func_08BF344C, Word, (Game &game, u32 a0)) {
    return sext(u16_at(game, a0 + 0x128u), 16u);
}

GT_FUNCTION(0x08BF345Cu, func_08BF345C, Word, (Game &game, u32 a0)) {
    return sext(u16_at(game, a0 + 0x12Au), 16u);
}

GT_FUNCTION(0x08C1ADA0u, func_08C1ADA0, Word, (Game &game, u32 a0)) {
    return sext(u16_at(game, a0 + 0x14u), 16u);
}

GT_FUNCTION(0x08C46D6Cu, func_08C46D6C, Word, (Game &game, u32 a0)) {
    return sext(u16_at(game, a0 + 0xEEu), 16u);
}

GT_FUNCTION(0x08C728BCu, func_08C728BC, Word, (Game &game, u32 a0, u32 a1)) {
    return func_08C72614(game, a0, sext(a1, 8u));
}

GT_FUNCTION(0x08C728C4u, func_08C728C4, Word, (Game &game, u32 a0, u32 a1)) {
    return func_08C72614(game, a0, sext(a1, 8u));
}

// func_08AB5508 with other constants:
GT_FUNCTION(0x08C73828u, func_08C73828, Word, (Game &game, u32 a0, u32 a1, u32 a2)) {
    return func_08C737D0(game, a0, sext(a1, 8u), a2);
}

GT_FUNCTION(0x08C73A90u, func_08C73A90, Word, (Game &game, u32 a0, u32 a1, u32 a2)) {
    return func_08C73A28(game, a0, sext(a1, 8u), a2);
}

} // namespace gt::game
