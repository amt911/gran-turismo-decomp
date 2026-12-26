// Hot batch 76: picked by reach, not by shape. The call probe is the one of batches 70-75 (every function of up to 70 instructions not yet decompiled,
// run on the five routes with --decomp off; batches 74 and 75 excluded with --exclude-ref), but instead of taking the families a template already
// covers, the reached functions were ordered by calls and by decompiled callers, and each one was read by hand against the asm (Ghidra / rabbitizer
// output and the generated code were reading aids only). Their classes aren't known yet, so they keep their addresses as names.
//
// Read one by one:
//  - display-list writers over the state at 0x08D6CE00 (write pointer +0x5C, flags +0x6C): func_08B54694, func_08B55AAC, func_08B58C9C, func_08B55AF8
//    and func_08B57780;
//  - float helpers: func_08B4AD64 (a pair through func_08B4AD10), func_08B57D6C / func_08B52E00 (a float handed to the VFPU loader func_08B57E40),
//    func_08B67C24 (func_08B66524 / func_08B662C4 of an angle), func_08B49F3C (pi/2 minus func_08B49D98), func_08B4BA68, func_08AF432C and its caller
//    func_08872484;
//  - func_08B71EC8 and func_08B70F28 (unpack a value through a helper and hand the words, with sticky bits folded into a3 / t0 / t1, to the next one);
//  - func_08B34C1C (moves a node between two lists between the interrupt-suspend and -resume stubs), func_08B89124, func_089CBFE4, func_08A7BFD0
//    (virtual calls through a temporary) and func_089444F8 (table lookups).
//
// Families (one member read in full by hand, the others compared with it word by word: `tools.family_members` prints no `!!` line; each member's
// constants were decoded from its own relocated words and `--check` re-reads every row of this file against them):
//  - "init handle with an index" (18 instructions, the 16-instruction family of batches 66 / 73 plus a3): 10 functions, all with the initialiser func_08B9DE60;
//  - "pair call D" (19 instructions): the static pair, a2's pair, a worker call; 9 functions;
//  - "relocation loop" (36 instructions): three of its members are called by hot_leaves' func_08AF771C; 9 functions;
//  - "handle wrapper" (21 instructions): a variadic maker returns the payload stored in a handle; 6 functions (func_08B9DE60 is the maker the init handles use);
//  - "guarded static object, constructor without a size" (35 instructions; batch 70's shape): 8 functions.
//
// Written but not registered (the gate could not compare them: the original reaches an import the harness does not replay, or blocks): func_08AD96A0,
// func_08AEB908, func_08AEB930, func_08B0C650, func_08B33A24, func_08B52D58, func_08B58E28, func_08B58E84, func_08B590D0, func_08B83C84 and func_08B84270.
//
// Every call_guest / tail_call passes the argument registers the original sets before the jal (a0-a3, t0-t3): the ones it leaves alone keep
// the caller's value, which call_guest copies from ctx. Where the original ends with a tail call to an import stub, v0 is set as the original leaves it
// (the HLE of the interrupt-resume stub does not write v0).

#include "decomp_registry.hpp"
#include "gt/game/hot_common.hpp"
#include "guest_call.hpp"

#include <bit>
#include <cstdint>

