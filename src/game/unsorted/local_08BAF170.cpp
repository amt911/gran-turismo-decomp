// Functions that share the helpers of this file.
#include "gt/types/shared.hpp"
#include "gt/functions/08BA.hpp"
#include "gt/functions/08BD.hpp"
#include "gt/game/typed.hpp"


namespace gt::game {

using namespace structured;

namespace {

// Holds self's shared block (self+0x2C) while it runs the member function kept in self (+0x28 adjustment, +0x30 pointer or
// vtable offset, +0x34 flags: bit 0 = virtual). value is visible at self+0x18 during the call; returns what the call leaves at self+0x1C.
u32 retain_call_release(Game &game, u32 self, u32 value) {
    GT_FRAME(0x10u);
    const u32 owner = word(game, self + 0x2Cu);
    retain_block(game, owner);
    const u32 flags = word(game, self + 0x34u);
    put(game, self + 0x18u, value);
    put8(game, self + 0xEu, 0u);
    put(game, self + 0x1Cu, 0u);
    const u32 base = word(game, self + 0x28u);
    const u32 object = base + static_cast<u32>(signed_of(flags) >> 1);
    u32 target = word(game, self + 0x30u);
    if ((flags & 1u) != 0u) target = word(game, word(game, object) + target);
    high_word_before(game, target);
    call_address(game, target, {object, base, flags});
    put(game, self + 0x18u, 0u);
    const u32 result = word(game, self + 0x1Cu);
    release_block(game, owner);
    return result;
}

} // namespace

// Runs self's stored member function with value in self+0x18 (see retain_call_release).
GT_FUNCTION(0x08BAF170u, invoke_stored_method, Word, (Game &game, Ptr<Object_08BAF170> self, u32 value)) {
    return retain_call_release(game, self, value);
}

// Runs self's stored member function with value in self+0x18 (see retain_call_release).
GT_FUNCTION(0x08BD3824u, invoke_stored_method_with_value, Word, (Game &game, Ptr<Object_08BAF170> self, u32 value)) {
    return retain_call_release(game, self, value);
}

// Runs self's stored member function with value in self+0x18 (see retain_call_release).
GT_FUNCTION(0x08BD696Cu, call_stored_method_retained, Word, (Game &game, Ptr<Object_08BAF170> self, u32 value)) {
    return retain_call_release(game, self, value);
}

// Runs self's stored member function with value in self+0x18 (see retain_call_release).
GT_FUNCTION(0x08BD6F70u, call_stored_method_retained_2, Word, (Game &game, Ptr<Object_08BAF170> self, u32 value)) {
    return retain_call_release(game, self, value);
}

} // namespace gt::game
