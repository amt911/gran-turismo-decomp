// Hot batch 70: two function-local-static families found with `tools.family_members` (PR #178) over the call probe of the five routes
// (`tools.decomp_gate probe`: every function of up to 70 instructions not yet decompiled, run with --decomp off; the reached ones grouped by
// instruction shape). Neither family is a straight-line one: the guarded constructions branch on the C++ guard byte, so each function's
// comment lists the branches the compared cases of the fast gate do not take, checked against the asm by hand reading the branch TARGET.
//
// Families:
//  - "guarded static object" (35 instructions, new, 37 members): `static T x(source, size);` inside a function: if the guard byte is 0 and
//    func_08B6441C(guard) lets this caller build it, the object is constructed (constructor(this, source, size)), its first word is set to the
//    class's vtable-like constant, the accessor of the static it depends on is called, and func_08B64494(guard) releases the guard (a tail call);
//  - "empty container accessor" (32 instructions, batch 68 / PR #176): the same guard around an empty container; 12 more members. The
//    implementation is the one of batch 68, kept as this file's own copy so this PR does not depend on that one.
//
// Every member's constants and call targets were read from its own relocated words (`tools.family_members`, which resolves each `lui`/`addiu`
// pair against the ELF relocations' segment, and checks every jal / j target against the raw word), after the tool had reported that no other
// word of the member differs from the family's template. The first member (func_08B9FA50) was read by hand in full to write the template.
// Every call_guest / tail_call passes the argument registers the original sets before the jal (a0-a3, t0-t3): the ones it leaves alone keep
// the caller's value, which call_guest copies from ctx.

#include "decomp_registry.hpp"
#include "gt/game/hot_common.hpp"
#include "guest_call.hpp"

#include <cstdint>

namespace gt::game {
namespace hot_batch_70 {
namespace {

using namespace gt::game::hot;

constexpr std::uint32_t kGuardAcquire = 0x08B6441Cu; // (guard) -> whether this caller must construct (C++ static locals)
constexpr std::uint32_t kGuardRelease = 0x08B64494u; // (guard)
constexpr std::uint32_t kAtExit = 0x08B77B1Cu;       // (function): registers a destructor for exit

// Guarded static object. Original order:
//   v0 = hi(guard) (the relocated `lui`; also the result of the early exit); if the byte at guard is not 0: return;
//   if func_08B6441C(guard) == 0: return 0 (another caller is building it);
//   if object != 0 (the compiler's `this` check of the placement new; the address is a constant, so it always holds):
//     constructor(object, source, size); object[0] = vtable (the store sits in the delay slot of the next call, so it is done before it runs);
//     registrar() (the accessor of another function-local static; it loads its own guard first and reads no argument);
//   tail call func_08B64494(guard).
// v0 is hi(guard) when the guard byte is already set, 0 when the acquire fails, else whatever the release leaves.
// Branches the routes do not take (checked against the asm by hand, reading the branch TARGETS; the 37 members have the same words as func_08B9FA50
// apart from the relocated constants and call targets): func_08B6441C answering 0 (another caller is building it): the beqz lands on the epilogue
// (lw ra / s1 / s0, jr ra) with v0 = 0, the delay slot only sets v1; the null `object` (beqz v1): lands on `move a0, s0` and the same tail call
// to the release, skipping the construction (the delay slot a2 = size is dead). Every member's object is a constant address above the load base,
// so that one cannot happen; it is kept because the original tests it.
void guarded_static_object(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx, std::uint32_t guard, std::uint32_t object,
                           std::uint32_t source, std::uint32_t size, std::uint32_t constructor, std::uint32_t vtable,
                           std::uint32_t registrar) {
    {
        GuestFrame frame(ctx, 0x10u);
        if (static_cast<std::int8_t>(rt.memory().load8(guard)) != 0) {
            ctx.gpr[2] = (guard + 0x8000u) & 0xFFFF0000u;
            return;
        }
        if (call_guest(rt, ctx, kGuardAcquire, {guard}) == 0u) {
            ctx.gpr[2] = 0u;
            return;
        }
        if (object != 0u) {
            (void)call_guest(rt, ctx, constructor, {object, source, size});
            put(rt, object, vtable);
            (void)call_guest(rt, ctx, registrar, {});
        }
    }
    tail_call(ctx, kGuardRelease, {guard});
}

// The accessor of a function-local static container: while its guard byte is 0 and func_08B6441C(guard) lets this caller build it, the container is
// made empty (+16 = +12 = its header at +4; +4, +8, +20 cleared), func_08B64494(guard) releases the guard and func_08B77B1C(destructor) registers
// the destructor for exit. v0 = the container's address.
// Branches the routes do not take (checked against the asm by hand, reading the branch targets): func_08B6441C answering 0 (another caller is
// building it: the beqz lands on the epilogue, and v0 = the object is set there; the delay slot a0 = guard is dead).
void get_empty_container(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx, std::uint32_t guard, std::uint32_t object,
                         std::uint32_t destructor) {
    {
        GuestFrame frame(ctx, 0x10u);
        if (static_cast<std::int8_t>(rt.memory().load8(guard)) == 0 && call_guest(rt, ctx, kGuardAcquire, {guard}) != 0u) {
            put(rt, object + 16u, object + 4u);
            put(rt, object + 20u, 0u);
            put(rt, object + 4u, 0u);
            put(rt, object + 8u, 0u);
            put(rt, object + 12u, object + 4u);
            (void)call_guest(rt, ctx, kGuardRelease, {guard});
            (void)call_guest(rt, ctx, kAtExit, {destructor});
        }
    }
    ctx.gpr[2] = object;
}

} // namespace

} // namespace hot_batch_70
} // namespace gt::game

#define HOT70(address, name, kind) GT_DECOMP(address, gt::game::hot_batch_70::name, gt::ReturnKind::kind)
