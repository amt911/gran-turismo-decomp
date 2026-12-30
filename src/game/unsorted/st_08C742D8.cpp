// Structured rewrites of functions from 08C742D8 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/globals/08CB5.hpp"
#include "gt/types/shared.hpp"
#include "gt/functions/08B3.hpp"
#include "gt/functions/08C7.hpp"
#include "gt/game/typed.hpp"
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_08C742D8 {

using namespace gt::game::structured;

namespace {

// The length word of a string block, 12 bytes before its characters.
static u32 string_length_r196(Runtime &rt, u32 data) { return word(rt, data - 0xCu); }

} // namespace

// Allocates a string block for capacity (a0) and length (a1): a shorter length doubles into the capacity when that is
// larger, big requests are page-rounded and capped at 0x3FFFFFFC; returns 0x08B62344's block with the capacity at +4.
void func_08C74398(Runtime &rt, AllegrexContext &ctx) {
    const u32 capacity = argument(ctx, 0);
    const u32 length = argument(ctx, 1);
    GuestFrame frame(ctx, 0x10u);
    const Saved callers(rt, ctx, frame, {{16u, 0x0u}, {31u, 0x4u}});
    if (capacity > 0x3FFFFFFCu) {
        give(ctx, 0x3FFF0000u);
        call(rt, ctx, 0x08B5ADDCu, {text_08CB585C});
        throw_call(frame, ctx, 0x08B75710u, 0x08C74458u, {});  // runs on into 0x08C74458 if it returns
        return;
    }
    u32 size = capacity;
    if (length < capacity && capacity < length * 2u) size = length * 2u;
    u32 request = size + 0xDu;
    if (size + 0x1Du >= 0x1001u && length < size) {
        size += 0x1000u - ((size + 0x1Du) & 0xFFFu);
        request = size + 0xDu;
        if (size > 0x3FFFFFFCu) {
            size = 0x3FFFFFFCu;
            request = 0x40000009u;
        }
    }
    const u32 block = call(rt, ctx, 0x08B62344u, {request});
    put(rt, block + 4u, size);
    give(ctx, block);
}

} // namespace st_08C742D8
} // namespace gt::game

namespace gt::game {

using namespace structured;
using namespace st_08C742D8;

// Calls guest::strlen(a2) and tail-calls 0x08C752BC with the caller's arguments (a0, a1, a2) and the length as a3.
GT_FUNCTION(0x08C7546Cu, insert_c_string_2, Word, (Game &game, u32 string, u32 position, Ptr<u8> count)) {
    u32 length;
    {
        GT_FRAME(0x10u);
        const Saved callers(game.rt, game.ctx, frame, {{16u, 0x0u}, {17u, 0x4u}, {18u, 0x8u}, {31u, 0xCu}});
        length = gt_libc_strlen(game, count);
    }
    return insert_characters(game, string, position, count, length);
}

} // namespace gt::game

GT_DECOMP(0x08C74398u, gt::game::st_08C742D8::func_08C74398, gt::ReturnKind::Word);
