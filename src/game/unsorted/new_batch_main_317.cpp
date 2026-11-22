// ---- from main-session batch 302 (draft 253cebfa6061d9fc7469f18ccfaeb12bb511db7d) ----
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

// ---- from main-session batch 303 (draft d35a55a2a4d506e9c0b05cbfe8f239d62ea7ae12) ----
// New batch main-303 (draft, unverified): two large functions (541 and 554 instructions) the earlier synthetic runs had no
// useful inputs for — main-146 left 0x088AFBA4 recompiled as "500+ instructions". Written by hand from `tools.disasm` as
// structured C. A `jal`'s delay slot runs before the callee and every value the asm stores in one is stored here first;
// callee-saved s0-s7/fp are put back at the end; `v0` ends as the asm leaves it (a status code for 0x088AFBA4).
// Input shapes for the synthetic generator (one line per address): /tmp/claude-1000/shapes_main303.txt.
#include "decomp_registry.hpp"
#include "gt/game/hot_common.hpp"
#include "guest_call.hpp"

#include <bit>
#include <cmath>
#include <cstdint>
#include <initializer_list>

namespace gt::game {
namespace new_batch_main_303 {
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
u32 half(Runtime &rt, u32 address) { return rt.memory().load16(address); }
void put16(Runtime &rt, u32 address, u32 value) { rt.memory().store16(address, static_cast<std::uint16_t>(value)); }
// `seh`: the low half as a signed value.
s32 sign_extended_half(u32 value) { return static_cast<std::int16_t>(static_cast<std::uint16_t>(value)); }

// s0-s7 and fp are callee-saved: the caller's values come back when the body ends.
class SavedRegisters {
public:
    explicit SavedRegisters(AllegrexContext &ctx) : ctx_(ctx) {
        for (unsigned i = 0u; i < 8u; ++i) saved_[i] = ctx.gpr[16u + i];
        saved_fp_ = ctx.gpr[30u];
    }
    ~SavedRegisters() {
        for (unsigned i = 0u; i < 8u; ++i) ctx_.gpr[16u + i] = saved_[i];
        ctx_.gpr[30u] = saved_fp_;
    }
    SavedRegisters(const SavedRegisters &) = delete;
    SavedRegisters &operator=(const SavedRegisters &) = delete;

private:
    AllegrexContext &ctx_;
    u32 saved_[8];
    u32 saved_fp_;
};

// The reference-counted handle: [object + 4] is the count, and a decrement that finds 1 runs the two-step destroy
// (vtable slots +8 and +0xC, the second only when the count at [object + 8] also reaches 1). The asm does it inline with
// ll/sc, which on the guest's single thread is a plain read-modify-write.
void retain(Runtime &rt, u32 object) {
    if (object == 0u) return;
    put(rt, object + 4u, word(rt, object + 4u) + 1u);
}
void release(Runtime &rt, AllegrexContext &ctx, u32 object) {
    if (object == 0u) return;
    const u32 count = word(rt, object + 4u);
    put(rt, object + 4u, count - 1u);
    if (count != 1u) return;
    call_indirect(rt, ctx, word(rt, word(rt, object) + 8u), {object});
    const u32 second = word(rt, object + 8u);
    put(rt, object + 8u, second - 1u);
    if (second != 1u) return;
    call_indirect(rt, ctx, word(rt, word(rt, object) + 0xCu), {object});
}

// 0x088AFBA4 (a0 = object): three phases of virtual calls on the interface at +0x38 — each one reloads the interface, which a
// callee may replace. The status code ends in a0 (and v0): 1 ok, 2 the holder at +8 is busy, 3/4 a build step failed.
// The interface words the phases read are the vtable slots +0x14..+0x2C; the container at +0x48 gets four handles at +0x1C,
// +0x20, +0x24, +0x28 and +8, +0xC, +0x10, +0x14.

// The 0x1CC-byte entry record, copied field by field by the original: the two alignment bytes at +0x198's tail are padding
// and stay untouched, so a plain copy of 0x1CC bytes would change stack words the original leaves alone.
void copy_record(Runtime &rt, u32 destination, u32 source) {
    for (u32 offset = 0u; offset < 0x198u; offset += 4u) put(rt, destination + offset, word(rt, source + offset));
    rt.memory().store8(destination + 0x198u, rt.memory().load8(source + 0x198u));
    rt.memory().store8(destination + 0x199u, rt.memory().load8(source + 0x199u));
    for (u32 i = 0u; i < 12u; ++i) put(rt, destination + 0x19Cu + 4u * i, word(rt, source + 0x19Cu + 4u * i));
}

// trunc.w.s: rounds toward zero, and out of range leaves the PSP's indefinite value (0x80000000).
s32 truncated_to_word(float value) {
    if (!(value > -2147483648.0f && value < 2147483648.0f)) return static_cast<std::int32_t>(0x80000000u);
    return static_cast<s32>(std::trunc(value));
}

// 0x0888DD84 (a0 = owner, a1 = the course object the lookups take, a2 = u16 entry ids, a3 = count): for every id, snapshot
// the entry record into the frame, fix up that entry's tables, then run the per-entry checks; a second pass hands one
// descriptor per id to the list at +0x18. v0 is the list's answer of the last id (the asm leaves it), or the scene word / 0
// on the two early exits.
void func_0888DD84(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    const u32 course = ctx.gpr[5];
    const u32 ids = ctx.gpr[6];
    const s32 count = static_cast<s32>(ctx.gpr[7]);
    SavedRegisters saved(ctx);
    GuestFrame frame(ctx, 0x2E0u);

    const u32 world = word(rt, self + 4u);
    const u32 scene = word(rt, world + 0x618u);
    put(rt, frame.at(0x294u), ids);
    put(rt, frame.at(0x290u), scene);
    if (count <= 0) {
        ctx.gpr[2] = scene;
        return;
    }
    const auto world_now = [&] { return word(rt, self + 4u); };
    const auto manager = [&] { return word(rt, self + 8u); };

    u32 entry = ids;
    u32 index = 0u;
    bool stopped = false;
    while (!stopped) {
        const u32 id = half(rt, entry);
        const u32 record = call(rt, ctx, 0x088DA788u, {world_now(), id});
        copy_record(rt, frame.at(0xB8u), record);
        u32 element = record + 0xC0u;  // s2: the 0xC0-strided entry block the 0x0888CAFC results are compared at
        // Both of these only skip the entry's own setup: the checks at the bottom of the loop still run.
        const bool early = call(rt, ctx, 0x088DD0E4u, {world_now(), id}) != 0u ||
                           call(rt, ctx, 0x088DC858u, {world_now(), id}) != 0u;
        if (!early) {
            // The scene's own lookup takes (id, word at +0x14) in a three-word block; the answer becomes the entry's +0x38
            // unless the owner is in state 1 (then the scene keeps that lookup itself).
            put(rt, frame.at(4u), word(rt, frame.at(0x128u)));
            put(rt, frame.at(0u), id);
            put(rt, frame.at(8u), word(rt, frame.at(0xCCu)));
            const u32 lookup = call(rt, ctx, 0x088D2774u, {scene, frame.at(0u)});
            if (word(rt, self + 0x1Cu) == 1u) {
                call(rt, ctx, 0x088D2808u, {scene, world_now(), frame.at(0u), word(rt, frame.at(0x134u))});
            } else {
                put(rt, frame.at(0xF0u), lookup);
            }

            // The entry's three tables (stride 168 at +0xD78, a 0x2A0-strided block, and a 432-stride block at +0x1560) are
            // only touched for the newer record variant (signed `slti 2`) and while the owner's +0x34 is set.
            if (word(rt, self + 0x34u) != 0u && static_cast<s32>(word(rt, frame.at(0xCCu))) >= 2) {
                // The entry's driver object answers the float the tables are quantised with (kept in f20).
                const u32 driver = call(rt, ctx, 0x088DCD28u, {world_now(), id});
                const float f20 = call_indirect(rt, ctx, word(rt, word(rt, driver) + 0x1Cu), {driver}, {}).f0;
                const u32 base = word(rt, self + 0x34u);
                const u32 stride = 168u * id;
                const u32 slot = base + stride + 0xD78u;
                element = base + stride + 0x1018u;  // s2
                rt.memory().store8(slot + 0x12u, 1u);
                rt.memory().store8(slot + 0x11u, 1u);
                rt.memory().store8(slot + 0x13u, 0u);
                put16(rt, slot + 0x14u, word(rt, frame.at(0xC8u)));
                put(rt, slot + 0x24u, 0u);
                put(rt, slot + 0x20u, word(rt, frame.at(0x130u)));
                const u32 position = word(rt, frame.at(0xE8u));  // s0 / a1, kept across the sample call
                const GuestResult sample = call_guest(rt, ctx, 0x088D09A8u, {frame.at(0xB8u), position}, {});
                ctx.gpr[2] = sample.v0;
                const u32 quantised = static_cast<u32>(sign_extended_half(static_cast<u32>(
                    truncated_to_word(psp_mul(f20, std::bit_cast<float>(0x40666666u))))));
                const u32 at = slot + 4u * position;
                put(rt, at + 0x28u, sample.v0);
                const u32 compare_byte = rt.memory().load8(element + 0x11u);  // read before the 0x68 store, as the asm
                put(rt, at + 0x68u, quantised);
                // The two 8-byte keys (slot +0x20/+0x24 against element +0x20/+0x24) and the flag at base +0x1C35 pick
                // whether the block is copied over first; the sample call left a1 = `position` and the unset paths of the
                // comparison compare the flag against that register, as the asm does.
                if (compare_byte != 0u) {
                    const u32 first_low = word(rt, slot + 0x20u);
                    const u32 first_high = word(rt, slot + 0x24u);
                    const u32 second_low = word(rt, element + 0x20u);
                    const u32 second_high = word(rt, element + 0x24u);
                    const u32 flag_byte = rt.memory().load8(base + 0x1C35u);
                    if (first_low != second_low || first_high != second_high) {
                        u32 selected = sample.a1;
                        if (first_high < second_high || (first_high == second_high && first_low < second_low)) selected = 1u;
                        if (flag_byte != selected) call(rt, ctx, 0x0888A878u, {element, slot});
                    }
                }
                call(rt, ctx, 0x0888AF70u, {word(rt, self + 0x34u), slot});
                call(rt, ctx, 0x0888AD94u, {word(rt, self + 0x34u), id, slot});

                // The 432-stride block's halfword at +4 is (record +0x14 + its own +2) as a half, and the word at
                // +0x1C + 4 * ((that value - 1) % 100) gets the slot's +0x20.
                const u32 third = base + 432u * id + 0x1560u;
                const u32 summed = word(rt, frame.at(0xCCu)) + half(rt, third + 2u) - 1u;
                const s32 value = sign_extended_half(summed);
                put16(rt, third + 4u, static_cast<u32>(value));
                const s32 remainder = (value - 1) % 100;
                put(rt, third + 0x1Cu + static_cast<u32>(remainder * 4), word(rt, slot + 0x20u));

                const u32 target = call(rt, ctx, 0x088DA7F0u, {world_now(), id});
                ctx.gpr[2] = call_guest(rt, ctx, 0x088D0580u, {target, position}, {f20}).v0;
                if (call(rt, ctx, 0x088D09E8u, {frame.at(0xB8u)}) != 0u) call(rt, ctx, 0x088D0590u, {target});
                call(rt, ctx, 0x088D0674u, {target});
            }
        }

        // The end-of-entry checks: the world's answer must equal the course's, and the id must still resolve.
        if (call(rt, ctx, 0x088DCEACu, {world_now(), id}) == call(rt, ctx, 0x088D4FC0u, {course, id}) &&
            call(rt, ctx, 0x088DC858u, {world_now(), id}) == 0u) {
            // The two 16-byte result blocks (s1 = sp+0xC, its second half sp+0x14) start zeroed; the loop that clears them is
            // unrolled by two words and its `bnel` leaves the word at +0x1C alone.
            put(rt, frame.at(0xCu), 0u);
            put(rt, frame.at(0x10u), 0u);
            put(rt, frame.at(0x14u), 0u);
            put(rt, frame.at(0x18u), 0u);
            // The scene's flag (read after two lookups) arms on the first entry that gets here and ends the call.
            const u32 enabled = call(rt, ctx, 0x088D62FCu, {course});
            const bool checked = enabled == 1u && call(rt, ctx, 0x088DB2C8u, {world_now(), id}) != 0u;
            const u32 flag = rt.memory().load8(scene);
            if (checked && flag == 0u) {
                rt.memory().store8(scene, 1u);
                ctx.gpr[2] = 0u;
                return;
            }
            if (checked || flag != 0u) {
                // The per-entry view: the record must be at least the second variant, and the entry's slot in the world's
                // table decides which of the two fixes runs.
                if (static_cast<s32>(word(rt, frame.at(0xCCu))) >= 2) {
                    element = call(rt, ctx, 0x088DF160u, {world_now(), id});
                    if (call(rt, ctx, 0x088D62FCu, {course}) != 0u) {
                        if (call(rt, ctx, 0x088DF324u, {world_now(), id, 0u}) != 0x481907FFu) {
                            const u32 value = call(rt, ctx, 0x088DF160u, {world_now(), id});
                            const u32 difference = value - call(rt, ctx, 0x088DF324u, {world_now(), id, 0u});
                            if (difference != 0u) {
                                put(rt, frame.at(0xCu), difference);
                            } else if (id == word(rt, scene + 0x22Cu) &&
                                       static_cast<s32>(word(rt, scene + 0x300u)) >= 0) {
                                const u32 again = call(rt, ctx, 0x088DF160u, {world_now(), id});
                                put(rt, frame.at(0xCu), again - word(rt, scene + 0x2FCu));
                            }
                        }
                    } else {
                        if (word(rt, frame.at(0xF0u)) != 0u) {
                            const GuestResult result = call_guest(rt, ctx, 0x0888CAFCu, {self, id, 1u, 0u}, {});
                            ctx.gpr[2] = result.v0;
                            put(rt, frame.at(0xCu), result.v0);
                            put(rt, frame.at(0x10u), result.v1);
                        }
                        if (call(rt, ctx, 0x088DA1C8u, {world_now(), id}) == 1u) {
                            const GuestResult result = call_guest(rt, ctx, 0x0888CAFCu, {self, id, 1u, 1u}, {});
                            ctx.gpr[2] = result.v0;
                            put(rt, frame.at(0x14u), result.v0);
                            put(rt, frame.at(0x18u), result.v1);
                        }
                    }
                } else {
                    element = 0x481907FFu;  // the placeholder the asm loads into s2 in the branch's delay slot
                }
                if (word(rt, self + 0x1Cu) != 2u && call(rt, ctx, 0x08917898u, {manager()}) != 1u) {
                    // The manager's object loop: each object gets the two block writes when its two lookups answer. Both
                    // lookups take the index in a2 (the asm leaves a2 = s0 in the loop test's path).
                    u32 index2 = 0u;
                    while (static_cast<s32>(index2) < static_cast<s32>(call(rt, ctx, 0x08917840u, {manager()}))) {
                        if (call(rt, ctx, 0x08918438u, {manager(), id, index2}) != 0u)
                            call(rt, ctx, 0x0888B24Cu, {self, index2, element, frame.at(0xCu)});
                        if (call(rt, ctx, 0x08918438u, {manager(), word(rt, scene + 0x20Cu), index2}) != 0u)
                            call(rt, ctx, 0x0888B24Cu, {self, index2, 0u, frame.at(0x14u)});
                        index2 += 1u;
                    }
                }
            }
        }
        entry += 2u;
        index += 1u;
        stopped = index == static_cast<u32>(count);
    }

    // Second pass: one 5-word descriptor per id for the list at +0x18 (0xC tag, the id, two record words, a byte flag).
    u32 cursor = word(rt, frame.at(0x294u));
    u32 done = 0u;
    const u32 descriptor = frame.at(0x20u);
    u32 result = 0u;
    do {
        const u32 id = half(rt, cursor);
        put(rt, frame.at(0x20u), 0xCu);
        put(rt, frame.at(0x28u), id);
        done += 1u;
        const u32 first = call(rt, ctx, 0x088DA788u, {world_now(), id});
        put(rt, frame.at(0x2Cu), word(rt, first + 0x74u));
        const u32 second = call(rt, ctx, 0x088DA788u, {world_now(), id});
        put(rt, frame.at(0x30u), word(rt, second + 0x14u));
        cursor += 2u;
        const u32 third = call(rt, ctx, 0x088DA788u, {world_now(), id});
        rt.memory().store8(frame.at(0x34u), rt.memory().load8(third + 0x199u) != 0u ? 1u : 0u);
        result = call(rt, ctx, 0x088936A4u, {word(rt, self + 0x18u), descriptor});
    } while (static_cast<u32>(count) != done);
    ctx.gpr[2] = result;
}
} // namespace
} // namespace new_batch_main_303
} // namespace gt::game

