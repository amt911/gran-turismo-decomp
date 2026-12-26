// New batch main 998: functions the queue left for a second pass (skipped as too hard, or a draft that mismatched).
// Draft only: the differential gate decides which of them land. Written as structured C from `tools.disasm`, keeping the
// original's exit `v0` on every path, the call order, the delay slots' stores and every argument register a callee reads.
#include "decomp_registry.hpp"
#include "gt/game/hot_common.hpp"
#include "guest_call.hpp"

#include <cmath>
#include <cstdint>
#include <initializer_list>

namespace gt::game {
namespace new_batch_main_998 {
namespace {

using namespace gt::game::hot;
using psprecomp::AllegrexContext;
using psprecomp::Runtime;
using u32 = std::uint32_t;
using s32 = std::int32_t;

// A guest call: afterwards `v0` holds its result, as after the original's `jal`.
u32 call(Runtime &rt, AllegrexContext &ctx, u32 target, std::initializer_list<u32> arguments = {}) {
    ctx.gpr[2] = call_guest(rt, ctx, target, arguments);
    return ctx.gpr[2];
}
// The same for a callee that also leaves `v1` / `a1` for the caller to read.
GuestResult call_full(Runtime &rt, AllegrexContext &ctx, u32 target, std::initializer_list<u32> arguments = {}) {
    const GuestResult result = call_guest(rt, ctx, target, arguments, {});
    ctx.gpr[2] = result.v0;
    ctx.gpr[3] = result.v1;
    ctx.gpr[5] = result.a1;
    return result;
}
// A call with float arguments ($f12-$f15), result in both `v0` and `$f0`.
float call_float(Runtime &rt, AllegrexContext &ctx, u32 target, std::initializer_list<u32> arguments,
                 std::initializer_list<float> floats) {
    const GuestResult result = call_guest(rt, ctx, target, arguments, floats);
    ctx.gpr[2] = result.v0;
    ctx.gpr[3] = result.v1;
    ctx.fpr[0] = result.f0;
    return result.f0;
}

// A callee-saved register a body keeps a value in, put back on every exit (the gate compares them).
struct Saved {
    AllegrexContext &ctx;
    unsigned reg;
    u32 value;
    Saved(AllegrexContext &c, unsigned r) : ctx(c), reg(r), value(c.gpr[r]) {}
    ~Saved() { ctx.gpr[reg] = value; }
};

// A truncating float -> word -> float round trip as `trunc.w.s` / `cvt.s.w` do it: out of range saturates and a NaN
// answers 0x7FFFFFFF.
s32 trunc_word(float value) {
    if (std::isnan(value) || value >= 2147483648.0f) return 0x7FFFFFFF;
    if (value < -2147483648.0f) return -2147483647 - 1;
    return static_cast<s32>(value);
}

// The PSP's `ll`/`sc` refcount decrement: one word, minus one, always stored.
u32 refcount_decrement(Runtime &rt, u32 address) {
    const u32 old = word(rt, address);
    put(rt, address, old - 1u);
    return old;
}
void refcount_increment(Runtime &rt, u32 address) { put(rt, address, word(rt, address) + 1u); }

// A `lw v0, slot(vtable); jalr v0` virtual call (v0/v1/f0 are the callee's afterwards).
void virtual_call(Runtime &rt, AllegrexContext &ctx, u32 object, u32 slot) {
    call_indirect(rt, ctx, word(rt, word(rt, object) + slot), {object});
}

// Release of one intrusive reference: -1 at +4; on the last one the destructor at +8 runs, then -1 at +8; on that
// last one the deallocator at +0xC runs. The vtable word is re-read before each virtual call.
void release_object(Runtime &rt, AllegrexContext &ctx, u32 object) {
    if (object == 0u) return;
    if (refcount_decrement(rt, object + 4u) != 1u) return;
    virtual_call(rt, ctx, object, 8u);
    if (refcount_decrement(rt, object + 8u) != 1u) return;
    virtual_call(rt, ctx, object, 0xCu);
}

// ---- 0x08863340: `j 0x0886309C` with `lw a0, 0(a0)` in its delay slot: a two-instruction forwarder. The rest of the
// bytes the recompiler lists under this address belong to the function at 0x08863348 and are never entered here. ----

// ---- 0x08889628: copy-assign a container of intrusive pointers (this = a0, source = a1) ----
// 0x08889244 prepares this from the source; the source's +0x10 element count picks the sub-container at this+0x40, whose
// element address is 12*count+0x10 past this. One element is appended or a range assigned, the temporary released, and
// every element copied: each new pointer is incremented (twice on the assignment path, as the original does), stored, and
// the old one released. v0 is the last call's result.

// ---- 0x08B30284: start a level/session from the descriptor at a1 (self = a0), holding the mutex at self+0x8FC. ----
// 0x08B301C4 validates the pending state, 0x08B30000 checks the requested size, 0x08B2F44C drops the previous one, then
// one of three table pointers goes with the descriptor's fields to 0x08C7AEA8. A negative answer ends it. The rest
// allocates a 1000-byte-per-entry block (self+0x12B0/0x12B4 hold the 64-bit end), creates and locks the second mutex,
// loads the table, and on success copies the flags into self and eventually calls 0x08B2F690. v0 = 1 on success.

// ---- 0x088EFD54: per-index record check with a remainder test (a0 = self, a1 = mode, a3 = index) ----
// The index must be inside the byte table at self+0xD4 (count self+0xD8) with a non-zero entry. 0x088DF13C answers two
// records whose +0x14 / +0x18 are compared, 0x088DD0E4 the lookup; a non-zero answer returns it. The flag at +0x24 must
// be 1, self+4 non-null and the mode one of 3..5, and the byte at table+index must be -1. Then a remainder of the
// virtual float at object[self+8]'s slot 0x14 against -(10 * byte at +0x19 of what [self+0xC]'s slot 0x5C answers)
// decides between the two 0x088F0F24 calls (the second a tail call, or the only one when the record sort says so).

// ---- 0x0881E0AC: gather the entries of one string-keyed index into a temporary vector (a0 = the caller's holder,
// a3 = the key). A temporary at sp+8 (0x0881BD98) answers an object passed to 0x0881B068; the two containers at sp+0xC
// (0x08A98674) and sp+0x10 (0x08A98A70) hold the search and its results. The outer loop walks the vector at sp+0xC one
// element at a time; each element's virtual slot 0x50 answers a pair, 0x08930458 counts the matches and 0x0881A840
// filters them. A match with a non-zero low nibble at +2 is passed to 0x0884CD28 and appended to the vector at
// second+0x14 (or, before any match, to the same vector from the packed value at sp); the vector's elements are
// released one by one. The two temporaries are released, and the holder is assigned the result unless it already is it.

//// END FUNCTIONS
} // namespace
} // namespace new_batch_main_998
} // namespace gt::game

#define NEW998(address, name, kind) GT_DECOMP(address, gt::game::new_batch_main_998::name, gt::ReturnKind::kind)
//// END REGISTRATIONS
