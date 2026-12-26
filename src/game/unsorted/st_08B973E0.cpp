// Structured rewrites of functions from 08B973E0 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/functions/088B.hpp"
#include "gt/functions/08B3.hpp"
#include "gt/functions/08B6.hpp"
#include "gt/functions/08B8.hpp"
#include "gt/functions/08B9.hpp"
#include "gt/functions/08BA.hpp"
#include "gt/game/typed.hpp"
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {

using namespace structured;

// Returns the value cached at +0x48 of `self`, or else tail-calls the virtual method at slot +0x20.
GT_FUNCTION(0x08B973E0u, func_08B973E0, Word, (Game &game, u32 self)) {
    const u32 cached = word(game, self + 0x48u);
    if (cached != 0u) return cached;
    const u32 table = word(game, self);
    const u32 method = word(game, table + 0x20u);
    return call_pointer(game, method, {self}).v0;
}

// Destructor of an object holding four refcounted handles (+0x28, +0x20, +0x14, +0xC): sets vtable 0x08CC2F78, releases
// them, then tail-calls the base destructor 0x08B64654(self).
GT_FUNCTION(0x08B989A8u, func_08B989A8, Void, (Game &game, u32 self)) {
    {
        Frame frame(game, 0x10u);
        put(game, self, 0x08CC2F78u);
        release_block(game, word(game, self + 0x28u));
        release_block(game, word(game, self + 0x20u));
        release_block(game, word(game, self + 0x14u));
        release_block(game, word(game, self + 0xCu));
    }
    func_08B64654(game, self);
}

// Builds a 0x68-byte object from two shared handles stored at self+0 and self+4: allocates an inner 0x2C-byte object,
// two small holders, a copied pair of handles and a callback holder; destroys the temporaries at the end.
GT_FUNCTION(0x08B99268u, func_08B99268, Void, (Game &game, u32 self)) {
    Frame frame(game, 0x30u);
    const u32 inner = static_cast<u32>(func_08B62344(game, 0x2Cu));
    func_088B11D4(game, inner);
    put(game, inner, 0x08CBFBC8u);
    put(game, frame.at(8u), inner);
    const u32 first = static_cast<u32>(func_08B62344(game, 0x10u));
    put(game, first, 0x08CBFBE0u);
    put(game, first + 4u, 1u);
    put(game, first + 8u, 1u);
    put(game, first + 0xCu, inner);
    put(game, frame.at(0xCu), first);
    func_08B8E380(game, frame.at(0xCu), inner, inner, 1u);
    const u32 holder = word(game, self + 4u);
    const u32 pointer = word(game, self);
    put(game, frame.at(0x14u), holder);
    put(game, frame.at(0x10u), pointer);
    retain_block(game, holder);
    const u32 second = static_cast<u32>(func_08B62344(game, 0x68u));
    func_088B0418(game, second, frame.at(0x10u), frame.at(8u));
    put(game, frame.at(0u), second);
    const u32 third = static_cast<u32>(func_08B62344(game, 0x10u));
    put(game, third + 4u, 1u);
    put(game, third + 0xCu, second);
    put(game, third, 0x08CBFBF8u);
    put(game, third + 8u, 1u);
    put(game, frame.at(4u), third);
    func_08B97820(game, frame.at(4u), second == 0u ? 0u : second + 0x20u, second);
    func_088B0C18(game, word(game, frame.at(0u)));
    release_block(game, word(game, frame.at(4u)));
    release_block(game, word(game, frame.at(0x14u)));
    release_block(game, word(game, frame.at(0xCu)));
}

// Destructor of an object holding four refcounted handles (+0x28, +0x20, +0x14, +0xC): sets vtable 0x08CC2F78, releases
// them, then tail-calls the base destructor 0x08B64654(self).
GT_FUNCTION(0x08B99618u, func_08B99618, Void, (Game &game, u32 self)) {
    {
        Frame frame(game, 0x10u);
        put(game, self, 0x08CC2F78u);
        release_block(game, word(game, self + 0x28u));
        release_block(game, word(game, self + 0x20u));
        release_block(game, word(game, self + 0x14u));
        release_block(game, word(game, self + 0xCu));
    }
    func_08B64654(game, self);
}

// Allocates a 0x14-byte object (0x08B62344) with vtable 0x08CC0DF8, copies words +8, +4, +0xC and the byte at +0x10 of
// `source` into it and returns it.
GT_FUNCTION(0x08B9EB34u, func_08B9EB34, Word, (Game &game, u32 source)) {
    Frame frame(game, 0x10u);
    const u32 object = static_cast<u32>(func_08B62344(game, 0x14u));
    put(game, object, 0x08CC0DF8u);
    const u32 word8 = word(game, source + 8u);
    const u32 word4 = word(game, source + 4u);
    const u32 wordC = word(game, source + 0xCu);
    put(game, object + 8u, word8);
    put(game, object + 4u, word4);
    put(game, object + 0xCu, wordC);
    put8(game, object + 0x10u, u8_at(game, source + 0x10u));
    return object;
}

// Allocates a 0x14-byte object (0x08B62344) with vtable 0x08CC0C28, copies words +0x10, +4, +8 and +0xC of `source`
// into it and returns it.
GT_FUNCTION(0x08B9EC60u, func_08B9EC60, Word, (Game &game, u32 source)) {
    Frame frame(game, 0x10u);
    const u32 object = static_cast<u32>(func_08B62344(game, 0x14u));
    put(game, object, 0x08CC0C28u);
    const u32 word10 = word(game, source + 0x10u);
    const u32 word4 = word(game, source + 4u);
    const u32 word8 = word(game, source + 8u);
    const u32 wordC = word(game, source + 0xCu);
    put(game, object + 0x10u, word10);
    put(game, object + 4u, word4);
    put(game, object + 8u, word8);
    put(game, object + 0xCu, wordC);
    return object;
}

// Allocates a 0x14-byte holder (0x08B62344) with vtable 0x08CC0DF8 for the three words and byte at +0xC of `source`,
// swaps it into *slot and tail-calls the vtable +4 destructor of the old holder if there was one.
GT_FUNCTION(0x08B9EFE8u, func_08B9EFE8, Word, (Game &game, u32, u32 slot, u32 source)) {
    u32 result = 0u;
    u32 old = 0u;
    u32 target = 0u;
    {
        Frame frame(game, 0x10u);
        const u32 object = static_cast<u32>(func_08B62344(game, 0x14u)); result = object;
        put(game, object, 0x08CC0DF8u);
        const u32 first = word(game, source);
        const u32 second = word(game, source + 4u);
        const u32 third = word(game, source + 8u);
        put(game, object + 4u, first);
        put(game, object + 8u, second);
        put(game, object + 0xCu, third);
        put8(game, object + 0x10u, u8_at(game, source + 0xCu));
        old = word(game, slot);
        put(game, slot, object);
        if (old != 0u) {
            target = word(game, word(game, old) + 4u);
        }
    }
    if (old != 0u) return call_address(game, target, {old}).v0;
    return result;
}

// Allocates a 0x14-byte holder (0x08B62344) with vtable 0x08CC0C28 for the four words at `source`, swaps it into *slot
// and tail-calls the vtable +4 destructor of the old holder if there was one.
GT_FUNCTION(0x08B9F138u, func_08B9F138, Word, (Game &game, u32, u32 slot, u32 source)) {
    u32 result = 0u;
    u32 old = 0u;
    u32 target = 0u;
    {
        Frame frame(game, 0x10u);
        const u32 object = static_cast<u32>(func_08B62344(game, 0x14u)); result = object;
        put(game, object, 0x08CC0C28u);
        const u32 first = word(game, source);
        const u32 second = word(game, source + 4u);
        const u32 fourth = word(game, source + 0xCu);
        const u32 third = word(game, source + 8u);
        put(game, object + 8u, second);
        put(game, object + 4u, first);
        put(game, object + 0xCu, third);
        put(game, object + 0x10u, fourth);
        old = word(game, slot);
        put(game, slot, object);
        if (old != 0u) {
            target = word(game, word(game, old) + 4u);
        }
    }
    if (old != 0u) return call_address(game, target, {old}).v0;
    return result;
}

// Sets the vtable of `self` to 0x08CC1488, calls 0x08B9A574(self+0x50, self+0x54, stack buffer), frees the word at +0x50
// if nonzero (0x08B35254) and finally sets vtable 0x08CC1238, also returned in v0.
GT_FUNCTION(0x08BA56ECu, func_08BA56EC, Word, (Game &game, u32 self)) {
    Frame frame(game, 0x20u);
    const u32 first = word(game, self + 0x50u);
    const u32 second = word(game, self + 0x54u);
    put(game, self, 0x08CC1488u);
    func_08B9A574(game, first, second);
    const u32 owned = word(game, self + 0x50u);
    if (owned != 0u) gt_libc_free(game, owned);
    put(game, self, 0x08CC1238u);
    return 0x08CC1238u;
}

} // namespace gt::game
