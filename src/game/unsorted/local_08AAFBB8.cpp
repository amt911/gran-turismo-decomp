// Functions that share the helpers of this file.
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
        Frame frame(game, 0x10u);
        func_08A76ACC(game, pointer_cast<Object_08A76ACC>(self));
    }
    if (Field::Half == Field::Half) {
        self->f14 = static_cast<u16>(field_value);
    } else {
        put8(game, self + 0x14u, static_cast<u8>(field_value));
    }
    self->f0 = 0x08CD3838u;
    return 0x08CD3838u;
}

GT_FUNCTION(0x08AB133Cu, func_08AB133C, Word, (Game &game, Ptr<Object_08AB133C> self, u32 arg)) {
    u32 field_value = arg & 0xFFu;
    {
        Frame frame(game, 0x10u);
        func_08A76ACC(game, pointer_cast<Object_08A76ACC>(self));
    }
    if (Field::Byte == Field::Half) {
        put16(game, self + 0x14u, static_cast<u16>(field_value));
    } else {
        self->f14 = static_cast<u8>(field_value);
    }
    self->f0 = 0x08CD3728u;
    return 0x08CD3728u;
}

} // namespace gt::game
