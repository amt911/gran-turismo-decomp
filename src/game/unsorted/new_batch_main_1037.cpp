// Main-session batch 1037: three functions the earlier passes mismatched or skipped. Written from tools.disasm,
// structured C; role words in the comments describe access shapes, none is a game name.
// Delay slots run before the jal / branch, v0 is set as the original leaves it on every path, and every argument
// register a callee reads is passed.
#include "decomp_registry.hpp"
#include "gt/game/hot_common.hpp"
#include "guest_call.hpp"

#include <bit>
#include <cmath>
#include <cstdint>
#include <initializer_list>

namespace gt::game {
namespace new_batch_main_1037 {
namespace {

using namespace gt::game::hot;
using psprecomp::AllegrexContext;
using psprecomp::Runtime;
using u32 = std::uint32_t;
using s32 = std::int32_t;

u32 call(Runtime &rt, AllegrexContext &ctx, u32 target, std::initializer_list<u32> arguments = {}) {
    const GuestResult result = call_guest(rt, ctx, target, arguments, {});
    ctx.gpr[2] = result.v0;
    ctx.gpr[3] = result.v1;
    ctx.fpr[0] = result.f0;
    return result.v0;
}
u32 callf(Runtime &rt, AllegrexContext &ctx, u32 target, std::initializer_list<u32> arguments,
          std::initializer_list<float> floats) {
    const GuestResult result = call_guest(rt, ctx, target, arguments, floats);
    ctx.gpr[2] = result.v0;
    ctx.gpr[3] = result.v1;
    ctx.fpr[0] = result.f0;
    return result.v0;
}
u32 byte_u(Runtime &rt, u32 address) { return rt.memory().load8(address); }
void put8(Runtime &rt, u32 address, u32 value) { rt.memory().store8(address, static_cast<std::uint8_t>(value)); }

// Copies the six floats of `entry` to `slot` and its three floats at +0x18 to slot +0x18, then calls func_088CB910
// with the vector at slot + `vector_offset` and the output at `out`.
void project(Runtime &rt, AllegrexContext &ctx, u32 self, u32 entry, u32 slot, u32 vector_offset, u32 out) {
    for (u32 k = 0u; k != 6u; ++k) put_float(rt, slot + k * 4u, float_at(rt, entry + k * 4u));
    put_float(rt, slot + 0x18u, float_at(rt, entry + 0x18u));
    put_float(rt, slot + 0x1Cu, float_at(rt, entry + 0x1Cu));
    put_float(rt, slot + 0x20u, float_at(rt, entry + 0x20u));
    (void)call(rt, ctx, 0x088CB910u, {self, slot + vector_offset, out});
}

// 0x0890171C (object = a0, out = a1, from = a2, to = a3, cluster = t0): clips the triangle named by `cluster`'s
// index list against the plane (from, to - from): the vertex whose edge functions are all positive and whose
// plane parameter is the smallest gives the intersection point stored at out +0 / +4 / +8 (lerp of from and to).
// out +0xC / +0x10 take the record's bytes +0xC (masked to 5 bits) and +0xD, out +0x14 / +0x18 the record's
// vertex bytes +0xE scaled by 1/255 and +0xF (masked to 7 bits) scaled by 1/127, both interpolated by the three
// edge-function weights and clamped to [0, 1]; out +0x1C / +0x20 / +0x24 a normalised vector, out +0x28 its negated
// dot with the vertex at +0 and out +0x2C the plane parameter; out +0x30 = the chosen vertex index, +0x34 = the
// `cluster` argument. Each three-float point of out +0 / +4 / +8 is first clamped into the box built from the
// chosen triangle's vertices (lo / hi as the asm builds them). v0 (and v1) = 1, or 0 when the cluster's count is
// not positive or no vertex qualifies. All arithmetic is single precision, in the asm's order.

// 0x088CC114 (self = a0, source = a1): returns 0 when byte self +0x28 is clear and -1 when word self +0x2C is
// negative or word self +0x30 is -1, after the first call. Otherwise it emits records for the 34 slots: for each
// slot the index word of *self +0xB50 plus the slot (mod 0x24, sign-aware compare) names an entry of 9 floats at
// self + 0x640 + index * 0x24 and the next entry names a second one. Two orientations are built at frame +0x30 and
// +0x20 (func_08B4A6A0 with the entry's +0x1C as angle, axis (1,0,0) and (0.125, 0.3671875, 0.99609375)) and
// multiplied (func_08B4A890), each tagged by func_088CB53C; four projected copies of the entry pair go through
// func_088CB910 into frame +0x16C / +0x17C / +0x18C / +0x19C, and each of the four is rewritten by
// func_088CC058(self, frame +0x40, slot) and func_08B5A7F0(slot, slot) and stored as 16 bytes (three floats and
// the first pair's tag for the first two, the second pair's for the last two) at the record buffer
// func_08B550E0(0x880) + n * 16, n counting every stored record. Then the library's frame helpers run and v0 is
// the last call's.

} // namespace
} // namespace new_batch_main_1037
} // namespace gt::game

#define NEW1037(address, name, kind) GT_DECOMP(address, gt::game::new_batch_main_1037::name, gt::ReturnKind::kind)
