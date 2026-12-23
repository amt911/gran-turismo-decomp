// New batch main 125 (main session): functions emitted by the recompiler that no src/ file defines or registers.
// Written by hand from `tools/disasm` as structured C; a draft batch, not yet verified by the differential gate.
#include "decomp_registry.hpp"
#include "gt/game/hot_common.hpp"
#include "gt/vfpu.hpp"
#include "guest_call.hpp"

#include <bit>
#include <cmath>
#include <cstdint>
#include <initializer_list>

namespace gt::game {
namespace new_batch_main_125_p50 {
namespace {

using namespace gt::game::hot;
using psprecomp::AllegrexContext;
using psprecomp::Runtime;
using u32 = std::uint32_t;
using s32 = std::int32_t;
using u64 = std::uint64_t;
using s64 = std::int64_t;
using s16 = std::int16_t;

// A guest call; afterwards v0 holds its result.
u32 call(Runtime &rt, AllegrexContext &ctx, u32 target, std::initializer_list<u32> arguments = {}) {
    ctx.gpr[2] = call_guest(rt, ctx, target, arguments);
    return ctx.gpr[2];
}
// A guest call that leaves v0/v1/f0 as the callee left them; float arguments go in f12-f15.
GuestResult call_keepf(Runtime &rt, AllegrexContext &ctx, u32 target, std::initializer_list<u32> arguments,
                       std::initializer_list<float> float_arguments) {
    const GuestResult result = call_guest(rt, ctx, target, arguments, float_arguments);
    ctx.gpr[2] = result.v0;
    ctx.gpr[3] = result.v1;
    ctx.fpr[0] = result.f0;
    return result;
}
// The compiler's virtual call (`lw v1, 0(object); lw v0, offset(v1); jalr v0`): v1 = the vtable and v0 = the callee at
// entry, a0 = object. A callee that leaves v1 alone hands the vtable back as its second result.
GuestResult call_virtual(Runtime &rt, AllegrexContext &ctx, u32 object, u32 offset, std::initializer_list<u32> arguments) {
    const u32 table = word(rt, object);
    const u32 function = word(rt, table + offset);
    ctx.gpr[3] = table;
    ctx.gpr[2] = function;
    return call_keepf(rt, ctx, function, arguments, {});
}
// The same behind the null check the compiler emits: a null object runs the handler 0x08A5BB7C(message), then the call goes on.
GuestResult call_virtual_checked(Runtime &rt, AllegrexContext &ctx, u32 object, u32 message, u32 offset) {
    if (object == 0u) call(rt, ctx, 0x08A5BB7Cu, {message});
    return call_virtual(rt, ctx, object, offset, {object});
}
s32 signed_half(Runtime &rt, u32 address) { return static_cast<s16>(rt.memory().load16(address)); }
// Allegrex `trunc.w.s`: toward zero; NaN and out of range give 0x7FFFFFFF.
s32 trunc_w_s(float value) {
    if (value < -2147483648.0f) return static_cast<std::int32_t>(0x80000000u);  // Allegrex saturates both ways
    if (!(value < 2147483648.0f)) return 0x7FFFFFFF;
    return static_cast<s32>(value);
}
float bits_float(u32 bits) { return std::bit_cast<float>(bits); }
u32 float_bits(float value) { return std::bit_cast<u32>(value); }

// 0x088AD9E0 (a0 = object table, eight 0x44-byte entries): for every entry whose flag bit 0 (+0x84) is set, walk the path
// node (+0x98) along its 16-byte point records (the count at +0xC; a negative count indexes backwards) until the vector
// to the entry (entry +0x70) is on the node's side, then update the entry's direction (+0x80) and the shared vectors at
// base +8 / +0x3C / +0x48; when the projection test fails the entry's flag bit 0 is cleared.

// 0x08B6BAFC (a0 = y[2] out, f12 = x): the single-precision argument reduction of x modulo pi/2 (fdlibm
// __ieee754_rem_pio2f): y[0] + y[1] ~ x - n * pi/2, v0 = n (negated for a negative x).

// 0x088068B0 (a0 = result out, a1 = key, a2 = count, a3 = eight object pointers): with a count of 8 or more, query the objects
// through their virtual methods, build the record in the table at the +0x1C / +0x18 object (a 10-entry table of 24-byte records,
// +0xF0 into it when the first object's flag is set), find the record with the same (s2, s3) pair and the first one with a smaller
// word +8, shift the records up and insert the new one; then build the result (the index or -1) at sp and move it to a0.
void func_088068B0(Runtime &rt, AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x60u);
    const u32 result_out = ctx.gpr[4];
    const u32 key = ctx.gpr[5];
    const s32 count = static_cast<s32>(ctx.gpr[6]);
    const u32 objects = ctx.gpr[7];
    if (count < 8) return;
    const u32 kNullMessage = 0x08C97DA8u;
    const u32 flag = call_virtual_checked(rt, ctx, word(rt, objects), kNullMessage, 0x30u).v0;
    const u32 s5 = call_virtual_checked(rt, ctx, word(rt, objects + 4u), kNullMessage, 0x3Cu).v0;
    const GuestResult pair = call_virtual_checked(rt, ctx, word(rt, objects + 8u), kNullMessage, 0x50u);
    const u32 s2 = pair.v0;
    const u32 s3 = pair.v1;
    const u32 byte0 = call_virtual_checked(rt, ctx, word(rt, objects + 0xCu), kNullMessage, 0x3Cu).v0;
    const u32 byte1 = call_virtual_checked(rt, ctx, word(rt, objects + 0x10u), kNullMessage, 0x3Cu).v0;
    const u32 byte2 = call_virtual_checked(rt, ctx, word(rt, objects + 0x14u), kNullMessage, 0x3Cu).v0;
    const u32 byte3 = call_virtual_checked(rt, ctx, word(rt, objects + 0x18u), kNullMessage, 0x3Cu).v0;
    const GuestResult last = call_virtual_checked(rt, ctx, word(rt, objects + 0x1Cu), kNullMessage, 0x40u);
    const u32 s6 = last.v0;
    const u32 s7 = last.v1;
    const u32 temporary = frame.at(4u);
    call(rt, ctx, 0x08A57854u, {temporary, key});
    const u32 holder = word(rt, temporary);
    if (holder == 0u) call(rt, ctx, 0x08A5BB7Cu, {0x08C97DD8u});
    u32 table = word(rt, holder + 0x1Cu);
    if (table == 0u) {
        table = word(rt, holder + 0x18u);
        if (table == 0u) call(rt, ctx, 0x08A5BB7Cu, {0x08C97DBCu});
        table = word(rt, table + 0xCu);
    }
    call(rt, ctx, 0x08A5B9ECu, {temporary});
    if (flag != 0u) table += 0xF0u;
    s32 match = 9;
    s32 slot = 10;
    for (s32 index = 0; index < 10; ++index) {
        const u32 record = table + static_cast<u32>(index) * 0x18u;
        if (word(rt, record) == s2 && word(rt, record + 4u) == s3) match = index;
        if (index < slot && static_cast<s32>(word(rt, record + 8u)) < static_cast<s32>(s5)) slot = index;
    }
    u32 position = 0xFFFFFFFFu;
    if (!(match < slot)) {
        if (slot < match) {
            // shift the records [slot, match - 1] up by one
            for (s32 from = match - 1; from >= slot; --from) {
                const u32 source = table + static_cast<u32>(from) * 0x18u;
                const u32 target = source + 0x18u;
                put(rt, target, word(rt, source));
                put(rt, target + 4u, word(rt, source + 4u));
                put(rt, target + 8u, word(rt, source + 8u));
                for (u32 b = 0u; b < 4u; ++b) rt.memory().store8(target + 0xCu + b, rt.memory().load8(source + 0xCu + b));
                put(rt, target + 0x10u, word(rt, source + 0x10u));
                put(rt, target + 0x14u, word(rt, source + 0x14u));
            }
        }
        const u32 record = table + static_cast<u32>(slot) * 0x18u;
        put(rt, record + 0x10u, s6);
        put(rt, record + 0x14u, s7);
        put(rt, record + 8u, s5);
        put(rt, record, s2);
        put(rt, record + 4u, s3);
        rt.memory().store8(record + 0xCu, static_cast<std::uint8_t>(byte0));
        rt.memory().store8(record + 0xDu, static_cast<std::uint8_t>(byte1));
        rt.memory().store8(record + 0xEu, static_cast<std::uint8_t>(byte2));
        rt.memory().store8(record + 0xFu, static_cast<std::uint8_t>(byte3));
        position = static_cast<u32>(slot);
    }
    call(rt, ctx, 0x08A85B1Cu, {frame.at(0u), position});
    if (result_out != frame.at(0u)) call(rt, ctx, 0x08A5BAD8u, {result_out, word(rt, frame.at(0u))});
    call(rt, ctx, 0x08A5B9ECu, {frame.at(0u)});
}

// 0x088F6FC8 (a0 = projection object, a1 = key): load the object's matrices through the matrix-stack calls, copy its two 4x4
// rows sets to +0xC0 / +0xE4.. and derive the frustum fields: the near/far ratios (+0x130 / +0x134), the viewport extents
// (+0x110 .. +0x11C, +0x138 .. +0x144), the clamped integer sizes (+0x148 / +0x14C), the scales (+0x120 / +0x124) and the
// field of view in degrees (+0x128) with the aspect (+0x12C) when +0x14 is not zero.

// 0x088BF3BC (a0 = object, a1 = key, a2 = position out): add up the object's steering contributions (the rotated vector from
// 0x088BF1FC and 0x08B498AC, the +2.0 margins at +0x58 / +0x5C, a half step for the wheel pair), clamp the sum to the limits
// taken from the +0x2C record and move the value at +0x54 toward it by one step (params +0x88 times the world's +0x4F4), then
// add that value times the world's +0x28 / +0x2C direction to the two floats at a2. v0 is left as the world pointer.

// 0x088F381C (a0 = renderer, a1 = box record): build the four corners (fp = sp+0x68, 12 bytes each) of the rotated square of
// the record's +0x14 angle and +8 half size around the point at a1, load the record's matrix (+0x30) into sp+8 and test the
// corners against its plane (sp+8.. + sp+0x14): bit i of the mask is set for each corner behind it (the corner is projected
// through 0x088F32A4 into sp+0x98). All or none outside: draw the whole thing through 0x088F3254; a partial mask clips
// the edges (0x088F3304 interpolation + 0x088F3400) and draws the clipped polygons (0x088F3484 / 0x088F3564 / 0x088F2F90).

// The `lw v0, offset(table); jalr v0` virtual call: the callee starts with v0 = its own address.
GuestResult call_virtual_target(Runtime &rt, AllegrexContext &ctx, u32 object, u32 offset, std::initializer_list<u32> arguments) {
    const u32 function = word(rt, word(rt, object) + offset);
    ctx.gpr[2] = function;
    return call_keepf(rt, ctx, function, arguments, {});
}

// 0x0888C750 (a0 = manager, a1 = key, a2 = u16 id list, a3 = count, t0 = mode byte, t1 = flag byte): when the manager's
// 0x088D4C50 check is zero, first activate every listed object (virtual +0x1C then +0x18 / +0x14 by the flag); then for each id
// (stopping after the first one that reaches the report branch) look the entry up, pick the code (0x23..0x25 from the
// limit tests, -1, or the lookup) and queue an 0x14-byte record {0xD, -, id, code, mode, 0x088DB2C8(id)} through 0x088936A4.

// 0x0888619C (a0 = object, a1 = handler table, a2 = key, a3 = entity): refresh the object from the entity's records when both
// object words +0x40 / +0x44 are set. Pending bit 12 of +0x78 is cleared after the 0x0886B120 / 0x0886BAEC checks; the record
// with tag 3 must have bit 3 of its +4 word; the tag 4 record updates 0x08B4E9E0; the tag 5 record picks the slot (object +0x2B0 +
// 6 * index) whose two halfwords are filled from the controller's string table (0x08CDD048..0x08CDD050) the first time, and
// whose positions (object +0x174 .. +0x180) are read back; then the object's flags are cleared, its transform rebuilt and the
// three handlers of the tag 3 record (+0, +4 bits) called.

// 0x089A2C00 (a0 = phase, a1 = id): the module's event handler. Phase 1 with id 0xFFFF registers the module: 0x08B28DCC, the
// handlers through 0x08B2095C / 0x08A92114 / 0x0897D534 and fourteen name/handler pairs through 0x08BF5AC0, each pair read from
// the table at 0x08C8C580 (8 bytes) into the frame; phase 0 with id 0xFFFF tail-calls 0x08B28DC4 to unregister. v0 is 0xFFFF
// when the id is not 0xFFFF, 1 for another phase.

// 0x08AE991C (a0 = {first, last} index pair, a1 = minimum level, a2 = key, a3 = mode, t0 = minimum match count): look through
// the 56-byte records of the pool at word 0x08D40A3C in [first, last] (a record is live when bit 0 of its byte +4 is set and
// its word +8 equals the key). Mode 0 / 1: pick the live match whose halfword +6 is >= / > the level, preferring the
// largest halfword then the largest word +0xC, and answer its word +0; mode 2: count the matches and those at or above the
// level and answer the word +0 of a pseudo-random one (0x08AD9E2C modulo the count). Too few matches answer
// 0x08AE9798(a0, level); every failure answers -1, logging through 0x08AD83B8 when the flag at 0x08CDFB3C allows.

// 0x08874820 (a0 = object, a1 = key, a2 = spec string): when bit 0 of the halfword +0x26 of the record at a0 + 0xC is set, build a fresh 0x28-byte holder (vtable 0x08CBFC10) with its 16-byte reference block, swap it into the shared
// pointer at a0 + 0xC (releasing the old block: strong then weak count, virtual +8 / +0xC when they reach zero), then split the
// spec "prefix:body%tail" at its last ':' and last '%', and fill the record at +0xC: flags |= 0x10000, +8 = 0x0886B0A4(key),
// +4 = 0x0886B0C8(key, 0), kind byte +0x24 (1, or 2 with a tail), and the two names through 0x08B35F60 / 0x08B945C4 at
// +0xC / +0x10. Finishes with 0x08B98FB8(a0 + 0xC) and 0x0886BC14(key); v0 = 1.

// A virtual call behind the compiler's null check (handler 0x08A5BB7C(message) when the object is null): the callee is
// vtable[offset] of `object`, the arguments are the caller's, v0 holds the callee's address at the call.
GuestResult call_virtual_args(Runtime &rt, AllegrexContext &ctx, u32 object, u32 message, u32 offset,
                              std::initializer_list<u32> arguments) {
    if (object == 0u) call(rt, ctx, 0x08A5BB7Cu, {message});
    const u32 function = word(rt, word(rt, object) + offset);
    ctx.gpr[2] = function;
    return call_keepf(rt, ctx, function, arguments, {});
}

// 0x0883ED54 (a0 = result out, a1 = mode, a2 = list holder {+0 = source, +4 = names}): with a mode of 2 or more, read the
// names object (+4) and each entry of the source (+0) as strings (vtable +0x84), parse the entry's text with 0x08930170 into
// a pair of words (-1/-1 entries are dropped) and hand the pairs and the name count to 0x0893156C; on success convert each
// pair (0x0884CC18) into the names object's array slot. The temporaries (string reps released through 0x08B60804 /
// 0x08B8542C, the two work arrays) are freed, and the string at sp+8 moves to the result.

} // namespace
} // namespace new_batch_main_125_p50
} // namespace gt::game

#define NEW125(address, name, kind) GT_DECOMP(address, gt::game::new_batch_main_125_p50::name, gt::ReturnKind::kind)
NEW125(0x088068B0u, func_088068B0, Word);
