// Structured rewrites of functions from 08BCCA54 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/types/08BE.hpp"
#include "gt/functions/0896.hpp"
#include "gt/functions/08BE.hpp"
#include "gt/game/typed.hpp"
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_08BCCA54_r311 {

using namespace gt::game::structured;

namespace {

// Copy-constructs the vector of 2-byte elements {begin, end, capacity end} at `vector` from the one at `source`; `copy`
// (0x08BDD8D8 or 0x08BDD910) moves the elements and returns the new end, `scratch` is the callee's 1-byte scratch.
static void copy_vector_r311(Runtime &rt, AllegrexContext &ctx, u32 vector, u32 source, u32 copy, u32 scratch) {
    const u32 source_end = word(rt, source + 4u);
    const u32 source_begin = word(rt, source);
    put(rt, vector + 4u, 0u);
    const s32 count = signed_of(source_end - source_begin) >> 1;
    put(rt, vector, 0u);
    put(rt, vector + 8u, 0u);
    u32 bytes = 0u;
    u32 buffer = 0u;
    if (count != 0) {
        bytes = static_cast<u32>(count) * 2u;
        buffer = call(rt, ctx, guest::malloc, {bytes});
    }
    put(rt, vector + 4u, buffer);
    put(rt, vector, buffer);
    const u32 from = word(rt, source);
    const u32 to = word(rt, source + 4u);
    put(rt, vector + 8u, buffer + bytes);
    const u32 end = call(rt, ctx, copy, {from, to, buffer, scratch});
    put(rt, vector + 4u, end);
}

} // namespace

} // namespace st_08BCCA54_r311
} // namespace gt::game

namespace gt::game {

using namespace structured;
using namespace st_08BCCA54_r311;

// Calls 0x0896A35C with the second argument, zeros, self as its fourth and self+4 as its fifth argument, then returns self.
GT_FUNCTION(0x08BE93ECu, construct_from_rectangle_size, Word, (Game &game, Ptr<Object_08BE93EC> self, u32 value)) {
    {
        GT_FRAME(0x10u);
        get_rectangle_by_mode(game, value, 0u, 0u, address_of(self->f0), address_of(self->f4));
    }
    return self;
}

} // namespace gt::game
