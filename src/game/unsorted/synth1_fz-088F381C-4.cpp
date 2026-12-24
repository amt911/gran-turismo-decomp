// New batch (main-session batch 1015): functions drafted from tools.disasm that a previous draft left mismatching or skipped.
// Each body is structured C written from the asm: delay slots before the call/branch, forward and backward branches
// rendered directly, v0 as the original leaves it on every exit path.
#include "decomp_registry.hpp"
#include "gt/game/hot_common.hpp"
#include "guest_call.hpp"

#include <bit>
#include <cmath>
#include <cstdint>
#include <initializer_list>

namespace gt::game {
namespace new_batch_main_1015_s1 {
namespace {

using namespace gt::game::hot;
using psprecomp::AllegrexContext;
using psprecomp::Runtime;
using u32 = std::uint32_t;
using s32 = std::int32_t;

// A guest call that leaves the callee's v0 / v1 / f0 in the context like the original's jal does.
GuestResult call_full(Runtime &rt, AllegrexContext &ctx, u32 target, std::initializer_list<u32> arguments = {},
                      std::initializer_list<float> floats = {}) {
    const GuestResult result = call_guest(rt, ctx, target, arguments, floats);
    ctx.gpr[2] = result.v0;
    ctx.gpr[3] = result.v1;
    ctx.fpr[0] = result.f0;
    return result;
}
u32 call(Runtime &rt, AllegrexContext &ctx, u32 target, std::initializer_list<u32> arguments = {},
         std::initializer_list<float> floats = {}) {
    return call_full(rt, ctx, target, arguments, floats).v0;
}

s32 signed_byte(Runtime &rt, u32 a) { return static_cast<std::int8_t>(rt.memory().load8(a)); }
s32 signed_half(Runtime &rt, u32 a) { return static_cast<std::int16_t>(rt.memory().load16(a)); }
float f32(Runtime &rt, u32 a) { return float_at(rt, a); }
void f32_put(Runtime &rt, u32 a, float v) { put_float(rt, a, v); }

} // namespace

// 0x088F381C (a0 = object, a1 = transform record): renders one model node: builds its local matrix from the
// record's position and rotation, culls it against four planes, then emits the two vertex-batch groups.
// FPU ops with the asm's operand order (fs first): on x86 two NaN inputs give the first operand's payload, and a plain
// `a + b` may be compiled with the operands swapped (as in fz-08AFED50-6.cpp).
inline bool fpu_nan_operand_88F381C(float a, float b, float &out) {
    if (std::isnan(a)) { out = std::bit_cast<float>(std::bit_cast<std::uint32_t>(a) | 0x00400000u); return true; }
    if (std::isnan(b)) { out = std::bit_cast<float>(std::bit_cast<std::uint32_t>(b) | 0x00400000u); return true; }
    return false;
}
inline float fadd_o(float a, float b) { float r; return fpu_nan_operand_88F381C(a, b, r) ? r : a + b; }
inline float fsub_o(float a, float b) { float r; return fpu_nan_operand_88F381C(a, b, r) ? r : a - b; }
inline float fmul_o(float a, float b) {
    if ((std::isinf(a) && b == 0.0f) || (std::isinf(b) && a == 0.0f)) return std::bit_cast<float>(0x7FC00000u);
    float r; return fpu_nan_operand_88F381C(a, b, r) ? r : a * b;
}

// 0x08B137E0 (a0 = object, a1 = an id, a2 = a byte): looks the id up in the object's 8-byte entry table at +0x2D4
// (count at +0x4D4); a hit bubbles the entry towards the front by its ordering bytes and returns the object the
// table's arena hands back for its first word, a miss allocates a slot block, inserts the entry in order and
// dispatches the fill by the mode word at +0x208.

// 0x08862438 (a0 = object, a1 = signed slot index, a2 = record): builds the two temporary sub-objects in its frame,
// fills slot a1 of the object's 0x50-byte table (base +0x4120) from the record, copies the record's source slot
// when asked, and queues the draws through the object at +0x5AC; tears the temporaries down either way.

// 0x0888C750 (a0 = object, a1 = out list, a2 = id half array, a3 = count, t0 = a flag byte, t1 = a flag byte):
// with the object's +4 handle live, walks the ids: a first pass resets each found entry, then every id is mapped
// through +4's lookup, ranked, and emitted into the object at +0x18's list.

// 0x0889A5BC (a0 = object, a1 = source): stores the source on the object, asks it for two vectors, builds the
// object's matrix offset at +0x460, then fills and combines the 0x20-byte elements of the array at +0x8E0.

// 0x0888619C (a0 = object, a1 = source, a2 = argument, a3 = argument): the object's per-frame update: clears the
// two state bits, fills the 0x50-byte slot the sub-object maps to from the source, refreshes the two cached
// vectors and emits the three draw ranges the mode word selects.

void func_088F381C(Runtime &rt, AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x160u);
    const u32 self = ctx.gpr[4];
    const u32 arg = ctx.gpr[5];
    const u32 fp = frame.at(0x68u);
    const u32 s1 = frame.at(0x8u);
    put(rt, frame.at(0x144u), ctx.gpr[31]);  // sw ra
    put(rt, frame.at(0x140u), ctx.gpr[30]);  // sw fp
    put(rt, frame.at(0x130u), ctx.gpr[20]);  // sw s4
    put(rt, frame.at(0x12Cu), ctx.gpr[19]);  // sw s3
    put(rt, frame.at(0x128u), ctx.gpr[18]);  // sw s2
    put(rt, frame.at(0x124u), ctx.gpr[17]);  // sw s1
    put(rt, frame.at(0x120u), ctx.gpr[16]);  // sw s0
    put(rt, frame.at(0x150u), std::bit_cast<u32>(ctx.fpr[20]));  // swc1 f20
    put(rt, frame.at(0x13Cu), ctx.gpr[23]);  // sw s7
    put(rt, frame.at(0x138u), ctx.gpr[22]);  // sw s6
    put(rt, frame.at(0x134u), ctx.gpr[21]);  // sw s5
    put(rt, frame.at(0x154u), std::bit_cast<u32>(ctx.fpr[21]));  // swc1 f21
    const u32 s4 = word(rt, self + 4u) + (word(rt, arg + 0xCu) << 6);
    put(rt, frame.at(0x11Cu), call(rt, ctx, 0x088F3084u, {self, arg}));
    const float half_size = f32(rt, s4 + 8u);
    const float f12 = f32(rt, s4 + 0x14u);
    const float f20 = fadd_o(half_size, half_size);  // the delay slot of the next call
    call_full(rt, ctx, 0x08B580F0u, {frame.at(0u), frame.at(4u)}, {f12});

