// Structured rewrites of functions from 08AEC8C0 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/functions/08AD.hpp"
#include "gt/functions/08AE.hpp"
#include "gt/game/typed.hpp"
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {

using namespace structured;

// Shifts the argument registers down (a2 = a1, a3 = a2, t0 = a3, t2 = t0, t3 = t1), zeroes a1 and t1, puts -1 on the
// stack, and calls 0x08AED688 with all eight argument registers set.
GT_FUNCTION(0x08AED98Cu, func_08AED98C, Word, (Game &game, u32 arg0, u32 arg1, u32 arg2, u32 arg3, u32 arg4, u32 arg5)) {
    Frame frame(game, 0x20u);
    put(game, frame.at(0u), 0xFFFFFFFFu);
    return func_08AED688(game, arg0, 0u, arg1, arg2, arg3, 0u, arg4, arg5);
}

// When 0x08D41AD0 + 0x4DC is set, tears down the sound session: stops the handle +0x4EC (0x08C7AA08 / 0x08C7A9D8 /
// 0x08C7AAA0, clearing +0x4E8), closes the handles +0x4FC..+0x4F0 (0x08C7A9C8 / 0x08C7A9E0) and frees +0x500 (0x08AD85C8);
// then zeroes the 8 words at +0x514 and returns that address.
GT_FUNCTION(0x08AEE490u, func_08AEE490, Void, (Game &game)) {
    constexpr u32 kBlock = 0x08D41AD0u;
    Frame frame(game, 0x10u);
    if (word(game, kBlock + 0x4DCu) == 0u) {
        return;
    }
    if (signed_of(word(game, kBlock + 0x4ECu)) >= 0) {
        put(game, kBlock + 0x4E8u, 0u);
        call_address(game, 0x08C7AA08u, {word(game, kBlock + 0x4F0u), 1u});
        call_address(game, 0x08C7A9D8u, {word(game, kBlock + 0x4ECu), 0u});
        call_address(game, 0x08C7AAA0u, {word(game, kBlock + 0x4ECu)});
        put(game, kBlock + 0x4ECu, 0xFFFFFFFFu);
    }
    if (signed_of(word(game, kBlock + 0x4FCu)) >= 0) {
        call_address(game, 0x08C7A9C8u, {word(game, kBlock + 0x4FCu)});
        put(game, kBlock + 0x4FCu, 0xFFFFFFFFu);
    }
    if (signed_of(word(game, kBlock + 0x4F8u)) >= 0) {
        call_address(game, 0x08C7A9E0u, {word(game, kBlock + 0x4F8u)});
        put(game, kBlock + 0x4F8u, 0xFFFFFFFFu);
    }
    if (signed_of(word(game, kBlock + 0x4F4u)) >= 0) {
        call_address(game, 0x08C7A9E0u, {word(game, kBlock + 0x4F4u)});
        put(game, kBlock + 0x4F4u, 0xFFFFFFFFu);
    }
    if (signed_of(word(game, kBlock + 0x4F0u)) >= 0) {
        call_address(game, 0x08C7A9E0u, {word(game, kBlock + 0x4F0u)});
        put(game, kBlock + 0x4F0u, 0xFFFFFFFFu);
    }
    if (word(game, kBlock + 0x500u) != 0u) {
        func_08AD85C8(game, word(game, kBlock + 0x500u));
        put(game, kBlock + 0x500u, 0u);
    }
    const u32 cleared = kBlock + 0x514u;
    put(game, cleared, 0u);
    put(game, cleared + 4u, 0u);
    put(game, cleared + 8u, 0u);
    put(game, cleared + 0xCu, 0u);
    put(game, cleared + 0x10u, 0u);
    put(game, cleared + 0x14u, 0u);
    put(game, cleared + 0x18u, 0u);
    put(game, cleared + 0x1Cu, 0u);
}

// Polls the word at a0 up to ten times, calling 0x08C7A988(100000) between polls; returns the word when it turns non-zero,
// else the last wait's answer.
GT_FUNCTION(0x08AEE6E0u, func_08AEE6E0, Void, (Game &game, u32 pointer)) {
    Frame frame(game, 0x10u);
    for (u32 tries = 0u;;) {
        const u32 value = word(game, pointer);
        ++tries;
        if (value != 0u) {
            return;
        }
        call_address(game, 0x08C7A988u, {100000u});
        if (tries >= 10u) return;
    }
}

} // namespace gt::game
