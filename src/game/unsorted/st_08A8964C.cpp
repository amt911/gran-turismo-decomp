// Structured rewrites of functions from 08A8964C on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_08A8964C {

using namespace gt::game::structured;

namespace {

// Drops one reference to the reference-counted string whose characters are at `data` (its header is 0xC bytes before; the
// shared empty string is never freed). `allocator` is the scratch address the free helper may read.
static void release_string_r2083(Runtime &rt, AllegrexContext &ctx, u32 data, u32 allocator) {
    const u32 header = data - 0xCu;
    if (header == 0x08D74FD0u) return;
    if (signed_of(call(rt, ctx, 0x08B60804u, {data - 4u, 0xFFFFFFFFu})) <= 0) call(rt, ctx, 0x08B8542Cu, {header, allocator});
}

// True when the string at `key` sorts before the string at +0x10 of the map node: the shorter length first, then the
// length difference decides.
static bool key_before_node_r2083(Runtime &rt, AllegrexContext &ctx, u32 key, u32 node) {
    const u32 mine = word(rt, key);
    const u32 length = word(rt, mine - 0xCu);
    const u32 theirs = word(rt, node + 0x10u);
    const u32 their_length = word(rt, theirs - 0xCu);
    const u32 shorter = their_length < length ? their_length : length;
    const u32 compared = call(rt, ctx, guest::memcmp, {mine, theirs, shorter});
    return signed_of(compared != 0u ? compared : length - their_length) < 0;
}

} // namespace

// Map assignment under the lock at self + 0x4C: stores `value` in the node of the string `key` in the tree at self + 0xC,
// inserting a node when the key is not there.
void func_08A9CB38(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    const u32 key = argument(ctx, 1);
    const u32 value = argument(ctx, 2);
    GuestFrame frame(ctx, 0x50u);
    call(rt, ctx, guest::heap_lock, {self + 0x4Cu});
    const u32 node = call(rt, ctx, 0x08C2FB58u, {self + 0xCu, key});
    if (self + 0x10u != node) {  // the lower bound is not the end node
        const u32 text = word(rt, key);
        const u32 length = word(rt, text - 0xCu);
        put(rt, frame.at(4u), length);
        const u32 node_text = word(rt, node + 0x10u);
        const u32 node_length = word(rt, node_text - 0xCu);
        put(rt, frame.at(8u), node_length);
        const u32 shorter = node_length < length ? node_length : length;
        s32 order = signed_of(call(rt, ctx, guest::memcmp, {text, node_text, shorter}));
        if (order == 0) order = signed_of(length - node_length);
        if (order >= 0) {
            put(rt, node + 0x14u, value);
            call(rt, ctx, guest::heap_unlock, {self + 0x4Cu});
            return;
        }
    }
    const u32 holder = frame.at(0xCu);
    call(rt, ctx, 0x08B88F44u, {holder, key});
    put(rt, frame.at(0x10u), 0u);
    const u32 fresh = call(rt, ctx, 0x08C2FED8u, {self + 0xCu, node, holder});
    const u32 data = word(rt, holder);
    release_string_r2083(rt, ctx, data, frame.at(0u));
    put(rt, fresh + 0x14u, value);
    call(rt, ctx, guest::heap_unlock, {self + 0x4Cu});
}

} // namespace st_08A8964C
} // namespace gt::game

GT_DECOMP(0x08A9CB38u, gt::game::st_08A8964C::func_08A9CB38, gt::ReturnKind::Word);