GT_DECOMP(0x0888DD84u, gt::game::new_batch_main_303::func_0888DD84, gt::ReturnKind::Word);

// ---- from main-session batch 305 (draft 2f561776764e8155436d90dc6a5ab8579887dbdb) ----
// New batch main 305 (two 563-instruction functions the gate could not run with useful inputs). Drafts written by hand
// from `tools.disasm`; the caller verifies. Structured C: named locals, `G[n]` only at the call boundary.
//
// Two traps read from the asm rather than copied: a delay slot runs before the call/branch it belongs to, and a
// branch-likely (`beql`, `bnel`, `bc1fl`) executes its delay slot only when the branch is taken — that is why the
// guards below look inverted against the asm's fall-through. `v0` is set on every exit path the asm exits on.
// The functions keep their float/callee-saved state in C++ locals; the guest-visible callee-saved registers are
// therefore left exactly as they entered, which is what the original's prologue saves and epilogue restores.
#include "decomp_registry.hpp"
#include "gt/game/hot_common.hpp"
#include "guest_call.hpp"

#include <algorithm>
#include <bit>
#include <cstdint>
#include <initializer_list>
#include <limits>

namespace gt::game {
namespace new_batch_main_305 {
namespace {

using namespace gt::game::hot;
using psprecomp::AllegrexContext;
using psprecomp::Runtime;
using u32 = std::uint32_t;
using s32 = std::int32_t;

u32 call(Runtime &rt, AllegrexContext &ctx, u32 target, std::initializer_list<u32> arguments) {
    const GuestResult result = call_guest(rt, ctx, target, arguments, {});
    ctx.gpr[2] = result.v0;
    ctx.gpr[3] = result.v1;
    ctx.fpr[0] = result.f0;
    return result.v0;
}
float call_float(Runtime &rt, AllegrexContext &ctx, u32 target, std::initializer_list<u32> arguments,
                 std::initializer_list<float> floats) {
    const GuestResult result = call_guest(rt, ctx, target, arguments, floats);
    ctx.gpr[2] = result.v0;
    ctx.gpr[3] = result.v1;
    ctx.fpr[0] = result.f0;
    return result.f0;
}

u32 half_at(Runtime &rt, u32 address) { return rt.memory().load16(address); }
void put_half(Runtime &rt, u32 address, u32 value) { rt.memory().store16(address, static_cast<std::uint16_t>(value)); }
u32 byte_at(Runtime &rt, u32 address) { return rt.memory().load8(address); }
void put_byte(Runtime &rt, u32 address, u32 value) { rt.memory().store8(address, static_cast<std::uint8_t>(value)); }

// The compiler's float-to-unsigned: below 2^31 a truncation, from 2^31 on truncate value - 2^31 and set the top bit
// (`trunc.w.s` + `c.le.s` + `sub.s` + `or 0x80000000`, as the original emits it twice).
u32 float_to_unsigned(AllegrexContext &ctx, float value) {
    const float limit = std::bit_cast<float>(0x4F000000u);
    if (!(limit <= value)) return ctx.fpu_float_to_word(value, 1u);
    return ctx.fpu_float_to_word(value - limit, 1u) | 0x80000000u;
}
// `trunc.w.s` alone (toward zero, NaN/out of range saturating as the recompiler models the PSP's conversion).
s32 float_to_signed(AllegrexContext &ctx, float value) {
    return static_cast<s32>(ctx.fpu_float_to_word(value, 1u));
}
// A `div` as the recompiler models it: by zero, lo = 0xFFFFFFFF for a non-negative dividend and 1 otherwise.
s32 divide(s32 dividend, s32 divisor) {
    if (divisor == 0) return static_cast<s32>(dividend >= 0 ? 0xFFFFFFFFu : 1u);
    if (dividend == std::numeric_limits<s32>::min() && divisor == -1) return dividend;
    return dividend / divisor;
}
// A `mult`'s low word (unsigned wrap is the same 32 bits as the signed product's low word).
u32 wrap_mul(s32 left, s32 right) { return static_cast<u32>(left) * static_cast<u32>(right); }
// `min` keeps its signed saturating range: 0x7FFF above, -0x8000 below.
s32 clamp_sample(s32 value) {
    value = std::min<s32>(0x7FFF, value);
    return value < -0x8000 ? -0x8000 : value;
}

// ---------------------------------------------------------------------------------------------------------------------
// 0x088F4C70 (a0 = car object, a1 = car parameter/physics object, a2 = race/world object, a3 = car draw link).
//
// Writes the wheel/detail display-list packet of one car: it reads the car's +8 display list (a word-offset cursor at
// +0x404, each entry advancing it by the halfword at entry+4), builds a 0x13-word packet per wheel whose +0xC value is
// below 3 and that faces the view, then a second packet from the world's car record. The car's +0x10 == 3 is the
// "already released" early return. Evidence: the identical packet-cursor sequence at 0x088F5090 and the callers'
// signature (0x088F553C tail-calls it with r4, r5, r6, t0).
// ---------------------------------------------------------------------------------------------------------------------

// ---------------------------------------------------------------------------------------------------------------------
// 0x08B83234 (a1 = audio channel object; its +4 is the sceAudio channel). The audio mixer thread: it fills the two
// 0x700-byte mix buffers at 0x08D72ED4 from the eight voice records at 0x08D73CD4 (0x40 bytes each) and submits each
// with sceAudioOutputBlocking (0x08C7ABA0, NID 0x136CAF51), one region per pass, until the stop flag at 0x08D72E50
// becomes non-zero; with no voice active it waits on the event flag at 0x08D740E8 (0x08C7AA10) first, and it ends by
// submitting an empty buffer and calling sceKernelExitThread (0x08C7AAA8, NID 0xAA73C935).
// The two voice parameter tables are 0x08D73CD4 (source/state, +0x18 = flags) and 0x08D73ED4 (the copy source);
// the 0x70-byte mix staging buffer pointer is at 0x08D740E4, the 16-byte decode input at 0x08D740E0 and the per-voice
// decode table at 0x08D73D04 + 0x40 * voice. Flags: 0x400 = mix without staging, 0x100 = PCM source at +0,
// 0x200 = 0x70-byte blocks instead of 0x38, bit 0 = build the block from the record's own ring wrap, 0x10 = per-sample
// volume ramp from +0x38 down to +0x3C, 0x10000/0x20000/0x40000 = copy the parameter blocks back after the ramp.
// ---------------------------------------------------------------------------------------------------------------------
constexpr u32 kMixBuffers = 0x08D72ED4u;
constexpr u32 kVoices = 0x08D73CD4u;
constexpr u32 kVoiceParams = 0x08D73ED4u;
constexpr u32 kDecodeTables = 0x08D73D04u;
constexpr u32 kDecodeInput = 0x08D740E0u;
constexpr u32 kStaging = 0x08D740E4u;
constexpr u32 kEventFlag = 0x08D740E8u;
constexpr u32 kActiveFlag = 0x08D72E50u;

void copy_bytes(Runtime &rt, u32 destination, u32 source, u32 count) {
    for (u32 index = 0; index < count; ++index) rt.memory().store8(destination + index, rt.memory().load8(source + index));
}

// flags & 1 == 0: a full block, or zero the 0x70-byte staging buffer and copy what the record still has.
void pcm_plain(Runtime &rt, u32 voice, u32 source, u32 block) {
    const u32 staging = word(rt, kStaging);
    const s32 length = static_cast<s32>(word(rt, voice + 4u));
    const s32 offset = static_cast<s32>(word(rt, voice + 0x20u));
    if (length < offset + static_cast<s32>(block)) {
        for (u32 index = 0; index < 0x70u; ++index) rt.memory().store8(staging + index, 0u);
        copy_bytes(rt, staging, source + static_cast<u32>(offset), static_cast<u32>(length - offset));
        put(rt, voice + 0x20u, 0u);
        put(rt, voice + 0x1Cu, 0u);  // the record is exhausted: idle it (0x8396C -> 0x837DC clears it)
    } else {
        copy_bytes(rt, staging, source + static_cast<u32>(offset), block);
        put(rt, voice + 0x20u, static_cast<u32>(offset) + block);
    }
}

// flags & 1 != 0, short read: copy the tail from the current offset, then repeat the record from its start until the
// block is full; the offset left behind is the wrap remainder.
void pcm_wrap(Runtime &rt, u32 voice, u32 source, u32 staging, s32 length, s32 offset, u32 block) {
    const u32 first = static_cast<u32>(length - offset);
    copy_bytes(rt, staging, source + static_cast<u32>(offset), first);
    put(rt, voice + 0x20u, 0u);
    u32 done = first;
    u32 remaining = block - done;
    while (static_cast<s32>(word(rt, voice + 4u)) < static_cast<s32>(remaining)) {
        const u32 period = word(rt, voice + 4u);
        copy_bytes(rt, staging + done, source, period);
        done += period;
        remaining -= period;
    }
    copy_bytes(rt, staging + done, source, remaining);
    put(rt, voice + 0x20u, remaining);
}

// flags & 1 != 0: a full block, an exact-fit wrap (the offset returns to the wrap remainder), or pcm_wrap when the
// record has less than one block left.
void pcm_ring(Runtime &rt, u32 voice, u32 source, u32 block) {
    const u32 staging = word(rt, kStaging);
    const s32 length = static_cast<s32>(word(rt, voice + 4u));
    const s32 offset = static_cast<s32>(word(rt, voice + 0x20u));
    if (length < static_cast<s32>(block)) {
        pcm_wrap(rt, voice, source, staging, length, offset, block);
        return;
    }
    if (offset + static_cast<s32>(block) < length) {
        copy_bytes(rt, staging, source + static_cast<u32>(offset), block);
        put(rt, voice + 0x20u, static_cast<u32>(offset) + block);
        return;
    }
    const u32 first = static_cast<u32>(length - offset);
    copy_bytes(rt, staging, source + static_cast<u32>(offset), first);
    put(rt, voice + 0x20u, 0u);
    copy_bytes(rt, staging + first, source, block - first);
    put(rt, voice + 0x20u, block - first);
}

// One ADPCM block through 0x08B83B50 (16 compressed bytes from the record at +0, table 0x08D73D04 + 0x40 * voice):
// type 2 honours the block/loop result, type 1 fills from the record's loop point when the read wraps, type 0 only
// advances the read offset.
void decode_voice(Runtime &rt, AllegrexContext &ctx, u32 voice_index, u32 voice, u32 type) {
    const u32 staging = word(rt, kStaging);
    const u32 input = word(rt, kDecodeInput);
    const u32 table = kDecodeTables + (voice_index << 6);
    const s32 length = static_cast<s32>(word(rt, voice + 4u));
    u32 offset = word(rt, voice + 0x20u);

    if (type == 2u) {
        if (length < 0x10) return;
        if (length < static_cast<s32>(offset + 0x10u)) {
            put(rt, voice + 0x20u, 0u);
            put(rt, voice + 0x1Cu, 0u);
            return;
        }
    } else if (type == 1u) {
        if (length < 0x10) return;
        if (length < static_cast<s32>(offset + 0x10u)) {
            offset = word(rt, voice + 0x10u);
            put(rt, voice + 0x20u, offset);
        }
    } else {
        if (length < static_cast<s32>(offset + 0x10u)) {
            put(rt, voice + 0x20u, 0u);
            put(rt, voice + 0x1Cu, 0u);
            return;
        }
    }

    copy_bytes(rt, input, word(rt, voice) + offset, 0x10u);
    if (type == 0u) put(rt, voice + 0x20u, offset + 0x10u);
    const u32 result = call(rt, ctx, 0x08B83B50u, {staging, input, table});
    if (type == 0u) return;
    if (result == 3u) {
        put(rt, voice + 0x14u, word(rt, voice + 0x20u));
        put(rt, voice + 0x20u, word(rt, voice + 0x10u));
    } else if (result == 6u) {
        const u32 current = word(rt, voice + 0x20u);
        put(rt, voice + 0x20u, current + 0x10u);
        put(rt, voice + 0x10u, current);
    } else {
        put(rt, voice + 0x20u, word(rt, voice + 0x20u) + 0x10u);
    }
}

// The parameter-block write-back after a volume ramp reaches its end (flags bit 16/17/18 select how much).
void copy_voice_params(Runtime &rt, u32 voice, u32 params, u32 mask) {
    u32 updated = mask & ~(1u << 20u);
    put(rt, voice + 0x18u, updated);
    put(rt, voice + 0x3Cu, 0u);
    if ((updated & 0x10000u) != 0u) {
        const u32 half30 = half_at(rt, params + 0x30u);
        const u32 half32 = half_at(rt, params + 0x32u);
        const u32 at1c = word(rt, params + 0x1Cu);
        const u32 at20 = word(rt, params + 0x20u);
        const u32 at08 = word(rt, params + 8u);
        const u32 at0c = word(rt, params + 0xCu);
        const u32 at28 = word(rt, params + 0x28u);
        const u32 at2c = word(rt, params + 0x2Cu);
        updated &= ~(1u << 16u);
        put(rt, voice + 0x18u, updated);
        put(rt, voice + 0x1Cu, at1c);
        put(rt, voice + 0x20u, at20);
        put(rt, voice + 8u, at08);
        put(rt, voice + 0xCu, at0c);
        put_half(rt, voice + 0x30u, half30);
        put_half(rt, voice + 0x32u, half32);
        put(rt, voice + 0x28u, at28);
        put(rt, voice + 0x2Cu, at2c);
    } else if ((updated & 0x20000u) != 0u) {
        const u32 half30 = half_at(rt, params + 0x30u);
        const u32 half32 = half_at(rt, params + 0x32u);
        const u32 at1c = word(rt, params + 0x1Cu);
        const u32 at20 = word(rt, params + 0x20u);
        const u32 at28 = word(rt, params + 0x28u);
        const u32 at2c = word(rt, params + 0x2Cu);
        updated &= ~(1u << 17u);
        put(rt, voice + 0x18u, updated);
        put(rt, voice + 0x1Cu, at1c);
        put(rt, voice + 0x20u, at20);
        put_half(rt, voice + 0x30u, half30);
        put_half(rt, voice + 0x32u, half32);
        put(rt, voice + 0x28u, at28);
        put(rt, voice + 0x2Cu, at2c);
    } else if ((updated & 0x40000u) != 0u) {
        const u32 at1c = word(rt, params + 0x1Cu);
        updated &= ~(1u << 18u);
        put(rt, voice + 0x18u, updated);
        put(rt, voice + 0x1Cu, at1c);
    }
}

// The 28-sample mixing pass over the staging buffer (28 mono samples or 28 stereo frames) into the current 0x70-byte
// region of the mix buffer. Per sample: ramp the voice volume from +0x38 down to +0x3C by 1/127 steps, then add the
// sample scaled by the +8 (left) and +0xC (right) gains (divided by 127, then by 4096), clamped to 16 bits.
void mix_samples(Runtime &rt, u32 region, u32 voice, u32 params) {
    const u32 staging = word(rt, kStaging);
    for (u32 index = 0; index != 0x1Cu; ++index) {
        const u32 flags = word(rt, voice + 0x18u);
        if ((flags & 0x10u) == 0u) {
            put(rt, voice + 0x34u, 0x7Fu);
        } else {
            const s32 high = static_cast<s32>(word(rt, voice + 0x38u));
            const s32 low = static_cast<s32>(word(rt, voice + 0x3Cu));
            const u32 difference = static_cast<u32>(high) - static_cast<u32>(low);
            const s32 ratio = divide(static_cast<s32>((difference << 7) - difference), high);
            put(rt, voice + 0x34u, static_cast<u32>(ratio));
            if (ratio < 0) put(rt, voice + 0x34u, 0u);
            const s32 next = low + 1;
            put(rt, voice + 0x3Cu, static_cast<u32>(next));
            if (next >= high) copy_voice_params(rt, voice, params, flags);
        }

        const u32 volume = word(rt, voice + 0x34u);
        const u32 mix_flags = word(rt, voice + 0x18u);
        const bool pcm = (mix_flags & 0x100u) != 0u;
        const bool wide = (mix_flags & 0x200u) != 0u;
        const s32 left_gain = static_cast<s32>(word(rt, voice + 8u));
        const s32 right_gain = static_cast<s32>(word(rt, voice + 0xCu));

        s32 added_left;
        s32 added_right;
        if (pcm && wide) {
            // Stereo frames: sample 0 feeds the left gain (+8), sample 1 the right (+0xC).
            const s32 sample0 = static_cast<std::int16_t>(half_at(rt, staging + 4u * index));
            const s32 sample1 = static_cast<std::int16_t>(half_at(rt, staging + 4u * index + 2u));
            added_left = divide(wrap_mul(divide(static_cast<s32>(wrap_mul(left_gain, static_cast<s32>(volume))), 127), sample0), 4096);
            added_right =
                divide(wrap_mul(divide(static_cast<s32>(wrap_mul(right_gain, static_cast<s32>(volume))), 127), sample1), 4096);
        } else {
            // Mono source: one sample, the two gains panned left (+8) and right (+0xC).
            const s32 sample = static_cast<std::int16_t>(half_at(rt, staging + 2u * index));
            added_left = divide(wrap_mul(divide(static_cast<s32>(wrap_mul(left_gain, static_cast<s32>(volume))), 127), sample), 4096);
            added_right =
                divide(wrap_mul(divide(static_cast<s32>(wrap_mul(right_gain, static_cast<s32>(volume))), 127), sample), 4096);
        }

        const s32 left = static_cast<std::int16_t>(half_at(rt, region + 4u * index));
        const s32 right = static_cast<std::int16_t>(half_at(rt, region + 4u * index + 2u));
        const s32 mixed_left = static_cast<s32>(static_cast<u32>(left) + static_cast<u32>(added_left));
        const s32 mixed_right = static_cast<s32>(static_cast<u32>(right) + static_cast<u32>(added_right));
        put_half(rt, region + 4u * index, static_cast<u32>(clamp_sample(mixed_left)));
        put_half(rt, region + 4u * index + 2u, static_cast<u32>(clamp_sample(mixed_right)));
    }
}

// One voice of one 0x70-byte region. The record at 0x08D73CD4 + 0x40 * index is scanned on +0x1C (0 = idle); the
// matching parameter record sits at 0x08D73ED4 + 0x40 * index, the decode table at 0x08D73D04 + 0x40 * index.
void mix_voice(Runtime &rt, AllegrexContext &ctx, u32 region, u32 voice_index, u32 voice, u32 &processed) {
    processed += 1u;
    const u32 params = kVoiceParams + (voice_index << 6);
    const u32 flags = word(rt, voice + 0x18u);
    if ((flags & 0x400u) == 0u) {
        if ((flags & 0x100u) != 0u) {
            // PCM data at record+0, copied straight into the staging buffer.
            const u32 source = word(rt, voice);
            if (source != 0u) {
                const u32 block = (flags & 0x200u) != 0u ? 0x70u : 0x38u;
                if ((flags & 1u) != 0u) pcm_ring(rt, voice, source, block);
                else pcm_plain(rt, voice, source, block);
            }
        } else if (word(rt, voice) != 0u) {
            const u32 staging = word(rt, kStaging);
            for (u32 index = 0; index < 0x70u; ++index) rt.memory().store8(staging + index, 0u);
            const u32 type = byte_at(rt, voice + 0x18u);
            if (type == 1u) decode_voice(rt, ctx, voice_index, voice, 1u);
            else if (type == 0u) decode_voice(rt, ctx, voice_index, voice, 0u);
            else if (type == 2u) decode_voice(rt, ctx, voice_index, voice, 2u);
        }
    }
    mix_samples(rt, region, voice, params);
}


} // namespace
} // namespace new_batch_main_305
} // namespace gt::game

