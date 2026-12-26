// New batch, main session 269: three long functions no file defines or registers, written by hand as structured C from
// `tools.disasm`. This is a draft batch, not yet verified by the differential gate: the synthetic gate could not run
// these before (their inputs must be real objects).
//
//   0x0890E900  the three-slice drawing routine of a scene object: three 0xD4-byte slices get their setup calls
//               (0x08AFB4B4), the count pair at source +0x18/+0x1C is halved, quartered and eighthed into the three
//               levels, an sret matrix is copied down from the frame, every slice is drawn twice (the virtual slot 0x3C
//               gets the clip values the frame holds) and the slices are destroyed through their vtables.
//   0x08924DB8  the constructor of a 0x2E8-byte object: the base at 0x08926D60, the fields up to +0x284, then 36
//               sub-object pairs (0x08B62344 allocates, a 0x0891Fxxx / 0x0892xxxx constructor fills) wired into
//               +0x250..+0x280.
//   0x08997034  the pair sequence of a scene object: the mode word at +0x12C picks one of the two section vectors at
//               +0x150; the two branches of the sequence are read forward (a2 byte zero) or backward through
//               vtable slots 0x84 / 0x54 into a temporary vector of float pairs, the tail is filled, the section is
//               rebuilt from groups of three pairs (0x089961E4 per pair, 0x08996CBC / 0x08995CB0 per group) and the
//               accumulator at +0x170 is summed.
#include "decomp_registry.hpp"
#include "gt/game/hot_common.hpp"
#include "guest_call.hpp"

#include <bit>
#include <cstdint>
#include <initializer_list>
#include <utility>

