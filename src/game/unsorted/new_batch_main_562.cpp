// New batch main 562, draft: hand-written structured C from tools.disasm for functions the gate has no useful inputs for.
// Not a family: a name-table sizing pass, a timer state update, a 0xF0-byte block copy and a 4x4 matrix inverse.
// Before registering: run the four audits (frame_audit, literal_check, sp_loads, arg_reads) and the synthetic gate.
#include "decomp_registry.hpp"
#include "gt/game/hot_common.hpp"
#include "guest_call.hpp"

#include <cstdint>
#include <initializer_list>

namespace gt::game {
namespace new_batch_main_562 {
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
// A byte-for-byte block copy through guest memory (the originals use lwl/lwr + swl/swr, same bytes).
void copy_bytes(Runtime &rt, u32 destination, u32 source, u32 size) {
    for (u32 i = 0; i < size; ++i) rt.memory().store8(destination + i, rt.memory().load8(source + i));
}

// 0x08AD0C9C (a0 = object, a1 = array of eight string pointers): asks the object's vtable slot 0x6C, prepares the
// sizes of the eight named blocks (`((size + 0x7F) & ~0x7F) + 0x80` each) and uploads them; then for each name, builds
// one more block and installs the resource at object+0x74 (or 0). Ends in a tail call to 0x08B34B24(object + 4).

// 0x08B3177C (a0 = object): returns the signed word at +0xC when it is negative; otherwise flushes a pending byte flag
// at +8 (tail call 0x08B3027C), runs the two timer checks against the stored 64-bit value at +0x9640..+0x9644 and ends
// in a tail call to 0x08B3027C (handled) or 0x08B31600. 0x08B2E05C is the 64-bit clock (v0 = low, v1 = high).

// 0x08AAADC8 (a0 = object, a1 = an argument passed on): the object's +4 sub-object is released, a scratch structure at
// sp+0xC is built and filled from a1, the vectors at +0x38/+0x3C and the list at +0x20.. are trimmed, then the +4
// sub-object is called through its vtable slots 0x118 and 0x114. 0x08D74FD0 is the empty-list sentinel and
// 0x08A5BB7C an assert that this build leaves empty.

// 0x08C49F74 (a0 = source, a1 = end of the source range, a2 = destination): copies 0xF0-byte blocks from a0 up to a1
// (a null destination skips a block but still advances both pointers) and returns the advanced destination.

// 0x08B50EFC: the inverse of a 4x4 matrix given as 16 floats — f12-f19 are rows 0 and 1, the eight stack floats at the
// caller's sp+0x20..0x3C (this frame's +0xA0..+0xBC) are rows 2 and 3 — written to the 16 pointers a0-a3, t0-t3 and
// the eight stack words at this frame's +0x80..+0x9C; f0 = the determinant. One straight-line cofactor expansion: the
// body below is a line-by-line translation, so the order of the float operations is the identity of the function.
void func_08B50EFC(Runtime &rt, AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x80u);
    const float in0 = float_at(rt, frame.at(0xA0u));
    const float in1 = float_at(rt, frame.at(0xA4u));
    const float in2 = float_at(rt, frame.at(0xA8u));
    const float in3 = float_at(rt, frame.at(0xACu));
    const float in4 = float_at(rt, frame.at(0xB0u));
    const float in5 = float_at(rt, frame.at(0xB4u));
    const float in6 = float_at(rt, frame.at(0xB8u));
    const float in7 = float_at(rt, frame.at(0xBCu));

    float f[32];
    for (unsigned i = 0; i < 32u; ++i) f[i] = ctx.fpr[i];
    float slot[32] = {};
    const auto at = [&slot](u32 offset) -> float & { return slot[offset / 4u]; };

