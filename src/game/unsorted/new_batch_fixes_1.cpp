// Fixes 1: functions an earlier draft got wrong (synthetic-gate mismatches), rewritten by hand as structured C from
// `tools.disasm`. v0 is left as the original leaves it on every path. No names: none has evidence.
#include "decomp_registry.hpp"
#include "gt/game/hot_common.hpp"
#include "gt/vfpu.hpp"
#include "guest_call.hpp"

#include <bit>
#include <cstdint>
#include <initializer_list>

namespace gt::game {
namespace new_batch_fixes_1 {
namespace {

using namespace gt::game::hot;
using psprecomp::AllegrexContext;
using psprecomp::Runtime;
using u32 = std::uint32_t;
using s32 = std::int32_t;

// A guest call as the compiler issues it: v0 / v1 / f0 keep the callee's values, so a callee that never writes v0 hands
// the value the caller had on to the code after the call.
GuestResult call_full(Runtime &rt, AllegrexContext &ctx, u32 target, std::initializer_list<u32> arguments = {},
                      std::initializer_list<float> floats = {}) {
    const GuestResult result = call_guest(rt, ctx, target, arguments, floats);
    ctx.gpr[2] = result.v0;
    ctx.gpr[3] = result.v1;
    ctx.fpr[0] = result.f0;
    return result;
}
u32 call(Runtime &rt, AllegrexContext &ctx, u32 target, std::initializer_list<u32> arguments = {}) {
    return call_full(rt, ctx, target, arguments).v0;
}

// `lw v1, (object); lw v0, slot(v1); jalr v0`: at the jalr v0 holds the target and v1 the vtable.
GuestResult call_virtual(Runtime &rt, AllegrexContext &ctx, u32 object, u32 slot, std::initializer_list<u32> arguments) {
    const u32 table = word(rt, object);
    const u32 target = word(rt, table + slot);
    ctx.gpr[3] = table;
    ctx.gpr[2] = target;
    const GuestResult result = call_guest(rt, ctx, target, arguments, {});
    ctx.gpr[2] = result.v0;
    ctx.gpr[3] = result.v1;
    ctx.fpr[0] = result.f0;
    return result;
}

u32 byte_at(Runtime &rt, u32 address) { return rt.memory().load8(address); }
void put_byte(Runtime &rt, u32 address, u32 value) { rt.memory().store8(address, static_cast<std::uint8_t>(value)); }
void put_half(Runtime &rt, u32 address, u32 value) { rt.memory().store16(address, static_cast<std::uint16_t>(value)); }
float float_bits(u32 bits) { return std::bit_cast<float>(bits); }
u32 signed_byte(u32 value) { return static_cast<u32>(static_cast<std::int8_t>(value)); }
u32 signed_half(u32 value) { return static_cast<u32>(static_cast<std::int16_t>(value)); }
// MIPS `ins rt, rs, pos, size`: `size` low bits of `value` replace the field at `pos` of `target`.
u32 insert_bits(u32 target, u32 value, unsigned position, unsigned size) {
    const u32 mask = (size >= 32u ? 0xFFFFFFFFu : ((1u << size) - 1u)) << position;
    return (target & ~mask) | ((value << position) & mask);
}

u32 half_at(Runtime &rt, u32 address) { return rt.memory().load16(address); }

// 0x0885BCA8 is not here: new_batch_main_54 (PR #771) already registers it, and one address has one registration.

// 0x08872E18 (a0 = an object, a1 = a source): clears bit 0 of the flags (+0x100) of the member at +0x5C, scales the source's
// float answer (vtable slot 0x1C) by 0x0886B0F8(+8) and by 60, and passes it on; when 0x0886B444(+8, 3) is zero and
// 0x0886A9A0(+4, 5) finds an object, that object's data is applied and bit 0 is set again. Tail call 0x0890AEBC(*(+0x5C) + 8)
// with the scale in f12.
void func_08872E18(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    const u32 source = ctx.gpr[5];
    const u32 block = self + 0xCu;
    float scale = 0.0f;
    u32 next_a0 = 0u;
    u32 tail_a1 = 0u;
    {
        GuestFrame frame(ctx, 0x30u);
        const u32 member = word(rt, self + 0x5Cu);
        put(rt, member + 0x100u, insert_bits(word(rt, member + 0x100u), 0u, 0u, 1u));
        scale = call_virtual(rt, ctx, source, 0x1Cu, {source}).f0;
        scale = scale * call_full(rt, ctx, 0x0886B0F8u, {word(rt, self + 8u)}).f0;
        call(rt, ctx, 0x088728C0u, {word(rt, self + 0x5Cu), block});
        call_full(rt, ctx, 0x08872054u, {word(rt, self + 0x5Cu)}, {scale * 60.0f});
        u32 spare = 5u;  // a1 as the callees leave it: it reaches the tail call
        if (call(rt, ctx, 0x0886B444u, {word(rt, self + 8u), 3u}) == 0u) {
            GuestResult last = call_full(rt, ctx, 0x0886A9A0u, {word(rt, self + 4u), 5u});
            const u32 found = last.v0;
            spare = last.a1;
            if (found != 0u) {
                spare = call_full(rt, ctx, 0x0886F8CCu, {found, spare}).a1;
                spare = call_full(rt, ctx, 0x0886F8E4u, {found, spare}).a1;
                const u32 target = word(rt, self + 0x5Cu);
                last = call_full(rt, ctx, 0x0886F8D4u, {found, spare});
                spare = call_full(rt, ctx, 0x08872AC8u, {target, block, last.v0}).a1;
                const u32 flags = word(rt, word(rt, self + 0x5Cu) + 0x100u) | 1u;
                put(rt, word(rt, self + 0x5Cu) + 0x100u, flags);
                ctx.gpr[2] = flags;
            }
        }
        tail_a1 = spare;
        next_a0 = word(rt, self + 0x5Cu) + 8u;
    }
    ctx.fpr[12] = scale;
    tail_call(ctx, 0x0890AEBCu, {next_a0, tail_a1});
}

// Signed 32-bit x * 0x51EB851F, high word (the compiler's division by 100).
s32 high_word_of_hundredth(s32 value) { return static_cast<s32>((static_cast<std::int64_t>(value) * 0x51EB851FLL) >> 32); }

// 0x08B58178 (f12 = degrees; returns a float): the cosine as the VFPU gives it for the angle in quarter turns reduced modulo 4.
void func_08B58178(Runtime &rt, AllegrexContext &ctx) {
    namespace v = gt::vfpu;
    (void)rt;
    const u32 angle_bits = std::bit_cast<u32>(ctx.fpr[12]);
    v::move_to(ctx, angle_bits, 0x00u);                       // mtv S000
    v::move_to(ctx, 0x3C360B61u, 0x20u);                      // mtv S001 (1 / 90)
    v::binary(ctx, v::Binary::Mul, 0x40u, 0x00u, 0x20u, 1u);  // vmul.s S002, S000, S001
    v::load_half(ctx, 0x00u, 0x3400u);                        // vfim.s S000, 0.25
    v::binary(ctx, v::Binary::Mul, 0x20u, 0x40u, 0x00u, 1u);  // vmul.s S001, S002, S000
    v::float_to_int(ctx, 17u, 0x20u, 0x20u, 0u, 1u);          // vf2iz.s S001, S001, 0
    v::int_to_float(ctx, 0x20u, 0x20u, 0u, 1u);               // vi2f.s S001, S001, 0
    v::load_half(ctx, 0x00u, 0x4400u);                        // vfim.s S000, 4
    v::binary(ctx, v::Binary::Mul, 0x20u, 0x20u, 0x00u, 1u);  // vmul.s S001, S001, S000
    v::binary(ctx, v::Binary::Sub, 0x40u, 0x40u, 0x20u, 1u);  // vsub.s S002, S002, S001
    v::rotation(ctx, 0x00u, 0x40u, 2u, 1u);                   // vrot.p C000, S002, [S, C]
    const u32 cosine = ctx.vfpu_scalar_bits(0x20u);           // mfv v0, S001
    ctx.gpr[2] = cosine;
    ctx.fpr[0] = std::bit_cast<float>(cosine);
}

// 0x08BE6674 (a0 = a destination array, a1 = a count, a2 = a source object): the source's 0x30-byte record (words +4 / +8,
// floats +0xC..+0x2C) is copied to each element with the vtable word 0x08CCDE00 at +0 (a null destination skips the copy).

} // namespace
} // namespace new_batch_fixes_1
} // namespace gt::game

#define NEW_FIX1(address, name, kind) GT_DECOMP(address, gt::game::new_batch_fixes_1::name, gt::ReturnKind::kind)
NEW_FIX1(0x08872E18u, func_08872E18, Word);
NEW_FIX1(0x08B58178u, func_08B58178, Float);
