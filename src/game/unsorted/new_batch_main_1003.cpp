// New batch (main session 1003): functions the extra seeds made emittable, written as structured C from
// `tools.disasm`. Draft only: the differential gate decides which of them land. Every body keeps the
// original's exits (`v0` on each path), the call order, and the memory it writes; arguments go in a0-a3 /
// t0-t3, float arguments in f12-f15. 0x08B69EBC (a soft-float 64-bit conversion helper) was skipped.
#include "decomp_registry.hpp"
#include "gt/game/hot_common.hpp"
#include "guest_call.hpp"

#include <bit>
#include <cstdint>
#include <initializer_list>

namespace gt::game {
namespace new_batch_main_1003 {
namespace {

using namespace gt::game::hot;
using psprecomp::AllegrexContext;
using psprecomp::Runtime;
using u32 = std::uint32_t;
using s32 = std::int32_t;
using u8 = std::uint8_t;

u32 call(Runtime &rt, AllegrexContext &ctx, u32 target, std::initializer_list<u32> arguments = {}) {
    ctx.gpr[2] = call_guest(rt, ctx, target, arguments);
    return ctx.gpr[2];
}
// The same with float arguments ($f12, $f13, ...), keeping what the callee left in v1 / f0.
u32 call_f(Runtime &rt, AllegrexContext &ctx, u32 target, std::initializer_list<u32> arguments,
           std::initializer_list<float> floats) {
    const GuestResult result = call_guest(rt, ctx, target, arguments, floats);
    ctx.gpr[2] = result.v0;
    ctx.gpr[3] = result.v1;
    ctx.fpr[0] = result.f0;
    return result.v0;
}
// `lw v0, slot(v1); jalr v0`: the callee starts with v0 = its own address (an empty virtual returns it).
u32 call_virtual(Runtime &rt, AllegrexContext &ctx, u32 target, std::initializer_list<u32> arguments) {
    ctx.gpr[2] = target;
    const GuestResult result = call_guest(rt, ctx, target, arguments, {});
    ctx.gpr[2] = result.v0;
    ctx.gpr[3] = result.v1;
    ctx.fpr[0] = result.f0;
    return result.v0;
}
// `lw v1, slot(v0); jalr v1`: v0 still holds the vtable word when the callee starts.
u32 call_keeping_v0(Runtime &rt, AllegrexContext &ctx, u32 v0, u32 target,
                    std::initializer_list<u32> arguments) {
    ctx.gpr[2] = v0;
    const GuestResult result = call_guest(rt, ctx, target, arguments, {});
    ctx.gpr[2] = result.v0;
    ctx.gpr[3] = result.v1;
    ctx.fpr[0] = result.f0;
    return result.v0;
}

// Callee-saved registers a body keeps its arguments in and puts back.
struct SavedS0 {
    AllegrexContext &ctx;
    u32 value;
    explicit SavedS0(AllegrexContext &c) : ctx(c), value(c.gpr[16]) {}
    ~SavedS0() { ctx.gpr[16] = value; }
};
struct SavedS1 {
    AllegrexContext &ctx;
    u32 value;
    explicit SavedS1(AllegrexContext &c) : ctx(c), value(c.gpr[17]) {}
    ~SavedS1() { ctx.gpr[17] = value; }
};
struct SavedS2 {
    AllegrexContext &ctx;
    u32 value;
    explicit SavedS2(AllegrexContext &c) : ctx(c), value(c.gpr[18]) {}
    ~SavedS2() { ctx.gpr[18] = value; }
};
struct SavedS3 {
    AllegrexContext &ctx;
    u32 value;
    explicit SavedS3(AllegrexContext &c) : ctx(c), value(c.gpr[19]) {}
    ~SavedS3() { ctx.gpr[19] = value; }
};
struct SavedS4 {
    AllegrexContext &ctx;
    u32 value;
    explicit SavedS4(AllegrexContext &c) : ctx(c), value(c.gpr[20]) {}
    ~SavedS4() { ctx.gpr[20] = value; }
};
struct SavedS5 {
    AllegrexContext &ctx;
    u32 value;
    explicit SavedS5(AllegrexContext &c) : ctx(c), value(c.gpr[21]) {}
    ~SavedS5() { ctx.gpr[21] = value; }
};
struct SavedS6 {
    AllegrexContext &ctx;
    u32 value;
    explicit SavedS6(AllegrexContext &c) : ctx(c), value(c.gpr[22]) {}
    ~SavedS6() { ctx.gpr[22] = value; }
};
struct SavedS7 {
    AllegrexContext &ctx;
    u32 value;
    explicit SavedS7(AllegrexContext &c) : ctx(c), value(c.gpr[23]) {}
    ~SavedS7() { ctx.gpr[23] = value; }
};
struct SavedFp {
    AllegrexContext &ctx;
    u32 value;
    explicit SavedFp(AllegrexContext &c) : ctx(c), value(c.gpr[30]) {}
    ~SavedFp() { ctx.gpr[30] = value; }
};
struct SavedF20 {
    AllegrexContext &ctx;
    u32 bits;
    explicit SavedF20(AllegrexContext &c) : ctx(c), bits(c.fpr_bits(20)) {}
    ~SavedF20() { ctx.set_fpr_bits(20, bits); }
};

u32 load8(Runtime &rt, u32 address) { return rt.memory().load8(address); }
void put8(Runtime &rt, u32 address, u32 value) { rt.memory().store8(address, static_cast<u8>(value)); }
void put16(Runtime &rt, u32 address, u32 value) {
    rt.memory().store16(address, static_cast<std::uint16_t>(value));
}

// The intrusive-reference release every one of these bodies ends a temporary with: word at value - 4 minus
// one (0x08B60804), and only when that hits zero the deallocator 0x08B8542C on the block value - 0xC (the
// empty-refcount sentinel 0x08D74FD0 is skipped).
void release_reference(Runtime &rt, AllegrexContext &ctx, u32 value, u32 scratch) {
    const u32 block = value - 0xCu;
    if (block == 0x08D74FD0u) return;
    if (static_cast<s32>(call(rt, ctx, 0x08B60804u, {value - 4u, 0xFFFFFFFFu})) > 0) return;
    call(rt, ctx, 0x08B8542Cu, {block, scratch});
}

// One CRC-like pass over 0x800 bytes: state = table[byte ^ state >> 24] ^ state << 8 (0x08B12E88 / 0x08B12F44).
u32 crc_chain(Runtime &rt, u32 source, u32 state, u32 table) {
    for (u32 index = 0u; index != 0x800u; ++index) {
        state = word(rt, table + ((load8(rt, source + index) ^ (state >> 24)) << 2)) ^ (state << 8);
    }
    return state;
}

// ---------------------------------------------------------------------------------------------------------
// 0x08AAADC8 (a0 = container, a1 = source, a2 / a3 passed through to 0x08AAA2C0): resets the container's
// stream and starts a new source in it, clears and rebuilds the +0x38 vector from the +0x34 count (one
// element at a time through 0x08B88F44 / 0x08C312EC), walks the +0x2C list to re-point its members at the
// vector, then hands the object to the virtual at 0x114 and to 0x08C312E4 before a last call to 0x08AA97D4.

// ---------------------------------------------------------------------------------------------------------
// 0x08B04D98 (a0 = output record, a1 = a second word handed to the tail call, a2 = a count, a3 = a count
// kept in the frame): builds the 0x120-byte block 0x08B62344 allocates -- six 0x18-byte nodes whose +2
// halfwords are -1 and whose +8 pointers link them in a chain, the default lists through 0x08C4A6B0 /
// 0x08C4A4AC / 0x08C4A3B8 / 0x08C4A2C4 / 0x08C4A8F8 / 0x08C4A7CC / 0x08C4A594, then the constants at
// +0xB4 (gravity -9.8, 5 as an int, 0.5, 0.1, 0.000025, 0.001217) -- stores it at the output, fills the
// output's +4 with the singleton build from 0x08B6441C / 0x08B64494 (0x08D77330 / 0x08D77338, vtable
// 0x08CD79B0), and ends in a jump to 0x08B039F8(out, a1 ? a1 : 0x60, 0x10).

// ---------------------------------------------------------------------------------------------------------
// The packed alpha both sprite submissions derive from the frame's 0x18 float: 255 when the raw value is at
// least `limit`, 0 when the scaled value (raw * 0.125, or raw / limit) is negative, that scaled value times
// 255 when it is at most 1.0, else 255 -- then the saturating trunc.w.s to a word, packed into the top byte
// of 0x00FFFFFF, or 0xFFFFFFFF when the word does not fit a byte.
u32 packed_alpha(AllegrexContext &ctx, float raw, float limit, bool eighth) {
    float value = std::bit_cast<float>(0x437F0000u);  // 255.0
    if (raw < limit) {
        const float scaled = eighth ? psp_mul(raw, 0.125f) : raw / limit;
        if (scaled < 0.0f) value = 0.0f;
        else if (!(1.0f < scaled)) value = psp_mul(scaled, std::bit_cast<float>(0x437F0000u));
    }
    u32 truncated = ctx.fpu_float_to_word(value, 1u);
    if (std::bit_cast<float>(0x4F000000u) <= value) {
        truncated = ctx.fpu_float_to_word(value - std::bit_cast<float>(0x4F000000u), 1u) | 0x80000000u;
    }
    return truncated < 0x100u ? ((truncated << 24) | 0x00FFFFFFu) : 0xFFFFFFFFu;
}

// The four 0x18-byte vertices at `out`: the w component alternates 1.0 / 0.0 (the other way for `second`), the
// packed colour sits at +8 of each, and the three floats come from the frame blocks at 0x20 / 0x30 / 0x50 / 0x40.
void sprite_vertices(Runtime &rt, u32 out, bool second, u32 colour, u32 block) {
    const float one = std::bit_cast<float>(0x3F800000u);
    put(rt, out + 0x08u, colour);
    if (!second) {
        put_float(rt, out, one);
        put_float(rt, out + 0x04u, one);
        put(rt, out + 0x18u, 0u);
        put_float(rt, out + 0x1Cu, one);
        put_float(rt, out + 0x30u, one);
        put(rt, out + 0x34u, 0u);
        put(rt, out + 0x48u, 0u);
    } else {
        put(rt, out, 0u);
        put_float(rt, out + 0x04u, one);
        put_float(rt, out + 0x18u, one);
        put_float(rt, out + 0x1Cu, one);
        put(rt, out + 0x30u, 0u);
        put(rt, out + 0x34u, 0u);
        put_float(rt, out + 0x48u, one);
    }
    put(rt, out + 0x0Cu, word(rt, block + 0x20u));
    put(rt, out + 0x10u, word(rt, block + 0x24u));
    put(rt, out + 0x14u, word(rt, block + 0x28u));
    put(rt, out + 0x24u, word(rt, block + 0x30u));
    put(rt, out + 0x28u, word(rt, block + 0x34u));
    put(rt, out + 0x2Cu, word(rt, block + 0x38u));
    put(rt, out + 0x3Cu, word(rt, block + 0x50u));
    put(rt, out + 0x40u, word(rt, block + 0x54u));
    put(rt, out + 0x44u, word(rt, block + 0x58u));
    put(rt, out + 0x4Cu, 0u);
    put(rt, out + 0x54u, word(rt, block + 0x40u));
    put(rt, out + 0x58u, word(rt, block + 0x44u));
    put(rt, out + 0x5Cu, word(rt, block + 0x48u));
}

// 0x088C7948 (a0 ignored, a1 = four 0x10-byte vertices, a2 = flag): asks 0x08B5A668 for the two projection
// blocks in the frame, packs the alpha of the frame's 0x18 value (raw * 0.125, 255 when it does not fit), takes
// 0x60 bytes from 0x08B550E0, spins, sets each vertex's w and calls 0x08B5A7F0 per vertex, fills the four
// 0x18-byte vertices (the 0/1 variant when the low byte of a2 is set) and submits them through 0x08B569A0 /
// 0x08B56510 / 0x08B555F8 / 0x08B556A0 / 0x08B55588 / 0x08B56940; v0 = the last call's.

// 0x088C9918 (a0 ignored, a1 = four 0x10-byte vertices, a2 = flag): the same sprite submission as 0x088C7948,
// with the alpha of the frame's 0x18 value divided by 48 and the second vertex variant chosen when a2 is zero.

} // namespace
} // namespace new_batch_main_1003
} // namespace gt::game

#define NEW1003(address, name, kind) GT_DECOMP(address, gt::game::new_batch_main_1003::name, gt::ReturnKind::kind)
