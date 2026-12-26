// Hot batch 337: functions no route reaches, written as structured C from `tools.disasm` (control flow as ifs and loops,
// named locals; the argument registers are read once at the top and the result register written once at the end) and
// verified by synthetic cases. Leftover values of `v0` that the asm leaves (the result of the
// last call) are kept, because the harness compares `v0`.
// No names: none has evidence.
#include "decomp_registry.hpp"
#include "gt/game/hot_common.hpp"
#include "guest_call.hpp"

#include <algorithm>
#include <cstdint>
#include <initializer_list>
#include <utility>

namespace gt::game {
namespace hot_batch_337 {
namespace {

using namespace gt::game::hot;
using psprecomp::AllegrexContext;
using psprecomp::Runtime;
using u32 = std::uint32_t;
using s32 = std::int32_t;

// A guest call; afterwards `v0` holds its result, as after the original's `jal` (a callee that never writes v0 returns what
// v0 held when it was called, so the caller's v0 has to stay current).
u32 call(Runtime &rt, AllegrexContext &ctx, u32 target, std::initializer_list<u32> arguments = {}) {
    ctx.gpr[2] = call_guest(rt, ctx, target, arguments);
    return ctx.gpr[2];
}
u32 byte_at(Runtime &rt, u32 address) { return rt.memory().load8(address); }
void set_byte(Runtime &rt, u32 address, u32 value) { rt.memory().store8(address, static_cast<std::uint8_t>(value)); }
s32 signed_half_at(Runtime &rt, u32 address) { return static_cast<std::int16_t>(rt.memory().load16(address)); }
void set_half(Runtime &rt, u32 address, u32 value) { rt.memory().store16(address, static_cast<std::uint16_t>(value)); }

// Function-local `static` guard (a byte at `guard`; 0x08B6441C acquires, 0x08B64494 releases). Returns true when the caller
// has to construct the instance and release the guard afterwards.
bool guard_acquire(Runtime &rt, AllegrexContext &ctx, u32 guard) {
    return byte_at(rt, guard) == 0u && call(rt, ctx, 0x08B6441Cu, {guard}) != 0u;
}

// 0x08860740
void func_08860740(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0xC0u);
    const u32 self = ctx.gpr[4];
    const u32 index = ctx.gpr[5];
    const u32 argument = ctx.gpr[6];
    const u32 entry_offset = index * 0x50u + 0x4120u;
    const u32 entry = self + entry_offset;
    u32 v0 = entry_offset;
    if (byte_at(rt, entry + 0x18u) == 0u) {
        const u32 record_block = word(rt, word(rt, self + 0x3F50u)) + static_cast<u32>(signed_half_at(rt, entry + 0x1Eu)) * 0x188u;
        const u32 before = word(rt, record_block + 0x28u);
        v0 = call(rt, ctx, 0x0885D478u, {record_block, argument});
        const u32 after = word(rt, record_block + 0x28u);
        if (before != after) {
            const u32 workspace = frame.at(0x0u);
            const u32 pair = frame.at(0x8u);
            const u32 first = frame.at(0x40u);
            const u32 end = frame.at(0xA0u);
            call(rt, ctx, 0x088A79ACu, {workspace, 0u});
            for (u32 part = first; part != end; part += 0x30u) call(rt, ctx, 0x08897B8Cu, {part});
            call(rt, ctx, 0x08866510u, {word(rt, entry + 0x44u), word(rt, entry + 0x48u), pair, workspace, first});
            const u32 flag = static_cast<u32>(static_cast<std::int8_t>(byte_at(rt, frame.at(0x12u))));
            set_byte(rt, frame.at(0x13u), after);
            call(rt, ctx, 0x088661B8u, {word(rt, entry + 0x44u), word(rt, entry + 0x48u), pair, workspace, flag, first});
            call(rt, ctx, 0x08860664u, {self, index, after});
            call(rt, ctx, 0x0885DFE4u, {self, index});
            for (u32 part = end - 0x30u;; part -= 0x30u) {
                call(rt, ctx, 0x088978B4u, {part});
                if (part == first) break;
            }
            v0 = call(rt, ctx, 0x088A7548u, {workspace});
        }
    }
    ctx.gpr[2] = v0;
}

// 0x0887FFBC.
void construct_pair_holder(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x20u);
    const u32 self = ctx.gpr[4];
    constexpr u32 kGuard = 0x08D75E08u;
    constexpr u32 kInstance = 0x08D75E10u;
    call(rt, ctx, 0x0886AD04u, {self});
    put(rt, self, 0x08CC11C8u);
    put(rt, self + 0x70u, 0x08CC1204u);
    const u32 block = call(rt, ctx, 0x08B62344u, {0x78u});
    call(rt, ctx, 0x08886A60u, {block + 4u});
    call(rt, ctx, 0x0886FA58u, {block + 0x14u});
    call(rt, ctx, 0x08884AC8u, {block + 0x28u});
    const u32 inner = block + 0x50u;
    call(rt, ctx, 0x088710DCu, {block + 0x3Cu});
    call(rt, ctx, 0x0886FC04u, {inner});
    call(rt, ctx, 0x0886FDB0u, {block + 0x64u});
    call(rt, ctx, 0x0886F8BCu, {inner, 1u});
    put(rt, self + 0x74u, block);
    if (guard_acquire(rt, ctx, kGuard)) {
        put(rt, kInstance, 0x08CC1270u);
        call(rt, ctx, 0x08B64494u, {kGuard});
    }
    u32 member = word(rt, self + 0x74u);
    put(rt, self + 0x78u, kInstance);
    call(rt, ctx, 0x0886AAA4u, {self, member + 4u});
    member = word(rt, self + 0x74u);
    call(rt, ctx, 0x0886AAA4u, {self, member + 0x14u});
    member = word(rt, self + 0x74u);
    ctx.gpr[2] = call(rt, ctx, 0x0886AAA4u, {self, member + 0x28u});
    member = word(rt, self + 0x74u);
    tail_call(ctx, 0x0886AAA4u, {self, member + 0x3Cu});
}

// 0x08B86598 and 0x08B99D6C: append `count` copies of `fill` to a reference-counted string (the characters sit behind the
// pointer at `this`, with length at -0xC, capacity at -8 and the share count at -4).
void append_fill(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx, u32 length_error, u32 grow, u32 terminator) {
    const u32 self = ctx.gpr[4];
    const u32 count = ctx.gpr[5];
    const u32 fill = static_cast<u32>(static_cast<std::int8_t>(ctx.gpr[6]));
    if (count != 0u) {
        u32 rep = word(rt, self);
        u32 length = word(rt, rep - 0xCu);
        u32 capacity = 0u;
        if (0x3FFFFFFCu - length < count) {
            ctx.gpr[5] = length;
            call(rt, ctx, 0x08B5ADDCu, {length_error});
            capacity = ctx.gpr[2];
            length = ctx.gpr[5];
        } else {
            capacity = word(rt, rep - 8u);
        }
        const u32 new_length = count + length;
        if (capacity < new_length || static_cast<s32>(word(rt, rep - 4u)) > 0) {
            call(rt, ctx, grow, {self, new_length});
            rep = word(rt, self);
        }
        const u32 end = rep + word(rt, rep - 0xCu);
        if (count == 1u) {
            set_byte(rt, end, fill);
        } else {
            call(rt, ctx, 0x08B36018u, {end, fill, count});
        }
        rep = word(rt, self);
        put(rt, rep - 4u, 0u);
        put(rt, rep - 0xCu, new_length);
        set_byte(rt, rep + new_length, byte_at(rt, terminator));
    }
    ctx.gpr[2] = self;
}
void func_08B86598(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x20u);
    append_fill(rt, ctx, 0x08C97C00u, 0x08B864ECu, 0x08CB7430u);
}
void func_08B99D6C(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x20u);
    append_fill(rt, ctx, 0x08C9FFB4u, 0x08B951FCu, 0x08CBF760u);
}

} // namespace

} // namespace hot_batch_337
} // namespace gt::game

#define HOT337(address, name, kind) GT_DECOMP(address, gt::game::hot_batch_337::name, gt::ReturnKind::kind)
HOT337(0x08860740u, func_08860740, Word);
HOT337(0x08B86598u, func_08B86598, Word);
HOT337(0x08B99D6Cu, func_08B99D6C, Word);
