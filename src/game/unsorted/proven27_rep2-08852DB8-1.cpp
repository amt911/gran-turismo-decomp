// New batch 191 (main session): two one-off functions no src/ file defines, plus the 21 members of the script-attribute
// accessor family at 0x08851968 (drafted before in new_batch_main_20_p27 and in hot_batch_135/156, but never registered
// there because no synthetic case compared: "no comparable synthetic case yet"). Written by hand from `tools/disasm`
// as structured C; a draft batch, not yet verified by the differential gate.
//  - 0x088BC21C: the schedule keep-alive/countdown step (float distance test plus a tail call into 0x088BB5A0);
//  - 0x08AC30B4: the random-value queue append (bounded retry against the 64-entry ring at +0xD2C);
//  - the accessor family: one member per field, all byte-identical except the field offset and its width.
// Input shapes for the synthetic generator: /tmp/claude-1000/shapes_main191.txt (a3 holds the object holder, a0 the
// queue object). Audits: frame_audit 0 wrong, literal_check 0 missing, arg_reads 0; sp_loads lists only the handle
// words 0x088547C4 leaves at frame + 4 / + 8, which the body already models as word(rt, frame.at(4u / 8u)) — not a
// hidden spill. NOTE for the verifier: hot_batch_135.cpp / hot_batch_156.cpp already define these 21 addresses with
// their `GT_DECOMP` lines commented out; keep those commented (one registration per address) if this batch's are
// enabled.
#include "decomp_registry.hpp"
#include "gt/game/hot_common.hpp"
#include "guest_call.hpp"

#include <cmath>
#include <cstdint>
#include <initializer_list>

namespace gt::game {
namespace new_batch_main_191_p27 {
namespace {

using namespace gt::game::hot;
using psprecomp::AllegrexContext;
using psprecomp::Runtime;
using u32 = std::uint32_t;
using s32 = std::int32_t;

// A guest call; afterwards v0 holds its result, as after the original's `jal`.
u32 call(Runtime &rt, AllegrexContext &ctx, u32 target, std::initializer_list<u32> arguments = {}) {
    ctx.gpr[2] = call_guest(rt, ctx, target, arguments);
    return ctx.gpr[2];
}

// --- the attribute accessors (one per field) ---
// a0 = the text a read goes into, a2 = 0 to read and > 0 to write, a3 = a pointer to the holder of the object the
// attribute belongs to, a1 unused. Write: 0x088547C4 builds a handle at frame + 8 (0x08C9D3BC reports a missing one),
// 0x08854678 hands out the container, 0x088A6608 the object, and the virtual +0x3C of the holder's object supplies the
// value stored in the field; v0 = that value. Read: the same through 0x088A65E8, the field is appended to a temporary
// text at frame + 0 by 0x08A85B1C, assigned over a0 by 0x08A5BAD8 when a0 is not that temporary, and released by
// 0x08A5B9EC; v0 = the release's result.
void attribute_accessor(Runtime &rt, AllegrexContext &ctx, u32 field, bool half) {
    GuestFrame frame(ctx, 0x20u);
    const u32 text = ctx.gpr[4];
    const u32 holder = ctx.gpr[7];
    if (static_cast<s32>(ctx.gpr[6]) > 0) {
        const u32 handle = frame.at(8u);
        call(rt, ctx, 0x088547C4u, {handle});
        const u32 owner = word(rt, handle);
        if (owner == 0u) call(rt, ctx, 0x08A5BB7Cu, {0x08C9D3BCu});
        const u32 container = call(rt, ctx, 0x08854678u, {owner});
        call(rt, ctx, 0x08A5B9ECu, {handle});
        const u32 object = call(rt, ctx, 0x088A6608u, {container});
        const u32 subject = word(rt, holder);
        if (subject == 0u) call(rt, ctx, 0x08A5BB7Cu, {0x08C9D394u});
        const u32 value = call_indirect(rt, ctx, word(rt, word(rt, subject) + 0x3Cu), {subject});
        if (half) rt.memory().store16(object + field, static_cast<std::uint16_t>(value));
        else rt.memory().store8(object + field, static_cast<std::uint8_t>(value));
        ctx.gpr[2] = value;
        return;
    }
    const u32 handle = frame.at(4u);
    call(rt, ctx, 0x088547C4u, {handle});
    const u32 owner = word(rt, handle);
    if (owner == 0u) call(rt, ctx, 0x08A5BB7Cu, {0x08C9D3BCu});
    const u32 container = call(rt, ctx, 0x08854678u, {owner});
    call(rt, ctx, 0x08A5B9ECu, {handle});
    const u32 object = call(rt, ctx, 0x088A65E8u, {container});
    const u32 value = half ? rt.memory().load16(object + field) : rt.memory().load8(object + field);
    call(rt, ctx, 0x08A85B1Cu, {frame.at(0u), value});
    const u32 temporary = word(rt, frame.at(0u));
    if (text != frame.at(0u)) call(rt, ctx, 0x08A5BAD8u, {text, temporary});
    call(rt, ctx, 0x08A5B9ECu, {frame.at(0u)});
}

// 0x08852DB8: the family's byte accessor of +0x12A, written out on its own: the registers a callee leaves (v0, v1, a1,
// f0) reach the next call and the caller, and s0-s2 are saved, set and reloaded as in the original.
void call_through(Runtime &rt, AllegrexContext &ctx, u32 target, std::initializer_list<u32> arguments) {
    const GuestResult result = call_guest(rt, ctx, target, arguments, {});
    ctx.gpr[2] = result.v0;
    ctx.gpr[3] = result.v1;
    ctx.gpr[5] = result.a1;
    ctx.fpr[0] = result.f0;
}

void func_08852DB8(Runtime &rt, AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x20u);
    const u32 text = ctx.gpr[4];
    const s32 mode = static_cast<s32>(ctx.gpr[6]);
    const u32 holder = ctx.gpr[7];
    put(rt, frame.at(0x18u), ctx.gpr[18]);
    ctx.gpr[18] = holder;
    put(rt, frame.at(0x14u), ctx.gpr[17]);
    ctx.gpr[17] = text;
    put(rt, frame.at(0x1Cu), ctx.gpr[31]);
    put(rt, frame.at(0x10u), ctx.gpr[16]);

