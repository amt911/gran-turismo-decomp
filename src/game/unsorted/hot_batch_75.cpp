// Hot batch 75: the remaining reached members of the shape families that earlier batches (and src/core/, hot_leaves.cpp, organizer.cpp) have a
// template for. The call probe is the one of batches 70-74 (every function of up to 70 instructions not yet decompiled, run on the five routes with
// --decomp off), the reached ones grouped by instruction shape with `tools.family_members` (batches 73 and 74 excluded with --exclude-ref).
// Every member here was compared with its family's template word by word (`tools.family_members`: the words that differ are only the relocated
// constants, a displacement and the jal / j target, never a register or a stack offset; no `!!` line), its constants and call targets come from the
// member's own relocated words, and `--check` re-reads every row of this file against them. Each helper below was read by hand against the asm of
// one member of its family (the generated code was only a reading aid). Each helper's comment lists the branches the compared cases of the fast gate
// do not take; those were compared against the asm by hand, reading the branch TARGET (a value set in a delay slot is the result only if the target
// does not overwrite it). Their classes aren't known yet, so they keep their addresses as names.
//
// Families (the implementation is the one of the template, with this member's constants):
//  - the 2-instruction leaves: "return the first argument" (func_089304C8 of src/core/leaves.cpp), "jump to another function" (src/core/thunks.cpp),
//    "set a1 to 0 / 1, jump", "set a0 to 1, jump", "add a displacement to a0, jump" (func_088DA458), "load a0 = *(a0 + n), jump"
//    (func_0885E314 of src/core/accessors.cpp), "return *(a0 + n)", "return a constant" and the empty function;
//  - "load, then call and return" (7 instructions, func_08891608 of hot_leaves.cpp): v0 = target(*(a0 + n));
//  - "store a vtable and return it" (4 instructions, func_088AFB14);
//  - "call, then tail call with the same this" (10 instructions, func_0890B5A0); "call, then tail call with this + n" (func_088F12E0);
//    "vtable, then tail call with this + n" (func_08B0DDDC); "swap the two arguments and jump" (func_089A8978);
//  - "record query" (15 instructions, func_08932AEC): the record func_08936584 fills from a key stored in the object, one halfword read back;
//  - "function-local static" (9 instructions, func_08809AF8): *slot = target();
//  - "holder-core getter" (37 instructions, the shape of func_0882F404 of src/game/race/organizer.cpp; the four members left over by batch 74): the engine object of
//    a holder, one of its getters, the integer written into a result holder (func_08A85B1C here, func_08A97A6C in the template);
//  - "use of a holder's object" (19 instructions, MWatcher_append): the holder made by `make`, `use(object)`, the holder released;
//  - "object factories" (func_0880A414 and func_0880A464 of src/core/factories.cpp).
//
// Left out (they stay recompiled): the "clamp step" (batches 63 / 65 / 68), "range erase" and "holder conversion" members that batch 74 wrote but did not
// register (no compared case changed memory / not comparable), func_08825AE8 and func_08825B74 (checkIn waits on the UMD drive, allocateResource creates
// threads: not comparable), the organizer setters func_0885E9EC / func_0885E9F8 / func_0885E778 / func_0885E788 (organizer.cpp lists them as compared 0 in
// every run), func_08A042F4 / func_08A0BE48 / func_0886FC04 and the other single members of families whose template is a one-off and whose body differs from
// it in more than constants.
//
// Every call_guest / tail_call passes the argument registers the original sets before the jal (a0-a3, t0-t3): the ones it leaves alone keep
// the caller's value, which call_guest copies from ctx.

#include "decomp_registry.hpp"
#include "gt/game/hot_common.hpp"
#include "guest_call.hpp"

#include <cstdint>

