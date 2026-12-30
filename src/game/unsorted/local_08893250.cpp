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

// hULong_to_int16 with other constants:
GT_FUNCTION(0x089518FCu, func_089518FC, Word, (Game &game, Ptr<u16> source)) {
    return sext(*source, 16u);
}

GT_FUNCTION(0x0895190Cu, func_0895190C, Word, (Game &game, Ptr<Object_0895190C> self)) {
    return sext(self->f2, 16u);
}

GT_FUNCTION(0x08A5D908u, hULong_to_int8, Word, (Game &game, Ptr<hULong> self)) {
    return sext(u8_at(game, self + 0x18u), 8u);
}

// func_08C46D6C with other constants:
GT_FUNCTION(0x08A5D910u, hULong_to_int16, Word, (Game &game, Ptr<hULong> self)) {
    return sext(u16_at(game, self + 0x18u), 16u);
}

GT_FUNCTION(0x08A5F528u, hUInt_to_int8, Word, (Game &game, Ptr<hUInt> self)) {
    return sext(u8_at(game, self + 0x14u), 8u);
}

GT_FUNCTION(0x08A5F530u, hUInt_to_int16, Word, (Game &game, Ptr<hUInt> self)) {
    return sext(u16_at(game, self + 0x14u), 16u);
}

GT_FUNCTION(0x08A72E54u, func_08A72E54, Word, (Game &game, Ptr<Object_08A72E54> self)) {
    return sext(self->f14, 16u);
}

GT_FUNCTION(0x08A72E68u, hShort_to_int8, Word, (Game &game, Ptr<hShort> self)) {
    return sext(u8_at(game, self + 0x14u), 8u);
}

GT_FUNCTION(0x08A72E70u, hShort_to_int16, Word, (Game &game, Ptr<hShort> self)) {
    return sext(self->f14, 16u);
}

GT_FUNCTION(0x08A72E78u, hShort_to_int32, Word, (Game &game, Ptr<hShort> self)) {
    return sext(self->f14, 16u);
}

GT_FUNCTION(0x08A82C58u, hLong_to_int8, Word, (Game &game, Ptr<hLong> self)) {
    return sext(u8_at(game, self + 0x18u), 8u);
}

GT_FUNCTION(0x08A82C60u, hLong_to_int16, Word, (Game &game, Ptr<hLong> self)) {
    return sext(u16_at(game, self + 0x18u), 16u);
}

GT_FUNCTION(0x08A855FCu, hInt_to_int8, Word, (Game &game, Ptr<hInt> self)) {
    return sext(u8_at(game, self + 0x14u), 8u);
}

GT_FUNCTION(0x08A85604u, hInt_to_int16, Word, (Game &game, Ptr<hInt> self)) {
    return sext(u16_at(game, self + 0x14u), 16u);
}

// func_08893250 with other constants:
GT_FUNCTION(0x08A95BC8u, func_08A95BC8, Word, (Game &game, Ptr<Object_08A95BC8> self)) {
    return sext(self->f14, 8u);
}

GT_FUNCTION(0x08A95BDCu, hByte_to_int8, Word, (Game &game, Ptr<hByte> self)) {
    return sext(self->f14, 8u);
}

GT_FUNCTION(0x08A95BE4u, hByte_to_int16, Word, (Game &game, Ptr<hByte> self)) {
    return sext(self->f14, 8u);
}

GT_FUNCTION(0x08A95BECu, hByte_to_int32, Word, (Game &game, Ptr<hByte> self)) {
    return sext(self->f14, 8u);
}

GT_FUNCTION(0x08A974DCu, hBool_to_int8, Word, (Game &game, Ptr<hBool> self)) {
    return sext(self->f14, 8u);
}

GT_FUNCTION(0x08AAFD28u, hUShort_to_int8, Word, (Game &game, Ptr<hUShort> self)) {
    return sext(u8_at(game, self + 0x14u), 8u);
}

GT_FUNCTION(0x08AAFD30u, hUShort_to_int16, Word, (Game &game, Ptr<hUShort> self)) {
    return sext(self->f14, 16u);
}

GT_FUNCTION(0x08AB14ACu, hUByte_to_int8, Word, (Game &game, Ptr<hUByte> self)) {
    return sext(self->f14, 8u);
}

// func_08C728BC with other constants:
GT_FUNCTION(0x08AB5508u, hBinaryWriter_writeByte, Word, (Game &game, Ptr<Object_08AB5500> self, u32 a1)) {
    return write_byte_via_vtable_2(game, self, sext(a1, 8u));
}

GT_FUNCTION(0x08BDB0C4u, func_08BDB0C4, Word, (Game &game, Ptr<Object_08BDAFB4> self)) {
    return sext(self->extended_flag, 8u);
}

GT_FUNCTION(0x08BF340Cu, mScrollArea_get_inner_pad_left, Word, (Game &game, Ptr<mScrollArea> self)) {
    return sext(self->inner_pad_left, 16u);
}

GT_FUNCTION(0x08BF341Cu, mScrollArea_get_inner_pad_right, Word, (Game &game, Ptr<mScrollArea> self)) {
    return sext(self->inner_pad_right, 16u);
}

GT_FUNCTION(0x08BF342Cu, mScrollArea_get_inner_pad_top, Word, (Game &game, Ptr<mScrollArea> self)) {
    return sext(self->inner_pad_top, 16u);
}

GT_FUNCTION(0x08BF343Cu, mScrollArea_get_inner_pad_bottom, Word, (Game &game, Ptr<mScrollArea> self)) {
    return sext(self->inner_pad_bottom, 16u);
}

GT_FUNCTION(0x08BF344Cu, mScrollArea_get_h_scacing, Word, (Game &game, Ptr<mScrollArea> self)) {
    return sext(self->h_scacing, 16u);
}

GT_FUNCTION(0x08BF345Cu, mScrollArea_get_v_scacing, Word, (Game &game, Ptr<mScrollArea> self)) {
    return sext(self->v_scacing, 16u);
}

GT_FUNCTION(0x08C1ADA0u, func_08C1ADA0, Word, (Game &game, Ptr<Object_08C1ADA0> self)) {
    return sext(self->f14, 16u);
}

GT_FUNCTION(0x08C46D6Cu, func_08C46D6C, Word, (Game &game, Ptr<Object_08AFD524> self)) {
    return sext(self->link_index, 16u);
}

GT_FUNCTION(0x08C728BCu, func_08C728BC, Word, (Game &game, u32 self, u32 a1)) {
    return insert_character_2(game, self, sext(a1, 8u));
}

GT_FUNCTION(0x08C728C4u, func_08C728C4, Word, (Game &game, u32 self, u32 a1)) {
    return insert_character_2(game, self, sext(a1, 8u));
}

// hBinaryWriter_writeByte with other constants:
GT_FUNCTION(0x08C73828u, func_08C73828, Word, (Game &game, Ptr<Object_08C737D0> object, u32 byte, u32 position)) {
    return find_last_character(game, object, sext(byte, 8u), position);
}

GT_FUNCTION(0x08C73A90u, func_08C73A90, Word, (Game &game, Ptr<Object_08C73A28> holder, u32 character, u32 offset)) {
    return find_character_2(game, holder, sext(character, 8u), offset);
}

} // namespace gt::game
