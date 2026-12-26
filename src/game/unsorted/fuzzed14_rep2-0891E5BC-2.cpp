// New batch 244 (main session): functions the recompiler emitted that no src/ file defines or registers,
// written by hand from `tools/disasm` as structured C. A draft batch: nothing here is verified yet, and the
// input shapes its synthetic cases need were written next to the batch (one line per address), not committed.
//
// The helpers below cover the shapes this batch repeats: a guest call that leaves v0/v1/f0 as the callee left
// them (several paths test the *integer* result of a float helper), the virtual call the compiler writes, and
// the "unexpected null" check (a null jumps over a call to func_08A5BB7C with the message, then the code goes on
// with the null).
#include "decomp_registry.hpp"
#include "gt/game/hot_common.hpp"
#include "guest_call.hpp"

#include <bit>
#include <cmath>
#include <cstdint>
#include <initializer_list>

namespace gt::game {
namespace new_batch_main_244_f14 {
namespace {

using namespace gt::game::hot;
using psprecomp::AllegrexContext;
using psprecomp::Runtime;
using u32 = std::uint32_t;
using s32 = std::int32_t;

// A guest call; afterwards v0 / v1 / f0 hold what the callee returned, as after the `jal`.
GuestResult call_keep(Runtime &rt, AllegrexContext &ctx, u32 target, std::initializer_list<u32> arguments,
                      std::initializer_list<float> floats) {
    const GuestResult result = call_guest(rt, ctx, target, arguments, floats);
    ctx.gpr[2] = result.v0;
    ctx.gpr[3] = result.v1;
    ctx.fpr[0] = result.f0;
    return result;
}
// The same with the argument registers set like the original sets them before the `jal` (a0-a3, t0-t3 in order)
// and the float arguments in f12-f15: what the callee is not given stays as the caller had it.
GuestResult call_set(Runtime &rt, AllegrexContext &ctx, u32 target, std::initializer_list<u32> arguments = {},
                     std::initializer_list<float> floats = {}) {
    unsigned reg = 4u;
    for (const u32 argument : arguments) {
        if (reg <= 11u) ctx.gpr[reg++] = argument;
    }
    unsigned freg = 12u;
    for (const float value : floats) {
        if (freg <= 15u) ctx.fpr[freg++] = value;
    }
    return call_keep(rt, ctx, target, arguments, floats);
}
// A virtual call as the compiler writes it: `lw v1, 0(object); lw v0, slot(v1)` and `jalr v0` with a0 = object
// unless the caller passed another set (the original's v1 / v0 hold the vtable and the target at the call).
GuestResult call_virtual(Runtime &rt, AllegrexContext &ctx, u32 object, u32 slot, std::initializer_list<u32> arguments,
                         std::initializer_list<float> floats = {}) {
    ctx.gpr[3] = word(rt, object);
    ctx.gpr[2] = word(rt, ctx.gpr[3] + slot);
    return call_set(rt, ctx, ctx.gpr[2], arguments, floats);
}
// The null check the original compiles as "branch over a call to the null-message printer"; the code then goes on
// with the null (the printer throws in the release build, this is the debug shape).
u32 checked(Runtime &rt, AllegrexContext &ctx, u32 pointer, u32 message) {
    if (pointer == 0u) call_set(rt, ctx, 0x08A5BB7Cu, {message});
    return pointer;
}
// Destructor of the value-object library the batch uses: func_08A5B9EC(object).
constexpr u32 kDestroy = 0x08A5B9ECu;

// The element count of a begin/end pair as the asm computes it: `subu`, `sra 2`, then compared unsigned.
u32 element_count(u32 begin, u32 end) { return static_cast<u32>(static_cast<s32>(end - begin) >> 2); }

// Releases the shared string whose data pointer sits at `slot` (the libstdc++ copy-on-write layout: the empty
// rep is 0x08D74FD0, the count 4 bytes before the data): unless the rep is the empty one, func_08B60804 steps
// the count by -1 and func_08B8542C(rep, scratch) frees it when the old count was not positive.
void release_string(Runtime &rt, AllegrexContext &ctx, u32 slot, u32 scratch) {
    const u32 text = word(rt, slot);
    const u32 rep = text - 0xCu;
    if (rep == 0x08D74FD0u) return;
    if (static_cast<s32>(call_set(rt, ctx, 0x08B60804u, {text - 4u, 0xFFFFFFFFu}).v0) > 0) return;
    call_set(rt, ctx, 0x08B8542Cu, {rep, scratch});
}

// f20, f21 and f22 are callee-saved: the original restores them from its frame on every exit.
struct SavedFloats {
    AllegrexContext &ctx;
    float f20, f21, f22;
    explicit SavedFloats(AllegrexContext &c) : ctx(c), f20(c.fpr[20]), f21(c.fpr[21]), f22(c.fpr[22]) {}
    ~SavedFloats() {
        ctx.fpr[20] = f20;
        ctx.fpr[21] = f21;
        ctx.fpr[22] = f22;
    }
};

// --- batch ---

// 0x08902884 (out = a0, object = a1, source = a2): samples the object's circular track of 40-byte points. The
// point index comes from func_08900F94(object, func_0890103C(object, source->+4)), the two angles
// source->+0 and point->+0x24 drive two func_089010A0 calls whose ratio f20 = first / second scales the
// tangents; the point's +0xC..+0x14 (or +0x18..+0x20 on the non-negative side of source->+0) is combined with
// the next point's into a direction, normalized, scaled by |source->+0|, offset by source->+0 and lifted by 3;
// out is written and returned, and func_08902554(object, sp + 0x90, out) may replace out->+4 with sp + 0x94.

// 0x08A54B50 (out = a0, source = a1, context = a2): builds a value object into `out` (returned). With
// source->+0x58 set: an offset s1 = context->+0x1C (or the +0xC of context->+0x18 when that is zero), the owner
// context->+0x14's virtual slot 0x120 gives a length and func_08A950D0(sp + 0x20, s1, length, 16) a record whose
// slots 0xDC / 0xD8 give two numbers; a 24-byte block (func_08A5BC20) is filled by func_08A56018, wrapped
// (func_08A5BAB8, func_08A52AA8) and func_08A57B54(sp + 0x10, sp + 0x18, sp + 0x1C, first) builds the value,
// taken by func_08A56974 and assigned to out (func_08A76ABC). With the byte clear: for every node of source's
// circular list (from source->+0x44 to the sentinel source + 0x3C, step func_08B5F16C) a 24-byte object
// (func_08A76ACC, vtable 0x08CB6B88, func_08A6972C copying node->+0x10) joins out's value list through
// func_08A57B54 / virtual slots 0xF0 and 0xA0. Temporaries are destroyed on the way out.

// 0x08AB73CC (self = a0, writer = a1): a debug dump of `self`. With self->+0x10 set: func_08AB7054(sp + 0x14, self)
// and func_08AB7004(sp + 0x10, self) produce two strings, printed through func_08A767EC(writer, 0x08CB42B0, sp + 0x14,
// sp + 0x10) and released; when self's vector at +0x14 is non-empty, each element (checked against 0x08CB4274) gets
// its virtual slot 0x18 called with the writer, wrapped in func_08A768CC / func_08A768E0. With the byte clear: a
// vector at sp + 0x18 is filled by func_08AB70A4(self); each element is converted twice (func_08AAE2D4,
// func_08AAE224) into strings that are printed (0x08CB42C4) and released, then self's +0x14 vector is walked the same
// way, then one (func_08A768E0, func_08A767EC 0x08CB42C0) pair is printed per vector element and the vector is
// destroyed. v0 is the last call's result (the vector's word count on the destroy-the-empty-vector path).

// 0x088D13E0 (holder = a0, param1 = a1, context = a2, object = a3): a per-object state machine. scene =
// func_088DCD28(context), count = scene's slot 0x8C, list = context->+0x14C's slot 0x2C; list's slots 0x34 / 0x3C /
// 0x40 fill three words at sp + 0, +4, +8 which func_088FB0C8 turns into angles; scene's slot 0x94 decides `inside`
// (how many indices answer non-zero) and the two func_088FB100 results at f22 / f21. The switch on holder->+0x54
// (table 0x08C89E94, 7 entries: 0x088D1570, 0x088D1720, 0x088D168C, 0x088D16FC, 0x088D1708, 0x088D172C twice;
// anything above 6 takes case 0 with v0 = 0): state 1 -> 2, state 3 -> 4, state 4 -> 2 when func_088D0F38 fails,
// states 5/6 -> 0; case 2 runs func_088D0F38 then func_088FB144 and ends at 5 / 6; case 0 (with `inside` non-zero)
// runs two func_088FB144 checks, and when every index was inside compares the two func_088FB100 angles, then
// func_088D390C(sp + 0xC, sp + 0x18) and func_088D2DE0 measure holder->+0 to set state 1 when the scene's slot 0x3C
// moved by more than 0x3FB2B8C3 and |f22| < |f21|. v0 keeps the register the asm leaves on every exit (the last
// call's result, the constant a case stores, or the jump table's entry address).

// 0x08A7DF34 (result = a0, source = a1): joins one or more values of `source` into `result`. The word pair at
// source->+0 / +4 is a vector of pointers whose element count (difference >> 2) decides: fewer than 2 (the small
// path) builds a temporary with func_08A5D438(sp + 0x14) and func_08A7D710(sp + 0x18, result, sp + 0x14, source)
// and, when the temporary at sp + 0x14 exists, hands it (func_08A5D444) to func_08A7DE18 with the value at
// sp + 0x18; a count of exactly 1 uses func_08A7DA34 into sp + 0x14 with the temporary at sp + 0x18 instead.
// Otherwise func_08A759BC(source) gives the count: a vector of that many pointers is allocated
// (func_08A5BC20, page 0x08A696E4), filled by func_08C251D0 and defaulted to 0x08CF6FDC, its elements 1..n-1
// built from source 0..n-2 by func_08A759E0 / func_08A6A23C; func_08A76744(sp + 0x28) and func_08A76AA0(sp + 0x14)
// wrap it, func_08A7DBB0 writes `result`, func_08A76AB4(sp + 0x18, 0x08CF6ED8) and func_08A7C28C decide whether the
// last value (func_08A759E0(sp + 0xC)) equals the global at 0x08CF6FA0 (func_08A7D24C) or must be built again from
// source and assigned to it (func_08A7DE18), then every temporary and the vector are released and v0 is the last
// call's result (the vector's word count when its begin pointer is null).

} // namespace
} // namespace new_batch_main_244_f14
} // namespace gt::game

#define NEW244(address, name, kind) GT_DECOMP(address, gt::game::new_batch_main_244_f14::name, gt::ReturnKind::kind)
