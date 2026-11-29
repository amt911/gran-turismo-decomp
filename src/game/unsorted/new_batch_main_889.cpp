// New batch main-889 (draft-only, main session 889): structured C from tools.disasm, hand-written.
// Three shapes repeat: a six-strong getter family that fills a scratch block on the frame (0x089327DC),
// a sixteen-strong "call X then tail call Y" wrapper (0x08809E50), and small constructors/epilogues.
// Unverified until the gate runs them; the input shapes live in shapes_main889.txt.
#include "decomp_registry.hpp"
#include "gt/game/hot_common.hpp"
#include "guest_call.hpp"

#include <cstdint>
#include <initializer_list>

namespace gt::game {
namespace new_batch_main_889 {
namespace {

using namespace gt::game::hot;
using psprecomp::AllegrexContext;
using psprecomp::Runtime;
using u32 = std::uint32_t;
using s32 = std::int32_t;

u32 call(Runtime &rt, AllegrexContext &ctx, u32 target, std::initializer_list<u32> arguments = {}) {
    ctx.gpr[2] = call_guest(rt, ctx, target, arguments);
    return ctx.gpr[2];
}

enum class Slot { Half, UnsignedByte };

// The 0x089327DC family: 0x089363FC answers the container (it reads a global word, a0 is not used); the pair of words
// at `pair` of the object and a scratch block on the 0x30 frame go to 0x08936584, which fills the block (a1 is not
// read by it); v0 = the halfword or byte at `slot` of that block.
void pair_into_scratch(Runtime &rt, AllegrexContext &ctx, u32 pair, u32 slot, Slot kind) {
    const u32 self = ctx.gpr[4];
    GuestFrame frame(ctx, 0x30u);
    const u32 container = call(rt, ctx, 0x089363FCu, {self});
    const u32 low = word(rt, self + pair);
    const u32 high = word(rt, self + pair + 4u);
    call(rt, ctx, 0x08936584u, {container, ctx.gpr[5], low, high, frame.at(0u)});
    ctx.gpr[2] = kind == Slot::Half ? static_cast<u32>(rt.memory().load16(frame.at(slot)))
                                     : static_cast<u32>(rt.memory().load8(frame.at(slot)));
}

// The 0x08809E50 family: X(this, &D_08CF6ED8) runs first (a2/a3 pass through), then the body continues in a tail call
// Y(this, arg) with v0 still holding X's answer; s0/s1 only carry the two arguments across the first call.
void dispatch_pair(Runtime &rt, AllegrexContext &ctx, u32 first, u32 tail) {
    const u32 self = ctx.gpr[4];
    const u32 argument = ctx.gpr[5];
    u32 result;
    {
        GuestFrame frame(ctx, 0x10u);
        result = call(rt, ctx, first, {self, 0x08CF6ED8u, ctx.gpr[6], ctx.gpr[7]});
    }
    ctx.gpr[2] = result;
    tail_call(ctx, tail, {self, argument});
}

// ---- the 0x089327DC getter family: v0 = a halfword or byte of a block 0x08936584 fills ----
void func_089327DC(Runtime &rt, AllegrexContext &ctx) { pair_into_scratch(rt, ctx, 0x28u, 0x0u, Slot::Half); }
void func_08932818(Runtime &rt, AllegrexContext &ctx) { pair_into_scratch(rt, ctx, 0x28u, 0x2u, Slot::Half); }
void func_08932854(Runtime &rt, AllegrexContext &ctx) { pair_into_scratch(rt, ctx, 0x78u, 0x6u, Slot::Half); }
void func_089328CC(Runtime &rt, AllegrexContext &ctx) { pair_into_scratch(rt, ctx, 0x38u, 0x11u, Slot::UnsignedByte); }
void func_08932908(Runtime &rt, AllegrexContext &ctx) { pair_into_scratch(rt, ctx, 0x28u, 0x17u, Slot::UnsignedByte); }
void func_08935FC8(Runtime &rt, AllegrexContext &ctx) { pair_into_scratch(rt, ctx, 0x28u, 0x4u, Slot::Half); }

// 0x08939F10 (a0 = object, a2 = third argument): 0x08939920(a0, a1) answers the record, then the body is the tail call
// 0x08939DB8(a0, record, a2).
void func_08939F10(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    const u32 third = ctx.gpr[6];
    u32 record;
    {
        GuestFrame frame(ctx, 0x10u);
        record = call(rt, ctx, 0x08939920u, {self, ctx.gpr[5], third, ctx.gpr[7]});
    }
    ctx.gpr[2] = record;
    tail_call(ctx, 0x08939DB8u, {self, record, third});
}

// 0x089F9CE0: 0x089F9BFC answers a record; v0 = ((word(+4) - word(+0)) >> 2) * 0xAAAAAAAB as a 32-bit product (mflo),
// the 12-byte element count of the vector between the two pointers.
void func_089F9CE0(Runtime &rt, AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x10u);
    const u32 record = call(rt, ctx, 0x089F9BFCu, {ctx.gpr[4]});
    const s32 words = static_cast<s32>(word(rt, record + 4u) - word(rt, record));
    ctx.gpr[3] = static_cast<u32>(words >> 2);
    ctx.gpr[2] = ctx.gpr[3] * 0xAAAAAAABu;
}

// 0x08A035A0 (a0 = object): 0x08A02B98(this) builds the object, then the two words go in: +0x38 = 0x08CBB300 and
// +0 = 0x08CBB0A8 (vtable); v0 = 0x08CBB300.
void func_08A035A0(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    GuestFrame frame(ctx, 0x10u);
    call(rt, ctx, 0x08A02B98u, {self});
    put(rt, self + 0x38u, 0x08CBB300u);
    put(rt, self, 0x08CBB0A8u);
    ctx.gpr[3] = 0x08CBB0A8u;
    ctx.gpr[2] = 0x08CBB300u;
}

// 0x08A12944 (a0 = record): the 64-bit unsigned product word(+0xC) * 1000000 goes to 0x08B6F518 as a0 = lo, a1 = hi,
// with a2 = word(+0x10) and a3 = 0; v0 = that call's answer.
void func_08A12944(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    GuestFrame frame(ctx, 0x10u);
    const std::uint64_t product = static_cast<std::uint64_t>(word(rt, self + 0xCu)) * 1000000u;
    ctx.gpr[3] = self;
    ctx.gpr[7] = 0u;
    ctx.gpr[6] = word(rt, self + 0x10u);
    call(rt, ctx, 0x08B6F518u, {static_cast<u32>(product), static_cast<u32>(product >> 32), ctx.gpr[6], 0u});
}

// 0x08A20A2C (a0 = object): base constructor 0x08A76ACC(this), vtable 0x08CD0918 at +0, zeros at +0x14, +0x18, +0x1C;
// v0 = 0x08CD0918.
void func_08A20A2C(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    GuestFrame frame(ctx, 0x10u);
    call(rt, ctx, 0x08A76ACCu, {self});
    put(rt, self, 0x08CD0918u);
    put(rt, self + 0x1Cu, 0u);
    put(rt, self + 0x14u, 0u);
    put(rt, self + 0x18u, 0u);
    ctx.gpr[2] = 0x08CD0918u;
}

// 0x08A37D58 (a0 = object): base constructor 0x08A76ACC(this), vtable 0x08CD16E0 at +0, then the tail call
// 0x08B1EDE0(this + 0x14, 0x12345678) with v0 = 0x08CD16E0.
void func_08A37D58(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    GuestFrame frame(ctx, 0x10u);
    call(rt, ctx, 0x08A76ACCu, {self});
    put(rt, self, 0x08CD16E0u);
    ctx.gpr[2] = 0x08CD16E0u;
    tail_call(ctx, 0x08B1EDE0u, {self + 0x14u, 0x12345678u});
}

// 0x08A3E9E8 (a0 = object): base constructor 0x08A76ACC(this), vtable 0x08CD0F70 at +0, then the tail call
// 0x08B36018(this + 0x14, 0, 0x82) that clears the 130-byte member; v0 = 0x08CD0F70.
void func_08A3E9E8(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    GuestFrame frame(ctx, 0x10u);
    call(rt, ctx, 0x08A76ACCu, {self});
    put(rt, self, 0x08CD0F70u);
    ctx.gpr[2] = 0x08CD0F70u;
    tail_call(ctx, 0x08B36018u, {self + 0x14u, 0u, 0x82u});
}

// 0x08A3EAA0: byte-identical shape to 0x08A3E9E8 with vtable 0x08CD1080 and the 0x24-byte member.
void func_08A3EAA0(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    GuestFrame frame(ctx, 0x10u);
    call(rt, ctx, 0x08A76ACCu, {self});
    put(rt, self, 0x08CD1080u);
    ctx.gpr[2] = 0x08CD1080u;
    tail_call(ctx, 0x08B36018u, {self + 0x14u, 0u, 0x24u});
}

// ---- the 0x08809E50 wrapper family: X(this, &D_08CF6ED8) then tail call Y(this, a1) ----
void func_08809E50(Runtime &rt, AllegrexContext &ctx) { dispatch_pair(rt, ctx, 0x08A013D0u, 0x08809D10u); }
void func_0880A744(Runtime &rt, AllegrexContext &ctx) { dispatch_pair(rt, ctx, 0x08969190u, 0x0880A698u); }
void func_0880A784(Runtime &rt, AllegrexContext &ctx) { dispatch_pair(rt, ctx, 0x08969190u, 0x0880A698u); }
void func_08843A60(Runtime &rt, AllegrexContext &ctx) { dispatch_pair(rt, ctx, 0x08A76AB4u, 0x088434FCu); }
void func_088459CC(Runtime &rt, AllegrexContext &ctx) { dispatch_pair(rt, ctx, 0x08A76AB4u, 0x08845824u); }
void func_08847048(Runtime &rt, AllegrexContext &ctx) { dispatch_pair(rt, ctx, 0x08A76AB4u, 0x08846F5Cu); }
void func_0884C8A8(Runtime &rt, AllegrexContext &ctx) { dispatch_pair(rt, ctx, 0x08A76AB4u, 0x0884C7BCu); }
void func_0884DBA4(Runtime &rt, AllegrexContext &ctx) { dispatch_pair(rt, ctx, 0x08A76AB4u, 0x0884D5B4u); }

} // namespace
} // namespace new_batch_main_889
} // namespace gt::game

