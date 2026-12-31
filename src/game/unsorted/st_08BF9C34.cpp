// Structured rewrites of functions from 08BF9C34 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/globals/08D74.hpp"
#include "gt/types/08BF.hpp"
#include "gt/functions/08BF.hpp"
#include "gt/game/typed.hpp"
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_08BF9C34 {

using namespace gt::game::structured;

namespace {

// Copies `count` 8-byte elements backward from `end` to `out` (out - 8*(count-1) ... out); returns the lowest address written.
static u32 copy_backward_664(Runtime &rt, u32 end, u32 out, s32 count) {
    for (s32 index = 0; index < count; ++index) {
        out -= 8u;
        end -= 8u;
        const u32 low = word(rt, end);
        const u32 high = word(rt, end + 4u);
        put(rt, out, low);
        put(rt, out + 4u, high);
    }
    return out;
}

// Picks the function pointer at a pointer-to-member `adjust`/`function` applied to `object`: odd `adjust` selects a virtual
// entry from the vtable at word(object + (adjust >> 1)) offset by `function`, otherwise `function` is the plain address.
static u32 member_function_664(Runtime &rt, u32 object, u32 adjust, u32 function) {
    const u32 target = object + static_cast<u32>(signed_of(adjust) >> 1);
    if ((adjust & 1u) != 0u) return word(rt, word(rt, target) + function);
    return function;
}

// Releases the reference-counted string whose characters start at `text`; the shared empty string (header 0x08D74FD0) is left
// alone. `scratch` is the stack slot the free routine takes.
static void release_string_664(Runtime &rt, AllegrexContext &ctx, u32 text, u32 scratch) {
    const u32 header = text - 0xCu;
    if (header == &g_empty_string_sentinel) return;
    if (signed_of(call(rt, ctx, 0x08B60804u, {text - 4u, 0xFFFFFFFFu})) <= 0) {
        call(rt, ctx, 0x08B8542Cu, {header, scratch});
    }
}

} // namespace

} // namespace st_08BF9C34
} // namespace gt::game

namespace gt::game {

using namespace structured;
using namespace st_08BF9C34;

// Tail-calls virtual slot +0x38 of the object at a0.
GT_FUNCTION(0x08BFD3F0u, func_08BFD3F0, Word, (Game &game, Ptr<Object_08BFD3F0> object)) {
    const Ptr<Object_08BFD3F0_table> table = object->method_table;
    const u32 target = table->target;
    low_word_before(game, table);
    return call_address(game, target, {object}).v0;
}

} // namespace gt::game
