// Main-session batch 468: functions whose earlier drafts mismatched the differential gate. Written by hand as
// structured C from `tools/disasm` (m2c / Ghidra pseudocode as reading aids only). Draft, unverified here: the
// writer does not run the gate. Every body keeps the original's call order, the value a `jal` delay slot stores
// (it happens BEFORE the call), every argument register a callee reads, and v0 / v1 as the asm leaves them on
// every exit path. Callee-saved registers are set only where the asm sets them and the caller's values come back.
// No names: none has evidence.
#include "gt/fpu.hpp"
#include "decomp_registry.hpp"
#include "gt/game/hot_common.hpp"
#include "guest_call.hpp"

#include <bit>
#include <cstdint>
#include <initializer_list>

namespace gt::game {
namespace new_batch_main_468 {
namespace {

using namespace gt::game::hot;
using psprecomp::AllegrexContext;
using psprecomp::Runtime;
using u32 = std::uint32_t;
using s32 = std::int32_t;

inline s32 signed_of(u32 value) { return static_cast<s32>(value); }

// A guest call: v0 / v1 / f0 of the callee are what the next instruction sees.
GuestResult call_keep(Runtime &rt, AllegrexContext &ctx, u32 target, std::initializer_list<u32> arguments) {
    const GuestResult result = call_guest(rt, ctx, target, arguments, {});
    ctx.gpr[2] = result.v0;
    ctx.gpr[3] = result.v1;
    ctx.fpr[0] = result.f0;
    return result;
}

// A guest call with the argument registers written like the original writes them before the jal (a0-a3, t0-t3).
u32 call_set(Runtime &rt, AllegrexContext &ctx, u32 target, std::initializer_list<u32> arguments) {
    unsigned reg = 4u;
    for (const u32 argument : arguments) {
        if (reg <= 11u) ctx.gpr[reg++] = argument;
    }
    return call_keep(rt, ctx, target, arguments).v0;
}

// s0-s7, fp and ra are callee-saved: the body sets them where the asm sets them, the caller's values come back.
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

// --- the two sprite submissions 0x088C7948 / 0x088C9918 ------------------------------------------------------------
//
// The packed colour the submissions send: 255 unless `raw` is below `limit`; then the scaled value (raw * 0.125, or
// raw / limit for the second) is used — negative answers 0, above 1.0 answers scaled * 255, and the range in between
// stays 255. The word keeps the byte in bits 24..31 and 0xFFFFFF below it unless the value does not fit a byte.
u32 sprite_colour(float raw, float limit, bool eighth) {
    float value = std::bit_cast<float>(0x437F0000u);  // 255.0
    if (raw < limit) {
        const float scaled = eighth ? psp_mul(raw, std::bit_cast<float>(0x3E000000u)) : raw / limit;
        if (scaled < 0.0f) {
            value = 0.0f;
        } else if (std::bit_cast<float>(0x3F800000u) < scaled) {
            value = psp_mul(scaled, std::bit_cast<float>(0x437F0000u));
        }
    }
    // trunc.w.s, then the 2^31 split the compiler uses for the saturating conversion.
    u32 truncated;
    if (std::bit_cast<float>(0x4F000000u) <= value) {
        truncated = static_cast<u32>(gt::trunc_word(value - std::bit_cast<float>(0x4F000000u))) | 0x80000000u;
    } else {
        truncated = static_cast<u32>(gt::trunc_word(value));
    }
    return truncated < 0x100u ? ((truncated << 24u) | 0x00FFFFFFu) : 0xFFFFFFFFu;
}

// The four 0x18-byte vertices the submission fills at `out`; the first store (out + 8) sits in the delay slot of the
// branch that picks the variant, so it happens on both. `second`: {0, 1.0}, {1.0, 1.0}, {0, 0}, {1.0} as the two w
// words; otherwise {1.0, 1.0}, {0, 1.0}, {1.0, 0}, {0}. Every vertex carries the colour at +8 and three floats from
// the projection blocks the two 0x08B5A668 calls left in the frame (0x20, 0x30, 0x50, 0x40).
void sprite_vertices(Runtime &rt, u32 out, bool second, u32 colour, u32 base) {
    const u32 one = 0x3F800000u;
    put(rt, out + 0x08u, colour);
    if (second) {
        put(rt, out + 0x00u, 0u);
        put(rt, out + 0x04u, one);
        put(rt, out + 0x18u, one);
        put(rt, out + 0x1Cu, one);
        put(rt, out + 0x30u, 0u);
        put(rt, out + 0x34u, 0u);
        put(rt, out + 0x48u, one);
    } else {
        put(rt, out + 0x00u, one);
        put(rt, out + 0x04u, one);
        put(rt, out + 0x18u, 0u);
        put(rt, out + 0x1Cu, one);
        put(rt, out + 0x30u, one);
        put(rt, out + 0x34u, 0u);
        put(rt, out + 0x48u, 0u);
    }
    put(rt, out + 0x20u, colour);
    put(rt, out + 0x38u, colour);
    put(rt, out + 0x4Cu, 0u);
    put(rt, out + 0x50u, colour);
    put(rt, out + 0x0Cu, word(rt, base + 0x20u));
    put(rt, out + 0x10u, word(rt, base + 0x24u));
    put(rt, out + 0x14u, word(rt, base + 0x28u));
    put(rt, out + 0x24u, word(rt, base + 0x30u));
    put(rt, out + 0x28u, word(rt, base + 0x34u));
    put(rt, out + 0x2Cu, word(rt, base + 0x38u));
    put(rt, out + 0x3Cu, word(rt, base + 0x50u));
    put(rt, out + 0x40u, word(rt, base + 0x54u));
    put(rt, out + 0x44u, word(rt, base + 0x58u));
    put(rt, out + 0x54u, word(rt, base + 0x40u));
    put(rt, out + 0x58u, word(rt, base + 0x44u));
    put(rt, out + 0x5Cu, word(rt, base + 0x48u));
}

// The two submissions' common work, in the original's order: poke 1.0 into the first of the four 16-byte vertices at
// a1, ask 0x08B5A668 for the two projection blocks in the frame (the alpha is the frame's 0x18 value, so the colour is
// built between them), take a 0x60-byte display-list block, spin, transform each vertex into the frame through
// 0x08B5A7F0, fill the 0x60-byte vertex block and submit it through the graphics library.
void sprite_submit(Runtime &rt, AllegrexContext &ctx, u32 base, bool second, float limit, bool eighth) {
    const u32 vertices = ctx.gpr[5];
    const u32 one = 0x3F800000u;
    ctx.gpr[20] = vertices;  // s4
    put_float(rt, vertices + 0xCu, std::bit_cast<float>(one));
    call_set(rt, ctx, 0x08B5A668u, {0u, base, vertices, 0u, 0u});
    call_set(rt, ctx, 0x08B5A668u, {1u, base + 0x10u, base, 0u, 0u});
    const u32 colour = sprite_colour(float_at(rt, base + 0x18u), limit, eighth);
    const u32 out = call_set(rt, ctx, 0x08B550E0u, {0x60u});
    call_set(rt, ctx, 0x08B56A00u, {0u});
    ctx.gpr[17] = out;     // s1
    ctx.gpr[21] = colour;  // s5
    // The original's fixed four-pass delay: `v0 = 4`, then `v0 -= 1; bnez v0, self; v0 -= 1` — v0 ends at -1.
    ctx.gpr[2] = 4u;
    ctx.gpr[2] -= 1u;
    while (ctx.gpr[2] != 0u) ctx.gpr[2] -= 1u;
    ctx.gpr[2] -= 1u;
    for (u32 i = 0u; i < 4u; ++i) {
        put_float(rt, vertices + i * 16u + 0xCu, std::bit_cast<float>(one));
        call_set(rt, ctx, 0x08B5A7F0u, {base + 0x20u + i * 16u, vertices + i * 16u});
    }
    sprite_vertices(rt, out, second, colour, base);
    call_set(rt, ctx, 0x08B569A0u, {out + 0x48u});
    call_set(rt, ctx, 0x08B56510u, {out + 0x48u});
    call_set(rt, ctx, 0x08B555F8u, {out});
    call_set(rt, ctx, 0x08B556A0u, {0u, 0u, 0x103u, 0u, 3u, 0x103u});
    call_set(rt, ctx, 0x08B55588u, {4u, 4u});
    call_set(rt, ctx, 0x08B56940u, {4u});
}

// 0x088C7948 (a0 unused, a1 = four 16-byte vertices, a2 = a flag masked to a byte): the second vertex variant is
// taken when the low byte of a2 is set, and the alpha is the frame's 0x18 value scaled by 1/8 under 8.0.

// 0x088C9918 (a0 unused, a1 = four 16-byte vertices, a2 = the variant flag): the same submission with the alpha
// scaled by 1/12 under 12.0 and the second variant taken when a2 is zero.

// --- the Adhoc matching member list 0x08A3013C ----------------------------------------------------------------------
//
// a0 = the output holder. The engine the global 0x08CF6648 points at is asked (0x08B09A04, then 0x08B2FC48) for up
// to 0x10 records of 0x98 bytes at sp+0x20; a count of 0 or less ends the function (v0 = that count). The count sizes
// a vector at sp+0x1C (0x08A98C1C) and a variable-length array of 4-byte holders just below the frame (0x08A6BA44
// each). Per record four labelled parts are appended to its holder — the 64-bit value at +0/+4 through 0x08A5DEE8,
// the text at +0x10 through 0x08B85EB8 and 0x08A6D2D4, the word at +8 through 0x08A85B1C, the byte at +0x90 through
// 0x08A97A6C — and the holder is assigned into the vector's element `index` (0x08A76ABC, then 0x08A5BAD8). The vector
// then replaces *out (0x08A5BAD8); the array's holders and the vector are destroyed, the array in reverse order.
// The string cell a text part builds is released like 0x08B85EB8's other callers: skipped when its data pointer is the
// shared empty cell 0x08D74FD0, else 0x08B60804(data - 4, -1) and, when that is not positive, 0x08B8542C(data - 0xC, sp).
void release_string(Runtime &rt, AllegrexContext &ctx, u32 data, u32 frame_base) {
    if (data - 0xCu == 0x08D74FD0u) return;
    const u32 references = call_set(rt, ctx, 0x08B60804u, {data - 4u, 0xFFFFFFFFu});
    if (signed_of(references) <= 0) (void)call_set(rt, ctx, 0x08B8542Cu, {data - 0xCu, frame_base});
}


// --- the byte-code interpreter 0x08B73410 --------------------------------------------------------------------------
//
// a0 = byte stream, a1 = its end, a2 = state, a3 = the 0x99C-byte machine object. Each round reads one opcode byte:
//   0x00..0x2F  the jump table at 0x08C967FC (data, decoded below),
//   0x30..0x3F  the unknown-opcode handler 0x08B77B04(0, end, accumulator, out), v0 = its result and return,
//   0x40..0x7F  accumulator += (opcode & 0x3F) * word(out+0x9B8)          (the `mtlo`/`madd` pair's low word),
//   0x80..0xBF  entry[opcode & 0x3F] = {word(out+0x9B4) * decoded, 1},
//   0xC0..0xFF  entry[opcode & 0x3F] = {kept value, 0}.
// The loop ends when the next position reaches `end` (unsigned) or the accumulator stops being below word(state+0x4D0);
// v0 is then 0. `out+0x998` is cleared on entry, `out+0x9C0` is the mode byte case 0x01 hands to 0x08B72704/0x08B72830,
// and the pushed frames of case 0x0A stay below sp for the rest of the run (the epilogue reloads sp from fp).
// Saved: s4 = end, s3 = state, s1 = out; s0 is the mode byte case 0x01 loads, s5 the recycled frame of cases 0x0A/0x0B.
void copy_machine(Runtime &rt, u32 destination, u32 source) {
    for (u32 offset = 0u; offset < 0x99Cu; offset += 4u) put(rt, destination + offset, word(rt, source + offset));
}


} // namespace
} // namespace new_batch_main_468
} // namespace gt::game

#define MAIN468(address, name, kind) GT_DECOMP(address, gt::game::new_batch_main_468::name, gt::ReturnKind::kind)
