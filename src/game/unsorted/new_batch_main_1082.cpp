// New batch main 1082 (draft): one function, 1111 instructions, written by hand from `tools/disasm` as
// structured C. Not verified by the differential gate yet.
//
// 0x0895A2F8 (a0 = the object, a1 = a time in its own unit; v0 = as the registers leave it) advances one
// keyframe of the camera/pose track of the object `a0`: it reads the current record (0x08959180(a0->0,
// byte state[0])) and the record 0x3C bytes further on, samples the pose track into two 0x34-byte records on
// its frame with 0x08959704, blends them by the distance between the two records (the gains at 0x08CF3570 /
// 0x08CF3588 and the table 0x08CDE1F4 the state machine reads), and integrates the two spring lanes at
// state +0x6CC..+0x6D4 before handing the pose to 0x0894106C.
//
// Quirks kept as the asm has them:
//   * the two small state bytes compared at 0x0895A3E0 / 0x0895A4A8 / 0x0895A6CC use the "too far" rule of
//     `jump_too_far` (a jump of 3 or more forward, or a single step back), and the byte is stored only on
//     the path that recomputes the pose (0x0895A710);
//   * the pose record at frame +0x28 is only filled when 0x08959704 runs, and the tail reads its halves and
//     bytes (frame +0x54..+0x5A) on every path: on the paths that skip the call those words are whatever the
//     stack held, as in the original (the harness ignores the dead stack, so this only shows through the
//     values the function stores);
//   * `v0` is compared (ReturnKind::Word): the three exits end with a zero, with byte state[0xD], and with the
//     leftover frame address the last store loop leaves in v0 (0x0895B3A4).
#include "decomp_registry.hpp"
#include "gt/game/hot_common.hpp"
#include "guest_call.hpp"

#include <bit>
#include <cstdint>
#include <initializer_list>

namespace gt::game {
namespace new_batch_main_1082 {
namespace {

using namespace gt::game::hot;
using psprecomp::AllegrexContext;
using psprecomp::Runtime;
using u32 = std::uint32_t;
using s32 = std::int32_t;

u32 call(Runtime &rt, AllegrexContext &ctx, u32 target, std::initializer_list<u32> arguments = {}) {
    ctx.gpr[2] = call_guest(rt, ctx, target, arguments);
    return ctx.gpr[2];
}
// A call that leaves v0 / v1 / f0 as the callee left them (the tail reads f0 and v0 of several calls).
GuestResult call_keep(Runtime &rt, AllegrexContext &ctx, u32 target, std::initializer_list<u32> arguments) {
    const GuestResult result = call_guest(rt, ctx, target, arguments, {});
    ctx.gpr[2] = result.v0;
    ctx.gpr[3] = result.v1;
    ctx.fpr[0] = result.f0;
    return result;
}
// The same with float arguments ($f12-$f15), which is how every float-taking callee here is called.
GuestResult call_keepf(Runtime &rt, AllegrexContext &ctx, u32 target, std::initializer_list<u32> arguments,
                       std::initializer_list<float> floats) {
    const GuestResult result = call_guest(rt, ctx, target, arguments, floats);
    ctx.gpr[2] = result.v0;
    ctx.gpr[3] = result.v1;
    ctx.fpr[0] = result.f0;
    return result;
}
float call_float(Runtime &rt, AllegrexContext &ctx, u32 target, std::initializer_list<u32> arguments,
                 std::initializer_list<float> floats) {
    return call_keepf(rt, ctx, target, arguments, floats).f0;
}

u32 load_u8(Runtime &rt, u32 address) { return rt.memory().load8(address); }
u32 load_u16(Runtime &rt, u32 address) { return rt.memory().load16(address); }
void store_u8(Runtime &rt, u32 address, u32 value) {
    rt.memory().store8(address, static_cast<std::uint8_t>(value));
}
void store_u16(Runtime &rt, u32 address, u32 value) {
    rt.memory().store16(address, static_cast<std::uint16_t>(value));
}
s32 sext8(u32 value) { return static_cast<s32>(static_cast<std::int8_t>(value)); }
s32 sext16(u32 value) { return static_cast<s32>(static_cast<std::int16_t>(value)); }
// `trunc.w.s` as the baseline does it: toward zero; NaN and out of range give 0x7FFFFFFF.
s32 trunc_word(float value) {
    if (value < -2147483648.0f) return static_cast<std::int32_t>(0x80000000u);  // Allegrex saturates both ways
    if (!(value < 2147483648.0f)) return 0x7FFFFFFF;
    return static_cast<s32>(value);
}
constexpr float fbits(u32 bits) { return std::bit_cast<float>(bits); }

// The two small state bytes: a jump of three or more forward, or a single step back, is "too far" (this is
// the sltu/slti pair at 0x0895A3F0 and 0x0895A4BC read as one predicate).
bool jump_too_far(u32 current, u32 reference) {
    const s32 a = static_cast<s32>(current & 0xFFu);
    const s32 b = static_cast<s32>(reference & 0xFFu);
    if (a == b) return false;
    if (b > a) return (b - a) >= 3;
    return (a - b) == 1;
}

// Where the prologue stores a callee-saved register and gives it back on return (same shape as the other
// batch files): reg 0-31 is a general register, 32-63 is floating (32 + its number).
struct SavedSlot {
    unsigned reg;
    u32 offset;
};
class SavedRegisters {
public:
    SavedRegisters(Runtime &rt, AllegrexContext &ctx, GuestFrame &frame, std::initializer_list<SavedSlot> slots)
        : ctx_(ctx) {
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
    AllegrexContext &ctx_;
    u32 gpr_[8];
    u32 fp_;
    float fpr_[12];
};

// The 0x34-byte record 0x08959704 fills: an index, four bytes, nine floats and two halves plus two small
// fields. The first sample sits at frame + 0x28, the second at frame + 0x5C (so their fields never overlap).
constexpr u32 kPoseA = 0x28u;
constexpr u32 kPoseB = 0x5Cu;

} // namespace
} // namespace new_batch_main_1082
} // namespace gt::game

#define MAIN1082(address, name, kind) GT_DECOMP(address, gt::game::new_batch_main_1082::name, gt::ReturnKind::kind)
