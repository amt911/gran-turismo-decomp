// New batch main-1614 (main-session batch, unverified draft). Structured C from tools.disasm, one function per address.
// No earlier draft exists for these addresses (drafts/fix_info.txt has no entry for them), so each is written from the asm.
// Frames: GuestFrame sizes are the prologue's addiu sp. Calls and tail calls take the argument registers the asm sets.
#include "decomp_registry.hpp"
#include "gt/game/hot_common.hpp"
#include "guest_call.hpp"

#include <cstdint>
#include <initializer_list>

namespace gt::game {
namespace new_batch_main_1614 {
namespace {

using namespace gt::game::hot;
using psprecomp::AllegrexContext;
using psprecomp::Runtime;
using u32 = std::uint32_t;

u32 call(Runtime &rt, AllegrexContext &ctx, u32 target, std::initializer_list<u32> arguments = {}) {
    ctx.gpr[2] = call_guest(rt, ctx, target, arguments);
    return ctx.gpr[2];
}

// jal first(this, 0x08CF6ED8) inside a 16-byte frame, then j tail(this, a1): the shape of the one-argument forwarders.
void call_then_tail(Runtime &rt, AllegrexContext &ctx, u32 first, u32 tail) {
    const u32 self = ctx.gpr[4];
    const u32 arg = ctx.gpr[5];
    {
        GuestFrame frame(ctx, 0x10u);
        call(rt, ctx, first, {self, 0x08CF6ED8u});
    }
    tail_call(ctx, tail, {self, arg});
}

// jal 0x08A76ACC(this, a1), then the byte or halfword field at +0x14 of this, then the vtable at +0; v0 = the vtable.
enum class Field { Half, Byte };
void call_then_stamp(Runtime &rt, AllegrexContext &ctx, Field kind, u32 field_value, u32 vtable) {
    const u32 self = ctx.gpr[4];
    const u32 arg = ctx.gpr[5];
    {
        GuestFrame frame(ctx, 0x10u);
        call(rt, ctx, 0x08A76ACCu, {self, arg});
    }
    if (kind == Field::Half) {
        rt.memory().store16(self + 0x14u, static_cast<std::uint16_t>(field_value));
    } else {
        rt.memory().store8(self + 0x14u, static_cast<std::uint8_t>(field_value));
    }
    put(rt, self, vtable);
    ctx.gpr[2] = vtable;
}

// Copies the word at +0x14 of a1 into +0x14 of a0 after jal 0x08A782D8(a0, a1); v0 = the vtable 0x08CBDFD0.
void call_copy_field_and_stamp(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    const u32 src = ctx.gpr[5];
    {
        GuestFrame frame(ctx, 0x10u);
        call(rt, ctx, 0x08A782D8u, {self, src});
    }
    put(rt, self + 0x14u, word(rt, src + 0x14u));
    put(rt, self, 0x08CBDFD0u);
    ctx.gpr[2] = 0x08CBDFD0u;
}

} // namespace

// Floats 0..2 of the vector at a2 are copied to a local (+3 is 1.0); the call gets that local.

// As 08AC08FC/08AC0DF4: the 8 bytes at a2 are copied into the block; a3 = the block, t0 = the copy's address, the byte in t1.

// a3 is the source of the 8 bytes; a3 = the block, t0 = its copy's address, t1 = the byte (a0..a2 pass through).

// The first call's v0 is the third argument of the tail call; a1 is passed to it twice (the callee reads a0 = a1).

} // namespace new_batch_main_1614
} // namespace gt::game

#define NEW1614(address, name, kind) GT_DECOMP(address, gt::game::new_batch_main_1614::name, gt::ReturnKind::kind)