namespace gt::game {
namespace new_batch_main_269 {
namespace {

using namespace gt::game::hot;
using psprecomp::AllegrexContext;
using psprecomp::Runtime;
using u32 = std::uint32_t;
using s32 = std::int32_t;

// A guest call the way the compiler issues it: a0-a3 and t0-t3 are set from `arguments`, f12-f19 from `floats`, and
// afterwards v0 / v1 / f0 hold the callee's values (a callee that never writes v0 hands the caller's value on).
GuestResult call_keep(Runtime &rt, AllegrexContext &ctx, u32 target, std::initializer_list<u32> arguments = {},
                      std::initializer_list<float> floats = {}) {
    unsigned reg = 4u;
    for (const u32 argument : arguments) {
        if (reg <= 11u) ctx.gpr[reg++] = argument;
    }
    unsigned freg = 12u;
    for (const float argument : floats) {
        if (freg <= 19u) ctx.fpr[freg++] = argument;
    }
    const GuestResult result = call_guest(rt, ctx, target, arguments, floats);
    ctx.gpr[2] = result.v0;
    ctx.gpr[3] = result.v1;
    ctx.fpr[0] = result.f0;
    return result;
}
u32 call_set(Runtime &rt, AllegrexContext &ctx, u32 target, std::initializer_list<u32> arguments = {}) {
    return call_keep(rt, ctx, target, arguments).v0;
}
GuestResult call_setf(Runtime &rt, AllegrexContext &ctx, u32 target, std::initializer_list<u32> arguments,
                      std::initializer_list<float> floats) {
    return call_keep(rt, ctx, target, arguments, floats);
}
// `lw v1, 0(object); lw v0, slot(v1); jalr v0`: at the call v1 holds the table and v0 the target.
GuestResult call_virtual(Runtime &rt, AllegrexContext &ctx, u32 object, u32 slot, std::initializer_list<u32> arguments) {
    const u32 table = word(rt, object);
    const u32 target = word(rt, table + slot);
    ctx.gpr[3] = table;
    ctx.gpr[2] = target;
    return call_keep(rt, ctx, target, arguments);
}
// `lw v0, 0(object); lw v1, slot(v0); jalr v1`: at the call v0 holds the table and v1 the target.
GuestResult call_virtual_table_in_v0(Runtime &rt, AllegrexContext &ctx, u32 object, u32 slot,
                                     std::initializer_list<u32> arguments) {
    const u32 table = word(rt, object);
    const u32 target = word(rt, table + slot);
    ctx.gpr[2] = table;
    ctx.gpr[3] = target;
    return call_keep(rt, ctx, target, arguments);
}
// The null check the compiler puts before a guarded dereference: it reports and does not return, so the path keeps the
// null and faults right where the original faults.
void check_pointer(Runtime &rt, AllegrexContext &ctx, u32 pointer) {
    if (pointer == 0u) (void)call_set(rt, ctx, 0x08A5BB7Cu, {0x08CA42E0u});
}
// Allegrex `trunc.w.s`: toward zero; NaN and out of range give 0x7FFFFFFF.
s32 trunc_w_s(float value) {
    if (value < -2147483648.0f) return static_cast<std::int32_t>(0x80000000u);  // Allegrex saturates both ways
    if (!(value < 2147483648.0f)) return 0x7FFFFFFF;
    return static_cast<s32>(value);
}
// `(value + (value >>> 31)) >> 1`: the arithmetic halving the original does with srl/addu/sra.
s32 halve(s32 value) {
    return static_cast<s32>(static_cast<u32>(value) + (static_cast<u32>(value) >> 31u)) >> 1;
}
// `(value < 0 ? value : value + bias) >> shift` (addiu / movz / sra): the rounding toward zero the original uses.
s32 div_rounded(s32 value, s32 bias, unsigned shift) { return (value < 0 ? value : value + bias) >> shift; }

// s0-s7, fp and ra are callee-saved: the body sets them where the asm sets them (a callee may read them) and the
// caller's values come back.
class SavedRegisters {
public:
    explicit SavedRegisters(AllegrexContext &ctx) : ctx_(ctx) {
        for (unsigned i = 0u; i < 8u; ++i) saved_[i] = ctx.gpr[16u + i];
        fp_ = ctx.gpr[30];
        ra_ = ctx.gpr[31];
    }
    ~SavedRegisters() {
        for (unsigned i = 0u; i < 8u; ++i) ctx_.gpr[16u + i] = saved_[i];
        ctx_.gpr[30] = fp_;
        ctx_.gpr[31] = ra_;
    }
    SavedRegisters(const SavedRegisters &) = delete;
    SavedRegisters &operator=(const SavedRegisters &) = delete;

private:
    AllegrexContext &ctx_;
    u32 saved_[8];
    u32 fp_;
    u32 ra_;
};

// f20-f31 are callee-saved too: 0x0890E900 keeps its eight scratch floats there.
class SavedFpr {
public:
    explicit SavedFpr(AllegrexContext &ctx) : ctx_(ctx) {
        for (unsigned i = 0u; i < 12u; ++i) saved_[i] = ctx.fpr[20u + i];
    }
    ~SavedFpr() {
        for (unsigned i = 0u; i < 12u; ++i) ctx_.fpr[20u + i] = saved_[i];
    }
    SavedFpr(const SavedFpr &) = delete;
    SavedFpr &operator=(const SavedFpr &) = delete;

private:
    AllegrexContext &ctx_;
    float saved_[12];
};

// The graphics library's colour / light table and the view record the drawing routine reads (0x08CDD7F4: a pointer,
// its +4 and +0xC words are copied into the library's input block; +0x08C8A5E4: one float per slice).
constexpr u32 kViewRecord = 0x08CDD7F4u;
constexpr u32 kSliceTable = 0x08C8A5E4u;

// 0x0890E900 (a0 = the block whose floats at +4 / +8 / +0xC are read, a1 = the object the setup and teardown calls
// take): the three-slice drawing routine. The slices live in the frame at +0xF0, +0x1C4 and +0x298 (0xD4 bytes each);
// the halves / quarters / eighths of the count pair are passed to their setup calls; a 0x88-byte matrix the virtual
// slot 0x24 fills is copied to +0x68 and handed to 0x08B52578; each slice is set up (slot 0x18), given the clip values
// 0x0890E7DC draws with, closed (slot 0x3C) and drawn twice per slice (the virtual slot 0x3C and the library calls);
// finally 0x08AF2864 releases the source and every slice is destroyed through its vtable (slot 0). v0 = the last
// destructor's answer.

// The allocator the constructor below fills its sub-objects with.
constexpr u32 kAllocate = 0x08B62344u;
// The shared vtable of the small (8-byte) sub-objects, and the two other small ones.
constexpr u32 kSmallVtable = 0x08CC5E20u;
constexpr u32 kSmallVtable2 = 0x08CC5E40u;
constexpr u32 kSmallVtable3 = 0x08CC5E60u;

// 0x08997034 (a0 = the scene object, a1 = a pointer to the sequence object, a2 = the direction byte): reads the pair
// sequence behind *(a1) into a temporary vector of float pairs and rebuilds the section the mode word at +0x12C picks.
// *(a1) is asked for its length (vtable slot 0x7C); the direction byte 0 reads the pairs forward, anything else
// backward; the remaining pairs repeat the last (forward) or the first (backward) pair; the section vector at
// +0x150 + 12 * ((+0x12C ^ 4) >> 2 & 1) is grown to length / 9 groups of 36 bytes, every group takes four pairs
// (0x089961E4), is closed (0x08996CBC) and its measured value (0x08995CB0) is summed into the float at
// +0x170 + 4 * the same bit. An empty sequence only clears the section. v0 = 0x08996200's answer.

} // namespace
} // namespace new_batch_main_269
} // namespace gt::game

#define NEW269(address, name, kind) GT_DECOMP(address, gt::game::new_batch_main_269::name, gt::ReturnKind::kind)
