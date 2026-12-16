// New batch (main-session batch 231): functions the extra seeds made emittable, written as structured C from
// `tools.disasm`. Draft only — not through the differential gate yet. No names: none has evidence.
// Not drafted here (seen, left alone): 0x08882030 (its pivot loop walks 18 words from sp while only the first seven
// are written, so it reads its own saved registers and the caller's frame — the frame has to be modelled word for word
// before the gate can compare it) and 0x08B30A6C (it hands 0x08B308FC and 0x08B30660 an $a1 that only the preceding
// 0x08B2F774 call's leftover can supply, and both callees read $a1 before writing it).
#include "decomp_registry.hpp"
#include "gt/game/hot_common.hpp"
#include "guest_call.hpp"

#include <array>
#include <bit>
#include <cmath>
#include <cstdint>
#include <initializer_list>

namespace gt::game {
namespace new_batch_main_231_s1 {
namespace {

using namespace gt::game::hot;
using psprecomp::AllegrexContext;
using psprecomp::Runtime;
using u8 = std::uint8_t;
using u16 = std::uint16_t;
using u32 = std::uint32_t;

// A guest call; afterwards `v0` holds its result, as after the original's `jal`.
u32 call(Runtime &rt, AllegrexContext &ctx, u32 target, std::initializer_list<u32> arguments = {}) {
    ctx.gpr[2] = call_guest(rt, ctx, target, arguments);
    return ctx.gpr[2];
}

// A call whose answer is a two-word struct in $v0/$v1 (`lw a1, 0(v1)` and friends read the second word).
struct Pair {
    u32 v0;
    u32 v1;
};
Pair call_pair(Runtime &rt, AllegrexContext &ctx, u32 target, std::initializer_list<u32> arguments,
               std::initializer_list<float> floats = {}) {
    const GuestResult result = call_guest(rt, ctx, target, arguments, floats);
    ctx.gpr[2] = result.v0;
    ctx.gpr[3] = result.v1;
    ctx.fpr[0] = result.f0;
    return {result.v0, result.v1};
}

// The same for a callee that answers in $f0.
float call_float(Runtime &rt, AllegrexContext &ctx, u32 target, std::initializer_list<u32> arguments,
                 std::initializer_list<float> floats) {
    const GuestResult result = call_guest(rt, ctx, target, arguments, floats);
    ctx.gpr[2] = result.v0;
    ctx.gpr[3] = result.v1;
    ctx.fpr[0] = result.f0;
    return result.f0;
}

u32 byte_at(Runtime &rt, u32 address) { return rt.memory().load8(address); }
u32 half_at(Runtime &rt, u32 address) { return rt.memory().load16(address); }
void put_byte(Runtime &rt, u32 address, u32 value) { rt.memory().store8(address, static_cast<u8>(value)); }
void put_half(Runtime &rt, u32 address, u32 value) { rt.memory().store16(address, static_cast<u16>(value)); }

// s0-s7, fp and f20-f31 are callee-saved: the original keeps values in them and gives the caller's back on every exit.
class SavedRegisters {
public:
    explicit SavedRegisters(AllegrexContext &ctx) : ctx_(ctx) {
        for (unsigned i = 0; i < 8u; ++i) gpr_[i] = ctx.gpr[16u + i];
        fp_ = ctx.gpr[30];
        for (unsigned i = 0; i < 12u; ++i) fpr_[i] = ctx.fpr[20u + i];
    }
    ~SavedRegisters() {
        for (unsigned i = 0; i < 8u; ++i) ctx_.gpr[16u + i] = gpr_[i];
        ctx_.gpr[30] = fp_;
        for (unsigned i = 0; i < 12u; ++i) ctx_.fpr[20u + i] = fpr_[i];
    }
    SavedRegisters(const SavedRegisters &) = delete;
    SavedRegisters &operator=(const SavedRegisters &) = delete;

private:
    AllegrexContext &ctx_;
    u32 gpr_[8];
    u32 fp_;
    float fpr_[12];
};

void swap_floats(Runtime &rt, u32 first, u32 second) {
    const float value = float_at(rt, first);
    put_float(rt, first, float_at(rt, second));
    put_float(rt, second, value);
}

// 0x088C58F0 (a0 = object, a1/a2/a3 = three float outputs, t0/t1/t2 = three word outputs, $f12-$f15 = x/y/z/w, plus
// the two words at the caller's stack top): asks the object's virtual at +8 whether the point is inside, then resolves
// the four corner offsets through 0x088C5834 and writes the chosen distances out. v0 = 1 when the point was hit, else 0.

// 0x08A511E0 (a0 = object, a1 = a name/handle argument): fills the object from a 0xA8-byte descriptor the file helpers
// read into its frame, allocates the two strips and the two line tables, then starts the worker thread at 0x08A5176C.
// Every failure path logs 0x08CF6D34 and returns.

// 0x08A7A0D8 (a0 = map holder whose tree header sits at +0x10, a1 = key pointer, a2 = value holder pointer): the map's
// insert: an existing key gets the value assigned (a null value erases the node and frees it); when the value's object
// answers its +0x28 virtual the value goes through its +0x64 instead; a missing key gets a node built from the key and
// inserted at the lower bound, creating the tree header when the map is empty. When the map empties, the header is
// destroyed and the tree pointer cleared.

// 0x08B036F8 (a0 = object with a candidate count in bits 25-29 of +0x1FC and a byte-pair array at +0x1C0, a1 = a target
// object, a2/a3 = two position sources, t0 = a float distance output, t1 = a vector output, t2 = a float output): walks
// the object's byte pairs, measures each candidate's distance and keeps the nearest one. v0 = the chosen pair's index,
// or -1 when no candidate was closer than zero.

// FPU ops with the asm's operand order (fs first): on x86 two NaN inputs give the first operand's payload, and a plain
// `a + b` or `a * b` may be compiled with the operands swapped (the same helpers as fz-08AFED50-6.cpp).
inline bool fpu_nan_operand(float a, float b, float &out) {
    if (std::isnan(a)) { out = std::bit_cast<float>(std::bit_cast<std::uint32_t>(a) | 0x00400000u); return true; }
    if (std::isnan(b)) { out = std::bit_cast<float>(std::bit_cast<std::uint32_t>(b) | 0x00400000u); return true; }
    return false;
}
inline float fadd_o(float a, float b) { float r; return fpu_nan_operand(a, b, r) ? r : a + b; }
inline float fsub_o(float a, float b) { float r; return fpu_nan_operand(a, b, r) ? r : a - b; }
inline float fmul_o(float a, float b) {
    if ((std::isinf(a) && b == 0.0f) || (std::isinf(b) && a == 0.0f)) return std::bit_cast<float>(0x7FC00000u);
    float r; return fpu_nan_operand(a, b, r) ? r : a * b;
}

// 0x08C53264 (a0 = a 3x3 matrix in nine words, a1 = the three-float answer, a2 = the three-float right-hand side):
// solves the system on a frame copy — pivots by swapping the matrix's columns and the vector's entries (the pivot is the
// largest magnitude found in the step's column), eliminates below it with 0x08B4D650, then substitutes back into the
// answer. v0 = 1 when it solved, 0 when a pivot was exactly zero.
void func_08C53264(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { GuestFrame frame(ctx, 0x90u);
    const u32 matrix = ctx.gpr[4];
    const u32 answer = ctx.gpr[5];
    const u32 rhs = ctx.gpr[6];
    SavedRegisters saved(ctx);
    const u32 copy = frame.at(0x0Cu);
    const u32 vector = frame.at(0x00u);
    for (u32 i = 0; i < 9u; ++i) put_float(rt, copy + 4u * i, float_at(rt, matrix + 4u * i));
    for (u32 i = 0; i < 3u; ++i) put_float(rt, vector + 4u * i, float_at(rt, rhs + 4u * i));
    put(rt, frame.at(0x30u), answer);
    u32 t6 = 4u;  // $t6 = 4 + 4 * step, spilled at sp+0x40 around every call and reloaded after it
    for (u32 step = 0; step < 3u; ++step) {
        const u32 next = step + 1u;
        float largest = std::fabs(float_at(rt, copy + 16u * step));
        if (next < 3u) {
            for (u32 column = next; column != 3u; ++column) {
                const float candidate = std::fabs(float_at(rt, copy + 12u * step + t6 + 4u * (column - next)));
                if (largest < candidate) {
                    largest = candidate;
                    swap_floats(rt, copy + 4u * step, copy + 4u * column);
                    swap_floats(rt, copy + 4u * (next + 2u), copy + 4u * (3u + column));
                    swap_floats(rt, copy + 4u * (next + 5u), copy + 4u * (6u + column));
                    swap_floats(rt, vector + 4u * step, vector + 4u * column);
                }
            }
        }
        if (largest == 0.0f) {
            ctx.gpr[2] = 0u;
            return;
        }
        if (next < 3u) {
            u32 s1 = t6;
            for (u32 row = next; row != 3u; ++row) {
                const float factor = -float_at(rt, copy + 12u * step + s1) / float_at(rt, copy + 16u * step);
                s1 += 4u;
                put(rt, frame.at(0x40u), t6);  // the original spills $t6 here before each jal ...
                // $a3 still holds the last column loop's `copy + 4 * step` when the original calls; the callee reads it.
                call_float(rt, ctx, 0x08B4D650u, {copy, row, step, copy + 4u * step}, {factor});
                t6 = word(rt, frame.at(0x40u));  // ... and reloads it in the loop's last delay slot
                put_float(rt, vector + 4u * row,
                          fadd_o(float_at(rt, vector + 4u * row), fmul_o(factor, float_at(rt, vector + 4u * step))));
            }
        }
        t6 += 4u;
    }
    // the original reloads the answer pointer from sp+0x30 (a call may have changed that slot)
    const u32 answer_out = word(rt, frame.at(0x30u));
    for (u32 i = 0; i < 3u; ++i) {
        const u32 index = 2u - i;      // t0: 2, 1, 0
        const u32 base = index + 1u;   // a3: 3, 2, 1
        const u32 dst = answer_out + 4u * index;
        float value = float_at(rt, vector + 4u * index);
        put_float(rt, dst, value);
        if (base < 3u) {
            u32 from = answer_out + 4u * base;
            u32 factor_at = frame.at(0x38u - 0x10u * i);
            for (u32 k = base; k != 3u; ++k) {
                value = fsub_o(value, fmul_o(float_at(rt, from), float_at(rt, factor_at)));
                from += 4u;
                factor_at += 0xCu;
                put_float(rt, dst, value);
            }
        }
        put_float(rt, dst, value / float_at(rt, frame.at(0x2Cu - 0x10u * i)));
    }
    ctx.gpr[2] = 1u;
}
} // namespace
} // namespace new_batch_main_231_s1
} // namespace gt::game

#define NEW231(address, name, kind) GT_DECOMP(address, gt::game::new_batch_main_231_s1::name, gt::ReturnKind::kind)
NEW231(0x08C53264u, func_08C53264, Word);