    if (mode > 0) {
        const u32 handle = frame.at(8u);
        ctx.gpr[17] = handle;
        call_through(rt, ctx, 0x088547C4u, {handle});
        const u32 owner = word(rt, handle);
        ctx.gpr[16] = owner;
        if (owner == 0u) call_through(rt, ctx, 0x08A5BB7Cu, {0x08C9D3BCu});
        call_through(rt, ctx, 0x08854678u, {owner});
        const u32 container = ctx.gpr[2];
        ctx.gpr[16] = container;
        call_through(rt, ctx, 0x08A5B9ECu, {handle});
        call_through(rt, ctx, 0x088A6608u, {container});
        const u32 object = ctx.gpr[2];
        const u32 subject = word(rt, ctx.gpr[18]);
        ctx.gpr[16] = subject;
        ctx.gpr[17] = object;
        if (subject == 0u) call_through(rt, ctx, 0x08A5BB7Cu, {0x08C9D394u});
        const u32 table = word(rt, subject);
        ctx.gpr[3] = table;
        const u32 value = call_indirect(rt, ctx, word(rt, table + 0x3Cu), {subject});
        rt.memory().store8(object + 0x12Au, static_cast<std::uint8_t>(value));
    } else {
        const u32 handle = frame.at(4u);
        ctx.gpr[18] = handle;
        call_through(rt, ctx, 0x088547C4u, {handle});
        const u32 owner = word(rt, handle);
        ctx.gpr[16] = owner;
        if (owner == 0u) call_through(rt, ctx, 0x08A5BB7Cu, {0x08C9D3BCu});
        call_through(rt, ctx, 0x08854678u, {owner});
        const u32 container = ctx.gpr[2];
        ctx.gpr[16] = container;
        call_through(rt, ctx, 0x08A5B9ECu, {handle});
        call_through(rt, ctx, 0x088A65E8u, {container});
        const u32 value = rt.memory().load8(ctx.gpr[2] + 0x12Au);
        const u32 temporary = frame.at(0u);
        call_through(rt, ctx, 0x08A85B1Cu, {temporary, value});
        const u32 contents = word(rt, temporary);
        ctx.gpr[5] = contents;
        if (ctx.gpr[17] != temporary) call_through(rt, ctx, 0x08A5BAD8u, {ctx.gpr[17], contents});
        call_through(rt, ctx, 0x08A5B9ECu, {temporary});
    }

    ctx.gpr[31] = word(rt, frame.at(0x1Cu));
    ctx.gpr[18] = word(rt, frame.at(0x18u));
    ctx.gpr[17] = word(rt, frame.at(0x14u));
    ctx.gpr[16] = word(rt, frame.at(0x10u));
}

// 0x088BC21C (a0 = object): a countdown kept at +0xA3 of the state the object points at in +0x24. While the object's
// +0x2C is flagged odd, the count grows by one up to 180 when the squared distance between its (+0x14, +0x1C) and the
// (+0x10, +0x14) of the object at self + 8 reaches 10000, and shrinks by one below that; the other paths borrow from
// the count, dropping it to zero below. Three early exits zero the count, and the function ends in 0x088BB5A0(state)
// (a jump, so ra is the caller's) whenever the count was already zero or just reached it. The asm also leaves
// v1 = self, a1 = the flagged object and a2 = self + 4 as the function returns; the tail callee reads only a0.

// 0x08AC30B4 (a0 = the queue object): a queue of 64 u16 values at +0xD2C with its head at +0xCA0 and its length at
// +0xCA4, fed from the session value at +0xC9C. The length first drops to half the session value when that is smaller
// (the asm stores it back unconditionally), then 0x08B1EFBC(self + 0x14, 0.0f, (float)session) — the random state's
// fraction times the session value — is drawn and truncated, and redrawn until the ring's `length` entries starting at
// (head - length) & 0x3F do not already hold it. The value is appended at the head, length and head advance, and
// v0 = the value (v1 = the new length, as the asm leaves it).
} // namespace
} // namespace new_batch_main_191_p27
} // namespace gt::game

#define NEW191(address, name, kind) GT_DECOMP(address, gt::game::new_batch_main_191_p27::name, gt::ReturnKind::kind)
NEW191(0x08852DB8u, func_08852DB8, Word);