    f[8] = in1;
    f[9] = in0;
    at(0x28) = f[17];
    f[5] = psp_mul(f[16], f[13]);
    f[7] = psp_mul(f[12], f[17]);
    f[0] = in2;
    f[17] = in6;
    f[1] = in7;
    f[2] = in6;
    f[4] = in3;
    at(0x5C) = f[23];
    f[23] = f[16];
    f[3] = psp_mul(f[2], f[4]);
    f[16] = in7;
    f[6] = psp_mul(f[0], f[1]);
    f[4] = psp_mul(f[12], f[8]);
    f[1] = psp_mul(f[13], f[9]);
    f[0] = psp_mul(f[17], f[19]);
    f[2] = psp_mul(f[16], f[18]);
    at(0x58) = f[22];
    f[6] = f[6] - f[3];
    f[4] = f[4] - f[1];
    f[22] = in2;
    at(0x54) = f[21];
    f[2] = f[2] - f[0];
    f[1] = psp_mul(f[22], f[19]);
    f[21] = in3;
    f[16] = in5;
    at(0x50) = f[20];
    f[3] = psp_mul(f[21], f[18]);
    f[7] = f[7] - f[5];
    f[20] = in4;
    at(0x10) = f[2];
    f[3] = f[3] - f[1];
    f[2] = psp_mul(f[12], f[16]);
    at(0x60) = f[24];
    f[0] = psp_mul(f[13], f[20]);
    f[1] = psp_mul(f[17], f[15]);
    f[24] = at(0x28);
    at(0x1C) = f[7];
    f[20] = f[2] - f[0];
    f[5] = psp_mul(f[24], f[9]);
    at(0x18) = f[6];
    f[6] = psp_mul(f[23], f[8]);
    f[7] = f[15];
    at(0x14) = f[4];
    f[6] = f[6] - f[5];
    at(0x64) = f[25];
    f[5] = psp_mul(f[23], f[16]);
    f[25] = in7;
    f[2] = at(0x18);
    f[8] = at(0x10);
    at(0x6C) = f[27];
    f[4] = psp_mul(f[25], f[14]);
    at(0x0C) = f[3];
    f[4] = f[4] - f[1];
    f[3] = at(0x14);
    f[27] = at(0x1C);
    at(0x7C) = f[31];
    f[0] = psp_mul(f[27], f[2]);
    f[2] = psp_mul(f[3], f[8]);
    at(0x78) = f[30];
    f[30] = f[14];
    at(0x74) = f[29];
    f[0] = f[0] - f[2];
    f[2] = psp_mul(f[22], f[15]);
    at(0x70) = f[28];
    at(0x68) = f[26];
    at(0x20) = f[12];
    at(0x24) = f[13];
    at(0x08) = f[6];
    f[9] = in4;
    f[15] = at(0x0C);
    at(0x04) = f[4];
    f[1] = psp_mul(f[24], f[9]);
    f[4] = psp_mul(f[21], f[14]);
    f[3] = psp_mul(f[20], f[15]);
    f[22] = at(0x08);
    f[17] = in0;
    f[21] = in1;
    f[24] = at(0x04);
    f[31] = f[4] - f[2];
    f[8] = f[5] - f[1];
    f[0] = f[0] + f[3];
    f[1] = psp_mul(f[21], f[9]);
    f[3] = psp_mul(f[22], f[24]);
    f[6] = psp_mul(f[17], f[16]);
    f[4] = psp_mul(f[19], f[14]);
    f[2] = psp_mul(f[18], f[7]);
    f[5] = psp_mul(f[8], f[31]);
    f[22] = f[6] - f[1];
    f[0] = f[0] + f[3];
    f[4] = f[4] - f[2];
    f[0] = f[0] - f[5];
    f[1] = psp_mul(f[22], f[4]);
    f[0] = f[0] + f[1];
    at(0x00) = f[0];

