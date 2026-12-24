// Structured rewrites of functions from 08BEC948 on, in address order (each was a register-style body before; same address, same behaviour).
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

// Prepares through 0x08AA2A30(t0), makes two virtual calls from the self tables at +0x14/+0x18 and +0x1C/+0x20, copies the
// float pair the second returns into a stack holder, calls 0x08BE90D8(sp, sp+4), resets out from sp unless out == sp and
// destroys the stack holder.
void func_08BEC948(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    const u32 out = argument(ctx, 1);
    const u32 pointer = argument(ctx, 2);
    GuestFrame frame(ctx, 0x30u);
    const u32 prepared = call(rt, ctx, 0x08AA2A30u, {argument(ctx, 4)});
    const u32 member = word(rt, self + 0x18u);
    const u32 object = word(rt, pointer);
    const u32 adjust = word(rt, self + 0x14u);
    const u32 target = object + static_cast<u32>(signed_of(member) >> 1);
    const u32 function = (member & 1u) != 0u ? word(rt, word(rt, target) + adjust) : adjust;
    const u32 answer = call(rt, ctx, function, {target, member, adjust, function});
    const u32 second_member = word(rt, self + 0x20u);
    const u32 second_offset = word(rt, self + 0x1Cu);
    const u32 second_target = answer + static_cast<u32>(signed_of(second_member) >> 1);
    const u32 second_function = (second_member & 1u) != 0u ? word(rt, word(rt, second_target) + second_offset) : second_offset;
    const u32 pair = call(rt, ctx, second_function, {second_target, prepared});
    put_float(rt, frame.at(4u), float_at(rt, pair));
    put_float(rt, frame.at(8u), float_at(rt, pair + 4u));
    call(rt, ctx, 0x08BE90D8u, {frame.at(0u), frame.at(4u)});
    if (out != frame.at(0u)) call(rt, ctx, guest::holder_reset, {out, word(rt, frame.at(0u))});
    call(rt, ctx, guest::holder_destroy, {frame.at(0u)});
}

// Looks up the string at argument 1 in the tree of argument 0 (header at +4, root at +8; node key at +0x10, length at -0xC of
// the text). Returns the last node whose key is not above it, or the header if that node's key differs downwards or none is.
void func_08C00EB8(Runtime &rt, AllegrexContext &ctx) {
    const u32 tree = argument(ctx, 0);
    const u32 key = argument(ctx, 1);
    const u32 header = tree + 4u;
    GuestFrame frame(ctx, 0x30u);
    u32 node = word(rt, tree + 8u);
    u32 best = header;
    if (node != 0u) {
        const u32 wanted = word(rt, key);
        while (node != 0u) {
            const u32 node_text = word(rt, node + 0x10u);
            const u32 node_length = word(rt, node_text - 0xCu);
            const u32 wanted_length = word(rt, wanted - 0xCu);
            put(rt, frame.at(4u), node_length);
            put(rt, frame.at(0u), wanted_length);
            const u32 common = wanted_length < node_length ? wanted_length : node_length;
            s32 order = signed_of(node_length - wanted_length);
            const s32 compared = signed_of(call(rt, ctx, guest::memcmp, {node_text, wanted, common}));
            if (compared != 0) order = compared;
            if (order < 0) {
                node = word(rt, node + 0xCu);
            } else {
                best = node;
                node = word(rt, node + 8u);
            }
        }
    }
    u32 result = header;
    if (best != header) {
        const u32 wanted = word(rt, key);
        const u32 wanted_length = word(rt, wanted - 0xCu);
        const u32 best_text = word(rt, best + 0x10u);
        const u32 node_length = word(rt, best_text - 0xCu);
        put(rt, frame.at(0u), wanted_length);
        put(rt, frame.at(4u), node_length);
        const u32 common = wanted_length < node_length ? wanted_length : node_length;
        s32 order = signed_of(wanted_length - node_length);
        const s32 compared = signed_of(call(rt, ctx, guest::memcmp, {wanted, best_text, common}));
        if (compared != 0) order = compared;
        if (order >= 0) result = best;
    }
    give(ctx, result);
}

} // namespace st_08BEC948
} // namespace gt::game

GT_DECOMP(0x08BEC948u, gt::game::st_08BEC948::func_08BEC948, gt::ReturnKind::Word);
GT_DECOMP(0x08C00EB8u, gt::game::st_08BEC948::func_08C00EB8, gt::ReturnKind::Word);
