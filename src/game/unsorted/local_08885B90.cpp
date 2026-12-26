// Functions that share the helpers of this file.
#include "gt/functions/0888.hpp"
#include "gt/functions/08AF.hpp"
#include "gt/functions/08B6.hpp"
#include "gt/game/typed.hpp"

namespace gt::game {

using namespace structured;

namespace {

bool release_string(Game &game, u32 text, u32 empty, u32 free_function, u32 scratch) {
    const u32 block = text - 0xCu;
    if (block == empty) return false;
    if (static_cast<s32>(func_08B60804(game, text - 4u, 0xFFFFFFFFu)) <= 0)
        call_address(game, free_function, {block, scratch});
    return true;
}

bool own_count_down(Game &game, u32 address) {
    const u32 old = word(game, address);
    put(game, address, old - 1u);
    return old == 1u;
}

} // namespace

// 0x08885B90 (a0 = object): destructor; releases the two owned objects, two strings and a shared object.
GT_FUNCTION(0x08885B90u, func_08885B90, Word, (Game &game, u32 self)) {
    constexpr u32 kEmptyRepOther = 0x08D75298u;
    Frame frame(game, 0x20u);
    for (const u32 offset : {0x190u, 0x194u}) {
        const u32 owned = word(game, self + offset);
        if (owned != 0u) {
            const u32 vtable = word(game, owned);
            call_pointer(game, word(game, vtable + 0x2Cu), {owned});
            put(game, self + offset, 0u);
        }
    }
    func_08884B98(game, self);
    release_string(game, word(game, self + 0x188u), kEmptyRepOther, 0x08B93554u, frame.at(1u));
    release_string(game, word(game, self + 0x184u), kEmptyRepOther, 0x08B93554u, frame.at(0u));
    const u32 shared = word(game, self + 0x6Cu);
    if (shared != 0u && own_count_down(game, shared + 4u)) {
        const u32 vtable = word(game, shared);
        call_pointer(game, word(game, vtable + 8u), {shared});
        if (own_count_down(game, shared + 8u)) {
            const u32 again = word(game, shared);
            call_pointer(game, word(game, again + 0xCu), {shared});
        }
    }
    put(game, self + 0x50u, 0x08CC1798u);
    return func_08AF86DC(game, self + 0x50u);
}

} // namespace gt::game
