// Structured rewrites of functions from 08A7951C on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/globals/08D74.hpp"
#include "gt/types/08A7.hpp"
#include "gt/functions/08A5.hpp"
#include "gt/functions/08A7.hpp"
#include "gt/functions/08B8.hpp"
#include "gt/game/typed.hpp"
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_08A7951C {

using namespace gt::game::structured;

namespace {

// Drops one reference to the string whose characters are at `data` (header 12 bytes before; the empty one is never freed).
static void release_string_r399(Runtime &rt, AllegrexContext &ctx, u32 data, u32 allocator) {
    const u32 header = data - 0xCu;
    if (header == &g_empty_string_sentinel) return;
    if (signed_of(call(rt, ctx, 0x08B60804u, {data - 4u, 0xFFFFFFFFu})) <= 0) call(rt, ctx, 0x08B8542Cu, {header, allocator});
}

// True when the string at `key` sorts before the string at +0x10 of the map node (shorter length first, then the lengths).
static bool key_before_node_r399(Runtime &rt, AllegrexContext &ctx, u32 key, u32 node) {
    const u32 mine = word(rt, key);
    const u32 length = word(rt, mine - 0xCu);
    const u32 theirs = word(rt, node + 0x10u);
    const u32 their_length = word(rt, theirs - 0xCu);
    const u32 shorter = their_length < length ? their_length : length;
    const u32 compared = call(rt, ctx, guest::memcmp, {mine, theirs, shorter});
    return signed_of(compared != 0u ? compared : length - their_length) < 0;
}

} // namespace

} // namespace st_08A7951C
} // namespace gt::game

namespace gt::game {

using namespace structured;
using namespace st_08A7951C;

// Copies the element array of `holder`'s object (virtual +0x7C count, +0x84 get) into a fresh array and passes it to
// `table`'s object virtual +0xCC(owner, count, begin) after a 0x08B856B0 pass; frees the array. Mode 0 (or a count of 0)
// only calls +0xCC(owner, 0, 0); any other mode returns 1.
GT_FUNCTION(0x08A7951Cu, Object_call, Void, (Game &game, u32 owner, Ptr<Object_08A7951C_1> table, u32 mode, Ptr<Object_08A7951C_3> holder)) {
    GT_FRAME(0x50u);
    GT_LOCAL(u32, array, 4u);
    GT_LOCAL(u32[4], spare, 8u);
    if (mode == 0u) {
        u32 object = table->f0;
        if (object == 0u) gt_core_null_object_check(game);
        call_virtual(game, object, 0xCCu, {object, owner, 0u, 0u});
        return;
    }
    if (mode != 1u) {
        return;
    }
    const u32 source = holder->source;
    if (source == 0u) gt_core_null_object_check(game);
    const u32 count = call_virtual(game, source, 0x7Cu, {source}).v0;
    if (count == 0u) {
        u32 object = table->f0;
        if (object == 0u) gt_core_null_object_check(game);
        call_virtual(game, object, 0xCCu, {object, owner, 0u, 0u});
        return;
    }
    const u32 bytes = count << 2;
    spare[1] = 0u;
    spare[2] = 0u;
    spare[3] = 0u;
    const u32 base = allocate_memory(game, bytes, 4u);
    spare[3] = base + bytes;
    spare[1] = base;
    spare[2] = base;
    Holder_make_empty(game, address_of(array));
    fill_with_holder_copies(game, base, count, &array);
    gt_core_holder_destroy(game, &array);
    const u32 begin = spare[1];
    spare[2] = begin + bytes;
    for (u32 index = 0u; index != count; ++index) {
        const u32 element = begin + index * 4u;
        u32 current = holder->source;
        if (current == 0u) {
            gt_core_null_object_check(game);
            current = holder->source;
        }
        call_virtual(game, current, 0x84u, {address_of(spare[0]), current, index});
        if (element != address_of(spare[0])) gt_core_holder_reset(game, element, spare[0]);
        gt_core_holder_destroy(game, &spare[0]);
    }
    u32 target = table->f0;
    if (target == 0u) gt_core_null_object_check(game);
    call_virtual(game, target, 0xCCu, {target, owner, count, begin});
    destroy_holder_range(game, spare[1], spare[2], frame.at(0u));
    const u32 start = spare[1];
    if (start == 0u) {
        return;
    }
    free_memory(game, start);
}

} // namespace gt::game