    f[0] = 0.0f;
    f[25] = at(0x00);
    f[29] = f[18];                       // branch delay slot: runs before the `bc1t`
    if (f[25] != f[0]) {
        f[27] = psp_mul(f[17], f[4]);
        f[1] = at(0x08);
        f[6] = in4;
        f[2] = at(0x14);
        f[28] = psp_mul(f[16], f[4]);
        f[26] = psp_mul(f[21], f[4]);
        f[17] = psp_mul(f[1], f[7]);
        f[21] = psp_mul(f[29], f[20]);
        f[2] = psp_mul(f[2], f[29]);
        f[4] = psp_mul(f[6], f[4]);
        f[0] = 1.0f;
        f[0] = f[0] / f[25];
        f[3] = at(0x28);
        f[5] = at(0x18);
        at(0x34) = f[27];
        f[11] = psp_mul(f[23], f[24]);
        f[13] = psp_mul(f[12], f[15]);
        f[24] = at(0x0C);
        f[25] = in1;
        f[27] = at(0x04);
        at(0x48) = f[2];
        f[10] = psp_mul(f[12], f[5]);
        f[2] = psp_mul(f[25], f[27]);
        at(0x2C) = f[4];
        f[9] = psp_mul(f[3], f[31]);
        f[4] = psp_mul(f[3], f[5]);
        f[15] = at(0x14);
        f[5] = at(0x10);
        at(0x3C) = f[17];
        f[18] = psp_mul(f[1], f[14]);
        f[12] = psp_mul(f[15], f[19]);
        at(0x40) = f[21];
        f[21] = psp_mul(f[16], f[24]);
        f[15] = psp_mul(f[16], f[31]);
        f[3] = at(0x24);
        f[6] = in0;
        f[17] = at(0x18);
        f[24] = in4;
        f[25] = in3;
        f[27] = in3;
        f[16] = psp_mul(f[23], f[17]);
        f[1] = psp_mul(f[3], f[5]);
        f[17] = psp_mul(f[24], f[31]);
        f[3] = psp_mul(f[6], f[5]);
        f[24] = psp_mul(f[25], f[8]);
        f[6] = psp_mul(f[19], f[22]);
        f[25] = psp_mul(f[7], f[22]);
        f[5] = psp_mul(f[27], f[20]);
        f[19] = psp_mul(f[19], f[20]);
        f[7] = psp_mul(f[7], f[8]);
        f[14] = psp_mul(f[14], f[22]);
        f[22] = psp_mul(f[29], f[22]);
        f[29] = in2;
        f[30] = psp_mul(f[30], f[8]);
        f[4] = f[4] + f[21];
        f[20] = psp_mul(f[29], f[20]);
        f[6] = f[6] - f[24];
        f[5] = f[5] - f[25];
        f[7] = f[7] - f[19];
        f[25] = at(0x10);
        f[19] = at(0x40);
        f[21] = at(0x1C);
        f[24] = at(0x20);
        f[30] = f[19] - f[30];
        f[21] = psp_mul(f[21], f[29]);
        f[24] = psp_mul(f[24], f[25]);
        f[8] = psp_mul(f[29], f[8]);
        f[23] = psp_mul(f[23], f[31]);
        f[2] = f[2] - f[15];
        f[3] = f[3] - f[16];
        f[15] = at(0x2C);
        f[16] = at(0x34);
        f[10] = f[10] + f[17];
        f[14] = f[14] - f[20];
        f[17] = at(0x3C);
        f[20] = at(0x48);
        f[11] = f[11] - f[15];
        f[13] = f[13] + f[16];
        at(0x38) = f[23];
        f[12] = f[12] - f[17];
        f[8] = f[8] - f[22];
        f[23] = at(0x0C);
        f[22] = at(0x24);
        at(0x44) = f[30];
        f[18] = f[18] - f[20];
        f[1] = f[1] + f[28];
        at(0x4C) = f[21];
        f[9] = f[9] - f[26];
        f[26] = psp_mul(f[22], f[23]);
        at(0x30) = f[24];
        f[29] = in7;
        f[27] = at(0x1C);
        f[15] = in3;
        f[16] = at(0x1C);
        f[17] = in6;
        f[19] = in1;
        f[20] = at(0x18);
        f[21] = at(0x28);
        f[28] = psp_mul(f[27], f[29]);
        f[30] = psp_mul(f[16], f[17]);
        f[27] = psp_mul(f[27], f[15]);
        f[16] = psp_mul(f[22], f[20]);
        f[15] = psp_mul(f[19], f[25]);
        f[22] = at(0x04);
        f[25] = in0;
        f[24] = in4;
        f[17] = psp_mul(f[21], f[22]);
        f[20] = psp_mul(f[25], f[22]);
        f[22] = at(0x08);
        f[19] = psp_mul(f[24], f[23]);
        f[4] = f[4] - f[15];
        f[21] = psp_mul(f[29], f[22]);
        f[23] = at(0x14);
        f[15] = at(0x30);
        f[2] = f[2] - f[16];
        f[16] = at(0x38);
        f[22] = psp_mul(f[29], f[23]);
        f[1] = f[1] - f[17];
        f[3] = f[3] - f[19];
        f[9] = f[9] - f[26];
        f[10] = f[10] - f[20];
        f[11] = f[11] - f[15];
        f[13] = f[13] - f[16];
        f[6] = f[6] + f[21];
        f[4] = psp_mul(f[0], f[4]);
        f[2] = psp_mul(f[0], f[2]);
        f[1] = psp_mul(f[0], f[1]);
        f[9] = psp_mul(f[0], f[9]);
        f[3] = psp_mul(f[0], f[3]);
        f[10] = psp_mul(f[0], f[10]);
        f[11] = psp_mul(f[0], f[11]);
        f[13] = psp_mul(f[0], f[13]);
        f[6] = psp_mul(f[0], f[6]);
        f[5] = f[5] - f[22];
        put_float(rt, ctx.gpr[4], f[4]);
        f[7] = f[7] + f[28];
        f[5] = psp_mul(f[0], f[5]);
        put_float(rt, ctx.gpr[5], f[2]);
        f[12] = f[12] - f[27];
        f[7] = psp_mul(f[0], f[7]);
        put_float(rt, ctx.gpr[6], f[1]);
        f[12] = psp_mul(f[0], f[12]);
        put_float(rt, ctx.gpr[7], f[9]);
        f[25] = in6;
        put_float(rt, ctx.gpr[8], f[3]);
        f[29] = at(0x08);
        put_float(rt, ctx.gpr[9], f[10]);
        f[24] = psp_mul(f[25], f[29]);
        f[17] = at(0x44);
        f[19] = at(0x4C);
        put_float(rt, ctx.gpr[10], f[11]);
        f[25] = psp_mul(f[25], f[23]);
        f[8] = f[8] - f[24];
        put_float(rt, ctx.gpr[11], f[13]);
        f[28] = f[17] - f[30];
        f[14] = f[14] + f[25];
        put_float(rt, word(rt, frame.at(0x80u)), f[6]);
        f[8] = psp_mul(f[0], f[8]);
        f[18] = f[18] + f[19];
        put_float(rt, word(rt, frame.at(0x84u)), f[5]);
        f[14] = psp_mul(f[0], f[14]);
        f[18] = psp_mul(f[0], f[18]);
        f[0] = psp_mul(f[0], f[28]);
        put_float(rt, word(rt, frame.at(0x88u)), f[7]);
        put_float(rt, word(rt, frame.at(0x8Cu)), f[12]);
        put_float(rt, word(rt, frame.at(0x90u)), f[8]);
        put_float(rt, word(rt, frame.at(0x94u)), f[14]);
        put_float(rt, word(rt, frame.at(0x98u)), f[0]);
        put_float(rt, word(rt, frame.at(0x9Cu)), f[18]);
        ctx.gpr[2] = word(rt, frame.at(0x98u));
    }
    for (unsigned i = 0; i < 20u; ++i) ctx.fpr[i] = f[i];
    ctx.fpr[0] = at(0x00);
}

// 0x08B13388 (a0 = object): opens the stream at object+0xAC (the retry loop around 0x08C7A848 / 0x08B33C0C), reads the
// 0x40-byte header block the object filled into the scratch buffer at sp+0x80 and, for the two known fourcc tags
// (0x71D319F3, 0x515111D3), parses the seven fields and the 0x28-byte header into object+0x208..+0x22C, sets up the
// ring buffers and ends with 0x08B11E3C(object). Any other tag returns the 0x515111D3 constant.

} // namespace
} // namespace new_batch_main_562
} // namespace gt::game

#define MAIN562(address, name, kind) GT_DECOMP(address, gt::game::new_batch_main_562::name, gt::ReturnKind::kind)
MAIN562(0x08B50EFCu, func_08B50EFC, Float);
