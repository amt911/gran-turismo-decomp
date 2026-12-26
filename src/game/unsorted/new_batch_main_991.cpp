// Main-session batch 991: functions the earlier drafts mismatched or skipped twice. Structured C from tools.disasm,
// hand-written (no recompiler output). Every body is read against the asm branch by branch; the comments name the
// shape and the calls, and the shapes file carries one line per dereferenced argument.
#include "gt/fpu.hpp"
#include "decomp_registry.hpp"
#include "gt/game/hot_common.hpp"
#include "gt/vfpu.hpp"
#include "guest_call.hpp"

#include <bit>
#include <cmath>
#include <cstdint>
#include <initializer_list>

namespace gt::game {
namespace new_batch_main_991 {
namespace {

using namespace gt::game::hot;
using psprecomp::AllegrexContext;
using psprecomp::Runtime;
using u32 = std::uint32_t;
using s32 = std::int32_t;

GuestResult call_keep(Runtime &rt, AllegrexContext &ctx, u32 target, std::initializer_list<u32> arguments = {},
                      std::initializer_list<float> floats = {}) {
    unsigned reg = 4u;
    for (const u32 argument : arguments) {
        if (reg <= 11u) ctx.gpr[reg++] = argument;
    }
    unsigned freg = 12u;
    for (const float argument : floats) {
        if (freg <= 15u) ctx.fpr[freg++] = argument;
    }
    const GuestResult result = call_guest(rt, ctx, target, arguments, floats);
    ctx.gpr[2] = result.v0;
    ctx.gpr[3] = result.v1;
    ctx.fpr[0] = result.f0;
    return result;
}
u32 call(Runtime &rt, AllegrexContext &ctx, u32 target, std::initializer_list<u32> arguments = {}) {
    return call_keep(rt, ctx, target, arguments).v0;
}
u32 byte_at(Runtime &rt, u32 address) { return rt.memory().load8(address); }
u32 swap32(u32 value) { return __builtin_bswap32(value); }
s32 signed_of(u32 value) { return static_cast<s32>(value); }

// `lw v0, slot(vtable); jalr v0`: v1 = the vtable word, v0 = the target, a0 = the object.
u32 call_virtual(Runtime &rt, AllegrexContext &ctx, u32 object, u32 slot) {
    const u32 vtable = word(rt, object);
    ctx.gpr[3] = vtable;
    const u32 target = word(rt, vtable + slot);
    ctx.gpr[2] = target;
    return call_keep(rt, ctx, target, {object}).v0;
}

// The ll/sc reference-count steps: single-threaded here, so the first sc always succeeds. a0 = the old value, v1 = the
// address, v0 = 1 (the successful sc); true when the count reached zero.
bool count_down(Runtime &rt, AllegrexContext &ctx, u32 address) {
    const u32 old = word(rt, address);
    ctx.gpr[3] = address;
    ctx.gpr[4] = old;
    ctx.gpr[2] = 1u;
    put(rt, address, old - 1u);
    return old == 1u;
}
// Releases one use: the use count (+4) goes down; when that was the last use the virtual slot 8 runs, then the weak count
// (+8) goes down and when that was the last one slot 0xC runs (a0 = the object for both).
void release_shared(Runtime &rt, AllegrexContext &ctx, u32 object) {
    if (!count_down(rt, ctx, object + 4u)) return;
    call_virtual(rt, ctx, object, 8u);
    if (!count_down(rt, ctx, object + 8u)) return;
    call_virtual(rt, ctx, object, 0xCu);
}

// func_08B55BC0: an eight-corner test. func_08B56C34() returns a matrix address; its four columns are loaded into
// C100..C130, and E100 is the transposed matrix. The entry vectors are saved (C410 = C010, C400 = C000); each of the
// eight corners selects x/y/z from C400 (the first input) or C410 (the second), runs vhtfm4.q C000, E100, C010, then
// (with vpfxs W,W,W,W) vsub.q C010/C020 = C000 - C000, vadd.q C000 = C000 + C000 and vi2c into S000/S001. The two packed
// words are folded with the 0x00808080 mask (and-ed across the corners, the zero vector kept apart in a0); the result is
// 1 when the folded pair is zero at any corner, else 0. C400/C410 are restored before the return, C000/C010 are left as
// the last corner left them.

// func_08BD75B4(out, source, a2, a3): source's word 0 is an object descriptor. When it is null the pair at out is zeroed
// and out is returned. Otherwise func_089625E0(descriptor, a2, a3) makes the object; source's +0 / +4 pair (the value and
// a shared control block) is ref-counted (three uses), a 0x18 record {vtable 0x08CC2FA8, 1, 1, object, value, control} is
// allocated (func_08B62344) and gets one more use; out = object, out+4 = record. The control block then loses one use,
// func_0896264C(value, object) runs when out+4 is null, it loses a second use, func_08B8E380(out+4, object, object) runs,
// and it loses the third; v0 = out.

// 0x088928F4: tail-calls func_08892684 with a0 = the word at a0 (the lw sits in the jump's delay slot).

} // namespace

#define NEW991(address, name, kind) GT_DECOMP(address, gt::game::new_batch_main_991::name, gt::ReturnKind::kind)

} // namespace new_batch_main_991
} // namespace gt::game
