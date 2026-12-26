// New batch 38 (main session): draft, unverified. Structured C from `tools.disasm`.
// Each body is written by hand from the disassembly of the original function: named locals, guest memory through the
// batch helpers, `G[n]`-free (the context's registers only where the call convention needs them).
// Before registering anything: the four audits (frame_audit, literal_check, sp_loads, arg_reads) and the gate.
#include "decomp_registry.hpp"
#include "gt/game/hot_common.hpp"
#include "guest_call.hpp"

#include <bit>
#include <cstdint>
#include <initializer_list>

namespace gt::game {
namespace new_batch_main_38 {
namespace {

using namespace gt::game::hot;
using psprecomp::AllegrexContext;
using psprecomp::Runtime;
using u32 = std::uint32_t;

// The bit pattern of an FPU constant the original materialises with lui/ori: exact, never a decimal literal.
constexpr float f32(u32 bits) { return std::bit_cast<float>(bits); }

// A guest call; afterwards v0 holds its result, as after the original's `jal`.
u32 call(Runtime &rt, AllegrexContext &ctx, u32 target, std::initializer_list<u32> arguments = {}) {
    ctx.gpr[2] = call_guest(rt, ctx, target, arguments);
    return ctx.gpr[2];
}

// A guest call with float arguments in $f12..; returns v0 and leaves v0/v1/f0 as the callee left them.
u32 call_floats(Runtime &rt, AllegrexContext &ctx, u32 target, std::initializer_list<u32> arguments,
                std::initializer_list<float> float_arguments) {
    const GuestResult result = call_guest(rt, ctx, target, arguments, float_arguments);
    ctx.gpr[2] = result.v0;
    ctx.gpr[3] = result.v1;
    ctx.fpr[0] = result.f0;
    return result.v0;
}

// --- 0x0886ECD4 ---
// A camera/scene command dispatcher: a0 is the scene object, a1 an object whose first word leads to a callback,
// a2 the command text. The command is reduced to a four-character tag (0x08AC2690) and dispatched. v0 is the
// first call's result when it is nonzero; otherwise the tag constant the failing comparison left in v0, or the
// last handler's call result.

// DCOP / DCOT / CMOF: token 0 into one stack buffer, its payload into [sp] through 0x08AC2910, token 1 into a
// second buffer, its payload into [sp + 0x3C] through 0x08AC2A8C, then the scene, the payload byte and the
// second payload to `target`. v0 = target's result.
void dispatch_token_pair(Runtime &rt, AllegrexContext &ctx, const GuestFrame &frame, u32 self, u32 command,
                         u32 first_offset, u32 second_offset, u32 target) {
    const u32 first = frame.at(first_offset);
    call(rt, ctx, 0x08AC2730u, {first, command, 0u});
    call(rt, ctx, 0x08AC2910u, {first, frame.at(0u), 0u});
    call(rt, ctx, 0x08AC26DCu, {first});
    const u32 second = frame.at(second_offset);
    call(rt, ctx, 0x08AC2730u, {second, command, 1u});
    call(rt, ctx, 0x08AC2A8Cu, {second, frame.at(0x3Cu), 0u});
    call(rt, ctx, 0x08AC26DCu, {second});
    call(rt, ctx, target,
         {word(rt, self + 0x70u), rt.memory().load8(frame.at(0u)), word(rt, frame.at(0x3Cu))});
}

// POSX / POSY / POSZ: the same two-token read into two stack slots; the second token's payload pointer (v0 of
// 0x08AC2900) goes to 0x0886CBE8 with the scene part.
void dispatch_position(Runtime &rt, AllegrexContext &ctx, const GuestFrame &frame, u32 self, u32 command,
                       u32 first_offset, u32 second_offset) {
    const u32 first = frame.at(first_offset);
    call(rt, ctx, 0x08AC2730u, {first, command, 0u});
    call(rt, ctx, 0x08AC28E8u, {first});  // a float the original drops
    const u32 second = frame.at(second_offset);
    call(rt, ctx, 0x08AC26DCu, {first});
    call(rt, ctx, 0x08AC2730u, {second, command, 1u});
    const u32 payload = call(rt, ctx, 0x08AC2900u, {second});
    call(rt, ctx, 0x08AC26DCu, {second});
    call(rt, ctx, 0x0886CBE8u, {word(rt, self + 0x1Cu), frame.at(0x40u), payload});
}

// DCIM: with the object part present, the callback at word(word(a1) + 0xC) runs with the command's token length,
// then the scene's byte +0x7C is cleared, a bitfield in the stack word at +0x40 is set to 2 and the pair goes on
// to 0x0886F854 / 0x0886F894. v0 is the tag when the second object part is null, else 0x0886F894's result.
void dispatch_image(Runtime &rt, AllegrexContext &ctx, const GuestFrame &frame, u32 self, u32 arg, u32 command,
                    u32 part2, u32 part5) {
    if (part5 == 0u) {
        ctx.gpr[2] = 0x4443494Du;
        return;
    }
    if (part2 != 0u) {
        const u32 callback = word(rt, word(rt, arg) + 0xCu);  // read in the 0x08AC26BC call's delay slot
        const u32 length = call(rt, ctx, 0x08AC26BCu, {command});
        const u32 ignored = call_floats(rt, ctx, callback, {arg, length}, {});
        (void)ignored;
        const u32 scene = word(rt, self + 0x70u);
        ctx.fpr[12] = float_at(rt, scene + 0x80u);
        ctx.fpr[13] = ctx.fpr[0];
        ctx.fpr[14] = float_at(rt, scene + 0x84u);
        call_floats(rt, ctx, 0x088725E4u, {part2, rt.memory().load8(scene + 0x7Cu)},
                    {ctx.fpr[12], ctx.fpr[13], ctx.fpr[14]});
    }
    const u32 scene = word(rt, self + 0x70u);
    rt.memory().store8(scene + 0x7Cu, 0u);
    const u32 flags = word(rt, frame.at(0x40u));
    put(rt, frame.at(0x40u), (flags & ~0xE0u) | (2u << 5));
    call(rt, ctx, 0x0886F854u, {frame.at(0x40u), arg, command});
    call(rt, ctx, 0x0886F894u, {part5, frame.at(0x40u)});
}


} // namespace
} // namespace new_batch_main_38
} // namespace gt::game

#define NEW38(address, name, kind) GT_DECOMP(address, gt::game::new_batch_main_38::name, gt::ReturnKind::kind)