#define NEW305(address, name, kind) GT_DECOMP(address, gt::game::new_batch_main_305::name, gt::ReturnKind::kind)

// ---- from main-session batch 306 (draft ff6895b2c4e53728d9f1d6a10b2c3ef620d6afbe) ----
// Main-session batch 306: two large handler/initializer functions written by hand as structured C from
// `tools.disasm`. Draft only: no gate has verified them yet; every literal below is read from its own
// function's disassembly.
//
// 0x08964B48 is the callback 0x089645C4 (new_batch_main_52) registers with
// 0x08BE6154(holder, 0x08CA239C, 0, 0x08964B48): a0 unused, a1 = the method id (only 1 acts), a2 = the
// handler's argument block (its first word points at the object). For a method-1 call it walks the
// object's four colour components and hands them to 0x089FAFD4/0x089FB48C, or, when the object's
// `slot 0x78` answers non-zero, builds a four-pass table through 0x08B35840/0x08BE6028.
// 0x08911FAC is the (re)initializer of a large render/particle state object at a0: it copies the source
// object's (a2) transform values, keeps the six-float bounds of the source's element table, and sets up
// the state's sub-objects through 0x08911ED8/0x08911F48/0x08911D88.
#include "decomp_registry.hpp"
#include "gt/game/hot_common.hpp"
#include "guest_call.hpp"

