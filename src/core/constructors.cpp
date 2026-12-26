// Constructor-shaped code the compiler emits many times over, one body per shape and a table with
// each instance's constants:
//   construct_and_set_table(this)  base(this); *this = table;   (a derived constructor: the base
//                                  one first, then the object's own vtable)
//   stride_walk(begin, end)        do { more = begin != end; begin += stride; } while (more);
//                                  (the loop of an array destructor whose element destructor is
//                                  empty: it walks the array and changes nothing else)
// Listed: the ones the race path calls (the harness compared them equal); the others stay
// recompiled until a run reaches them.

#include "decomp_registry.hpp"
#include "guest_call.hpp"

#include <unordered_map>

namespace gt::core {
namespace {

struct Constructor {
    std::uint32_t base;
    std::uint32_t table;
};

std::unordered_map<std::uint32_t, Constructor> &constructor_table() {
    static std::unordered_map<std::uint32_t, Constructor> table;
    return table;
}

} // namespace

struct ConstructorRegistrar {
    ConstructorRegistrar(std::uint32_t entry, std::uint32_t base, std::uint32_t table) {
        constructor_table()[entry] = {base, table};
    }
};

// construct_and_set_table(this): the base constructor, then the instance's table in *this
// (v0 is left holding the table's address, as in the original).
void construct_and_set_table(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const Constructor &c = constructor_table().at(ctx.pc);
    const std::uint32_t self = ctx.gpr[4];
    GuestFrame frame(ctx, 0x10u);
    call_guest(rt, ctx, c.base, {});
    rt.memory().store32(self, c.table);
    ctx.gpr[2] = c.table;
}

// stride_walk(begin, end): only registers change (a0 ends one stride past `end`).
void stride_walk(psprecomp::Runtime &, psprecomp::AllegrexContext &ctx) {
    const std::uint32_t stride = constructor_table().at(ctx.pc).table;
    bool more;
    do {
        more = ctx.gpr[5] != ctx.gpr[4];
        ctx.gpr[4] += stride;
    } while (more);
}

} // namespace gt::core

#define GT_DECOMP_CONSTRUCT(entry, base, table)                                                          \
    static const ::gt::core::ConstructorRegistrar GT_DECOMP_CAT(gt_constructor_, __LINE__){(entry), (base), (table)}; \
    GT_DECOMP(entry, gt::core::construct_and_set_table, gt::ReturnKind::Word)
#define GT_DECOMP_STRIDE_WALK(entry, stride)                                                             \
    static const ::gt::core::ConstructorRegistrar GT_DECOMP_CAT(gt_constructor_, __LINE__){(entry), 0u, (stride)}; \
    GT_DECOMP(entry, gt::core::stride_walk, gt::ReturnKind::Void)


// The rest of this shape's cluster, found by tools.shapes (2026-10-13): the same instructions with another
// base (the jal) and table (lui/addiu, relocated by the load base). Registered: the ones a gate route reached.


// Batch 139 (2026-10-25): the rest of these families, which no route reaches — verified by synthetic cases
// (tools.decomp_gate synth); rows from tools.family_rows (each argument mapped from the template's own row). A commented row had no
// comparable synthetic case (every one faulted in the original), so nothing verifies it yet.
