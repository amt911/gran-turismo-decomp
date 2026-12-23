// Structured rewrites of functions from 08863D8C on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_08863D8C_r44 {

using namespace gt::game::structured;

namespace {

// The counted pair at `slot` (data) / `slot + 4` (count): data stored, the new count retained, the replaced one released, count stored.
static void counted_assign_r44(Runtime &rt, AllegrexContext &ctx, u32 slot, u32 data, u32 counted) {
    put(rt, slot, data);
    if (counted == word(rt, slot + 4u)) return;
    retain_block(rt, ctx, counted);
    release_block(rt, ctx, word(rt, slot + 4u));
    put(rt, slot + 4u, counted);
}

// The original keeps `value` in s0 while it calls, and what its callees leave in guest memory depends on it.
struct HeldInS0_r44 {
    AllegrexContext &context;
    const u32 before;
    HeldInS0_r44(AllegrexContext &ctx, u32 value) : context(ctx), before(ctx.gpr[16]) { context.gpr[16] = value; }
    ~HeldInS0_r44() { context.gpr[16] = before; }
};

} // namespace

// (self, count, x, y, z, w): replaces the counted pairs at self+0x4490 by those 0x08963418 builds from (x+y, z+w), fills a local
// vector with `count` elements of two counted pairs, sets its two extra pairs and moves it into self+0x44A0.
void func_08863D8C(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    const u32 count = argument(ctx, 1);
    const u32 block_x = argument(ctx, 2);
    const u32 block_y = argument(ctx, 3);
    const u32 block_z = argument(ctx, 4);
    const u32 block_w = argument(ctx, 5);
    GuestFrame frame(ctx, 0xC0u);
    const u32 pair = self + 0x4490u;
    if (call(rt, ctx, 0x089624FCu, {pair}) != 0u) return;

    put(rt, frame.at(0x14u), block_x + block_y);
    put(rt, frame.at(0x18u), block_z + block_w);
    call(rt, ctx, 0x08963418u, {frame.at(0x48u), frame.at(0x14u)});
    for (u32 offset = 0u; offset < 0x10u; offset += 8u) {
        const u32 data = word(rt, frame.at(0x48u + offset));
        const u32 counted = word(rt, frame.at(0x4Cu + offset));
        give(ctx, data);
        counted_assign_r44(rt, ctx, pair + offset, data, counted);
    }
    release_block(rt, ctx, word(rt, frame.at(0x54u)));
    release_block(rt, ctx, word(rt, frame.at(0x4Cu)));

    const u32 elements = frame.at(0x58u);
    for (u32 offset = 0x58u; offset <= 0x70u; offset += 4u) put(rt, frame.at(offset), 0u);
    put(rt, frame.at(0x10u), static_cast<u32>(quotient(signed_of(block_z), signed_of(count))));
    const u32 step_x = static_cast<u32>(quotient(signed_of(block_x), signed_of(count)));
    put(rt, frame.at(0xCu), step_x);
    give(ctx, step_x);
    call(rt, ctx, 0x08B904D8u, {elements, count});

    if (signed_of(count) > 0) {
        for (u32 i = 0u; i != count; ++i) {
            const u32 element = frame.at(0x38u);
            call(rt, ctx, 0x08962AC0u, {element, pair, frame.at(0xCu)});
            const u32 end = word(rt, frame.at(0x5Cu));
            const u32 capacity_end = word(rt, frame.at(0x60u));
            give(ctx, capacity_end);
            if (end == capacity_end) {
                call(rt, ctx, 0x08B8F81Cu, {elements, end, element});
            } else {
                give(ctx, word(rt, element));
                if (end != 0u) {
                    for (u32 offset = 0u; offset < 0x10u; offset += 8u) {
                        const u32 data = word(rt, element + offset);
                        const u32 counted = word(rt, element + offset + 4u);
                        give(ctx, data);
                        put(rt, end + offset, data);
                        put(rt, end + offset + 4u, counted);
                        retain_block(rt, ctx, counted);
                    }
                }
                put(rt, frame.at(0x5Cu), word(rt, frame.at(0x5Cu)) + 0x10u);
            }
            release_block(rt, ctx, word(rt, frame.at(0x44u)));
            release_block(rt, ctx, word(rt, frame.at(0x3Cu)));
        }
    }

    const GuestResult key = call_full(rt, ctx, 0x089626C8u, {pair});
    put(rt, frame.at(4u), key.v0);
    put(rt, frame.at(8u), key.v1);
    call(rt, ctx, 0x08962AC0u, {frame.at(0x28u), pair, frame.at(4u)});
    for (u32 offset = 0u; offset < 0x10u; offset += 8u) {
        const u32 data = word(rt, frame.at(0x28u + offset));
        const u32 counted = word(rt, frame.at(0x2Cu + offset));
        give(ctx, data);
        counted_assign_r44(rt, ctx, frame.at(0x64u + offset), data, counted);
    }
    release_block(rt, ctx, word(rt, frame.at(0x34u)));
    release_block(rt, ctx, word(rt, frame.at(0x2Cu)));

    const u32 target = self + 0x44A0u;
    if (target != elements) {
        const u32 old_begin = word(rt, target);
        const u32 old_end = word(rt, target + 4u);
        const u32 old_capacity_end = word(rt, target + 8u);
        put(rt, target, 0u);
        put(rt, target + 4u, 0u);
        put(rt, target + 8u, 0u);
        give(ctx, old_begin);
        call(rt, ctx, 0x08B8FE44u, {old_begin, old_end, frame.at(1u), old_capacity_end});
        if (old_begin != 0u) call(rt, ctx, 0x08B35254u, {old_begin, elements});
        call(rt, ctx, 0x08B90024u, {target, elements});
        for (u32 offset = 0u; offset < 0x10u; offset += 8u) {
            const u32 data = word(rt, frame.at(0x64u + offset));
            const u32 counted = word(rt, frame.at(0x68u + offset));
            give(ctx, data);
            counted_assign_r44(rt, ctx, target + 0xCu + offset, data, counted);
        }
    }
    release_block(rt, ctx, word(rt, frame.at(0x70u)));
    release_block(rt, ctx, word(rt, frame.at(0x68u)));
    call(rt, ctx, 0x08B8FE44u, {word(rt, elements), word(rt, frame.at(0x5Cu)), frame.at(0u)});
    if (word(rt, elements) != 0u) call(rt, ctx, 0x08B35254u, {word(rt, elements)});
}