    const float scale = f32(rt, s4 + 8u);
    const float argx = f32(rt, arg + 0u);
    const float argy = f32(rt, arg + 4u);
    const float argz = f32(rt, arg + 8u);
    const float t1 = fmul_o(scale, f32(rt, frame.at(0u)));
    const float t2 = fmul_o(f32(rt, s4 + 8u), f32(rt, frame.at(4u)));
    f32_put(rt, frame.at(0u), t1);
    f32_put(rt, frame.at(0x94u), argz);
    f32_put(rt, frame.at(0x70u), argz);
    const float sum = fadd_o(t1, t2);
    const float diff = fsub_o(t2, t1);
    f32_put(rt, frame.at(4u), t2);
    const float f9 = fadd_o(sum, argx);
    const float f6 = fadd_o(sum, argy);
    const float f7 = fsub_o(argx, sum);
    const float f10 = fsub_o(argy, diff);
    const float e1 = fadd_o(argx, diff);  // the host compiles this add with the operands swapped
    const float e8 = fadd_o(argy, diff);  // swapped by the host compiler like e1
    const float e4 = fsub_o(argx, diff);
    const float e3 = fsub_o(argy, sum);
    f32_put(rt, frame.at(0x68u), e1);
    f32_put(rt, frame.at(0x80u), e4);
    f32_put(rt, frame.at(0x6Cu), f6);
    f32_put(rt, frame.at(0x74u), f7);
    f32_put(rt, frame.at(0x78u), e8);
    f32_put(rt, frame.at(0x84u), e3);
    f32_put(rt, frame.at(0x8Cu), f9);
    f32_put(rt, frame.at(0x90u), f10);
    f32_put(rt, frame.at(0x7Cu), argz);
    f32_put(rt, frame.at(0x88u), argz);  // the delay slot of the next call
    call(rt, ctx, 0x08B569A0u);
    call(rt, ctx, 0x08B568DCu, {word(rt, self + 0x1B0u)});
    call(rt, ctx, 0x08B5A7F0u, {s1, s4 + 0x30u});
    call(rt, ctx, 0x08B56940u);