#include <bit>
#include <cmath>
#include <cstdint>
#include <initializer_list>

namespace gt::game {
namespace new_batch_main_306 {
namespace {

using namespace gt::game::hot;
using psprecomp::AllegrexContext;
using psprecomp::Runtime;
using u32 = std::uint32_t;
using s32 = std::int32_t;
using s8 = std::int8_t;

// A guest call; afterwards v0 holds its result, as after the original's `jal`.
u32 call(Runtime &rt, AllegrexContext &ctx, u32 target, std::initializer_list<u32> arguments = {}) {
    ctx.gpr[2] = call_guest(rt, ctx, target, arguments);
    return ctx.gpr[2];
}

// A guest call with float arguments in $f12- and a float answer; v0, v1 and f0 land in the context as
// after the original's `jal`.
GuestResult call_f(Runtime &rt, AllegrexContext &ctx, u32 target, std::initializer_list<u32> arguments,
                   std::initializer_list<float> floats) {
    const GuestResult result = call_guest(rt, ctx, target, arguments, floats);
    ctx.gpr[2] = result.v0;
    ctx.gpr[3] = result.v1;
    ctx.fpr[0] = result.f0;
    return result;
}

// A `lw v0, slot(vtable of object); jalr v0` call: v1 = the vtable and v0 = the slot before the call.
u32 call_virtual(Runtime &rt, AllegrexContext &ctx, u32 object, u32 offset, std::initializer_list<u32> arguments) {
    const u32 table = word(rt, object);
    ctx.gpr[3] = table;
    return call_indirect(rt, ctx, word(rt, table + offset), arguments);
}
GuestResult call_virtual_f(Runtime &rt, AllegrexContext &ctx, u32 object, u32 offset, std::initializer_list<u32> arguments,
                           std::initializer_list<float> floats) {
    const u32 table = word(rt, object);
    ctx.gpr[3] = table;
    return call_indirect(rt, ctx, word(rt, table + offset), arguments, floats);
}

// The empty-object check 0x08A5BB7C the game calls with the class-name table 0x08CA230C before
// dereferencing a smart-pointer holder; it is called only when the holder is null (release build).
void require_object(Runtime &rt, AllegrexContext &ctx, u32 object) {
    if (object == 0u) call(rt, ctx, 0x08A5BB7Cu, {0x08CA230Cu});
}

// 0x08A5B9EC(holder): destroys the smart pointer (the object at a0, not the pointed-to object).
void release(Runtime &rt, AllegrexContext &ctx, u32 holder) { call(rt, ctx, 0x08A5B9ECu, {holder}); }

// The reference-counted release of a std::string's representation (same idiom as new_batch_main_52).
void string_release(Runtime &rt, AllegrexContext &ctx, u32 chars, u32 allocator) {
    const u32 representation = chars - 0xCu;
    if (representation == 0x08D74FD0u) return;
    if (static_cast<s32>(call(rt, ctx, 0x08B60804u, {chars - 4u, 0xFFFFFFFFu})) > 0) return;
    call(rt, ctx, 0x08B8542Cu, {representation, allocator});
}

// ---- 0x08964B48's shapes ----

// vtable[0x84](holder = a0, object = a1, index = a2) answers an element holder; its value is checked
// before the caller uses it. The original reloads the vtable from `object` again for the check.
u32 element(Runtime &rt, AllegrexContext &ctx, u32 object, u32 holder, u32 index) {
    require_object(rt, ctx, object);
    call_virtual(rt, ctx, object, 0x84u, {holder, object, index});
    const u32 value = word(rt, holder);
    require_object(rt, ctx, value);
    return value;
}

// vtable[0x3C]() of an element as the original converts it: negative gives 0, up to 255 scales, above
// 255 clamps at 255, and the result is divided by 255.
float color_component(Runtime &rt, AllegrexContext &ctx, u32 object) {
    const s32 value = static_cast<s32>(call_virtual(rt, ctx, object, 0x3Cu, {object}));
    if (value < 0) return 0.0f;
    if (value < 0x100) return static_cast<float>(value) / 255.0f;
    return 255.0f / 255.0f;
}

// 0x08964B48 (a0 unused, a1 = method id, a2 = handler block): v0 = 1 unless a1 == 1.

// ---- 0x08911FAC's shapes ----

// 0x08911F48(context = a0, field = a1, name = a2) creates/configures the sub-object at `field`.
void make_tuned(Runtime &rt, AllegrexContext &ctx, u32 context, u32 field, u32 name) {
    call(rt, ctx, 0x08911F48u, {context, field, name});
}

// The state's slot tuning: while the sub-object exists, slots 0x18 / 0x1C / 0x20 get one angle each.
void tune(Runtime &rt, AllegrexContext &ctx, u32 field, float first, float second, float third) {
    if (word(rt, field) == 0u) return;
    call_virtual_f(rt, ctx, word(rt, field), 0x18u, {word(rt, field)}, {first});
    call_virtual_f(rt, ctx, word(rt, field), 0x1Cu, {word(rt, field)}, {second});
    call_virtual_f(rt, ctx, word(rt, field), 0x20u, {word(rt, field)}, {third});
}

// 0x08911FAC (a0 = state object, a1 = owner/context, a2 = source object with a vtable).
// v0 is 0x08B3457C's answer on both exits.

} // namespace
} // namespace new_batch_main_306
} // namespace gt::game

