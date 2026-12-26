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


// thunk rows
void func_089C4558(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { thunk(rt, ctx, 0x08B599E0u); }
void func_08ACE760(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { thunk(rt, ctx, 0x08ACE6E0u); }
void func_08AD0974(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { thunk(rt, ctx, 0x08B2E98Cu); }
void func_08B2E2B8(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { thunk(rt, ctx, 0x08C7A988u); }
void func_08B77BF4(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { tail_a1_zero(rt, ctx, 0x08B7DC1Cu); }

// tail_a0_one rows
void func_08B2EFF0(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { tail_a0_one(rt, ctx, 0x08B599E0u); }

void func_088A3710(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { forward_add(rt, ctx, 0x088A5E5Cu, 8u); }
void func_08BBFF7C(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { forward_add(rt, ctx, 0x08BBFE68u, 152u); }
void func_089F0AF4(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { forward_add(rt, ctx, 0x08B0B8CCu, 12u); }
// forward_load rows
void func_088A5E54(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { forward_load(rt, ctx, 0x088A5D50u, 0x00000000u); }
void func_08ACAFCC(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { forward_load(rt, ctx, 0x08ACA4F4u, 0x00000000u); }
void func_08ACAFDC(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { forward_load(rt, ctx, 0x08ACAC58u, 0x00000000u); }

// nothing rows
void func_08B34DB0(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { nothing(rt, ctx); }

// constant rows
void func_0881AF28(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { constant(rt, ctx, 30u); }

void func_08A4D2D4(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { load_then_call(rt, ctx, 0x08A50758u, 0x00000078u); }
void func_08AC3308(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { load_then_call(rt, ctx, 0x08AC31B4u, 0x00000000u); }

void func_08B2B0A8(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { store_vtable_return(rt, ctx, 0x08CDA6C0u); }
void func_08B5C280(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { store_vtable_return(rt, ctx, 0x08CDAE78u); }
void func_08B6258C(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { store_vtable_return(rt, ctx, 0x08CDBF58u); }
void func_08B89CF0(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { store_vtable_return(rt, ctx, 0x08CBE300u); }
// two_step rows
void func_089B45EC(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { two_step(rt, ctx, 0x089BA59Cu, 0x089B44E4u); }
void func_08A5176C(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { two_step(rt, ctx, 0x08B2E924u, 0x08A5159Cu); }
void func_08B1B99C(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { two_step(rt, ctx, 0x08B2E224u, 0x08B2E28Cu); }

void func_08A1B720(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { holder_core_getter(rt, ctx, 0x08A1B570u, 0x08CAA104u, 0x08A1B3CCu, 0x08A1B388u, 0x08A85B1Cu); }
void func_08A1B848(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { holder_core_getter(rt, ctx, 0x08A1B570u, 0x08CAA104u, 0x08A1B3CCu, 0x08A1B398u, 0x08A85B1Cu); }

// holder_use rows
void func_089C11D0(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { holder_use(rt, ctx, 0x089BEE4Cu, 0x08CA5EB4u, 0x089C10C8u); }
void func_08A14FF0(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { holder_use(rt, ctx, 0x08A14610u, 0x08CA9A6Cu, 0x08A14D94u); }
// make rows
void func_08A12E38(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { make_instance(rt, ctx, 1984u, 0x08A12C54u, 0x089C15F4u); }
} // namespace
void func_088750E4(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { load_then_call(rt, ctx, 0x08875CD0u, 0x00000000u); }
void func_08892084(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { load_then_call(rt, ctx, 0x08891F04u, 0x00000000u); }
void func_08ACBBF4(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { load_then_call(rt, ctx, 0x08ACBBA8u, 0x00000000u); }
void func_08ACC624(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { load_then_call(rt, ctx, 0x08ACC5DCu, 0x00000000u); }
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
// Batch 141 (2026-10-25): the rest of this family, which no route reaches — verified by synthetic cases.
// HOT75(0x088A3710u, func_088A3710, Word);  // no comparable synthetic case yet
// HOT75(0x08BBFF7Cu, func_08BBFF7C, Word);  // no comparable synthetic case yet
HOT75(0x08B34DB0u, func_08B34DB0, Word);
// Batch 141 (2026-10-25): the rest of this family, which no route reaches — verified by synthetic cases.
// HOT75(0x08B2B0A8u, func_08B2B0A8, Word);  // compared equal, but the synthetic sabotage went undetected: not verified
// HOT75(0x08B5C280u, func_08B5C280, Word);  // compared equal, but the synthetic sabotage went undetected: not verified
// HOT75(0x08B6258Cu, func_08B6258C, Word);  // compared equal, but the synthetic sabotage went undetected: not verified
// HOT75(0x08B89CF0u, func_08B89CF0, Word);  // compared equal, but the synthetic sabotage went undetected: not verified
// Written but not registered: none of the compared cases of the five fast routes (compared 0, nested in 0) reached these; they run as the recompiled originals.
// HOT75(0x089C4558u, func_089C4558, Word);
// HOT75(0x08ACE760u, func_08ACE760, Word);
// HOT75(0x08AD0974u, func_08AD0974, Word);
// HOT75(0x08B2E2B8u, func_08B2E2B8, Word);
// HOT75(0x08B2EFF0u, func_08B2EFF0, Word);
// HOT75(0x089F0AF4u, func_089F0AF4, Word);
// HOT75(0x088A5E54u, func_088A5E54, Word);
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
// HOT75(0x088750E4u, func_088750E4, Word);  // no comparable synthetic case yet
// HOT75(0x08892084u, func_08892084, Word);  // no comparable synthetic case yet
// HOT75(0x08ACBBF4u, func_08ACBBF4, Word);  // no comparable synthetic case yet
// HOT75(0x08ACC624u, func_08ACC624, Word);  // no comparable synthetic case yet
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
