// Functions that share the helpers of this file.
#include "gt/globals/08CC5.hpp"
#include "gt/types/0891.hpp"
#include "gt/functions/0891.hpp"
#include "gt/functions/0892.hpp"
#include "gt/functions/08B6.hpp"
#include "gt/game/typed.hpp"

namespace gt::game {

using namespace structured;

namespace {

u32 call_vtable_in_v0(Game &game, u32 object, u32 slot, std::initializer_list<u32> arguments) {
    u32 answer = 0u;
    u32 method_address = 0u;
    low_word_before(game, word(game, object)); answer = word(game, object);
    method_address = word(game, answer + slot);
    return call_address(game, method_address, arguments).v0;
}

} // namespace

// Class_08CC5DC8_destroy_and_free(self), a destructor: the 13 slots +0x250 .. +0x280 each release their object through its second virtual
// slot and are cleared; then func_08925FF8(self) and a tail jump to operator_delete(self).
GT_FUNCTION(0x0891FE68u, Class_08CC5DC8_destroy_and_free, Void, (Game &game, Ptr<Object_0891FC34_3> self)) {
    GT_FRAME(0x20u);
    self->method_table = pointer_cast<Object_0891C64C_table>(methods_08CC5DC8);
    u32 slot = self;
    for (u32 i = 0u; i != 13u; ++i, slot += 4u) {
        const Ptr<Object_0891FE68_object> object = word(game, slot + 0x250u);
        if (object != 0u) {
            call_vtable_in_v0(game, object, 4u, {object});
            put(game, slot + 0x250u, 0u);
        }
    }
    func_08925FF8(game, pointer_cast<u32>(self));
    frame.close();
    operator_delete(game, self);
}

} // namespace gt::game
