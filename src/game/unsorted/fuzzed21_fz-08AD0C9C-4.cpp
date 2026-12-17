// Main-session batch 3585 (draft, verified by proof: no route reaches these). Structured C from tools.disasm: delay slots
// run before their call/branch, v0/v1 follow the original on every exit.
#include "decomp_registry.hpp"
#include "gt/game/hot_common.hpp"
#include "guest_call.hpp"

#include <cstdint>
#include <initializer_list>

namespace gt::game {
namespace new_batch_main_3585_f21 {
namespace {

using namespace gt::game::hot;
using psprecomp::AllegrexContext;
using psprecomp::Runtime;
using u32 = std::uint32_t;
using s32 = std::int32_t;

// v0 / v1 / f0 of the callee are what the next instruction sees, as after the original's `jal`.
u32 call(Runtime &rt, AllegrexContext &ctx, u32 target, std::initializer_list<u32> arguments) {
    const GuestResult result = call_guest(rt, ctx, target, arguments, {});
    ctx.gpr[2] = result.v0;
    ctx.gpr[3] = result.v1;
    ctx.fpr[0] = result.f0;
    return result.v0;
}
s32 signed_byte(Runtime &rt, u32 a) { return static_cast<std::int8_t>(rt.memory().load8(a)); }
s32 signed_half(Runtime &rt, u32 a) { return static_cast<std::int16_t>(rt.memory().load16(a)); }
u32 half(Runtime &rt, u32 a) { return rt.memory().load16(a); }
void put_half(Runtime &rt, u32 a, u32 v) { rt.memory().store16(a, static_cast<std::uint16_t>(v)); }

// 0x08A09824 (a0 = self, f12 = position, clamped to [0, 1]): inserts the position into the knot vector at self+0xE8,
// builds a temporary vector of rows * (knots + 1) 16-byte entries with the matching row duplicated, and assigns it to
// the vector at self+0x100.

// 0x08B26EB8 (a0 = pool of 16-byte nodes, a1 = order, a2 = size): takes the order's block, splits it down while the
// size needs it, then relinks the first `order` lists sorted by (log, rank) and writes each node's path bits.
// v0 = the last rank seen (-1 when nothing was built).

// Copy of the 0x3C-byte record the two name lookups fill: three 16-byte blocks, then three words in `tail` order.
void copy_record(Runtime &rt, u32 destination, u32 source, const u32 (&tail)[3]) {
    for (u32 block = 0u; block < 0x30u; block += 0x10u) {
        const u32 a = word(rt, source + block);
        const u32 b = word(rt, source + block + 4u);
        const u32 c = word(rt, source + block + 8u);
        const u32 d = word(rt, source + block + 0xCu);
        put(rt, destination + block, a);
        put(rt, destination + block + 4u, b);
        put(rt, destination + block + 8u, c);
        put(rt, destination + block + 0xCu, d);
    }
    u32 values[3];
    for (u32 i = 0u; i < 3u; ++i) values[i] = word(rt, source + 0x30u + tail[i]);
    for (u32 i = 0u; i < 3u; ++i) put(rt, destination + 0x30u + tail[i], values[i]);
}

// 0x08AD0C9C (a0 = self, a1 = array of 8 name pointers): sizes every named resource, loads them (through a temporary
// area when memory allows) and creates one object per loaded name at self+0x74+4*i. Ends in the unlock tail call.
void func_08AD0C9C(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    const u32 names = ctx.gpr[5];
    u32 lock;
    {
        GuestFrame frame(ctx, 0x140u);
        const u32 pointers = frame.at(0x0u);
        const u32 sizes = frame.at(0x20u);
        const u32 vtable = word(rt, self);
        put(rt, frame.at(0x100u), self + 4u);
        call_indirect(rt, ctx, word(rt, vtable + 0x6Cu), {self, names});
        call(rt, ctx, 0x08B34888u, {word(rt, frame.at(0x100u))});
        for (u32 offset = 0u; offset != 0x20u; offset += 4u) {
            put(rt, pointers + offset, 0u);
            put(rt, sizes + offset, 0u);
        }

        u32 total = 0u;
        ctx.gpr[4] = 0x20u;  // the clearing loop's counter and bound stay in a0/a1
        ctx.gpr[5] = 0x20u;
        for (u32 offset = 0u; offset != 0x20u; offset += 4u) {
            const u32 name = word(rt, names + offset);
            ctx.gpr[5] = name;
            if (name == 0u) break;
            if (signed_byte(rt, name) == 0) continue;
            call(rt, ctx, 0x08B0EC60u, {frame.at(0x80u), name});
            ctx.gpr[4] = frame.at(0x80u);
            copy_record(rt, frame.at(0x40u), frame.at(0x80u), {8u, 0u, 4u});
            ctx.gpr[5] = word(rt, frame.at(0xACu));  // what the copy loops leave in a0-a3
            ctx.gpr[4] = word(rt, frame.at(0xB4u));
            ctx.gpr[6] = frame.at(0xB0u);
            ctx.gpr[7] = frame.at(0x70u);
            if (word(rt, frame.at(0x40u)) != 0u) continue;
            const u32 size = (word(rt, frame.at(0x50u)) + 0x7Fu) & ~0x7Fu;
            const u32 end = total + size;
            ctx.gpr[4] = end;
            ctx.gpr[7] = offset + sizes;
            put(rt, offset + sizes, size);
            total = end + 0x80u;
        }

        if (total != 0u) {
            const u32 saved = call(rt, ctx, 0x08B2E0B0u, {});
            const u32 available = call(rt, ctx, 0x08B35418u, {});
            u32 reserve = 0u;
            if (total < available) {
                const u32 spare = (available - total) >> 1;
                if (spare != 0u) reserve = call(rt, ctx, 0x08B35DA0u, {spare});
            }
            for (u32 offset = 0u; offset != 0x20u; offset += 4u) {
                const u32 name = word(rt, names + offset);
                if (name == 0u) break;
                if (signed_byte(rt, name) == 0) continue;
                const u32 size = word(rt, offset + sizes);
                ctx.gpr[4] = size;  // the delay slots of the size test
                ctx.gpr[5] = 1u;
                if (size != 0u) {
                    const u32 pointer = call(rt, ctx, 0x08B15490u, {size, 1u});
                    put(rt, offset + frame.at(0x0u), pointer);
                }
            }
            call(rt, ctx, 0x08B35254u, {reserve});
            call(rt, ctx, 0x08B2E0A4u, {saved});
        }

        u32 object = self;
        for (u32 offset = 0u; offset != 0x20u; offset += 4u, object += 4u) {
            const u32 name = word(rt, offset + names);
            const u32 slot = object + 0x74u;
            ctx.gpr[5] = name;  // a1 of the loop head, what the later calls and the tail call see
            put(rt, object + 0x74u, 0u);
            if (name == 0u) break;
            if (signed_byte(rt, name) == 0) continue;
            const u32 size = word(rt, offset + sizes);
            ctx.gpr[7] = size;
            if (size == 0u) continue;
            const u32 pointer = word(rt, offset + frame.at(0x0u));
            ctx.gpr[6] = pointer;
            call(rt, ctx, 0x08B10170u, {frame.at(0xC0u), name, pointer, size, 1u});
            copy_record(rt, frame.at(0x40u), frame.at(0xC0u), {4u, 8u, 0u});
            const u32 created = word(rt, frame.at(0x60u));
            put(rt, slot, created);
            ctx.gpr[5] = word(rt, frame.at(0xECu));  // a1/a2/a3 as the record copy loop leaves them
            ctx.gpr[6] = frame.at(0xF0u);
            ctx.gpr[7] = frame.at(0x70u);
            if (call(rt, ctx, 0x08AF6CE8u, {created}) == 0u) continue;
            call(rt, ctx, 0x08AF771Cu, {created, 0u});
            call(rt, ctx, 0x08AF7B0Cu, {created, 0xFFFFFFFFu});
            ctx.gpr[5] = 0xFFFFFFFFu;  // the delay slot of the last jal
        }
        lock = word(rt, frame.at(0x100u));
    }
    tail_call(ctx, 0x08B34B24u, {lock});
}

// 0x08B3177C (a0 = self): while the field at +0xC is not negative, either restarts (state 8) when the stored 64-bit
// time is stale / more than 10 s away, or goes on with the update at 0x08B31600.

} // namespace
} // namespace new_batch_main_3585_f21
} // namespace gt::game

#define NEW3585(address, name, kind) GT_DECOMP(address, gt::game::new_batch_main_3585_f21::name, gt::ReturnKind::kind)
NEW3585(0x08AD0C9Cu, func_08AD0C9C, Word);
