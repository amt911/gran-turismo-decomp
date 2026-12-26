// New batch main-302 (draft, unverified): two functions whose sizes kept them out of earlier drafts.
// 0x08C48488 is the 0xF0-byte-element vector insert (the same algorithm as func_08C0A8A0, hot_batch_102, with a bigger
// element and its own copy/allocate/destroy helpers); 0x08AF6474 is the bytecode interpreter that runs on the tables of
// a0, with a 178-entry jump table at 0x08C92764 (57 real entries, the rest are the no-op handler).
// Written by hand from `tools.disasm` as structured C. A `jal`'s delay slot runs before the callee; callee-saved s0-s7 are
// put back; v0 ends as the asm leaves it on every exit. Input shapes for the synthetic generator: /tmp/claude-1000/shapes_main302.txt.
#include "decomp_registry.hpp"
#include "gt/game/hot_common.hpp"
#include "guest_call.hpp"

#include <bit>
#include <cmath>
#include <cstdint>
#include <initializer_list>
#include <limits>

namespace gt::game {
namespace new_batch_main_302 {
namespace {

using namespace gt::game::hot;
using psprecomp::AllegrexContext;
using psprecomp::Runtime;
using u32 = std::uint32_t;
using s32 = std::int32_t;
using u16 = std::uint16_t;
using s16 = std::int16_t;

// A guest call with the argument registers set like the original sets them before the jal (a0-a3, t0-t3 in order).
u32 call_set(Runtime &rt, AllegrexContext &ctx, u32 target, std::initializer_list<u32> arguments = {}) {
    unsigned reg = 4u;
    for (const u32 argument : arguments) {
        if (reg <= 11u) ctx.gpr[reg++] = argument;
    }
    ctx.gpr[2] = call_guest(rt, ctx, target, arguments);
    return ctx.gpr[2];
}
GuestResult call_float(Runtime &rt, AllegrexContext &ctx, u32 target, std::initializer_list<float> arguments) {
    const GuestResult result = call_guest(rt, ctx, target, {}, arguments);
    ctx.gpr[2] = result.v0;
    ctx.gpr[3] = result.v1;
    ctx.fpr[0] = result.f0;
    return result;
}
// `v1 = object[0]; v0 = v1[slot]; jalr v0`: v1 carries the vtable into the callee as the original leaves it.
GuestResult call_virtual(Runtime &rt, AllegrexContext &ctx, u32 object, u32 slot, std::initializer_list<u32> arguments) {
    const u32 table = word(rt, object);
    const u32 function = word(rt, table + slot);
    ctx.gpr[3] = table;
    ctx.gpr[2] = function;
    const GuestResult result = call_guest(rt, ctx, function, arguments, {});
    ctx.gpr[2] = result.v0;
    ctx.gpr[3] = result.v1;
    ctx.fpr[0] = result.f0;
    return result;
}

// s0-s7 are callee-saved: the caller's values come back.
class SavedRegisters {
public:
    explicit SavedRegisters(AllegrexContext &ctx) : ctx_(ctx) {
        for (unsigned i = 0u; i < 8u; ++i) saved_[i] = ctx.gpr[16u + i];
    }
    ~SavedRegisters() {
        for (unsigned i = 0u; i < 8u; ++i) ctx_.gpr[16u + i] = saved_[i];
    }
    SavedRegisters(const SavedRegisters &) = delete;
    SavedRegisters &operator=(const SavedRegisters &) = delete;

private:
    AllegrexContext &ctx_;
    u32 saved_[8];
};

constexpr u32 kElementSize = 0xF0u;

// Copy one 0xF0-byte element. The original's 0x08C481C8 uses swl/swr and accepts unaligned addresses, so the copy is by
// words through guest memory (which preserves every byte at any alignment).
void copy_element(Runtime &rt, u32 from, u32 to) {
    for (u32 offset = 0u; offset < kElementSize; offset += 4u) put(rt, to + offset, word(rt, from + offset));
}

// 0x08C48488 (vector = a0, position = a1, value = a2): insert a copy of *value before `position` in a vector of 0xF0-byte
// elements. Room left: the last element is copied into the new end slot, finish moves up one element, the value is copied to
// a stack temporary, the tail [position, last) is moved up one element and the temporary is copied into position; v0 = the
// word at +0xE0 of the temporary (the copy loop's last load). No room: the length is (finish - begin) / 0xF0 (a size of
// 0x01111111 reports through 0x08B5ADDC(0x08CB4AD4)); the new capacity is 1 element, twice the size, or the maximum when it
// overflows; 0x08B35DA0 allocates capacity * 0xF0 bytes, 0x08C481C8 copies the head [begin, position) (its result is where
// the value is copied), then the tail [position, old finish) behind it; the old range is walked with 0x08C47014 (an empty
// 0xF0-stride destructor loop), the old storage is released with 0x08B35254 when it exists, and the vector becomes
// (new block, new finish, new block + capacity bytes); v0 = the new end of storage.
//
// Branches the routes may not take (read against the asm by hand): the empty-vector path (finish == 0 with finish != end of
// storage, which stores finish = 0xF0 without copying a last element), both in-place copies when finish == 0, the length
// error and the capacity-overflow path, the zero-capacity path, the in-place insert with a non-empty tail, and the destroy
// walk of a non-empty old range.

// ---------------------------------------------------------------------------------------------------------------
// 0x08AF6474 (vm = a0, code offset = a1, object = a2): a stack bytecode interpreter.
//
// vm + 0x00 = code base (the code pointer is base + offset), vm + 0x04 / + 0x08 = the two global word tables (a 15-bit
// index with bit 15 selecting the table). a2 is an optional object for the two call opcodes. The data stack lives in
// [sp + 0x10, sp + 0x410); s1 (stack) starts at sp + 0x14, s4 (frame base) and s7 (stack low bound) at sp + 0x10. At most
// 10000 instructions run. Opcode bytes outside [0x10, 0xC1] and the 121 reserved jump-table slots are a one-byte nop.
//
// Operands: 0x10/0x13 use a sign-extended 16-bit local index (high byte first at ip+2); 0x11/0x12/0x14 and the call
// opcodes use little-endian 16/32-bit fields (low byte first at ip+1). Stack pushes store at the new s1 (s1 += 4 first);
// binary operators read s1-4 and s1 and leave the result at s1-4, popping by 4.
//
// The exits and their v0: the instruction budget leaves v0 = (s1 < s7); an underflow leaves v0 = sp + 0x410; an overflow
// leaves v0 = 0; the return opcode at its outermost frame leaves v0 = its jump-table entry (0x08C927B0).
// The opcode bytes are indices into the dispatch table at 0x08C92764 (opcode - 0x10 selects the entry); the names say
// what the handler does, decoded from its instructions.
enum Opcode : u32 {
    kPushLocal = 0x10u,
    kPushImmediate = 0x11u,
    kPushTable = 0x12u,
    kPopLocal = 0x13u,
    kPopTable = 0x14u,
    kReserve = 0x20u,
    kPushFrameBase = 0x21u,
    kCall = 0x22u,
    kReturn = 0x23u,
    kJumpAbsolute = 0x24u,
    kJumpRelative = 0x25u,
    kJumpZero = 0x26u,
    kJumpNonZero = 0x27u,
    kPop = 0x28u,
    kAdd = 0x30u,
    kSub = 0x31u,
    kMul = 0x32u,
    kDiv = 0x33u,
    kMod = 0x34u,
    kLess = 0x35u,
    kLessEqual = 0x36u,
    kGreater = 0x37u,
    kGreaterEqual = 0x38u,
    kEqual = 0x39u,
    kNotEqual = 0x3Au,
    kNegate = 0x3Bu,
    kIntToFloat = 0x3Cu,
    kAnd = 0x40u,
    kOr = 0x41u,
    kXor = 0x42u,
    kShiftLeft = 0x44u,
    kShiftRight = 0x45u,
    kBitwiseNot = 0x46u,
    kFloatAdd = 0x80u,
    kFloatSub = 0x81u,
    kFloatMul = 0x82u,
    kFloatDiv = 0x83u,
    kFloatMod = 0x84u,
    kFloatLess = 0x85u,
    kFloatLessEqual = 0x86u,
    kFloatGreater = 0x87u,
    kFloatGreaterEqual = 0x88u,
    kFloatEqual = 0x89u,
    kFloatNotEqual = 0x8Au,
    kFloatNegate = 0x8Bu,
    kFloatToInt = 0x8Cu,
    kRandom = 0xA0u,
    kSin = 0xA1u,
    kCos = 0xA2u,
    kTan = 0xA3u,
    kSqrt = 0xA4u,
    kHalfCosine = 0xA5u,
    kPow = 0xB0u,
    kAtan2 = 0xB1u,
    kFraction = 0xB2u,
    kCallWord = 0xC0u,
    kCallFloat = 0xC1u,
};

constexpr u32 kReturnExitV0 = 0x08C92764u + 19u * 4u;  // the table's 0x23 entry, as the dispatch leaves v0

} // namespace
} // namespace new_batch_main_302
} // namespace gt::game

#define NEW302(address, name, kind) GT_DECOMP(address, gt::game::new_batch_main_302::name, gt::ReturnKind::kind)
