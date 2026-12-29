// Functions that share the helpers of this file.
#include "gt/types/0889.hpp"
#include "gt/types/088D.hpp"
#include "gt/types/0893.hpp"
#include "gt/types/0895.hpp"
#include "gt/types/08A5.hpp"
#include "gt/types/08A7.hpp"
#include "gt/types/08A8.hpp"
#include "gt/types/08A9.hpp"
#include "gt/types/08AA.hpp"
#include "gt/types/08AB.hpp"
#include "gt/types/08BD.hpp"
#include "gt/types/08BF.hpp"
#include "gt/types/08C1.hpp"
#include "gt/types/shared.hpp"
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
GT_FUNCTION(0x08893250u, func_08893250, Word, (Game &game, Ptr<Object_08893250> self)) {
    return sext(self->f3, 8u);
}

GT_FUNCTION(0x088D46B8u, func_088D46B8, Word, (Game &game, Ptr<Object_088D46B8> self)) {
    return sext(self->f78, 8u);
}

GT_FUNCTION(0x08932790u, func_08932790, Word, (Game &game, Ptr<Object_08932790> self)) {
    return sext(self->f10, 8u);
}

// func_08A5D910 with other constants:
GT_FUNCTION(0x089518FCu, func_089518FC, Word, (Game &game, Ptr<u16> source)) {
    return sext(*source, 16u);
}

GT_FUNCTION(0x0895190Cu, func_0895190C, Word, (Game &game, Ptr<Object_0895190C> self)) {
    return sext(self->f2, 16u);
}

GT_FUNCTION(0x08A5D908u, func_08A5D908, Word, (Game &game, Ptr<Object_08A5D750> self)) {
    return sext(u8_at(game, self + 0x18u), 8u);
}

// func_08C46D6C with other constants:
GT_FUNCTION(0x08A5D910u, func_08A5D910, Word, (Game &game, Ptr<Object_08A5D750> self)) {
    return sext(u16_at(game, self + 0x18u), 16u);
}

GT_FUNCTION(0x08A5F528u, func_08A5F528, Word, (Game &game, Ptr<Object_08A5F3B8> self)) {
    return sext(u8_at(game, self + 0x14u), 8u);
}

GT_FUNCTION(0x08A5F530u, func_08A5F530, Word, (Game &game, Ptr<Object_08A5F3B8> self)) {
    return sext(u16_at(game, self + 0x14u), 16u);
}

GT_FUNCTION(0x08A72E54u, func_08A72E54, Word, (Game &game, Ptr<Object_08A72E54> self)) {
    return sext(self->f14, 16u);
}

GT_FUNCTION(0x08A72E68u, func_08A72E68, Word, (Game &game, Ptr<Object_08A72CF8> self)) {
    return sext(u8_at(game, self + 0x14u), 8u);
}

GT_FUNCTION(0x08A72E70u, func_08A72E70, Word, (Game &game, Ptr<Object_08A72CF8> self)) {
    return sext(self->f14, 16u);
}

GT_FUNCTION(0x08A72E78u, func_08A72E78, Word, (Game &game, Ptr<Object_08A72CF8> self)) {
    return sext(self->f14, 16u);
}

GT_FUNCTION(0x08A82C58u, func_08A82C58, Word, (Game &game, Ptr<Object_08A82AA0> self)) {
    return sext(u8_at(game, self + 0x18u), 8u);
}

GT_FUNCTION(0x08A82C60u, func_08A82C60, Word, (Game &game, Ptr<Object_08A82AA0> self)) {
    return sext(u16_at(game, self + 0x18u), 16u);
}

GT_FUNCTION(0x08A855FCu, func_08A855FC, Word, (Game &game, Ptr<Object_08A8548C> self)) {
    return sext(u8_at(game, self + 0x14u), 8u);
}

GT_FUNCTION(0x08A85604u, func_08A85604, Word, (Game &game, Ptr<Object_08A8548C> self)) {
    return sext(u16_at(game, self + 0x14u), 16u);
}

// func_08893250 with other constants:
GT_FUNCTION(0x08A95BC8u, func_08A95BC8, Word, (Game &game, Ptr<Object_08A95BC8> self)) {
    return sext(self->f14, 8u);
}

