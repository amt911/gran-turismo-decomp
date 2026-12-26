// Object factories the compiler emits once per class, one body per shape and a table with each
// instance's constants:
//   make_instance(out)        obj = allocate(size, align); construct(obj); return init(out, &obj);
//                             (a new object of the class, handed to the holder `out`)
//   assign_from_factory(out)  Holder tmp; make(&tmp); if (out != &tmp) holder_reset(out, tmp);
//                             holder_destroy(&tmp);
// Listed: the ones the race path calls (the harness compared them equal); the others stay
// recompiled until a run reaches them.

#include "decomp_registry.hpp"
#include "guest_call.hpp"

#include <unordered_map>

namespace gt::core {
namespace {

constexpr std::uint32_t kHolderReset = 0x08A5BAD8u;    // (holder, object): src/core/refcount.cpp
constexpr std::uint32_t kHolderDestroy = 0x08A5B9ECu;  // (holder): src/core/refcount.cpp

struct Factory {
    std::uint32_t size;
    std::uint32_t align;
    std::uint32_t allocate;
    std::uint32_t construct;
    std::uint32_t init;
};

std::unordered_map<std::uint32_t, Factory> &factory_table() {
    static std::unordered_map<std::uint32_t, Factory> table;
    return table;
}

} // namespace

struct FactoryRegistrar {
    FactoryRegistrar(std::uint32_t entry, Factory factory) { factory_table()[entry] = factory; }
};

// make_instance(out) -> init(out, &obj) for a freshly allocated and constructed object.
void make_instance(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const Factory &f = factory_table().at(ctx.pc);
    const std::uint32_t out = ctx.gpr[4];
    GuestFrame frame(ctx, 0x20u);
    const std::uint32_t object = call_guest(rt, ctx, f.allocate, {f.size, f.align});
    call_guest(rt, ctx, f.construct, {object});
    rt.memory().store32(frame.at(0u), object);
    ctx.gpr[2] = call_guest(rt, ctx, f.init, {out, frame.at(0u)});
}

// assign_from_factory(out): out = a new object from the instance's make function.
void assign_from_factory(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const std::uint32_t make = factory_table().at(ctx.pc).init;
    const std::uint32_t out = ctx.gpr[4];
    GuestFrame frame(ctx, 0x20u);
    const std::uint32_t tmp = frame.at(0u);
    call_guest(rt, ctx, make, {tmp});
    if (out != tmp) call_guest(rt, ctx, kHolderReset, {out, rt.memory().load32(tmp)});
    ctx.gpr[2] = call_guest(rt, ctx, kHolderDestroy, {tmp});
}

} // namespace gt::core

#define GT_DECOMP_MAKE(entry, size, align, allocate, construct, init)                                    \
    static const ::gt::core::FactoryRegistrar GT_DECOMP_CAT(gt_factory_, __LINE__){                      \
        (entry), {(size), (align), (allocate), (construct), (init)}};                                    \
    GT_DECOMP(entry, gt::core::make_instance, gt::ReturnKind::Word)
#define GT_DECOMP_ASSIGN_MAKE(entry, make)                                                               \
    static const ::gt::core::FactoryRegistrar GT_DECOMP_CAT(gt_factory_, __LINE__){(entry), {0u, 0u, 0u, 0u, (make)}}; \
    GT_DECOMP(entry, gt::core::assign_from_factory, gt::ReturnKind::Word)



// Batch 139 (2026-10-25): the rest of these families, which no route reaches — verified by synthetic cases
// (tools.decomp_gate synth); rows from tools.family_rows (each argument mapped from the template's own row). A commented row had no
// comparable synthetic case (every one faulted in the original), so nothing verifies it yet.
// GT_DECOMP_MAKE(0x08A12E38u, 0x7C0u, 0x4u, 0x08A5BC20u, 0x08A12C54u, 0x089C15F4u);