namespace gt::game {
namespace hot_batch_75 {
namespace {

using namespace gt::game::hot;

constexpr std::uint32_t kReleaseLocal = 0x08A5B9ECu; // destroys a temporary holder
constexpr std::uint32_t kAssignSmart = 0x08A5BAD8u;  // (dst, value): smart-pointer assignment
constexpr std::uint32_t kReportNull = 0x08A5BB7Cu;   // (message): the original's null-object assert
constexpr std::uint32_t kAllocate = 0x08A5BC20u;     // (size, align): the object factories' allocator

// func_08A5BB7C(message) when `object` is null (the original's null-object assert); the code goes on regardless.
// Branches the routes do not take (checked against the asm by hand, reading the branch targets): the null object (the bnez falls through to the call,
// whose delay slot loads a0 = message, then the code continues with the null pointer as on the other path).
void null_check(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx, std::uint32_t object, std::uint32_t message) {
    if (object == 0u) (void)call_guest(rt, ctx, kReportNull, {message});
}

// return_first(a): v0 = a0.
void return_first(psprecomp::Runtime &, psprecomp::AllegrexContext &ctx) { ctx.gpr[2] = ctx.gpr[4]; }

// thunk(...): the jump to `target`, every argument as it is.
void thunk(psprecomp::Runtime &, psprecomp::AllegrexContext &ctx, std::uint32_t target) { tail_call(ctx, target, {}); }

// tail_a1_zero / tail_a1_one(a0, ...): target(a0, 0 / 1) (a1 set in the delay slot of the jump).
void tail_a1_zero(psprecomp::Runtime &, psprecomp::AllegrexContext &ctx, std::uint32_t target) { tail_call(ctx, target, {ctx.gpr[4], 0u}); }
void tail_a1_one(psprecomp::Runtime &, psprecomp::AllegrexContext &ctx, std::uint32_t target) { tail_call(ctx, target, {ctx.gpr[4], 1u}); }

// tail_a0_one(...): target(1) (a0 set in the delay slot of the jump).
void tail_a0_one(psprecomp::Runtime &, psprecomp::AllegrexContext &ctx, std::uint32_t target) { tail_call(ctx, target, {1u}); }

// forward_add(this): target(this + offset).
void forward_add(psprecomp::Runtime &, psprecomp::AllegrexContext &ctx, std::uint32_t target, std::uint32_t offset) {
    tail_call(ctx, target, {ctx.gpr[4] + offset});
}

// forward_load(this): target(*(this + offset)).
void forward_load(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx, std::uint32_t target, std::uint32_t offset) {
    tail_call(ctx, target, {word(rt, ctx.gpr[4] + offset)});
}

// field_getter(this): v0 = *(this + offset).
void field_getter(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx, std::uint32_t offset) { ctx.gpr[2] = word(rt, ctx.gpr[4] + offset); }

// nothing(): the original is a bare `jr ra`.
void nothing(psprecomp::Runtime &, psprecomp::AllegrexContext &) {}

// constant(): v0 = the constant (set in the delay slot of the `jr ra`).
void constant(psprecomp::Runtime &, psprecomp::AllegrexContext &ctx, std::uint32_t value) { ctx.gpr[2] = value; }

// load_then_call(this, a1, a2, a3): v0 = target(*(this + offset), a1, a2, a3).
void load_then_call(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx, std::uint32_t target, std::uint32_t offset) {
    const std::uint32_t object = word(rt, ctx.gpr[4] + offset);
    GuestFrame frame(ctx, 0x10u);
    ctx.gpr[2] = call_guest(rt, ctx, target, {object, ctx.gpr[5], ctx.gpr[6], ctx.gpr[7]});
}

// store_vtable_return(this): *this = the vtable; v0 = the vtable (the store sits in the delay slot of the `jr ra`).
void store_vtable_return(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx, std::uint32_t vtable) {
    put(rt, ctx.gpr[4], vtable);
    ctx.gpr[2] = vtable;
}

// two_step(this, a1, a2, a3): first(this, a1, a2, a3), then second(this) (tail call; v0 as the first leaves it).
void two_step(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx, std::uint32_t first, std::uint32_t second) {
    const std::uint32_t self = ctx.gpr[4];
    {
        GuestFrame frame(ctx, 0x10u);
        ctx.gpr[2] = call_guest(rt, ctx, first, {self, ctx.gpr[5], ctx.gpr[6], ctx.gpr[7]});
    }
    tail_call(ctx, second, {self});
}

// call_then_tail_add(this, a1, a2, a3): first(this, a1, a2, a3), then second(this + offset) (tail call; v0 as the first leaves it).
void call_then_tail_add(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx, std::uint32_t first, std::uint32_t offset, std::uint32_t second) {
    const std::uint32_t self = ctx.gpr[4];
    {
        GuestFrame frame(ctx, 0x10u);
        ctx.gpr[2] = call_guest(rt, ctx, first, {self, ctx.gpr[5], ctx.gpr[6], ctx.gpr[7]});
    }
    tail_call(ctx, second, {self + offset});
}

// vtable_then_tail(this): *this = the vtable (v0 = it too), then target(this + offset) (tail call).
void vtable_then_tail(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx, std::uint32_t vtable, std::uint32_t target, std::uint32_t offset) {
    put(rt, ctx.gpr[4], vtable);
    ctx.gpr[2] = vtable;
    tail_call(ctx, target, {ctx.gpr[4] + offset});
}

// swapped_tail(a, b): v0 = a, then target(b, a) (tail call).
void swapped_tail(psprecomp::Runtime &, psprecomp::AllegrexContext &ctx, std::uint32_t target) {
    const std::uint32_t a = ctx.gpr[4];
    ctx.gpr[2] = a;
    tail_call(ctx, target, {ctx.gpr[5], a});
}

// static_init_store(): *slot = v0 = target() (a function-local static's initialiser).
void static_init_store(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx, std::uint32_t target, std::uint32_t slot) {
    GuestFrame frame(ctx, 0x10u);
    ctx.gpr[2] = call_guest(rt, ctx, target, {});
    put(rt, slot, ctx.gpr[2]);
}

// record_query(this, a1): the record func_08936584 fills (registry func_089363FC(), a1, the key words this[key_a] and this[key_b], a local at sp + 0);
// v0 = the halfword at sp + `half_offset` of the local.
void record_query(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx, std::uint32_t key_a, std::uint32_t key_b, std::uint32_t half_offset) {
    const std::uint32_t self = ctx.gpr[4];
    GuestFrame frame(ctx, 0x30u);
    const std::uint32_t registry = call_guest(rt, ctx, 0x089363FCu, {});
    (void)call_guest(rt, ctx, 0x08936584u, {registry, ctx.gpr[5], word(rt, self + key_a), word(rt, self + key_b), frame.at(0u)});
    ctx.gpr[2] = rt.memory().load16(frame.at(half_offset));
}

// holder_core_getter(out): the holder (sp + 4) `as` fills gives an object (`message` when null) whose engine object `core_of` returns; the holder is
// released; fill(result holder at sp + 0, method(engine object)); the result is assigned to `out` (func_08A5BAD8) when out is not that local holder;
// the local holder is released (v0 = that release's result).
// Branches the routes do not take (checked against the asm by hand, reading the branch targets): the null object (null_check); out being the local
// result holder (the beq skips func_08A5BAD8; its delay slot a0 = out is dead, the holder is released next).
void holder_core_getter(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx, std::uint32_t as, std::uint32_t message, std::uint32_t core_of,
                      std::uint32_t method, std::uint32_t fill) {
    const std::uint32_t out = ctx.gpr[4];
    GuestFrame frame(ctx, 0x20u);
    const std::uint32_t holder = frame.at(4u), result = frame.at(0u);
    (void)call_guest(rt, ctx, as, {holder});
    const std::uint32_t object = word(rt, holder);
    null_check(rt, ctx, object, message);
    const std::uint32_t core = call_guest(rt, ctx, core_of, {object});
    (void)call_guest(rt, ctx, kReleaseLocal, {holder});
    const std::uint32_t value = call_guest(rt, ctx, method, {core});
    (void)call_guest(rt, ctx, fill, {result, value});
    if (out != result) (void)call_guest(rt, ctx, kAssignSmart, {out, word(rt, result)});
    ctx.gpr[2] = call_guest(rt, ctx, kReleaseLocal, {result});
}

// holder_use(): the holder (sp + 0) `make` fills gives an object (`message` when null); use(object); the holder is released (v0 = that release's result).
// Branches the routes do not take (checked against the asm by hand, reading the branch targets): the null object (null_check).
void holder_use(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx, std::uint32_t make, std::uint32_t message, std::uint32_t use) {
    GuestFrame frame(ctx, 0x20u);
    (void)call_guest(rt, ctx, make, {frame.at(0u)});
    const std::uint32_t object = word(rt, frame.at(0u));
    null_check(rt, ctx, object, message);
    (void)call_guest(rt, ctx, use, {object});
    ctx.gpr[2] = call_guest(rt, ctx, kReleaseLocal, {frame.at(0u)});
}

// make_instance(out): an object of `size` bytes (allocator func_08A5BC20(size, 4)) built by construct(object), kept in the local at sp + 0 and handed to
// init(out, &local); v0 = init's result.
void make_instance(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx, std::uint32_t size, std::uint32_t construct, std::uint32_t init) {
    const std::uint32_t out = ctx.gpr[4];
    GuestFrame frame(ctx, 0x20u);
    const std::uint32_t object = call_guest(rt, ctx, kAllocate, {size, 4u});
    (void)call_guest(rt, ctx, construct, {object});
    put(rt, frame.at(0u), object);
    ctx.gpr[2] = call_guest(rt, ctx, init, {out, frame.at(0u)});
}

// assign_make(out): the holder (sp + 0) `make` fills, assigned to out (func_08A5BAD8) when out is not that local, then released (v0 = that release's result).
// Branches the routes do not take (checked against the asm by hand, reading the branch targets): out being the local holder (the beq skips
// func_08A5BAD8; its delay slot a0 = out is dead, the holder is released next).
void assign_make(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx, std::uint32_t make) {
    const std::uint32_t out = ctx.gpr[4];
    GuestFrame frame(ctx, 0x20u);
    const std::uint32_t local = frame.at(0u);
    (void)call_guest(rt, ctx, make, {local});
    if (out != local) (void)call_guest(rt, ctx, kAssignSmart, {out, word(rt, local)});
    ctx.gpr[2] = call_guest(rt, ctx, kReleaseLocal, {local});
}


// return_first rows
void func_08BAC230(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { return_first(rt, ctx); }
void func_08C45D74(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { return_first(rt, ctx); }
void func_08C45DD8(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { return_first(rt, ctx); }
void func_08C45DF8(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { return_first(rt, ctx); }
void func_08C45EC0(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { return_first(rt, ctx); }
void func_08C45F94(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { return_first(rt, ctx); }
void func_08C45F9C(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { return_first(rt, ctx); }

// thunk rows
void func_089C4558(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { thunk(rt, ctx, 0x08B599E0u); }
void func_08ACE760(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { thunk(rt, ctx, 0x08ACE6E0u); }
void func_08AD0974(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { thunk(rt, ctx, 0x08B2E98Cu); }
void func_08B2E2B8(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { thunk(rt, ctx, 0x08C7A988u); }
void func_08C31384(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { thunk(rt, ctx, 0x08AA1D7Cu); }

// tail_a1_zero rows
void func_08B34888(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { tail_a1_zero(rt, ctx, 0x08B34748u); }
void func_08B34B24(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { tail_a1_zero(rt, ctx, 0x08B349C4u); }
void func_08B77BF4(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { tail_a1_zero(rt, ctx, 0x08B7DC1Cu); }

// tail_a1_one rows
void func_08B34880(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { tail_a1_one(rt, ctx, 0x08B34748u); }
void func_08B34B1C(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { tail_a1_one(rt, ctx, 0x08B349C4u); }

// tail_a0_one rows
void func_08B2EFF0(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { tail_a0_one(rt, ctx, 0x08B599E0u); }

// forward_add rows
void func_0886924C(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { forward_add(rt, ctx, 0x08869EF0u, 432u); }
// Batch 141 (2026-10-25): the rest of this family, which no route reaches — verified by synthetic cases.
void func_0885F3C0(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { forward_add(rt, ctx, 0x0896275Cu, 17596u); }
void func_08869244(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { forward_add(rt, ctx, 0x08869E60u, 432u); }
void func_0889117C(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { forward_add(rt, ctx, 0x08890788u, 8u); }
void func_0889118C(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { forward_add(rt, ctx, 0x08890554u, 8u); }
void func_0889DD64(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { forward_add(rt, ctx, 0x08899D60u, 40u); }
void func_088A3710(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { forward_add(rt, ctx, 0x088A5E5Cu, 8u); }
void func_088A3978(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { forward_add(rt, ctx, 0x088A8420u, 792u); }
void func_088A3980(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { forward_add(rt, ctx, 0x088A7C6Cu, 792u); }
void func_088F187C(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { forward_add(rt, ctx, 0x088F1588u, 20u); }
void func_08916AB8(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { forward_add(rt, ctx, 0x0890AFC0u, 4u); }
void func_089272FC(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { forward_add(rt, ctx, 0x08925B68u, 8148u); }
void func_08939F4C(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { forward_add(rt, ctx, 0x08B344E0u, 20u); }
void func_08939F54(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { forward_add(rt, ctx, 0x08B3457Cu, 20u); }
void func_08968F90(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { forward_add(rt, ctx, 0x08B855E0u, 204u); }
void func_08977318(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { forward_add(rt, ctx, 0x08B28C44u, 72u); }
void func_0897D804(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { forward_add(rt, ctx, 0x089C3CF0u, 20u); }
void func_0897D80C(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { forward_add(rt, ctx, 0x089C3D4Cu, 20u); }
void func_0897E6A4(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { forward_add(rt, ctx, 0x08B855E0u, 480u); }
void func_089B5828(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { forward_add(rt, ctx, 0x08B2080Cu, 312u); }
void func_089F0B28(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { forward_add(rt, ctx, 0x08B0B87Cu, 12u); }
void func_089FCA70(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { forward_add(rt, ctx, 0x08B855E0u, 100u); }
void func_08A36DE0(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { forward_add(rt, ctx, 0x08B487B8u, 20u); }
void func_08A6C5C8(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { forward_add(rt, ctx, 0x08B855E0u, 20u); }
void func_08A89F54(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { forward_add(rt, ctx, 0x08B855E0u, 20u); }
void func_08BBFF7C(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { forward_add(rt, ctx, 0x08BBFE68u, 152u); }
void func_08C53F84(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { forward_add(rt, ctx, 0x08B61664u, 36u); }
void func_089272EC(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { forward_add(rt, ctx, 0x08925B70u, 8148u); }
void func_089F0AF4(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { forward_add(rt, ctx, 0x08B0B8CCu, 12u); }
void func_08B52CDC(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { forward_add(rt, ctx, 0x08B54760u, 32u); }

// forward_load rows
void func_088A5E54(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { forward_load(rt, ctx, 0x088A5D50u, 0x00000000u); }
void func_08A4D2F8(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { forward_load(rt, ctx, 0x08A503C8u, 0x00000078u); }
void func_08ACAFCC(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { forward_load(rt, ctx, 0x08ACA4F4u, 0x00000000u); }
void func_08ACAFDC(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { forward_load(rt, ctx, 0x08ACAC58u, 0x00000000u); }

// field_getter rows
void func_08C45D7C(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { field_getter(rt, ctx, 0x00000000u); }

// nothing rows
void func_08B34DB0(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { nothing(rt, ctx); }

// constant rows
void func_0881AF28(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { constant(rt, ctx, 30u); }

// load_then_call rows
void func_08875090(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { load_then_call(rt, ctx, 0x08875974u, 0x00000000u); }
void func_088750AC(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { load_then_call(rt, ctx, 0x08875D60u, 0x00000000u); }
void func_08A4D2D4(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { load_then_call(rt, ctx, 0x08A50758u, 0x00000078u); }
void func_08AC3308(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { load_then_call(rt, ctx, 0x08AC31B4u, 0x00000000u); }

// store_vtable rows
void func_08884B0C(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { store_vtable_return(rt, ctx, 0x08CBF428u); }
// Batch 141 (2026-10-25): the rest of this family, which no route reaches — verified by synthetic cases.
void func_0880BEE8(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { store_vtable_return(rt, ctx, 0x08CBCDC0u); }
// func_0880BEE8 with other constants:
void func_0880BED8(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { store_vtable_return(rt, ctx, 0x08CBCDC0u); }
void func_08865ED4(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { store_vtable_return(rt, ctx, 0x08CBF5D8u); }
void func_08884AFC(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { store_vtable_return(rt, ctx, 0x08CBF428u); }
void func_0888E7FC(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { store_vtable_return(rt, ctx, 0x08CC1C48u); }
void func_088A0FD4(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { store_vtable_return(rt, ctx, 0x08CC27C0u); }
void func_088AB42C(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { store_vtable_return(rt, ctx, 0x08CC2ED8u); }
void func_088AFABC(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { store_vtable_return(rt, ctx, 0x08CC2F48u); }
void func_088AFB04(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { store_vtable_return(rt, ctx, 0x08CC2158u); }
void func_088B4E74(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { store_vtable_return(rt, ctx, 0x08CC3240u); }
void func_088E7624(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { store_vtable_return(rt, ctx, 0x08CC37E8u); }
void func_088E76C0(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { store_vtable_return(rt, ctx, 0x08CC37E8u); }
void func_08929CA0(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { store_vtable_return(rt, ctx, 0x08CC62F8u); }
void func_089B8874(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { store_vtable_return(rt, ctx, 0x08CCEF10u); }
void func_08A64D0C(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { store_vtable_return(rt, ctx, 0x08CD3638u); }
void func_08A64DF4(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { store_vtable_return(rt, ctx, 0x08CD3638u); }
void func_08A652F4(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { store_vtable_return(rt, ctx, 0x08CD3638u); }
void func_08A655F0(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { store_vtable_return(rt, ctx, 0x08CD3638u); }
void func_08A656C4(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { store_vtable_return(rt, ctx, 0x08CD3638u); }
void func_08A659D0(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { store_vtable_return(rt, ctx, 0x08CD3638u); }
void func_08A65A98(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { store_vtable_return(rt, ctx, 0x08CD3638u); }
void func_08A65B60(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { store_vtable_return(rt, ctx, 0x08CD3638u); }
void func_08A65C28(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { store_vtable_return(rt, ctx, 0x08CD3638u); }
void func_08A65CF0(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { store_vtable_return(rt, ctx, 0x08CD3638u); }
void func_08A65DB8(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { store_vtable_return(rt, ctx, 0x08CD3638u); }
void func_08A65E80(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { store_vtable_return(rt, ctx, 0x08CD3638u); }
void func_08A66094(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { store_vtable_return(rt, ctx, 0x08CD3638u); }
void func_08A6617C(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { store_vtable_return(rt, ctx, 0x08CD3638u); }
void func_08A66270(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { store_vtable_return(rt, ctx, 0x08CD3638u); }
void func_08A66344(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { store_vtable_return(rt, ctx, 0x08CD3638u); }
void func_08A663F4(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { store_vtable_return(rt, ctx, 0x08CD3638u); }
void func_08A664BC(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { store_vtable_return(rt, ctx, 0x08CD3638u); }
void func_08A66794(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { store_vtable_return(rt, ctx, 0x08CD3638u); }
void func_08A66844(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { store_vtable_return(rt, ctx, 0x08CD3638u); }
void func_08A6690C(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { store_vtable_return(rt, ctx, 0x08CD3638u); }
void func_08A67784(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { store_vtable_return(rt, ctx, 0x08CD3638u); }
void func_08A67864(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { store_vtable_return(rt, ctx, 0x08CD3638u); }
void func_08A6794C(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { store_vtable_return(rt, ctx, 0x08CD3638u); }
void func_08A67A38(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { store_vtable_return(rt, ctx, 0x08CD3638u); }
void func_08A67B00(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { store_vtable_return(rt, ctx, 0x08CD3638u); }
void func_08A67BE8(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { store_vtable_return(rt, ctx, 0x08CD3638u); }
void func_08A67E38(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { store_vtable_return(rt, ctx, 0x08CD3638u); }
void func_08A67F00(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { store_vtable_return(rt, ctx, 0x08CD3638u); }
void func_08A67FE8(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { store_vtable_return(rt, ctx, 0x08CD3638u); }
void func_08A680A4(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { store_vtable_return(rt, ctx, 0x08CD3638u); }
void func_08A6818C(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { store_vtable_return(rt, ctx, 0x08CD3638u); }
void func_08A68280(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { store_vtable_return(rt, ctx, 0x08CD3638u); }
void func_08A68354(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { store_vtable_return(rt, ctx, 0x08CD3638u); }
void func_08A68404(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { store_vtable_return(rt, ctx, 0x08CD3638u); }
void func_08A684EC(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { store_vtable_return(rt, ctx, 0x08CD3638u); }
void func_08A685C0(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { store_vtable_return(rt, ctx, 0x08CD3638u); }
void func_08A686A0(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { store_vtable_return(rt, ctx, 0x08CD3638u); }
void func_08A68780(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { store_vtable_return(rt, ctx, 0x08CD3638u); }
void func_08A68868(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { store_vtable_return(rt, ctx, 0x08CD3638u); }
void func_08A6895C(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { store_vtable_return(rt, ctx, 0x08CD3638u); }
void func_08A68A30(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { store_vtable_return(rt, ctx, 0x08CD3638u); }
void func_08A68AF8(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { store_vtable_return(rt, ctx, 0x08CD3638u); }
void func_08A68BC0(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { store_vtable_return(rt, ctx, 0x08CD3638u); }
void func_08A68CA8(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { store_vtable_return(rt, ctx, 0x08CD3638u); }
void func_08AB8898(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { store_vtable_return(rt, ctx, 0x08CD5EC0u); }
void func_08ABF6B0(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { store_vtable_return(rt, ctx, 0x08CD6420u); }
void func_08AC2670(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { store_vtable_return(rt, ctx, 0x08CD6628u); }
void func_08AD409C(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { store_vtable_return(rt, ctx, 0x08CD6D70u); }
void func_08AD6C94(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { store_vtable_return(rt, ctx, 0x08CD6F68u); }
void func_08AD6E9C(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { store_vtable_return(rt, ctx, 0x08CD6F68u); }
void func_08AF20F8(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { store_vtable_return(rt, ctx, 0x08CBFE70u); }
// func_0880BEE8 with other constants:
void func_0888E80C(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { store_vtable_return(rt, ctx, 0x08CC1C48u); }
void func_088A0FE4(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { store_vtable_return(rt, ctx, 0x08CC27C0u); }
void func_088AB43C(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { store_vtable_return(rt, ctx, 0x08CC2ED8u); }
void func_088AFACC(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { store_vtable_return(rt, ctx, 0x08CC2F48u); }
void func_088B4E84(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { store_vtable_return(rt, ctx, 0x08CC3240u); }
void func_088F898C(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { store_vtable_return(rt, ctx, 0x08CC3EC8u); }
void func_089260A8(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { store_vtable_return(rt, ctx, 0x08CC60B8u); }
void func_0897D558(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { store_vtable_return(rt, ctx, 0x08CCE0F8u); }
void func_08A5BB6C(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { store_vtable_return(rt, ctx, 0x08CD2318u); }
void func_08A64D1C(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { store_vtable_return(rt, ctx, 0x08CD3638u); }
void func_08A64E04(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { store_vtable_return(rt, ctx, 0x08CD3638u); }
void func_08A65304(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { store_vtable_return(rt, ctx, 0x08CD3638u); }
void func_08A65600(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { store_vtable_return(rt, ctx, 0x08CD3638u); }
void func_08A656D4(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { store_vtable_return(rt, ctx, 0x08CD3638u); }
void func_08A659E0(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { store_vtable_return(rt, ctx, 0x08CD3638u); }
void func_08A65AA8(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { store_vtable_return(rt, ctx, 0x08CD3638u); }
void func_08A65B70(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { store_vtable_return(rt, ctx, 0x08CD3638u); }
void func_08A65C38(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { store_vtable_return(rt, ctx, 0x08CD3638u); }
void func_08A65D00(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { store_vtable_return(rt, ctx, 0x08CD3638u); }
void func_08A65DC8(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { store_vtable_return(rt, ctx, 0x08CD3638u); }
void func_08A65E90(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { store_vtable_return(rt, ctx, 0x08CD3638u); }
void func_08A660A4(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { store_vtable_return(rt, ctx, 0x08CD3638u); }
void func_08A6618C(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { store_vtable_return(rt, ctx, 0x08CD3638u); }
void func_08A66280(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { store_vtable_return(rt, ctx, 0x08CD3638u); }
void func_08A66354(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { store_vtable_return(rt, ctx, 0x08CD3638u); }
void func_08A66404(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { store_vtable_return(rt, ctx, 0x08CD3638u); }
void func_08A664CC(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { store_vtable_return(rt, ctx, 0x08CD3638u); }
void func_08A667A4(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { store_vtable_return(rt, ctx, 0x08CD3638u); }
void func_08A66854(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { store_vtable_return(rt, ctx, 0x08CD3638u); }
void func_08A6691C(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { store_vtable_return(rt, ctx, 0x08CD3638u); }
void func_08A67794(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { store_vtable_return(rt, ctx, 0x08CD3638u); }
void func_08A67874(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { store_vtable_return(rt, ctx, 0x08CD3638u); }
void func_08A6795C(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { store_vtable_return(rt, ctx, 0x08CD3638u); }
void func_08A67A48(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { store_vtable_return(rt, ctx, 0x08CD3638u); }
void func_08A67B10(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { store_vtable_return(rt, ctx, 0x08CD3638u); }
void func_08A67BF8(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { store_vtable_return(rt, ctx, 0x08CD3638u); }
void func_08A67E48(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { store_vtable_return(rt, ctx, 0x08CD3638u); }
void func_08A67F10(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { store_vtable_return(rt, ctx, 0x08CD3638u); }
void func_08A67FF8(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { store_vtable_return(rt, ctx, 0x08CD3638u); }
void func_08A680B4(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { store_vtable_return(rt, ctx, 0x08CD3638u); }
void func_08A6819C(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { store_vtable_return(rt, ctx, 0x08CD3638u); }
void func_08A68290(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { store_vtable_return(rt, ctx, 0x08CD3638u); }
void func_08A68364(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { store_vtable_return(rt, ctx, 0x08CD3638u); }
void func_08A68414(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { store_vtable_return(rt, ctx, 0x08CD3638u); }
void func_08A684FC(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { store_vtable_return(rt, ctx, 0x08CD3638u); }
void func_08A685D0(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { store_vtable_return(rt, ctx, 0x08CD3638u); }
void func_08A686B0(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { store_vtable_return(rt, ctx, 0x08CD3638u); }
void func_08A68790(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { store_vtable_return(rt, ctx, 0x08CD3638u); }
void func_08A68878(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { store_vtable_return(rt, ctx, 0x08CD3638u); }
void func_08A6896C(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { store_vtable_return(rt, ctx, 0x08CD3638u); }
void func_08A68A40(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { store_vtable_return(rt, ctx, 0x08CD3638u); }
void func_08A68B08(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { store_vtable_return(rt, ctx, 0x08CD3638u); }
void func_08A68BD0(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { store_vtable_return(rt, ctx, 0x08CD3638u); }
void func_08A68CB8(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { store_vtable_return(rt, ctx, 0x08CD3638u); }
void func_08AB94F4(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { store_vtable_return(rt, ctx, 0x08CD5F48u); }
void func_08AB9E40(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { store_vtable_return(rt, ctx, 0x08CD5FB8u); }
void func_08ABB3A0(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { store_vtable_return(rt, ctx, 0x08CD6140u); }
void func_08ABBCE8(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { store_vtable_return(rt, ctx, 0x08CD61C0u); }
void func_08ABC76C(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { store_vtable_return(rt, ctx, 0x08CD6248u); }
void func_08AD40AC(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { store_vtable_return(rt, ctx, 0x08CD6D70u); }
void func_08AD6CA4(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { store_vtable_return(rt, ctx, 0x08CD6F68u); }
void func_08AD6EAC(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { store_vtable_return(rt, ctx, 0x08CD6F68u); }
void func_08AD7E08(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { store_vtable_return(rt, ctx, 0x08CD6FC8u); }
void func_08AF485C(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { store_vtable_return(rt, ctx, 0x08CD72F8u); }
void func_08AF6444(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { store_vtable_return(rt, ctx, 0x08CD7348u); }
void func_08B08430(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { store_vtable_return(rt, ctx, 0x08CD79F8u); }
void func_08B0C1E8(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { store_vtable_return(rt, ctx, 0x08CD7B50u); }
void func_08B0CEC4(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { store_vtable_return(rt, ctx, 0x08CD7B98u); }
void func_08B1A76C(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { store_vtable_return(rt, ctx, 0x08CD9328u); }
void func_08B1A77C(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { store_vtable_return(rt, ctx, 0x08CD9328u); }
void func_08B1E0FC(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { store_vtable_return(rt, ctx, 0x08CD9360u); }
void func_08B1E12C(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { store_vtable_return(rt, ctx, 0x08CD9370u); }
void func_08B1FD84(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { store_vtable_return(rt, ctx, 0x08CD9498u); }
void func_08B24D4C(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { store_vtable_return(rt, ctx, 0x08CD9630u); }
void func_08B27280(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { store_vtable_return(rt, ctx, 0x08CD9660u); }
void func_08B2B0B8(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { store_vtable_return(rt, ctx, 0x08CDA6C0u); }
void func_08B362C8(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { store_vtable_return(rt, ctx, 0x08CDA878u); }
void func_08B5C290(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { store_vtable_return(rt, ctx, 0x08CDAE78u); }
void func_08B625AC(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { store_vtable_return(rt, ctx, 0x08CDBF58u); }
void func_08B64104(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { store_vtable_return(rt, ctx, 0x08CDC070u); }
void func_08B8843C(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { store_vtable_return(rt, ctx, 0x08CBBCE8u); }
void func_08B884DC(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { store_vtable_return(rt, ctx, 0x08CBBCE8u); }
void func_08B8887C(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { store_vtable_return(rt, ctx, 0x08CBCBE8u); }
void func_08B88A28(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { store_vtable_return(rt, ctx, 0x08CBCBE8u); }
void func_08B88B34(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { store_vtable_return(rt, ctx, 0x08CBCDC0u); }
void func_08B88C28(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { store_vtable_return(rt, ctx, 0x08CBCDA8u); }
void func_08B88ED0(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { store_vtable_return(rt, ctx, 0x08CBCDA8u); }
void func_08B891CC(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { store_vtable_return(rt, ctx, 0x08CBD000u); }
void func_08B896B4(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { store_vtable_return(rt, ctx, 0x08CBD000u); }
void func_08B89D10(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { store_vtable_return(rt, ctx, 0x08CBE328u); }
void func_08B89F50(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { store_vtable_return(rt, ctx, 0x08CBE328u); }
void func_08B8A2A0(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { store_vtable_return(rt, ctx, 0x08CBE578u); }
void func_08B8A3BC(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { store_vtable_return(rt, ctx, 0x08CBE578u); }
void func_08B8A5E0(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { store_vtable_return(rt, ctx, 0x08CBE7C8u); }
void func_08B8A9A0(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { store_vtable_return(rt, ctx, 0x08CBE7C8u); }
void func_08B8A9C0(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { store_vtable_return(rt, ctx, 0x08CBE7C8u); }
void func_08B8C304(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { store_vtable_return(rt, ctx, 0x08CBE920u); }
void func_08B8C3F0(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { store_vtable_return(rt, ctx, 0x08CBE920u); }
void func_08B8D368(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { store_vtable_return(rt, ctx, 0x08CBEBC0u); }
void func_08B8D558(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { store_vtable_return(rt, ctx, 0x08CBEBC0u); }
void func_08B8D9CC(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { store_vtable_return(rt, ctx, 0x08CBEBF0u); }
void func_08B8DAC0(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { store_vtable_return(rt, ctx, 0x08CBEBF0u); }
void func_08B8DAE0(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { store_vtable_return(rt, ctx, 0x08CBEC20u); }
void func_08B8DBBC(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { store_vtable_return(rt, ctx, 0x08CBEC20u); }
void func_08B8DBDC(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { store_vtable_return(rt, ctx, 0x08CBEC50u); }
void func_08B8DCB8(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { store_vtable_return(rt, ctx, 0x08CBEC50u); }
void func_08B8DCD8(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { store_vtable_return(rt, ctx, 0x08CBED80u); }
void func_08B8DDB4(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { store_vtable_return(rt, ctx, 0x08CBED80u); }
void func_08B8DDD4(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { store_vtable_return(rt, ctx, 0x08CBEDB0u); }
void func_08B8DEB0(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { store_vtable_return(rt, ctx, 0x08CBEDB0u); }
void func_08B8DED0(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { store_vtable_return(rt, ctx, 0x08CBEDE0u); }
void func_08B8DFAC(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { store_vtable_return(rt, ctx, 0x08CBEDE0u); }
void func_08B8E140(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { store_vtable_return(rt, ctx, 0x08CBF2F0u); }
void func_08B8E21C(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { store_vtable_return(rt, ctx, 0x08CBF2F0u); }
void func_08B8E23C(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { store_vtable_return(rt, ctx, 0x08CBF320u); }
void func_08B8E318(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { store_vtable_return(rt, ctx, 0x08CBF320u); }
void func_08B8E338(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { store_vtable_return(rt, ctx, 0x08CBF488u); }
void func_08B8E3A8(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { store_vtable_return(rt, ctx, 0x08CBF428u); }
void func_08B8E3C8(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { store_vtable_return(rt, ctx, 0x08CBF518u); }
void func_08B8E3E8(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { store_vtable_return(rt, ctx, 0x08CBF548u); }
void func_08B8E408(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { store_vtable_return(rt, ctx, 0x08CBF4A0u); }
void func_08B8E428(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { store_vtable_return(rt, ctx, 0x08CBF578u); }
void func_08B8E448(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { store_vtable_return(rt, ctx, 0x08CBF560u); }
void func_08B8E468(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { store_vtable_return(rt, ctx, 0x08CBF500u); }
void func_08B8E488(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { store_vtable_return(rt, ctx, 0x08CBF4D0u); }
void func_08B8E4B0(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { store_vtable_return(rt, ctx, 0x08CBF368u); }
void func_08B8E61C(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { store_vtable_return(rt, ctx, 0x08CBF5B0u); }
void func_08B8E63C(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { store_vtable_return(rt, ctx, 0x08CBF350u); }
void func_08B8EBA4(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { store_vtable_return(rt, ctx, 0x08CBF500u); }
void func_08B8EBC4(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { store_vtable_return(rt, ctx, 0x08CBF4A0u); }
void func_08B8EBE4(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { store_vtable_return(rt, ctx, 0x08CBF4D0u); }
void func_08B8EC04(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { store_vtable_return(rt, ctx, 0x08CBF350u); }
void func_08B8EC24(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { store_vtable_return(rt, ctx, 0x08CBF5B0u); }
void func_08B8EC44(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { store_vtable_return(rt, ctx, 0x08CBF488u); }
void func_08B8EC64(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { store_vtable_return(rt, ctx, 0x08CBF428u); }
void func_08B8EE9C(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { store_vtable_return(rt, ctx, 0x08CBF488u); }
void func_08B93888(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { store_vtable_return(rt, ctx, 0x08CBF6E8u); }
void func_08B938A8(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { store_vtable_return(rt, ctx, 0x08CBF6E8u); }
void func_08B938E0(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { store_vtable_return(rt, ctx, 0x08CBF6A8u); }
void func_08B93988(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { store_vtable_return(rt, ctx, 0x08CBF6A8u); }
void func_08B95520(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { store_vtable_return(rt, ctx, 0x08CBF7C0u); }
void func_08B9560C(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { store_vtable_return(rt, ctx, 0x08CBF7C0u); }
void func_08B95640(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { store_vtable_return(rt, ctx, 0x08CBF828u); }
void func_08B957B8(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { store_vtable_return(rt, ctx, 0x08CBF828u); }
void func_08B95A40(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { store_vtable_return(rt, ctx, 0x08CBF428u); }
void func_08B964CC(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { store_vtable_return(rt, ctx, 0x08CBF988u); }
void func_08B96564(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { store_vtable_return(rt, ctx, 0x08CBF988u); }
void func_08B9677C(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { store_vtable_return(rt, ctx, 0x08CBF9E0u); }
void func_08B9686C(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { store_vtable_return(rt, ctx, 0x08CBF9E0u); }
void func_08B96E64(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { store_vtable_return(rt, ctx, 0x08CBFA78u); }
void func_08B96F70(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { store_vtable_return(rt, ctx, 0x08CBFA78u); }
void func_08B97344(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { store_vtable_return(rt, ctx, 0x08CBFB70u); }
void func_08B97458(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { store_vtable_return(rt, ctx, 0x08CBFAD8u); }
void func_08B97800(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { store_vtable_return(rt, ctx, 0x08CBFAD8u); }
void func_08B98F98(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { store_vtable_return(rt, ctx, 0x08CBF488u); }
void func_08B99208(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { store_vtable_return(rt, ctx, 0x08CBF488u); }
void func_08B99228(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { store_vtable_return(rt, ctx, 0x08CBF488u); }
void func_08B99248(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { store_vtable_return(rt, ctx, 0x08CBF488u); }
void func_08B994B4(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { store_vtable_return(rt, ctx, 0x08CBF488u); }
void func_08B9A238(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { store_vtable_return(rt, ctx, 0x08CBF488u); }
void func_08B9A4A4(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { store_vtable_return(rt, ctx, 0x08CBF488u); }
void func_08B9A880(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { store_vtable_return(rt, ctx, 0x08CBFDE8u); }
void func_08B9A8A0(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { store_vtable_return(rt, ctx, 0x08CBFE40u); }
void func_08B9A938(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { store_vtable_return(rt, ctx, 0x08CBFE40u); }
void func_08B9ABB0(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { store_vtable_return(rt, ctx, 0x08CBFEB0u); }
void func_08B9ABD0(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { store_vtable_return(rt, ctx, 0x08CBFEF0u); }
void func_08B9AD28(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { store_vtable_return(rt, ctx, 0x08CBFEF0u); }
void func_08B9AD48(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { store_vtable_return(rt, ctx, 0x08CBFF70u); }
void func_08B9AD68(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { store_vtable_return(rt, ctx, 0x08CBFF88u); }
void func_08B9AD88(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { store_vtable_return(rt, ctx, 0x08CC00C0u); }
void func_08B9CE9C(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { store_vtable_return(rt, ctx, 0x08CBFF88u); }
void func_08B9D070(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { store_vtable_return(rt, ctx, 0x08CBFF88u); }
void func_08B9D29C(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { store_vtable_return(rt, ctx, 0x08CBFF88u); }
void func_08B9D4C8(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { store_vtable_return(rt, ctx, 0x08CBFF88u); }
void func_08B9D6F4(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { store_vtable_return(rt, ctx, 0x08CBFF88u); }
void func_08B9D938(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { store_vtable_return(rt, ctx, 0x08CBFF88u); }
void func_08B9DB64(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { store_vtable_return(rt, ctx, 0x08CBFF88u); }
void func_08B9DD90(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { store_vtable_return(rt, ctx, 0x08CBFF88u); }
void func_08B9E1E8(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { store_vtable_return(rt, ctx, 0x08CBFF88u); }
void func_08B9E45C(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { store_vtable_return(rt, ctx, 0x08CBFF88u); }
void func_08B9E688(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { store_vtable_return(rt, ctx, 0x08CBFF88u); }
void func_08B9E8B4(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { store_vtable_return(rt, ctx, 0x08CBFF88u); }
void func_08B9EA88(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { store_vtable_return(rt, ctx, 0x08CBFF88u); }
void func_08B9EF34(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { store_vtable_return(rt, ctx, 0x08CBFF70u); }
void func_08B9EFC8(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { store_vtable_return(rt, ctx, 0x08CBFF70u); }
void func_08B9F074(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { store_vtable_return(rt, ctx, 0x08CBFF70u); }
void func_08B9F118(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { store_vtable_return(rt, ctx, 0x08CBFF70u); }
void func_08B9F1C4(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { store_vtable_return(rt, ctx, 0x08CBFF70u); }
void func_08B9F28C(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { store_vtable_return(rt, ctx, 0x08CBFF70u); }
void func_08B9F350(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { store_vtable_return(rt, ctx, 0x08CBFF70u); }
void func_08B9F414(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { store_vtable_return(rt, ctx, 0x08CBFF70u); }
void func_08B9F4A8(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { store_vtable_return(rt, ctx, 0x08CBFF70u); }
void func_08B9F580(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { store_vtable_return(rt, ctx, 0x08CBFF70u); }
void func_08B9F614(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { store_vtable_return(rt, ctx, 0x08CBFF70u); }
void func_08B9F6A8(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { store_vtable_return(rt, ctx, 0x08CBFF70u); }
void func_08B9F73C(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { store_vtable_return(rt, ctx, 0x08CBFF70u); }
void func_08B9F76C(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { store_vtable_return(rt, ctx, 0x08CC00C0u); }
void func_08B9F78C(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { store_vtable_return(rt, ctx, 0x08CC00C0u); }
void func_08B9F79C(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { store_vtable_return(rt, ctx, 0x08CC00C0u); }
void func_08B9F7BC(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { store_vtable_return(rt, ctx, 0x08CC00C0u); }
void func_08B9F7EC(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { store_vtable_return(rt, ctx, 0x08CC00C0u); }
void func_08B9F7FC(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { store_vtable_return(rt, ctx, 0x08CC00C0u); }
void func_08B9F82C(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { store_vtable_return(rt, ctx, 0x08CC00C0u); }
void func_08B9F83C(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { store_vtable_return(rt, ctx, 0x08CC00C0u); }
void func_08B9F86C(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { store_vtable_return(rt, ctx, 0x08CC00C0u); }
void func_08B9F87C(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { store_vtable_return(rt, ctx, 0x08CC00C0u); }
void func_08B9F8AC(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { store_vtable_return(rt, ctx, 0x08CC00C0u); }
void func_08B9F8BC(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { store_vtable_return(rt, ctx, 0x08CC00C0u); }
void func_08B9F8EC(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { store_vtable_return(rt, ctx, 0x08CC00C0u); }
void func_08B9F8FC(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { store_vtable_return(rt, ctx, 0x08CC00C0u); }
void func_08B9F9EC(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { store_vtable_return(rt, ctx, 0x08CC00C0u); }
void func_08B9FADC(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { store_vtable_return(rt, ctx, 0x08CC00C0u); }
void func_08B9FBCC(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { store_vtable_return(rt, ctx, 0x08CC00C0u); }
void func_08B9FDE0(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { store_vtable_return(rt, ctx, 0x08CC00C0u); }
void func_08B9FF4C(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { store_vtable_return(rt, ctx, 0x08CC00C0u); }
void func_08B9FFB0(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { store_vtable_return(rt, ctx, 0x08CC00C0u); }
void func_08BA0014(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { store_vtable_return(rt, ctx, 0x08CC00C0u); }
void func_08BA0078(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { store_vtable_return(rt, ctx, 0x08CC00C0u); }
void func_08BA00DC(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { store_vtable_return(rt, ctx, 0x08CC00C0u); }
void func_08BA0374(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { store_vtable_return(rt, ctx, 0x08CC00C0u); }
void func_08BA13C4(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { store_vtable_return(rt, ctx, 0x08CC00C0u); }
void func_08BA13E4(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { store_vtable_return(rt, ctx, 0x08CC00C0u); }
void func_08BA1404(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { store_vtable_return(rt, ctx, 0x08CC00C0u); }
void func_08BA1424(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { store_vtable_return(rt, ctx, 0x08CC00C0u); }
void func_08BA1434(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { store_vtable_return(rt, ctx, 0x08CC00C0u); }
void func_08BA1524(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { store_vtable_return(rt, ctx, 0x08CC00C0u); }
void func_08BA1614(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { store_vtable_return(rt, ctx, 0x08CC00C0u); }
void func_08BA1840(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { store_vtable_return(rt, ctx, 0x08CC00C0u); }
void func_08BA1870(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { store_vtable_return(rt, ctx, 0x08CC00C0u); }
void func_08BA1890(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { store_vtable_return(rt, ctx, 0x08CC00C0u); }
void func_08BA18B0(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { store_vtable_return(rt, ctx, 0x08CC00C0u); }
void func_08BA18D0(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { store_vtable_return(rt, ctx, 0x08CC00C0u); }
void func_08BA18F0(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { store_vtable_return(rt, ctx, 0x08CC00C0u); }
void func_08BA1900(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { store_vtable_return(rt, ctx, 0x08CC00C0u); }
void func_08BA19F0(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { store_vtable_return(rt, ctx, 0x08CC00C0u); }
void func_08BA1A54(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { store_vtable_return(rt, ctx, 0x08CC00C0u); }
void func_08BA1B44(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { store_vtable_return(rt, ctx, 0x08CC00C0u); }
void func_08BA1CC0(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { store_vtable_return(rt, ctx, 0x08CC00C0u); }
void func_08BA1CF0(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { store_vtable_return(rt, ctx, 0x08CC00C0u); }
void func_08BA1D10(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { store_vtable_return(rt, ctx, 0x08CC00C0u); }
void func_08BA1D30(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { store_vtable_return(rt, ctx, 0x08CC00C0u); }
void func_08BA1D50(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { store_vtable_return(rt, ctx, 0x08CC00C0u); }
void func_08BA1D70(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { store_vtable_return(rt, ctx, 0x08CC00C0u); }
void func_08BA1D90(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { store_vtable_return(rt, ctx, 0x08CC00C0u); }
void func_08BA1DB0(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { store_vtable_return(rt, ctx, 0x08CC00C0u); }
void func_08BA1DC0(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { store_vtable_return(rt, ctx, 0x08CC00C0u); }
void func_08BA1EB0(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { store_vtable_return(rt, ctx, 0x08CC00C0u); }
void func_08BA1FA0(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { store_vtable_return(rt, ctx, 0x08CC00C0u); }
void func_08BA2090(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { store_vtable_return(rt, ctx, 0x08CC00C0u); }
void func_08BA2180(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { store_vtable_return(rt, ctx, 0x08CC00C0u); }
void func_08BA2270(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { store_vtable_return(rt, ctx, 0x08CC00C0u); }
void func_08BA24CC(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { store_vtable_return(rt, ctx, 0x08CC00C0u); }
void func_08BA2B64(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { store_vtable_return(rt, ctx, 0x08CC00C0u); }
void func_08BA2B84(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { store_vtable_return(rt, ctx, 0x08CC00C0u); }
void func_08BA2BA4(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { store_vtable_return(rt, ctx, 0x08CC00C0u); }
void func_08BA2BC4(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { store_vtable_return(rt, ctx, 0x08CC00C0u); }
void func_08BA2BE4(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { store_vtable_return(rt, ctx, 0x08CC00C0u); }
void func_08BA2C04(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { store_vtable_return(rt, ctx, 0x08CC00C0u); }
void func_08BA2C24(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { store_vtable_return(rt, ctx, 0x08CC00C0u); }
void func_08BA2C44(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { store_vtable_return(rt, ctx, 0x08CC00C0u); }
void func_08BA2C64(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { store_vtable_return(rt, ctx, 0x08CC00C0u); }
void func_08BA2C84(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { store_vtable_return(rt, ctx, 0x08CC00C0u); }
void func_08BA2CA4(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { store_vtable_return(rt, ctx, 0x08CC00C0u); }
void func_08BA2CB4(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { store_vtable_return(rt, ctx, 0x08CC00C0u); }
void func_08BA2DA4(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { store_vtable_return(rt, ctx, 0x08CC00C0u); }
void func_08BA2E94(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { store_vtable_return(rt, ctx, 0x08CC00C0u); }
void func_08BA2F84(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { store_vtable_return(rt, ctx, 0x08CC00C0u); }
void func_08BA3074(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { store_vtable_return(rt, ctx, 0x08CC00C0u); }
void func_08BA3164(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { store_vtable_return(rt, ctx, 0x08CC00C0u); }
void func_08BA3268(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { store_vtable_return(rt, ctx, 0x08CC00C0u); }
void func_08BA336C(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { store_vtable_return(rt, ctx, 0x08CC00C0u); }
void func_08BA3470(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { store_vtable_return(rt, ctx, 0x08CC00C0u); }
void func_08BA3574(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { store_vtable_return(rt, ctx, 0x08CC00C0u); }
void func_08BA3AB4(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { store_vtable_return(rt, ctx, 0x08CC00C0u); }
void func_08BA42B0(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { store_vtable_return(rt, ctx, 0x08CBF488u); }
void func_08BA4510(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { store_vtable_return(rt, ctx, 0x08CBF488u); }
void func_08BA456C(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { store_vtable_return(rt, ctx, 0x08CC1118u); }
void func_08BA4648(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { store_vtable_return(rt, ctx, 0x08CC1118u); }
void func_08BA4668(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { store_vtable_return(rt, ctx, 0x08CC1180u); }
void func_08BA46A4(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { store_vtable_return(rt, ctx, 0x08CC11B0u); }
void func_08BA4798(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { store_vtable_return(rt, ctx, 0x08CC11B0u); }
void func_08BA47C0(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { store_vtable_return(rt, ctx, 0x08CC1238u); }
void func_08BA48E0(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { store_vtable_return(rt, ctx, 0x08CC1288u); }
void func_08BA4A08(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { store_vtable_return(rt, ctx, 0x08CC1288u); }
void func_08BA4A28(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { store_vtable_return(rt, ctx, 0x08CC1238u); }
void func_08BA4A58(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { store_vtable_return(rt, ctx, 0x08CBF488u); }
void func_08BA4CF8(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { store_vtable_return(rt, ctx, 0x08CBF368u); }
void func_08BA4D30(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { store_vtable_return(rt, ctx, 0x08CC1390u); }
void func_08BA4DEC(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { store_vtable_return(rt, ctx, 0x08CC1390u); }
void func_08BA4E1C(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { store_vtable_return(rt, ctx, 0x08CBF428u); }
void func_08BA4E3C(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { store_vtable_return(rt, ctx, 0x08CBF488u); }
void func_08BA4E5C(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { store_vtable_return(rt, ctx, 0x08CBF428u); }
void func_08BA5134(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { store_vtable_return(rt, ctx, 0x08CC16A0u); }
void func_08BA51A0(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { store_vtable_return(rt, ctx, 0x08CC14D8u); }
void func_08BA540C(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { store_vtable_return(rt, ctx, 0x08CC14D8u); }
void func_08BA5934(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { store_vtable_return(rt, ctx, 0x08CBF488u); }
void func_08BA73E4(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { store_vtable_return(rt, ctx, 0x08CBF488u); }
void func_08BA7650(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { store_vtable_return(rt, ctx, 0x08CBF488u); }
void func_08BA7688(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { store_vtable_return(rt, ctx, 0x08CBF428u); }
void func_08BAA388(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { store_vtable_return(rt, ctx, 0x08CC1AA8u); }
void func_08BAA504(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { store_vtable_return(rt, ctx, 0x08CC1B60u); }
void func_08BAA524(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { store_vtable_return(rt, ctx, 0x08CC1B30u); }
void func_08BAAA28(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { store_vtable_return(rt, ctx, 0x08CC1B60u); }
void func_08BAAA48(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { store_vtable_return(rt, ctx, 0x08CC1B30u); }
void func_08BAB624(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { store_vtable_return(rt, ctx, 0x08CC1C48u); }
void func_08BAB7C4(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { store_vtable_return(rt, ctx, 0x08CC1D30u); }
void func_08BAB8B8(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { store_vtable_return(rt, ctx, 0x08CC1D30u); }
void func_08BAB8D8(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { store_vtable_return(rt, ctx, 0x08CC1D60u); }
void func_08BAB9CC(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { store_vtable_return(rt, ctx, 0x08CC1D60u); }
void func_08BAB9EC(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { store_vtable_return(rt, ctx, 0x08CC1D90u); }
void func_08BABAC8(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { store_vtable_return(rt, ctx, 0x08CC1D90u); }
void func_08BABAE8(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { store_vtable_return(rt, ctx, 0x08CC1DC0u); }
void func_08BABB88(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { store_vtable_return(rt, ctx, 0x08CC1DC0u); }
void func_08BABBA8(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { store_vtable_return(rt, ctx, 0x08CC1DF0u); }
void func_08BABC48(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { store_vtable_return(rt, ctx, 0x08CC1DF0u); }
void func_08BABD64(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { store_vtable_return(rt, ctx, 0x08CC1F48u); }
void func_08BABE04(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { store_vtable_return(rt, ctx, 0x08CC1F48u); }
void func_08BABE34(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { store_vtable_return(rt, ctx, 0x08CC2008u); }
void func_08BABED4(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { store_vtable_return(rt, ctx, 0x08CC2008u); }
void func_08BABF80(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { store_vtable_return(rt, ctx, 0x08CC20E8u); }
void func_08BABFF8(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { store_vtable_return(rt, ctx, 0x08CC2158u); }
void func_08BAC018(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { store_vtable_return(rt, ctx, 0x08CC2128u); }
void func_08BAC048(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { store_vtable_return(rt, ctx, 0x08CC2140u); }
void func_08BAC068(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { store_vtable_return(rt, ctx, 0x08CC2170u); }
void func_08BAC0A0(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { store_vtable_return(rt, ctx, 0x08CC20E8u); }
void func_08BAC0B0(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { store_vtable_return(rt, ctx, 0x08CC23E0u); }
void func_08BAC6F4(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { store_vtable_return(rt, ctx, 0x08CC23E0u); }
void func_08BACAE8(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { store_vtable_return(rt, ctx, 0x08CBF488u); }
void func_08BAD338(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { store_vtable_return(rt, ctx, 0x08CC2408u); }
void func_08BAD428(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { store_vtable_return(rt, ctx, 0x08CC2408u); }
void func_08BAD448(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { store_vtable_return(rt, ctx, 0x08CC24F0u); }
void func_08BAD468(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { store_vtable_return(rt, ctx, 0x08CC2548u); }
void func_08BAD488(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { store_vtable_return(rt, ctx, 0x08CC2578u); }
void func_08BAD548(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { store_vtable_return(rt, ctx, 0x08CC2578u); }
void func_08BAD6BC(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { store_vtable_return(rt, ctx, 0x08CC24F0u); }
void func_08BAD900(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { store_vtable_return(rt, ctx, 0x08CC2760u); }
void func_08BAD920(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { store_vtable_return(rt, ctx, 0x08CC2790u); }
void func_08BADC0C(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { store_vtable_return(rt, ctx, 0x08CBF428u); }
void func_08BADC1C(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { store_vtable_return(rt, ctx, 0x08CBF428u); }
void func_08BADC3C(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { store_vtable_return(rt, ctx, 0x08CC28F8u); }
void func_08BADD2C(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { store_vtable_return(rt, ctx, 0x08CC28E0u); }
void func_08BADD5C(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { store_vtable_return(rt, ctx, 0x08CC2990u); }
void func_08BADD94(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { store_vtable_return(rt, ctx, 0x08CC28C8u); }
void func_08BADE4C(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { store_vtable_return(rt, ctx, 0x08CC28C8u); }
void func_08BADE7C(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { store_vtable_return(rt, ctx, 0x08CC2AD8u); }
void func_08BADE9C(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { store_vtable_return(rt, ctx, 0x08CC2AE8u); }
void func_08BADFD8(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { store_vtable_return(rt, ctx, 0x08CC2AB0u); }
void func_08BADFF8(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { store_vtable_return(rt, ctx, 0x08CC2A98u); }
void func_08BAE018(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { store_vtable_return(rt, ctx, 0x08CC2AD8u); }
void func_08BAE100(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { store_vtable_return(rt, ctx, 0x08CC2C18u); }
void func_08BAE1C8(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { store_vtable_return(rt, ctx, 0x08CC2C18u); }
void func_08BAE554(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { store_vtable_return(rt, ctx, 0x08CC2760u); }
void func_08BAE564(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { store_vtable_return(rt, ctx, 0x08CC2790u); }
void func_08BAE804(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { store_vtable_return(rt, ctx, 0x08CC2EC0u); }
void func_08BAE8C0(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { store_vtable_return(rt, ctx, 0x08CC2EC0u); }
void func_08BAEBAC(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { store_vtable_return(rt, ctx, 0x08CC2F48u); }
void func_08BAEC14(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { store_vtable_return(rt, ctx, 0x08CC2158u); }
void func_08BAEC24(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { store_vtable_return(rt, ctx, 0x08CC3000u); }
void func_08BB0AC0(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { store_vtable_return(rt, ctx, 0x08CC3030u); }
void func_08BB0AE0(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { store_vtable_return(rt, ctx, 0x08CC3030u); }
void func_08BB0B00(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { store_vtable_return(rt, ctx, 0x08CC3030u); }
void func_08BB0B20(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { store_vtable_return(rt, ctx, 0x08CC3030u); }
void func_08BB0B40(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { store_vtable_return(rt, ctx, 0x08CC3030u); }
void func_08BB0B60(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { store_vtable_return(rt, ctx, 0x08CC3030u); }
void func_08BB0B80(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { store_vtable_return(rt, ctx, 0x08CC3030u); }
void func_08BB0BA0(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { store_vtable_return(rt, ctx, 0x08CC3030u); }
void func_08BB0BC0(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { store_vtable_return(rt, ctx, 0x08CC3138u); }
void func_08BB0C08(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { store_vtable_return(rt, ctx, 0x08CC31A0u); }
void func_08BB1710(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { store_vtable_return(rt, ctx, 0x08CC3240u); }
void func_08BB17AC(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { store_vtable_return(rt, ctx, 0x08CC3200u); }
void func_08BB8080(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { store_vtable_return(rt, ctx, 0x08CC3200u); }
void func_08BB8158(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { store_vtable_return(rt, ctx, 0x08CC33C0u); }
void func_08BB81F8(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { store_vtable_return(rt, ctx, 0x08CC33A8u); }
void func_08BB8228(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { store_vtable_return(rt, ctx, 0x08CC33A8u); }
void func_08BB8270(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { store_vtable_return(rt, ctx, 0x08CBF518u); }
void func_08BB8354(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { store_vtable_return(rt, ctx, 0x08CBF518u); }
void func_08BB83D8(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { store_vtable_return(rt, ctx, 0x08CBF518u); }
void func_08BB8468(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { store_vtable_return(rt, ctx, 0x08CC1AA8u); }
void func_08BB8490(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { store_vtable_return(rt, ctx, 0x08CBF368u); }
void func_08BB84B0(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { store_vtable_return(rt, ctx, 0x08CC2790u); }
void func_08BB84D0(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { store_vtable_return(rt, ctx, 0x08CBF368u); }
void func_08BB84E0(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { store_vtable_return(rt, ctx, 0x08CC3710u); }
void func_08BB8580(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { store_vtable_return(rt, ctx, 0x08CC3710u); }
void func_08BB85A0(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { store_vtable_return(rt, ctx, 0x08CC3728u); }
void func_08BB85C0(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { store_vtable_return(rt, ctx, 0x08CC3760u); }
void func_08BB869C(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { store_vtable_return(rt, ctx, 0x08CC3760u); }
void func_08BB86D4(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { store_vtable_return(rt, ctx, 0x08CC1AA8u); }
void func_08BB8730(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { store_vtable_return(rt, ctx, 0x08CC3AA8u); }
void func_08BB8BC4(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { store_vtable_return(rt, ctx, 0x08CC3B18u); }
void func_08BB8CDC(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { store_vtable_return(rt, ctx, 0x08CC3B18u); }
void func_08BB8E8C(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { store_vtable_return(rt, ctx, 0x08CC3BD0u); }
void func_08BB8EF4(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { store_vtable_return(rt, ctx, 0x08CC3B90u); }
void func_08BB90F0(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { store_vtable_return(rt, ctx, 0x08CC3BD0u); }
void func_08BB9110(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { store_vtable_return(rt, ctx, 0x08CC3B90u); }
void func_08BB920C(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { store_vtable_return(rt, ctx, 0x08CC3C40u); }
void func_08BB9354(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { store_vtable_return(rt, ctx, 0x08CC3C40u); }
void func_08BB95EC(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { store_vtable_return(rt, ctx, 0x08CC00C0u); }
void func_08BB960C(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { store_vtable_return(rt, ctx, 0x08CC00C0u); }
void func_08BB962C(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { store_vtable_return(rt, ctx, 0x08CBFF88u); }
void func_08BB9840(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { store_vtable_return(rt, ctx, 0x08CBFF88u); }
void func_08BB9AE4(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { store_vtable_return(rt, ctx, 0x08CBFF70u); }
void func_08BB9B90(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { store_vtable_return(rt, ctx, 0x08CBFF70u); }
void func_08BBA084(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { store_vtable_return(rt, ctx, 0x08CC00C0u); }
void func_08BBA19C(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { store_vtable_return(rt, ctx, 0x08CC00C0u); }
void func_08BBA1CC(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { store_vtable_return(rt, ctx, 0x08CC00C0u); }
void func_08BBA2D0(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { store_vtable_return(rt, ctx, 0x08CC00C0u); }
void func_08BBA338(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { store_vtable_return(rt, ctx, 0x08CC3E08u); }
void func_08BBA368(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { store_vtable_return(rt, ctx, 0x08CC3E38u); }
void func_08BBA400(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { store_vtable_return(rt, ctx, 0x08CC3E38u); }
void func_08BBA420(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { store_vtable_return(rt, ctx, 0x08CC3E08u); }
void func_08BBA460(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { store_vtable_return(rt, ctx, 0x08CC3E60u); }
void func_08BBA498(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { store_vtable_return(rt, ctx, 0x08CC4040u); }
void func_08BBA518(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { store_vtable_return(rt, ctx, 0x08CC4020u); }
void func_08BBA5B0(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { store_vtable_return(rt, ctx, 0x08CC40A8u); }
void func_08BBA5D0(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { store_vtable_return(rt, ctx, 0x08CC4078u); }
void func_08BBAFC8(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { store_vtable_return(rt, ctx, 0x08CC4078u); }
void func_08BBAFE8(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { store_vtable_return(rt, ctx, 0x08CC40A8u); }
void func_08BBB6A8(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { store_vtable_return(rt, ctx, 0x08CC40F8u); }
void func_08BBBCE8(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { store_vtable_return(rt, ctx, 0x08CC40F8u); }
void func_08BBBE34(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { store_vtable_return(rt, ctx, 0x08CC2760u); }
void func_08BBBF94(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { store_vtable_return(rt, ctx, 0x08CC3728u); }
void func_08BBBFB4(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { store_vtable_return(rt, ctx, 0x08CC3728u); }
void func_08BBBFC4(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { store_vtable_return(rt, ctx, 0x08CC52E0u); }
void func_08BBBFE4(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { store_vtable_return(rt, ctx, 0x08CC5288u); }
void func_08BBC004(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { store_vtable_return(rt, ctx, 0x08CC4358u); }
void func_08BBC024(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { store_vtable_return(rt, ctx, 0x08CC4338u); }
void func_08BBC06C(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { store_vtable_return(rt, ctx, 0x08CC4320u); }
void func_08BBD6E4(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { store_vtable_return(rt, ctx, 0x08CC2578u); }
void func_08BBD77C(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { store_vtable_return(rt, ctx, 0x08CC2578u); }
void func_08BC251C(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { store_vtable_return(rt, ctx, 0x08CC00C0u); }
void func_08BC253C(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { store_vtable_return(rt, ctx, 0x08CC00C0u); }
void func_08BC254C(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { store_vtable_return(rt, ctx, 0x08CC00C0u); }
void func_08BC256C(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { store_vtable_return(rt, ctx, 0x08CC00C0u); }
void func_08BC259C(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { store_vtable_return(rt, ctx, 0x08CC00C0u); }
void func_08BC25AC(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { store_vtable_return(rt, ctx, 0x08CC00C0u); }
void func_08BC25CC(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { store_vtable_return(rt, ctx, 0x08CC00C0u); }
void func_08BC25EC(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { store_vtable_return(rt, ctx, 0x08CC00C0u); }
void func_08BC260C(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { store_vtable_return(rt, ctx, 0x08CC00C0u); }
void func_08BC262C(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { store_vtable_return(rt, ctx, 0x08CC00C0u); }
void func_08BC2690(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { store_vtable_return(rt, ctx, 0x08CC00C0u); }
void func_08BC2F84(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { store_vtable_return(rt, ctx, 0x08CC00C0u); }
void func_08BC2FA4(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { store_vtable_return(rt, ctx, 0x08CC00C0u); }
void func_08BC2FC4(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { store_vtable_return(rt, ctx, 0x08CC00C0u); }
void func_08BC2FE4(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { store_vtable_return(rt, ctx, 0x08CC00C0u); }
void func_08BC2FF4(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { store_vtable_return(rt, ctx, 0x08CC00C0u); }
void func_08BC3014(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { store_vtable_return(rt, ctx, 0x08CC00C0u); }
void func_08BC3034(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { store_vtable_return(rt, ctx, 0x08CC00C0u); }
void func_08BC3054(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { store_vtable_return(rt, ctx, 0x08CC00C0u); }
void func_08BC3518(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { store_vtable_return(rt, ctx, 0x08CBFF70u); }
void func_08BC35B4(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { store_vtable_return(rt, ctx, 0x08CBFF70u); }
void func_08BC3650(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { store_vtable_return(rt, ctx, 0x08CBFF70u); }
void func_08BC36E4(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { store_vtable_return(rt, ctx, 0x08CBFF70u); }
void func_08BC3778(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { store_vtable_return(rt, ctx, 0x08CBFF70u); }
void func_08BC380C(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { store_vtable_return(rt, ctx, 0x08CBFF70u); }
void func_08BC38A0(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { store_vtable_return(rt, ctx, 0x08CBFF70u); }
void func_08BC3934(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { store_vtable_return(rt, ctx, 0x08CBFF70u); }
void func_08BC3CC8(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { store_vtable_return(rt, ctx, 0x08CBFF70u); }
void func_08BC3D74(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { store_vtable_return(rt, ctx, 0x08CBFF70u); }
void func_08BC3E28(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { store_vtable_return(rt, ctx, 0x08CBFF70u); }
void func_08BC3EF8(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { store_vtable_return(rt, ctx, 0x08CBFF70u); }
void func_08BC3FA4(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { store_vtable_return(rt, ctx, 0x08CBFF70u); }
void func_08BC3FC4(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { store_vtable_return(rt, ctx, 0x08CBFF88u); }
void func_08BC413C(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { store_vtable_return(rt, ctx, 0x08CBFF88u); }
void func_08BC42B4(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { store_vtable_return(rt, ctx, 0x08CBFF88u); }
void func_08BC442C(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { store_vtable_return(rt, ctx, 0x08CBFF88u); }
void func_08BC45A4(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { store_vtable_return(rt, ctx, 0x08CBFF88u); }
void func_08BC471C(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { store_vtable_return(rt, ctx, 0x08CBFF88u); }
void func_08BC4894(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { store_vtable_return(rt, ctx, 0x08CBFF88u); }
void func_08BC4A0C(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { store_vtable_return(rt, ctx, 0x08CBFF88u); }
void func_08BC4B84(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { store_vtable_return(rt, ctx, 0x08CBFF88u); }
void func_08BC4D0C(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { store_vtable_return(rt, ctx, 0x08CBFF88u); }
void func_08BC4E94(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { store_vtable_return(rt, ctx, 0x08CBFF88u); }
void func_08BC5010(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { store_vtable_return(rt, ctx, 0x08CBFF88u); }
void func_08BC508C(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { store_vtable_return(rt, ctx, 0x08CBFF88u); }
void func_08BC591C(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { store_vtable_return(rt, ctx, 0x08CBFF88u); }
void func_08BC5D88(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { store_vtable_return(rt, ctx, 0x08CBFF88u); }
void func_08BC5FF8(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { store_vtable_return(rt, ctx, 0x08CBFF88u); }
void func_08BC7724(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { store_vtable_return(rt, ctx, 0x08CBF488u); }
void func_08BC9ED8(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { store_vtable_return(rt, ctx, 0x08CBF488u); }
void func_08BC9EF8(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { store_vtable_return(rt, ctx, 0x08CBF488u); }
void func_08BCB3C8(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { store_vtable_return(rt, ctx, 0x08CC00C0u); }
void func_08BCB3E8(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { store_vtable_return(rt, ctx, 0x08CC00C0u); }
void func_08BCB408(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { store_vtable_return(rt, ctx, 0x08CC00C0u); }
void func_08BCB428(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { store_vtable_return(rt, ctx, 0x08CC00C0u); }
void func_08BCB448(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { store_vtable_return(rt, ctx, 0x08CC00C0u); }
void func_08BCB468(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { store_vtable_return(rt, ctx, 0x08CC00C0u); }
void func_08BCB488(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { store_vtable_return(rt, ctx, 0x08CC00C0u); }
void func_08BCB4A8(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { store_vtable_return(rt, ctx, 0x08CC00C0u); }
void func_08BCB4C8(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { store_vtable_return(rt, ctx, 0x08CC00C0u); }
void func_08BCB4E8(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { store_vtable_return(rt, ctx, 0x08CC00C0u); }
void func_08BCB4F8(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { store_vtable_return(rt, ctx, 0x08CC00C0u); }
void func_08BCB5E8(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { store_vtable_return(rt, ctx, 0x08CC00C0u); }
void func_08BCB6D8(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { store_vtable_return(rt, ctx, 0x08CC00C0u); }
void func_08BCB7C8(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { store_vtable_return(rt, ctx, 0x08CC00C0u); }
void func_08BCB8B8(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { store_vtable_return(rt, ctx, 0x08CC00C0u); }
void func_08BCB9A8(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { store_vtable_return(rt, ctx, 0x08CC00C0u); }
void func_08BCBA98(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { store_vtable_return(rt, ctx, 0x08CC00C0u); }
void func_08BCBB88(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { store_vtable_return(rt, ctx, 0x08CC00C0u); }
void func_08BCBC78(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { store_vtable_return(rt, ctx, 0x08CC00C0u); }
void func_08BCBEE8(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { store_vtable_return(rt, ctx, 0x08CC00C0u); }
void func_08BCBF18(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { store_vtable_return(rt, ctx, 0x08CC00C0u); }
void func_08BCBF38(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { store_vtable_return(rt, ctx, 0x08CC00C0u); }
void func_08BCBF58(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { store_vtable_return(rt, ctx, 0x08CC00C0u); }
void func_08BCBF78(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { store_vtable_return(rt, ctx, 0x08CC00C0u); }
void func_08BCBF98(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { store_vtable_return(rt, ctx, 0x08CC00C0u); }
void func_08BCBFB8(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { store_vtable_return(rt, ctx, 0x08CC00C0u); }
void func_08BCBFD8(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { store_vtable_return(rt, ctx, 0x08CC00C0u); }
void func_08BCBFF8(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { store_vtable_return(rt, ctx, 0x08CC00C0u); }
void func_08BCC018(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { store_vtable_return(rt, ctx, 0x08CC00C0u); }
void func_08BCC038(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { store_vtable_return(rt, ctx, 0x08CC00C0u); }
void func_08BCC058(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { store_vtable_return(rt, ctx, 0x08CC00C0u); }
void func_08BCC068(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { store_vtable_return(rt, ctx, 0x08CC00C0u); }
void func_08BCC158(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { store_vtable_return(rt, ctx, 0x08CC00C0u); }
void func_08BCC248(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { store_vtable_return(rt, ctx, 0x08CC00C0u); }
void func_08BCC338(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { store_vtable_return(rt, ctx, 0x08CC00C0u); }
void func_08BCC428(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { store_vtable_return(rt, ctx, 0x08CC00C0u); }
void func_08BCC518(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { store_vtable_return(rt, ctx, 0x08CC00C0u); }
void func_08BCC608(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { store_vtable_return(rt, ctx, 0x08CC00C0u); }
void func_08BCC6F8(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { store_vtable_return(rt, ctx, 0x08CC00C0u); }
void func_08BCC7E8(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { store_vtable_return(rt, ctx, 0x08CC00C0u); }
void func_08BCC8D8(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { store_vtable_return(rt, ctx, 0x08CC00C0u); }
void func_08BCCDC4(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { store_vtable_return(rt, ctx, 0x08CC00C0u); }
void func_08BCF700(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { store_vtable_return(rt, ctx, 0x08CC5388u); }
void func_08BCF84C(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { store_vtable_return(rt, ctx, 0x08CC5388u); }
void func_08BD2BC8(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { store_vtable_return(rt, ctx, 0x08CC4358u); }
void func_08BD5374(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { store_vtable_return(rt, ctx, 0x08CBF488u); }
void func_08BDA3CC(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { store_vtable_return(rt, ctx, 0x08CC5678u); }
void func_08BDA9A8(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { store_vtable_return(rt, ctx, 0x08CC5678u); }
void func_08BDAE6C(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { store_vtable_return(rt, ctx, 0x08CC56F0u); }
void func_08BDAE8C(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { store_vtable_return(rt, ctx, 0x08CC5720u); }
void func_08BDB280(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { store_vtable_return(rt, ctx, 0x08CC56F0u); }
void func_08BDB2A0(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { store_vtable_return(rt, ctx, 0x08CC5720u); }
void func_08BDB31C(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { store_vtable_return(rt, ctx, 0x08CBF488u); }
void func_08BDB3A0(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { store_vtable_return(rt, ctx, 0x08CBF488u); }
void func_08BDB424(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { store_vtable_return(rt, ctx, 0x08CBF488u); }
void func_08BDB444(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { store_vtable_return(rt, ctx, 0x08CBF488u); }
void func_08BDB464(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { store_vtable_return(rt, ctx, 0x08CBF488u); }
void func_08BDBD10(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { store_vtable_return(rt, ctx, 0x08CC57E0u); }
void func_08BDBDEC(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { store_vtable_return(rt, ctx, 0x08CC57E0u); }
void func_08BDBE0C(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { store_vtable_return(rt, ctx, 0x08CC5828u); }
void func_08BDBEA4(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { store_vtable_return(rt, ctx, 0x08CC5828u); }
void func_08BDBF48(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { store_vtable_return(rt, ctx, 0x08CBF518u); }
void func_08BDC854(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { store_vtable_return(rt, ctx, 0x08CBF488u); }
void func_08BDC8B8(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { store_vtable_return(rt, ctx, 0x08CC5A98u); }
void func_08BDC9B4(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { store_vtable_return(rt, ctx, 0x08CC5950u); }
void func_08BDC9D4(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { store_vtable_return(rt, ctx, 0x08CC5A80u); }
void func_08BDCB38(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { store_vtable_return(rt, ctx, 0x08CC5978u); }
void func_08BDCB84(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { store_vtable_return(rt, ctx, 0x08CC5950u); }
void func_08BDCBB4(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { store_vtable_return(rt, ctx, 0x08CC5A80u); }
void func_08BDD660(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { store_vtable_return(rt, ctx, 0x08CC6130u); }
void func_08BDD690(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { store_vtable_return(rt, ctx, 0x08CC6130u); }
void func_08BDD6B0(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { store_vtable_return(rt, ctx, 0x08CC6130u); }
void func_08BDD6D0(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { store_vtable_return(rt, ctx, 0x08CC6130u); }
void func_08BDD6F0(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { store_vtable_return(rt, ctx, 0x08CC6130u); }
void func_08BDD748(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { store_vtable_return(rt, ctx, 0x08CC2760u); }
void func_08BDFEB4(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { store_vtable_return(rt, ctx, 0x08CC6780u); }
void func_08BDFF90(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { store_vtable_return(rt, ctx, 0x08CC6780u); }
void func_08BDFFB0(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { store_vtable_return(rt, ctx, 0x08CC6828u); }
void func_08BEDCA8(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { store_vtable_return(rt, ctx, 0x08CCE030u); }
void func_08BEDCD0(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { store_vtable_return(rt, ctx, 0x08CCDFF8u); }
void func_08BEE05C(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { store_vtable_return(rt, ctx, 0x08CCE030u); }
void func_08BEE07C(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { store_vtable_return(rt, ctx, 0x08CCDFF8u); }
void func_08BF599C(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { store_vtable_return(rt, ctx, 0x08CCE7D8u); }
void func_08BF5CD0(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { store_vtable_return(rt, ctx, 0x08CCE7D8u); }
void func_08BF8A10(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { store_vtable_return(rt, ctx, 0x08CCEAA0u); }
void func_08BFABF4(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { store_vtable_return(rt, ctx, 0x08CCEAA0u); }
void func_08BFAC14(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { store_vtable_return(rt, ctx, 0x08CCEAA0u); }
void func_08BFAC34(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { store_vtable_return(rt, ctx, 0x08CCEAA0u); }
void func_08C02A00(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { store_vtable_return(rt, ctx, 0x08CCEAA0u); }
void func_08C098AC(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { store_vtable_return(rt, ctx, 0x08CCEAA0u); }
void func_08C19080(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { store_vtable_return(rt, ctx, 0x08CD0D70u); }
void func_08C1915C(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { store_vtable_return(rt, ctx, 0x08CD0D70u); }
void func_08C1917C(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { store_vtable_return(rt, ctx, 0x08CD0DA0u); }
void func_08C1922C(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { store_vtable_return(rt, ctx, 0x08CD0DA0u); }
void func_08C1924C(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { store_vtable_return(rt, ctx, 0x08CD0DD0u); }
void func_08C19328(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { store_vtable_return(rt, ctx, 0x08CD0DD0u); }
void func_08C19420(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { store_vtable_return(rt, ctx, 0x08CD0E00u); }
void func_08C1982C(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { store_vtable_return(rt, ctx, 0x08CD0E00u); }
void func_08C1A88C(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { store_vtable_return(rt, ctx, 0x08CD1E18u); }
void func_08C1A968(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { store_vtable_return(rt, ctx, 0x08CD1E18u); }
void func_08C1B374(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { store_vtable_return(rt, ctx, 0x08CD1E48u); }
void func_08C1B414(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { store_vtable_return(rt, ctx, 0x08CD1E48u); }
void func_08C1B54C(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { store_vtable_return(rt, ctx, 0x08CD1E70u); }
void func_08C1B6B0(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { store_vtable_return(rt, ctx, 0x08CD1E98u); }
void func_08C1B78C(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { store_vtable_return(rt, ctx, 0x08CD1E98u); }
void func_08C1E3B8(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { store_vtable_return(rt, ctx, 0x08CD2188u); }
void func_08C1E3E8(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { store_vtable_return(rt, ctx, 0x08CD2188u); }
void func_08C1F600(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { store_vtable_return(rt, ctx, 0x08CD3638u); }
void func_08C2148C(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { store_vtable_return(rt, ctx, 0x08CD3680u); }
void func_08C21974(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { store_vtable_return(rt, ctx, 0x08CD3680u); }
void func_08C2199C(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { store_vtable_return(rt, ctx, 0x08CD3680u); }
void func_08C2DED4(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { store_vtable_return(rt, ctx, 0x08CBE7C8u); }
void func_08C312A4(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { store_vtable_return(rt, ctx, 0x08CD5388u); }
void func_08C33FE8(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { store_vtable_return(rt, ctx, 0x08CD5388u); }
void func_08C34008(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { store_vtable_return(rt, ctx, 0x08CD5388u); }
void func_08C34028(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { store_vtable_return(rt, ctx, 0x08CD5388u); }
void func_08C34048(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { store_vtable_return(rt, ctx, 0x08CD5388u); }
void func_08C34068(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { store_vtable_return(rt, ctx, 0x08CD5388u); }
void func_08C34088(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { store_vtable_return(rt, ctx, 0x08CD5388u); }
void func_08C340A8(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { store_vtable_return(rt, ctx, 0x08CD5388u); }
void func_08C340C8(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { store_vtable_return(rt, ctx, 0x08CD5388u); }
void func_08C340E8(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { store_vtable_return(rt, ctx, 0x08CD5388u); }
void func_08C34108(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { store_vtable_return(rt, ctx, 0x08CD5388u); }
void func_08C34128(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { store_vtable_return(rt, ctx, 0x08CD5388u); }
void func_08C34148(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { store_vtable_return(rt, ctx, 0x08CD5388u); }
void func_08C34168(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { store_vtable_return(rt, ctx, 0x08CD5388u); }
void func_08C34188(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { store_vtable_return(rt, ctx, 0x08CD5388u); }
void func_08C341A8(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { store_vtable_return(rt, ctx, 0x08CD5388u); }
void func_08C341C8(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { store_vtable_return(rt, ctx, 0x08CD5388u); }
void func_08C341E8(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { store_vtable_return(rt, ctx, 0x08CD5388u); }
void func_08C34208(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { store_vtable_return(rt, ctx, 0x08CD5388u); }
void func_08C34228(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { store_vtable_return(rt, ctx, 0x08CD5388u); }
void func_08C3C55C(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { store_vtable_return(rt, ctx, 0x08CD63D8u); }
void func_08C3C7D0(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { store_vtable_return(rt, ctx, 0x08CD6578u); }
void func_08C3CA9C(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { store_vtable_return(rt, ctx, 0x08CBF488u); }
void func_08C3CABC(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { store_vtable_return(rt, ctx, 0x08CBF488u); }
void func_08C3CADC(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { store_vtable_return(rt, ctx, 0x08CD6628u); }
void func_08C3CB0C(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { store_vtable_return(rt, ctx, 0x08CD6678u); }
void func_08C3CC00(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { store_vtable_return(rt, ctx, 0x08CD6678u); }
void func_08C3CC20(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { store_vtable_return(rt, ctx, 0x08CD6718u); }
void func_08C3D4D8(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { store_vtable_return(rt, ctx, 0x08CD6958u); }
void func_08C3D588(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { store_vtable_return(rt, ctx, 0x08CD6958u); }
void func_08C3D608(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { store_vtable_return(rt, ctx, 0x08CD6A00u); }
void func_08C3D7C0(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { store_vtable_return(rt, ctx, 0x08CD6A00u); }
void func_08C3D858(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { store_vtable_return(rt, ctx, 0x08CD6A88u); }
void func_08C3D910(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { store_vtable_return(rt, ctx, 0x08CD6A88u); }
void func_08C3D930(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { store_vtable_return(rt, ctx, 0x08CD6B10u); }
void func_08C3DA60(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { store_vtable_return(rt, ctx, 0x08CD6B10u); }
void func_08C3DA80(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { store_vtable_return(rt, ctx, 0x08CD6BE8u); }
void func_08C3DAF4(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { store_vtable_return(rt, ctx, 0x08CD6D08u); }
void func_08C3DEAC(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { store_vtable_return(rt, ctx, 0x08CD6D08u); }
void func_08C3DF1C(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { store_vtable_return(rt, ctx, 0x08CBF488u); }
void func_08C3E06C(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { store_vtable_return(rt, ctx, 0x08CD6D70u); }
void func_08C3E108(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { store_vtable_return(rt, ctx, 0x08CD6F68u); }
void func_08C3F080(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { store_vtable_return(rt, ctx, 0x08CD7030u); }
void func_08C3F1E0(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { store_vtable_return(rt, ctx, 0x08CD7030u); }
void func_08C3F39C(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { store_vtable_return(rt, ctx, 0x08CD70B0u); }
void func_08C3F3BC(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { store_vtable_return(rt, ctx, 0x08CD70B0u); }
void func_08C3F3DC(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { store_vtable_return(rt, ctx, 0x08CD70B0u); }
void func_08C3F3EC(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { store_vtable_return(rt, ctx, 0x08CD70B0u); }
void func_08C3F4F4(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { store_vtable_return(rt, ctx, 0x08CD70B0u); }
void func_08C3F514(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { store_vtable_return(rt, ctx, 0x08CD70B0u); }
void func_08C3F804(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { store_vtable_return(rt, ctx, 0x08CD7118u); }
void func_08C3F824(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { store_vtable_return(rt, ctx, 0x08CD7150u); }
void func_08C3F8CC(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { store_vtable_return(rt, ctx, 0x08CD7150u); }
void func_08C446F0(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { store_vtable_return(rt, ctx, 0x08CBF428u); }
void func_08C498E4(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { store_vtable_return(rt, ctx, 0x08CD79C8u); }
void func_08C4A9EC(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { store_vtable_return(rt, ctx, 0x08CD79C8u); }
void func_08C4C5C8(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { store_vtable_return(rt, ctx, 0x08CD7B38u); }
void func_08C4C7C0(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { store_vtable_return(rt, ctx, 0x08CD7B38u); }
void func_08C4D0B0(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { store_vtable_return(rt, ctx, 0x08CBFF70u); }
void func_08C4D14C(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { store_vtable_return(rt, ctx, 0x08CBFF88u); }
void func_08C4D16C(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { store_vtable_return(rt, ctx, 0x08CBFF88u); }
void func_08C4E854(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { store_vtable_return(rt, ctx, 0x08CBF488u); }
void func_08C4F028(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { store_vtable_return(rt, ctx, 0x08CD9428u); }
void func_08C4F46C(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { store_vtable_return(rt, ctx, 0x08CD9428u); }
void func_08C4F968(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { store_vtable_return(rt, ctx, 0x08CD9428u); }
void func_08C4F988(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { store_vtable_return(rt, ctx, 0x08CD9428u); }
void func_08C4FA04(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { store_vtable_return(rt, ctx, 0x08CD9460u); }
void func_08C4FA4C(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { store_vtable_return(rt, ctx, 0x08CD9460u); }
void func_08C4FA6C(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { store_vtable_return(rt, ctx, 0x08CD94D0u); }
void func_08C4FAB4(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { store_vtable_return(rt, ctx, 0x08CD94D0u); }
void func_08C50524(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { store_vtable_return(rt, ctx, 0x08CDA7A8u); }
void func_08C53CA4(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { store_vtable_return(rt, ctx, 0x08CDAC78u); }
void func_08865EE4(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { store_vtable_return(rt, ctx, 0x08CBF5D8u); }
void func_08925AE4(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { store_vtable_return(rt, ctx, 0x08CC6078u); }
void func_08925B48(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { store_vtable_return(rt, ctx, 0x08CC6078u); }
void func_08925FF8(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { store_vtable_return(rt, ctx, 0x08CC60B8u); }
void func_08929CB0(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { store_vtable_return(rt, ctx, 0x08CC62F8u); }
void func_08929D88(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { store_vtable_return(rt, ctx, 0x08CC6318u); }
void func_08929DD0(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { store_vtable_return(rt, ctx, 0x08CC6318u); }
void func_08929DE0(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { store_vtable_return(rt, ctx, 0x08CC6318u); }
void func_08929DF0(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { store_vtable_return(rt, ctx, 0x08CC6318u); }
void func_08AB8888(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { store_vtable_return(rt, ctx, 0x08CD5EC0u); }
void func_08AB94E4(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { store_vtable_return(rt, ctx, 0x08CD5F48u); }
void func_08AB9E30(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { store_vtable_return(rt, ctx, 0x08CD5FB8u); }
void func_08ABB390(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { store_vtable_return(rt, ctx, 0x08CD6140u); }
void func_08ABBCD8(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { store_vtable_return(rt, ctx, 0x08CD61C0u); }
void func_08ABC75C(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { store_vtable_return(rt, ctx, 0x08CD6248u); }
void func_08ABF6C0(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { store_vtable_return(rt, ctx, 0x08CD6420u); }
void func_08AC2680(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { store_vtable_return(rt, ctx, 0x08CD6628u); }
void func_08AD7DF8(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { store_vtable_return(rt, ctx, 0x08CD6FC8u); }
void func_08AF6434(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { store_vtable_return(rt, ctx, 0x08CD7348u); }
void func_08B08420(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { store_vtable_return(rt, ctx, 0x08CD79F8u); }
void func_08B0C1D8(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { store_vtable_return(rt, ctx, 0x08CD7B50u); }
void func_08B0CEB4(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { store_vtable_return(rt, ctx, 0x08CD7B98u); }
void func_08B1E0EC(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { store_vtable_return(rt, ctx, 0x08CD9360u); }
void func_08B1E11C(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { store_vtable_return(rt, ctx, 0x08CD9370u); }
void func_08B21928(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { store_vtable_return(rt, ctx, 0x08CD9518u); }
void func_08B219C0(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { store_vtable_return(rt, ctx, 0x08CD9518u); }
void func_08B219D0(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { store_vtable_return(rt, ctx, 0x08CD9518u); }
void func_08B24D3C(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { store_vtable_return(rt, ctx, 0x08CD9630u); }
void func_08B27270(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { store_vtable_return(rt, ctx, 0x08CD9660u); }
void func_08B2B0A8(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { store_vtable_return(rt, ctx, 0x08CDA6C0u); }
void func_08B5C280(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { store_vtable_return(rt, ctx, 0x08CDAE78u); }
void func_08B6258C(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { store_vtable_return(rt, ctx, 0x08CDBF58u); }
void func_08B640F4(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { store_vtable_return(rt, ctx, 0x08CDC070u); }
void func_08B89CF0(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { store_vtable_return(rt, ctx, 0x08CBE300u); }
void func_08C1B490(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { store_vtable_return(rt, ctx, 0x08CD1E70u); }
void func_088F897C(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { store_vtable_return(rt, ctx, 0x08CC3EC8u); }
void func_08B1FD74(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { store_vtable_return(rt, ctx, 0x08CD9498u); }

// two_step rows
void func_089B45EC(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { two_step(rt, ctx, 0x089BA59Cu, 0x089B44E4u); }
void func_08A5176C(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { two_step(rt, ctx, 0x08B2E924u, 0x08A5159Cu); }
void func_08B1B99C(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { two_step(rt, ctx, 0x08B2E224u, 0x08B2E28Cu); }

// query rows
void func_08932A38(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { record_query(rt, ctx, 0x00000028u, 0x0000002Cu, 0x00000008u); }
void func_08932A74(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { record_query(rt, ctx, 0x00000028u, 0x0000002Cu, 0x0000000Au); }
void func_08932AB0(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { record_query(rt, ctx, 0x00000078u, 0x0000007Cu, 0x00000008u); }

// holder-core getter rows (0x0881ECEC / 0x0881ED80 are MCarCollection::getFavoriteSize / getCarCountFavorite in config/symbol_addrs.txt)
void func_0881ECEC(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { holder_core_getter(rt, ctx, 0x0881BD98u, 0x08C98F48u, 0x0881B068u, 0x0881AF28u, 0x08A85B1Cu); }
void func_0881ED80(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { holder_core_getter(rt, ctx, 0x0881BD98u, 0x08C98F48u, 0x0881B068u, 0x0881AF30u, 0x08A85B1Cu); }
void func_08A1B720(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { holder_core_getter(rt, ctx, 0x08A1B570u, 0x08CAA104u, 0x08A1B3CCu, 0x08A1B388u, 0x08A85B1Cu); }
void func_08A1B848(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { holder_core_getter(rt, ctx, 0x08A1B570u, 0x08CAA104u, 0x08A1B3CCu, 0x08A1B398u, 0x08A85B1Cu); }

// static_init rows
void func_08B52DDC(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { static_init_store(rt, ctx, 0x08B57E40u, 0x08CE0DCCu); }
void func_08B581F4(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { static_init_store(rt, ctx, 0x08B57E40u, 0x08D6CEA4u); }

// swapped rows
void func_08B5378C(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { swapped_tail(rt, ctx, 0x08B531B4u); }
void func_08B5379C(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { swapped_tail(rt, ctx, 0x08B53528u); }

// vtable_tail rows
void func_0886A858(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { vtable_then_tail(rt, ctx, 0x08CBF710u, 0x0887C644u, 100u); }
void func_0887D080(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { vtable_then_tail(rt, ctx, 0x08CBFF08u, 0x0887D034u, 4u); }
// func_0887D080 with other constants:
void func_0887D094(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { vtable_then_tail(rt, ctx, 0x08CBFF08u, 0x0887D034u, 4u); }
void func_08ABDE8C(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { vtable_then_tail(rt, ctx, 0x08CD6370u, 0x08B1DE1Cu, 12u); }
void func_08B1D020(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { vtable_then_tail(rt, ctx, 0x08CD9350u, 0x08B28DC4u, 4u); }
void func_08C72BE4(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { vtable_then_tail(rt, ctx, 0x08CDBDF0u, 0x08B5D34Cu, 28u); }
// func_0887D080 with other constants:
void func_0886A86C(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { vtable_then_tail(rt, ctx, 0x08CBF710u, 0x0887C644u, 100u); }
void func_08ABD240(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { vtable_then_tail(rt, ctx, 0x08CD6308u, 0x08C3C46Cu, 32u); }
void func_08ABDEA0(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { vtable_then_tail(rt, ctx, 0x08CD6370u, 0x08B1DE1Cu, 12u); }
void func_08B08340(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { vtable_then_tail(rt, ctx, 0x08CD79E0u, 0x08B28DC4u, 4u); }
void func_08B08354(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { vtable_then_tail(rt, ctx, 0x08CD79E0u, 0x08B28DC4u, 4u); }
void func_08B1D034(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { vtable_then_tail(rt, ctx, 0x08CD9350u, 0x08B28DC4u, 4u); }
void func_08C1D204(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { vtable_then_tail(rt, ctx, 0x08CD1F30u, 0x08A5B9ECu, 4u); }
void func_08C6FE54(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { vtable_then_tail(rt, ctx, 0x08CDBDF0u, 0x08B5D34Cu, 28u); }
void func_08C72BF8(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { vtable_then_tail(rt, ctx, 0x08CDBDF0u, 0x08B5D34Cu, 28u); }

// two_step_add rows
void func_08B52B48(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { call_then_tail_add(rt, ctx, 0x08B5284Cu, 32u, 0x08B54808u); }
void func_08BE4084(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { call_then_tail_add(rt, ctx, 0x08BE4008u, 12u, 0x08B28DC4u); }

// holder_use rows
void func_089C11D0(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { holder_use(rt, ctx, 0x089BEE4Cu, 0x08CA5EB4u, 0x089C10C8u); }
void func_08A14FF0(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { holder_use(rt, ctx, 0x08A14610u, 0x08CA9A6Cu, 0x08A14D94u); }
void func_08A37010(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { holder_use(rt, ctx, 0x08A36FD0u, 0x08CAD0CCu, 0x08A36DE0u); }

// make rows
void func_08A12E38(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { make_instance(rt, ctx, 1984u, 0x08A12C54u, 0x089C15F4u); }
void func_08A1BFD0(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { make_instance(rt, ctx, 28u, 0x08A1BF20u, 0x08A76AB4u); }

// assign rows
void func_08A04254(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { assign_make(rt, ctx, 0x08A04204u); }
void func_08A1CA40(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { assign_make(rt, ctx, 0x08A1C9F0u); }

} // namespace
// Batch 158: more members of the load_then_call family (tools.family_rows), verified by synthetic cases.
void func_08838E28(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { load_then_call(rt, ctx, 0x08838DA8u, 0x00000014u); }
void func_08838E68(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { load_then_call(rt, ctx, 0x08838E4Cu, 0x00000014u); }
void func_0885E170(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { load_then_call(rt, ctx, 0x088D9CCCu, 0x000005ACu); }
void func_088750C8(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { load_then_call(rt, ctx, 0x08876850u, 0x00000000u); }
void func_088750E4(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { load_then_call(rt, ctx, 0x08875CD0u, 0x00000000u); }
void func_08891798(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { load_then_call(rt, ctx, 0x08891710u, 0x00000000u); }
void func_08891838(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { load_then_call(rt, ctx, 0x088917B4u, 0x00000000u); }
void func_08892084(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { load_then_call(rt, ctx, 0x08891F04u, 0x00000000u); }
void func_088CE8F0(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { load_then_call(rt, ctx, 0x088DA0BCu, 0x00000004u); }
void func_088E4B48(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { load_then_call(rt, ctx, 0x088ECB1Cu, 0x00000000u); }
void func_08A4CDD8(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { load_then_call(rt, ctx, 0x08A506B8u, 0x00000078u); }
void func_08A85658(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { load_then_call(rt, ctx, 0x08B71CE0u, 0x00000014u); }
void func_08AC3324(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { load_then_call(rt, ctx, 0x08AC322Cu, 0x00000000u); }
void func_08AC4050(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { load_then_call(rt, ctx, 0x08AC3FD4u, 0x00000000u); }
void func_08AC416C(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { load_then_call(rt, ctx, 0x08AC406Cu, 0x00000000u); }
void func_08ACBBF4(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { load_then_call(rt, ctx, 0x08ACBBA8u, 0x00000000u); }
void func_08ACC624(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { load_then_call(rt, ctx, 0x08ACC5DCu, 0x00000000u); }
void func_08B166DC(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { load_then_call(rt, ctx, 0x08B23E50u, 0x000000A4u); }
// Batch 160: more members of the 0x0881ECEC family (tools.family_rows), verified by synthetic cases.
void func_0882F370(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { holder_core_getter(rt, ctx, 0x088297A8u, 0x08C9A2F8u, 0x088294D0u, 0x0885FCA4u, 0x08A97A6Cu); }
void func_0882F52C(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { holder_core_getter(rt, ctx, 0x088297A8u, 0x08C9A2F8u, 0x088294D0u, 0x0885E9B8u, 0x08A97A6Cu); }
void func_0882F674(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { holder_core_getter(rt, ctx, 0x088297A8u, 0x08C9A2F8u, 0x088294D0u, 0x0885EA5Cu, 0x08A97A6Cu); }
void func_0882FCF4(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { holder_core_getter(rt, ctx, 0x088297A8u, 0x08C9A2F8u, 0x088294D0u, 0x0885EBDCu, 0x08A97A6Cu); }
void func_0882FD88(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { holder_core_getter(rt, ctx, 0x088297A8u, 0x08C9A2F8u, 0x088294D0u, 0x0885EBFCu, 0x08A97A6Cu); }
void func_08833AFC(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { holder_core_getter(rt, ctx, 0x088297A8u, 0x08C9A2F8u, 0x088294D0u, 0x08862A90u, 0x08A97A6Cu); }
void func_08839204(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { holder_core_getter(rt, ctx, 0x08838FBCu, 0x08C9BBF8u, 0x08838DC4u, 0x08931784u, 0x08A85B1Cu); }
void func_08839298(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { holder_core_getter(rt, ctx, 0x08838FBCu, 0x08C9BBF8u, 0x08838DC4u, 0x0893205Cu, 0x08A85B1Cu); }
void func_08839440(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { holder_core_getter(rt, ctx, 0x08838FBCu, 0x08C9BBF8u, 0x08838DC4u, 0x08931790u, 0x08A85B1Cu); }
void func_088394D4(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { holder_core_getter(rt, ctx, 0x08838FBCu, 0x08C9BBF8u, 0x08838DC4u, 0x0893170Cu, 0x08A85B1Cu); }
void func_08839568(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { holder_core_getter(rt, ctx, 0x08838FBCu, 0x08C9BBF8u, 0x08838DC4u, 0x089318B8u, 0x08A85B1Cu); }
void func_088395FC(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { holder_core_getter(rt, ctx, 0x08838FBCu, 0x08C9BBF8u, 0x08838DC4u, 0x089318C4u, 0x08A85B1Cu); }
void func_088398D4(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { holder_core_getter(rt, ctx, 0x08838FBCu, 0x08C9BBF8u, 0x08838DC4u, 0x089316DCu, 0x08A85B1Cu); }
void func_08841C70(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { holder_core_getter(rt, ctx, 0x088418B4u, 0x08C9C584u, 0x0884177Cu, 0x0888EB90u, 0x08A5FA8Cu); }
void func_088421FC(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { holder_core_getter(rt, ctx, 0x088418B4u, 0x08C9C584u, 0x0884177Cu, 0x0888EBBCu, 0x08848DB8u); }
void func_08842290(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { holder_core_getter(rt, ctx, 0x088418B4u, 0x08C9C584u, 0x0884177Cu, 0x0888EBC8u, 0x0884642Cu); }
void func_08842324(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { holder_core_getter(rt, ctx, 0x088418B4u, 0x08C9C584u, 0x0884177Cu, 0x0888EBD4u, 0x08845694u); }
void func_08844C88(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { holder_core_getter(rt, ctx, 0x088447E8u, 0x08C9C948u, 0x08844634u, 0x08893D14u, 0x08A85B1Cu); }
void func_0884DD14(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { holder_core_getter(rt, ctx, 0x0884D660u, 0x08C9D198u, 0x0884D3D8u, 0x0889779Cu, 0x08A85B1Cu); }
void func_088556D8(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { holder_core_getter(rt, ctx, 0x088547C4u, 0x08C9E188u, 0x08854678u, 0x088A6028u, 0x08A85B1Cu); }
void func_088564B0(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { holder_core_getter(rt, ctx, 0x088547C4u, 0x08C9E188u, 0x08854678u, 0x088A6144u, 0x08A85B1Cu); }
void func_08856544(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { holder_core_getter(rt, ctx, 0x088547C4u, 0x08C9E188u, 0x08854678u, 0x088A5984u, 0x08A85B1Cu); }
void func_088574F0(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { holder_core_getter(rt, ctx, 0x088547C4u, 0x08C9E188u, 0x08854678u, 0x088A5804u, 0x08A85B1Cu); }
void func_08857704(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { holder_core_getter(rt, ctx, 0x088547C4u, 0x08C9E188u, 0x08854678u, 0x088A7618u, 0x08A85B1Cu); }
void func_08A1B7B4(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { holder_core_getter(rt, ctx, 0x08A1B570u, 0x08CAA104u, 0x08A1B3CCu, 0x08A1B390u, 0x08A85B1Cu); }
void func_08A1B8DC(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { holder_core_getter(rt, ctx, 0x08A1B570u, 0x08CAA104u, 0x08A1B3CCu, 0x08A1B3A0u, 0x08A85B1Cu); }
void func_08A1B970(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { holder_core_getter(rt, ctx, 0x08A1B570u, 0x08CAA104u, 0x08A1B3CCu, 0x08A1B3A8u, 0x08A85B1Cu); }
void func_08A1BA04(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { holder_core_getter(rt, ctx, 0x08A1B570u, 0x08CAA104u, 0x08A1B3CCu, 0x08A1B3B0u, 0x08A85B1Cu); }
void func_08A1BC30(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { holder_core_getter(rt, ctx, 0x08A1B570u, 0x08CAA104u, 0x08A1B3CCu, 0x08A1B3C4u, 0x08A85B1Cu); }
void func_08A1C408(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { holder_core_getter(rt, ctx, 0x08A1C370u, 0x08CAA224u, 0x08A1C0F4u, 0x08A1C11Cu, 0x08A85B1Cu); }
} // namespace hot_batch_75
} // namespace gt::game

#define HOT75(address, name, kind) GT_DECOMP(address, gt::game::hot_batch_75::name, gt::ReturnKind::kind)
HOT75(0x08BAC230u, func_08BAC230, Word);
HOT75(0x08C45D74u, func_08C45D74, Word);
HOT75(0x08C45DD8u, func_08C45DD8, Word);
HOT75(0x08C45DF8u, func_08C45DF8, Word);
HOT75(0x08C45EC0u, func_08C45EC0, Word);
HOT75(0x08C45F94u, func_08C45F94, Word);
HOT75(0x08C45F9Cu, func_08C45F9C, Word);
HOT75(0x08C31384u, func_08C31384, Word);
HOT75(0x08B34888u, func_08B34888, Word);
HOT75(0x08B34B24u, func_08B34B24, Word);
HOT75(0x08B34880u, func_08B34880, Word);
HOT75(0x08B34B1Cu, func_08B34B1C, Word);
HOT75(0x0886924Cu, func_0886924C, Word);
// Batch 141 (2026-10-25): the rest of this family, which no route reaches — verified by synthetic cases.
HOT75(0x0885F3C0u, func_0885F3C0, Word);
HOT75(0x08869244u, func_08869244, Word);
HOT75(0x0889117Cu, func_0889117C, Word);
HOT75(0x0889118Cu, func_0889118C, Word);
HOT75(0x0889DD64u, func_0889DD64, Word);
// HOT75(0x088A3710u, func_088A3710, Word);  // no comparable synthetic case yet
HOT75(0x088A3978u, func_088A3978, Word);
HOT75(0x088A3980u, func_088A3980, Word);
HOT75(0x088F187Cu, func_088F187C, Word);
HOT75(0x08916AB8u, func_08916AB8, Word);
HOT75(0x089272FCu, func_089272FC, Word);
HOT75(0x08939F4Cu, func_08939F4C, Word);
HOT75(0x08939F54u, func_08939F54, Word);
HOT75(0x08968F90u, func_08968F90, Word);
HOT75(0x08977318u, func_08977318, Word);
HOT75(0x0897D804u, func_0897D804, Word);
HOT75(0x0897D80Cu, func_0897D80C, Word);
HOT75(0x0897E6A4u, func_0897E6A4, Word);
HOT75(0x089B5828u, func_089B5828, Word);
HOT75(0x089F0B28u, func_089F0B28, Word);
HOT75(0x089FCA70u, func_089FCA70, Word);
HOT75(0x08A36DE0u, func_08A36DE0, Word);
HOT75(0x08A6C5C8u, func_08A6C5C8, Word);
HOT75(0x08A89F54u, func_08A89F54, Word);
// HOT75(0x08BBFF7Cu, func_08BBFF7C, Word);  // no comparable synthetic case yet
HOT75(0x08C53F84u, func_08C53F84, Word);
HOT75(0x089272ECu, func_089272EC, Word);
HOT75(0x08B52CDCu, func_08B52CDC, Word);
HOT75(0x08C45D7Cu, func_08C45D7C, Word);
HOT75(0x08B34DB0u, func_08B34DB0, Word);
HOT75(0x08875090u, func_08875090, Word);
HOT75(0x088750ACu, func_088750AC, Word);
HOT75(0x08884B0Cu, func_08884B0C, Word);
// Batch 141 (2026-10-25): the rest of this family, which no route reaches — verified by synthetic cases.
HOT75(0x0880BEE8u, func_0880BEE8, Word);
HOT75(0x0880BED8u, func_0880BED8, Word);
HOT75(0x08865ED4u, func_08865ED4, Word);
HOT75(0x08884AFCu, func_08884AFC, Word);
HOT75(0x0888E7FCu, func_0888E7FC, Word);
HOT75(0x088A0FD4u, func_088A0FD4, Word);
HOT75(0x088AB42Cu, func_088AB42C, Word);
HOT75(0x088AFABCu, func_088AFABC, Word);
HOT75(0x088AFB04u, func_088AFB04, Word);
HOT75(0x088B4E74u, func_088B4E74, Word);
HOT75(0x088E7624u, func_088E7624, Word);
HOT75(0x088E76C0u, func_088E76C0, Word);
HOT75(0x08929CA0u, func_08929CA0, Word);
HOT75(0x089B8874u, func_089B8874, Word);
HOT75(0x08A64D0Cu, func_08A64D0C, Word);
HOT75(0x08A64DF4u, func_08A64DF4, Word);
HOT75(0x08A652F4u, func_08A652F4, Word);
HOT75(0x08A655F0u, func_08A655F0, Word);
HOT75(0x08A656C4u, func_08A656C4, Word);
HOT75(0x08A659D0u, func_08A659D0, Word);
HOT75(0x08A65A98u, func_08A65A98, Word);
HOT75(0x08A65B60u, func_08A65B60, Word);
HOT75(0x08A65C28u, func_08A65C28, Word);
HOT75(0x08A65CF0u, func_08A65CF0, Word);
HOT75(0x08A65DB8u, func_08A65DB8, Word);
HOT75(0x08A65E80u, func_08A65E80, Word);
HOT75(0x08A66094u, func_08A66094, Word);
HOT75(0x08A6617Cu, func_08A6617C, Word);
HOT75(0x08A66270u, func_08A66270, Word);
HOT75(0x08A66344u, func_08A66344, Word);
HOT75(0x08A663F4u, func_08A663F4, Word);
HOT75(0x08A664BCu, func_08A664BC, Word);
HOT75(0x08A66794u, func_08A66794, Word);
HOT75(0x08A66844u, func_08A66844, Word);
HOT75(0x08A6690Cu, func_08A6690C, Word);
HOT75(0x08A67784u, func_08A67784, Word);
HOT75(0x08A67864u, func_08A67864, Word);
HOT75(0x08A6794Cu, func_08A6794C, Word);
HOT75(0x08A67A38u, func_08A67A38, Word);
HOT75(0x08A67B00u, func_08A67B00, Word);
HOT75(0x08A67BE8u, func_08A67BE8, Word);
HOT75(0x08A67E38u, func_08A67E38, Word);
HOT75(0x08A67F00u, func_08A67F00, Word);
HOT75(0x08A67FE8u, func_08A67FE8, Word);
HOT75(0x08A680A4u, func_08A680A4, Word);
HOT75(0x08A6818Cu, func_08A6818C, Word);
HOT75(0x08A68280u, func_08A68280, Word);
HOT75(0x08A68354u, func_08A68354, Word);
HOT75(0x08A68404u, func_08A68404, Word);
HOT75(0x08A684ECu, func_08A684EC, Word);
HOT75(0x08A685C0u, func_08A685C0, Word);
HOT75(0x08A686A0u, func_08A686A0, Word);
HOT75(0x08A68780u, func_08A68780, Word);
HOT75(0x08A68868u, func_08A68868, Word);
HOT75(0x08A6895Cu, func_08A6895C, Word);
HOT75(0x08A68A30u, func_08A68A30, Word);
HOT75(0x08A68AF8u, func_08A68AF8, Word);
HOT75(0x08A68BC0u, func_08A68BC0, Word);
HOT75(0x08A68CA8u, func_08A68CA8, Word);
HOT75(0x08AB8898u, func_08AB8898, Word);
HOT75(0x08ABF6B0u, func_08ABF6B0, Word);
HOT75(0x08AC2670u, func_08AC2670, Word);
HOT75(0x08AD409Cu, func_08AD409C, Word);
HOT75(0x08AD6C94u, func_08AD6C94, Word);
HOT75(0x08AD6E9Cu, func_08AD6E9C, Word);
HOT75(0x08AF20F8u, func_08AF20F8, Word);
HOT75(0x0888E80Cu, func_0888E80C, Word);
HOT75(0x088A0FE4u, func_088A0FE4, Word);
HOT75(0x088AB43Cu, func_088AB43C, Word);
HOT75(0x088AFACCu, func_088AFACC, Word);
HOT75(0x088B4E84u, func_088B4E84, Word);
HOT75(0x088F898Cu, func_088F898C, Word);
HOT75(0x089260A8u, func_089260A8, Word);
HOT75(0x0897D558u, func_0897D558, Word);
HOT75(0x08A5BB6Cu, func_08A5BB6C, Word);
HOT75(0x08A64D1Cu, func_08A64D1C, Word);
HOT75(0x08A64E04u, func_08A64E04, Word);
HOT75(0x08A65304u, func_08A65304, Word);
HOT75(0x08A65600u, func_08A65600, Word);
HOT75(0x08A656D4u, func_08A656D4, Word);
HOT75(0x08A659E0u, func_08A659E0, Word);
HOT75(0x08A65AA8u, func_08A65AA8, Word);
HOT75(0x08A65B70u, func_08A65B70, Word);
HOT75(0x08A65C38u, func_08A65C38, Word);
HOT75(0x08A65D00u, func_08A65D00, Word);
HOT75(0x08A65DC8u, func_08A65DC8, Word);
HOT75(0x08A65E90u, func_08A65E90, Word);
HOT75(0x08A660A4u, func_08A660A4, Word);
HOT75(0x08A6618Cu, func_08A6618C, Word);
HOT75(0x08A66280u, func_08A66280, Word);
HOT75(0x08A66354u, func_08A66354, Word);
HOT75(0x08A66404u, func_08A66404, Word);
HOT75(0x08A664CCu, func_08A664CC, Word);
HOT75(0x08A667A4u, func_08A667A4, Word);
HOT75(0x08A66854u, func_08A66854, Word);
HOT75(0x08A6691Cu, func_08A6691C, Word);
HOT75(0x08A67794u, func_08A67794, Word);
HOT75(0x08A67874u, func_08A67874, Word);
HOT75(0x08A6795Cu, func_08A6795C, Word);
HOT75(0x08A67A48u, func_08A67A48, Word);
HOT75(0x08A67B10u, func_08A67B10, Word);
HOT75(0x08A67BF8u, func_08A67BF8, Word);
HOT75(0x08A67E48u, func_08A67E48, Word);
HOT75(0x08A67F10u, func_08A67F10, Word);
HOT75(0x08A67FF8u, func_08A67FF8, Word);
HOT75(0x08A680B4u, func_08A680B4, Word);
HOT75(0x08A6819Cu, func_08A6819C, Word);
HOT75(0x08A68290u, func_08A68290, Word);
HOT75(0x08A68364u, func_08A68364, Word);
HOT75(0x08A68414u, func_08A68414, Word);
HOT75(0x08A684FCu, func_08A684FC, Word);
HOT75(0x08A685D0u, func_08A685D0, Word);
HOT75(0x08A686B0u, func_08A686B0, Word);
HOT75(0x08A68790u, func_08A68790, Word);
HOT75(0x08A68878u, func_08A68878, Word);
HOT75(0x08A6896Cu, func_08A6896C, Word);
HOT75(0x08A68A40u, func_08A68A40, Word);
HOT75(0x08A68B08u, func_08A68B08, Word);
HOT75(0x08A68BD0u, func_08A68BD0, Word);
HOT75(0x08A68CB8u, func_08A68CB8, Word);
HOT75(0x08AB94F4u, func_08AB94F4, Word);
HOT75(0x08AB9E40u, func_08AB9E40, Word);
HOT75(0x08ABB3A0u, func_08ABB3A0, Word);
HOT75(0x08ABBCE8u, func_08ABBCE8, Word);
HOT75(0x08ABC76Cu, func_08ABC76C, Word);
HOT75(0x08AD40ACu, func_08AD40AC, Word);
HOT75(0x08AD6CA4u, func_08AD6CA4, Word);
HOT75(0x08AD6EACu, func_08AD6EAC, Word);
HOT75(0x08AD7E08u, func_08AD7E08, Word);
HOT75(0x08AF485Cu, func_08AF485C, Word);
HOT75(0x08AF6444u, func_08AF6444, Word);
HOT75(0x08B08430u, func_08B08430, Word);
HOT75(0x08B0C1E8u, func_08B0C1E8, Word);
HOT75(0x08B0CEC4u, func_08B0CEC4, Word);
HOT75(0x08B1A76Cu, func_08B1A76C, Word);
HOT75(0x08B1A77Cu, func_08B1A77C, Word);
HOT75(0x08B1E0FCu, func_08B1E0FC, Word);
HOT75(0x08B1E12Cu, func_08B1E12C, Word);
HOT75(0x08B1FD84u, func_08B1FD84, Word);
HOT75(0x08B24D4Cu, func_08B24D4C, Word);
HOT75(0x08B27280u, func_08B27280, Word);
HOT75(0x08B2B0B8u, func_08B2B0B8, Word);
HOT75(0x08B362C8u, func_08B362C8, Word);
HOT75(0x08B5C290u, func_08B5C290, Word);
HOT75(0x08B625ACu, func_08B625AC, Word);
HOT75(0x08B64104u, func_08B64104, Word);
HOT75(0x08B8843Cu, func_08B8843C, Word);
HOT75(0x08B884DCu, func_08B884DC, Word);
HOT75(0x08B8887Cu, func_08B8887C, Word);
HOT75(0x08B88A28u, func_08B88A28, Word);
HOT75(0x08B88B34u, func_08B88B34, Word);
HOT75(0x08B88C28u, func_08B88C28, Word);
HOT75(0x08B88ED0u, func_08B88ED0, Word);
HOT75(0x08B891CCu, func_08B891CC, Word);
HOT75(0x08B896B4u, func_08B896B4, Word);
HOT75(0x08B89D10u, func_08B89D10, Word);
HOT75(0x08B89F50u, func_08B89F50, Word);
HOT75(0x08B8A2A0u, func_08B8A2A0, Word);
HOT75(0x08B8A3BCu, func_08B8A3BC, Word);
HOT75(0x08B8A5E0u, func_08B8A5E0, Word);
HOT75(0x08B8A9A0u, func_08B8A9A0, Word);
HOT75(0x08B8A9C0u, func_08B8A9C0, Word);
HOT75(0x08B8C304u, func_08B8C304, Word);
HOT75(0x08B8C3F0u, func_08B8C3F0, Word);
HOT75(0x08B8D368u, func_08B8D368, Word);
HOT75(0x08B8D558u, func_08B8D558, Word);
HOT75(0x08B8D9CCu, func_08B8D9CC, Word);
HOT75(0x08B8DAC0u, func_08B8DAC0, Word);
HOT75(0x08B8DAE0u, func_08B8DAE0, Word);
HOT75(0x08B8DBBCu, func_08B8DBBC, Word);
HOT75(0x08B8DBDCu, func_08B8DBDC, Word);
HOT75(0x08B8DCB8u, func_08B8DCB8, Word);
HOT75(0x08B8DCD8u, func_08B8DCD8, Word);
HOT75(0x08B8DDB4u, func_08B8DDB4, Word);
HOT75(0x08B8DDD4u, func_08B8DDD4, Word);
HOT75(0x08B8DEB0u, func_08B8DEB0, Word);
HOT75(0x08B8DED0u, func_08B8DED0, Word);
HOT75(0x08B8DFACu, func_08B8DFAC, Word);
HOT75(0x08B8E140u, func_08B8E140, Word);
HOT75(0x08B8E21Cu, func_08B8E21C, Word);
HOT75(0x08B8E23Cu, func_08B8E23C, Word);
HOT75(0x08B8E318u, func_08B8E318, Word);
HOT75(0x08B8E338u, func_08B8E338, Word);
HOT75(0x08B8E3A8u, func_08B8E3A8, Word);
HOT75(0x08B8E3C8u, func_08B8E3C8, Word);
HOT75(0x08B8E3E8u, func_08B8E3E8, Word);
HOT75(0x08B8E408u, func_08B8E408, Word);
HOT75(0x08B8E428u, func_08B8E428, Word);
HOT75(0x08B8E448u, func_08B8E448, Word);
HOT75(0x08B8E468u, func_08B8E468, Word);
HOT75(0x08B8E488u, func_08B8E488, Word);
HOT75(0x08B8E4B0u, func_08B8E4B0, Word);
HOT75(0x08B8E61Cu, func_08B8E61C, Word);
HOT75(0x08B8E63Cu, func_08B8E63C, Word);
HOT75(0x08B8EBA4u, func_08B8EBA4, Word);
HOT75(0x08B8EBC4u, func_08B8EBC4, Word);
HOT75(0x08B8EBE4u, func_08B8EBE4, Word);
HOT75(0x08B8EC04u, func_08B8EC04, Word);
HOT75(0x08B8EC24u, func_08B8EC24, Word);
HOT75(0x08B8EC44u, func_08B8EC44, Word);
HOT75(0x08B8EC64u, func_08B8EC64, Word);
HOT75(0x08B8EE9Cu, func_08B8EE9C, Word);
HOT75(0x08B93888u, func_08B93888, Word);
HOT75(0x08B938A8u, func_08B938A8, Word);
HOT75(0x08B938E0u, func_08B938E0, Word);
HOT75(0x08B93988u, func_08B93988, Word);
HOT75(0x08B95520u, func_08B95520, Word);
HOT75(0x08B9560Cu, func_08B9560C, Word);
HOT75(0x08B95640u, func_08B95640, Word);
HOT75(0x08B957B8u, func_08B957B8, Word);
HOT75(0x08B95A40u, func_08B95A40, Word);
HOT75(0x08B964CCu, func_08B964CC, Word);
HOT75(0x08B96564u, func_08B96564, Word);
HOT75(0x08B9677Cu, func_08B9677C, Word);
HOT75(0x08B9686Cu, func_08B9686C, Word);
HOT75(0x08B96E64u, func_08B96E64, Word);
HOT75(0x08B96F70u, func_08B96F70, Word);
HOT75(0x08B97344u, func_08B97344, Word);
HOT75(0x08B97458u, func_08B97458, Word);
HOT75(0x08B97800u, func_08B97800, Word);
HOT75(0x08B98F98u, func_08B98F98, Word);
HOT75(0x08B99208u, func_08B99208, Word);
HOT75(0x08B99228u, func_08B99228, Word);
HOT75(0x08B99248u, func_08B99248, Word);
HOT75(0x08B994B4u, func_08B994B4, Word);
HOT75(0x08B9A238u, func_08B9A238, Word);
HOT75(0x08B9A4A4u, func_08B9A4A4, Word);
HOT75(0x08B9A880u, func_08B9A880, Word);
HOT75(0x08B9A8A0u, func_08B9A8A0, Word);
HOT75(0x08B9A938u, func_08B9A938, Word);
HOT75(0x08B9ABB0u, func_08B9ABB0, Word);
HOT75(0x08B9ABD0u, func_08B9ABD0, Word);
HOT75(0x08B9AD28u, func_08B9AD28, Word);
HOT75(0x08B9AD48u, func_08B9AD48, Word);
HOT75(0x08B9AD68u, func_08B9AD68, Word);
HOT75(0x08B9AD88u, func_08B9AD88, Word);
HOT75(0x08B9CE9Cu, func_08B9CE9C, Word);
HOT75(0x08B9D070u, func_08B9D070, Word);
HOT75(0x08B9D29Cu, func_08B9D29C, Word);
HOT75(0x08B9D4C8u, func_08B9D4C8, Word);
HOT75(0x08B9D6F4u, func_08B9D6F4, Word);
HOT75(0x08B9D938u, func_08B9D938, Word);
HOT75(0x08B9DB64u, func_08B9DB64, Word);
HOT75(0x08B9DD90u, func_08B9DD90, Word);
HOT75(0x08B9E1E8u, func_08B9E1E8, Word);
HOT75(0x08B9E45Cu, func_08B9E45C, Word);
HOT75(0x08B9E688u, func_08B9E688, Word);
HOT75(0x08B9E8B4u, func_08B9E8B4, Word);
HOT75(0x08B9EA88u, func_08B9EA88, Word);
HOT75(0x08B9EF34u, func_08B9EF34, Word);
HOT75(0x08B9EFC8u, func_08B9EFC8, Word);
HOT75(0x08B9F074u, func_08B9F074, Word);
HOT75(0x08B9F118u, func_08B9F118, Word);
HOT75(0x08B9F1C4u, func_08B9F1C4, Word);
HOT75(0x08B9F28Cu, func_08B9F28C, Word);
HOT75(0x08B9F350u, func_08B9F350, Word);
HOT75(0x08B9F414u, func_08B9F414, Word);
HOT75(0x08B9F4A8u, func_08B9F4A8, Word);
HOT75(0x08B9F580u, func_08B9F580, Word);
HOT75(0x08B9F614u, func_08B9F614, Word);
HOT75(0x08B9F6A8u, func_08B9F6A8, Word);
HOT75(0x08B9F73Cu, func_08B9F73C, Word);
HOT75(0x08B9F76Cu, func_08B9F76C, Word);
HOT75(0x08B9F78Cu, func_08B9F78C, Word);
HOT75(0x08B9F79Cu, func_08B9F79C, Word);
HOT75(0x08B9F7BCu, func_08B9F7BC, Word);
HOT75(0x08B9F7ECu, func_08B9F7EC, Word);
HOT75(0x08B9F7FCu, func_08B9F7FC, Word);
HOT75(0x08B9F82Cu, func_08B9F82C, Word);
HOT75(0x08B9F83Cu, func_08B9F83C, Word);
HOT75(0x08B9F86Cu, func_08B9F86C, Word);
HOT75(0x08B9F87Cu, func_08B9F87C, Word);
HOT75(0x08B9F8ACu, func_08B9F8AC, Word);
HOT75(0x08B9F8BCu, func_08B9F8BC, Word);
HOT75(0x08B9F8ECu, func_08B9F8EC, Word);
HOT75(0x08B9F8FCu, func_08B9F8FC, Word);
HOT75(0x08B9F9ECu, func_08B9F9EC, Word);
HOT75(0x08B9FADCu, func_08B9FADC, Word);
HOT75(0x08B9FBCCu, func_08B9FBCC, Word);
HOT75(0x08B9FDE0u, func_08B9FDE0, Word);
HOT75(0x08B9FF4Cu, func_08B9FF4C, Word);
HOT75(0x08B9FFB0u, func_08B9FFB0, Word);
HOT75(0x08BA0014u, func_08BA0014, Word);
HOT75(0x08BA0078u, func_08BA0078, Word);
HOT75(0x08BA00DCu, func_08BA00DC, Word);
HOT75(0x08BA0374u, func_08BA0374, Word);
HOT75(0x08BA13C4u, func_08BA13C4, Word);
HOT75(0x08BA13E4u, func_08BA13E4, Word);
HOT75(0x08BA1404u, func_08BA1404, Word);
HOT75(0x08BA1424u, func_08BA1424, Word);
HOT75(0x08BA1434u, func_08BA1434, Word);
HOT75(0x08BA1524u, func_08BA1524, Word);
HOT75(0x08BA1614u, func_08BA1614, Word);
HOT75(0x08BA1840u, func_08BA1840, Word);
HOT75(0x08BA1870u, func_08BA1870, Word);
HOT75(0x08BA1890u, func_08BA1890, Word);
HOT75(0x08BA18B0u, func_08BA18B0, Word);
HOT75(0x08BA18D0u, func_08BA18D0, Word);
HOT75(0x08BA18F0u, func_08BA18F0, Word);
HOT75(0x08BA1900u, func_08BA1900, Word);
HOT75(0x08BA19F0u, func_08BA19F0, Word);
HOT75(0x08BA1A54u, func_08BA1A54, Word);
HOT75(0x08BA1B44u, func_08BA1B44, Word);
HOT75(0x08BA1CC0u, func_08BA1CC0, Word);
HOT75(0x08BA1CF0u, func_08BA1CF0, Word);
HOT75(0x08BA1D10u, func_08BA1D10, Word);
HOT75(0x08BA1D30u, func_08BA1D30, Word);
HOT75(0x08BA1D50u, func_08BA1D50, Word);
HOT75(0x08BA1D70u, func_08BA1D70, Word);
HOT75(0x08BA1D90u, func_08BA1D90, Word);
HOT75(0x08BA1DB0u, func_08BA1DB0, Word);
HOT75(0x08BA1DC0u, func_08BA1DC0, Word);
HOT75(0x08BA1EB0u, func_08BA1EB0, Word);
HOT75(0x08BA1FA0u, func_08BA1FA0, Word);
HOT75(0x08BA2090u, func_08BA2090, Word);
HOT75(0x08BA2180u, func_08BA2180, Word);
HOT75(0x08BA2270u, func_08BA2270, Word);
HOT75(0x08BA24CCu, func_08BA24CC, Word);
HOT75(0x08BA2B64u, func_08BA2B64, Word);
HOT75(0x08BA2B84u, func_08BA2B84, Word);
HOT75(0x08BA2BA4u, func_08BA2BA4, Word);
HOT75(0x08BA2BC4u, func_08BA2BC4, Word);
HOT75(0x08BA2BE4u, func_08BA2BE4, Word);
HOT75(0x08BA2C04u, func_08BA2C04, Word);
HOT75(0x08BA2C24u, func_08BA2C24, Word);
HOT75(0x08BA2C44u, func_08BA2C44, Word);
HOT75(0x08BA2C64u, func_08BA2C64, Word);
HOT75(0x08BA2C84u, func_08BA2C84, Word);
HOT75(0x08BA2CA4u, func_08BA2CA4, Word);
HOT75(0x08BA2CB4u, func_08BA2CB4, Word);
HOT75(0x08BA2DA4u, func_08BA2DA4, Word);
HOT75(0x08BA2E94u, func_08BA2E94, Word);
HOT75(0x08BA2F84u, func_08BA2F84, Word);
HOT75(0x08BA3074u, func_08BA3074, Word);
HOT75(0x08BA3164u, func_08BA3164, Word);
HOT75(0x08BA3268u, func_08BA3268, Word);
HOT75(0x08BA336Cu, func_08BA336C, Word);
HOT75(0x08BA3470u, func_08BA3470, Word);
HOT75(0x08BA3574u, func_08BA3574, Word);
HOT75(0x08BA3AB4u, func_08BA3AB4, Word);
HOT75(0x08BA42B0u, func_08BA42B0, Word);
HOT75(0x08BA4510u, func_08BA4510, Word);
HOT75(0x08BA456Cu, func_08BA456C, Word);
HOT75(0x08BA4648u, func_08BA4648, Word);
HOT75(0x08BA4668u, func_08BA4668, Word);
HOT75(0x08BA46A4u, func_08BA46A4, Word);
HOT75(0x08BA4798u, func_08BA4798, Word);
HOT75(0x08BA47C0u, func_08BA47C0, Word);
HOT75(0x08BA48E0u, func_08BA48E0, Word);
HOT75(0x08BA4A08u, func_08BA4A08, Word);
HOT75(0x08BA4A28u, func_08BA4A28, Word);
HOT75(0x08BA4A58u, func_08BA4A58, Word);
HOT75(0x08BA4CF8u, func_08BA4CF8, Word);
HOT75(0x08BA4D30u, func_08BA4D30, Word);
HOT75(0x08BA4DECu, func_08BA4DEC, Word);
HOT75(0x08BA4E1Cu, func_08BA4E1C, Word);
HOT75(0x08BA4E3Cu, func_08BA4E3C, Word);
HOT75(0x08BA4E5Cu, func_08BA4E5C, Word);
HOT75(0x08BA5134u, func_08BA5134, Word);
HOT75(0x08BA51A0u, func_08BA51A0, Word);
HOT75(0x08BA540Cu, func_08BA540C, Word);
HOT75(0x08BA5934u, func_08BA5934, Word);
HOT75(0x08BA73E4u, func_08BA73E4, Word);
HOT75(0x08BA7650u, func_08BA7650, Word);
HOT75(0x08BA7688u, func_08BA7688, Word);
HOT75(0x08BAA388u, func_08BAA388, Word);
HOT75(0x08BAA504u, func_08BAA504, Word);
HOT75(0x08BAA524u, func_08BAA524, Word);
HOT75(0x08BAAA28u, func_08BAAA28, Word);
HOT75(0x08BAAA48u, func_08BAAA48, Word);
HOT75(0x08BAB624u, func_08BAB624, Word);
HOT75(0x08BAB7C4u, func_08BAB7C4, Word);
HOT75(0x08BAB8B8u, func_08BAB8B8, Word);
HOT75(0x08BAB8D8u, func_08BAB8D8, Word);
HOT75(0x08BAB9CCu, func_08BAB9CC, Word);
HOT75(0x08BAB9ECu, func_08BAB9EC, Word);
HOT75(0x08BABAC8u, func_08BABAC8, Word);
HOT75(0x08BABAE8u, func_08BABAE8, Word);
HOT75(0x08BABB88u, func_08BABB88, Word);
HOT75(0x08BABBA8u, func_08BABBA8, Word);
HOT75(0x08BABC48u, func_08BABC48, Word);
HOT75(0x08BABD64u, func_08BABD64, Word);
HOT75(0x08BABE04u, func_08BABE04, Word);
HOT75(0x08BABE34u, func_08BABE34, Word);
HOT75(0x08BABED4u, func_08BABED4, Word);
HOT75(0x08BABF80u, func_08BABF80, Word);
HOT75(0x08BABFF8u, func_08BABFF8, Word);
HOT75(0x08BAC018u, func_08BAC018, Word);
HOT75(0x08BAC048u, func_08BAC048, Word);
HOT75(0x08BAC068u, func_08BAC068, Word);
HOT75(0x08BAC0A0u, func_08BAC0A0, Word);
HOT75(0x08BAC0B0u, func_08BAC0B0, Word);
HOT75(0x08BAC6F4u, func_08BAC6F4, Word);
HOT75(0x08BACAE8u, func_08BACAE8, Word);
HOT75(0x08BAD338u, func_08BAD338, Word);
HOT75(0x08BAD428u, func_08BAD428, Word);
HOT75(0x08BAD448u, func_08BAD448, Word);
HOT75(0x08BAD468u, func_08BAD468, Word);
HOT75(0x08BAD488u, func_08BAD488, Word);
HOT75(0x08BAD548u, func_08BAD548, Word);
HOT75(0x08BAD6BCu, func_08BAD6BC, Word);
HOT75(0x08BAD900u, func_08BAD900, Word);
HOT75(0x08BAD920u, func_08BAD920, Word);
HOT75(0x08BADC0Cu, func_08BADC0C, Word);
HOT75(0x08BADC1Cu, func_08BADC1C, Word);
HOT75(0x08BADC3Cu, func_08BADC3C, Word);
HOT75(0x08BADD2Cu, func_08BADD2C, Word);
HOT75(0x08BADD5Cu, func_08BADD5C, Word);
HOT75(0x08BADD94u, func_08BADD94, Word);
HOT75(0x08BADE4Cu, func_08BADE4C, Word);
HOT75(0x08BADE7Cu, func_08BADE7C, Word);
HOT75(0x08BADE9Cu, func_08BADE9C, Word);
HOT75(0x08BADFD8u, func_08BADFD8, Word);
HOT75(0x08BADFF8u, func_08BADFF8, Word);
HOT75(0x08BAE018u, func_08BAE018, Word);
HOT75(0x08BAE100u, func_08BAE100, Word);
HOT75(0x08BAE1C8u, func_08BAE1C8, Word);
HOT75(0x08BAE554u, func_08BAE554, Word);
HOT75(0x08BAE564u, func_08BAE564, Word);
HOT75(0x08BAE804u, func_08BAE804, Word);
HOT75(0x08BAE8C0u, func_08BAE8C0, Word);
HOT75(0x08BAEBACu, func_08BAEBAC, Word);
HOT75(0x08BAEC14u, func_08BAEC14, Word);
HOT75(0x08BAEC24u, func_08BAEC24, Word);
HOT75(0x08BB0AC0u, func_08BB0AC0, Word);
HOT75(0x08BB0AE0u, func_08BB0AE0, Word);
HOT75(0x08BB0B00u, func_08BB0B00, Word);
HOT75(0x08BB0B20u, func_08BB0B20, Word);
HOT75(0x08BB0B40u, func_08BB0B40, Word);
HOT75(0x08BB0B60u, func_08BB0B60, Word);
HOT75(0x08BB0B80u, func_08BB0B80, Word);
HOT75(0x08BB0BA0u, func_08BB0BA0, Word);
HOT75(0x08BB0BC0u, func_08BB0BC0, Word);
HOT75(0x08BB0C08u, func_08BB0C08, Word);
HOT75(0x08BB1710u, func_08BB1710, Word);
HOT75(0x08BB17ACu, func_08BB17AC, Word);
HOT75(0x08BB8080u, func_08BB8080, Word);
HOT75(0x08BB8158u, func_08BB8158, Word);
HOT75(0x08BB81F8u, func_08BB81F8, Word);
HOT75(0x08BB8228u, func_08BB8228, Word);
HOT75(0x08BB8270u, func_08BB8270, Word);
HOT75(0x08BB8354u, func_08BB8354, Word);
HOT75(0x08BB83D8u, func_08BB83D8, Word);
HOT75(0x08BB8468u, func_08BB8468, Word);
HOT75(0x08BB8490u, func_08BB8490, Word);
HOT75(0x08BB84B0u, func_08BB84B0, Word);
HOT75(0x08BB84D0u, func_08BB84D0, Word);
HOT75(0x08BB84E0u, func_08BB84E0, Word);
HOT75(0x08BB8580u, func_08BB8580, Word);
HOT75(0x08BB85A0u, func_08BB85A0, Word);
HOT75(0x08BB85C0u, func_08BB85C0, Word);
HOT75(0x08BB869Cu, func_08BB869C, Word);
HOT75(0x08BB86D4u, func_08BB86D4, Word);
HOT75(0x08BB8730u, func_08BB8730, Word);
HOT75(0x08BB8BC4u, func_08BB8BC4, Word);
HOT75(0x08BB8CDCu, func_08BB8CDC, Word);
HOT75(0x08BB8E8Cu, func_08BB8E8C, Word);
HOT75(0x08BB8EF4u, func_08BB8EF4, Word);
HOT75(0x08BB90F0u, func_08BB90F0, Word);
HOT75(0x08BB9110u, func_08BB9110, Word);
HOT75(0x08BB920Cu, func_08BB920C, Word);
HOT75(0x08BB9354u, func_08BB9354, Word);
HOT75(0x08BB95ECu, func_08BB95EC, Word);
HOT75(0x08BB960Cu, func_08BB960C, Word);
HOT75(0x08BB962Cu, func_08BB962C, Word);
HOT75(0x08BB9840u, func_08BB9840, Word);
HOT75(0x08BB9AE4u, func_08BB9AE4, Word);
HOT75(0x08BB9B90u, func_08BB9B90, Word);
HOT75(0x08BBA084u, func_08BBA084, Word);
HOT75(0x08BBA19Cu, func_08BBA19C, Word);
HOT75(0x08BBA1CCu, func_08BBA1CC, Word);
HOT75(0x08BBA2D0u, func_08BBA2D0, Word);
HOT75(0x08BBA338u, func_08BBA338, Word);
HOT75(0x08BBA368u, func_08BBA368, Word);
HOT75(0x08BBA400u, func_08BBA400, Word);
HOT75(0x08BBA420u, func_08BBA420, Word);
HOT75(0x08BBA460u, func_08BBA460, Word);
HOT75(0x08BBA498u, func_08BBA498, Word);
HOT75(0x08BBA518u, func_08BBA518, Word);
HOT75(0x08BBA5B0u, func_08BBA5B0, Word);
HOT75(0x08BBA5D0u, func_08BBA5D0, Word);
HOT75(0x08BBAFC8u, func_08BBAFC8, Word);
HOT75(0x08BBAFE8u, func_08BBAFE8, Word);
HOT75(0x08BBB6A8u, func_08BBB6A8, Word);
HOT75(0x08BBBCE8u, func_08BBBCE8, Word);
HOT75(0x08BBBE34u, func_08BBBE34, Word);
HOT75(0x08BBBF94u, func_08BBBF94, Word);
HOT75(0x08BBBFB4u, func_08BBBFB4, Word);
HOT75(0x08BBBFC4u, func_08BBBFC4, Word);
HOT75(0x08BBBFE4u, func_08BBBFE4, Word);
HOT75(0x08BBC004u, func_08BBC004, Word);
HOT75(0x08BBC024u, func_08BBC024, Word);
HOT75(0x08BBC06Cu, func_08BBC06C, Word);
HOT75(0x08BBD6E4u, func_08BBD6E4, Word);
HOT75(0x08BBD77Cu, func_08BBD77C, Word);
HOT75(0x08BC251Cu, func_08BC251C, Word);
HOT75(0x08BC253Cu, func_08BC253C, Word);
HOT75(0x08BC254Cu, func_08BC254C, Word);
HOT75(0x08BC256Cu, func_08BC256C, Word);
HOT75(0x08BC259Cu, func_08BC259C, Word);
HOT75(0x08BC25ACu, func_08BC25AC, Word);
HOT75(0x08BC25CCu, func_08BC25CC, Word);
HOT75(0x08BC25ECu, func_08BC25EC, Word);
HOT75(0x08BC260Cu, func_08BC260C, Word);
HOT75(0x08BC262Cu, func_08BC262C, Word);
HOT75(0x08BC2690u, func_08BC2690, Word);
HOT75(0x08BC2F84u, func_08BC2F84, Word);
HOT75(0x08BC2FA4u, func_08BC2FA4, Word);
HOT75(0x08BC2FC4u, func_08BC2FC4, Word);
HOT75(0x08BC2FE4u, func_08BC2FE4, Word);
HOT75(0x08BC2FF4u, func_08BC2FF4, Word);
HOT75(0x08BC3014u, func_08BC3014, Word);
HOT75(0x08BC3034u, func_08BC3034, Word);
HOT75(0x08BC3054u, func_08BC3054, Word);
HOT75(0x08BC3518u, func_08BC3518, Word);
HOT75(0x08BC35B4u, func_08BC35B4, Word);
HOT75(0x08BC3650u, func_08BC3650, Word);
HOT75(0x08BC36E4u, func_08BC36E4, Word);
HOT75(0x08BC3778u, func_08BC3778, Word);
HOT75(0x08BC380Cu, func_08BC380C, Word);
HOT75(0x08BC38A0u, func_08BC38A0, Word);
HOT75(0x08BC3934u, func_08BC3934, Word);
HOT75(0x08BC3CC8u, func_08BC3CC8, Word);
HOT75(0x08BC3D74u, func_08BC3D74, Word);
HOT75(0x08BC3E28u, func_08BC3E28, Word);
HOT75(0x08BC3EF8u, func_08BC3EF8, Word);
HOT75(0x08BC3FA4u, func_08BC3FA4, Word);
HOT75(0x08BC3FC4u, func_08BC3FC4, Word);
HOT75(0x08BC413Cu, func_08BC413C, Word);
HOT75(0x08BC42B4u, func_08BC42B4, Word);
HOT75(0x08BC442Cu, func_08BC442C, Word);
HOT75(0x08BC45A4u, func_08BC45A4, Word);
HOT75(0x08BC471Cu, func_08BC471C, Word);
HOT75(0x08BC4894u, func_08BC4894, Word);
HOT75(0x08BC4A0Cu, func_08BC4A0C, Word);
HOT75(0x08BC4B84u, func_08BC4B84, Word);
HOT75(0x08BC4D0Cu, func_08BC4D0C, Word);
HOT75(0x08BC4E94u, func_08BC4E94, Word);
HOT75(0x08BC5010u, func_08BC5010, Word);
HOT75(0x08BC508Cu, func_08BC508C, Word);
HOT75(0x08BC591Cu, func_08BC591C, Word);
HOT75(0x08BC5D88u, func_08BC5D88, Word);
HOT75(0x08BC5FF8u, func_08BC5FF8, Word);
HOT75(0x08BC7724u, func_08BC7724, Word);
HOT75(0x08BC9ED8u, func_08BC9ED8, Word);
HOT75(0x08BC9EF8u, func_08BC9EF8, Word);
HOT75(0x08BCB3C8u, func_08BCB3C8, Word);
HOT75(0x08BCB3E8u, func_08BCB3E8, Word);
HOT75(0x08BCB408u, func_08BCB408, Word);
HOT75(0x08BCB428u, func_08BCB428, Word);
HOT75(0x08BCB448u, func_08BCB448, Word);
HOT75(0x08BCB468u, func_08BCB468, Word);
HOT75(0x08BCB488u, func_08BCB488, Word);
HOT75(0x08BCB4A8u, func_08BCB4A8, Word);
HOT75(0x08BCB4C8u, func_08BCB4C8, Word);
HOT75(0x08BCB4E8u, func_08BCB4E8, Word);
HOT75(0x08BCB4F8u, func_08BCB4F8, Word);
HOT75(0x08BCB5E8u, func_08BCB5E8, Word);
HOT75(0x08BCB6D8u, func_08BCB6D8, Word);
HOT75(0x08BCB7C8u, func_08BCB7C8, Word);
HOT75(0x08BCB8B8u, func_08BCB8B8, Word);
HOT75(0x08BCB9A8u, func_08BCB9A8, Word);
HOT75(0x08BCBA98u, func_08BCBA98, Word);
HOT75(0x08BCBB88u, func_08BCBB88, Word);
HOT75(0x08BCBC78u, func_08BCBC78, Word);
HOT75(0x08BCBEE8u, func_08BCBEE8, Word);
HOT75(0x08BCBF18u, func_08BCBF18, Word);
HOT75(0x08BCBF38u, func_08BCBF38, Word);
HOT75(0x08BCBF58u, func_08BCBF58, Word);
HOT75(0x08BCBF78u, func_08BCBF78, Word);
HOT75(0x08BCBF98u, func_08BCBF98, Word);
HOT75(0x08BCBFB8u, func_08BCBFB8, Word);
HOT75(0x08BCBFD8u, func_08BCBFD8, Word);
HOT75(0x08BCBFF8u, func_08BCBFF8, Word);
HOT75(0x08BCC018u, func_08BCC018, Word);
HOT75(0x08BCC038u, func_08BCC038, Word);
HOT75(0x08BCC058u, func_08BCC058, Word);
HOT75(0x08BCC068u, func_08BCC068, Word);
HOT75(0x08BCC158u, func_08BCC158, Word);
HOT75(0x08BCC248u, func_08BCC248, Word);
HOT75(0x08BCC338u, func_08BCC338, Word);
HOT75(0x08BCC428u, func_08BCC428, Word);
HOT75(0x08BCC518u, func_08BCC518, Word);
HOT75(0x08BCC608u, func_08BCC608, Word);
HOT75(0x08BCC6F8u, func_08BCC6F8, Word);
HOT75(0x08BCC7E8u, func_08BCC7E8, Word);
HOT75(0x08BCC8D8u, func_08BCC8D8, Word);
HOT75(0x08BCCDC4u, func_08BCCDC4, Word);
HOT75(0x08BCF700u, func_08BCF700, Word);
HOT75(0x08BCF84Cu, func_08BCF84C, Word);
HOT75(0x08BD2BC8u, func_08BD2BC8, Word);
HOT75(0x08BD5374u, func_08BD5374, Word);
HOT75(0x08BDA3CCu, func_08BDA3CC, Word);
HOT75(0x08BDA9A8u, func_08BDA9A8, Word);
HOT75(0x08BDAE6Cu, func_08BDAE6C, Word);
HOT75(0x08BDAE8Cu, func_08BDAE8C, Word);
HOT75(0x08BDB280u, func_08BDB280, Word);
HOT75(0x08BDB2A0u, func_08BDB2A0, Word);
HOT75(0x08BDB31Cu, func_08BDB31C, Word);
HOT75(0x08BDB3A0u, func_08BDB3A0, Word);
HOT75(0x08BDB424u, func_08BDB424, Word);
HOT75(0x08BDB444u, func_08BDB444, Word);
HOT75(0x08BDB464u, func_08BDB464, Word);
HOT75(0x08BDBD10u, func_08BDBD10, Word);
HOT75(0x08BDBDECu, func_08BDBDEC, Word);
HOT75(0x08BDBE0Cu, func_08BDBE0C, Word);
HOT75(0x08BDBEA4u, func_08BDBEA4, Word);
HOT75(0x08BDBF48u, func_08BDBF48, Word);
HOT75(0x08BDC854u, func_08BDC854, Word);
HOT75(0x08BDC8B8u, func_08BDC8B8, Word);
HOT75(0x08BDC9B4u, func_08BDC9B4, Word);
HOT75(0x08BDC9D4u, func_08BDC9D4, Word);
HOT75(0x08BDCB38u, func_08BDCB38, Word);
HOT75(0x08BDCB84u, func_08BDCB84, Word);
HOT75(0x08BDCBB4u, func_08BDCBB4, Word);
HOT75(0x08BDD660u, func_08BDD660, Word);
HOT75(0x08BDD690u, func_08BDD690, Word);
HOT75(0x08BDD6B0u, func_08BDD6B0, Word);
HOT75(0x08BDD6D0u, func_08BDD6D0, Word);
HOT75(0x08BDD6F0u, func_08BDD6F0, Word);
HOT75(0x08BDD748u, func_08BDD748, Word);
HOT75(0x08BDFEB4u, func_08BDFEB4, Word);
HOT75(0x08BDFF90u, func_08BDFF90, Word);
HOT75(0x08BDFFB0u, func_08BDFFB0, Word);
HOT75(0x08BEDCA8u, func_08BEDCA8, Word);
HOT75(0x08BEDCD0u, func_08BEDCD0, Word);
HOT75(0x08BEE05Cu, func_08BEE05C, Word);
HOT75(0x08BEE07Cu, func_08BEE07C, Word);
HOT75(0x08BF599Cu, func_08BF599C, Word);
HOT75(0x08BF5CD0u, func_08BF5CD0, Word);
HOT75(0x08BF8A10u, func_08BF8A10, Word);
HOT75(0x08BFABF4u, func_08BFABF4, Word);
HOT75(0x08BFAC14u, func_08BFAC14, Word);
HOT75(0x08BFAC34u, func_08BFAC34, Word);
HOT75(0x08C02A00u, func_08C02A00, Word);
HOT75(0x08C098ACu, func_08C098AC, Word);
HOT75(0x08C19080u, func_08C19080, Word);
HOT75(0x08C1915Cu, func_08C1915C, Word);
HOT75(0x08C1917Cu, func_08C1917C, Word);
HOT75(0x08C1922Cu, func_08C1922C, Word);
HOT75(0x08C1924Cu, func_08C1924C, Word);
HOT75(0x08C19328u, func_08C19328, Word);
HOT75(0x08C19420u, func_08C19420, Word);
HOT75(0x08C1982Cu, func_08C1982C, Word);
HOT75(0x08C1A88Cu, func_08C1A88C, Word);
HOT75(0x08C1A968u, func_08C1A968, Word);
HOT75(0x08C1B374u, func_08C1B374, Word);
HOT75(0x08C1B414u, func_08C1B414, Word);
HOT75(0x08C1B54Cu, func_08C1B54C, Word);
HOT75(0x08C1B6B0u, func_08C1B6B0, Word);
HOT75(0x08C1B78Cu, func_08C1B78C, Word);
HOT75(0x08C1E3B8u, func_08C1E3B8, Word);
HOT75(0x08C1E3E8u, func_08C1E3E8, Word);
HOT75(0x08C1F600u, func_08C1F600, Word);
HOT75(0x08C2148Cu, func_08C2148C, Word);
HOT75(0x08C21974u, func_08C21974, Word);
HOT75(0x08C2199Cu, func_08C2199C, Word);
HOT75(0x08C2DED4u, func_08C2DED4, Word);
HOT75(0x08C312A4u, func_08C312A4, Word);
HOT75(0x08C33FE8u, func_08C33FE8, Word);
HOT75(0x08C34008u, func_08C34008, Word);
HOT75(0x08C34028u, func_08C34028, Word);
HOT75(0x08C34048u, func_08C34048, Word);
HOT75(0x08C34068u, func_08C34068, Word);
HOT75(0x08C34088u, func_08C34088, Word);
HOT75(0x08C340A8u, func_08C340A8, Word);
HOT75(0x08C340C8u, func_08C340C8, Word);
HOT75(0x08C340E8u, func_08C340E8, Word);
HOT75(0x08C34108u, func_08C34108, Word);
HOT75(0x08C34128u, func_08C34128, Word);
HOT75(0x08C34148u, func_08C34148, Word);
HOT75(0x08C34168u, func_08C34168, Word);
HOT75(0x08C34188u, func_08C34188, Word);
HOT75(0x08C341A8u, func_08C341A8, Word);
HOT75(0x08C341C8u, func_08C341C8, Word);
HOT75(0x08C341E8u, func_08C341E8, Word);
HOT75(0x08C34208u, func_08C34208, Word);
HOT75(0x08C34228u, func_08C34228, Word);
HOT75(0x08C3C55Cu, func_08C3C55C, Word);
HOT75(0x08C3C7D0u, func_08C3C7D0, Word);
HOT75(0x08C3CA9Cu, func_08C3CA9C, Word);
HOT75(0x08C3CABCu, func_08C3CABC, Word);
HOT75(0x08C3CADCu, func_08C3CADC, Word);
HOT75(0x08C3CB0Cu, func_08C3CB0C, Word);
HOT75(0x08C3CC00u, func_08C3CC00, Word);
HOT75(0x08C3CC20u, func_08C3CC20, Word);
HOT75(0x08C3D4D8u, func_08C3D4D8, Word);
HOT75(0x08C3D588u, func_08C3D588, Word);
HOT75(0x08C3D608u, func_08C3D608, Word);
HOT75(0x08C3D7C0u, func_08C3D7C0, Word);
HOT75(0x08C3D858u, func_08C3D858, Word);
HOT75(0x08C3D910u, func_08C3D910, Word);
HOT75(0x08C3D930u, func_08C3D930, Word);
HOT75(0x08C3DA60u, func_08C3DA60, Word);
HOT75(0x08C3DA80u, func_08C3DA80, Word);
HOT75(0x08C3DAF4u, func_08C3DAF4, Word);
HOT75(0x08C3DEACu, func_08C3DEAC, Word);
HOT75(0x08C3DF1Cu, func_08C3DF1C, Word);
HOT75(0x08C3E06Cu, func_08C3E06C, Word);
HOT75(0x08C3E108u, func_08C3E108, Word);
HOT75(0x08C3F080u, func_08C3F080, Word);
HOT75(0x08C3F1E0u, func_08C3F1E0, Word);
HOT75(0x08C3F39Cu, func_08C3F39C, Word);
HOT75(0x08C3F3BCu, func_08C3F3BC, Word);
HOT75(0x08C3F3DCu, func_08C3F3DC, Word);
HOT75(0x08C3F3ECu, func_08C3F3EC, Word);
HOT75(0x08C3F4F4u, func_08C3F4F4, Word);
HOT75(0x08C3F514u, func_08C3F514, Word);
HOT75(0x08C3F804u, func_08C3F804, Word);
HOT75(0x08C3F824u, func_08C3F824, Word);
HOT75(0x08C3F8CCu, func_08C3F8CC, Word);
HOT75(0x08C446F0u, func_08C446F0, Word);
HOT75(0x08C498E4u, func_08C498E4, Word);
HOT75(0x08C4A9ECu, func_08C4A9EC, Word);
HOT75(0x08C4C5C8u, func_08C4C5C8, Word);
HOT75(0x08C4C7C0u, func_08C4C7C0, Word);
HOT75(0x08C4D0B0u, func_08C4D0B0, Word);
HOT75(0x08C4D14Cu, func_08C4D14C, Word);
HOT75(0x08C4D16Cu, func_08C4D16C, Word);
HOT75(0x08C4E854u, func_08C4E854, Word);
HOT75(0x08C4F028u, func_08C4F028, Word);
HOT75(0x08C4F46Cu, func_08C4F46C, Word);
HOT75(0x08C4F968u, func_08C4F968, Word);
HOT75(0x08C4F988u, func_08C4F988, Word);
HOT75(0x08C4FA04u, func_08C4FA04, Word);
HOT75(0x08C4FA4Cu, func_08C4FA4C, Word);
HOT75(0x08C4FA6Cu, func_08C4FA6C, Word);
HOT75(0x08C4FAB4u, func_08C4FAB4, Word);
HOT75(0x08C50524u, func_08C50524, Word);
HOT75(0x08C53CA4u, func_08C53CA4, Word);
HOT75(0x08865EE4u, func_08865EE4, Word);
HOT75(0x08925AE4u, func_08925AE4, Word);
HOT75(0x08925B48u, func_08925B48, Word);
HOT75(0x08925FF8u, func_08925FF8, Word);
HOT75(0x08929CB0u, func_08929CB0, Word);
HOT75(0x08929D88u, func_08929D88, Word);
HOT75(0x08929DD0u, func_08929DD0, Word);
HOT75(0x08929DE0u, func_08929DE0, Word);
HOT75(0x08929DF0u, func_08929DF0, Word);
HOT75(0x08AB8888u, func_08AB8888, Word);
HOT75(0x08AB94E4u, func_08AB94E4, Word);
HOT75(0x08AB9E30u, func_08AB9E30, Word);
HOT75(0x08ABB390u, func_08ABB390, Word);
HOT75(0x08ABBCD8u, func_08ABBCD8, Word);
HOT75(0x08ABC75Cu, func_08ABC75C, Word);
HOT75(0x08ABF6C0u, func_08ABF6C0, Word);
HOT75(0x08AC2680u, func_08AC2680, Word);
HOT75(0x08AD7DF8u, func_08AD7DF8, Word);
HOT75(0x08AF6434u, func_08AF6434, Word);
HOT75(0x08B08420u, func_08B08420, Word);
HOT75(0x08B0C1D8u, func_08B0C1D8, Word);
HOT75(0x08B0CEB4u, func_08B0CEB4, Word);
HOT75(0x08B1E0ECu, func_08B1E0EC, Word);
HOT75(0x08B1E11Cu, func_08B1E11C, Word);
HOT75(0x08B21928u, func_08B21928, Word);
HOT75(0x08B219C0u, func_08B219C0, Word);
HOT75(0x08B219D0u, func_08B219D0, Word);
HOT75(0x08B24D3Cu, func_08B24D3C, Word);
HOT75(0x08B27270u, func_08B27270, Word);
// HOT75(0x08B2B0A8u, func_08B2B0A8, Word);  // compared equal, but the synthetic sabotage went undetected: not verified
// HOT75(0x08B5C280u, func_08B5C280, Word);  // compared equal, but the synthetic sabotage went undetected: not verified
// HOT75(0x08B6258Cu, func_08B6258C, Word);  // compared equal, but the synthetic sabotage went undetected: not verified
HOT75(0x08B640F4u, func_08B640F4, Word);
// HOT75(0x08B89CF0u, func_08B89CF0, Word);  // compared equal, but the synthetic sabotage went undetected: not verified
HOT75(0x08C1B490u, func_08C1B490, Word);
HOT75(0x088F897Cu, func_088F897C, Word);
HOT75(0x08B1FD74u, func_08B1FD74, Word);
HOT75(0x08932A38u, func_08932A38, Word);
HOT75(0x08932A74u, func_08932A74, Word);
HOT75(0x08932AB0u, func_08932AB0, Word);
HOT75(0x0881ECECu, func_0881ECEC, Word);
HOT75(0x0881ED80u, func_0881ED80, Word);
HOT75(0x08B52DDCu, func_08B52DDC, Word);
HOT75(0x08B581F4u, func_08B581F4, Word);
HOT75(0x08B5378Cu, func_08B5378C, Word);
HOT75(0x08B5379Cu, func_08B5379C, Word);
HOT75(0x0886A858u, func_0886A858, Word);
HOT75(0x0887D080u, func_0887D080, Word);
HOT75(0x0887D094u, func_0887D094, Word);
HOT75(0x08ABDE8Cu, func_08ABDE8C, Word);
HOT75(0x08B1D020u, func_08B1D020, Word);
HOT75(0x08C72BE4u, func_08C72BE4, Word);
HOT75(0x0886A86Cu, func_0886A86C, Word);
HOT75(0x08ABD240u, func_08ABD240, Word);
HOT75(0x08ABDEA0u, func_08ABDEA0, Word);
HOT75(0x08B08340u, func_08B08340, Word);
HOT75(0x08B08354u, func_08B08354, Word);
HOT75(0x08B1D034u, func_08B1D034, Word);
HOT75(0x08C1D204u, func_08C1D204, Word);
HOT75(0x08C6FE54u, func_08C6FE54, Word);
HOT75(0x08C72BF8u, func_08C72BF8, Word);
HOT75(0x08B52B48u, func_08B52B48, Word);
HOT75(0x08BE4084u, func_08BE4084, Word);
HOT75(0x08A37010u, func_08A37010, Word);
HOT75(0x08A1BFD0u, func_08A1BFD0, Word);
HOT75(0x08A04254u, func_08A04254, Word);
HOT75(0x08A1CA40u, func_08A1CA40, Word);
// Written but not registered: none of the compared cases of the five fast routes (compared 0, nested in 0) reached these; they run as the recompiled originals.
// HOT75(0x089C4558u, func_089C4558, Word);
// HOT75(0x08ACE760u, func_08ACE760, Word);
// HOT75(0x08AD0974u, func_08AD0974, Word);
// HOT75(0x08B2E2B8u, func_08B2E2B8, Word);
// HOT75(0x08B2EFF0u, func_08B2EFF0, Word);
// HOT75(0x089F0AF4u, func_089F0AF4, Word);
// HOT75(0x088A5E54u, func_088A5E54, Word);
HOT75(0x08A4D2F8u, func_08A4D2F8, Word);
// HOT75(0x08ACAFCCu, func_08ACAFCC, Word);
// HOT75(0x08ACAFDCu, func_08ACAFDC, Word);
// HOT75(0x0881AF28u, func_0881AF28, Word);
// HOT75(0x08A4D2D4u, func_08A4D2D4, Word);  // batch 104: still not comparable (it chains five sceFont imports: Open, GetFontInfo, Close, GetCharInfo, then 0xCA1E6945; only the constant 0x02D7F94B one was unlocked)
// HOT75(0x08AC3308u, func_08AC3308, Word);
// HOT75(0x089B45ECu, func_089B45EC, Word);
// HOT75(0x08A5176Cu, func_08A5176C, Word);
// HOT75(0x08B1B99Cu, func_08B1B99C, Word);
// HOT75(0x08A1B720u, func_08A1B720, Word);
// HOT75(0x08A1B848u, func_08A1B848, Word);
// HOT75(0x089C11D0u, func_089C11D0, Word);
// HOT75(0x08A14FF0u, func_08A14FF0, Word);
// HOT75(0x08A12E38u, func_08A12E38, Word);
// func_08B77BF4 is compared but the tool's contract audit flags it: three original callers read v1 after the call and the ReturnKind leaves v1 uncompared.
// HOT75(0x08B77BF4u, func_08B77BF4, Word);
HOT75(0x08838E28u, func_08838E28, Word);
HOT75(0x08838E68u, func_08838E68, Word);
HOT75(0x0885E170u, func_0885E170, Word);
HOT75(0x088750C8u, func_088750C8, Word);
// HOT75(0x088750E4u, func_088750E4, Word);  // no comparable synthetic case yet
HOT75(0x08891798u, func_08891798, Word);
HOT75(0x08891838u, func_08891838, Word);
// HOT75(0x08892084u, func_08892084, Word);  // no comparable synthetic case yet
HOT75(0x088CE8F0u, func_088CE8F0, Word);
HOT75(0x088E4B48u, func_088E4B48, Word);
HOT75(0x08A4CDD8u, func_08A4CDD8, Word);
HOT75(0x08A85658u, func_08A85658, Word);
HOT75(0x08AC3324u, func_08AC3324, Word);
HOT75(0x08AC4050u, func_08AC4050, Word);
HOT75(0x08AC416Cu, func_08AC416C, Word);
// HOT75(0x08ACBBF4u, func_08ACBBF4, Word);  // no comparable synthetic case yet
// HOT75(0x08ACC624u, func_08ACC624, Word);  // no comparable synthetic case yet
HOT75(0x08B166DCu, func_08B166DC, Word);
// HOT75(0x0882F370u, func_0882F370, Word);  // no comparable synthetic case yet
// HOT75(0x0882F52Cu, func_0882F52C, Word);  // no comparable synthetic case yet
// HOT75(0x0882F674u, func_0882F674, Word);  // no comparable synthetic case yet
// HOT75(0x0882FCF4u, func_0882FCF4, Word);  // no comparable synthetic case yet
// HOT75(0x0882FD88u, func_0882FD88, Word);  // no comparable synthetic case yet
// HOT75(0x08833AFCu, func_08833AFC, Word);  // no comparable synthetic case yet
// HOT75(0x08839204u, func_08839204, Word);  // no comparable synthetic case yet
// HOT75(0x08839298u, func_08839298, Word);  // no comparable synthetic case yet
// HOT75(0x08839440u, func_08839440, Word);  // no comparable synthetic case yet
// HOT75(0x088394D4u, func_088394D4, Word);  // no comparable synthetic case yet
// HOT75(0x08839568u, func_08839568, Word);  // no comparable synthetic case yet
// HOT75(0x088395FCu, func_088395FC, Word);  // no comparable synthetic case yet
// HOT75(0x088398D4u, func_088398D4, Word);  // no comparable synthetic case yet
// HOT75(0x08841C70u, func_08841C70, Word);  // no comparable synthetic case yet
// HOT75(0x088421FCu, func_088421FC, Word);  // no comparable synthetic case yet
// HOT75(0x08842290u, func_08842290, Word);  // no comparable synthetic case yet
// HOT75(0x08842324u, func_08842324, Word);  // no comparable synthetic case yet
// HOT75(0x08844C88u, func_08844C88, Word);  // no comparable synthetic case yet
// HOT75(0x0884DD14u, func_0884DD14, Word);  // no comparable synthetic case yet
// HOT75(0x088556D8u, func_088556D8, Word);  // no comparable synthetic case yet
// HOT75(0x088564B0u, func_088564B0, Word);  // no comparable synthetic case yet
// HOT75(0x08856544u, func_08856544, Word);  // no comparable synthetic case yet
// HOT75(0x088574F0u, func_088574F0, Word);  // no comparable synthetic case yet
// HOT75(0x08857704u, func_08857704, Word);  // no comparable synthetic case yet
// HOT75(0x08A1B7B4u, func_08A1B7B4, Word);  // no comparable synthetic case yet
// HOT75(0x08A1B8DCu, func_08A1B8DC, Word);  // no comparable synthetic case yet
// HOT75(0x08A1B970u, func_08A1B970, Word);  // no comparable synthetic case yet
// HOT75(0x08A1BA04u, func_08A1BA04, Word);  // no comparable synthetic case yet
// HOT75(0x08A1BC30u, func_08A1BC30, Word);  // no comparable synthetic case yet
// HOT75(0x08A1C408u, func_08A1C408, Word);  // no comparable synthetic case yet
