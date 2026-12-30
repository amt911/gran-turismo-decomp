// Functions that share the helpers of this file.
#include "gt/globals/08CB8.hpp"
#include "gt/globals/08CBB.hpp"
#include "gt/globals/08CBC.hpp"
#include "gt/globals/08CD1.hpp"
#include "gt/globals/08CD2.hpp"
#include "gt/globals/08CD3.hpp"
#include "gt/types/shared.hpp"
#include "gt/functions/08A7.hpp"
#include "gt/functions/08A8.hpp"
#include "gt/functions/08A9.hpp"
#include "gt/functions/08AA.hpp"
#include "gt/functions/08AB.hpp"
#include "gt/game/typed.hpp"

namespace gt::game {

using namespace structured;

namespace {

enum class Field { Word, Half, Byte, Float };

// The copy constructors: the base ctor at `base` copies the object at `other` (it reads other's word at +0xC and the
// node pointer at +0x10, whose null keeps the copy shallow), then the field at `offset` of `other` is copied into
// `this` and the vtable word stored at +0; v0 is that vtable word and v1 the copied value (as the asm leaves them).
u32 copy_ctor(Game &game, u32 self, u32 other, u32 base, u32 vtable, u32 offset, Field field) {
    {
        GT_FRAME(0x10u);
        call_address(game, base, {self, other});
        u32 value = 0;
        switch (field) {
        case Field::Word:
        case Field::Float:  // lwc1 / swc1 move the bits, they do not convert
            value = word(game, other + offset);
            put(game, self + offset, value);
            break;
        case Field::Half:
            value = u16_at(game, other + offset);
            put16(game, self + offset, static_cast<u16>(value));
            break;
        case Field::Byte:
            value = u8_at(game, other + offset);
            put8(game, self + offset, static_cast<u8>(value));
            break;
        }
        put(game, self, vtable);
        return vtable;
    }
}

} // namespace

// --- copy constructors (a0 = this, a1 = the object copied) ---------------------------------------------------------
GT_FUNCTION(0x08A72D78u, func_08A72D78, Word, (Game &game, u32 self, Ptr<u8> other)) {
    return copy_ctor(game, self, other, 0x08A782D8u, methods_of_hShort, 0x14u, Field::Half);
}

GT_FUNCTION(0x08A72DBCu, func_08A72DBC, Word, (Game &game, u32 self, Ptr<u8> other)) {
    return copy_ctor(game, self, other, 0x08A782D8u, methods_of_hShort, 0x14u, Field::Half);
}

GT_FUNCTION(0x08A8550Cu, copy_construct_word_field, Word, (Game &game, u32 self, Ptr<u8> other)) {
    return copy_ctor(game, self, other, 0x08A782D8u, methods_of_hInt, 0x14u, Field::Word);
}

GT_FUNCTION(0x08A85550u, copy_construct_duplicate, Word, (Game &game, u32 self, Ptr<u8> other)) {
    return copy_ctor(game, self, other, 0x08A782D8u, methods_of_hInt, 0x14u, Field::Word);
}

GT_FUNCTION(0x08A87748u, copy_construct_float_value, Word, (Game &game, u32 self, Ptr<u8> other)) {
    return copy_ctor(game, self, other, 0x08A782D8u, methods_of_hFloat, 0x14u, Field::Float);
}

GT_FUNCTION(0x08A8778Cu, copy_construct_float_value_2, Word, (Game &game, u32 self, Ptr<u8> other)) {
    return copy_ctor(game, self, other, 0x08A782D8u, methods_of_hFloat, 0x14u, Field::Float);
}

GT_FUNCTION(0x08A95AECu, func_08A95AEC, Word, (Game &game, u32 self, Ptr<u8> other)) {
    return copy_ctor(game, self, other, 0x08A782D8u, methods_of_hByte, 0x14u, Field::Byte);
}

GT_FUNCTION(0x08A95B30u, construct_copy_byte_object, Word, (Game &game, u32 self, Ptr<u8> other)) {
    return copy_ctor(game, self, other, 0x08A782D8u, methods_of_hByte, 0x14u, Field::Byte);
}

GT_FUNCTION(0x08A973FCu, func_08A973FC, Word, (Game &game, u32 self, Ptr<u8> other)) {
    return copy_ctor(game, self, other, 0x08A782D8u, methods_of_hBool, 0x14u, Field::Byte);
}

GT_FUNCTION(0x08A97440u, copy_byte_field_object, Word, (Game &game, u32 self, Ptr<u8> other)) {
    return copy_ctor(game, self, other, 0x08A782D8u, methods_of_hBool, 0x14u, Field::Byte);
}

GT_FUNCTION(0x08AAFC38u, func_08AAFC38, Word, (Game &game, u32 self, Ptr<u8> other)) {
    return copy_ctor(game, self, other, 0x08A782D8u, methods_of_hUShort, 0x14u, Field::Half);
}

GT_FUNCTION(0x08AAFC7Cu, func_08AAFC7C, Word, (Game &game, u32 self, Ptr<u8> other)) {
    return copy_ctor(game, self, other, 0x08A782D8u, methods_of_hUShort, 0x14u, Field::Half);
}

GT_FUNCTION(0x08AB13BCu, func_08AB13BC, Word, (Game &game, u32 self, Ptr<u8> other)) {
    return copy_ctor(game, self, other, 0x08A782D8u, methods_of_hUByte, 0x14u, Field::Byte);
}

GT_FUNCTION(0x08AB1400u, func_08AB1400, Word, (Game &game, u32 self, Ptr<u8> other)) {
    return copy_ctor(game, self, other, 0x08A782D8u, methods_of_hUByte, 0x14u, Field::Byte);
}

} // namespace gt::game
