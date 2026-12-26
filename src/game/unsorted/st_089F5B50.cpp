// Structured rewrites of functions from 089F5B50 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/functions/089F.hpp"
#include "gt/functions/08C0.hpp"
#include "gt/game/typed.hpp"
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_089F5B50 {

using namespace gt::game::structured;

// Constructor of the object at a0: writes the vtable 0x08CC7C38 and the slot +0x38 = 0x08CC7E24, builds the array at
// +0xA8 with 0x08BE5B74, frees it with 0x08A5BC54 when non-empty, then runs the base constructor 0x089D8D30(a0).
void func_089F86F8(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    GuestFrame frame(ctx, 0x20u);
    put(rt, self, 0x08CC7C38u);
    put(rt, self + 0x38u, 0x08CC7E24u);
    const u32 begin = word(rt, self + 0xA8u);
    call(rt, ctx, 0x08BE5B74u, {begin, word(rt, self + 0xACu)});
    const u32 data = word(rt, self + 0xA8u);
    const s32 count = signed_of(word(rt, self + 0xB0u) - data) >> 6;
    const u32 bytes = static_cast<u32>(count) << 6;
    if (data != 0u) call(rt, ctx, 0x08A5BC54u, {data, bytes, 4u});
    call(rt, ctx, 0x089D8D30u, {self});
}

} // namespace st_089F5B50
} // namespace gt::game

namespace gt::game {

using namespace structured;
using namespace st_089F5B50;

// Tail call to 0x089F5B00 with a0 = 1 and a1 = 0xFFFF (a priority of 0xFFFF for group 1).
GT_FUNCTION(0x089F5B50u, func_089F5B50, Word, (Game &game)) {
    return func_089F5B00(game, 1u, 0xFFFFu);
}

// Tail call to 0x089F5DFC with a0 = the word at 0x08CF59C8; v0 holds 0x08CF0000 on entry.
GT_FUNCTION(0x089F5EF4u, func_089F5EF4, Word, (Game &game)) {
    return func_089F5DFC(game, word(game, 0x08CF59C8u));
}

// Tail call to 0x089F63BC with a0 = 1 and a1 = 0xFFFF.
GT_FUNCTION(0x089F65E4u, func_089F65E4, Word, (Game &game)) {
    return func_089F63BC(game, 1u, 0xFFFFu);
}

// Tail call to 0x089F7298 with a0 = the word at 0x08CF59F4; v0 holds 0x08CF0000 on entry.
GT_FUNCTION(0x089F7534u, func_089F7534, Word, (Game &game)) {
    return func_089F7298(game, word(game, 0x08CF59F4u));
}

// Tail call to 0x089F7944 with a0 = 1 and a1 = 0xFFFF.
GT_FUNCTION(0x089F7B08u, func_089F7B08, Word, (Game &game)) {
    return func_089F7944(game, 1u, 0xFFFFu);
}

// Tail call to 0x089F8F9C with a0 = the word at 0x08CF5AB0; v0 holds 0x08CF0000 on entry.
GT_FUNCTION(0x089F9164u, func_089F9164, Word, (Game &game)) {
    return func_089F8F9C(game, word(game, 0x08CF5AB0u));
}

// Forwards to 0x08C0CA90(self + 0xA8, array + index * 64) for the 64-byte element `index` (a1) of the array at self +
// 0xA8; a negative index returns self in v0 without calling.
GT_FUNCTION(0x089F9170u, func_089F9170, Word, (Game &game, u32 self, u32 index)) {
    const u32 offset = index << 6u;
    if (signed_of(index) >= 0) {
        const u32 array = word(game, self + 0xA8u);
        return func_08C0CA90(game, self + 0xA8u, array + offset);
    } else {
        return self;
    }
}

// Picks a field of the record at a0: the word at +0x10 of its first element when it holds exactly one 32-byte element,
// otherwise the word at +0xC.
GT_FUNCTION(0x089FAEC0u, func_089FAEC0, Word, (Game &game, u32 a0)) {
    const u32 first = word(game, a0);
    const u32 end = word(game, a0 + 4u);
    const s32 count = signed_of(end - first) >> 5;
    if (count == 1) return word(game, first + 0x10u);
    else return word(game, a0 + 0xCu);
}

// Tail call to 0x089FC45C with a0 = 1 and a1 = 0xFFFF.
GT_FUNCTION(0x089FC4ACu, func_089FC4AC, Word, (Game &game)) {
    return func_089FC45C(game, 1u, 0xFFFFu);
}

} // namespace gt::game

GT_DECOMP(0x089F86F8u, gt::game::st_089F5B50::func_089F86F8, gt::ReturnKind::Word);
