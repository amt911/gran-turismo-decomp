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

void func_08AF6474(Runtime &rt, AllegrexContext &ctx) {
    // The prologue spins `v0 = 0x113` down to -1 without touching memory; the next instruction reloads v0 from vm + 0,
    // so the spin has no observable effect and is omitted.
    const u32 vm = ctx.gpr[4];
    const u32 object = ctx.gpr[6];
    GuestFrame frame(ctx, 0x490u);

    const u32 stack_low = frame.at(0x10u);
    const u32 stack_high = frame.at(0x410u);
    u32 ip = word(rt, vm) + ctx.gpr[5];
    u32 stack = frame.at(0x14u);
    u32 frame_base = frame.at(0x10u);
    u32 instructions = 0u;
    u32 result = 0u;

    const auto byte = [&rt](u32 address) { return static_cast<u32>(rt.memory().load8(address)); };
    const auto half_le = [&rt](u32 address) {
        return (static_cast<u32>(rt.memory().load8(address + 1u)) << 8u) | static_cast<u32>(rt.memory().load8(address));
    };
    const auto signed_half_le = [&half_le](u32 address) { return static_cast<s32>(static_cast<s16>(static_cast<u16>(half_le(address)))); };

    bool finished = false;
    while (!finished) {
        ++instructions;
        if (instructions == 0x2711u) {
            result = stack < stack_low ? 1u : 0u;
            break;
        }
        if (stack < stack_low) {
            result = stack_high;
            break;
        }
        if (!(stack < stack_high)) {
            result = 0u;
            break;
        }
        const u32 opcode = byte(ip);
        if (opcode - 0x10u >= 0xB2u) {
            ip += 1u;
            continue;
        }
        switch (opcode) {
        case kPushLocal: {  // push local[sign-extended 16-bit big-endian index]
            const s32 index = static_cast<s16>(static_cast<u16>((byte(ip + 2u) << 8u) | byte(ip + 1u)));
            stack += 4u;
            put(rt, stack, word(rt, frame_base + static_cast<u32>(index) * 4u));
            ip += 3u;
            break;
        }
        case kPushImmediate: {  // push little-endian immediate
            const u32 immediate = byte(ip + 1u) | (byte(ip + 2u) << 8u) | (byte(ip + 3u) << 16u) | (byte(ip + 4u) << 24u);
            stack += 4u;
            put(rt, stack, immediate);
            ip += 5u;
            break;
        }
        case kPushTable: {  // push global table[15-bit index], bit 15 picks vm[1] over vm[2]
            const u32 index = half_le(ip + 1u);
            const u32 table = word(rt, vm + 4u + ((index >> 15u) << 2u));
            stack += 4u;
            put(rt, stack, word(rt, table + (index & 0x7FFFu) * 4u));
            ip += 3u;
            break;
        }
        case kPopLocal: {  // pop into local[sign-extended 16-bit big-endian index]
            const s32 index = static_cast<s16>(static_cast<u16>((byte(ip + 2u) << 8u) | byte(ip + 1u)));
            const u32 top = word(rt, stack);
            stack -= 4u;
            put(rt, frame_base + static_cast<u32>(index) * 4u, top);
            ip += 3u;
            break;
        }
        case kPopTable: {  // pop into global table[15-bit index], bit 15 picks vm[1] over vm[2]
            const u32 index = half_le(ip + 1u);
            const u32 table = word(rt, vm + 4u + ((index >> 15u) << 2u));
            const u32 top = word(rt, stack);
            stack -= 4u;
            put(rt, table + (index & 0x7FFFu) * 4u, top);
            ip += 3u;
            break;
        }
        case kReserve:  // reserve a byte-count of stack words
            stack += byte(ip + 1u) * 4u;
            ip += 2u;
            break;
        case kPushFrameBase:  // push the frame base one word above the stack pointer and skip a word
            put(rt, stack + 4u, frame_base);
            stack += 8u;
            ip += 1u;
            break;
        case kCall: {  // call: save the return address, frame below it, jump to base + offset
            const u32 arguments = byte(ip + 1u);
            const u32 target = half_le(ip + 2u);
            const u32 slot = stack - arguments * 4u;
            put(rt, slot, ip + 4u);
            frame_base = slot - 4u;
            ip = word(rt, vm) + target;
            break;
        }
        case kReturn: {  // return: move the top to the caller's argument slot, restore the frame
            if (frame_base == stack_low) {
                result = kReturnExitV0;  // the dispatch address of this opcode, as v0 is left
                finished = true;
                break;
            }
            const u32 arguments = byte(ip + 1u);
            const u32 top = word(rt, stack);
            const u32 old_frame = frame_base;
            stack = old_frame - 4u;
            put(rt, old_frame - arguments * 4u - 4u, top);
            ip = word(rt, old_frame + 4u);
            frame_base = word(rt, old_frame);
            break;
        }
        case kJumpAbsolute:  // jump to base + little-endian 16-bit offset
            ip = word(rt, vm) + half_le(ip + 1u);
            break;
        case kJumpRelative:  // jump ip + 3 + sign-extended 16-bit offset
            ip = ip + 3u + static_cast<u32>(signed_half_le(ip + 1u));
            break;
        case kJumpZero: {  // pop, jump when the value is zero
            const s32 offset = signed_half_le(ip + 1u);
            const u32 top = word(rt, stack);
            stack -= 4u;
            ip = top == 0u ? ip + 3u + static_cast<u32>(offset) : ip + 3u;
            break;
        }
        case kJumpNonZero: {  // pop, jump when the value is not zero
            const s32 offset = signed_half_le(ip + 1u);
            const u32 top = word(rt, stack);
            stack -= 4u;
            ip = top != 0u ? ip + 3u + static_cast<u32>(offset) : ip + 3u;
            break;
        }
        case kPop:  // pop
            stack -= 4u;
            ip += 1u;
            break;
        case kAdd: {  // add
            const u32 a = word(rt, stack - 4u), b = word(rt, stack);
            put(rt, stack - 4u, a + b);
            stack -= 4u;
            ip += 1u;
            break;
        }
        case kSub: {  // sub
            const u32 a = word(rt, stack - 4u), b = word(rt, stack);
            put(rt, stack - 4u, a - b);
            stack -= 4u;
            ip += 1u;
            break;
        }
        case kMul: {  // mul (low 32 bits)
            const u32 a = word(rt, stack - 4u), b = word(rt, stack);
            put(rt, stack - 4u, a * b);
            stack -= 4u;
            ip += 1u;
            break;
        }
        case kDiv: {  // signed div; a zero divisor pops without touching the word below
            const u32 divisor = word(rt, stack);
            if (divisor != 0u) {
                const s32 dividend = static_cast<s32>(word(rt, stack - 4u));
                const s32 signed_divisor = static_cast<s32>(divisor);
                const s32 quotient = dividend == std::numeric_limits<s32>::min() && signed_divisor == -1
                    ? std::numeric_limits<s32>::min() : dividend / signed_divisor;
                put(rt, stack - 4u, static_cast<u32>(quotient));
            }
            stack -= 4u;
            ip += 1u;
            break;
        }
        case kMod: {  // signed remainder (the div runs even for a zero divisor)
            const s32 dividend = static_cast<s32>(word(rt, stack - 4u));
            const s32 divisor = static_cast<s32>(word(rt, stack));
            s32 remainder;
            if (divisor == 0) remainder = dividend;
            else if (dividend == std::numeric_limits<s32>::min() && divisor == -1) remainder = 0;
            else remainder = dividend % divisor;
            put(rt, stack - 4u, static_cast<u32>(remainder));
            stack -= 4u;
            ip += 1u;
            break;
        }
        case kLess: {  // signed less than
            const s32 a = static_cast<s32>(word(rt, stack - 4u)), b = static_cast<s32>(word(rt, stack));
            put(rt, stack - 4u, a < b ? 1u : 0u);
            stack -= 4u;
            ip += 1u;
            break;
        }
        case kLessEqual: {  // signed less or equal
            const s32 a = static_cast<s32>(word(rt, stack - 4u)), b = static_cast<s32>(word(rt, stack));
            put(rt, stack - 4u, b < a ? 0u : 1u);
            stack -= 4u;
            ip += 1u;
            break;
        }
        case kGreater: {  // signed greater than
            const s32 a = static_cast<s32>(word(rt, stack - 4u)), b = static_cast<s32>(word(rt, stack));
            put(rt, stack - 4u, b < a ? 1u : 0u);
            stack -= 4u;
            ip += 1u;
            break;
        }
        case kGreaterEqual: {  // signed greater or equal
            const s32 a = static_cast<s32>(word(rt, stack - 4u)), b = static_cast<s32>(word(rt, stack));
            put(rt, stack - 4u, a < b ? 0u : 1u);
            stack -= 4u;
            ip += 1u;
            break;
        }
        case kEqual: {  // equal
            const u32 a = word(rt, stack - 4u), b = word(rt, stack);
            put(rt, stack - 4u, (a ^ b) == 0u ? 1u : 0u);
            stack -= 4u;
            ip += 1u;
            break;
        }
        case kNotEqual: {  // not equal
            const u32 a = word(rt, stack - 4u), b = word(rt, stack);
            put(rt, stack - 4u, (a ^ b) != 0u ? 1u : 0u);
            stack -= 4u;
            ip += 1u;
            break;
        }
        case kNegate:  // negate the top word
            put(rt, stack, 0u - word(rt, stack));
            ip += 1u;
            break;
        case kIntToFloat:  // integer to float on the top word
            put_float(rt, stack, static_cast<float>(static_cast<s32>(word(rt, stack))));
            ip += 1u;
            break;
        case kAnd: {  // and
            const u32 a = word(rt, stack - 4u), b = word(rt, stack);
            put(rt, stack - 4u, a & b);
            stack -= 4u;
            ip += 1u;
            break;
        }
        case kOr: {  // or
            const u32 a = word(rt, stack - 4u), b = word(rt, stack);
            put(rt, stack - 4u, a | b);
            stack -= 4u;
            ip += 1u;
            break;
        }
        case kXor: {  // xor
            const u32 a = word(rt, stack - 4u), b = word(rt, stack);
            put(rt, stack - 4u, a ^ b);
            stack -= 4u;
            ip += 1u;
            break;
        }
        case kShiftLeft:  // logical shift left by one, in place
            put(rt, stack, word(rt, stack) << 1u);
            ip += 1u;
            break;
        case kShiftRight:  // arithmetic shift right by one, in place
            put(rt, stack, static_cast<u32>(static_cast<s32>(word(rt, stack)) >> 1));
            ip += 1u;
            break;
        case kBitwiseNot:  // bitwise not of the top word, in place (nor $v0, $zero, $v0)
            put(rt, stack, ~word(rt, stack));
            ip += 1u;
            break;
        case kFloatAdd: {  // float add
            const float a = float_at(rt, stack - 4u), b = float_at(rt, stack);
            put_float(rt, stack - 4u, a + b);
            stack -= 4u;
            ip += 1u;
            break;
        }
        case kFloatSub: {  // float sub
            const float a = float_at(rt, stack - 4u), b = float_at(rt, stack);
            put_float(rt, stack - 4u, a - b);
            stack -= 4u;
            ip += 1u;
            break;
        }
        case kFloatMul: {  // float mul (the PSP's inf * 0 NaN)
            const float a = float_at(rt, stack - 4u), b = float_at(rt, stack);
            put_float(rt, stack - 4u, psp_mul(a, b));
            stack -= 4u;
            ip += 1u;
            break;
        }
        case kFloatDiv: {  // float div; a zero divisor pops without touching the word below
            const float divisor = float_at(rt, stack);
            if (divisor != 0.0f) {
                const float dividend = float_at(rt, stack - 4u);
                put_float(rt, stack - 4u, dividend / divisor);
            }
            stack -= 4u;
            ip += 1u;
            break;
        }
        case kFloatMod: {  // fmod: 0x08B6728C(a, b)
            const float a = float_at(rt, stack - 4u), b = float_at(rt, stack);
            const float quotient = call_float(rt, ctx, 0x08B6728Cu, {a, b}).f0;
            put_float(rt, stack - 4u, quotient);
            stack -= 4u;
            ip += 1u;
            break;
        }
        case kFloatLess: {  // float less than
            const float a = float_at(rt, stack - 4u), b = float_at(rt, stack);
            put_float(rt, stack - 4u, a < b ? 1.0f : 0.0f);
            stack -= 4u;
            ip += 1u;
            break;
        }
        case kFloatLessEqual: {  // float less or equal
            const float a = float_at(rt, stack - 4u), b = float_at(rt, stack);
            put_float(rt, stack - 4u, a <= b ? 1.0f : 0.0f);
            stack -= 4u;
            ip += 1u;
            break;
        }
        case kFloatGreater: {  // float greater than
            const float a = float_at(rt, stack - 4u), b = float_at(rt, stack);
            put_float(rt, stack - 4u, b < a ? 1.0f : 0.0f);
            stack -= 4u;
            ip += 1u;
            break;
        }
        case kFloatGreaterEqual: {  // float greater or equal
            const float a = float_at(rt, stack - 4u), b = float_at(rt, stack);
            put_float(rt, stack - 4u, b <= a ? 1.0f : 0.0f);
            stack -= 4u;
            ip += 1u;
            break;
        }
        case kFloatEqual: {  // float equal
            const float a = float_at(rt, stack - 4u), b = float_at(rt, stack);
            put_float(rt, stack - 4u, a == b ? 1.0f : 0.0f);
            stack -= 4u;
            ip += 1u;
            break;
        }
        case kFloatNotEqual: {  // float not equal
            const float a = float_at(rt, stack - 4u), b = float_at(rt, stack);
            put_float(rt, stack - 4u, a == b ? 0.0f : 1.0f);
            stack -= 4u;
            ip += 1u;
            break;
        }
        case kFloatNegate: {  // float negate, in place (sign bit, as neg.s)
            const u32 bits = word(rt, stack) ^ (1u << 31u);
            put(rt, stack, bits);
            ip += 1u;
            break;
        }
        case kFloatToInt: {  // float to int (trunc.w.s) stored as word bits, in place
            put(rt, stack, ctx.fpu_float_to_word(float_at(rt, stack), 1u));
            ip += 1u;
            break;
        }
        case kRandom: {  // random: x * 2^-31 * (float)(signed 0x08B7AD4C())
            const float scale = std::bit_cast<float>(0x30000000u);
            float scaled = psp_mul(float_at(rt, stack), scale);
            const u32 random = call_set(rt, ctx, 0x08B7AD4Cu);
            scaled = psp_mul(scaled, static_cast<float>(static_cast<s32>(random)));
            put_float(rt, stack, scaled);
            ip += 1u;
            break;
        }
        case kSin: {  // sin: 0x08B66524
            const float value = float_at(rt, stack);
            put_float(rt, stack, call_float(rt, ctx, 0x08B66524u, {value}).f0);
            ip += 1u;
            break;
        }
        case kCos: {  // cos: 0x08B662C4
            const float value = float_at(rt, stack);
            put_float(rt, stack, call_float(rt, ctx, 0x08B662C4u, {value}).f0);
            ip += 1u;
            break;
        }
        case kTan: {  // tan: 0x08B66604
            const float value = float_at(rt, stack);
            put_float(rt, stack, call_float(rt, ctx, 0x08B66604u, {value}).f0);
            ip += 1u;
            break;
        }
        case kSqrt: {  // square root
            put_float(rt, stack, std::sqrt(float_at(rt, stack)));
            ip += 1u;
            break;
        }
        case kHalfCosine: {  // 0.5 - 0.5 * cos(x)
            const float value = float_at(rt, stack);
            const float cosine = call_float(rt, ctx, 0x08B662C4u, {value}).f0;
            put_float(rt, stack, psp_mul(cosine, -0.5f) + 0.5f);
            ip += 1u;
            break;
        }
        case kPow: {  // pow: 0x08B67720(a, b)
            const float a = float_at(rt, stack - 4u), b = float_at(rt, stack);
            const float power = call_float(rt, ctx, 0x08B67720u, {a, b}).f0;
            put_float(rt, stack - 4u, power);
            stack -= 4u;
            ip += 1u;
            break;
        }
        case kAtan2: {  // atan2: 0x08B66FBC(a, b)
            const float a = float_at(rt, stack - 4u), b = float_at(rt, stack);
            const float angle = call_float(rt, ctx, 0x08B66FBCu, {a, b}).f0;
            put_float(rt, stack - 4u, angle);
            stack -= 4u;
            ip += 1u;
            break;
        }
        case kFraction: {  // fractional part of a / b, computed as (1/b) * (a - b * trunc(a/b))
            const float b = float_at(rt, stack);
            const float a = float_at(rt, stack - 4u);
            const float reciprocal = 1.0f / b;
            const float quotient = psp_mul(a, reciprocal);
            const u32 truncated = ctx.fpu_float_to_word(quotient, 1u);
            const float whole = static_cast<float>(static_cast<s32>(truncated));
            const float remainder = a - psp_mul(b, whole);
            put_float(rt, stack - 4u, psp_mul(reciprocal, remainder));
            stack -= 4u;
            ip += 1u;
            break;
        }
        case kCallWord: {  // call object[0][8](object, first16, &global[second15]); bit 15 picks vm[1] over vm[2]
            const u32 first = half_le(ip + 1u);
            const u32 second = half_le(ip + 3u);
            stack += 4u;
            u32 returned = 0u;
            if (object != 0u) {
                const u32 table = word(rt, vm + 4u + ((second >> 15u) << 2u));
                returned = call_virtual(rt, ctx, object, 8u, {object, first, table + (second & 0x7FFFu) * 4u}).v0;
            }
            put(rt, stack, returned);
            ip += 5u;
            break;
        }
        case kCallFloat: {  // call object[0][12](object, first16, &global[second15]) and push the float result
            const u32 first = half_le(ip + 1u);
            const u32 second = half_le(ip + 3u);
            stack += 4u;
            ctx.fpr[0] = 0.0f;  // the branch's delay slot clears f0 on both paths
            float returned = 0.0f;
            if (object != 0u) {
                const u32 table = word(rt, vm + 4u + ((second >> 15u) << 2u));
                returned = call_virtual(rt, ctx, object, 0xCu, {object, first, table + (second & 0x7FFFu) * 4u}).f0;
            }
            put_float(rt, stack, returned);
            ip += 5u;
            break;
        }
        default:  // reserved jump-table slots and unassigned bytes: a one-byte nop
            ip += 1u;
            break;
        }
    }
    ctx.gpr[2] = result;
}
} // namespace
} // namespace new_batch_main_302
} // namespace gt::game

#define NEW302(address, name, kind) GT_DECOMP(address, gt::game::new_batch_main_302::name, gt::ReturnKind::kind)
NEW302(0x08AF6474u, func_08AF6474, Word);
