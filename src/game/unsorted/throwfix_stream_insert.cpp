// The stream inserters whose null-buffer path throws (0x08B5A9FC) with no epilogue: the code after the throw is the caller's catch landing
// pad, reached by the guest unwinder, so the throw is a tail call with the frame slots and ra as the original leaves them.
#include "decomp_registry.hpp"
#include "gt/game/hot_common.hpp"
#include "guest_call.hpp"

#include <cstdint>
#include <memory>
#include <initializer_list>

namespace gt::game {
namespace throwfix_stream_insert {
namespace {

using namespace gt::game::hot;
using psprecomp::AllegrexContext;
using psprecomp::Runtime;
using u32 = std::uint32_t;
using s32 = std::int32_t;

// A `jal`: v0, v1 and f0 are the callee's afterwards.
u32 call(Runtime &rt, AllegrexContext &ctx, u32 target, std::initializer_list<u32> arguments = {}) {
    const GuestResult result = call_guest(rt, ctx, target, arguments, {});
    ctx.gpr[2] = result.v0;
    ctx.gpr[3] = result.v1;
    ctx.fpr[0] = result.f0;
    return result.v0;
}
// The callee-saved registers s0-s5, which the originals save in their frames and put back.
struct Saved {
    AllegrexContext &ctx;
    u32 value[6];
    explicit Saved(AllegrexContext &c) : ctx(c) {
        for (int i = 0; i < 6; ++i) value[i] = c.gpr[16 + i];
    }
    ~Saved() {
        for (int i = 0; i < 6; ++i) ctx.gpr[16 + i] = value[i];
    }
};

// The 0x08C576B4 family (a0 = a stream, a1 = a value): a sentry is built at sp (0x08C55FDC); when it is true the buffer object (+0x84 of
// the virtual base) gets the virtual call `slot` with (buffer, sp+0x18, sp+0x10, base, sp+4, value); a non-zero error word at sp+4 is
// or-ed into the state (0x08C54CFC). A null buffer calls 0x08B5A9FC (a guest throw). v0 = the stream.
void stream_insert(Runtime &rt, AllegrexContext &ctx, u32 slot, u32 landing_pad) {
    const u32 stream = ctx.gpr[4];
    const u32 value = ctx.gpr[5];
    // The null-buffer path has no epilogue (its throw unwinds into the caller's catch landing pad with the frame live: the unwinder restores s0, s1 and ra from the
    // slots below and the throw's return address is the pad's call site, so ra is set to it and the throw is a tail call (FINDINGS, a throw's
    // catch landing pad is not a fall-through)), so the
    // saves and the frame are heap-held and released without their destructors there.
    const u32 entry_ra = ctx.gpr[31];
    const u32 s0 = ctx.gpr[16], s1 = ctx.gpr[17];
    std::unique_ptr<Saved> saved_owner(new Saved(ctx));
    std::unique_ptr<GuestFrame> frame_owner(new GuestFrame(ctx, 0x40u));
    GuestFrame &frame = *frame_owner;
    put(rt, frame.at(0x30u), s0);
    put(rt, frame.at(0x34u), s1);
    put(rt, frame.at(0x38u), entry_ra);
    const u32 sentry = frame.at(0x0u);
    ctx.gpr[16] = stream;
    ctx.gpr[17] = value;
    call(rt, ctx, 0x08C55FDCu, {sentry, stream, 0u});
    if (rt.memory().load8(sentry) == 0u) {
        ctx.gpr[2] = stream;
        return;
    }
    const u32 table = word(rt, stream);
    put(rt, frame.at(0x4u), 0u);
    const u32 base = stream + word(rt, table - 0xCu);
    const u32 buffer = word(rt, base + 0x84u);
    ctx.gpr[3] = 0xFFFFFFFFu;
    if (buffer == 0u) {
        ctx.gpr[4] = 0u;
        ctx.gpr[31] = landing_pad;
        (void)frame_owner.release();
        (void)saved_owner.release();
        tail_call(ctx, 0x08B5A9FCu, {0u});
        return;
    }
    const u32 field = word(rt, base + 0x78u);
    const u32 buffer_table = word(rt, buffer);
    put(rt, frame.at(0x18u), field);
    put(rt, frame.at(0x14u), 0xFFFFFFFFu);
    put(rt, frame.at(0x1Cu), 0xFFFFFFFFu);
    put(rt, frame.at(0x10u), 0u);
    ctx.gpr[10] = buffer_table;
    call_indirect(rt, ctx, word(rt, buffer_table + slot),
                  {buffer, frame.at(0x18u), frame.at(0x10u), base, frame.at(0x4u), value});
    put(rt, frame.at(0x8u), ctx.gpr[2]);
    put(rt, frame.at(0xCu), ctx.gpr[3]);
    put(rt, frame.at(0x20u), ctx.gpr[2]);
    put(rt, frame.at(0x24u), ctx.gpr[3]);
    const u32 error = word(rt, frame.at(0x4u));
    ctx.gpr[3] = error;
    ctx.gpr[2] = stream;
    if (error != 0u) {
        const u32 state_table = word(rt, stream);
        ctx.gpr[2] = state_table;
        const u32 state_base = stream + word(rt, state_table - 0xCu);
        call(rt, ctx, 0x08C54CFCu, {state_base, word(rt, state_base + 0x14u) | error});
        ctx.gpr[2] = stream;
    }
}

void func_08C576B4(Runtime &rt, AllegrexContext &ctx) { stream_insert(rt, ctx, 0x30u, 0x08C5779Cu); }
void func_08C585C4(Runtime &rt, AllegrexContext &ctx) { stream_insert(rt, ctx, 0x8u, 0x08C586ACu); }
void func_08C5792C(Runtime &rt, AllegrexContext &ctx) { stream_insert(rt, ctx, 0x28u, 0x08C57A14u); }
void func_08C57BA4(Runtime &rt, AllegrexContext &ctx) { stream_insert(rt, ctx, 0x20u, 0x08C57C8Cu); }
void func_08C58094(Runtime &rt, AllegrexContext &ctx) { stream_insert(rt, ctx, 0x14u, 0x08C5817Cu); }
void func_08C58314(Runtime &rt, AllegrexContext &ctx) { stream_insert(rt, ctx, 0x10u, 0x08C583FCu); }
void func_08C57CE0(Runtime &rt, AllegrexContext &ctx) { stream_insert(rt, ctx, 0x1Cu, 0x08C57DC8u); }

} // namespace
} // namespace throwfix_stream_insert
} // namespace gt::game

GT_DECOMP(0x08C576B4u, gt::game::throwfix_stream_insert::func_08C576B4, gt::ReturnKind::Word);
GT_DECOMP(0x08C585C4u, gt::game::throwfix_stream_insert::func_08C585C4, gt::ReturnKind::Word);
GT_DECOMP(0x08C5792Cu, gt::game::throwfix_stream_insert::func_08C5792C, gt::ReturnKind::Word);
GT_DECOMP(0x08C57BA4u, gt::game::throwfix_stream_insert::func_08C57BA4, gt::ReturnKind::Word);
GT_DECOMP(0x08C58094u, gt::game::throwfix_stream_insert::func_08C58094, gt::ReturnKind::Word);
GT_DECOMP(0x08C58314u, gt::game::throwfix_stream_insert::func_08C58314, gt::ReturnKind::Word);
GT_DECOMP(0x08C57CE0u, gt::game::throwfix_stream_insert::func_08C57CE0, gt::ReturnKind::Word);
