// New batch main 213: functions the main session emitted that no src/ file defines or registers, written by hand
// from `tools/disasm` as structured C. Draft only: the differential gate has not verified these yet. The input
// shapes they need are in the batch's shapes file (shapes_main213.txt, lines ready for config/synth_shapes.txt).
// Delay slots are read as "before the branch or call"; every callee-saved register the body keeps a value in is
// set where the asm sets it (a callee may read it) and put back at the end; v0 (f0 for the float ones) ends as the
// asm leaves it.
//
// Audits before the first gate run (draft, nothing verified yet):
//   frame_audit 0 wrong, literal_check 0 missing.
//   arg_reads: one line, `func_08BD75B4`'s call of func_08B8E380 passes three arguments and the callee reads
//   a3/t0-t3 too — harmless: 0x08B8E380 is a varargs register sink (`sw a1..t3` into its own frame, `jr $ra`),
//   its decompiled body (src/game/unsorted/hot_batch_101.cpp) is empty, so those registers are never read.
//   sp_loads: six lines in `func_08A3C6B8` (0x08A3C708, 0x08A3C720, 0x08A3C744, 0x08A3C874, 0x08A3C888,
//   0x08A3C898), all `lw $s0, 0xC($sp)` — not a restored register but the holder word the body keeps at sp+0xC:
//   every one of them is the `word(rt, holder)` read (word(rt, frame.at(0xCu))), modelled in the body.
#include "decomp_registry.hpp"
#include "gt/game/hot_common.hpp"
#include "guest_call.hpp"

#include <cstdint>
#include <initializer_list>