#define MAIN306(address, name, kind) GT_DECOMP(address, gt::game::new_batch_main_306::name, gt::ReturnKind::kind)

// ---- from main-session batch 307 (draft e0cc8fc5ed284d9cfa5a3db18a4e4e7263f0fa43) ----
// New batch main 307: two large functions the synthetic gate could not run with useful inputs — a script command
// object's state machine, and the builder of the object's element list. Written from `tools.disasm`, structured C.
// The guest's smart-pointer and copy-on-write string bookkeeping (ll/sc count updates, dispose/destroy virtuals,
// `~basic_string`) is factored into the helpers below, so each case reads like the original's source would have.
//
// Branches: every case of the state machine and every path of the builder is written out (the gate ran neither
// function: the state machine calls through its vtable, which a synthetic case can only point at the arena).
#include "decomp_registry.hpp"
#include "gt/game/hot_common.hpp"
#include "guest_call.hpp"

#include <cstdint>
#include <initializer_list>

namespace gt::game {
namespace new_batch_main_307 {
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

// A call whose second word ($v1) the caller keeps too (a two-word result).
GuestResult call_two(Runtime &rt, AllegrexContext &ctx, u32 target, std::initializer_list<u32> arguments) {
    const GuestResult result = call_guest(rt, ctx, target, arguments, {});
    ctx.gpr[2] = result.v0;
    ctx.gpr[3] = result.v1;
    return result;
}

// The PSP's signed divide (`div rs, rt` then `mflo`). A zero divisor traps on the PSP, which the host cannot
// reproduce here, so the two special cases are written out the way the earlier batches did.
s32 divide(s32 dividend, s32 divisor) {
    if (divisor == 0) return dividend < 0 ? 1 : -1;
    if (dividend == -0x7FFFFFFF - 1 && divisor == -1) return -0x7FFFFFFF - 1;
    return dividend / divisor;
}

// ---- the counted blocks behind the engine's smart pointers ---------------------------------------------------------
// A counted object starts with vtable at +0, the strong count at +4 and the weak count at +8. The strong count is
// bumped with an `ll/sc` loop (a plain read-modify-write on one core); the last strong release disposes of the object
// through vtable slot 2 and then drops the weak count, whose last one destroys it through vtable slot 3. The loops
// leave v0 = 1 (the store's success flag), which callers read, so v0 is set here exactly where the original sets it.

void add_reference(Runtime &rt, AllegrexContext &ctx, u32 control) {
    if (control == 0u) return;
    put(rt, control + 4u, word(rt, control + 4u) + 1u);
    ctx.gpr[2] = 1u;
}

void drop_reference(Runtime &rt, AllegrexContext &ctx, u32 control) {
    if (control == 0u) return;
    const u32 count = word(rt, control + 4u);
    put(rt, control + 4u, count - 1u);
    if (count != 1u) {
        ctx.gpr[2] = 1u;
        return;
    }
    (void)call_indirect(rt, ctx, word(rt, word(rt, control) + 8u), {control});
    const u32 weak = word(rt, control + 8u);
    put(rt, control + 8u, weak - 1u);
    if (weak != 1u) {
        ctx.gpr[2] = 1u;
        return;
    }
    (void)call_indirect(rt, ctx, word(rt, word(rt, control) + 0xCu), {control});
}

// A smart-pointer assignment into the two words at `holder` (data at +0, control block at +4): the data word goes in
// first (the original keeps that store in the delay slot of the control comparison), then the new block is kept alive
// and the one the field held is dropped.
void assign_holder(Runtime &rt, AllegrexContext &ctx, u32 holder, u32 data, u32 control) {
    put(rt, holder, data);
    if (word(rt, holder + 4u) == control) return;
    add_reference(rt, ctx, control);
    const u32 previous = word(rt, holder + 4u);
    put(rt, holder + 4u, control);
    drop_reference(rt, ctx, previous);
}

// A `copy-on-write` string of the standard library: `slot` holds the data pointer, the 0xC bytes below it are the
// shared representation (length, capacity, count). `empty_rep` is the shared empty representation's data pointer;
// the count at rep-4 steps down through func_08B60804 and a non-positive answer frees the representation.
void destroy_string(Runtime &rt, AllegrexContext &ctx, u32 slot, u32 allocator, u32 empty_rep) {
    const u32 data = word(rt, slot);
    if (data - 0xCu == empty_rep) return;
    if (static_cast<s32>(call(rt, ctx, 0x08B60804u, {data - 4u, 0xFFFFFFFFu})) > 0) return;
    (void)call(rt, ctx, 0x08B93554u, {data - 0xCu, allocator});
}

// std::string built from the NUL-terminated text at `text` (func_08B93CD8(out, text, allocator)).
void make_string(Runtime &rt, AllegrexContext &ctx, u32 slot, u32 text, u32 allocator) {
    (void)call(rt, ctx, 0x08B93CD8u, {slot, text, allocator});
}

// A vector of 16-byte elements (two smart pointers each), as func_08B904D8 / func_08B8F81C / func_08B8FE44 /
// func_08B90024 and func_08B35254 take it: begin at +0, end at +4, capacity at +8.

constexpr u32 kEmptyStringRep = 0x08D75298u;  // the shared empty representation's data pointer of the wide string

// ---- 0x08BE2F7C ----------------------------------------------------------------------------------------------------
// a0 = the script command object. One step of its state machine: the dispatch virtual runs first, then the word at +4
// picks the case. Every case looks the parameter named by the string at +0x54 up on the object at +0x40, stores the
// answer into the object's smart pointers (+0x70/+0x74, +0x78/+0x7C, +0x80/+0x84) and reports through vtable slot 3.
// The object's own smart pointer (+0x20/+0x24) is copied into a local for the duration of the step and released at
// the exit; v0 is the last call's answer, or the count flag the original's `ll/sc` loops leave.

// ---- 0x08863D8C ----------------------------------------------------------------------------------------------------
// a0 = the object, a1 = element count, a2/a3 and t0/t1 = the two halves of the range the elements come from. With
// the object's smart pointers at +0x4490..0x449C still empty: build the two holders from the range (func_08963418),
// reserve `count` elements, fill them one by one (func_08962AC0) and move the whole list (vector at +0x44A0, two
// holders at +0x44AC and +0x44B4) in place of the member's. v0 = the "already built" answer 1, else the last call's.

} // namespace
} // namespace new_batch_main_307
} // namespace gt::game

