// New batch main-1579 (main-session redraft of functions the gate mismatched or skipped). Phase A functions, structured C
// from tools.disasm. Every body follows its asm: delay slots run before the call or branch, v0 is set on every exit path,
// every argument register a callee reads is passed, signed compares/loads as the asm.
// Before registering: run the audits (frame_audit, literal_check, sp_loads, arg_reads) and the synthetic gate; drop what never compares.
#include "decomp_registry.hpp"
#include "gt/game/hot_common.hpp"
#include "guest_call.hpp"

#include <algorithm>
#include <cstdint>
#include <initializer_list>

namespace gt::game {
namespace new_batch_main_1579 {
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

// A call through a register that already holds `v0` (the asm's jalr target or a leftover v0): v0 is set before the jump.
u32 call_with_v0(Runtime &rt, AllegrexContext &ctx, u32 v0, u32 target, std::initializer_list<u32> arguments) {
    ctx.gpr[2] = v0;
    return call(rt, ctx, target, arguments);
}

// A virtual call: `lw v0, slot; jalr v0`. The callee starts with v0 = its own address.
u32 virtual_call(Runtime &rt, AllegrexContext &ctx, u32 target, std::initializer_list<u32> arguments) {
    return call_with_v0(rt, ctx, target, target, arguments);
}

// A call with float arguments; leaves v0, v1 and f0 as the callee does.
void call_float(Runtime &rt, AllegrexContext &ctx, u32 target, std::initializer_list<u32> arguments, std::initializer_list<float> floats) {
    const auto result = call_guest(rt, ctx, target, arguments, floats);
    ctx.gpr[2] = result.v0;
    ctx.gpr[3] = result.v1;
    ctx.fpr[0] = result.f0;
}

u32 byte_at(Runtime &rt, u32 address) { return rt.memory().load8(address); }
void put8(Runtime &rt, u32 address, u32 value) { rt.memory().store8(address, static_cast<std::uint8_t>(value)); }

// The unlink tail shared by 08985F70, 08A40178, 08A6D420, 08A6658C and 08A672B4 (field offset and vtable differ):
// *self = vtable; the node at (field's word - 0xC) is unlinked through 0x08B8542C unless the list sentinel 0x08D74FD0.
void unlink_node(Runtime &rt, AllegrexContext &ctx, u32 self, u32 field, u32 vtable) {
    const u32 link = word(rt, self + field);
    const u32 node = link - 0xCu;
    put(rt, self, vtable);
    if (node != 0x08D74FD0u) {
        const u32 out = ctx.gpr[29];
        const s32 status = static_cast<s32>(call(rt, ctx, 0x08B60804u, {link - 4u, 0xFFFFFFFFu}));
        if (status <= 0) call(rt, ctx, 0x08B8542Cu, {node, out});
    }
}

// The lazily built pair shared by 08B8E808, 08B934E0 and 08C4462C: while the flag byte is zero and 0x08B6441C answers non-zero,
// the object gets its vtable, its name and a cleared first word, then 0x08B64494 runs. The object's address is the answer.
void lazy_object(Runtime &rt, AllegrexContext &ctx, u32 flag, u32 object, u32 name, u32 vtable) {
    if (byte_at(rt, flag) == 0u && call(rt, ctx, 0x08B6441Cu, {flag}) != 0u) {
        put(rt, object + 8u, vtable);
        put(rt, object + 4u, name);
        put(rt, object, 0u);
        call(rt, ctx, 0x08B64494u, {flag});
    }
    ctx.gpr[2] = object;
}

// The dispatcher shared by 089D9E8C, 089D9F04, 089D9FF8 and 089DA838: the vtable's slot is read first, then a set flag byte at
// +0x8C calls the vtable's entry 0x1C8 and the slot is called with the remaining count; returns the slot's answer.
u32 flag_then_slot(Runtime &rt, AllegrexContext &ctx, u32 self, u32 index, u32 slot_offset) {
    const u32 vtable = word(rt, self);
    u32 v0 = byte_at(rt, self + 0x8Cu);
    const u32 slot = word(rt, vtable + slot_offset);
    if (v0 != 0u) {
        const u32 done = virtual_call(rt, ctx, word(rt, vtable + 0x1C8u), {self});
        v0 = done - index;
        index = v0 - 1u;
    }
    return call_with_v0(rt, ctx, v0, slot, {self, index});
}

// 089D9E8C and its two twins share the dispatcher; only the tail target and the slot differ.
void dispatch_tail(Runtime &rt, AllegrexContext &ctx, u32 slot_offset, u32 tail) {
    const u32 self = ctx.gpr[4];
    const u32 index = ctx.gpr[5];
    const u32 extra = ctx.gpr[6];
    const u32 answer = flag_then_slot(rt, ctx, self, index, slot_offset);
    tail_call(ctx, tail, {answer, extra});
}

// 088A2198: a constructor for the table element (count 0x7C-byte records; each points back at the object).




// Returns a float: the sum of three floats at +0xC, +0x10 and +0x14 of the answer (v0 stays the answer).

} // namespace
} // namespace new_batch_main_1579
} // namespace gt::game

#define NEWM(address, name, kind) GT_DECOMP(address, gt::game::new_batch_main_1579::name, gt::ReturnKind::kind)
