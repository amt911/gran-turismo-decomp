// Functions that share the helpers of this file.
#include "gt/globals/08CD3.hpp"
#include "gt/types/08AA.hpp"
#include "gt/types/08AB.hpp"
#include "gt/functions/08A7.hpp"
#include "gt/functions/08AA.hpp"
#include "gt/functions/08AB.hpp"
#include "gt/game/typed.hpp"

namespace gt::game {

using namespace structured;

namespace {

enum class Field { Half, Byte };

} // namespace

GT_FUNCTION(0x08AAFBB8u, func_08AAFBB8, Word, (Game &game, Ptr<Object_08AAFBB8> self, u32 arg)) {
    u32 field_value = arg & 0xFFFFu;
    {
        GT_FRAME(0x10u);
        SlotObject_construct(game, pointer_cast<Object_08A76ACC>(self));
    }
    if (Field::Half == Field::Half) {
        self->f14 = static_cast<u16>(field_value);
    } else {
        put8(game, self + 0x14u, static_cast<u8>(field_value));
    }
    self->f0 = pointer_cast<Object_08AAFBB8_0>(methods_08CD3838);
    return methods_08CD3838;
}

GT_FUNCTION(0x08AB133Cu, func_08AB133C, Word, (Game &game, Ptr<Object_08AB133C> self, u32 arg)) {
    u32 field_value = arg & 0xFFu;
    {
        GT_FRAME(0x10u);
        SlotObject_construct(game, pointer_cast<Object_08A76ACC>(self));
    }
    if (Field::Byte == Field::Half) {
        put16(game, self + 0x14u, static_cast<u16>(field_value));
    } else {
        self->f14 = static_cast<u8>(field_value);
    }
    self->f0 = pointer_cast<Object_08AB133C_0>(methods_08CD3728);
    return methods_08CD3728;
}

} // namespace gt::game
