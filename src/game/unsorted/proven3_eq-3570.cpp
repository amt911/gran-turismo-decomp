// New batch main-3570: functions no game route reaches, drafted as structured C from `tools.disasm` for verification by formal proof
// (tools.equiv). No names: none has evidence. Draft only.
#include "decomp_registry.hpp"
#include "gt/game/hot_common.hpp"
#include "guest_call.hpp"

#include <cstdint>
#include <initializer_list>

namespace gt::game {
namespace new_batch_main_3570_p3 {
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
// A virtual call through the table of `object`: v1 = the table, v0 = the target at `slot`.
u32 vcall(Runtime &rt, AllegrexContext &ctx, u32 object, u32 slot, std::initializer_list<u32> arguments) {
    const u32 table = word(rt, object);
    ctx.gpr[3] = table;
    return call_indirect(rt, ctx, word(rt, table + slot), arguments);
}
u32 signed_half(Runtime &rt, u32 a) { return static_cast<u32>(static_cast<s32>(static_cast<std::int16_t>(rt.memory().load16(a)))); }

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

// 0x08C286C4 (a0 = a container: header at +4, root +8, first node +0xC, count +0x14; a1, a2 = a node range): erasing the whole range
// destroys the tree (0x08C28648) and resets the header; otherwise each node is unlinked (0x08B5F444), its two members destroyed and
// its 0x18 bytes freed.

// The 0x08C576B4 family (a0 = a stream, a1 = a value): a sentry is built at sp (0x08C55FDC); when it is true the buffer object (+0x84 of
// the virtual base) gets the virtual call `slot` with (buffer, sp+0x18, sp+0x10, base, sp+4, value); a non-zero error word at sp+4 is
// or-ed into the state (0x08C54CFC). A null buffer calls 0x08B5A9FC (a guest throw). v0 = the stream.
void stream_insert(Runtime &rt, AllegrexContext &ctx, u32 slot) {
    const u32 stream = ctx.gpr[4];
    const u32 value = ctx.gpr[5];
    Saved saved(ctx);
    GuestFrame frame(ctx, 0x40u);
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
        call(rt, ctx, 0x08B5A9FCu, {0u});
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


// 0x0882F97C (a0 = out, a1 = argument, a2 = a selector, a3 = pointer to an object): with a2 == 1 the virtual +0x3C of the object *a3 gives
// a handle (else -1); a temporary built at sp (0x088297A8) is looked up through 0x088294D0, 0x0885EDF8, 0x088D7794 and 0x08A97A6C, whose
// result at sp+4 is assigned into a0 (0x08A5BAD8) unless a0 is sp+4; both temporaries are destroyed.

// 0x088EB868 (a0 = object, a1 = id): stores at +0x522 whether the +0x538 object's virtual +0x90 answers a1, calls 0x088EF438; when the
// virtual +0xA0 answers non-zero the halves at +0x558 / +0x55C and the word at +0xA8 go through virtuals +0x84 / +0x58. The object's
// virtual +0x50(a1) result r gives word r+0x38 (0 when r is null); tail call 0x08B09FA0(0x08B0979C(), that).
void func_088EB868(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    const u32 id = ctx.gpr[5];
    u32 owner;
    u32 field = 0u;
    {
        Saved saved(ctx);
        GuestFrame frame(ctx, 0x10u);
        ctx.gpr[18] = 0u;
        ctx.gpr[16] = self;
        u32 helper = word(rt, self + 0x538u);
        ctx.gpr[17] = id;
        const u32 answer = vcall(rt, ctx, helper, 0x90u, {helper});
        const u32 matches = (answer ^ id) < 1u ? 1u : 0u;
        const u32 target = word(rt, self + 0xACu);
        ctx.gpr[2] = matches;
        rt.memory().store8(self + 0x522u, static_cast<std::uint8_t>(matches));
        call(rt, ctx, 0x088EF438u, {target, 0x15u, 1u, 0u});
        helper = word(rt, self + 0x538u);
        if (vcall(rt, ctx, helper, 0xA0u, {helper}) != 0u) {
            helper = word(rt, self + 0x538u);
            vcall(rt, ctx, helper, 0x84u, {helper, signed_half(rt, self + 0x558u)});
            helper = word(rt, self + 0x538u);
            vcall(rt, ctx, helper, 0x84u, {helper, signed_half(rt, self + 0x55Cu)});
            helper = word(rt, self + 0x538u);
            vcall(rt, ctx, helper, 0x58u, {helper, word(rt, self + 0xA8u)});
        }
        const u32 found = vcall(rt, ctx, self, 0x50u, {self, id});
        if (found != 0u) field = word(rt, found + 0x38u);
        ctx.gpr[18] = field;
        owner = call(rt, ctx, 0x08B0979Cu);
    }
    tail_call(ctx, 0x08B09FA0u, {owner, field});
}

} // namespace
} // namespace new_batch_main_3570_p3
} // namespace gt::game

#define MAIN3570(address, name) GT_DECOMP(address, gt::game::new_batch_main_3570_p3::name, gt::ReturnKind::Word)
MAIN3570(0x088EB868u, func_088EB868);
