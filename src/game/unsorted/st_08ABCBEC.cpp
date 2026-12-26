// Structured rewrites of functions from 08ABCBEC on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/functions/08AB.hpp"
#include "gt/game/typed.hpp"
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_08ABCBEC {

using namespace gt::game::structured;

// Calls the function of every node of the list (a0) with its argument; a node is {function, argument, next}.
void func_08ABD144(Runtime &rt, AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x10u);
    for (u32 node = argument(ctx, 0); node != 0u; node = word(rt, node + 8u)) {
        const u32 function = word(rt, node);
        call_pointer(rt, ctx, function, {word(rt, node + 4u)});
    }
}

} // namespace st_08ABCBEC
} // namespace gt::game

namespace gt::game {

using namespace structured;
using namespace st_08ABCBEC;

// Tail-calls the virtual +0x24 of *holder with (object, holder, low byte of flag) when both holder and *holder are set.
GT_FUNCTION(0x08ABCBECu, func_08ABCBEC, Void, (Game &game, u32 holder, u32 a1)) {
    const u32 flag = a1 & 0xFFu;
    if (holder == 0u) return;
    const u32 object = word(game, holder);
    if (object == 0u) return;
    const u32 table = word(game, object);
    const u32 method = word(game, table + 0x24u);
    call_address(game, method, {object, holder, flag});
}

// Tail-calls the virtual +0x40 of the global object at 0x08CFFAAC with the low byte of the argument.
GT_FUNCTION(0x08ABCE94u, func_08ABCE94, Word, (Game &game, u32 a0)) {
    const u32 value = a0 & 0xFFu;
    const u32 object = word(game, 0x08CFFAACu);
    const u32 table = word(game, object);
    low_word_before(game, table);
    return call_address(game, word(game, table + 0x40u), {object, value}).v0;
}

// Tail-calls the virtual +0x28 of the object (a0).
GT_FUNCTION(0x08ABCFA8u, func_08ABCFA8, Word, (Game &game, u32 object)) {
    const u32 table = word(game, object);
    low_word_before(game, table);
    return call_address(game, word(game, table + 0x28u), {object}).v0;
}

// Passes on to 0x08ABE53C with the first argument (a0) sign-extended to 64 bits; a1 and a2 move up one place.
GT_FUNCTION(0x08ABE38Cu, func_08ABE38C, Word, (Game &game, u32 value, u32 second, u32 third)) {
    const u32 sign = static_cast<u32>(signed_of(value) >> 31);
    return func_08ABE53C(game, value, sign, second, third);
}

// func_08ABE3A4 for a 32-bit number: sign-extends a0 to 64 bits and moves the other four arguments up one place.
GT_FUNCTION(0x08ABE514u, func_08ABE514, Void, (Game &game, u32 value, u32 group, u32 decimals, u32 buffer, u32 size)) {
    const u32 sign = static_cast<u32>(signed_of(value) >> 31);
    func_08ABE3A4(game, value, sign, group, decimals, buffer, size);
}

// Passes on to 0x08ABE53C with the first argument (a0) sign-extended to 64 bits; a1 and a2 move up one place.
GT_FUNCTION(0x08ABE760u, func_08ABE760, Void, (Game &game, u32 value, u32 second, u32 third)) {
    const u32 sign = static_cast<u32>(signed_of(value) >> 31);
    func_08ABE53C(game, value, sign, second, third);
}

// Tail-calls the virtual +8 of the member object at +0x58, if there is one.
GT_FUNCTION(0x08ABFA18u, func_08ABFA18, Word, (Game &game, u32 a0)) {
    const u32 object = word(game, a0 + 0x58u);
    if (object == 0u) return object;
    const u32 table = word(game, object);
    low_word_before(game, table);
    return call_address(game, word(game, table + 8u), {object}).v0;
}

// Tail-calls the virtual +0xC of the member object at +0x58, if there is one.
GT_FUNCTION(0x08ABFA3Cu, func_08ABFA3C, Word, (Game &game, u32 a0)) {
    const u32 object = word(game, a0 + 0x58u);
    if (object == 0u) return object;
    const u32 table = word(game, object);
    low_word_before(game, table);
    return call_address(game, word(game, table + 0xCu), {object}).v0;
}

// Calls the virtuals +0x48 and +0x44 of the object (a0), then ends in its virtual +0x28 with the float argument (f12).
GT_FUNCTION(0x08ABFA60u, func_08ABFA60, Void, (Game &game, u32 object, float value)) {
    u32 method = 0u;
    {
        Frame frame(game, 0x20u);
        call_virtual(game, object, 0x48u, {object});
        call_virtual(game, object, 0x44u, {object});
        method = word(game, word(game, object) + 0x28u);
    }
    call_address(game, method, {object}, {value});
}

// Tail-calls the virtual +0xC of the object (a0).
GT_FUNCTION(0x08ABFBD8u, func_08ABFBD8, Word, (Game &game, u32 object)) {
    const u32 table = word(game, object);
    low_word_before(game, table);
    return call_address(game, word(game, table + 0xCu), {object}).v0;
}

} // namespace gt::game

GT_DECOMP(0x08ABD144u, gt::game::st_08ABCBEC::func_08ABD144, gt::ReturnKind::Word);