#define NEW889(address, name, kind) GT_DECOMP(address, gt::game::new_batch_main_889::name, gt::ReturnKind::kind)
NEW889(0x08809E50u, func_08809E50, Word);
NEW889(0x0880A744u, func_0880A744, Word);
NEW889(0x0880A784u, func_0880A784, Word);
NEW889(0x08843A60u, func_08843A60, Word);
NEW889(0x088459CCu, func_088459CC, Word);
NEW889(0x08847048u, func_08847048, Word);
NEW889(0x0884C8A8u, func_0884C8A8, Word);
NEW889(0x0884DBA4u, func_0884DBA4, Word);
NEW889(0x089327DCu, func_089327DC, Word);
NEW889(0x08932818u, func_08932818, Word);
NEW889(0x08932854u, func_08932854, Word);
NEW889(0x089328CCu, func_089328CC, Word);
NEW889(0x08932908u, func_08932908, Word);
NEW889(0x08935FC8u, func_08935FC8, Word);
NEW889(0x08939F10u, func_08939F10, Word);
NEW889(0x089F9CE0u, func_089F9CE0, Word);
NEW889(0x08A035A0u, func_08A035A0, Word);
NEW889(0x08A12944u, func_08A12944, Word);
NEW889(0x08A20A2Cu, func_08A20A2C, Word);
NEW889(0x08A37D58u, func_08A37D58, Word);
NEW889(0x08A3E9E8u, func_08A3E9E8, Word);
NEW889(0x08A3EAA0u, func_08A3EAA0, Word);
