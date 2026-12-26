// Forwarders the compiler emits many times over, one body per shape and a table with each
// instance's constants:
//   call_and_return  `addiu $sp, -16; sw $ra; jal target; ...; jr $ra`  return target(args...);
//                    (a non-tail call: same arguments, the callee's results come back unchanged)
//   store_and_jump   `lui/addiu $v0, table; j target; sw $v0, 0($a0)`  *this = table; target(this, ...)
//                    (the shape of a destructor resetting the object's vtable before the base one)
// Listed: the ones the race path calls (the harness compared them equal); the others stay
// recompiled until a run reaches them.

#include "decomp_registry.hpp"
#include "guest_call.hpp"

#include <unordered_map>

namespace gt::core {
namespace {

struct Forwarder {
    std::uint32_t target;
    std::uint32_t stored;
};

std::unordered_map<std::uint32_t, Forwarder> &forwarder_table() {
    static std::unordered_map<std::uint32_t, Forwarder> table;
    return table;
}

} // namespace

struct ForwarderRegistrar {
    ForwarderRegistrar(std::uint32_t entry, std::uint32_t target, std::uint32_t stored) {
        forwarder_table()[entry] = {target, stored};
    }
};

// call_and_return(args...) -> target(args...): v0, v1 and $f0 as the target left them.
void call_and_return(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const std::uint32_t target = forwarder_table().at(ctx.pc).target;
    GuestFrame frame(ctx, 0x10u);
    const GuestResult result = call_guest(rt, ctx, target, {}, {});
    ctx.gpr[2] = result.v0;
    ctx.gpr[3] = result.v1;
    ctx.fpr[0] = result.f0;
}

// store_and_jump(this, ...): *this = the instance's table, then continue in the target.
void store_and_jump(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const Forwarder &f = forwarder_table().at(ctx.pc);
    ctx.gpr[2] = f.stored;  // the original builds the table in v0 and jumps with it there (a target that leaves v0
                            // alone returns it: synthetic cases, func_088F6284)
    rt.memory().store32(ctx.gpr[4], f.stored);
    tail_call(ctx, f.target, {});
}

} // namespace gt::core

#define GT_DECOMP_FORWARDER_(fn, returns, entry, target, stored)                                       \
    static const ::gt::core::ForwarderRegistrar GT_DECOMP_CAT(gt_forwarder_, __LINE__){(entry), (target), (stored)}; \
    GT_DECOMP(entry, gt::core::fn, returns)
#define GT_DECOMP_CALL_RETURN(entry, target) \
    GT_DECOMP_FORWARDER_(call_and_return, gt::ReturnKind::DoubleWord, entry, target, 0u)
#define GT_DECOMP_STORE_JUMP(entry, stored, target) \
    GT_DECOMP_FORWARDER_(store_and_jump, gt::ReturnKind::Word, entry, target, stored)

GT_DECOMP_CALL_RETURN(0x088A41FCu, 0x088A3844u);
GT_DECOMP_CALL_RETURN(0x08927BC8u, 0x0892074Cu);

GT_DECOMP_STORE_JUMP(0x0887BEB0u, 0x08CBFE58u, 0x08AF20E8u);
GT_DECOMP_STORE_JUMP(0x0880B5D8u, 0x08CBCDC0u, 0x08B64654u);

// Batch 138 (2026-10-25): the rest of these families, which no route reaches — verified by synthetic cases
// (tools.decomp_gate synth); rows generated from each member's own words by tools.family_members. A commented row
// had no comparable synthetic case (every one faulted in the original), so nothing verifies it yet.
// GT_DECOMP_STORE_JUMP(0x08ACFFC4u, 0x08CD6B88u, 0x08AC0194u);  // no comparable synthetic case yet
// GT_DECOMP_STORE_JUMP(0x08AD414Cu, 0x08CD6DA8u, 0x08AD4430u);  // no comparable synthetic case yet
// GT_DECOMP_CALL_RETURN(0x08B14708u, 0x08B144F0u);  // no comparable synthetic case yet
// GT_DECOMP_CALL_RETURN(0x08B52A48u, 0x08B52A48u);  // no comparable synthetic case yet
// GT_DECOMP_CALL_RETURN(0x08B52D24u, 0x08B52A48u);  // no comparable synthetic case yet
// GT_DECOMP_CALL_RETURN(0x08C314BCu, 0x08AA29A8u);  // no comparable synthetic case yet

// Batch 151: more members of the 0x08838DA8 family (tools.family_rows), verified by synthetic cases.
// GT_DECOMP_CALL_RETURN(0x08B14708u, 0x08B144F0u);  // no comparable synthetic case yet
// GT_DECOMP_CALL_RETURN(0x08B52A48u, 0x08B52A48u);  // no comparable synthetic case yet
// GT_DECOMP_CALL_RETURN(0x08B52D24u, 0x08B52A48u);  // no comparable synthetic case yet
// GT_DECOMP_CALL_RETURN(0x08C314BCu, 0x08AA29A8u);  // no comparable synthetic case yet

// Batch 151: more members of the 0x0887BEB0 family (tools.family_rows), verified by synthetic cases.
// GT_DECOMP_STORE_JUMP(0x08ACFFC4u, 0x08CD6B88u, 0x08AC0194u);  // no comparable synthetic case yet
// GT_DECOMP_STORE_JUMP(0x08AD414Cu, 0x08CD6DA8u, 0x08AD4430u);  // no comparable synthetic case yet