// (self): constructor: builds the sub-objects at +0x28, +0x74, +0x80 and +0x90, sets the vtable word at +0x1A0, reserves 8 words
// in the emptied vector at +0x1A4, initialises +0x1B0 and sets the byte at +0x1C4; returns 1.
void func_08869900(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    GuestFrame frame(ctx, 0x10u);
    const HeldInS0_r44 held(ctx, self);
    call(rt, ctx, 0x08B28DCCu, {self});
    call(rt, ctx, 0x088B07B8u, {self + 0x28u});
    call(rt, ctx, 0x0887AF08u, {self + 0x74u});
    call(rt, ctx, 0x08B04D98u, {self + 0x80u, 0u, 0u, 0u});
    call(rt, ctx, 0x0890BD30u, {self + 0x90u});
    put(rt, self + 0x1A0u, 0x08CD70F8u);
    const u32 words = self + 0x1A4u;
    put(rt, words, 0u);
    put(rt, words + 4u, 0u);
    put(rt, words + 8u, 0u);
    give(ctx, 0x08CD70F8u);
    call(rt, ctx, 0x08B8EA8Cu, {words, 8u});
    call(rt, ctx, 0x0886A658u, {self + 0x1B0u});
    put8(rt, self + 0x1C4u, 1u);
    give(ctx, 1u);
}

} // namespace st_08863D8C_r44
} // namespace gt::game

GT_DECOMP(0x08863D8Cu, gt::game::st_08863D8C_r44::func_08863D8C, gt::ReturnKind::Word);
GT_DECOMP(0x08869900u, gt::game::st_08863D8C_r44::func_08869900, gt::ReturnKind::Word);
