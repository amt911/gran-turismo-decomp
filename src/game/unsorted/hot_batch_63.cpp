// Hot batch 63: more functions with branches or loops that the four pad routes reach (call probe as in batches 57-62). As in
// batches 60-62, each function's comment lists the branches the compared cases of the fast gate do not take (found with
// `tools.decomp_gate coverage`); those were compared against the asm by hand, reading the branch TARGET (a value set in a
// delay slot is the result only if the target does not overwrite it). Their classes aren't known yet, so they keep their
// addresses as names. Written from the asm; the generated code was only a reading aid.
//
// Families in this batch (same body, other constants): the range-copy / fill loops over func_08A6972C and func_08A76ABC, the
// "call the virtual destructor of every element" loops (strides 40 / 48), the clamp pair func_08C4045C / func_08C3FEB8 and the
// singleton accessors of an empty ordered container (a function-local static with a guard byte, table below).

#include "decomp_registry.hpp"
#include "gt/game/hot_common.hpp"
#include "guest_call.hpp"

#include <cstdint>
#include <unordered_map>

namespace gt::game {
namespace hot_batch_63 {
namespace {

using namespace gt::game::hot;

constexpr std::uint32_t kGuardAcquire = 0x08B6441Cu;    // (guard) -> whether this caller must construct (C++ static locals)
constexpr std::uint32_t kGuardRelease = 0x08B64494u;    // (guard)
constexpr std::uint32_t kAtExit = 0x08B77B1Cu;          // (function): registers a destructor for exit
// The static of an accessor: an empty ordered container (words +4 / +8 cleared, +12 / +16 pointing at its header +4, +20 = 0) built the first
// time, under the guard byte, with its destructor registered for exit. Returns the container's address.
struct EmptyContainerStatic {
    std::uint32_t guard;
    std::uint32_t object;
    std::uint32_t destructor;
};

const std::unordered_map<std::uint32_t, EmptyContainerStatic> &container_table() {
    static const std::unordered_map<std::uint32_t, EmptyContainerStatic> table = {
        {0x08BF0630u, {0x08D76B08u, 0x08D76B14u, 0x0898AA7Cu}}, {0x08C0919Cu, {0x08D76E70u, 0x08D76E7Cu, 0x089E2ED4u}},
        {0x08C12FF8u, {0x08D77068u, 0x08D77074u, 0x08A08EE8u}}, {0x08C0FAF0u, {0x08D76FF8u, 0x08D77004u, 0x08A027B8u}},
        {0x08C14764u, {0x08D77090u, 0x08D7709Cu, 0x08A0E040u}}, {0x08BF4BE8u, {0x08D76C50u, 0x08D76C78u, 0x089A1564u}},
        {0x08BEF7E8u, {0x08D76AE0u, 0x08D76AECu, 0x089842C4u}}, {0x08BF4B68u, {0x08D76C48u, 0x08D76C60u, 0x089A1574u}},
        {0x08C0EEA8u, {0x08D76FA8u, 0x08D76FB4u, 0x089FEC08u}}, {0x08C0B478u, {0x08D76EE8u, 0x08D76EF4u, 0x089F4630u}},
    };
    return table;
}

} // namespace

// func_08B590D0(): func_08C7AC48(0); then the object in the graphics state's word +52 (when set) is passed to func_08C7AC20(object, 0), and the word is
// cleared. v0 = that call's result, or 0.
void func_08B590D0(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x10u);
    (void)call_guest(rt, ctx, 0x08C7AC48u, {0u});
    const std::uint32_t object = word(rt, kGuState + 52u);
    ctx.gpr[2] = object;
    if (object != 0u) ctx.gpr[2] = call_guest(rt, ctx, 0x08C7AC20u, {object, 0u});
    put(rt, kGuState + 52u, 0u);
}

// get_empty_container(): the accessor of a function-local static container. While its guard byte is 0 and func_08B6441C(guard) lets this caller build it,
// the container is made empty (+16 = +12 = its header at +4; +4, +8, +20 cleared), func_08B64494(guard) releases the guard and func_08B77B1C(destructor)
// registers the destructor for exit. v0 = the container's address. The three constants of each instance are in container_table().
// Branches the routes do not take (checked against the asm by hand, reading the branch targets): func_08B6441C answering 0 (another caller is
// building it: only the address is returned).
void get_empty_container(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const EmptyContainerStatic &s = container_table().at(ctx.pc);
    {
        GuestFrame frame(ctx, 0x10u);
        if (static_cast<std::int8_t>(rt.memory().load8(s.guard)) == 0 && call_guest(rt, ctx, kGuardAcquire, {s.guard}) != 0u) {
            put(rt, s.object + 16u, s.object + 4u);
            put(rt, s.object + 20u, 0u);
            put(rt, s.object + 4u, 0u);
            put(rt, s.object + 8u, 0u);
            put(rt, s.object + 12u, s.object + 4u);
            (void)call_guest(rt, ctx, kGuardRelease, {s.guard});
            (void)call_guest(rt, ctx, kAtExit, {s.destructor});
        }
    }
    ctx.gpr[2] = s.object;
}

} // namespace hot_batch_63
} // namespace gt::game

#define HOT63(address, name, kind) GT_DECOMP(address, gt::game::hot_batch_63::name, gt::ReturnKind::kind)
// Written but not registered: func_088A964C is compared 0 (no route calls it: calls 0); func_08B590D0, func_08B58E28, func_08B83C84, func_08B83C2C and
// func_08B8421C are all "not comparable" (every case reaches a Sony import stub, func_08C7AC48 / 08C7AC08 / 08C7B058 / 08C7B0A0 / 08C7B0C0, that the
// harness can neither replay nor record).
// HOT63(0x08B590D0u, func_08B590D0, Word);
// HOT63(0x08B58E28u, func_08B58E28, Word);
// HOT63(0x08B83C84u, func_08B83C84, Word);
// Batch 141 (2026-10-25): the rest of this family, which no route reaches — verified by synthetic cases.
// HOT63(0x08C4130Cu, func_08C4130C, Word);  // compared equal, but the synthetic sabotage went undetected: not verified
// HOT63(0x08C41374u, func_08C41374, Word);  // compared equal, but the synthetic sabotage went undetected: not verified
// HOT63(0x08C415A4u, func_08C415A4, Word);  // compared equal, but the synthetic sabotage went undetected: not verified
// HOT63(0x08C4160Cu, func_08C4160C, Word);  // compared equal, but the synthetic sabotage went undetected: not verified
// HOT63(0x08C41674u, func_08C41674, Word);  // compared equal, but the synthetic sabotage went undetected: not verified
#define HOT63_CONTAINER(address) HOT63(address, get_empty_container, Word)
HOT63_CONTAINER(0x08BF0630u);
HOT63_CONTAINER(0x08C0919Cu);
HOT63_CONTAINER(0x08C12FF8u);
HOT63_CONTAINER(0x08C0FAF0u);
HOT63_CONTAINER(0x08C14764u);
HOT63_CONTAINER(0x08BF4BE8u);
HOT63_CONTAINER(0x08BEF7E8u);
HOT63_CONTAINER(0x08BF4B68u);
HOT63_CONTAINER(0x08C0EEA8u);
HOT63_CONTAINER(0x08C0B478u);
#undef HOT63_CONTAINER
#undef HOT63
