// Structured rewrites of functions from 08AD8464 on, in address order (each was a register-style body before; same address, same behaviour).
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

// Repeatedly calls 0x08AD85F0(current, needle, 0x08C9089C, 0x08C908A0) while the byte at the result is non-zero and the byte
// at `needle` is zero; answers the last result with its first byte in v1.
void func_08AD8754(Runtime &rt, AllegrexContext &ctx) {
    const u32 needle = argument(ctx, 1);
    u32 current = argument(ctx, 0);
    u32 byte = 0u;
    for (;;) {
        current = call(rt, ctx, 0x08AD85F0u, {current, needle, 0x08C9089Cu, 0x08C908A0u});
        byte = static_cast<u32>(s8_at(rt, current));
        if (byte == 0u) break;
        byte = static_cast<u32>(s8_at(rt, needle));
        if (byte != 0u) break;
    }
    give_pair(ctx, current, byte);
}

// Records `amount` in the entry `record` (pointer at +0, counter at +4): when both the pointer and the out-slot `out` are
// set, stores pointer + counter through `out` and passes it to 0x08B36018; then adds `amount` to the counter (v0 = counter).
void func_08AD8F88(Runtime &rt, AllegrexContext &ctx) {
    const u32 record = argument(ctx, 0);
    const u32 out = argument(ctx, 1);
    const u32 amount = argument(ctx, 2);
    GuestFrame frame(ctx, 0x10u);
    const u32 base = word(rt, record);
    give(ctx, base);
    if (base != 0u && out != 0u) {
        const u32 value = base + word(rt, record + 4u);
        put(rt, out, value);
        call(rt, ctx, 0x08B36018u, {value, 0u, 0u, out});
    }
    const u32 counter = word(rt, record + 4u) + amount;
    put(rt, record + 4u, counter);
    give(ctx, counter);
}

// Allocates a block descriptor for handle -1 (a = buffer, b = size, c = arg) and answers what 0x08ADA094 returns.
void func_08ADA488(Runtime &rt, AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x10u);
    call(rt, ctx, 0x08ADA094u, {0xFFFFFFFFu, argument(ctx, 0), argument(ctx, 1), argument(ctx, 2)});
}

// Looks up the record for 0x08C90C4C with 0x08AD9E74; rounds its +0x1C up to a multiple of `step` and +0x20 less that
// growth down to a multiple of `round`, storing step/round/aligned/base at +0x30/+0x34/+0x28/+0x2C.
void func_08ADA644(Runtime &rt, AllegrexContext &ctx) {
    const u32 step = argument(ctx, 1);
    const u32 round = argument(ctx, 2);
    GuestFrame frame(ctx, 0x10u);
    const u32 record = call(rt, ctx, 0x08AD9E74u, {argument(ctx, 0), 0x08C90C4Cu});
    if (record == 0u) return;
    const u32 offset = word(rt, record + 0x1Cu);
    u32 aligned = offset;
    if (static_cast<s32>(step) > 0) aligned = static_cast<u32>(quotient(static_cast<s32>(offset + step - 1u), static_cast<s32>(step))) * step;
    u32 base = word(rt, record + 0x20u) - (aligned - offset);
    if (static_cast<s32>(round) > 0) base = static_cast<u32>(quotient(static_cast<s32>(base), static_cast<s32>(round))) * round;
    put(rt, record + 0x34u, round);
    put(rt, record + 0x28u, aligned);
    put(rt, record + 0x2Cu, base);
    put(rt, record + 0x30u, step);
    give(ctx, base);
}

// Looks up the holder for 0x08C90C74 with 0x08AD9E74; clamps `amount` (argument 1) to 0..0x08ADAA90(object) and, when
// positive, advances the holder's +0x38 cursor (wrapped by +0x2C) and +0x40 total under 0x08AEB808/0x08AEB82C.
void func_08ADA778(Runtime &rt, AllegrexContext &ctx) {
    const u32 object = argument(ctx, 0);
    u32 amount = argument(ctx, 1);
    GuestFrame frame(ctx, 0x10u);
    const u32 holder = call(rt, ctx, 0x08AD9E74u, {object, 0x08C90C74u});
    give(ctx, 0u);
    if (holder == 0u) return;
    const s32 limit = static_cast<s32>(call(rt, ctx, 0x08ADAA90u, {object}));
    if (static_cast<s32>(amount) < limit) {
        if (static_cast<s32>(amount) < 0) amount = 0u;
    } else {
        const s32 upper = static_cast<s32>(call(rt, ctx, 0x08ADAA90u, {object}));
        if (upper >= 0) amount = static_cast<u32>(upper);
        else amount = 0u;
    }
    give(ctx, amount);
    if (static_cast<s32>(amount) <= 0) return;
    call(rt, ctx, 0x08AEB808u);
    const u32 period = word(rt, holder + 0x2Cu);
    u32 cursor = word(rt, holder + 0x38u) + amount;
    if (!(static_cast<s32>(cursor) < static_cast<s32>(period))) {
        cursor -= period;
        while (!(static_cast<s32>(cursor) < static_cast<s32>(period))) cursor -= period;
    }
    const u32 total = word(rt, holder + 0x40u) + amount;
    put(rt, holder + 0x38u, cursor);
    put(rt, holder + 0x40u, total);
    call(rt, ctx, 0x08AEB82Cu);
    give(ctx, amount);
}