GT_FUNCTION(0x08A95BDCu, func_08A95BDC, Word, (Game &game, Ptr<Object_08A95A6C> self)) {
    return sext(self->f14, 8u);
}

GT_FUNCTION(0x08A95BE4u, func_08A95BE4, Word, (Game &game, Ptr<Object_08A95A6C> self)) {
    return sext(self->f14, 8u);
}

GT_FUNCTION(0x08A95BECu, func_08A95BEC, Word, (Game &game, Ptr<Object_08A95A6C> self)) {
    return sext(self->f14, 8u);
}

GT_FUNCTION(0x08A974DCu, func_08A974DC, Word, (Game &game, Ptr<Object_08A9737C> self)) {
    return sext(self->f14, 8u);
}

GT_FUNCTION(0x08AAFD28u, func_08AAFD28, Word, (Game &game, Ptr<Object_08AAFBB8> self)) {
    return sext(u8_at(game, self + 0x14u), 8u);
}

GT_FUNCTION(0x08AAFD30u, func_08AAFD30, Word, (Game &game, Ptr<Object_08AAFBB8> self)) {
    return sext(self->f14, 16u);
}

GT_FUNCTION(0x08AB14ACu, func_08AB14AC, Word, (Game &game, Ptr<Object_08AB133C> self)) {
    return sext(self->f14, 8u);
}

// func_08C728BC with other constants:
GT_FUNCTION(0x08AB5508u, func_08AB5508, Word, (Game &game, Ptr<Object_08AB5500> self, u32 a1)) {
    return func_08C37AD4(game, self, sext(a1, 8u));
}

GT_FUNCTION(0x08BDB0C4u, func_08BDB0C4, Word, (Game &game, Ptr<Object_08BDAFB4> self)) {
    return sext(self->f10, 8u);
}

GT_FUNCTION(0x08BF340Cu, func_08BF340C, Word, (Game &game, Ptr<Object_08BF340C> self)) {
    return sext(self->f120, 16u);
}

GT_FUNCTION(0x08BF341Cu, func_08BF341C, Word, (Game &game, Ptr<Object_08BF341C> self)) {
    return sext(self->f122, 16u);
}

GT_FUNCTION(0x08BF342Cu, func_08BF342C, Word, (Game &game, Ptr<Object_08BF342C> self)) {
    return sext(self->f124, 16u);
}

GT_FUNCTION(0x08BF343Cu, func_08BF343C, Word, (Game &game, Ptr<Object_08BF343C> self)) {
    return sext(self->f126, 16u);
}

GT_FUNCTION(0x08BF344Cu, func_08BF344C, Word, (Game &game, Ptr<Object_08BF344C> self)) {
    return sext(self->f128, 16u);
}

GT_FUNCTION(0x08BF345Cu, func_08BF345C, Word, (Game &game, Ptr<Object_08BF345C> self)) {
    return sext(self->f12A, 16u);
}

GT_FUNCTION(0x08C1ADA0u, func_08C1ADA0, Word, (Game &game, Ptr<Object_08C1ADA0> self)) {
    return sext(self->f14, 16u);
}

GT_FUNCTION(0x08C46D6Cu, func_08C46D6C, Word, (Game &game, Ptr<Object_08AFD524> self)) {
    return sext(self->fEE, 16u);
}

GT_FUNCTION(0x08C728BCu, func_08C728BC, Word, (Game &game, u32 self, u32 a1)) {
    return func_08C72614(game, self, sext(a1, 8u));
}

GT_FUNCTION(0x08C728C4u, func_08C728C4, Word, (Game &game, u32 self, u32 a1)) {
    return func_08C72614(game, self, sext(a1, 8u));
}

// func_08AB5508 with other constants:
GT_FUNCTION(0x08C73828u, func_08C73828, Word, (Game &game, Ptr<Object_08C737D0> object, u32 byte, u32 position)) {
    return func_08C737D0(game, object, sext(byte, 8u), position);
}

GT_FUNCTION(0x08C73A90u, func_08C73A90, Word, (Game &game, Ptr<Object_08C73A28> holder, u32 character, u32 offset)) {
    return func_08C73A28(game, holder, sext(character, 8u), offset);
}

} // namespace gt::game
