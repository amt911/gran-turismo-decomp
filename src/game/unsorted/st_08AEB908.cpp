// Structured rewrites of functions from 08AEB908 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/functions/08AE.hpp"
#include "gt/functions/08AF.hpp"
#include "gt/game/typed.hpp"
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_08AEB908 {

using namespace gt::game::structured;

// Returns the object address plus 0x20A0 plus (word at +0x2094 + a1) / (word at +0x2098), the unsigned remainder.
void func_08AECFE4(Runtime &rt, AllegrexContext &ctx) {
    const u32 object = argument(ctx, 0);
    const u32 addend = argument(ctx, 1);
    const u32 divisor = word(rt, object + 0x2098u);
    if (divisor == 0u) return;  // the asm breaks before the remainder
    const u32 offset = word(rt, object + 0x2094u) + addend;
    give(ctx, object + static_cast<u32>(remainder(signed_of(offset), signed_of(divisor))) + 0x20A0u);
}

} // namespace st_08AEB908
} // namespace gt::game

namespace gt::game {

using namespace structured;
using namespace st_08AEB908;

// Calls the import 0x08C7AA20(*a0, 1, 0) when a0 is non-null; leaves its result in v0, or v0 untouched.
GT_FUNCTION(0x08AEB908u, func_08AEB908, Void, (Game &game, u32 handle)) {
    Frame frame(game, 0x10u);
    if (handle != 0u) call_address(game, 0x08C7AA20u, {word(game, handle), 1u, 0u});
}

// Calls the import 0x08C7AA08(*a0, 1) when a0 is non-null; leaves its result in v0, or v0 untouched.
GT_FUNCTION(0x08AEB930u, func_08AEB930, Void, (Game &game, u32 handle)) {
    Frame frame(game, 0x10u);
    if (handle != 0u) call_address(game, 0x08C7AA08u, {word(game, handle), 1u});
}

// Asks 0x08AEDA20(0x08C92364, a1) for an object; when it returns one, stores min(a1, 0x4000) (1 when a1 <= 0)
// at its +0x60A4 as a halfword and returns that value, else returns 0.
GT_FUNCTION(0x08AEDBF8u, func_08AEDBF8, Void, (Game &game, u32 a0, u32 count)) {
    Frame frame(game, 0x10u);
    const u32 object = func_08AEDA20(game, a0, 0x08C92364u);
    if (object == 0u) return;
    const u32 value = signed_of(count) <= 0 ? 1u : (signed_of(count) < 0x4000 ? count : 0x4000u);
    put16(game, object + 0x60A4u, value);
}

// Asks 0x08AEDA20(a0, 0) for an object and returns the 64-bit value at its +0x60A8 (0 when there is none).
GT_FUNCTION(0x08AEDCF4u, func_08AEDCF4, DoubleWord, (Game &game, u32 a0)) {
    Frame frame(game, 0x10u);
    const u32 object = func_08AEDA20(game, a0, 0u);
    if (object == 0u) {
        return pair(0u, 0u);
    }
    return pair(word(game, object + 0x60A8u), word(game, object + 0x60ACu));
}

// Clears bit 0 of the byte at +4 of entry a0 (0x38 bytes each) of the table whose pointer is at 0x08D41B6C.
GT_FUNCTION(0x08AEF1A8u, func_08AEF1A8, Void, (Game &game, u32 index)) {
    const u32 entry = word(game, 0x08D41B6Cu) + index * 0x38u;
    const u32 value = u8_at(game, entry + 4u) & ~1u;
    put8(game, entry + 4u, value);
}

// Calls 0x08AEFD90(a0, 0x08C926AC) and returns the word at its result + 0x20 minus the word at + 0x24, or -1 when it
// returns null.
GT_FUNCTION(0x08AF0978u, func_08AF0978, Word, (Game &game, u32 a0)) {
    Frame frame(game, 0x10u);
    const u32 object = func_08AEFD90(game, a0, 0x08C926ACu);
    if (object == 0u) {
        return 0xFFFFFFFFu;
    }
    return word(game, object + 0x20u) - word(game, object + 0x24u);
}

} // namespace gt::game

GT_DECOMP(0x08AECFE4u, gt::game::st_08AEB908::func_08AECFE4, gt::ReturnKind::Word);
