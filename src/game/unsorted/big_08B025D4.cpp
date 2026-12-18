// Big function 0x08B025D4 (a0 = self, a1 = record index). Draft from the equivalence fuzzer, fixed against the asm.
#include "decomp_registry.hpp"
#include "gt/game/hot_common.hpp"
#include "guest_call.hpp"

#include <cstdint>
#include <initializer_list>

namespace gt::game {
namespace big_08B025D4 {
namespace {

using namespace gt::game::hot;
using psprecomp::AllegrexContext;
using psprecomp::Runtime;
using u32 = std::uint32_t;
using s32 = std::int32_t;

// A guest call; afterwards v0 / v1 / f0 hold the callee's results, as after the original's `jal`.
// The argument registers are written into the caller context too, as the original sets them before the jal.
GuestResult callf(Runtime &rt, AllegrexContext &ctx, u32 target, std::initializer_list<u32> arguments = {},
                  std::initializer_list<float> floats = {}) {
    unsigned reg = 4u;
    for (const u32 argument : arguments) {
        if (reg <= 11u) ctx.gpr[reg++] = argument;
    }
    unsigned freg = 12u;
    for (const float value : floats) {
        if (freg <= 15u) ctx.fpr[freg++] = value;
    }
    const GuestResult result = call_guest(rt, ctx, target, arguments, floats);
    ctx.gpr[2] = result.v0;
    ctx.gpr[3] = result.v1;
    ctx.fpr[0] = result.f0;
    return result;
}
u32 call(Runtime &rt, AllegrexContext &ctx, u32 target, std::initializer_list<u32> arguments = {}) {
    return callf(rt, ctx, target, arguments).v0;
}
// A `jalr` through a vtable slot: the callee starts with v0 = its own address.
GuestResult call_slot(Runtime &rt, AllegrexContext &ctx, u32 target, std::initializer_list<u32> arguments) {
    ctx.gpr[2] = target;
    return callf(rt, ctx, target, arguments);
}
// A call with the argument registers set as the original sets them before the jal (a0-a3, t0-t3, in order).
u32 call_set(Runtime &rt, AllegrexContext &ctx, u32 target, std::initializer_list<u32> arguments) {
    return callf(rt, ctx, target, arguments).v0;
}
GuestResult call_setf(Runtime &rt, AllegrexContext &ctx, u32 target, std::initializer_list<u32> arguments,
                      std::initializer_list<float> floats) {
    return callf(rt, ctx, target, arguments, floats);
}
u32 byte_u(Runtime &rt, u32 address) { return rt.memory().load8(address); }
u32 half_u(Runtime &rt, u32 address) { return rt.memory().load16(address); }
void put8(Runtime &rt, u32 address, u32 value) { rt.memory().store8(address, static_cast<std::uint8_t>(value)); }
void put16(Runtime &rt, u32 address, u32 value) { rt.memory().store16(address, static_cast<std::uint16_t>(value)); }
s32 signed_of(u32 value) { return static_cast<s32>(value); }
u32 sext16(u32 value) { return static_cast<u32>(static_cast<s32>(static_cast<std::int16_t>(value))); }

// $f20 / $f21 are callee-saved; the originals save and restore them.
struct SavedFloats {
    AllegrexContext &ctx;
    float f20;
    float f21;
    explicit SavedFloats(AllegrexContext &c) : ctx(c), f20(c.fpr[20]), f21(c.fpr[21]) {}
    ~SavedFloats() {
        ctx.fpr[20] = f20;
        ctx.fpr[21] = f21;
    }
};

// 0x0889AD18(self, op): a switch over the command id `op` (0 .. 0x45) on t = self[4][0xB04] (returns 0 when t is null).
// t is an object with a vtable; the groups come from the jump table at 0x08C89B10. The epilogue answers a0, so every
// arm sets the value it returns. The other ids answer 0.

// 0x08B025D4(self, index): with the 0x4000 flag set on the record at word(self) + index*0xF0, reorders that record in
// the 0xE8/0xEA/0xE2 link fields: the 6-byte table entry at self+0x7C + (s16)record[0xEA]*6 is looked up in the map
// rooted at self+0xA0 (08C46D74 / 08C48004), the chosen index is written back and the matching map node is taken
// (08C48120). Then 08B01778 rebuilds and the record is linked into the ring at self+0xC (index at self+0x1C, nodes at
// word(self+0x24), 0xF0 bytes each). The stack words with no store (0x30, 0x34, 0x50, 0x70's upper bytes) are read as the
// original reads them: the frame's own stale contents, not a modelled value.
void func_08B025D4(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    const u32 index = ctx.gpr[5];
    GuestFrame frame(ctx, 0xF0u);
    const u32 base = word(rt, self);
    const u32 record = base + index * 0xF0u;
    (void)call_set(rt, ctx, 0x08AFD994u, {record, self});
    if ((half_u(rt, record + 0xE2u) & 0x4000u) != 0u) {
        const u32 table = word(rt, self + 0x7Cu);
        const u32 slot = table + static_cast<u32>(static_cast<s32>(static_cast<std::int16_t>(half_u(rt, record + 0xEAu)))) * 6u;
        const s32 entry = static_cast<std::int16_t>(half_u(rt, slot));
        put8(rt, frame.at(0x70u), self);
        const u32 p10 = word(rt, frame.at(0x70u));
        const u32 p30 = word(rt, frame.at(0x30u));
        const u32 p34 = word(rt, frame.at(0x34u));
        const u32 target = base + static_cast<u32>(entry) * 0xF0u;
        put(rt, frame.at(0x10u), p10);
        put(rt, frame.at(0x00u), p30);
        put(rt, frame.at(0x04u), p34);
        put(rt, frame.at(0x7Cu), 0u);
        put(rt, frame.at(0x78u), target);
        put(rt, frame.at(0x74u), self);
        put(rt, frame.at(0x40u), p10);
        put(rt, frame.at(0x44u), self);
        put(rt, frame.at(0x48u), target);
        put(rt, frame.at(0x4Cu), 0u);
        put(rt, frame.at(0xA0u), p10);
        put(rt, frame.at(0xA4u), self);
        put(rt, frame.at(0xA8u), target);
        put(rt, frame.at(0xACu), 0u);
        put(rt, frame.at(0x3Cu), 0u);
        put(rt, frame.at(0x38u), 0u);
        put(rt, frame.at(0x90u), p30);
        put(rt, frame.at(0x94u), p34);
        put(rt, frame.at(0x98u), 0u);
        put(rt, frame.at(0x9Cu), 0u);
        put(rt, frame.at(0x14u), self);
        put(rt, frame.at(0x18u), target);
        put(rt, frame.at(0x1Cu), 0u);
        put(rt, frame.at(0x08u), 0u);
        put(rt, frame.at(0x0Cu), 0u);
        put(rt, frame.at(0x84u), 0u);
        put8(rt, frame.at(0x8Cu), byte_u(rt, frame.at(0x10u)));
        put(rt, frame.at(0x88u), self);
        s32 node_index = -1;
        if (target != 0u) {
            const u32 shifted = static_cast<u32>(static_cast<s32>(target - base) >> 4);
            node_index = static_cast<std::int16_t>(shifted * 0xEEEEEEEFu);
        }
        put16(rt, frame.at(0x82u), static_cast<std::uint16_t>(-1));
        put16(rt, frame.at(0x80u), static_cast<std::uint16_t>(node_index));
        u32 walk = 0u;
        if (node_index >= 0) walk = word(rt, self) + static_cast<u32>(node_index) * 0xF0u;
        put(rt, frame.at(0xA4u), self);
        put8(rt, frame.at(0x60u), byte_u(rt, frame.at(0x8Cu)));
        put(rt, frame.at(0xA8u), walk);
        put(rt, frame.at(0xA0u), word(rt, frame.at(0x60u)));
        put(rt, frame.at(0x6Cu), 0u);
        put(rt, frame.at(0x68u), walk);
        put(rt, frame.at(0x64u), self);
        put(rt, frame.at(0xACu), 0u);
        for (;;) {
            const u32 current = word(rt, frame.at(0xA8u));
            if (current == 0u) break;
            if (record == current) {
                (void)call_set(rt, ctx, 0x08C48004u, {frame.at(0xB0u), frame.at(0x80u), frame.at(0xA0u)});
                put(rt, frame.at(0xA0u), word(rt, frame.at(0xB0u)));
                put(rt, frame.at(0xA4u), word(rt, frame.at(0xB4u)));
                put(rt, frame.at(0xA8u), word(rt, frame.at(0xB8u)));
                put(rt, frame.at(0xACu), word(rt, frame.at(0xBCu)));
            } else {
                put(rt, frame.at(0xACu), current);
                const u32 next = call_set(rt, ctx, 0x08C46D74u, {current, frame.at(0xA0u), self});
                const s32 next_index = static_cast<std::int16_t>(static_cast<std::uint16_t>(next));
                if (next_index >= 0) put(rt, frame.at(0xA8u), word(rt, word(rt, frame.at(0xA4u))) + static_cast<u32>(next_index) * 0xF0u);
                else put(rt, frame.at(0xA8u), 0u);
            }
        }
        const u32 chosen = static_cast<u32>(static_cast<s32>(static_cast<std::int16_t>(half_u(rt, frame.at(0x80u)))));
        put16(rt, slot, static_cast<std::uint16_t>(chosen));
        if (static_cast<s32>(chosen) < 0) put16(rt, slot + 2u, static_cast<std::uint16_t>(half_u(rt, slot + 2u) | 0x8000u));
    }
    (void)call_set(rt, ctx, 0x08B01778u, {self, index});
    const s32 link = static_cast<std::int16_t>(half_u(rt, self + 0x1Cu));
    const u32 links = word(rt, self + 0x24u);
    u32 node = 0u;
    if (link >= 0) node = word(rt, links) + static_cast<u32>(link) * 0xF0u;
    put(rt, frame.at(0xA8u), node);
    put(rt, frame.at(0xA4u), links);
    put(rt, frame.at(0xA0u), word(rt, frame.at(0x50u)));
    put(rt, frame.at(0x5Cu), 0u);
    put(rt, frame.at(0x58u), node);
    put(rt, frame.at(0x54u), links);
    put(rt, frame.at(0xACu), 0u);
    for (;;) {
        const u32 current = word(rt, frame.at(0xA8u));
        if (current == 0u) break;
        if (record == current) {
            (void)call_set(rt, ctx, 0x08C48120u, {frame.at(0xC0u), self + 0x1Cu, frame.at(0xA0u)});
            put(rt, frame.at(0x20u), word(rt, frame.at(0xC0u)));
            put(rt, frame.at(0x24u), word(rt, frame.at(0xC4u)));
            put(rt, frame.at(0x28u), word(rt, frame.at(0xC8u)));
            put(rt, frame.at(0x2Cu), word(rt, frame.at(0xCCu)));
            break;
        }
        put(rt, frame.at(0xACu), current);
        const s32 step = static_cast<std::int16_t>(static_cast<std::uint16_t>(half_u(rt, current + 0xE8u)));
        u32 next = 0u;
        if (step >= 0) next = word(rt, word(rt, frame.at(0xA4u))) + static_cast<u32>(step) * 0xF0u;
        put(rt, frame.at(0xA8u), next);
    }
    const u32 first = static_cast<u32>(static_cast<s32>(static_cast<std::int16_t>(half_u(rt, self + 0x0Cu))));
    const u32 ring = self + 0x0Cu;
    s32 position = -1;
    put16(rt, record + 0xE8u, static_cast<std::uint16_t>(first));
    if (record != 0u) {
        const u32 delta = static_cast<u32>(static_cast<s32>(record - word(rt, word(rt, self + 0x14u))) >> 4);
        position = static_cast<std::int16_t>(delta * 0xEEEEEEEFu);
    }
    if (static_cast<std::int16_t>(half_u(rt, ring)) == -1) put16(rt, ring + 2u, static_cast<std::uint16_t>(position));
    put16(rt, ring, static_cast<std::uint16_t>(position));
    const u32 count = word(rt, ring + 4u) + 1u;
    put(rt, ring + 4u, count);
    ctx.gpr[2] = count;
}

} // namespace
} // namespace big_08B025D4
} // namespace gt::game

GT_DECOMP(0x08B025D4u, gt::game::big_08B025D4::func_08B025D4, gt::ReturnKind::Word);
