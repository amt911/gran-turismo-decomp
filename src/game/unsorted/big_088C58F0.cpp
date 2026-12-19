// 0x088C58F0 (a0 = the collision object, a1 / a2 = two float outputs, a3 = a third float output, t0 / t1 / t2 = three word
// outputs, $f12-$f15 = x / y / z / angle, plus two words on the caller's stack top): a ground-patch probe. It
// initialises a 0x30-byte query record (0x089545BC) at sp+0x18 with the point (x, z, -y) and the two stack words as the
// record's id pair, asks the object's virtual at slot 8 to fill it, and (when the record's flag byte +0x2C is clear)
// takes the centre height (+0xC), the surface kind (0x08954618) and a type byte from it. The four corners of a patch
// of half-size 0.5 rotated by the angle (sin and cos through 0x08B49CC8 / 0x08B499B8) are then queried with
// 0x088C5834 (each answers a hit flag at sp+0/4/8/0xC and a height); depending on which corners hit, the two height
// differences are turned into slopes with 0x08B4A430 and stored. v0 = 1 when both slopes were produced, else 0.
// Written by hand from tools.disasm (draft reps-088C58F0-1).
#include "decomp_registry.hpp"
#include "gt/game/hot_common.hpp"
#include "guest_call.hpp"

#include <bit>
#include <cstdint>
#include <initializer_list>

