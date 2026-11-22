// New batch (main session 462): functions an earlier draft got wrong in the gate (or that two drafters skipped), written as
// structured C from `tools.disasm` (no recompiler output was read). Each body keeps the original's order of calls and stores
// (a store in a `jal`'s delay slot happens before the call, and the callee may read it), leaves v0 as the original leaves it on
// every exit path, and reproduces the frame a callee reads or writes through (GuestFrame). No names: none of these has evidence.
//
// What the gate saw on the previous drafts of these addresses, and what it was:
// - 0x08900A38: the shared constructor body (byte for byte the words of 0x089006DC) skipped the call of 0x08BA1BA8, the
//   one-time static initializer of a global table: RAM at 0x08D75498 / 0x08D75AC0 / 0x08D75C68 stayed unwritten.
// - 0x088AA774: the render block's field base is the *record's* base s4 = object + 0xDC, not the memset's object + 0x5C, so
//   every write sat 0x80 bytes too high (the points at object + 0xDC were never written).
// - 0x08BE241C: the destructor ended with the shared-holder teardown only; the original also calls 0x08B64654(this) last and
//   returns that call's v0, not 0x08CC3000.
// - 0x08C677D4: not drafted (see the note at the end of this file).
#include "decomp_registry.hpp"
#include "gt/game/hot_common.hpp"
#include "guest_call.hpp"

#include <bit>
#include <cstdint>
#include <initializer_list>

