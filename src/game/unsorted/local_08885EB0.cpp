// Functions that share the helpers of this file.
#include "gt/globals/08CBF.hpp"
#include "gt/globals/08CC1.hpp"
#include "gt/types/shared.hpp"
#include "gt/functions/0888.hpp"
#include "gt/functions/08B6.hpp"
#include "gt/game/typed.hpp"

namespace gt::game {

using namespace structured;

namespace {

// Two functions (a0 = this): destructor - vtable word 0x08CC16E8, the base setup 0x0888598C, the object held at +0xC released
// twice (0x08885CEC and 0x08B64654) and the field cleared, then the base vtable word 0x08CBF428.
u32 destroy_held_object(Game &game, u32 self) {
    GT_FRAME(0x10u);
    put(game, self, methods_08CC16E8);
    func_0888598C(game, self);
    const u32 held = word(game, self + 0xCu);
    if (held != 0u) {
        destroy_owned_blocks_and_reference(game, held);
        operator_delete(game, held);
    }
    put(game, self + 0xCu, 0u);
    put(game, self, methods_08CBF428);
    return methods_08CBF428;
}

} // namespace

GT_FUNCTION(0x08885EB0u, Class_08CC16E8_destroy, Word, (Game &game, Ptr<Object_0886AAA4_1> self)) {
    return destroy_held_object(game, self);
}

} // namespace gt::game
