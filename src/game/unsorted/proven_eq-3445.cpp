// New batch main-3445 (draft for formal proof, tools.equiv). Structured C from tools.disasm; no names (no evidence).
// Skipped: 0x08BB1534 (its only instruction jumps to itself), 0x08B35530 (break), 0x08ACCD54 (the 28 bytes include two
// instructions after the tail jump that no path reaches).
#include "decomp_registry.hpp"
#include "gt/game/hot_common.hpp"
#include "guest_call.hpp"

#include <bit>
#include <cstdint>
#include <initializer_list>

namespace gt::game {
namespace new_batch_main_3445 {
namespace {

using namespace gt::game::hot;
using psprecomp::AllegrexContext;
using psprecomp::Runtime;
using u32 = std::uint32_t;

u32 call(Runtime &rt, AllegrexContext &ctx, u32 target, std::initializer_list<u32> arguments = {}) {
    ctx.gpr[2] = call_guest(rt, ctx, target, arguments);
    return ctx.gpr[2];
}

// 0x08C7A710 (a0 = object): v0 = the word at -0xC of the object's vtable; a0 += v0; tail call 0x08C7A730.
void func_08C7A710(Runtime &rt, AllegrexContext &ctx) {
    const u32 vtable = word(rt, ctx.gpr[4]);
    ctx.gpr[2] = word(rt, vtable - 0xCu);
    ctx.gpr[4] += ctx.gpr[2];
    tail_call(ctx, 0x08C7A730u, {});
}

// 0x08B1A06C: a0 = the word at a0; calls 0x08B1A02C.
void func_08B1A06C(Runtime &rt, AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x10u);
    const u32 argument = word(rt, ctx.gpr[4]);
    call(rt, ctx, 0x08B1A02Cu, {argument});
}

// 0x08B84938 (t2 = a flag): f0 = 0xFF800000 when t2 is zero, 0xFF80FFFF otherwise; a0 and a2 hold the same values as the asm.

// 0x08B779F0: calls 0x08C7A838 with the arguments unchanged; returns its v0.
void func_08B779F0(Runtime &rt, AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x10u);
    call(rt, ctx, 0x08C7A838u);
}

// 0x08B77AAC: calls 0x08C7AB10 with the arguments unchanged; returns its v0.
void func_08B77AAC(Runtime &rt, AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x10u);
    call(rt, ctx, 0x08C7AB10u);
}

// 0x08B77AC8: calls 0x08C7AB00 with the arguments unchanged; returns its v0.
void func_08B77AC8(Runtime &rt, AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x10u);
    call(rt, ctx, 0x08C7AB00u);
}

// 0x089C6760 (a0-a2 pass through): calls 0x089C6610 with a3 = the frame's sp; returns its v0.
void func_089C6760(Runtime &rt, AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x20u);
    ctx.gpr[7] = frame.at(0u);
    call(rt, ctx, 0x089C6610u, {ctx.gpr[4], ctx.gpr[5], ctx.gpr[6], ctx.gpr[7]});
}

// 0x08805AF8: v0 = 0x08B19FA4(); then 0x08B19F60(v0); tail call 0x08805C0C.
void func_08805AF8(Runtime &rt, AllegrexContext &ctx) {
    {
        GuestFrame frame(ctx, 0x10u);
        const u32 first = call(rt, ctx, 0x08B19FA4u);
        call(rt, ctx, 0x08B19F60u, {first});
    }
    tail_call(ctx, 0x08805C0Cu, {});
}

// 0x08874BE0 (a0 = object, a1): calls 0x08874820(*(object+0xC), *(object+8), a1); returns its v0.
void func_08874BE0(Runtime &rt, AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x10u);
    const u32 object = ctx.gpr[4];
    const u32 a1 = ctx.gpr[5];
    call(rt, ctx, 0x08874820u, {word(rt, object + 0xCu), word(rt, object + 8u), a1});
}

