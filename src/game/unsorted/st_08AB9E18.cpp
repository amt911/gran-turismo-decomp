// Structured rewrites of functions from 08AB9E18 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/functions/08AB.hpp"
#include "gt/game/typed.hpp"
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {

using namespace structured;

// Tail-calls 0x08AB9D48 with (0, 0xFFFF).
GT_FUNCTION(0x08AB9E18u, func_08AB9E18, Word, (Game &game)) {
    return func_08AB9D48(game, 0u, 0xFFFFu);
}

// Tail-calls 0x08AB9D48 with (1, 0xFFFF).
GT_FUNCTION(0x08AB9E24u, func_08AB9E24, Word, (Game &game)) {
    return func_08AB9D48(game, 1u, 0xFFFFu);
}

// Tail-calls 0x08ABA200 with (0, 0xFFFF).
GT_FUNCTION(0x08ABA24Cu, func_08ABA24C, Word, (Game &game)) {
    return func_08ABA200(game, 0u, 0xFFFFu);
}

// Tail-calls 0x08ABA200 with (1, 0xFFFF).
GT_FUNCTION(0x08ABA258u, func_08ABA258, Word, (Game &game)) {
    return func_08ABA200(game, 1u, 0xFFFFu);
}

// Tail-calls 0x08ABA6A4 with (1, 0xFFFF).
GT_FUNCTION(0x08ABA744u, func_08ABA744, Word, (Game &game)) {
    return func_08ABA6A4(game, 1u, 0xFFFFu);
}

// Tail-calls 0x08ABA6A4 with (0, 0xFFFF).
GT_FUNCTION(0x08ABA750u, func_08ABA750, Word, (Game &game)) {
    return func_08ABA6A4(game, 0u, 0xFFFFu);
}

// holder: if *holder is an object, tail-calls its vtable slot +0x34 with the object; otherwise returns 0.
GT_FUNCTION(0x08ABB550u, func_08ABB550, Word, (Game &game, u32 holder)) {
    if (holder == 0u) {
        return 0u;
    }
    const u32 object = word(game, holder);
    if (object == 0u) {
        return 0u;
    }
    const u32 vtable = word(game, object);
    return call_address(game, word(game, vtable + 0x34u), {object}).v0;
}

// Tail-calls 0x08ABB5AC with (1, 0xFFFF).
GT_FUNCTION(0x08ABB5E4u, func_08ABB5E4, Void, (Game &game)) {
    func_08ABB5AC(game, 1u, 0xFFFFu);
}

// holder: if *holder is an object, tail-calls its vtable slot +0x44 with (object, holder); otherwise returns untouched.
GT_FUNCTION(0x08ABB678u, func_08ABB678, Void, (Game &game, u32 holder)) {
    if (holder == 0u) return;
    const u32 object = word(game, holder);
    if (object == 0u) return;
    const u32 vtable = word(game, object);
    call_address(game, word(game, vtable + 0x44u), {object, holder});
}

// (holder, value): if *holder is an object, tail-calls its vtable slot +0x78 with (object, holder, value & 0xFF); otherwise returns untouched.
GT_FUNCTION(0x08ABBEF8u, func_08ABBEF8, Void, (Game &game, u32 holder, u32 a1)) {
    const u32 value = a1 & 0xFFu;
    if (holder == 0u) return;
    const u32 object = word(game, holder);
    if (object == 0u) return;
    const u32 vtable = word(game, object);
    call_address(game, word(game, vtable + 0x78u), {object, holder, value});
}

} // namespace gt::game