namespace gt::game {
namespace hot_batch_76 {

using namespace gt::game::hot;

// ---- the graphics library's display-list writers ---------------------------------------------------------------------------------------
// (kGuState = 0x08D6CE00: write pointer +0x5C, flag word +0x6C; each command word is the opcode in the top byte.)

// func_08B590D0(): func_08C7AC48(0) (an import); then, when the state's word +0x34 is non-zero, func_08C7AC20(it, 0); the word is cleared.
void func_08B590D0(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    (void)call_guest(rt, ctx, 0x08C7AC48u, {0u});
    const std::uint32_t handle = word(rt, kGuState + 0x34u);
    ctx.gpr[2] = handle;
    if (handle != 0u) ctx.gpr[2] = call_guest(rt, ctx, 0x08C7AC20u, {handle, 0u});
    put(rt, kGuState + 0x34u, 0u);
}

// func_08B58E84(a0): s = a0, or the state's word +0x2D4 when a0 is 0. func_08C7AAD8() and func_08C7AC48(0) run (imports), then the state's word +0x34 =
// func_08C7AC40(s[2], 0, state[0x30], 0). v0 = that.
void func_08B58E84(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    std::uint32_t object = ctx.gpr[4];
    if (object == 0u) object = word(rt, kGuState + 0x2D4u);
    (void)call_guest(rt, ctx, 0x08C7AAD8u, {});
    (void)call_guest(rt, ctx, 0x08C7AC48u, {0u});
    const std::uint32_t result = call_guest(rt, ctx, 0x08C7AC40u, {word(rt, object + 8u), 0u, word(rt, kGuState + 0x30u), 0u});
    put(rt, kGuState + 0x34u, result);
    ctx.gpr[2] = result;
}

// func_08B0C650(a0, a1): n = func_08B0C43C(a0, a1); -1 when n is 0, else a tail call to n->vtable[0x84 / 4](n, a0, a1, 1).
void func_08B0C650(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const std::uint32_t a0 = ctx.gpr[4], a1 = ctx.gpr[5];
    const std::uint32_t object = call_guest(rt, ctx, 0x08B0C43Cu, {a0, a1});
    if (object == 0u) {
        ctx.gpr[2] = 0xFFFFFFFFu;
        return;
    }
    const std::uint32_t target = word(rt, word(rt, object) + 0x84u);
    ctx.gpr[2] = target;
    tail_call(ctx, target, {object, a0, a1, 1u});
}

// ---- shape families (templates read in full by hand; the members' constants decoded with tools.family_members) ----------------------------------

// Init handle with an index (18 instructions; the 16-instruction "init handle" of batches 66 / 73 plus a3): this[0] = this[1] = 0, byte this[8] = 0
// (that one before the call), then initialiser(this, a2 + a1[3] + a3 * 4, 0) with a3 already shifted (the callee receives a3 << 2, and t0-t3 as they
// came). v0 = this.
// Branches: none, the function is straight-line.
void init_handle_indexed(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx, std::uint32_t initialiser) {
    GuestFrame frame(ctx, 0x10u);
    const std::uint32_t self = ctx.gpr[4];
    const std::uint32_t shifted = ctx.gpr[7] << 2;
    const std::uint32_t offset = word(rt, ctx.gpr[5] + 12u);
    put(rt, self, 0u);
    const std::uint32_t where = ctx.gpr[6] + offset + shifted;
    put(rt, self + 4u, 0u);
    rt.memory().store8(self + 8u, 0u);
    (void)call_guest(rt, ctx, initialiser, {self, where, 0u, shifted});
    ctx.gpr[2] = self;
}

// Pair call D (19 instructions): frame+0 = the static pair (words at `pairs`, `pairs` + 4), frame+8 = a2's pair; calls `callee`(a0, a1, &frame[0],
// &frame[8], t0 = a3). v0 = its result.
// Branches: none, the function is straight-line.
void pair_call_d(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx, std::uint32_t pairs, std::uint32_t callee) {
    GuestFrame frame(ctx, 0x20u);
    const std::uint32_t second = ctx.gpr[6];
    const std::uint32_t second_hi = word(rt, second + 4u);
    const std::uint32_t second_lo = word(rt, second);
    const std::uint32_t static_hi = word(rt, pairs + 4u);
    const std::uint32_t static_lo = word(rt, pairs);
    put(rt, frame.at(0xCu), second_hi);
    put(rt, frame.at(8u), second_lo);
    put(rt, frame.at(0u), static_lo);
    put(rt, frame.at(4u), static_hi);
    ctx.gpr[2] = call_guest(rt, ctx, callee, {ctx.gpr[4], ctx.gpr[5], frame.at(0u), frame.at(8u), ctx.gpr[7]});
}

// Relocation loop (36 instructions, hot_leaves' func_08AF771C calls six members): a0 = the delta block, a1 = the address of a pointer field, a2 = how
// many elements it points to. `relocate`(a0, a1, a2) fixes the pointer itself; when the pointer is then non-null and a2 is non-zero, `element`(
// pointer + i * stride, a0) runs for i = 0 .. a2 - 1 (the pointer is read again before each call but the first). v0 = the last callee's result.
// Branches the routes do not take (checked against the asm by hand, reading the targets): a2 = 0 with a non-null pointer (the bnez at 0x08C40438 falls to
// the epilogue with v0 = the first callee's; its delay slot only sets s1) and a2 negative (the loop would run until the counter wraps; kept as `!=`). A
// null pointer (the first bnez falls to the epilogue) does occur in the routes.
void relocation_loop(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx, std::uint32_t relocate, std::uint32_t element, std::uint32_t stride) {
    const std::uint32_t delta = ctx.gpr[4], slot = ctx.gpr[5], count = ctx.gpr[6];
    // v0 goes through every call: some `element` routines are empty (0x08AFCE4C) and hand it back as it came.
    ctx.gpr[2] = call_guest(rt, ctx, relocate, {});
    const std::uint32_t first = word(rt, slot);
    if (first != 0u && count != 0u) {
        std::uint32_t offset = 0u, index = 0u;
        do {
            const std::uint32_t base = index == 0u ? first : word(rt, slot);
            ++index;
            ctx.gpr[2] = call_guest(rt, ctx, element, {base + offset, delta});
            offset += stride;
        } while (count != index);
    }
}

// Handle wrapper (21 instructions): the wrapper is variadic (a2-t3 are spilled to its frame, dead), `maker`(a0, a1, a2, ... as they came) returns the
// payload, then this[0] = payload, this[1] = a1, byte this[8] = 0. v0 = the stores' last value is left as the callee returned it.
// Branches: none, the function is straight-line.
void handle_wrapper(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx, std::uint32_t maker) {
    const std::uint32_t self = ctx.gpr[4], a1 = ctx.gpr[5];
    GuestFrame frame(ctx, 0x30u);
    const std::uint32_t payload = call_guest(rt, ctx, maker, {});
    put(rt, self, payload);
    put(rt, self + 4u, a1);
    rt.memory().store8(self + 8u, 0u);
    ctx.gpr[2] = payload;
}

// Guarded static object, constructor without a size (35 instructions; batch 70's shape minus the size): `static T x(source, 0);` inside a function.
// If the guard byte is 0 and func_08B6441C(guard) lets this caller build it, object != 0: constructor(object, source, 0), object[0] = vtable (stored
// before the next call runs), registrar() (the accessor of another function-local static; it reads no argument); then the tail call
// func_08B64494(guard).
// v0 is hi(guard) when the guard byte is already set, 0 when the acquire fails, else whatever the release leaves.
// Branches the routes do not take (checked against the asm by hand, reading the targets): func_08B6441C answering 0 (the beqz at 0x08B9FB6C lands on the
// epilogue with v0 = 0; its delay slot only sets v1) and the null object (the beqz at 0x08B9FB80 lands on `move a0, s0` and the same tail call, skipping the
// construction; the object is a constant above the load base, so it cannot happen).
void guarded_static_plain(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx, std::uint32_t guard, std::uint32_t object, std::uint32_t source,
                          std::uint32_t constructor, std::uint32_t vtable, std::uint32_t registrar) {
    {
        GuestFrame frame(ctx, 0x10u);
        if (static_cast<std::int8_t>(rt.memory().load8(guard)) != 0) {
            ctx.gpr[2] = (guard + 0x8000u) & 0xFFFF0000u;
            return;
        }
        if (call_guest(rt, ctx, 0x08B6441Cu, {guard}) == 0u) {
            ctx.gpr[2] = 0u;
            return;
        }
        if (object != 0u) {
            (void)call_guest(rt, ctx, constructor, {object, source, 0u});
            put(rt, object, vtable);
            (void)call_guest(rt, ctx, registrar, {});
        }
    }
    tail_call(ctx, 0x08B64494u, {guard});
}

// func_XXXXXXXX (handle wrapper): see handle_wrapper (maker).
void func_08B9BD70(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { handle_wrapper(rt, ctx, 0x08B9BCB8u); }
void func_08B9CF6C(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { handle_wrapper(rt, ctx, 0x08B9CEBCu); }
void func_08B9DE60(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { handle_wrapper(rt, ctx, 0x08B9DDB0u); }
void func_08BB9718(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { handle_wrapper(rt, ctx, 0x08BB964Cu); }
void func_08BB992C(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { handle_wrapper(rt, ctx, 0x08BB9860u); }
void func_08BBD0E4(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { handle_wrapper(rt, ctx, 0x08BBD034u); }
// Batch 140 (2026-10-25): the rest of this family, which no route reaches — verified by synthetic cases.
void func_08B9D15C(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { handle_wrapper(rt, ctx, 0x08B9D090u); }
void func_08B9D388(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { handle_wrapper(rt, ctx, 0x08B9D2BCu); }
void func_08B9D5B4(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { handle_wrapper(rt, ctx, 0x08B9D4E8u); }
void func_08B9D7E0(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { handle_wrapper(rt, ctx, 0x08B9D714u); }
void func_08B9DA24(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { handle_wrapper(rt, ctx, 0x08B9D958u); }
void func_08B9DC50(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { handle_wrapper(rt, ctx, 0x08B9DB84u); }
void func_08B9E2D4(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { handle_wrapper(rt, ctx, 0x08B9E208u); }
void func_08B9E548(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { handle_wrapper(rt, ctx, 0x08B9E47Cu); }
void func_08B9E774(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { handle_wrapper(rt, ctx, 0x08B9E6A8u); }
void func_08B9E984(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { handle_wrapper(rt, ctx, 0x08B9E8D4u); }
void func_08BC4094(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { handle_wrapper(rt, ctx, 0x08BC3FE4u); }
void func_08BC420C(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { handle_wrapper(rt, ctx, 0x08BC415Cu); }
void func_08BC4384(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { handle_wrapper(rt, ctx, 0x08BC42D4u); }
void func_08BC44FC(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { handle_wrapper(rt, ctx, 0x08BC444Cu); }
void func_08BC4674(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { handle_wrapper(rt, ctx, 0x08BC45C4u); }
void func_08BC47EC(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { handle_wrapper(rt, ctx, 0x08BC473Cu); }
void func_08BC4964(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { handle_wrapper(rt, ctx, 0x08BC48B4u); }
void func_08BC4ADC(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { handle_wrapper(rt, ctx, 0x08BC4A2Cu); }
void func_08BC4C54(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { handle_wrapper(rt, ctx, 0x08BC4BA4u); }
void func_08BC4DDC(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { handle_wrapper(rt, ctx, 0x08BC4D2Cu); }
void func_08BC4F64(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { handle_wrapper(rt, ctx, 0x08BC4EB4u); }
void func_08BC5178(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { handle_wrapper(rt, ctx, 0x08BC50ACu); }
void func_08BC5A08(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { handle_wrapper(rt, ctx, 0x08BC593Cu); }
void func_08BC5E74(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { handle_wrapper(rt, ctx, 0x08BC5DA8u); }
void func_08BC60E4(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { handle_wrapper(rt, ctx, 0x08BC6018u); }
void func_08C4D23C(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { handle_wrapper(rt, ctx, 0x08C4D18Cu); }

} // namespace hot_batch_76
} // namespace gt::game

#define HOT76(address, name, kind) GT_DECOMP(address, gt::game::hot_batch_76::name, gt::ReturnKind::kind)
// HOT76(0x08B590D0u, func_08B590D0, Word);  // not comparable: import stub 0x08C7AC48 (sceGe_user::0xB287BD61) (99 cases)
// HOT76(0x08B58E84u, func_08B58E84, Word);  // not comparable: import stub 0x08C7AC48 (sceGe_user::0xB287BD61) (99 cases)
// HOT76(0x08B0C650u, func_08B0C650, Word);  // not comparable: kernel isolation (LwMutex contention) in func_08B0C43C (69 cases)
HOT76(0x08B9BD70u, func_08B9BD70, Word);
HOT76(0x08B9CF6Cu, func_08B9CF6C, Word);
HOT76(0x08B9DE60u, func_08B9DE60, Word);
HOT76(0x08BB9718u, func_08BB9718, Word);
HOT76(0x08BB992Cu, func_08BB992C, Word);
HOT76(0x08BBD0E4u, func_08BBD0E4, Word);

// Batch 140 (2026-10-25): the rows above, verified by synthetic cases; a commented registration had no comparable
// synthetic case (every one faulted in the original), so its row runs as the recompiled original.
HOT76(0x08B9D15Cu, func_08B9D15C, Word);
HOT76(0x08B9D388u, func_08B9D388, Word);
HOT76(0x08B9D5B4u, func_08B9D5B4, Word);
HOT76(0x08B9D7E0u, func_08B9D7E0, Word);
HOT76(0x08B9DA24u, func_08B9DA24, Word);
HOT76(0x08B9DC50u, func_08B9DC50, Word);
HOT76(0x08B9E2D4u, func_08B9E2D4, Word);
HOT76(0x08B9E548u, func_08B9E548, Word);
HOT76(0x08B9E774u, func_08B9E774, Word);
HOT76(0x08B9E984u, func_08B9E984, Word);
HOT76(0x08BC4094u, func_08BC4094, Word);
HOT76(0x08BC420Cu, func_08BC420C, Word);
HOT76(0x08BC4384u, func_08BC4384, Word);
HOT76(0x08BC44FCu, func_08BC44FC, Word);
HOT76(0x08BC4674u, func_08BC4674, Word);
HOT76(0x08BC47ECu, func_08BC47EC, Word);
HOT76(0x08BC4964u, func_08BC4964, Word);
HOT76(0x08BC4ADCu, func_08BC4ADC, Word);
HOT76(0x08BC4C54u, func_08BC4C54, Word);
// HOT76(0x08BC4DDCu, func_08BC4DDC, Word);  // compared equal but the synthetic sabotage was not detected: not verified
HOT76(0x08BC4F64u, func_08BC4F64, Word);
// HOT76(0x08BC5178u, func_08BC5178, Word);  // compared equal but the synthetic sabotage was not detected: not verified
HOT76(0x08BC5A08u, func_08BC5A08, Word);
HOT76(0x08BC5E74u, func_08BC5E74, Word);
// HOT76(0x08BC60E4u, func_08BC60E4, Word);  // compared equal but the synthetic sabotage was not detected: not verified
HOT76(0x08C4D23Cu, func_08C4D23C, Word);