namespace gt::game {
namespace big_088C58F0 {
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
    ctx.gpr[5] = result.a1;  // a1 as the callee left it: a later call the original makes without setting a1 reads it
    return result.v0;
}
GuestResult call_result(Runtime &rt, AllegrexContext &ctx, u32 target, std::initializer_list<u32> arguments) {
    const GuestResult result = call_guest(rt, ctx, target, arguments, {});
    ctx.gpr[2] = result.v0;
    ctx.gpr[3] = result.v1;
    ctx.fpr[0] = result.f0;
    ctx.gpr[5] = result.a1;
    return result;
}
// A `lw v0, slot(vtable); jalr v0` call: the callee starts with v0 = its own address and v1 = the vtable.
u32 call_slot(Runtime &rt, AllegrexContext &ctx, u32 vtable, u32 target, std::initializer_list<u32> arguments) {
    ctx.gpr[2] = target;
    ctx.gpr[3] = vtable;
    return call(rt, ctx, target, arguments);
}

float call_float(Runtime &rt, AllegrexContext &ctx, u32 target, std::initializer_list<u32> arguments,
                 std::initializer_list<float> floats) {
    const GuestResult result = call_guest(rt, ctx, target, arguments, floats);
    ctx.gpr[2] = result.v0;
    ctx.gpr[3] = result.v1;
    ctx.fpr[0] = result.f0;
    ctx.gpr[5] = result.a1;
    return result.f0;
}

void func_088C58F0(Runtime &rt, AllegrexContext &ctx) {
    const u32 stack_low = word(rt, ctx.gpr[29]);        // lw s0, 0xC0(sp): the caller's stack words
    const u32 stack_high = word(rt, ctx.gpr[29] + 4u);  // lw s1, 0xC4(sp)
    GuestFrame frame(ctx, 0xC0u);
    const u32 object = ctx.gpr[4];
    const u32 height_out = ctx.gpr[5];   // s4
    const u32 slope_out = ctx.gpr[6];    // fp
    const u32 third_out = ctx.gpr[7];    // saved at sp+0x50
    const u32 kind_out = ctx.gpr[8];     // s6
    const u32 type_out = ctx.gpr[9];     // s7
    const u32 flag_out = ctx.gpr[10];    // s5
    const float x = ctx.fpr[12];
    const float y = ctx.fpr[13];
    const float z = ctx.fpr[14];
    const float angle = ctx.fpr[15];
    const u32 record = frame.at(0x18u);
    const u32 pair = frame.at(0x10u);
    put(rt, frame.at(0x50u), third_out);
    call(rt, ctx, 0x089545BCu, {record});
    put(rt, frame.at(0x48u), stack_low);
    put(rt, frame.at(0x4Cu), stack_high);
    put_float(rt, frame.at(0x20u), -y);
    put(rt, pair, stack_low);
    put(rt, frame.at(0x14u), stack_high);
    put_float(rt, frame.at(0x18u), x);
    put_float(rt, frame.at(0x1Cu), z);
    const u32 vtable = word(rt, object);
    call_slot(rt, ctx, vtable, word(rt, vtable + 8u), {object, record});
    const u32 id_low = word(rt, frame.at(0x48u));
    const u32 id_high = word(rt, frame.at(0x4Cu));
    const u32 hit_flag = rt.memory().load8(frame.at(0x44u));
    put(rt, word(rt, frame.at(0x50u)), 0u);
    put(rt, pair, id_low);
    put(rt, frame.at(0x14u), id_high);
    put(rt, slope_out, 0u);
    if (hit_flag != 0u) {
        put(rt, height_out, 0u);
        put(rt, flag_out, 0u);
        put(rt, kind_out, 0u);
        put(rt, type_out, 0u);
        ctx.gpr[2] = 0u;
        return;
    }
    const u32 low_bit = rt.memory().load8(frame.at(0x47u)) & 1u;
    const float centre = float_at(rt, frame.at(0x24u));
    put_float(rt, height_out, centre);
    const float half = std::bit_cast<float>(0x3F000000u);
    put(rt, flag_out, low_bit);
    const u32 kind = call(rt, ctx, 0x08954618u, {record});
    const u32 type_byte = rt.memory().load8(frame.at(0x46u));
    put(rt, kind_out, kind);
    const float sine = call_float(rt, ctx, 0x08B49CC8u, {}, {angle});
    put(rt, type_out, type_byte);
    const float cosine = call_float(rt, ctx, 0x08B499B8u, {}, {angle});
    const float sin_half = psp_mul(sine, half);
    const float cos_half = psp_mul(cosine, half);
    const u32 corner_pair = pair;
    const float corner1 = call_float(rt, ctx, 0x088C5834u, {object, corner_pair, frame.at(0u)}, {x - sin_half, y + cos_half, z});
    const float corner2 = call_float(rt, ctx, 0x088C5834u, {object, corner_pair, frame.at(4u)}, {x + sin_half, y - cos_half, z});
    const float corner3 = call_float(rt, ctx, 0x088C5834u, {object, corner_pair, frame.at(8u)}, {x - cos_half, y - sin_half, z});
    const float corner4 = call_float(rt, ctx, 0x088C5834u, {object, corner_pair, frame.at(0xCu)}, {x + cos_half, y + sin_half, z});
    const u32 flag1 = word(rt, frame.at(0u));
    const u32 flag2 = word(rt, frame.at(4u));
    const u32 flag3 = word(rt, frame.at(8u));
    const u32 flag4 = word(rt, frame.at(0xCu));
    if (flag1 != 0u && flag2 != 0u) {
        ctx.gpr[2] = 0u;
        return;
    }
    if (flag3 != 0u && flag4 != 0u) {
        ctx.gpr[2] = 0u;
        return;
    }
    const float one = 1.0f;
    float first;
    if (flag1 != 0u) first = call_float(rt, ctx, 0x08B4A430u, {}, {centre - corner2, half});
    else if (flag2 != 0u) first = call_float(rt, ctx, 0x08B4A430u, {}, {corner1 - centre, half});
    else first = call_float(rt, ctx, 0x08B4A430u, {}, {corner1 - corner2, one});
    put_float(rt, slope_out, first);
    float second;
    if (word(rt, frame.at(8u)) != 0u) second = call_float(rt, ctx, 0x08B4A430u, {}, {centre - corner4, half});
    else if (word(rt, frame.at(0xCu)) != 0u) second = call_float(rt, ctx, 0x08B4A430u, {}, {corner3 - centre, half});
    else second = call_float(rt, ctx, 0x08B4A430u, {}, {corner3 - corner4, one});
    put_float(rt, word(rt, frame.at(0x50u)), second);
    ctx.gpr[2] = 1u;
}

} // namespace
} // namespace big_088C58F0
} // namespace gt::game

GT_DECOMP(0x088C58F0u, gt::game::big_088C58F0::func_088C58F0, gt::ReturnKind::Word);
