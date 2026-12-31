// Functions that share the helpers of this file.
#include "gt/globals/08D74.hpp"
#include "gt/types/shared.hpp"
#include "gt/functions/08B6.hpp"
#include "gt/functions/08B8.hpp"
#include "gt/functions/08BE.hpp"
#include "gt/functions/08C0.hpp"
#include "gt/functions/08C3.hpp"
#include "gt/game/typed.hpp"

namespace gt::game {

using namespace structured;

namespace {

// a0 = an object, a1 = a holder whose word 0 is the base, a2 = a value. The token at +0x18 picks the form of the first
// pointer-to-member call: odd -> `*(base + (token >> 1))` is a vtable-ish word, and the function is
// `*(word(that) + word(a0 + 0x14))`; even -> the function is `word(a0 + 0x14)` itself. The `this` is
// `base + (token >> 1)` either way. The answer is kept in s3 and the token at +0x28 repeats the game for the second
// call, whose function is `word(a0 + 0x24)` when even. A temporary is built at sp+4 from a2 with 0x08BE9070 and the
// second call gets (answer + (token >> 1), temporary). Then the temporary's shared block (data - 0xC) is released:
// the singleton 0x08D74FD0 comes back as v0, otherwise 0x08B60804(data - 4, -1) decides and, when that is not
// positive, 0x08B8542C(block, sp) frees it.
void member_call_then_release(Game &game, u32 self, u32 holder, u32 value) {
    GT_FRAME(0x30u);
    const u32 token = word(game, self + 0x18u);
    const u32 base = word(game, holder);
    const u32 adjustment = word(game, self + 0x14u);
    const u32 shifted = static_cast<u32>(static_cast<s32>(token) >> 1);
    const u32 this_argument = base + shifted;
    const u32 target =
        (token & 1u) != 0u ? word(game, word(game, this_argument) + adjustment) : adjustment;
    // `jalr v0`: the callee starts with v0 = its own address, so call_indirect, not call.
    const u32 first = call_pointer(game, target, {this_argument, base, adjustment, token}).v0;
    const u32 next_token = word(game, self + 0x28u);
    const u32 next_shifted = static_cast<u32>(static_cast<s32>(next_token) >> 1);
    const u32 next_target = (next_token & 1u) != 0u
                                ? word(game, word(game, first + next_shifted) + word(game, self + 0x24u))
                                : word(game, self + 0x24u);
    const u32 temporary = frame.at(4u);
    get_string_value(game, temporary, value);
    call_address(game, next_target, {first + next_shifted, temporary});
    const u32 data = word(game, temporary);
    const u32 block = data - 0xCu;
    if (block == &g_empty_string_sentinel) {
    } else {
        const u32 references = exchange_and_add(game, data - 4u, 0xFFFFFFFFu);
        if (static_cast<s32>(references) > 0) {
        } else {
            String_free_block(game, block);
        }
    }
}

} // namespace

GT_FUNCTION(0x08C038E4u, Class_08CCF3F8_call_member_then_release, Void, (Game &game, Ptr<Object_08C038E4> self, u32 holder, u32 value)) {
    member_call_then_release(game, self, holder, value);
}

GT_FUNCTION(0x08C06220u, Class_08CCF460_call_member_then_release, Void, (Game &game, Ptr<Object_08C038E4> self, u32 holder, u32 value)) {
    member_call_then_release(game, self, holder, value);
}

GT_FUNCTION(0x08C07C6Cu, Class_08CCF658_call_member_then_release, Void, (Game &game, Ptr<Object_08C038E4> self, u32 holder, u32 value)) {
    member_call_then_release(game, self, holder, value);
}

GT_FUNCTION(0x08C09090u, Class_08CCF820_call_member_then_release, Void, (Game &game, Ptr<Object_08C038E4> self, u32 holder, u32 value)) {
    member_call_then_release(game, self, holder, value);
}

GT_FUNCTION(0x08C37434u, Class_08CD5648_call_member_then_release, Void, (Game &game, Ptr<Object_08C038E4> self, u32 holder, u32 value)) {
    member_call_then_release(game, self, holder, value);
}

} // namespace gt::game