#define NEW307(address, name, kind) GT_DECOMP(address, gt::game::new_batch_main_307::name, gt::ReturnKind::kind)

// ---- from main-session batch 310 (draft 1e19d5dc5b9095554f9333f507e32a2a80837358) ----
// New batch (main session 310). `tools.disasm` drafts, structured C, no gate run yet (draft-only task).
//
// 0x08AE4BB0 is the SGX sequencer's SESQ message evaluator (`sgxseq.c`, the file name logged by its own default arm):
// a1 is the message object, a0 the interpreter context it hands to the handlers, a2 a nonzero flag. Its inline handler
// pointers sit at +0x34 / +0x38 of the object (not behind a vtable word), +0x48 is a word saved at entry and restored
// by three arms, +0x4C is cleared with it, +0x55 is the "unknown message" flag byte, and +0x10 is the object case 0xF9
// asks through +0x10 -> +8. The opcode comes from the object's fn_34 slot once it is >= 0xA0 (below that the object is
// expanded through fn_38 and re-asked); the table at 0x08C91574 maps opcodes 0xB0..0xFF to the arms below, the inner
// table 0x08C916B4 maps 0xE0..0xE8 to the arithmetic/bit operators.
//
// Every arm ends in the shared epilogue, which returns v1 (`addu v0, v1, zero`): 1 for "handled", 0 for "the handler took
// the message object over" (the arms that store +0x48/+0x4C). No arm falls through into another; the arms the table
// leaves out (0xB4..0xBF, 0xC4..0xCF, 0xD6..0xDF, 0xE9..0xEF, 0xFC..0xFD) run the "unknown SESQ message" arm.
//
// The reads of `func_08AE3DB4(self, default)` are in the order the calls run, not the order the delay slots write the
// saved registers: a `jal`'s delay slot runs before its callee, so the value moved into sN there is the *previous*
// call's result (the traps in docs/agents/decomp-workflow.md). Each evaluation's default is the a1 the arm sets.
//
// `tools.literal_check` reports the 37 arm labels (0xB1..0xFF): they are the handler table's own data at 0x08C91574, not
// an instruction operand of this function, so the tool cannot see them and they belong in its --allow list.
// `tools.sp_loads` / `tools.arg_reads` / `tools.frame_audit` are clean.
#include "decomp_registry.hpp"
#include "gt/game/hot_common.hpp"
#include "guest_call.hpp"

