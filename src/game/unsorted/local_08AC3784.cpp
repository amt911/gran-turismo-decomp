// Functions that share the helpers of this file.
#include "gt/types/shared.hpp"
#include "gt/functions/08AC.hpp"
#include "gt/game/typed.hpp"

namespace gt::game {

using namespace structured;

namespace {

void release_member(Game &game, u32 self) {
    const u32 object = word(game, self + 4u);
    if (object == 0u) return;
    const u32 target = word(game, word(game, object));
    const u32 argument_value = word(game, self);
    call_pointer(game, target, {object, argument_value});
    put(game, self, 0u);
    put(game, self + 4u, 0u);
}

} // namespace

// ---- 0x08AC3784: byte-identical body to 0x08AC32C4. ----
GT_FUNCTION(0x08AC3784u, release_member_alt, Void, (Game &game, Ptr<Object_08AC3784> self)) {
    GT_FRAME(0x10u);
    release_member(game, self);
}

} // namespace gt::game
