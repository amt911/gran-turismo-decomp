// Structured rewrites of functions from 08B09924 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/types/08B0.hpp"
#include "gt/functions/08B0.hpp"
#include "gt/functions/08B7.hpp"
#include "gt/game/typed.hpp"
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {

using namespace structured;

// Tail-calls 0x08B7C830 with the word at *a0 plus 4, the caller's a1 and selector 9.
GT_FUNCTION(0x08B09924u, func_08B09924, Word, (Game &game, Ptr<Object_08B09924> a0, Ptr<u8> a1)) {
    const Ptr<Object_08B09924_object> object = a0->f0;
    return static_cast<u32>(func_08B7C830(game, address_of(object->f4), a1, 9u));
}

// Tail-calls 0x08B7C830 with the word at *a0 plus 0xE, the caller's a1 and selector 9.
GT_FUNCTION(0x08B09934u, func_08B09934, Word, (Game &game, Ptr<Object_08B09934> a0, Ptr<u8> a1)) {
    const Ptr<Object_08B09934_object> object = a0->f0;
    return static_cast<u32>(func_08B7C830(game, address_of(object->fE), a1, 9u));
}

// Tail-calls 0x08B7C830 with the word at *a0 plus 0x18, the caller's a1 and selector 0x17.
GT_FUNCTION(0x08B09944u, func_08B09944, Word, (Game &game, Ptr<Object_08B09944> a0, Ptr<u8> a1)) {
    const Ptr<Object_08B09944_object> object = a0->f0;
    return static_cast<u32>(func_08B7C830(game, address_of(object->f18), a1, 0x17u));
}

// Tail-calls 0x08B7C830 with the word at *a0 plus 0x30, the caller's a1 and selector 0x7F.
GT_FUNCTION(0x08B09954u, func_08B09954, Word, (Game &game, Ptr<Object_08B09954> a0, Ptr<u8> a1)) {
    const Ptr<Object_08B09954_object> object = a0->f0;
    return static_cast<u32>(func_08B7C830(game, address_of(object->f30), a1, 0x7Fu));
}

// Tail-calls 0x08B7C830 with the word at *a0 plus 0xB0, the caller's a1 and selector 2.
GT_FUNCTION(0x08B09964u, func_08B09964, Word, (Game &game, Ptr<Object_08B09964> a0, Ptr<u8> a1)) {
    const Ptr<Object_08B09964_object> object = a0->f0;
    return static_cast<u32>(func_08B7C830(game, address_of(object->fB0), a1, 2u));
}

// Stores `value` (a2, 1 when zero) into slot `index` (a1) of the words at +0xC4 of the object at *a0 when index < 4.
GT_FUNCTION(0x08B0997Cu, func_08B0997C, Void, (Game &game, Ptr<Object_08B0997C> holder, u32 index, u32 a2)) {
    const u32 value = a2 != 0u ? a2 : 1u;
    if (index >= 4u) {
        return;
    }
    const u32 slot = holder->f0 + index * 4u;
    put(game, slot + 0xC4u, value);
}

} // namespace gt::game