namespace gt::game {
namespace new_batch_main_213_p55 {
namespace {

using namespace gt::game::hot;
using psprecomp::AllegrexContext;
using psprecomp::Runtime;
using u32 = std::uint32_t;
using s32 = std::int32_t;

// v0 / v1 / f0 after a call are what the next instruction sees.
inline void take(AllegrexContext &ctx, const GuestResult &result) {
    ctx.gpr[2] = result.v0;
    ctx.gpr[3] = result.v1;
    ctx.fpr[0] = result.f0;
}
inline GuestResult call_keep(Runtime &rt, AllegrexContext &ctx, u32 address, std::initializer_list<u32> arguments) {
    const GuestResult result = call_guest(rt, ctx, address, arguments, {});
    take(ctx, result);
    return result;
}
// The same for callees that take floats in $f12-$f19.
inline GuestResult call_keepf(Runtime &rt, AllegrexContext &ctx, u32 address, std::initializer_list<u32> arguments,
                              std::initializer_list<float> float_arguments) {
    const GuestResult result = call_guest(rt, ctx, address, arguments, float_arguments);
    take(ctx, result);
    return result;
}
// `lw v1, 0(object); lw v0, slot(v1); jalr v0` (the callee starts with v0 = its own address).
inline GuestResult call_virtual(Runtime &rt, AllegrexContext &ctx, u32 object, u32 slot,
                                std::initializer_list<u32> arguments) {
    ctx.gpr[3] = word(rt, object);
    ctx.gpr[2] = word(rt, ctx.gpr[3] + slot);
    return call_keep(rt, ctx, ctx.gpr[2], arguments);
}
inline void put8(Runtime &rt, u32 address, u32 value) { rt.memory().store8(address, static_cast<std::uint8_t>(value)); }

// s0-s7 and $fp are callee-saved: the body sets them like the original and the caller's values come back.
class SavedRegisters {
public:
    explicit SavedRegisters(AllegrexContext &ctx) : ctx_(ctx) {
        for (unsigned i = 0u; i < 8u; ++i) saved_[i] = ctx.gpr[16u + i];
        saved_[8] = ctx.gpr[30];
    }
    ~SavedRegisters() {
        for (unsigned i = 0u; i < 8u; ++i) ctx_.gpr[16u + i] = saved_[i];
        ctx_.gpr[30] = saved_[8];
    }
    SavedRegisters(const SavedRegisters &) = delete;
    SavedRegisters &operator=(const SavedRegisters &) = delete;

private:
    AllegrexContext &ctx_;
    u32 saved_[9];
};

// The `ll/sc` reference-count loops (single-threaded here, so a plain read-modify-write): v1 = the address and
// v0 = 1 (the successful `sc`) afterwards, and the decrement leaves a0 = the count before it.
inline void count_up(Runtime &rt, AllegrexContext &ctx, u32 address) {
    put(rt, address, word(rt, address) + 1u);
    ctx.gpr[3] = address;
    ctx.gpr[2] = 1u;
}
inline bool count_down(Runtime &rt, AllegrexContext &ctx, u32 address) {
    const u32 old = word(rt, address);
    ctx.gpr[3] = address;
    ctx.gpr[4] = old;
    ctx.gpr[2] = 1u;
    put(rt, address, old - 1u);
    return old == 1u;
}
// One use of a shared object released: the use count (+4) goes down; on the last use the object disposes of its
// contents (vtable slot 2) and then drops its weak reference (+8), whose last release runs vtable slot 3
// (a0 = the object for both).
inline void release_shared(Runtime &rt, AllegrexContext &ctx, u32 object) {
    if (!count_down(rt, ctx, object + 4u)) return;
    call_virtual(rt, ctx, object, 8u, {object});
    if (count_down(rt, ctx, object + 8u)) call_virtual(rt, ctx, object, 0xCu, {object});
}

// The two wrap loops of the sequencer (`c.le.s` / `c.lt.s`, so a NaN comparison is false and stops them).
inline float wrap_into_range(float value, float step) {
    while (step <= value) value = value - step;
    while (value < 0.0f) value = value + step;
    return value;
}

// --- 0x088928F4: a tail thunk ------------------------------------------------------------------------------------
// a0 points at the word holding the real object; func_08892684 runs in the caller's frame with that word.

// --- 0x08BD75B4: build a counted wrapper for the source's object and store it into the destination ---------------
// a0 = destination (two words), a1 = source (word +0 = the object asked through func_089625E0, word +4 = a shared
// object), a2/a3 = extra arguments for func_089625E0. The shared object's use count is bumped four times while the
// new 0x18-byte wrapper (vtable 0x08CC2FA8, holding the created object, the source's word and the shared object) is
// built and stored, and released three times on the way out, so it ends one higher; a release that finds the last
// use runs the dispose / delete slots. A zero source word stores two zeros instead. v0 = the destination.
void func_08BD75B4(Runtime &rt, AllegrexContext &ctx) {
    const u32 destination = ctx.gpr[4];      // s3
    const u32 source = ctx.gpr[5];           // s0
    const u32 argument1 = ctx.gpr[6];        // the call's a1 (the asm moves a2 into a1)
    const u32 argument2 = ctx.gpr[7];        // the call's a2
    SavedRegisters saved(ctx);
    GuestFrame frame(ctx, 0x20u);
    ctx.gpr[19] = destination;
    ctx.gpr[16] = source;
    ctx.gpr[5] = argument1;   // `addu $a1, $a2` before the branch on every path
    ctx.gpr[6] = argument2;   // `addu $a2, $a3` in the branch's delay slot on every path
    const u32 object = word(rt, source);
    if (object == 0u) {
        put(rt, destination, 0u);
        put(rt, destination + 4u, 0u);
        ctx.gpr[2] = destination;
        return;
    }
    const u32 created = call_keep(rt, ctx, 0x089625E0u, {object, argument1, argument2}).v0;  // s2
    const u32 shared = word(rt, source + 4u);   // s1
    const u32 held = word(rt, source);          // s4: read again after the call, in the `beqz`'s delay slot
    ctx.gpr[18] = created;
    ctx.gpr[17] = shared;
    ctx.gpr[20] = held;
    if (shared != 0u) count_up(rt, ctx, shared + 4u);
    put(rt, destination, created);
    const u32 slot = destination + 4u;          // s0, set in the `beqz`'s delay slot so it always happens
    ctx.gpr[16] = slot;
    if (shared != 0u) {
        count_up(rt, ctx, shared + 4u);
        count_up(rt, ctx, shared + 4u);
    }
    const u32 wrapper = call_keep(rt, ctx, 0x08B62344u, {0x18u}).v0;
    put(rt, wrapper + 4u, 1u);
    put(rt, wrapper, 0x08CC2FA8u);
    put(rt, wrapper + 8u, 1u);
    put(rt, wrapper + 0xCu, created);
    put(rt, wrapper + 0x10u, held);
    put(rt, wrapper + 0x14u, shared);
    if (shared != 0u) count_up(rt, ctx, shared + 4u);
    put(rt, slot, wrapper);
    if (shared != 0u) release_shared(rt, ctx, shared);
    if (word(rt, slot) == 0u) call_keep(rt, ctx, 0x0896264Cu, {held, created});
    ctx.gpr[4] = held;
    ctx.gpr[5] = created;   // `addu $a1, $s2` sits in the delay slot of 08BD7734 / 08BD7718: always runs
    if (shared != 0u) release_shared(rt, ctx, shared);
    ctx.gpr[4] = slot;
    ctx.gpr[5] = created;
    ctx.gpr[6] = created;
    call_keep(rt, ctx, 0x08B8E380u, {slot, created, created});
    // `addiu $v1, $s1, 4` in the delay slot of `bnez $s1` (08BD778C): runs on every path, so v1 = s1 + 4 at exit
    // (4 when s1 == 0) and the release below starts from it.
    ctx.gpr[3] = shared + 4u;
    if (shared != 0u) release_shared(rt, ctx, shared);
    ctx.gpr[2] = destination;
}

// --- 0x08A760B4: the replace paths of a 4-byte-element container --------------------------------------------------
// The empty and the one-element source share one body: a scratch object is built at sp, the destination's storage
// is resized against its own end, the scratch is released and one element goes to 0x08A6A23C.
void resize_and_assign(Runtime &rt, AllegrexContext &ctx, u32 destination, u32 scratch, u32 element) {
    call_keep(rt, ctx, 0x08A696E4u, {scratch});
    const u32 begin = word(rt, destination);           // a1
    const u32 end = word(rt, destination + 4u);        // a0 (and a2, from the branch's delay slot)
    const u32 elements = (end - begin) >> 2;
    if (elements < 2u) {                               // sltiu v1, v0, 2
        call_keep(rt, ctx, 0x08C254A8u, {destination, end, 1u - elements, scratch});
    } else {
        call_keep(rt, ctx, 0x08C24FDCu, {destination, begin + 4u, end});
    }
    call_keep(rt, ctx, 0x08A69D68u, {scratch});
    ctx.gpr[2] = call_keep(rt, ctx, 0x08A6A23Cu, {word(rt, destination), element}).v0;
}

// a0 = destination container, a1 = source container (both begin/end at +0/+4, 4-byte elements). The source's
// element count picks the path: 0 and 1 replace the destination's single element, >= 2 insert the source into the
// destination at the count's position; a negative count returns 1 untouched.

// --- 0x08A05214: combine two of the object's four-float vectors and hand the result to its interface ------------
// Modes 1 and 2 of the dispatch: the interface object's vtable slot 0xE fills a four-float block at sp+scratch,
// the block is added to (mode 1) or multiplied with (mode 2) the value built at sp+0x90 and stored at sp+result
// with a -1 word after it; vtable slot 0xF of the object receives it with (object, the slot's own result, block).
void apply_blend(Runtime &rt, AllegrexContext &ctx, u32 self, const GuestFrame &frame, u32 scratch, u32 result,
                 bool multiply) {
    const u32 object = word(rt, self + 0xB4u);                        // v1 / s1
    const u32 table = word(rt, object);
    const u32 apply = word(rt, table + 0x3Cu);                        // s3: vtable slot 0xF
    ctx.gpr[17] = object;
    ctx.gpr[19] = apply;
    ctx.gpr[3] = object;
    ctx.gpr[2] = table;                                               // v0 at the `jal`
    const u32 argument = call_keep(rt, ctx, 0x08A0F8C8u, {self}).v0;   // s2
    const u32 reloaded = word(rt, self + 0xB4u);                      // s1: the asm reads the field again
    ctx.gpr[18] = argument;
    ctx.gpr[17] = reloaded;
    const u32 second_table = word(rt, reloaded);                      // v0 for the second `jal`
    const u32 fill = word(rt, second_table + 0x38u);                  // s0: vtable slot 0xE
    ctx.gpr[16] = fill;
    ctx.gpr[2] = second_table;
    const u32 filled = call_keep(rt, ctx, 0x08A0F8C8u, {self}).v0;
    call_keep(rt, ctx, fill, {frame.at(scratch), reloaded, filled});
    for (u32 i = 0u; i < 4u; ++i) {
        const float left = float_at(rt, frame.at(scratch) + 4u * i);
        const float right = float_at(rt, frame.at(0x90u) + 4u * i);
        put_float(rt, frame.at(result) + 4u * i, multiply ? psp_mul(left, right) : left + right);
    }
    put(rt, frame.at(result) + 0x10u, 0xFFFFFFFFu);
    call_keep(rt, ctx, apply, {object, reloaded, frame.at(result)});
}

// a0 = self. word(self + 0xB4) is the interface object; word(self + 0x7C) picks the path: 0 passes the value to
// the object's slot 0xF unwrapped, 1 adds the object's vector, 2 multiplies with it, anything else returns 2.

// --- 0x08A3C6B8: name a value built from the payload and hand it to the constructed holder ------------------------
// a0 is overwritten before it is read; a1 goes to the constructor 0x08A3A9D0(sp+0xC, a1, a2, a3) together with a2
// (the type tag) and a3 (the payload struct: +0 the named member, +4 / +8 / +0xC the tag's own members). Each
// member is read through its vtable (asserted non-null). The destination string at sp+8 starts empty
// (0x08D74FDC = the sentinel at 0x08D74FD0 + 0xC); a temporary string built by the member's vtable slot 0xC is
// formatted into it by 0x08B855E0 and released, then 0x08A3A5BC(holder, string, kind, size, f12 = value) runs and
// the holder plus the string are released. A tag of 0, a negative one, or one past 4 skips the naming step.
GuestResult call_member(Runtime &rt, AllegrexContext &ctx, u32 payload, u32 offset, u32 slot) {
    u32 object = word(rt, payload + offset);   // s0
    ctx.gpr[16] = object;
    if (object == 0u) {
        call_keep(rt, ctx, 0x08A5BB7Cu, {0x08CAD518u});
        object = word(rt, payload + offset);
        ctx.gpr[16] = object;
    }
    return call_virtual(rt, ctx, object, slot, {object});
}

// Release a temporary string: its block starts 0xC bytes before the text (0x08D74FD0 + 0xC is the empty sentinel),
// 0x08B60804 answers whether it is still shared, and 0x08B8542C frees it otherwise.
void release_text(Runtime &rt, AllegrexContext &ctx, u32 slot, u32 frame_base) {
    const u32 text = word(rt, slot);
    if (text - 0xCu == 0x08D74FD0u) return;
    if (static_cast<s32>(call_keep(rt, ctx, 0x08B60804u, {text - 4u, 0xFFFFFFFFu}).v0) > 0) return;
    call_keep(rt, ctx, 0x08B8542Cu, {text - 0xCu, frame_base});
}


// --- 0x088CCBCC: the sequencer's stepped setup --------------------------------------------------------------------
// a0 = self, a1 = an object, a2 = an argument handed on to 0x088CC988 (its t2). Two vtable calls on the object
// (slots 0x18 and 0x1C, a1 = word(self + 0x2C)) gate the work: a zero from the second returns at once, a zero from
// the first returns the second's answer. The object at self + 0x63C's slot 0x14 answers f0 (the step), the first
// answer's slot 0x50 answers f21 (the base). 0x23 steps are wrapped into [0, step) and fed to 0x088CC988 with
// (self, word(self + 0x30), 0, step, word(self + 0x5F0), word(self + 0x5F4), a2) and (f12 = wrapped, f13 = float of
// self + 0x3C + 0x28 * (step - 1)); its v0/v1 are stored back into +0x5F0/+0x5F4 (+0x5F8/+0x5FC for the first
// step). v0 = 1 at the end, with byte self + 0x635 set.

} // namespace
} // namespace new_batch_main_213_p55
} // namespace gt::game

#define NEW213(address, name, kind) GT_DECOMP(address, gt::game::new_batch_main_213_p55::name, gt::ReturnKind::kind)
NEW213(0x08BD75B4u, func_08BD75B4, Word);