// 0x08874FC4 (a0 = object, a1): calls 0x08874C04(*(object+0xC), *(object+8), a1); returns its v0.
void func_08874FC4(Runtime &rt, AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x10u);
    const u32 object = ctx.gpr[4];
    const u32 a1 = ctx.gpr[5];
    call(rt, ctx, 0x08874C04u, {word(rt, object + 0xCu), word(rt, object + 8u), a1});
}

// 0x08BAA4E0 (a0 = first, a1 = end): when a0 != a1, the word at +0xA4 of every 0xAC-byte record from a0 up to a1 becomes 0x08CC1AA8;
// v0 is that value then; a0 ends at a1.

// 0x08AA60D4 (a0 = object): calls 0x08AA5E24(object); returns the object.
void func_08AA60D4(Runtime &rt, AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x10u);
    const u32 self = ctx.gpr[4];
    call(rt, ctx, 0x08AA5E24u, {self});
    ctx.gpr[2] = self;
}

// 0x08AA6150 (a0 = object): calls 0x08AA5E24(object); returns the object.
void func_08AA6150(Runtime &rt, AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x10u);
    const u32 self = ctx.gpr[4];
    call(rt, ctx, 0x08AA5E24u, {self});
    ctx.gpr[2] = self;
}

// 0x08ACC980 (a0 = object): calls 0x08ACC8C0(object), then tail calls 0x08ACC944(object).
void func_08ACC980(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    {
        GuestFrame frame(ctx, 0x10u);
        call(rt, ctx, 0x08ACC8C0u, {self});
    }
    tail_call(ctx, 0x08ACC944u, {self});
}

// 0x08ACC9A8 (a0 = object): calls 0x08ACC8D8(object), then tail calls 0x08ACC944(object).
void func_08ACC9A8(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    {
        GuestFrame frame(ctx, 0x10u);
        call(rt, ctx, 0x08ACC8D8u, {self});
    }
    tail_call(ctx, 0x08ACC944u, {self});
}

// 0x08AA602C (a0 = object, a1 = half): calls 0x08AA5DB4(object, a1 & 0xFFFF); returns the object.
void func_08AA602C(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    const u32 half = ctx.gpr[5] & 0xFFFFu;
    ctx.gpr[5] = half;
    {
        GuestFrame frame(ctx, 0x10u);
        call(rt, ctx, 0x08AA5DB4u, {self, half});
    }
    ctx.gpr[2] = self;
}

// 0x088FDD40 (a0 = object): v0 = 0x088FD9AC(a0); f0 = the byte-swapped word at +0xC of v0 (v1 holds it too).
void func_088FDD40(Runtime &rt, AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x10u);
    const u32 result = call(rt, ctx, 0x088FD9ACu);
    ctx.gpr[3] = __builtin_bswap32(word(rt, result + 0xCu));
    ctx.fpr[0] = std::bit_cast<float>(ctx.gpr[3]);
}

} // namespace
} // namespace new_batch_main_3445
} // namespace gt::game

#define NEWM(address, name, kind) GT_DECOMP(address, gt::game::new_batch_main_3445::name, gt::ReturnKind::kind)
NEWM(0x08C7A710u, func_08C7A710, Word);
NEWM(0x08B1A06Cu, func_08B1A06C, Word);
NEWM(0x08B779F0u, func_08B779F0, Word);
NEWM(0x08B77AACu, func_08B77AAC, Word);
NEWM(0x08B77AC8u, func_08B77AC8, Word);
NEWM(0x089C6760u, func_089C6760, Word);
NEWM(0x08805AF8u, func_08805AF8, Word);
NEWM(0x08874BE0u, func_08874BE0, Word);
NEWM(0x08874FC4u, func_08874FC4, Word);
NEWM(0x08AA60D4u, func_08AA60D4, Word);
NEWM(0x08AA6150u, func_08AA6150, Word);
NEWM(0x08ACC980u, func_08ACC980, Word);
NEWM(0x08ACC9A8u, func_08ACC9A8, Word);
NEWM(0x08AA602Cu, func_08AA602C, Word);
NEWM(0x088FDD40u, func_088FDD40, Float);
