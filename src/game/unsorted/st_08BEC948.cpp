// Structured rewrites of functions from 08BEC948 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/functions/08A5.hpp"
#include "gt/functions/08AA.hpp"
#include "gt/functions/08B3.hpp"
#include "gt/functions/08BE.hpp"
#include "gt/functions/08C0.hpp"
#include "gt/game/typed.hpp"
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_08BEC948 {

using namespace gt::game::structured;

namespace {

// Picks the function pointer at a pointer-to-member `adjust`/`function` applied to `object`: odd `adjust` selects a virtual
// entry from the vtable at word(object + (adjust >> 1)) offset by `function`, otherwise `function` is the plain address.
static u32 member_function_r422(Runtime &rt, u32 object, u32 adjust, u32 function) {
    const u32 target = object + static_cast<u32>(signed_of(adjust) >> 1);
    if ((adjust & 1u) != 0u) return word(rt, word(rt, target) + function);
    return function;
}

// Releases the reference-counted string whose characters start at `text`; the shared empty string (header 0x08D74FD0) is left
// alone. `scratch` is the stack slot the free routine takes.
static void release_string_r422(Runtime &rt, AllegrexContext &ctx, u32 text, u32 scratch) {
    const u32 header = text - 0xCu;
    if (header == 0x08D74FD0u) return;
    if (signed_of(call(rt, ctx, 0x08B60804u, {text - 4u, 0xFFFFFFFFu})) <= 0) {
        call(rt, ctx, 0x08B8542Cu, {header, scratch});
    }
}

} // namespace

} // namespace st_08BEC948
} // namespace gt::game

namespace gt::game {

using namespace structured;
using namespace st_08BEC948;

// Prepares through 0x08AA2A30(t0), makes two virtual calls from the self tables at +0x14/+0x18 and +0x1C/+0x20, copies the
// float pair the second returns into a stack holder, calls 0x08BE90D8(sp, sp+4), resets out from sp unless out == sp and
// destroys the stack holder.
GT_FUNCTION(0x08BEC948u, func_08BEC948, Word, (Game &game, u32 self, u32 out, u32 pointer, u32, u32 a4)) {
    Frame frame(game, 0x30u);
    const u32 prepared = func_08AA2A30(game, a4);
    const u32 member = word(game, self + 0x18u);
    const u32 object = word(game, pointer);
    const u32 adjust = word(game, self + 0x14u);
    const u32 target = object + static_cast<u32>(signed_of(member) >> 1);
    const u32 function = (member & 1u) != 0u ? word(game, word(game, target) + adjust) : adjust;
    const u32 answer = call_address(game, function, {target, member, adjust, function}).v0;
    const u32 second_member = word(game, self + 0x20u);
    const u32 second_offset = word(game, self + 0x1Cu);
    const u32 second_target = answer + static_cast<u32>(signed_of(second_member) >> 1);
    const u32 second_function = (second_member & 1u) != 0u ? word(game, word(game, second_target) + second_offset) : second_offset;
    const u32 pair = call_pointer(game, second_function, {second_target, prepared}).v0;
    put_float(game, frame.at(4u), float_at(game, pair));
    put_float(game, frame.at(8u), float_at(game, pair + 4u));
    func_08BE90D8(game, frame.at(0u), frame.at(4u));
    if (out != frame.at(0u)) gt_core_holder_reset(game, out, word(game, frame.at(0u)));
    return gt_core_holder_destroy(game, frame.at(0u));
}

// Looks up the string at argument 1 in the tree of argument 0 (header at +4, root at +8; node key at +0x10, length at -0xC of
// the text). Returns the last node whose key is not above it, or the header if that node's key differs downwards or none is.
GT_FUNCTION(0x08C00EB8u, func_08C00EB8, Word, (Game &game, u32 tree, u32 key)) {
    const u32 header = tree + 4u;
    Frame frame(game, 0x30u);
    u32 node = word(game, tree + 8u);
    u32 best = header;
    if (node != 0u) {
        const u32 wanted = word(game, key);
        while (node != 0u) {
            const u32 node_text = word(game, node + 0x10u);
            const u32 node_length = word(game, node_text - 0xCu);
            const u32 wanted_length = word(game, wanted - 0xCu);
            put(game, frame.at(4u), node_length);
            put(game, frame.at(0u), wanted_length);
            const u32 common = wanted_length < node_length ? wanted_length : node_length;
            s32 order = signed_of(node_length - wanted_length);
            const s32 compared = signed_of(gt_libc_memcmp(game, node_text, wanted, common));
            if (compared != 0) order = compared;
            if (order < 0) {
                node = word(game, node + 0xCu);
            } else {
                best = node;
                node = word(game, node + 8u);
            }
        }
    }
    u32 result = header;
    if (best != header) {
        const u32 wanted = word(game, key);
        const u32 wanted_length = word(game, wanted - 0xCu);
        const u32 best_text = word(game, best + 0x10u);
        const u32 node_length = word(game, best_text - 0xCu);
        put(game, frame.at(0u), wanted_length);
        put(game, frame.at(4u), node_length);
        const u32 common = wanted_length < node_length ? wanted_length : node_length;
        s32 order = signed_of(wanted_length - node_length);
        const s32 compared = signed_of(gt_libc_memcmp(game, wanted, best_text, common));
        if (compared != 0) order = compared;
        if (order >= 0) result = best;
    }
    return result;
}

} // namespace gt::game
