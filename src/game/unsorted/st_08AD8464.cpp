// Structured rewrites of functions from 08AD8464 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/functions/08AD.hpp"
#include "gt/functions/08B7.hpp"
#include "gt/game/typed.hpp"
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_08AD8464 {

using namespace gt::game::structured;

namespace {

// Takes `node` out of the ring it links itself into (a node that links to itself is alone).
static void unlink_node_393(Runtime &rt, u32 node) {
    const u32 first = word(rt, node);
    if (first == node) return;
    const u32 next = word(rt, node + 4u);
    put(rt, first + 4u, next);
    const u32 previous = word(rt, node + 4u);
    put(rt, node + 4u, node);
    put(rt, previous, first);
    put(rt, node, node);
}

// Links the (already unlinked) `node` in before the sentinel `ring`.
static void insert_before_393(Runtime &rt, u32 node, u32 ring) {
    const u32 head = word(rt, ring);
    put(rt, node + 4u, ring);
    put(rt, head + 4u, node);
    const u32 back = word(rt, node + 4u);
    put(rt, node, head);
    put(rt, back, node);
}

} // namespace

// Formats the seven variadic argument registers after `format` with 0x08B373EC into a 0x400-byte buffer on the stack and
// hands the buffer to the function pointer stored at 0x08CDFB30.
void func_08AD8464(Runtime &rt, AllegrexContext &ctx) {
    const u32 format = argument(ctx, 0);
    GuestFrame frame(ctx, 0x430u);
    const u32 arguments = frame.at(0x414u);
    put(rt, arguments, argument(ctx, 1));
    put(rt, arguments + 4u, argument(ctx, 2));
    put(rt, arguments + 8u, argument(ctx, 3));
    put(rt, arguments + 0xCu, argument(ctx, 4));
    put(rt, arguments + 0x10u, argument(ctx, 5));
    put(rt, arguments + 0x14u, argument(ctx, 6));
    put(rt, arguments + 0x18u, argument(ctx, 7));
    call(rt, ctx, 0x08B373ECu, {frame.at(0u), format, arguments});
    const u32 sink = word(rt, 0x08CDFB30u);
    give(ctx, sink);
    call_pointer(rt, ctx, sink, {frame.at(0u)});
}

} // namespace st_08AD8464
} // namespace gt::game

namespace gt::game {

using namespace structured;
using namespace st_08AD8464;

// Allocates a block descriptor for handle -1 (a = buffer, b = size, c = arg) and answers what 0x08ADA094 returns.
GT_FUNCTION(0x08ADA488u, func_08ADA488, Word, (Game &game, u32 a0, u32 a1, u32 a2)) {
    Frame frame(game, 0x10u);
    return func_08ADA094(game, 0xFFFFFFFFu, a0, a1, a2);
}

// Looks up the record for 0x08C90C4C with 0x08AD9E74; rounds its +0x1C up to a multiple of `step` and +0x20 less that
// growth down to a multiple of `round`, storing step/round/aligned/base at +0x30/+0x34/+0x28/+0x2C.
GT_FUNCTION(0x08ADA644u, func_08ADA644, Word, (Game &game, u32 a0, u32 step, u32 round)) {
    Frame frame(game, 0x10u);
    const u32 record = func_08AD9E74(game, a0, 0x08C90C4Cu);
    if (record == 0u) return record;
    const u32 offset = word(game, record + 0x1Cu);
    u32 aligned = offset;
    if (static_cast<s32>(step) > 0) aligned = static_cast<u32>(quotient(static_cast<s32>(offset + step - 1u), static_cast<s32>(step))) * step;
    u32 base = word(game, record + 0x20u) - (aligned - offset);
    if (static_cast<s32>(round) > 0) base = static_cast<u32>(quotient(static_cast<s32>(base), static_cast<s32>(round))) * round;
    put(game, record + 0x34u, round);
    put(game, record + 0x28u, aligned);
    put(game, record + 0x2Cu, base);
    put(game, record + 0x30u, step);
    return base;
}

// Copies `count` bytes from `source` into the buffer 0x08AD9E74 gives for (owner, 0x08C90CDC) in chunks (0x08ADA968 /
// 0x08B79A88, reported with 0x08ADA778), setting the buffer's +0x15 byte after each chunk; answers the bytes copied.
GT_FUNCTION(0x08ADABE0u, func_08ADABE0, Word, (Game &game, u32 owner, u32 source, u32 count)) {
    Frame frame(game, 0x20u);
    const u32 buffer = func_08AD9E74(game, owner, 0x08C90CDCu);
    if (buffer == 0u) return 0u;
    u32 done = 0u;
    if (static_cast<s32>(count) <= 0) return 0u;
    do {
        const u32 available = func_08ADAAC8(game, owner);
        const u32 remaining = count - done;
        u32 chunk = remaining;
        if (!(static_cast<s32>(remaining) < static_cast<s32>(available)))
            chunk = func_08ADAAC8(game, owner);
        if (static_cast<s32>(chunk) <= 0) break;
        const u32 storage = func_08ADA968(game, owner);
        gt_libc_memcpy(game, storage, source + done, chunk);
        done += chunk;
        func_08ADA778(game, owner, chunk);
        put8(game, buffer + 0x15u, 1u);
    } while (static_cast<s32>(done) < static_cast<s32>(count));
    return done;
}

} // namespace gt::game

GT_DECOMP(0x08AD8464u, gt::game::st_08AD8464::func_08AD8464, gt::ReturnKind::Word);
