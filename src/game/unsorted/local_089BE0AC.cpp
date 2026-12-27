// Functions that share the helpers of this file.
#include "gt/types/089B.hpp"
#include "gt/functions/089B.hpp"
#include "gt/functions/08AC.hpp"
#include "gt/functions/08B6.hpp"
#include "gt/functions/08B8.hpp"
#include "gt/game/typed.hpp"


namespace gt::game {

using namespace structured;

namespace {

void release_string(Game &game, u32 data) {
    const u32 rep = data - 12u;
    if (rep == 0x08D74FD0u) return;  // the shared empty string
    if (static_cast<s32>(func_08B60804(game, data - 4u, 0xFFFFFFFFu)) <= 0) func_08B8542C(game, rep);
}

// Creates the object of `size` bytes for `self` (+0), then puts at self+4 the static object guarded by `guard`, built on first use.
u32 make_singleton(Game &game, u32 self, u32 size, void (*init)(Game &, u32), u32 guard, u32 object, u32 vtable) {
    const u32 created = static_cast<u32>(func_08B62344(game, size));
    init(game, created);
    put(game, self, created);
    u32 result = (object + 0x8000u) & 0xFFFF0000u;  // what the address computation leaves in v0
    if (s8_at(game, guard) == 0) {
        result = static_cast<u32>(func_08B6441C(game, guard));
        if (result != 0u) {
            put(game, object, vtable);
            result = static_cast<u32>(func_08B64494(game, guard));
        }
    }
    put(game, self + 4u, object);
    return result;
}

} // namespace

// Reads a string property from `visitor` and hands it to the virtual +0x108 of `self`.
GT_FUNCTION(0x089BE0ACu, func_089BE0AC, Void, (Game &game, Ptr<Object_089BE0AC> self, Ptr<Object_089BE0AC_1> visitor)) {
    Frame frame(game, 0x40u);
    const u32 text = frame.at(4u);
    const u32 descriptor = frame.at(8u);
    const u32 apply = self->f0->f108;
    const Ptr<Object_089BE0AC_table> table = visitor->f0;
    put(game, descriptor + 0x8u, 0xFFFFFFFFu);
    put(game, descriptor + 0x4u, 0x08D74FDCu);
    put(game, descriptor, 0x08CCD9D8u);
    put(game, text, 0x08D74FDCu);
    put(game, descriptor + 0xCu, text);
    high_word_before(game, 0xFFFFFFFFu);
    call_pointer(game, table->f8, {visitor, descriptor, 0x08D74FDCu, table});
    const u32 data = word(game, descriptor + 0x4u);
    put(game, descriptor, 0x08CCD990u);
    release_string(game, data);
    call_address(game, apply, {self, text});
    release_string(game, word(game, text));
}

// Makes the 0xD4-byte object and its static companion, storing both pointers in `self`.
GT_FUNCTION(0x08ACC184u, func_08ACC184, Word, (Game &game, u32 self)) {
    Frame frame(game, 0x10u);
    return make_singleton(game, self, 0xD4u, with_words<func_08ACB73C>, 0x08D77240u, 0x08D77248u, 0x08CD6A70u);
}

// Makes the 0x35C-byte object and its static companion, storing both pointers in `self`.
GT_FUNCTION(0x08ACCA18u, func_08ACCA18, Word, (Game &game, u32 self)) {
    Frame frame(game, 0x10u);
    return make_singleton(game, self, 0x35Cu, with_words<func_08ACC2BC>, 0x08D77250u, 0x08D77258u, 0x08CD6AF8u);
}

} // namespace gt::game