    const float plane_d = f32(rt, frame.at(0x14u));
    const u32 flags = rt.memory().load8(s4 + 2u);
    const u32 s2 = flags >> 6;
    put(rt, self + 0x1ACu, s1);
    put(rt, self + 0x1A4u, 0x08C8A220u + (s2 << 5));
    put(rt, self + 0x1A8u, fp);
    u32 acc = 0u;
    if (!(plane_d < 0.0f)) {
        u32 bit = 1u;
        float d = plane_d;
        for (u32 idx = 0u; idx != 0xCu; idx += 3u) {
            const u32 off = idx << 2;
            const u32 at = fp + off;
            const float m1 = fmul_o(f32(rt, at), f32(rt, frame.at(8u)));
            const float m2 = fmul_o(f32(rt, at + 4u), f32(rt, frame.at(0xCu)));
            const float m3 = fmul_o(f32(rt, at + 8u), f32(rt, frame.at(0x10u)));
            const float total = fadd_o(fadd_o(fadd_o(m1, m2), m3), d);
            if (total < 0.0f) {
                acc |= bit;
                call(rt, ctx, 0x088F32A4u, {self, frame.at(0x98u) + off, at});
            }
            bit <<= 1;
            d = f32(rt, frame.at(0x14u));  // reloaded at the top of the next pass, after the call
        }
    }
    if (acc == 0u || acc == 0xFu) {
        call_full(rt, ctx, 0x088F3254u, {self, fp, word(rt, frame.at(0x11Cu)), s2});
    } else {
        put(rt, frame.at(0x118u), acc << 4);
        put(rt, frame.at(0x114u), 0xFFFFFFFFu);
        put(rt, frame.at(0x110u), 0xFFFFFFFFu);
        const float f21 = 1.0f;
        u32 mask = 0x33u;
        u32 lane = 0x10u;
        for (u32 i = 0u; i != 4u; ++i, mask <<= 1, lane <<= 1) {
            const u32 hit = word(rt, frame.at(0x118u)) & mask;
            if (hit == 0u || hit == (mask & 0xF0u)) continue;
            if (hit == lane) {
                const float v = call_full(rt, ctx, 0x088F3304u, {self, frame.at(0x2Cu), i}).f0;
                put(rt, frame.at(0x110u), i);
                call_full(rt, ctx, 0x088F3400u, {self, frame.at(0x2Cu), frame.at(0x98u) + i * 0xCu},
                          {fmul_o(f20, v)});
            } else {
                const float v = call_full(rt, ctx, 0x088F3304u, {self, frame.at(0x18u), i}).f0;
                put(rt, frame.at(0x114u), i);
                call_full(rt, ctx, 0x088F3400u, {self, frame.at(0x18u), frame.at(0xA4u) + i * 0xCu},
                          {fmul_o(fsub_o(f21, v), f20)});
            }
        }

        const u32 batch_a = call(rt, ctx, 0x088F3484u, {self, word(rt, frame.at(0x114u)), word(rt, frame.at(0x110u)),
                                                         frame.at(0xC8u), frame.at(0x40u), frame.at(0x18u),
                                                         frame.at(0x2Cu), frame.at(0x98u)});
        call(rt, ctx, 0x088F3564u, {self, batch_a, frame.at(0xC8u), frame.at(0x40u)});
        call_full(rt, ctx, 0x088F2F90u, {self, frame.at(0xC8u), frame.at(0x40u), word(rt, frame.at(0x11Cu)),
                                         word(rt, s4 + 4u), batch_a});
        const u32 batch_b = call(rt, ctx, 0x088F3484u, {self, word(rt, frame.at(0x110u)), word(rt, frame.at(0x114u)),
                                                         frame.at(0xC8u), frame.at(0x40u), frame.at(0x2Cu),
                                                         frame.at(0x18u), fp});
        call(rt, ctx, 0x088F3564u, {self, batch_b, frame.at(0xC8u), frame.at(0x40u)});
        const u32 tail = word(rt, frame.at(0x11Cu));
        call_full(rt, ctx, 0x088F2F90u, {self, frame.at(0xC8u), frame.at(0x40u), tail, tail, batch_b});
    }
    ctx.gpr[31] = word(rt, frame.at(0x144u));
    ctx.gpr[30] = word(rt, frame.at(0x140u));
    ctx.gpr[23] = word(rt, frame.at(0x13Cu));
    ctx.gpr[22] = word(rt, frame.at(0x138u));
    ctx.gpr[21] = word(rt, frame.at(0x134u));
    ctx.gpr[20] = word(rt, frame.at(0x130u));
    ctx.gpr[19] = word(rt, frame.at(0x12Cu));
    ctx.gpr[18] = word(rt, frame.at(0x128u));
    ctx.gpr[17] = word(rt, frame.at(0x124u));
    ctx.gpr[16] = word(rt, frame.at(0x120u));
    ctx.fpr[21] = std::bit_cast<float>(word(rt, frame.at(0x154u)));
    ctx.fpr[20] = std::bit_cast<float>(word(rt, frame.at(0x150u)));
}

} // namespace new_batch_main_1015_s1
} // namespace gt::game

#define NEW1015(address, name, kind) GT_DECOMP(address, gt::game::new_batch_main_1015_s1::name, gt::ReturnKind::kind)
NEW1015(0x088F381Cu, func_088F381C, Word);