#include <cstdint>
#include <initializer_list>

namespace gt::game {
namespace new_batch_main_310 {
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
void put8(Runtime &rt, u32 address, u32 value) { rt.memory().store8(address, static_cast<std::uint8_t>(value)); }
// func_08AE3DB4(self, default): evaluates the next value of the message object.
u32 evaluate(Runtime &rt, AllegrexContext &ctx, u32 self, u32 deflt) {
    return call(rt, ctx, 0x08AE3DB4u, {self, deflt});
}
// The shared epilogue: `addu v0, v1, zero` returns v1 in v0.
void finish(AllegrexContext &ctx, u32 value) {
    ctx.gpr[3] = value;
    ctx.gpr[2] = value;
}
// The three arms that gave the message object to a handler store the word read from +0x48 at entry back and clear +0x4C.
void keep_message(Runtime &rt, u32 self, u32 saved) {
    put(rt, self + 0x48u, saved);
    put(rt, self + 0x4Cu, 0u);
}
// The PSP's `div` in LO: a zero divisor (impossible here, func_08AE4BA4 replaces it) leaves the dividend, and the
// overflow INT_MIN / -1 leaves INT_MIN as the ALU and the recompiler do.
u32 div_lo(u32 dividend, u32 divisor) {
    if (divisor == 0u) return dividend;
    if (dividend == 0x80000000u && divisor == 0xFFFFFFFFu) return 0x80000000u;
    return static_cast<u32>(static_cast<s32>(dividend) / static_cast<s32>(divisor));
}
// The same in HI: the remainder.
u32 div_hi(u32 dividend, u32 divisor) {
    if (divisor == 0u) return dividend;
    if (dividend == 0x80000000u && divisor == 0xFFFFFFFFu) return 0u;
    return static_cast<u32>(static_cast<s32>(dividend) % static_cast<s32>(divisor));
}

// 0x08AE4BB0 (a0 = interpreter context, a1 = SESQ message object, a2 = flag): dispatch the object's message opcode.

// ----------------------------------------------------------------------------------------------------------------
// 0x08B7A3BC: qsort(base = a0, count = a1, size = a2, compare = a3) -- the Bentley & McIlroy qsort the PSP libc
// carries (insertion sort below 7 elements, median-of-three for 8..40, median-of-nine above 40, the partition with the
// pa/pb/pc/pd cursors, vecswap, then the smaller half recurses and the larger one loops). `swaptype` is SWAPINIT:
// 0 when base and size are 4-aligned and size == 4 (a bare word swap), 1 when both are 4-aligned and size is not 4
// (whole words), 2 otherwise (bytes).
//
// The function returns nothing (v0 is whatever the last comparator call left); the caller at hot_batch_88 ignores it,
// so it is registered Void. `swap_cnt` records that an element equal to the pivot was seen; a partition that saw none
// finishes with an insertion sort over the whole range instead of recursing (the `beqz s6` at 0x08B7A4E0).
//
// `tools.sp_loads` lists five `lw s0/s6, 0/4/8(sp)`: those slots are not saved callee-saved registers but the med3
// arguments spilled at 0x08B7A860 (pm - d) and 0x08B7A8A0 (pn - 2d) and the `base + size` copy at 0x08B7A4B0; the C
// keeps all three as locals, so the reloads have nothing to model. `tools.literal_check`, `tools.arg_reads` and
// `tools.frame_audit` are clean for this function.

// swapfunc(a, b, n, swaptype): `n / 4` words when swaptype <= 1, `n` bytes otherwise. The loops are do-while loops
// (`bgtz` after the decrement), so a zero count still moves one unit -- unreachable from the arithmetic below.
void swap_range(Runtime &rt, u32 swaptype, u32 x, u32 y, u32 bytes) {
    if (swaptype <= 1u) {
        s32 count = static_cast<s32>(bytes / 4u);
        do {
            const u32 first = word(rt, x);
            const u32 second = word(rt, y);
            put(rt, x, second);
            put(rt, y, first);
            x += 4u;
            y += 4u;
        } while (--count > 0);
    } else {
        s32 count = static_cast<s32>(bytes);
        do {
            const std::uint8_t first = rt.memory().load8(x);
            const std::uint8_t second = rt.memory().load8(y);
            rt.memory().store8(x, second);
            rt.memory().store8(y, first);
            ++x;
            ++y;
        } while (--count > 0);
    }
}
// swap(a, b): one word when swaptype == 0, swapfunc over `size` bytes otherwise.
void swap_one(Runtime &rt, u32 swaptype, u32 x, u32 y, u32 size) {
    if (swaptype == 0u) {
        const u32 first = word(rt, x);
        const u32 second = word(rt, y);
        put(rt, x, second);
        put(rt, y, first);
        return;
    }
    swap_range(rt, swaptype, x, y, size);
}
// vecswap(a, b, n): always swapfunc (no single-word fast path), and nothing for an empty range.
void vec_swap(Runtime &rt, u32 swaptype, u32 x, u32 y, u32 bytes) {
    if (bytes != 0u) swap_range(rt, swaptype, x, y, bytes);
}
// The comparator call leaves its answer in v0 as the original's `jalr` does.
s32 compare(Runtime &rt, AllegrexContext &ctx, u32 function, u32 x, u32 y) {
    ctx.gpr[2] = call_guest(rt, ctx, function, {x, y});
    return static_cast<s32>(ctx.gpr[2]);
}
// med3(a, b, c): the middle of the three, with the comparator calls the original makes (and no more).
u32 median3(Runtime &rt, AllegrexContext &ctx, u32 compare_at, u32 x, u32 y, u32 z) {
    if (compare(rt, ctx, compare_at, x, y) < 0) {
        if (compare(rt, ctx, compare_at, y, z) < 0) return y;
        return compare(rt, ctx, compare_at, x, z) < 0 ? z : x;
    }
    if (compare(rt, ctx, compare_at, y, z) > 0) return y;
    return compare(rt, ctx, compare_at, x, z) < 0 ? x : z;
}
// The insertion sort of the original (its `n < 7` arm and the swap_cnt == 0 arm): [base, base + count * size).
void insertion_sort(Runtime &rt, AllegrexContext &ctx, u32 compare_at, u32 base, u32 count, u32 size, u32 swaptype) {
    const u32 end = base + count * size;
    for (u32 position = base + size; position < end; position += size) {
        u32 previous = position;
        while (previous > base) {
            const u32 before = previous - size;
            if (compare(rt, ctx, compare_at, before, previous) <= 0) break;
            swap_one(rt, swaptype, previous, before, size);
            previous = before;
        }
    }
}

} // namespace
} // namespace new_batch_main_310
} // namespace gt::game

#define MAIN310(address, name, kind) GT_DECOMP(address, gt::game::new_batch_main_310::name, gt::ReturnKind::kind)

