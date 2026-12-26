// Hot batch 204: thirty-nine-instruction functions no route reaches, written by hand from `tools.disasm` and verified by
// synthetic cases (calls that set up an argument or adjust the result, guarded tail calls, fills and copies, copy loops and calls that keep a0 in s0).
// No names: none has evidence.
#include "decomp_registry.hpp"
#include "gt/game/hot_common.hpp"
#include "guest_call.hpp"

#include <bit>
#include <cstdint>
#include <initializer_list>

namespace gt::game {
namespace hot_batch_204 {
namespace {

using namespace gt::game::hot;

std::uint32_t sext(std::uint32_t value, unsigned bits) {
    const unsigned shift = 32u - bits;
    return static_cast<std::uint32_t>(static_cast<std::int32_t>(value << shift) >> shift);
}
std::uint32_t sra(std::uint32_t value, unsigned bits) { return static_cast<std::uint32_t>(static_cast<std::int32_t>(value) >> bits); }
void jump(psprecomp::AllegrexContext &ctx, std::uint32_t target) { ctx.pc = target; }
// Allegrex `trunc.w.s`: toward zero; NaN and out of range give 0x7FFFFFFF.
std::int32_t trunc_w_s(float value) {
    if (value < -2147483648.0f) return static_cast<std::int32_t>(0x80000000u);  // Allegrex saturates both ways
    if (!(value < 2147483648.0f)) return 0x7FFFFFFF;
    return static_cast<std::int32_t>(value);
}
// A `jal` with the registers as they stand (the caller's frame already open); v0 / v1 / f0 back as the callee left them.
void call_here(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx, std::uint32_t target) {
    const GuestResult result = call_guest(rt, ctx, target, {}, {});
    ctx.gpr[2] = result.v0;
    ctx.gpr[3] = result.v1;
    ctx.fpr[0] = result.f0;
}

using u32 = std::uint32_t;
using s32 = std::int32_t;
// A `jal` with a0.. loaded from `arguments` first (the registers the original sets before it); v0 / v1 / f0 as the callee left them.
u32 call_args(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx, u32 target, std::initializer_list<u32> arguments) {
    unsigned reg = 4u;
    for (const u32 argument : arguments) {
        if (reg <= 11u) ctx.gpr[reg++] = argument;
    }
    call_here(rt, ctx, target);
    return ctx.gpr[2];
}
// A function-local static singleton: allocates `size` bytes (0x08B62344), constructs the object with `construct`, stores it at *a0 and
// stores at +4 the address of the static slot at `guard` + 8, filled once with `vtable` between the guard's acquire (0x08B6441C)
// and release (0x08B64494); the guard byte at `guard` says whether that already happened.
void new_with_static(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx, u32 size, u32 construct, u32 guard, u32 vtable) {
    const u32 out = ctx.gpr[4];
    const u32 slot = guard + 8u;
    GuestFrame frame(ctx, 0x10u);
    const u32 object = call_args(rt, ctx, 0x08B62344u, {size});
    call_args(rt, ctx, construct, {object});
    put(rt, out, object);
    const u32 initialised = sext(rt.memory().load8(guard), 8);
    ctx.gpr[3] = 0x08D70000u;
    ctx.gpr[2] = 0x08D70000u;
    ctx.gpr[5] = initialised;
    ctx.gpr[4] = guard;
    if (initialised == 0u) {
        const u32 acquired = call_args(rt, ctx, 0x08B6441Cu, {guard});
        ctx.gpr[5] = 0x08D70000u;
        ctx.gpr[4] = guard;
        if (acquired != 0u) {
            ctx.gpr[2] = vtable;
            put(rt, slot, vtable);
            call_args(rt, ctx, 0x08B64494u, {guard});
        }
    }
    put(rt, out + 4u, slot);
}
// Builds a heap over the 8-byte elements [a0, a1): from the last parent down to the root, `sift` is called with
// (first, index, count, &element) where the element's two words were copied to the frame (it is not called for fewer than two).
void make_heap_8(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx, u32 sift) {
    const u32 first = ctx.gpr[4];
    const u32 bytes = ctx.gpr[5] - first;
    GuestFrame frame(ctx, 0x30u);
    const s32 count = static_cast<s32>(sra(bytes, 3));
    ctx.gpr[5] = bytes;
    ctx.gpr[2] = count < 2 ? 1u : 0u;
    if (count < 2) return;
    const u32 less_two = static_cast<u32>(count) - 2u;
    const s32 parent = static_cast<s32>(sra(less_two + (less_two >> 31), 1));
    for (s32 index = parent; index >= 0; --index) {
        const u32 element = first + static_cast<u32>(index) * 8u;
        put(rt, frame.at(0u), word(rt, element));
        put(rt, frame.at(4u), word(rt, element + 4u));
        call_args(rt, ctx, sift, {first, static_cast<u32>(index), static_cast<u32>(count), frame.at(0u)});
    }
}

using u32 = std::uint32_t;
using s32 = std::int32_t;

// A guest call with the argument registers set like the original sets them before the jal (a0-a3, t0-t3 in order): what the callee
// does not take stays as the caller had it; v0 / v1 / f0 afterwards are the callee's.
u32 call_set(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx, u32 target, std::initializer_list<u32> arguments) {
    unsigned reg = 4u;
    for (const u32 argument : arguments) {
        if (reg <= 11u) ctx.gpr[reg++] = argument;
    }
    const GuestResult result = call_guest(rt, ctx, target, arguments, {});
    ctx.gpr[2] = result.v0;
    ctx.gpr[3] = result.v1;
    ctx.fpr[0] = result.f0;
    return result.v0;
}

// Where the prologue of a function stores a callee-saved register: `reg` 0-31 is a general register, 32-63 a floating one (32 + its number).
struct SavedSlot {
    unsigned reg;
    u32 offset;
};

// The callee-saved registers (s0-s7, fp, f20-f31) a function keeps values in, and the stores of its prologue: the rewrite stores them where the asm
// does (a callee can read the stack below its caller's frame), sets the registers as the asm does because callees can read them too, and gives
// the caller's values back when it returns.
class SavedRegisters {
public:
    SavedRegisters(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx, GuestFrame &frame, std::initializer_list<SavedSlot> slots) : ctx_(ctx) {
        for (unsigned i = 0; i < 8; ++i) gpr_[i] = ctx.gpr[16 + i];
        fp_ = ctx.gpr[30];
        for (unsigned i = 0; i < 12; ++i) fpr_[i] = ctx.fpr[20 + i];
        for (const SavedSlot &slot : slots) {
            if (slot.reg < 32u) put(rt, frame.at(slot.offset), ctx.gpr[slot.reg]);
            else put_float(rt, frame.at(slot.offset), ctx.fpr[slot.reg - 32u]);
        }
    }
    ~SavedRegisters() {
        for (unsigned i = 0; i < 8; ++i) ctx_.gpr[16 + i] = gpr_[i];
        ctx_.gpr[30] = fp_;
        for (unsigned i = 0; i < 12; ++i) ctx_.fpr[20 + i] = fpr_[i];
    }
    SavedRegisters(const SavedRegisters &) = delete;
    SavedRegisters &operator=(const SavedRegisters &) = delete;

private:
    psprecomp::AllegrexContext &ctx_;
    u32 gpr_[8];
    u32 fp_;
    float fpr_[12];
};

} // namespace

#define G ctx.gpr
#define load8(address) rt.memory().load8(address)
#define load16(address) rt.memory().load16(address)
#define store8(address, value) rt.memory().store8((address), static_cast<std::uint8_t>(value))
#define store16(address, value) rt.memory().store16((address), static_cast<std::uint16_t>(value))

// 0x088334D8: a handle chain through the frame: 0x088297A8 fills the slot, 0x088294D0 and 0x0885EDF8 make the handle, 0x088DA880 and
// 0x08A85B1C store its result in the slot; 0x08A5BAD8 releases the caller's owner when it is not the slot; 0x08A5B9EC closes the slot.
void func_088334D8(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; const std::uint32_t s2 = G[18]; { GuestFrame frame(ctx, 0x20u); G[18] = frame.at(4u); G[17] = G[4]; G[4] = G[18]; call_here(rt, ctx, 0x088297A8u); G[4] = 0x08C9A2F8u; G[16] = word(rt, frame.at(4u)); if (G[16] == 0u) call_here(rt, ctx, 0x08A5BB7Cu); G[4] = G[16]; call_here(rt, ctx, 0x088294D0u); G[16] = G[2]; G[4] = G[18]; call_here(rt, ctx, 0x08A5B9ECu); G[4] = G[16]; call_here(rt, ctx, 0x0885EDF8u); G[4] = G[2]; call_here(rt, ctx, 0x088DA880u); G[5] = G[2]; G[4] = frame.at(0u); call_here(rt, ctx, 0x08A85B1Cu); G[4] = G[17]; if (G[17] != frame.at(0u)) { G[5] = word(rt, frame.at(0u)); call_here(rt, ctx, 0x08A5BAD8u); } G[4] = frame.at(0u); call_here(rt, ctx, 0x08A5B9ECu); } G[16] = s0; G[17] = s1; G[18] = s2; }
// 0x08833E1C: the slot from 0x088297A8 goes through 0x088294D0 and 0x0885EDF8; 0x08A5B9EC closes the temp; 0x088D9EF8 makes the
// result that 0x08A97A6C stores in the slot; 0x08A5BAD8 releases the caller's owner when it is not the slot.
void func_08833E1C(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; const std::uint32_t s2 = G[18]; { GuestFrame frame(ctx, 0x20u); G[18] = frame.at(4u); G[17] = G[4]; G[4] = G[18]; call_here(rt, ctx, 0x088297A8u); G[4] = 0x08C9A2F8u; G[16] = word(rt, frame.at(4u)); if (G[16] == 0u) call_here(rt, ctx, 0x08A5BB7Cu); G[4] = G[16]; call_here(rt, ctx, 0x088294D0u); G[4] = G[2]; call_here(rt, ctx, 0x0885EDF8u); G[16] = G[2]; G[4] = G[18]; call_here(rt, ctx, 0x08A5B9ECu); G[4] = G[16]; call_here(rt, ctx, 0x088D9EF8u); G[5] = G[2]; G[4] = frame.at(0u); call_here(rt, ctx, 0x08A97A6Cu); G[4] = G[17]; if (G[17] != frame.at(0u)) { G[5] = word(rt, frame.at(0u)); call_here(rt, ctx, 0x08A5BAD8u); } G[4] = frame.at(0u); call_here(rt, ctx, 0x08A5B9ECu); } G[16] = s0; G[17] = s1; G[18] = s2; }
// 0x08833FCC: the slot from 0x088297A8 goes through 0x088294D0 and 0x08A5B9EC (temp closed), then 0x0885EDF8 and 0x088D698C; 0x08A85B1C
// stores the result in the slot; 0x08A5BAD8 releases the caller's owner when it is not the slot; 0x08A5B9EC closes the slot.
void func_08833FCC(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; const std::uint32_t s2 = G[18]; { GuestFrame frame(ctx, 0x20u); G[18] = frame.at(4u); G[17] = G[4]; G[4] = G[18]; call_here(rt, ctx, 0x088297A8u); G[4] = 0x08C9A2F8u; G[16] = word(rt, frame.at(4u)); if (G[16] == 0u) call_here(rt, ctx, 0x08A5BB7Cu); G[4] = G[16]; call_here(rt, ctx, 0x088294D0u); G[16] = G[2]; G[4] = G[18]; call_here(rt, ctx, 0x08A5B9ECu); G[4] = G[16]; call_here(rt, ctx, 0x0885EDF8u); G[4] = G[2]; call_here(rt, ctx, 0x088D698Cu); G[5] = G[2]; G[4] = frame.at(0u); call_here(rt, ctx, 0x08A85B1Cu); G[4] = G[17]; if (G[17] != frame.at(0u)) { G[5] = word(rt, frame.at(0u)); call_here(rt, ctx, 0x08A5BAD8u); } G[4] = frame.at(0u); call_here(rt, ctx, 0x08A5B9ECu); } G[16] = s0; G[17] = s1; G[18] = s2; }
// 0x08834068: the slot from 0x088297A8 goes through 0x088294D0 and 0x08A5B9EC (temp closed), then 0x0885EDF8 and 0x088D699C; 0x08A85B1C
// stores the result in the slot; 0x08A5BAD8 releases the caller's owner when it is not the slot; 0x08A5B9EC closes the slot.
void func_08834068(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; const std::uint32_t s2 = G[18]; { GuestFrame frame(ctx, 0x20u); G[18] = frame.at(4u); G[17] = G[4]; G[4] = G[18]; call_here(rt, ctx, 0x088297A8u); G[4] = 0x08C9A2F8u; G[16] = word(rt, frame.at(4u)); if (G[16] == 0u) call_here(rt, ctx, 0x08A5BB7Cu); G[4] = G[16]; call_here(rt, ctx, 0x088294D0u); G[16] = G[2]; G[4] = G[18]; call_here(rt, ctx, 0x08A5B9ECu); G[4] = G[16]; call_here(rt, ctx, 0x0885EDF8u); G[4] = G[2]; call_here(rt, ctx, 0x088D699Cu); G[5] = G[2]; G[4] = frame.at(0u); call_here(rt, ctx, 0x08A85B1Cu); G[4] = G[17]; if (G[17] != frame.at(0u)) { G[5] = word(rt, frame.at(0u)); call_here(rt, ctx, 0x08A5BAD8u); } G[4] = frame.at(0u); call_here(rt, ctx, 0x08A5B9ECu); } G[16] = s0; G[17] = s1; G[18] = s2; }
// 0x08841BD4: the slot from 0x088418B4 goes through 0x0884177C and 0x08A5B9EC (temp closed), then 0x0888EB9C and 0x0888FC14; 0x08A85B1C
// stores the result in the slot; 0x08A5BAD8 releases the caller's owner when it is not the slot; 0x08A5B9EC closes the slot.
void func_08841BD4(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; const std::uint32_t s2 = G[18]; { GuestFrame frame(ctx, 0x20u); G[18] = frame.at(4u); G[17] = G[4]; G[4] = G[18]; call_here(rt, ctx, 0x088418B4u); G[4] = 0x08C9C584u; G[16] = word(rt, frame.at(4u)); if (G[16] == 0u) call_here(rt, ctx, 0x08A5BB7Cu); G[4] = G[16]; call_here(rt, ctx, 0x0884177Cu); G[16] = G[2]; G[4] = G[18]; call_here(rt, ctx, 0x08A5B9ECu); G[4] = G[16]; call_here(rt, ctx, 0x0888EB9Cu); G[4] = G[2]; call_here(rt, ctx, 0x0888FC14u); G[5] = G[2]; G[4] = frame.at(0u); call_here(rt, ctx, 0x08A85B1Cu); G[4] = G[17]; if (G[17] != frame.at(0u)) { G[5] = word(rt, frame.at(0u)); call_here(rt, ctx, 0x08A5BAD8u); } G[4] = frame.at(0u); call_here(rt, ctx, 0x08A5B9ECu); } G[16] = s0; G[17] = s1; G[18] = s2; }
// 0x088578B0: the slot from 0x088547C4 goes through 0x08854678 and 0x088A6608; 0x08A5B9EC closes the temp; 0x08932598 makes the
// value that 0x08A97A6C stores in the slot; 0x08A5BAD8 releases the caller's owner when it is not the slot; 0x08A5B9EC closes the slot.
void func_088578B0(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; const std::uint32_t s2 = G[18]; { GuestFrame frame(ctx, 0x20u); G[18] = frame.at(4u); G[17] = G[4]; G[4] = G[18]; call_here(rt, ctx, 0x088547C4u); G[4] = 0x08C9E188u; G[16] = word(rt, frame.at(4u)); if (G[16] == 0u) call_here(rt, ctx, 0x08A5BB7Cu); G[4] = G[16]; call_here(rt, ctx, 0x08854678u); G[4] = G[2]; call_here(rt, ctx, 0x088A6608u); G[16] = G[2]; G[4] = G[18]; call_here(rt, ctx, 0x08A5B9ECu); G[4] = G[16]; call_here(rt, ctx, 0x08932598u); G[5] = G[2]; G[4] = frame.at(0u); call_here(rt, ctx, 0x08A97A6Cu); G[4] = G[17]; if (G[17] != frame.at(0u)) { G[5] = word(rt, frame.at(0u)); call_here(rt, ctx, 0x08A5BAD8u); } G[4] = frame.at(0u); call_here(rt, ctx, 0x08A5B9ECu); } G[16] = s0; G[17] = s1; G[18] = s2; }
// 0x088315AC: the slot from 0x088297A8 goes through 0x088294D0 and 0x08A5B9EC (temp closed), then 0x0885EDEC, and 0x088D5D98 on the
// handle + 4; 0x08A85B1C stores the result in the slot; 0x08A5BAD8 releases the caller's owner when it is not the slot.
void func_088315AC(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; const std::uint32_t s2 = G[18]; { GuestFrame frame(ctx, 0x20u); G[18] = frame.at(4u); G[17] = G[4]; G[4] = G[18]; call_here(rt, ctx, 0x088297A8u); G[4] = 0x08C9A2F8u; G[16] = word(rt, frame.at(4u)); if (G[16] == 0u) call_here(rt, ctx, 0x08A5BB7Cu); G[4] = G[16]; call_here(rt, ctx, 0x088294D0u); G[16] = G[2]; G[4] = G[18]; call_here(rt, ctx, 0x08A5B9ECu); G[4] = G[16]; call_here(rt, ctx, 0x0885EDECu); G[4] = G[2] + 4u; call_here(rt, ctx, 0x088D5D98u); G[5] = G[2]; G[4] = frame.at(0u); call_here(rt, ctx, 0x08A85B1Cu); G[4] = G[17]; if (G[17] != frame.at(0u)) { G[5] = word(rt, frame.at(0u)); call_here(rt, ctx, 0x08A5BAD8u); } G[4] = frame.at(0u); call_here(rt, ctx, 0x08A5B9ECu); } G[16] = s0; G[17] = s1; G[18] = s2; }
// 0x088345D4: the slot from 0x088297A8 goes through 0x088294D0 and 0x08A5B9EC (temp closed), then 0x0885EDF8 and 0x088DA460; the float
// that 0x088DA460 returns is the argument (f12) of 0x08A87EEC, which takes the slot; 0x08A5BAD8 releases the owner when it is not the slot.
void func_088345D4(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; const std::uint32_t s2 = G[18]; { GuestFrame frame(ctx, 0x20u); G[18] = frame.at(4u); G[17] = G[4]; G[4] = G[18]; call_here(rt, ctx, 0x088297A8u); G[4] = 0x08C9A2F8u; G[16] = word(rt, frame.at(4u)); if (G[16] == 0u) call_here(rt, ctx, 0x08A5BB7Cu); G[4] = G[16]; call_here(rt, ctx, 0x088294D0u); G[16] = G[2]; G[4] = G[18]; call_here(rt, ctx, 0x08A5B9ECu); G[4] = G[16]; call_here(rt, ctx, 0x0885EDF8u); G[4] = G[2]; call_here(rt, ctx, 0x088DA460u); ctx.fpr[12] = ctx.fpr[0]; G[4] = frame.at(0u); call_here(rt, ctx, 0x08A87EECu); G[4] = G[17]; if (G[17] != frame.at(0u)) { G[5] = word(rt, frame.at(0u)); call_here(rt, ctx, 0x08A5BAD8u); } G[4] = frame.at(0u); call_here(rt, ctx, 0x08A5B9ECu); } G[16] = s0; G[17] = s1; G[18] = s2; }
// 0x08856E5C: a float-returning chain in a 0x30-byte frame (f20 saved): the slot from 0x088547C4 goes through 0x08854678 and 0x088A5AA0,
// whose float (kept in f20) is the argument (f12) of 0x08A87EEC that takes the slot; 0x08A5B9EC closes the temp; the owner is released
// by 0x08A5BAD8 when it is not the slot.
void func_08856E5C(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; const std::uint32_t s2 = G[18]; { GuestFrame frame(ctx, 0x30u); G[18] = frame.at(4u); G[17] = G[4]; G[4] = G[18]; put_float(rt, frame.at(0x20u), ctx.fpr[20]); call_here(rt, ctx, 0x088547C4u); G[4] = 0x08C9E188u; G[16] = word(rt, frame.at(4u)); if (G[16] == 0u) call_here(rt, ctx, 0x08A5BB7Cu); G[4] = G[16]; call_here(rt, ctx, 0x08854678u); G[4] = G[2]; call_here(rt, ctx, 0x088A5AA0u); ctx.fpr[20] = ctx.fpr[0]; G[4] = G[18]; call_here(rt, ctx, 0x08A5B9ECu); G[4] = frame.at(0u); ctx.fpr[12] = ctx.fpr[20]; call_here(rt, ctx, 0x08A87EECu); G[4] = G[17]; if (G[17] != frame.at(0u)) { G[5] = word(rt, frame.at(0u)); call_here(rt, ctx, 0x08A5BAD8u); } G[4] = frame.at(0u); call_here(rt, ctx, 0x08A5B9ECu); ctx.fpr[20] = float_at(rt, frame.at(0x20u)); } G[16] = s0; G[17] = s1; G[18] = s2; }
// With the object at +0x14: f12 = the float at +0x28 after 0x08A3A4CC, then 0x08ABCA10 (positive) or 0x08ABC958 (else, f12 = the
// original f12) answers the handle stored at +0x18. f12 / f13 carry the extent and the original scale.
// 0x088A5DB8: a0 is a pointer to a record pointer. 0x088A579C on the record: when it answers 0, 0x088A5D50 runs on the record and the
// call is owned; 0x0892F95C(record->+0x4C0, 0x1A, a1) answers two words; an owned call then closes with 0x088A5748. Answers 1 unless both
// words are -1.
void func_088A5DB8(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; const std::uint32_t s2 = G[18]; const std::uint32_t s3 = G[19]; { GuestFrame frame(ctx, 0x20u); G[19] = 0u; G[18] = G[4]; G[16] = G[5]; G[4] = word(rt, G[4]); call_here(rt, ctx, 0x088A579Cu); if (G[2] != 0u) G[2] = word(rt, G[18]); else { G[4] = word(rt, G[18]); G[19] = 1u; call_here(rt, ctx, 0x088A5D50u); G[2] = word(rt, G[18]); } G[6] = G[16]; G[5] = 0x1Au; G[4] = word(rt, G[2] + 0x4C0u); call_here(rt, ctx, 0x0892F95Cu); G[16] = G[2]; G[17] = G[3]; if (G[19] != 0u) { G[4] = word(rt, G[18]); call_here(rt, ctx, 0x088A5748u); } G[3] = 0xFFFFFFFFu; G[2] = 0u; if (G[16] != G[3] || G[17] != G[3]) G[2] = 1u; } G[16] = s0; G[17] = s1; G[18] = s2; G[19] = s3; }
// Initialises the object: vtable 0x08CD6FC8, 0xC8 at +0x2C, 1.0 at +0x34 and +0x38, zeroes elsewhere up to +0x44, then its two
// 16-byte sub-objects at +4 and +0x14 (0x08AD7CA0 each, their first word cleared afterwards).
// 0x089C95D4 (a0 = an object): vtable 0x08CBB888, its +0x14 sub-object's slots cleared around 0x08C012FC, 0x089C946C on the
// object, 0x08C01C34 on +0x48, releases at +0x40, +0x3C and +0x38, 0x08C00980 on +0x30 and 0x08C012FC once more;
// 0x08A780B0(object) finishes.
void func_089C95D4(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; { GuestFrame frame(ctx, 0x10u); G[2] = 0x08CBB888u; G[17] = G[4] + 0x14u; G[16] = G[4]; put(rt, G[4], G[2]); G[4] = G[17]; G[5] = word(rt, G[17] + 8u); call_here(rt, ctx, 0x08C012FCu); G[2] = G[16] + 0x18u; put(rt, G[17] + 0x10u, G[2]); G[4] = G[16]; put(rt, G[17] + 0xCu, G[2]); put(rt, G[17] + 8u, 0u); put(rt, G[17] + 0x14u, 0u); call_here(rt, ctx, 0x089C946Cu); G[4] = G[16] + 0x48u; G[5] = word(rt, G[4] + 8u); call_here(rt, ctx, 0x08C01C34u); G[4] = G[16] + 0x40u; call_here(rt, ctx, 0x08A5B9ECu); G[4] = G[16] + 0x3Cu; call_here(rt, ctx, 0x08A5B9ECu); G[4] = G[16] + 0x38u; call_here(rt, ctx, 0x08A5B9ECu); G[4] = G[16] + 0x30u; call_here(rt, ctx, 0x08C00980u); G[5] = word(rt, G[17] + 8u); G[4] = G[17]; call_here(rt, ctx, 0x08C012FCu); G[4] = G[16]; } G[16] = s0; G[17] = s1; jump(ctx, 0x08A780B0u); }
// 0x089D60F4 (a0 = an object): 0x089D5DF4(&record) fills the frame, the object at the frame's +0 (asserted non-null) lends
// its +0x24 word (or 0 when that word's +4 is 0) through the frame's +4 on to 0x08A76AAC(frame + 8, frame + 4); the replaced
// holder and the temporaries are released afterwards.
void func_089D60F4(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; const std::uint32_t s2 = G[18]; { GuestFrame frame(ctx, 0x20u); G[18] = G[4]; G[4] = frame.at(0u); G[17] = frame.at(8u); call_here(rt, ctx, 0x089D5DF4u); G[4] = 0x08CA6E2Cu; G[16] = word(rt, frame.at(0u)); if (G[16] == 0u) call_here(rt, ctx, 0x08A5BB7Cu); G[3] = word(rt, G[16] + 0x24u); G[5] = frame.at(4u); G[4] = G[17]; if (G[3] != 0u) { G[2] = word(rt, G[3] + 4u); if (G[2] == 0u) G[3] = 0u; } put(rt, frame.at(4u), G[3]); call_here(rt, ctx, 0x08A76AACu); G[4] = G[18]; if (G[18] != G[17]) { G[5] = word(rt, frame.at(8u)); call_here(rt, ctx, 0x08A5BAD8u); } G[4] = G[17]; call_here(rt, ctx, 0x08A5B9ECu); G[4] = frame.at(0u); call_here(rt, ctx, 0x08A5B9ECu); } G[16] = s0; G[17] = s1; G[18] = s2; }
// Counts down from (0x08A008BC of the list owner at +0x124) - 1 over the owner's chain (first node at owner + 0xF8, next by
// 0x08965BCC), skipping nodes whose flags (+0xE0) have 0x1000; the answer is the position of the first remaining node for which
// 0x089660E8 answers 0 at a position <= a1 (nodes at a position > a1 only count down); -1 when none or no owner.
// 0x08A14650: when a2 > 0, the method at +0x3C of the object at word(a3) is called on that object (flag = its v0 != 0, else 1);
// 0x08A14610 fills a stack slot with the handle (a1 = mode), 0x08A14374 takes the handle and the flag, and 0x08A5B9EC releases the slot.
void func_08A14650(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; const std::uint32_t s2 = G[18]; { GuestFrame frame(ctx, 0x20u); G[18] = 1u; G[17] = G[5]; if (static_cast<std::int32_t>(G[6]) > 0) { G[16] = word(rt, G[7]); G[4] = 0x08CA9A08u; if (G[16] == 0u) call_here(rt, ctx, 0x08A5BB7Cu); G[3] = word(rt, G[16]); G[2] = word(rt, G[3] + 0x3Cu); G[4] = G[16]; call_here(rt, ctx, G[2]); G[18] = G[2] != 0u ? 1u : 0u; } G[4] = frame.at(0u); G[5] = G[17]; call_here(rt, ctx, 0x08A14610u); G[16] = word(rt, frame.at(0u)); G[4] = 0x08CA9A6Cu; if (G[16] == 0u) call_here(rt, ctx, 0x08A5BB7Cu); G[4] = G[16]; G[5] = G[18]; call_here(rt, ctx, 0x08A14374u); G[4] = frame.at(0u); call_here(rt, ctx, 0x08A5B9ECu); } G[16] = s0; G[17] = s1; G[18] = s2; }
// 0x08A238A8: for the owner at +0x5C (when set): 0x08ABB72C with f12 = +0x74, 0x08ABB6D4 with f12 = +0x78 and f13 = +0x7C, then
// 0x08ABB6A4 with +0x70 truncated to an integer. The same with +0x60, +0x80, +0x84, +0x88 (its last call is a tail jump).
void func_08A238A8(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; { GuestFrame frame(ctx, 0x10u); G[16] = G[4]; G[2] = word(rt, G[4] + 0x5Cu); G[4] = G[2]; if (G[2] != 0u) { ctx.fpr[12] = float_at(rt, G[16] + 0x74u); call_here(rt, ctx, 0x08ABB72Cu); G[4] = word(rt, G[16] + 0x5Cu); ctx.fpr[13] = float_at(rt, G[16] + 0x7Cu); ctx.fpr[12] = float_at(rt, G[16] + 0x78u); call_here(rt, ctx, 0x08ABB6D4u); ctx.fpr[0] = float_at(rt, G[16] + 0x70u); G[4] = word(rt, G[16] + 0x5Cu); G[5] = trunc_w_s(ctx.fpr[0]); ctx.fpr[0] = std::bit_cast<float>(G[5]); call_here(rt, ctx, 0x08ABB6A4u); } G[2] = word(rt, G[16] + 0x60u); G[4] = G[2]; if (G[2] == 0u) { G[16] = s0; return; } ctx.fpr[12] = float_at(rt, G[16] + 0x80u); call_here(rt, ctx, 0x08ABB72Cu); G[4] = word(rt, G[16] + 0x60u); ctx.fpr[12] = float_at(rt, G[16] + 0x84u); ctx.fpr[13] = float_at(rt, G[16] + 0x88u); call_here(rt, ctx, 0x08ABB6D4u); ctx.fpr[0] = float_at(rt, G[16] + 0x70u); G[4] = word(rt, G[16] + 0x60u); G[5] = trunc_w_s(ctx.fpr[0]); ctx.fpr[0] = std::bit_cast<float>(G[5]); } G[16] = s0; jump(ctx, 0x08ABB6A4u); }
// 0x08A33BD4: 0x08A33604 fills a stack slot with an object; its +0x14 part goes to 0x08B1B668 (v0, v1 kept), the object is
// released with 0x08A5B9EC, then 0x08A83160 takes the stack slot with v0 and v1. Last, 0x08A5BAD8 (when a0 differs from the
// slot) and 0x08A5B9EC release the slot.
void func_08A33BD4(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; const std::uint32_t s2 = G[18]; const std::uint32_t s3 = G[19]; { GuestFrame frame(ctx, 0x30u); G[19] = frame.at(4u); G[18] = G[4]; G[4] = G[19]; call_here(rt, ctx, 0x08A33604u); G[4] = 0x08CACCECu; G[16] = word(rt, frame.at(4u)); if (G[16] == 0u) call_here(rt, ctx, 0x08A5BB7Cu); G[4] = G[16] + 0x14u; call_here(rt, ctx, 0x08B1B668u); G[16] = G[2]; G[17] = G[3]; G[4] = G[19]; call_here(rt, ctx, 0x08A5B9ECu); G[4] = frame.at(0u); G[6] = G[16]; G[7] = G[17]; call_here(rt, ctx, 0x08A83160u); G[4] = G[18]; if (G[18] != frame.at(0u)) { G[5] = word(rt, frame.at(0u)); call_here(rt, ctx, 0x08A5BAD8u); } G[4] = frame.at(0u); call_here(rt, ctx, 0x08A5B9ECu); } G[16] = s0; G[17] = s1; G[18] = s2; G[19] = s3; }
// 0x08A3AC40: scale (f20) = 0.0, or the result of the method at +0x54 of the object at word(a3) when a2 > 0. 0x08A3A9D0 (a1 as it
// came in) fills a stack slot with an object, 0x08A3A4CC takes that object with the scale in f12, and 0x08A5B9EC releases the slot.
// f20 is restored on exit.
void func_08A3AC40(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; { GuestFrame frame(ctx, 0x30u); G[17] = G[5]; put_float(rt, frame.at(0x20u), ctx.fpr[20]); ctx.fpr[20] = 0.0f; if (static_cast<std::int32_t>(G[6]) > 0) { G[16] = word(rt, G[7]); G[4] = 0x08CAD518u; if (G[16] == 0u) call_here(rt, ctx, 0x08A5BB7Cu); G[3] = word(rt, G[16]); G[2] = word(rt, G[3] + 0x54u); G[4] = G[16]; call_here(rt, ctx, G[2]); ctx.fpr[20] = ctx.fpr[0]; } G[4] = frame.at(0u); G[5] = G[17]; call_here(rt, ctx, 0x08A3A9D0u); G[16] = word(rt, frame.at(0u)); G[4] = 0x08CAD544u; if (G[16] == 0u) call_here(rt, ctx, 0x08A5BB7Cu); ctx.fpr[12] = ctx.fpr[20]; G[4] = G[16]; call_here(rt, ctx, 0x08A3A4CCu); G[4] = frame.at(0u); call_here(rt, ctx, 0x08A5B9ECu); ctx.fpr[20] = float_at(rt, frame.at(0x20u)); } G[16] = s0; G[17] = s1; }
// 0x08A738A8: f20 = (float) the signed half at a0 + 0x14. The object at word(a3) gets its method at +0x38 called (its v0 is an int);
// 0x08B67720 takes f12 = f20 and f13 = (float) v0; the truncated f0 is the value for 0x08A85B1C (stack slot), then 0x08A5BAD8 when a1
// differs from the slot, and 0x08A5B9EC releases the slot. f20 is restored on exit.
void func_08A738A8(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; { GuestFrame frame(ctx, 0x30u); G[17] = G[5]; put_float(rt, frame.at(0x20u), ctx.fpr[20]); G[4] = sext(load16(G[4] + 0x14u), 16); G[16] = word(rt, G[7]); ctx.fpr[0] = std::bit_cast<float>(G[4]); G[4] = 0x08CB0BA8u; ctx.fpr[20] = static_cast<float>(static_cast<std::int32_t>(std::bit_cast<std::uint32_t>(ctx.fpr[0]))); if (G[16] == 0u) call_here(rt, ctx, 0x08A5BB7Cu); G[3] = word(rt, G[16]); G[2] = word(rt, G[3] + 0x38u); G[4] = G[16]; call_here(rt, ctx, G[2]); ctx.fpr[0] = std::bit_cast<float>(G[2]); ctx.fpr[12] = ctx.fpr[20]; ctx.fpr[13] = static_cast<float>(static_cast<std::int32_t>(G[2])); call_here(rt, ctx, 0x08B67720u); G[5] = trunc_w_s(ctx.fpr[0]); ctx.fpr[0] = std::bit_cast<float>(G[5]); G[4] = frame.at(0u); call_here(rt, ctx, 0x08A85B1Cu); G[4] = G[17]; if (G[17] != frame.at(0u)) { G[5] = word(rt, frame.at(0u)); call_here(rt, ctx, 0x08A5BAD8u); } G[4] = frame.at(0u); call_here(rt, ctx, 0x08A5B9ECu); ctx.fpr[20] = float_at(rt, frame.at(0x20u)); } G[16] = s0; G[17] = s1; }
// 0x08A83824: the object at word(a3) gets its method at +0x40 called (reported by 0x08A5BB7C when 0); 0x08A97A6C gets a0 = a stack slot,
// a1 = 1 when the result equals word(a0 + 0x18) and (v1 of that call) ^ word(a0 + 0x1C) is 0, else 0. Then 0x08A5BAD8 when a1
// differs from the slot, and 0x08A5B9EC releases the slot.
void func_08A83824(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; const std::uint32_t s2 = G[18]; const std::uint32_t s3 = G[19]; { GuestFrame frame(ctx, 0x30u); G[16] = word(rt, G[7]); G[17] = G[5]; G[18] = word(rt, G[4] + 0x18u); G[19] = word(rt, G[4] + 0x1Cu); G[4] = 0x08CB168Cu; if (G[16] == 0u) call_here(rt, ctx, 0x08A5BB7Cu); G[3] = word(rt, G[16]); G[2] = word(rt, G[3] + 0x40u); G[4] = G[16]; call_here(rt, ctx, G[2]); G[6] = G[3] ^ G[19]; G[4] = frame.at(0u); G[5] = 0u; if (G[2] == G[18]) G[5] = G[6] < 1u ? 1u : 0u; call_here(rt, ctx, 0x08A97A6Cu); G[4] = G[17]; if (G[17] != frame.at(0u)) { G[5] = word(rt, frame.at(0u)); call_here(rt, ctx, 0x08A5BAD8u); } G[4] = frame.at(0u); call_here(rt, ctx, 0x08A5B9ECu); } G[16] = s0; G[17] = s1; G[18] = s2; G[19] = s3; }
// 0x08A9661C: f20 = (float) the signed byte at a0 + 0x14. The object at word(a3) gets its method at +0x34 called (reported by 0x08A5BB7C
// when 0); 0x08B67720 takes f12 = f20 and f13 = (float) v0; the truncated f0 is the value for 0x08A85B1C (stack slot), then 0x08A5BAD8
// when a1 differs from the slot, and 0x08A5B9EC releases the slot. f20 is restored on exit.
void func_08A9661C(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; { GuestFrame frame(ctx, 0x30u); G[17] = G[5]; put_float(rt, frame.at(0x20u), ctx.fpr[20]); G[4] = sext(load8(G[4] + 0x14u), 8); G[16] = word(rt, G[7]); ctx.fpr[0] = std::bit_cast<float>(G[4]); G[4] = 0x08CB21E8u; ctx.fpr[20] = static_cast<float>(static_cast<std::int32_t>(std::bit_cast<std::uint32_t>(ctx.fpr[0]))); if (G[16] == 0u) call_here(rt, ctx, 0x08A5BB7Cu); G[3] = word(rt, G[16]); G[2] = word(rt, G[3] + 0x34u); G[4] = G[16]; call_here(rt, ctx, G[2]); ctx.fpr[0] = std::bit_cast<float>(G[2]); ctx.fpr[12] = ctx.fpr[20]; ctx.fpr[13] = static_cast<float>(static_cast<std::int32_t>(G[2])); call_here(rt, ctx, 0x08B67720u); G[5] = trunc_w_s(ctx.fpr[0]); ctx.fpr[0] = std::bit_cast<float>(G[5]); G[4] = frame.at(0u); call_here(rt, ctx, 0x08A85B1Cu); G[4] = G[17]; if (G[17] != frame.at(0u)) { G[5] = word(rt, frame.at(0u)); call_here(rt, ctx, 0x08A5BAD8u); } G[4] = frame.at(0u); call_here(rt, ctx, 0x08A5B9ECu); ctx.fpr[20] = float_at(rt, frame.at(0x20u)); } G[16] = s0; G[17] = s1; }
// 0x08AB0788: f20 = (float) the unsigned half at a0 + 0x14. The object at word(a3) gets its method at +0x48 called (reported by 0x08A5BB7C
// when 0); 0x08B67720 takes f12 = f20 and f13 = (float) v0; the truncated f0 is the value for 0x08A85B1C (stack slot), then 0x08A5BAD8
// when a1 differs from the slot, and 0x08A5B9EC releases the slot. f20 is restored on exit.
void func_08AB0788(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; { GuestFrame frame(ctx, 0x30u); G[17] = G[5]; put_float(rt, frame.at(0x20u), ctx.fpr[20]); G[4] = load16(G[4] + 0x14u); G[16] = word(rt, G[7]); ctx.fpr[0] = std::bit_cast<float>(G[4]); G[4] = 0x08CB3A78u; ctx.fpr[20] = static_cast<float>(static_cast<std::int32_t>(std::bit_cast<std::uint32_t>(ctx.fpr[0]))); if (G[16] == 0u) call_here(rt, ctx, 0x08A5BB7Cu); G[3] = word(rt, G[16]); G[2] = word(rt, G[3] + 0x48u); G[4] = G[16]; call_here(rt, ctx, G[2]); ctx.fpr[0] = std::bit_cast<float>(G[2]); ctx.fpr[12] = ctx.fpr[20]; ctx.fpr[13] = static_cast<float>(static_cast<std::int32_t>(G[2])); call_here(rt, ctx, 0x08B67720u); G[5] = trunc_w_s(ctx.fpr[0]); ctx.fpr[0] = std::bit_cast<float>(G[5]); G[4] = frame.at(0u); call_here(rt, ctx, 0x08A85B1Cu); G[4] = G[17]; if (G[17] != frame.at(0u)) { G[5] = word(rt, frame.at(0u)); call_here(rt, ctx, 0x08A5BAD8u); } G[4] = frame.at(0u); call_here(rt, ctx, 0x08A5B9ECu); ctx.fpr[20] = float_at(rt, frame.at(0x20u)); } G[16] = s0; G[17] = s1; }
// 0x08AC87E4: runs the start-up sequence of a 0x08CFFF98 flag: the flag word at 0x08CFFF9C is read and cleared, 0x08B1B99C runs, and
// while the flag byte at 0x08CFFF98 is 0, 0x08B2EFDC is called with -1 until it is set; then 0x08AEB954, 0x08AD9784 with the
// result, 0x08AD9404, and 0x08B2EE2C on the three strings at 0x08CFFF30, 0x08CFFF44 and 0x08CFFF58 (the last one left in a0). Its
// last call is a tail jump. s0 and s1 are set to 0x08D00000 while it runs and restored after.
void func_08AC87E4(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; { GuestFrame frame(ctx, 0x10u); G[2] = 0x08D00000u; G[17] = 0x08D00000u; G[16] = 0x08D00000u; G[4] = word(rt, 0x08CFFF9Cu); store8(0x08CFFF99u, 0u); call_here(rt, ctx, 0x08B1B99Cu); G[2] = load8(0x08CFFF98u); put(rt, 0x08CFFF9Cu, 0u); if (G[2] == 0u) { G[4] = 0xFFFFFFFFu; do { G[5] = 0xFFFFFFFFu; call_here(rt, ctx, 0x08B2EFDCu); G[4] = load8(0x08CFFF98u); if (G[4] != 0u) break; G[4] = 0xFFFFFFFFu; } while (true); } call_here(rt, ctx, 0x08AEB954u); G[4] = G[2]; call_here(rt, ctx, 0x08AD9784u); call_here(rt, ctx, 0x08AD9404u); G[4] = 0x08CFFF30u; call_here(rt, ctx, 0x08B2EE2Cu); G[4] = 0x08CFFF44u; call_here(rt, ctx, 0x08B2EE2Cu); G[4] = 0x08CFFF58u; } G[16] = s0; G[17] = s1; jump(ctx, 0x08B2EE2Cu); }
// 0x08B01154: v0 = the signed half at a0 + 4. When it is negative the function returns. Otherwise it fills the 0x30-byte stack block from the
// record at a1 (word(a1 + 0x60) + 7 * 12 * half, with a1 + 0x60 as the second pointer), then walks the list from v0: each node's half at +0x52
// (sign-extended) clears its byte at +0x51, the next node is word(a1 + 0x60) + 84 * half, and the walk stops at a node that is 0 or returns when
// the half is negative.
void func_08B01154(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { G[2] = sext(load16(G[4] + 4u), 16); { GuestFrame frame(ctx, 0x30u); G[6] = G[5]; if (static_cast<std::int32_t>(G[2]) < 0) return; G[3] = G[2] << 4; G[2] <<= 2; G[4] = word(rt, G[5] + 0x60u); G[3] -= G[2]; G[2] = G[3] << 3; G[2] -= G[3]; G[5] = word(rt, frame.at(0u)); G[4] += G[2]; G[6] += 0x60u; G[2] = G[4]; put(rt, frame.at(0x20u), G[5]); put(rt, frame.at(0xCu), 0u); put(rt, frame.at(8u), G[4]); put(rt, frame.at(4u), G[6]); put(rt, frame.at(0x10u), G[5]); put(rt, frame.at(0x14u), G[6]); put(rt, frame.at(0x18u), G[4]); put(rt, frame.at(0x1Cu), 0u); put(rt, frame.at(0x24u), G[6]); put(rt, frame.at(0x28u), G[4]); put(rt, frame.at(0x2Cu), 0u); while (G[2] != 0u) { G[5] = sext(load16(G[2] + 0x52u), 16); store8(G[2] + 0x51u, 0u); G[3] = G[5] << 2; G[2] = G[5] << 4; G[2] -= G[3]; G[4] = G[2] << 3; G[4] -= G[2]; if (static_cast<std::int32_t>(G[5]) < 0) return; G[2] = word(rt, G[6]); G[2] += G[4]; } } }
void func_08B3209C(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; { GuestFrame frame(ctx, 0x30u); G[6] = 8u; G[17] = G[4]; G[4] = frame.at(8u); G[16] = G[5] + 0xCu; G[2] = word(rt, G[5]); G[5] += 4u; put(rt, frame.at(8u), 0u); put(rt, frame.at(4u), G[2]); put(rt, frame.at(0xCu), 0u); put(rt, frame.at(0x10u), 0u); put(rt, frame.at(0x14u), 0u); put(rt, frame.at(0x18u), 0u); put(rt, frame.at(0u), 0u); call_here(rt, ctx, 0x08B7C830u); G[2] = frame.at(0x10u); G[3] = (load8(G[16]) | (load8(G[16] + 1u) << 8) | (load8(G[16] + 2u) << 16) | (load8(G[16] + 3u) << 24)); G[6] = load8(G[16] + 5u); G[5] = load8(G[16] + 4u); put(rt, G[17] + 8u, 0u); G[4] = frame.at(0u); store8(G[2], G[3]); store8(G[2] + 1u, G[3] >> 8); store8(G[2] + 2u, G[3] >> 16); store8(G[2] + 3u, G[3] >> 24); store8(frame.at(0x14u), G[5]); store8(frame.at(0x15u), G[6]); put(rt, frame.at(0x18u), 0u); call_here(rt, ctx, 0x08C7AEE0u); G[2] >>= 31; G[2] ^= 1u; } G[16] = s0; G[17] = s1; }
void func_08B85CB8(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; const std::uint32_t s2 = G[18]; { GuestFrame frame(ctx, 0x10u); G[2] = 0x08CB6FE0u; G[3] = G[4] + 0x3Cu; G[18] = G[4]; put(rt, G[4], G[2]); if (G[3] != 0u) { G[2] = G[4] + 0xA4u; G[16] = G[4] + 0xA0u; G[17] = 0x1Au; if (G[3] != G[2]) { for (;;) { G[2] = word(rt, G[16]); G[4] = G[2]; if (G[2] != 0u) call_here(rt, ctx, 0x08A5B930u); G[17] -= 1u; const bool z = G[17] == 0u; G[16] -= 4u; if (z) break; } } } G[4] = word(rt, G[18] + 0x38u); if (G[4] != 0u) call_here(rt, ctx, 0x08A5B930u); G[4] = G[18]; } G[16] = s0; G[17] = s1; G[18] = s2; jump(ctx, 0x08A7D4E4u); }
// Deleting destructor: the element block (begin at +0x14, end of storage at +0x1C) is released with the range helper 0x08C351DC and
// freed when it exists, the vtable goes 0x08CD5E80 -> 0x08CD5E30, the member at +0xC and the base part are released, and the
// 0x20-byte object is freed (0x08A5BC54, align 4).
void func_08BB8FA8(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; const std::uint32_t s2 = G[18]; const std::uint32_t s3 = G[19]; { GuestFrame frame(ctx, 0x20u); G[2] = 0x08CC3B30u; G[16] = G[4]; put(rt, G[4], G[2]); G[4] = G[4] + 0x844u; call_here(rt, ctx, 0x088F6284u); G[2] = G[16] + 0x30u; G[17] = G[16] + 0x840u; if (G[2] != 0u) { G[18] = G[16] + 0x438u; if (G[2] != G[17]) { G[19] = 2u; G[2] = word(rt, G[18]); for (;;) { G[17] -= 0x408u; G[19] -= 1u; G[3] = word(rt, G[2]); G[4] = G[17]; G[18] -= 0x408u; call_here(rt, ctx, G[3]); if (G[19] == 0u) break; G[2] = word(rt, G[18]); } } } G[4] = G[16] + 4u; call_here(rt, ctx, 0x08B28DC4u); G[4] = G[16]; call_here(rt, ctx, 0x08AF20E8u); G[4] = G[16]; } G[16] = s0; G[17] = s1; G[18] = s2; G[19] = s3; jump(ctx, 0x08B64654u); }
// Fills the frame's pair from the a1 object (0x08C31850), then either calls 0x08B8C5AC with f12 = the frame's float and
// the slot's own object's vtable entry 0xF4 on the object at the slot (with the frame's address), or, when the slot is
// empty, does the same 0x08B8C5AC call and releases the holder through 0x08A5BAD8 and 0x08A5B9EC.
void func_08C32210(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; const std::uint32_t s2 = G[18]; { GuestFrame frame(ctx, 0x20u); G[4] = G[5]; G[5] = frame.at(8u); G[16] = G[6]; G[18] = frame.at(4u); call_here(rt, ctx, 0x08C31850u); G[17] = word(rt, G[16]); G[4] = frame.at(0u); if (G[17] == 0u) { ctx.fpr[12] = float_at(rt, frame.at(8u)); G[4] = G[18]; call_here(rt, ctx, 0x08B8C5ACu); G[4] = G[16]; if (G[16] != G[18]) { G[5] = word(rt, frame.at(4u)); call_here(rt, ctx, 0x08A5BAD8u); } G[4] = G[18]; call_here(rt, ctx, 0x08A5B9ECu); } else { G[2] = word(rt, G[17]); ctx.fpr[12] = float_at(rt, frame.at(8u)); G[16] = word(rt, G[2] + 0xF4u); call_here(rt, ctx, 0x08B8C5ACu); G[4] = G[17]; G[5] = frame.at(0u); call_here(rt, ctx, G[16]); G[4] = frame.at(0u); call_here(rt, ctx, 0x08A5B9ECu); } } G[16] = s0; G[17] = s1; G[18] = s2; }
// Waits (0x08C7A988 with 10000) for every 0x60B0-byte entry of the table at 0x08D41AD0 (array pointer +0x478, count +0x47C) to
// clear its busy byte (+0x38); v0 is the table when it has no entries and 0 after the last one.
void func_08C5B9A4(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; const std::uint32_t s2 = G[18]; const std::uint32_t s3 = G[19]; { GuestFrame frame(ctx, 0x20u); G[2] = G[6]; G[18] = G[8]; G[6] = G[5]; G[5] = sext(G[7] & 0xFFu, 8); G[8] = G[10]; G[19] = G[11]; G[4] = G[9]; G[7] = G[2]; G[16] = G[9]; G[17] = G[18] - G[10]; if (G[18] == 0u) G[17] = word(rt, G[11]); G[9] = G[17] + G[8]; call_here(rt, ctx, 0x08C5942Cu); G[4] = G[2]; G[5] = G[18]; G[16] = G[2] - G[16]; if (G[18] != 0u) { G[6] = word(rt, G[19]); G[6] -= G[17]; call_here(rt, ctx, 0x08B79A88u); G[3] = word(rt, G[19]); G[3] -= G[17]; G[16] += G[3]; } put(rt, G[19], G[16]); } G[16] = s0; G[17] = s1; G[18] = s2; G[19] = s3; }
// A 16-byte node (0x08B62344) with the vtable 0x08CDA8E8, the ref-counted object of a3 + 4 (count at +4 incremented), a2 and the
// previous entry of the list at a0 + 4 slot a1; the node becomes that slot's entry.

#undef G
#undef load8
#undef load16
#undef store8
#undef store16

} // namespace hot_batch_204
} // namespace gt::game

#define HOT204(address, name, kind) GT_DECOMP(address, gt::game::hot_batch_204::name, gt::ReturnKind::kind)
// HOT204(0x088334D8u, func_088334D8, Word);  // no comparable synthetic case yet
// HOT204(0x08833E1Cu, func_08833E1C, Word);  // no comparable synthetic case yet
// HOT204(0x08833FCCu, func_08833FCC, Word);  // no comparable synthetic case yet
// HOT204(0x08834068u, func_08834068, Word);  // no comparable synthetic case yet
// HOT204(0x08841BD4u, func_08841BD4, Word);  // no comparable synthetic case yet
// HOT204(0x088578B0u, func_088578B0, Word);  // no comparable synthetic case yet
// HOT204(0x088315ACu, func_088315AC, Word);  // no comparable synthetic case yet
// HOT204(0x088345D4u, func_088345D4, Word);  // no comparable synthetic case yet
// HOT204(0x08856E5Cu, func_08856E5C, Word);  // no comparable synthetic case yet
// HOT204(0x088A5DB8u, func_088A5DB8, Word);  // no comparable synthetic case yet
// HOT204(0x089C95D4u, func_089C95D4, Word);  // no comparable synthetic case yet
// HOT204(0x089D60F4u, func_089D60F4, Word);  // no comparable synthetic case yet
// HOT204(0x08A14650u, func_08A14650, Word);  // no comparable synthetic case yet
// HOT204(0x08A238A8u, func_08A238A8, Word);  // no comparable synthetic case yet
// HOT204(0x08A33BD4u, func_08A33BD4, Word);  // no comparable synthetic case yet
// HOT204(0x08A3AC40u, func_08A3AC40, Word);  // no comparable synthetic case yet
// HOT204(0x08A738A8u, func_08A738A8, Word);  // no comparable synthetic case yet
// HOT204(0x08A83824u, func_08A83824, Word);  // no comparable synthetic case yet
// HOT204(0x08A9661Cu, func_08A9661C, Word);  // no comparable synthetic case yet
// HOT204(0x08AB0788u, func_08AB0788, Word);  // no comparable synthetic case yet
// HOT204(0x08AC87E4u, func_08AC87E4, Word);  // no comparable synthetic case yet
// HOT204(0x08B01154u, func_08B01154, Word);  // no comparable synthetic case yet
// HOT204(0x08B3209Cu, func_08B3209C, Word);  // no comparable synthetic case yet
// HOT204(0x08B85CB8u, func_08B85CB8, Word);  // no comparable synthetic case yet
// HOT204(0x08BB8FA8u, func_08BB8FA8, Word);  // no comparable synthetic case yet
// HOT204(0x08C32210u, func_08C32210, Word);  // no comparable synthetic case yet
// HOT204(0x08C5B9A4u, func_08C5B9A4, Word);  // no comparable synthetic case yet