// Copies `count` bytes from `source` into the buffer 0x08AD9E74 gives for (owner, 0x08C90CDC) in chunks (0x08ADA968 /
// 0x08B79A88, reported with 0x08ADA778), setting the buffer's +0x15 byte after each chunk; answers the bytes copied.
void func_08ADABE0(Runtime &rt, AllegrexContext &ctx) {
    const u32 owner = argument(ctx, 0);
    const u32 source = argument(ctx, 1);
    const u32 count = argument(ctx, 2);
    GuestFrame frame(ctx, 0x20u);
    const u32 buffer = call(rt, ctx, 0x08AD9E74u, {owner, 0x08C90CDCu});
    give(ctx, 0u);
    if (buffer == 0u) return;
    u32 done = 0u;
    give(ctx, 0u);
    if (static_cast<s32>(count) <= 0) return;
    do {
        const u32 available = call(rt, ctx, 0x08ADAAC8u, {owner});
        const u32 remaining = count - done;
        u32 chunk = remaining;
        if (!(static_cast<s32>(remaining) < static_cast<s32>(available)))
            chunk = call(rt, ctx, 0x08ADAAC8u, {owner});
        if (static_cast<s32>(chunk) <= 0) break;
        const u32 storage = call(rt, ctx, 0x08ADA968u, {owner});
        call(rt, ctx, guest::memcpy, {storage, source + done, chunk});
        done += chunk;
        call(rt, ctx, 0x08ADA778u, {owner, chunk});
        put8(rt, buffer + 0x15u, 1u);
    } while (static_cast<s32>(done) < static_cast<s32>(count));
    give(ctx, done);
}

// Rebuilds the list header at 0x08D40628 for `object`: clears 0x4C bytes, runs 0x08AD8960(object, 0x08C90D6C, header + 8,
// 0x40), allocates count * 0x1A8 with 0x08AD84B4 and, when non-null, links both cells and calls 0x08AD8C18; v0 = 1 on link.
void func_08ADB3E8(Runtime &rt, AllegrexContext &ctx) {
    const u32 object = argument(ctx, 0);
    GuestFrame frame(ctx, 0x10u);
    const u32 header = 0x08D40628u;
    call(rt, ctx, guest::memset, {header, 0u, 0x4Cu});
    call(rt, ctx, 0x08AD8960u, {object, 0x08C90D6Cu, header + 8u, 0x40u});
    const u32 count = word(rt, header + 8u);
    const u32 block = call(rt, ctx, 0x08AD84B4u, {count * 0x1A8u, 1u});
    put(rt, header + 4u, block);
    u32 linked = 0u;
    if (block != 0u) {
        const u32 first = header + 0x1Cu;
        const u32 second = header + 0xCu;
        put(rt, second + 8u, 0xFFFFFFFFu);
        put(rt, second + 0xCu, 0u);
        put(rt, first + 4u, first);
        put(rt, first + 8u, 0xFFFFFFFFu);
        put(rt, first + 0xCu, 0u);
        put(rt, second + 4u, second);
        put(rt, header + 0x1Cu, first);
        put(rt, header + 0xCu, second);
        call(rt, ctx, 0x08AD8C18u, {first, block, count, 0x1A8u});
        give(ctx, 1u);
        put(rt, header, 1u);
        linked = 1u;
    }
    give(ctx, linked);
}

} // namespace st_08AD8464
} // namespace gt::game

GT_DECOMP(0x08AD8464u, gt::game::st_08AD8464::func_08AD8464, gt::ReturnKind::Word);
GT_DECOMP(0x08AD8754u, gt::game::st_08AD8464::func_08AD8754, gt::ReturnKind::Word);
GT_DECOMP(0x08AD8F88u, gt::game::st_08AD8464::func_08AD8F88, gt::ReturnKind::Word);
GT_DECOMP(0x08ADA488u, gt::game::st_08AD8464::func_08ADA488, gt::ReturnKind::Word);
GT_DECOMP(0x08ADA644u, gt::game::st_08AD8464::func_08ADA644, gt::ReturnKind::Word);
GT_DECOMP(0x08ADA778u, gt::game::st_08AD8464::func_08ADA778, gt::ReturnKind::Word);
GT_DECOMP(0x08ADABE0u, gt::game::st_08AD8464::func_08ADABE0, gt::ReturnKind::Word);
GT_DECOMP(0x08ADB3E8u, gt::game::st_08AD8464::func_08ADB3E8, gt::ReturnKind::Word);
