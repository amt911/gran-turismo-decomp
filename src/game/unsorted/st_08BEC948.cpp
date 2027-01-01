// Structured rewrites of functions from 08BEC948 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/globals/08D74.hpp"
#include "gt/types/08BE.hpp"
#include "gt/types/08C0.hpp"
#include "gt/types/shared.hpp"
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
    if (header == &g_empty_string_sentinel) return;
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
GT_FUNCTION(0x08BEC948u, Class_08CCDE50_get_indexed_float_pair, Word, (Game &game, Ptr<Object_08BEC948> self, u32 out, Ptr<Object_08BEC948_2> pointer, u32, u32 prepare_input)) {
    GT_FRAME(0x30u);
    GT_LOCAL(u32, local_0, 0u);
    GT_LOCAL(Object_08BE90D8_1, local_4, 4u);
    const u32 prepared = get_held_integer(game, prepare_input);
    const u32 member = self->member;
    const u32 object = pointer->f0;
    const u32 adjust = self->adjust;
    const Ptr<Object_08BEC948_target> target = object + static_cast<u32>(signed_of(member) >> 1);
    u32 function = adjust;
    if ((member & 1u) != 0u) {
        const u32 entry = target->function_table_offset + adjust;
        function = word(game, entry);
        low_word_before(game, entry);
    }
    const u32 answer = call_address(game, function, {target, member, adjust, function}).v0;
    const u32 second_member = self->second_member;
    const u32 second_offset = self->second_offset;
    const Ptr<Object_08BEC948_second_target> second_target = answer + static_cast<u32>(signed_of(second_member) >> 1);
    const u32 second_function = (second_member & 1u) != 0u ? word(game, second_target->function_table_offset + second_offset) : second_offset;
    const Ptr<Object_08BEC948_pair> pair = call_pointer(game, second_function, {second_target, prepared}).v0;
    local_4.x = bits_of(pair->x);
    local_4.y = bits_of(pair->y);
    make_float_pair_object(game, address_of(local_0), &local_4);
    if (out != address_of(local_0)) gt_core_holder_reset(game, out, local_0);
    return gt_core_holder_destroy(game, &local_0);
}

// Looks up the string at argument 1 in the tree of argument 0 (header at +4, root at +8; node key at +0x10, length at -0xC of
// the text). Returns the last node whose key is not above it, or the header if that node's key differs downwards or none is.
GT_FUNCTION(0x08C00EB8u, find_by_string_key, Word, (Game &game, Ptr<Object_08C00EB8> tree, Ptr<Object_08C00EB8_1> key)) {
    const Ptr<Object_08C00EB8_result> header = address_of(tree->header_node);
    GT_FRAME(0x30u);
    GT_LOCAL(u32, local_0, 0u);
    GT_LOCAL(u32, local_4, 4u);
    Ptr<Object_08C00EB8_result> node = tree->header_node.f4;
    Ptr<Object_08C00EB8_result> best = header;
    if (node != 0u) {
        const Ptr<Object_08838DA8_1> wanted = key->key;
        while (node != 0u) {
            const Ptr<Object_08838DA8_1> node_text = node->node_text;
            const u32 node_length = word(game, node_text - 0xCu);
            const u32 wanted_length = word(game, wanted - 0xCu);
            local_4 = node_length;
            local_0 = wanted_length;
            const u32 common = wanted_length < node_length ? wanted_length : node_length;
            s32 order = signed_of(node_length - wanted_length);
            const s32 compared = signed_of(gt_libc_memcmp(game, node_text, wanted, common));
            if (compared != 0) order = compared;
            if (order < 0) {
                node = node->fC;
            } else {
                best = node;
                node = node->f8;
            }
        }
    }
    Ptr<Object_08C00EB8_result> result = header;
    if (best != header) {
        const Ptr<Object_08838DA8_1> wanted = key->key;
        const u32 wanted_length = word(game, wanted - 0xCu);
        const Ptr<Object_08838DA8_1> best_text = best->node_text;
        const u32 node_length = word(game, best_text - 0xCu);
        local_0 = wanted_length;
        local_4 = node_length;
        const u32 common = wanted_length < node_length ? wanted_length : node_length;
        s32 order = signed_of(wanted_length - node_length);
        const s32 compared = signed_of(gt_libc_memcmp(game, wanted, best_text, common));
        if (compared != 0) order = compared;
        if (order >= 0) result = best;
    }
    return result;
}

} // namespace gt::game
