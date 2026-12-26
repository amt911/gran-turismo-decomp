// New batch main-1125 (draft, unverified): 30 functions, structured C from tools.disasm, in the style of new_batch_3.cpp.
// A register the asm passes on untouched is passed as the caller left it. v0 is the asm's v0 on every exit path. Callee-saved
// registers stay in C locals (never written to ctx), so the guest values survive as the asm restores them.
#include "decomp_registry.hpp"
#include "gt/game/hot_common.hpp"
#include "guest_call.hpp"

#include <cstdint>
#include <initializer_list>

namespace gt::game {
namespace new_batch_main_1125 {
namespace {

using namespace gt::game::hot;
using psprecomp::AllegrexContext;
using psprecomp::Runtime;
using u32 = std::uint32_t;

u32 call(Runtime &rt, AllegrexContext &ctx, u32 target, std::initializer_list<u32> arguments = {}) {
    ctx.gpr[2] = call_guest(rt, ctx, target, arguments);
    return ctx.gpr[2];
}
// func_08AF4580: a float argument (f12) goes to a virtual on a1 (slot 0x0C), then to two calls and a virtual on a1 (slot 0x08).

// func_08B1A4F4: a new object (0x30 bytes) is stored at *a0 with a second block (0x10 bytes) at a0+4, then a tail call.

// The fill of a block from a global count: the count (word at 0x08D4069C) gives a stack block of 4 bytes per word, aligned to 16.
// fill gets (block, a0, 0); the block's result is the one `after` gets as its second argument, with a1 last.
void vla_fill(Runtime &rt, AllegrexContext &ctx, u32 fill) {
    const u32 self = ctx.gpr[4];
    const u32 a1 = ctx.gpr[5];
    GuestFrame frame(ctx, 0x20u);
    call(rt, ctx, 0x08AEB808u, {self});
    const u32 count = word(rt, 0x08D4069Cu);
    const u32 size = ((count << 2) + 0xFu) & ~0xFu;
    ctx.gpr[29] -= size;
    const u32 buffer = ctx.gpr[29];
    const u32 first = call(rt, ctx, fill, {buffer, self, 0u});
    call(rt, ctx, 0x08AEB82Cu, {ctx.gpr[4]});
    call(rt, ctx, 0x08ADFD8Cu, {buffer, first, a1});
}

void func_08ADFE20(Runtime &rt, AllegrexContext &ctx) { vla_fill(rt, ctx, 0x08ADE328u); }
void func_08ADFF74(Runtime &rt, AllegrexContext &ctx) { vla_fill(rt, ctx, 0x08ADE4ACu); }
}  // namespace
}  // namespace new_batch_main_1125
}  // namespace gt::game

#define NEW1125(address, name, kind) GT_DECOMP(address, gt::game::new_batch_main_1125::name, gt::ReturnKind::kind)
NEW1125(0x08ADFE20u, func_08ADFE20, Word);
NEW1125(0x08ADFF74u, func_08ADFF74, Word);