namespace gt::game {
namespace new_batch_main_462 {
namespace {

using namespace gt::game::hot;
using psprecomp::AllegrexContext;
using psprecomp::Runtime;
using u32 = std::uint32_t;
using s32 = std::int32_t;

// A guest call with the argument registers set like the original sets them before its `jal` (a0-a3, t0-t3 in order); v0 holds
// the result afterwards, as after the `jal`.
u32 call_set(Runtime &rt, AllegrexContext &ctx, u32 address, std::initializer_list<u32> arguments = {}) {
    unsigned reg = 4u;
    for (const u32 argument : arguments) {
        if (reg <= 11u) ctx.gpr[reg++] = argument;
    }
    ctx.gpr[2] = call_guest(rt, ctx, address, arguments);
    return ctx.gpr[2];
}
// The same with single-precision operands in f12-f15; v0 / v1 / f0 afterwards are the callee's.
GuestResult call_setf(Runtime &rt, AllegrexContext &ctx, u32 address, std::initializer_list<u32> arguments,
                      std::initializer_list<float> float_arguments) {
    unsigned reg = 4u;
    for (const u32 argument : arguments) {
        if (reg <= 11u) ctx.gpr[reg++] = argument;
    }
    unsigned freg = 12u;
    for (const float argument : float_arguments) {
        if (freg <= 15u) ctx.fpr[freg++] = argument;
    }
    const GuestResult result = call_guest(rt, ctx, address, arguments, float_arguments);
    ctx.gpr[2] = result.v0;
    ctx.gpr[3] = result.v1;
    ctx.fpr[0] = result.f0;
    return result;
}
inline u32 byte_u(Runtime &rt, u32 address) { return rt.memory().load8(address); }
inline void put8(Runtime &rt, u32 address, u32 value) { rt.memory().store8(address, static_cast<std::uint8_t>(value)); }
inline s32 signed_byte(Runtime &rt, u32 address) { return static_cast<std::int8_t>(rt.memory().load8(address)); }
// The `ins` instruction: `size` bits of `value` replace the same bits of `destination` from `position` up.
inline u32 insert_bits(u32 destination, u32 value, unsigned position, unsigned size) {
    const u32 mask = ((1u << size) - 1u) << position;
    return (destination & ~mask) | ((value << position) & mask);
}

// ---- 0x08900A38 ----

// 0x08900A38 (a0 = the object; the instruction words are byte for byte those of 0x089006DC): constructor of a 0x4B8-byte
// object. Three vtable words go to +0, +4, +8, then the member constructors run one after another on this + offset (each field
// is defaulted before or after its own constructor exactly where the asm stores it), 0x08BA1BA8 runs the one-time init of the
// global table it owns, and the body ends in a tail call to 0x089000CC with a0 = the object and v0 = the last call's result.
void func_08900A38(Runtime &rt, AllegrexContext &ctx) {
    const u32 object = ctx.gpr[4];
    const float one = 1.0f;
    const float half = 0.5f;
    const float hundred = std::bit_cast<float>(0x42C80000u);
    const float thousand = std::bit_cast<float>(0x447A0000u);
    GuestFrame frame(ctx, 0x50u);

    put(rt, object, 0x08CC5408u);
    put(rt, object + 4u, 0x08CC5438u);
    put(rt, object + 8u, 0x08CC5454u);

    call_set(rt, ctx, 0x08BA0210u, {object + 0xCu});
    call_set(rt, ctx, 0x08BA0140u, {object + 0xCu});
    call_set(rt, ctx, 0x08BA1C34u, {object + 0xCu});
    call_set(rt, ctx, 0x08BA2360u, {object + 0x10u});
    put_float(rt, object + 0x10u, one);
    call_set(rt, ctx, 0x08BA22D4u, {object + 0x14u});
    put_float(rt, object + 0x14u, std::bit_cast<float>(0x3F666666u));  // 0.9
    call_set(rt, ctx, 0x08BA21E4u, {object + 0x18u});
    put_float(rt, object + 0x18u, thousand);
    call_set(rt, ctx, 0x08BA20F4u, {object + 0x1Cu});
    put_float(rt, object + 0x1Cu, one);
    call_set(rt, ctx, 0x08BA2004u, {object + 0x20u});
    put(rt, object + 0x20u, 0u);
    call_set(rt, ctx, 0x08BA1F14u, {object + 0x24u});
    put_float(rt, object + 0x24u, std::bit_cast<float>(0x43480000u));  // 200.0
    call_set(rt, ctx, 0x08BA1E24u, {object + 0x28u});
    put(rt, object + 0x28u, 0u);
    call_set(rt, ctx, 0x08BA1BA8u, {object + 0x10u});
    call_set(rt, ctx, 0x08BA1704u, {object + 0x2Cu});
    call_set(rt, ctx, 0x08BA1678u, {object + 0x3Cu});
    put_float(rt, object + 0x3Cu, hundred);
    call_set(rt, ctx, 0x08BA1588u, {object + 0x40u});
    put_float(rt, object + 0x40u, thousand);
    call_set(rt, ctx, 0x08BA1498u, {object + 0x44u});
    put(rt, object + 0x44u, 0u);
    call_set(rt, ctx, 0x08BA1AB8u, {object + 0x2Cu});
    call_set(rt, ctx, 0x08BA3718u, {object + 0x48u});
    call_set(rt, ctx, 0x08B9FE44u, {object + 0x3E8u});
    call_set(rt, ctx, 0x08BA1964u, {object + 0x3E8u});
    call_set(rt, ctx, 0x08BC624Cu, {object + 0x3F8u});
    put_float(rt, object + 0x3F8u, one);
    put_float(rt, object + 0x3FCu, one);
    put_float(rt, object + 0x400u, one);
    put_float(rt, object + 0x404u, half);
    put(rt, frame.at(0u), object + 0x464u);
    call_set(rt, ctx, 0x08BCC9C8u, {object + 0x3F8u});
    call_set(rt, ctx, 0x08BCBD68u, {object + 0x408u});
    call_set(rt, ctx, 0x08BCBCDCu, {object + 0x40Cu});
    call_set(rt, ctx, 0x08BCBBECu, {object + 0x410u});
    call_set(rt, ctx, 0x08BCBAFCu, {object + 0x414u});
    call_set(rt, ctx, 0x08BCBA0Cu, {object + 0x418u});
    call_set(rt, ctx, 0x08BCB91Cu, {object + 0x41Cu});
    call_set(rt, ctx, 0x08BCB82Cu, {object + 0x420u});
    call_set(rt, ctx, 0x08BCB73Cu, {object + 0x424u});
    call_set(rt, ctx, 0x08BCB64Cu, {object + 0x428u});
    call_set(rt, ctx, 0x08BCB55Cu, {object + 0x42Cu});
    const float tenth = std::bit_cast<float>(0x3DCCCCCDu);  // 0.1
    put_float(rt, object + 0x42Cu, tenth);
    put_float(rt, object + 0x414u, tenth);
    put_float(rt, object + 0x41Cu, tenth);
    put_float(rt, object + 0x424u, tenth);
    put_float(rt, object + 0x428u, half);
    put_float(rt, object + 0x408u, one);
    put_float(rt, object + 0x40Cu, half);
    put_float(rt, object + 0x410u, half);
    put_float(rt, object + 0x418u, half);
    put_float(rt, object + 0x420u, half);
    call_set(rt, ctx, 0x08BCC93Cu, {object + 0x408u});
    call_set(rt, ctx, 0x08BC5B70u, {object + 0x430u});
    call_set(rt, ctx, 0x08BC5C54u, {object + 0x440u});
    put(rt, object + 0x430u, 0u);
    put_float(rt, object + 0x43Cu, one);
    put(rt, object + 0x434u, 0u);
    put(rt, object + 0x438u, 0u);
    put_float(rt, object + 0x440u, one);
    call_set(rt, ctx, 0x08BCC84Cu, {object + 0x430u});
    call_set(rt, ctx, 0x08BBA094u, {object + 0x444u});
    call_set(rt, ctx, 0x08BCC75Cu, {object + 0x444u});
    call_set(rt, ctx, 0x08BBA094u, {object + 0x454u});
    call_set(rt, ctx, 0x08BCC66Cu, {object + 0x454u});
    call_set(rt, ctx, 0x08BBA094u, {object + 0x464u});
    call_set(rt, ctx, 0x08BCC57Cu, {object + 0x464u});
    call_set(rt, ctx, 0x08BBA094u, {object + 0x474u});
    call_set(rt, ctx, 0x08BCC48Cu, {object + 0x474u});
    call_set(rt, ctx, 0x08BBA094u, {object + 0x484u});
    call_set(rt, ctx, 0x08BCC39Cu, {object + 0x484u});
    call_set(rt, ctx, 0x08BBA094u, {object + 0x494u});
    call_set(rt, ctx, 0x08BCC2ACu, {object + 0x494u});
    call_set(rt, ctx, 0x08BBA1DCu, {object + 0x4A4u});
    call_set(rt, ctx, 0x08BCC1BCu, {object + 0x4A4u});
    call_set(rt, ctx, 0x08BC52E0u, {object + 0x4A8u});
    put_float(rt, object + 0x4A8u, hundred);
    call_set(rt, ctx, 0x08BC53B0u, {object + 0x4ACu});
    put_float(rt, object + 0x4ACu, thousand);
    call_set(rt, ctx, 0x08BC5480u, {object + 0x4B0u});
    put(rt, object + 0x4B0u, 0u);
    call_set(rt, ctx, 0x08BC5550u, {object + 0x4B4u});
    put8(rt, object + 0x4B4u, 0u);
    call_set(rt, ctx, 0x08BCC0CCu, {object + 0x4A8u});
    tail_call(ctx, 0x089000CCu, {object});
}

// ---- 0x088AA774 ----

// 0x088AA774 (a0 = object, a1 = a position vector, f12-f15 = four scale values): rebuilds the object's render block from the
// data record at word[word[a0+0x4C]+0x14]. The memset covers object+0x5C .. +0x2DC (0x280 bytes), and everything written after
// it is relative to s4 = object + 0xDC: the (at most 127) 4-word points at +0xDC (source stride 0x18, w = 1), the bit field
// word at +0x2D8 (the record's three signed row counts at bits 0/4/8, 12 and 16, the pair count at 20 and 25), the second row
// group at +0x1BC (stride 0x10 from data+0x184, the fourth word plus 0x08BAE7C8's answer), the byte pairs at +0x29C, the two
// 4-float vectors at +0x27C / +0x28C (relative to the position, w = 1) for 0x08BAE824, and finally the object's own defaults
// (0x80..0x88 from the position, 0x8C/0xA0/0xB4/0xBC = 1/scale, 0xC0/0xC4 = 0.5, 0xC8 = 0.05, halfword 0xDA = 1, byte 0x2DC =
// 1). v0 = 1, or 0 when the object has no record.
void func_088AA774(Runtime &rt, AllegrexContext &ctx) {
    const u32 object = ctx.gpr[4];
    const float scale_w = ctx.fpr[15];
    const float scale_x = ctx.fpr[12];
    const float scale_y = ctx.fpr[13];
    const float scale_z = ctx.fpr[14];
    GuestFrame frame(ctx, 0x70u);
    put(rt, frame.at(0x10u), ctx.gpr[5]);
    const u32 record = word(rt, object + 0x4Cu);
    const u32 data = record != 0u ? word(rt, record + 0x14u) : 0u;
    if (data == 0u) {
        ctx.gpr[4] = 0u;
        ctx.gpr[2] = 0u;
        return;
    }
    call_set(rt, ctx, 0x08B36018u, {object + 0x5Cu, 0u, 0x280u});

    const u32 base = object + 0xDCu;
    const u32 position = word(rt, frame.at(0x10u));
    const s32 point_count = signed_byte(rt, data);
    for (s32 i = 0; i < point_count; ++i) {
        const u32 source = data + 0x18u * static_cast<u32>(i);
        const u32 into = base + 0x10u * static_cast<u32>(i);
        put_float(rt, into, float_at(rt, source + 4u) - float_at(rt, position));
        put_float(rt, into + 4u, float_at(rt, source + 8u) - float_at(rt, position + 4u));
        put_float(rt, into + 0xCu, 1.0f);
        put_float(rt, into + 8u, float_at(rt, source + 0xCu) - float_at(rt, position + 8u));
    }

    u32 flags = word(rt, base + 0x1FCu);
    flags = insert_bits(flags, byte_u(rt, data), 0u, 4u);
    put(rt, base + 0x1FCu, flags);
    flags = insert_bits(flags, byte_u(rt, data), 4u, 4u);
    put(rt, base + 0x1FCu, flags);
    flags = insert_bits(flags, byte_u(rt, data), 8u, 4u);
    put(rt, base + 0x1FCu, flags);

    const s32 row_count = signed_byte(rt, data + 1u);
    if (row_count > 0) {
        for (s32 i = 0; i < row_count; ++i) {
            const u32 source = data + 0x184u + 0x10u * static_cast<u32>(i);
            const u32 into = base + 0xE0u + 0x10u * static_cast<u32>(i);
            put_float(rt, into, float_at(rt, source));
            put_float(rt, into + 4u, float_at(rt, source + 4u));
            put_float(rt, into + 8u, float_at(rt, source + 8u));
            const float extra = float_at(rt, source + 0xCu);
            const GuestResult result = call_setf(rt, ctx, 0x08BAE7C8u, {into, frame.at(0x10u)}, {});
            put_float(rt, into + 0xCu, extra + result.f0);
        }
        // The rows the loop wrote may have covered the flag word, so the original reloads it before the inserts below.
        flags = word(rt, base + 0x1FCu);
    }
    flags = insert_bits(flags, static_cast<u32>(row_count), 12u, 4u);
    put(rt, base + 0x1FCu, flags);
    flags = insert_bits(flags, static_cast<u32>(row_count), 16u, 4u);
    put(rt, base + 0x1FCu, flags);

    const s32 pair_count = signed_byte(rt, data + 2u);
    if (pair_count > 0) {
        for (s32 i = 0; i < pair_count; ++i) {
            const u32 offset = 2u * static_cast<u32>(i);
            put8(rt, base + 0x1C0u + offset, byte_u(rt, data + 0x244u + offset));
            put8(rt, base + 0x1C1u + offset, byte_u(rt, data + 0x245u + offset));
        }
        flags = word(rt, base + 0x1FCu);
    }
    flags = insert_bits(flags, static_cast<u32>(pair_count), 20u, 5u);
    put(rt, base + 0x1FCu, flags);
    flags = insert_bits(flags, static_cast<u32>(pair_count), 25u, 5u);
    put(rt, base + 0x1FCu, flags);

    put_float(rt, base + 0x1F8u, float_at(rt, data + 0x294u));
    put_float(rt, base + 0x1A0u, float_at(rt, data + 0x27Cu) - float_at(rt, position));
    put_float(rt, base + 0x1A4u, float_at(rt, data + 0x280u) - float_at(rt, position + 4u));
    put_float(rt, base + 0x1ACu, 1.0f);
    put_float(rt, base + 0x1A8u, float_at(rt, data + 0x284u) - float_at(rt, position + 8u));
    put_float(rt, base + 0x1B0u, float_at(rt, data + 0x288u) - float_at(rt, position));
    put_float(rt, base + 0x1B4u, float_at(rt, data + 0x28Cu) - float_at(rt, position + 4u));
    put_float(rt, base + 0x1BCu, 1.0f);
    put_float(rt, base + 0x1B8u, float_at(rt, data + 0x290u) - float_at(rt, position + 8u));
    call_set(rt, ctx, 0x08BAE824u, {object + 0x5Cu, base + 0x1A0u});
    call_set(rt, ctx, 0x08BAE824u, {object + 0x6Cu, base + 0x1B0u});
    put_float(rt, object + 0x7Cu, float_at(rt, base + 0x1F8u));
    put(rt, frame.at(8u), 0u);
    put(rt, frame.at(4u), 0u);
    put(rt, frame.at(0u), 0u);
    call_set(rt, ctx, 0x08BAE7A0u, {object + 0x80u, frame.at(8u), frame.at(4u), frame.at(0u)});

    put_float(rt, object + 0xC4u, 0.5f);
    put_float(rt, object + 0xC8u, 0.05f);
    put_float(rt, object + 0xC0u, 0.5f);
    rt.memory().store16(object + 0xDAu, 1u);
    put_float(rt, object + 0xB4u, 1.0f / scale_w);
    put_float(rt, object + 0xBCu, 1.0f / scale_x);
    put_float(rt, object + 0x8Cu, 1.0f / scale_y);
    put_float(rt, object + 0xA0u, 1.0f / scale_z);
    put_float(rt, object + 0x80u, float_at(rt, position));
    put_float(rt, object + 0x84u, float_at(rt, position + 4u));
    put8(rt, object + 0x2DCu, 1u);
    put_float(rt, object + 0x88u, float_at(rt, position + 8u));
    ctx.gpr[4] = 1u;
    ctx.gpr[2] = 1u;
}

// ---- 0x08BE241C ----

// The ll/sc decrement of a shared holder's use count: stores old - 1, leaves v1 = the address, a0 = the old value and v0 = 1
// (the successful sc), and answers whether the count reached zero.
bool count_down(Runtime &rt, AllegrexContext &ctx, u32 address) {
    const u32 old = word(rt, address);
    put(rt, address, old - 1u);
    ctx.gpr[3] = address;
    ctx.gpr[4] = old;
    ctx.gpr[2] = 1u;
    return old == 1u;
}
// `lw v1, 0(holder); lw v0, offset(v1); jalr v0` with a0 = the holder; v0 / v1 / f0 afterwards are the callee's.
void call_vtable(Runtime &rt, AllegrexContext &ctx, u32 holder, u32 offset) {
    const u32 table = word(rt, holder);
    ctx.gpr[3] = table;
    call_indirect(rt, ctx, word(rt, table + offset), {holder});
}
// One member of a chain of shared holders: release the count at +4 and, when that was the last reference, run the object's
// vtable +8 virtual and then the second count at +8 and the +0xC virtual.
void release_holder(Runtime &rt, AllegrexContext &ctx, u32 holder) {
    if (holder == 0u) return;
    if (!count_down(rt, ctx, holder + 4u)) return;
    call_vtable(rt, ctx, holder, 8u);
    if (!count_down(rt, ctx, holder + 8u)) return;
    call_vtable(rt, ctx, holder, 0xCu);
}
// A string-ish block: its header sits 0xC bytes before the data (the shared empty header 0x08D75298 is never freed), and the
// reference count 4 bytes before the data decides whether 0x08B93554 frees it.
void release_string(Runtime &rt, AllegrexContext &ctx, u32 data, u32 scratch) {
    const u32 header = data - 0xCu;
    if (header == 0x08D75298u) return;
    if (static_cast<s32>(call_set(rt, ctx, 0x08B60804u, {data - 4u, 0xFFFFFFFFu})) > 0) return;
    call_set(rt, ctx, 0x08B93554u, {header, scratch});
}

// 0x08BE241C (a0 = the object): destructor of a class holding a chain of shared holders: 0x84, 0x7C, 0x74, the string block at
// 0x50, 0x4C, 0x44, 0x3C and 0x2C are released, the vtable moves from 0x08CC6868 to 0x08CC6888 halfway and to 0x08CC3000 at the
// end, the last holder at 0x24 only releases its +8 count through the +0xC virtual, and the function then calls 0x08B64654(this)
// and returns that call's v0.
void func_08BE241C(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    GuestFrame frame(ctx, 0x20u);
    put(rt, self, 0x08CC6868u);
    release_holder(rt, ctx, word(rt, self + 0x84u));
    release_holder(rt, ctx, word(rt, self + 0x7Cu));
    release_holder(rt, ctx, word(rt, self + 0x74u));
    release_string(rt, ctx, word(rt, self + 0x50u), frame.at(0u));
    release_holder(rt, ctx, word(rt, self + 0x4Cu));
    release_holder(rt, ctx, word(rt, self + 0x44u));
    release_holder(rt, ctx, word(rt, self + 0x3Cu));
    put(rt, self, 0x08CC6888u);
    release_holder(rt, ctx, word(rt, self + 0x2Cu));
    const u32 last = word(rt, self + 0x24u);
    if (last != 0u && count_down(rt, ctx, last + 8u)) call_vtable(rt, ctx, last, 0xCu);
    put(rt, self, 0x08CC3000u);
    call_set(rt, ctx, 0x08B64654u, {self});
}

// 0x08C677D4 is deliberately not drafted: it is a formatted-output core (a format-string scan that hands wide characters to
// 0x08C59E34, runs 0x08C5B850/0x08C5F858 on the raw bytes, calls a vtable +0x30 writer and sizes dynamic stack buffers with
// `subu $sp, $sp, $v0`), and its exit value is a word of the stack slot at fp+0x8 that only a byte of it was stored into. Two
// drafters skipped it; drafting it without a gate run would only add another mismatch.

} // namespace
} // namespace new_batch_main_462
} // namespace gt::game

#define NEW462(address, name, kind) GT_DECOMP(address, gt::game::new_batch_main_462::name, gt::ReturnKind::kind)
NEW462(0x08900A38u, func_08900A38, Word);
NEW462(0x088AA774u, func_088AA774, Word);
NEW462(0x08BE241Cu, func_08BE241C, Word);
