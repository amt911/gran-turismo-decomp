// New batch main 23: 80 functions emitted by the recompiler that no `src/` file defined or registered (588..640 bytes
// each, 147..160 instructions), written as structured C from `tools.disasm` one function at a time. Role words in the
// comments describe access shapes; none is a game name.
//
// Every call passes the argument registers the original sets before the `jal` (a0-a3, t0-t3, f12-f15): `call_set` /
// `call_setf` write them to the context like the original and leave the ones it does not set alone. The callee-saved
// registers are restored before the return or the tail call (`SavedRegisters`). The delay slot of a `jal` runs BEFORE
// the call, a likely branch's delay slot only when the branch is taken, and v0 / v1 / f0 are set as the original
// leaves them on every path.
//
// Audits (draft, nothing verified by a gate yet): tools.frame_audit 0 wrong; tools.literal_check 0 missing;
// tools.sp_loads lists 34 `lw $sN, off($sp)` spills (the compiler's own temporaries), every one read back as
// `word(rt, frame.at(off))` above; tools.arg_reads lists 5 calls that pass fewer registers than their callee reads
// (0x0899FD68 x2, 0x0899FAB0, 0x08B8E380, 0x088547C4) - the original leaves those registers as its own caller's and
// the decompiled code does the same (call_set does not write them).
#include "decomp_registry.hpp"
#include "gt/game/hot_common.hpp"
#include "guest_call.hpp"

#include <bit>
#include <cmath>
#include <cstdint>
#include <initializer_list>

namespace gt::game {
namespace new_batch_main_23_s2 {
namespace {

using namespace gt::game::hot;
using psprecomp::AllegrexContext;
using psprecomp::Runtime;
using s32 = std::int32_t;
using u32 = std::uint32_t;

// The callee's return registers stay in the context, as after the original's `jal`.
inline void take(AllegrexContext &ctx, const GuestResult &result) {
    ctx.gpr[2] = result.v0;
    ctx.gpr[3] = result.v1;
    ctx.fpr[0] = result.f0;
}
inline GuestResult call_keep(Runtime &rt, AllegrexContext &ctx, u32 address, std::initializer_list<u32> arguments,
                             std::initializer_list<float> floats) {
    const GuestResult result = call_guest(rt, ctx, address, arguments, floats);
    take(ctx, result);
    return result;
}
inline GuestResult call_keep(Runtime &rt, AllegrexContext &ctx, u32 address, std::initializer_list<u32> arguments = {}) {
    return call_keep(rt, ctx, address, arguments, {});
}
// A guest call with a0-a3 / t0-t3 set like the original sets them before the `jal`.
inline GuestResult call_set_result(Runtime &rt, AllegrexContext &ctx, u32 address,
                                   std::initializer_list<u32> arguments, std::initializer_list<float> floats = {}) {
    unsigned reg = 4u;
    for (const u32 argument : arguments) {
        if (reg <= 11u) ctx.gpr[reg++] = argument;
    }
    unsigned freg = 12u;
    for (const float argument : floats) {
        if (freg <= 15u) ctx.fpr[freg++] = argument;
    }
    return call_keep(rt, ctx, address, arguments, floats);
}
inline u32 call_set(Runtime &rt, AllegrexContext &ctx, u32 address, std::initializer_list<u32> arguments,
                    std::initializer_list<float> floats = {}) {
    return call_set_result(rt, ctx, address, arguments, floats).v0;
}
// A virtual call: v1 = the object's vtable, v0 = the slot's function, then jalr v0.
inline GuestResult call_virtual_result(Runtime &rt, AllegrexContext &ctx, u32 object, u32 offset,
                                       std::initializer_list<u32> arguments = {},
                                       std::initializer_list<float> floats = {}) {
    const u32 table = word(rt, object);
    const u32 function = word(rt, table + offset);
    ctx.gpr[3] = table;
    ctx.gpr[2] = function;
    unsigned reg = 4u;
    for (const u32 argument : arguments) {
        if (reg <= 11u) ctx.gpr[reg++] = argument;
    }
    unsigned freg = 12u;
    for (const float argument : floats) {
        if (freg <= 15u) ctx.fpr[freg++] = argument;
    }
    return call_keep(rt, ctx, function, arguments, floats);
}
inline u32 call_virtual(Runtime &rt, AllegrexContext &ctx, u32 object, u32 offset,
                        std::initializer_list<u32> arguments = {}, std::initializer_list<float> floats = {}) {
    return call_virtual_result(rt, ctx, object, offset, arguments, floats).v0;
}
inline s32 signed_of(u32 value) { return static_cast<s32>(value); }
inline s32 signed_half(Runtime &rt, u32 address) { return static_cast<std::int16_t>(rt.memory().load16(address)); }
inline s32 signed_byte(Runtime &rt, u32 address) { return static_cast<std::int8_t>(rt.memory().load8(address)); }
inline u32 byte_u(Runtime &rt, u32 address) { return rt.memory().load8(address); }
inline void put8(Runtime &rt, u32 address, u32 value) { rt.memory().store8(address, static_cast<std::uint8_t>(value)); }
inline void put16(Runtime &rt, u32 address, u32 value) { rt.memory().store16(address, static_cast<std::uint16_t>(value)); }
inline u32 sext8(u32 value) { return static_cast<u32>(static_cast<s32>(static_cast<std::int8_t>(value))); }
inline u32 sext16(u32 value) { return static_cast<u32>(static_cast<s32>(static_cast<std::int16_t>(value))); }

// s0-s7 are callee-saved: the original saves and restores them.
struct SavedRegisters {
    AllegrexContext &ctx;
    u32 saved[8];
    explicit SavedRegisters(AllegrexContext &c) : ctx(c) {
        for (unsigned i = 0u; i < 8u; ++i) saved[i] = c.gpr[16u + i];
    }
    ~SavedRegisters() {
        for (unsigned i = 0u; i < 8u; ++i) ctx.gpr[16u + i] = saved[i];
    }
};

// ---------------------------------------------------------------------------------------------------------------
// FPU ops with the asm's operand order (fs first): with two NaN inputs the host returns the first operand's payload, and
// a plain `a * b` may be compiled with the operands swapped. A NaN operand comes back quieted, fs's first.
inline bool fpu_nan_operand(float a, float b, float &out) {
    if (std::isnan(a)) { out = std::bit_cast<float>(std::bit_cast<std::uint32_t>(a) | 0x00400000u); return true; }
    if (std::isnan(b)) { out = std::bit_cast<float>(std::bit_cast<std::uint32_t>(b) | 0x00400000u); return true; }
    return false;
}
inline float fsub_o(float a, float b) { float r; return fpu_nan_operand(a, b, r) ? r : a - b; }
inline float fmul_o(float a, float b) {
    if ((std::isinf(a) && b == 0.0f) || (std::isinf(b) && a == 0.0f)) return std::bit_cast<float>(0x7FC00000u);
    float r; return fpu_nan_operand(a, b, r) ? r : a * b;
}

// 0x0899FED4 (a0 = object, a1 = another object, a2 = a record whose +0x28 is a key and +0x3C a byte): a menu/state
// step. Keys 0xFF0D / 0xFF1B change the flag word at +0x13C (bit 4 cleared / bit 0x10 set) when bit 3 is set and
// return 1; otherwise the object is asked twice (0x0899D3D8 / 0x0899D48C) and the record's byte decides whether
// 0x0899D108(self, [self+0x120]) runs, then 0x0896ED94(self, a1, a2) decides the result. A zero time span makes it
// return bit 3 of the flags; a positive one scales [self+0x134] / [self+0x138] by the ratio and continues with
// 0x0899D214 or 0x0899D174. The last step asserts a holder from 0x08A36C3C and releases it; v0 = 1 then.

// 0x089C5148 (a0 = object, a1 / a2 = a count, a3 = first of `count` coordinate pairs, t0 = first of `count`
// coordinate pairs): asks 0x089A8B20 for a transform and tests it (1,0,0,0 / 0,1,0 / 1 at +0x00,+0x04,+0x08,+0x0C,
// +0x10,+0x14,+0x20); a non-identity one disables the offset path. Then 0x089A8BF4(object), a `count` * 0x1C byte
// block from 0x08B550E0, and one record per element: the pair, -1, 0,0,0x7F,0, and at +0x10/+0x14 either the pair
// plus the transform's +0x18/+0x1C, or 0x08B4AD64(sp, transform, pair); +0x18 = 0. Finally 0x08B555F8(block),
// 0x08B556A0(0, 0, 0x103, 0x101, 3, 0x103) and v0 = 0x08B55588(a1, a2).

// One reference release as the original inlines it: decrement the strong count at object + 4 (alp: the ll/sc loop,
// one core); if it was the last one, call virtual slot 8 (dispose) and decrement the weak count at + 8; if that was the
// last one, call virtual slot 0xC (delete). v0 = 1 unless a virtual call ran, which leaves its result.
u32 release_object(Runtime &rt, AllegrexContext &ctx, u32 object) {
    if (object == 0u) return ctx.gpr[2];
    const u32 strong = word(rt, object + 4u);
    put(rt, object + 4u, strong - 1u);
    ctx.gpr[2] = 1u;
    if (strong != 1u) return 1u;
    u32 value = call_virtual(rt, ctx, object, 8u, {object});
    const u32 weak = word(rt, object + 8u);
    put(rt, object + 8u, weak - 1u);
    ctx.gpr[2] = 1u;
    if (weak != 1u) return 1u;
    value = call_virtual(rt, ctx, object, 0xCu, {object});
    ctx.gpr[2] = value;
    return value;
}

// 0x088AD76C (a0 = object): builds the 8 direction vectors of a box from the three angles at +0x41C / +0x420 /
// +0x424 and the extent at +0x428: the rotated half-extents land at +0x64/+0x68 + 0x44k, each element's +0x0C /
// +0x10 pair is normalized in place, a per-element record at +0x280 + 0x28k gets the direction pair, that pair and
// their (zero) difference normalized, and the largest side's square root lands at +0x3C4; +0x43E = 1, +0x438 = 0,
// then the tail call 0x088AB45C(object).
void func_088AD76C(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    {
        SavedRegisters saved(ctx);
        GuestFrame frame(ctx, 0x40u);
        // the prologue's saves, visible to the callees in the frame
        put(rt, frame.at(0x1Cu), ctx.gpr[23]);  // sw s7
        put(rt, frame.at(0x18u), ctx.gpr[22]);  // sw s6
        put(rt, frame.at(0x14u), ctx.gpr[21]);  // sw s5
        put(rt, frame.at(0x10u), ctx.gpr[20]);  // sw s4
        put(rt, frame.at(0x34u), std::bit_cast<u32>(ctx.fpr[21]));  // swc1 f21
        put(rt, frame.at(0x30u), std::bit_cast<u32>(ctx.fpr[20]));  // swc1 f20
        put(rt, frame.at(0x20u), ctx.gpr[31]);  // sw ra
        put(rt, frame.at(0x0Cu), ctx.gpr[19]);  // sw s3
        put(rt, frame.at(0x08u), ctx.gpr[18]);  // sw s2
        put(rt, frame.at(0x04u), ctx.gpr[17]);  // sw s1
        put(rt, frame.at(0x00u), ctx.gpr[16]);  // sw s0
        const float half = 0.5f;                      // f0
        const float one = 1.0f;                       // f21
        const float a = float_at(rt, self + 0x41Cu);  // f4 / f9
        const float b = float_at(rt, self + 0x428u);  // f1
        const float c = float_at(rt, self + 0x420u);  // f5
        const float d = float_at(rt, self + 0x424u);  // f3
        const float scaled = fmul_o(d, half);                  // f3
        const float cb = fmul_o(b, c);                         // f2
        const float ab = fmul_o(a, b);                         // f1
        const float minus_c = -c;                               // f6
        const float minus_scaled = -scaled;                     // f13
        const float cb_minus_c = fsub_o(cb, c);                        // f8
        const float a_minus_ab = fsub_o(a, ab);                        // f0
        const float scaled_minus_ab = fsub_o(scaled, ab);              // f10
        const float cb_minus_scaled = fsub_o(cb, scaled);              // f12
        const float ab_minus_scaled = fsub_o(ab, scaled);              // f1
        const float scaled_minus_cb = fsub_o(scaled, cb);              // f2
        put_float(rt, self + 0x68u, a_minus_ab);
        put_float(rt, self + 0xA8u, scaled_minus_ab);
        put_float(rt, self + 0xACu, a);
        put_float(rt, self + 0xECu, ab_minus_scaled);
        put_float(rt, self + 0xF0u, a);
        put_float(rt, self + 0x134u, a_minus_ab);
        put_float(rt, self + 0x174u, minus_scaled);
        put_float(rt, self + 0x178u, cb_minus_c);
        put_float(rt, self + 0x1B8u, cb_minus_scaled);
        put_float(rt, self + 0x1BCu, minus_c);
        put_float(rt, self + 0x1FCu, scaled_minus_cb);
        put_float(rt, self + 0x200u, minus_c);
        put_float(rt, self + 0x240u, scaled);
        put_float(rt, self + 0x244u, cb_minus_c);
        put_float(rt, self + 0x64u, scaled);
        put_float(rt, self + 0x130u, minus_scaled);
        float largest = 0.0f;  // f20
        for (u32 index = 0u; index < 8u; ++index) {
            const u32 elem = self + 0x60u + 0x44u * (index & 7u);
            const u32 record = self + 0x280u + 0x28u * (index & 7u);
            const float x = float_at(rt, elem + 4u);
            const float y = float_at(rt, elem + 8u);
            put_float(rt, elem + 0x0Cu, x);
            put_float(rt, elem + 0x10u, y);
            const float length = call_keep(rt, ctx, 0x08B4A708u, {elem + 0x0Cu}).f0;  // x*x + y*y
            (void)call_set(rt, ctx, 0x08B4A560u, {elem + 0x0Cu}, {one / std::sqrt(length)});
            put(rt, elem + 0x44u, 0xFFFFFFFFu);
            put(rt, elem + 0x24u, 0u);
            put(rt, elem + 0x38u, 0u);
            put(rt, elem + 0x40u, 0u);
            put8(rt, elem + 0x3Cu, 0u);
            put8(rt, record + 0x20u, 0u);
            // The record takes the element's pair (read again after the normalising call) and the NEXT element's pair
            // (index + 1, modulo 8: s0 / s1 point at its +4 / +8), then the difference of the two as a perpendicular.
            const u32 next = self + 0x60u + 0x44u * ((index + 1u) & 7u);
            put_float(rt, record + 4u, float_at(rt, elem + 4u));
            put_float(rt, record + 8u, float_at(rt, elem + 8u));
            put_float(rt, record + 0x0Cu, float_at(rt, next + 4u));
            put_float(rt, record + 0x10u, float_at(rt, next + 8u));
            const float this_x = float_at(rt, elem + 4u);
            const float next_x = float_at(rt, next + 4u);
            const float this_y = float_at(rt, elem + 8u);
            const float next_y = float_at(rt, next + 8u);
            const float dx = fsub_o(next_x, this_x);
            const float dy = fsub_o(next_y, this_y);
            put_float(rt, record + 0x14u, dy);
            put_float(rt, record + 0x18u, -dx);
            const float zero = call_keep(rt, ctx, 0x08B4A708u, {record + 0x14u}).f0;
            (void)call_set(rt, ctx, 0x08B4A560u, {record + 0x14u}, {one / std::sqrt(zero)});
            const float cross = fsub_o(fmul_o(-float_at(rt, record + 0x14u), float_at(rt, elem + 4u)),
                                   fmul_o(float_at(rt, record + 0x18u), float_at(rt, elem + 8u)));
            put_float(rt, record + 0x1Cu, cross);  // the third call's delay slot
            const float side = call_keep(rt, ctx, 0x08B4A708u, {elem + 4u}).f0;
            if (largest < side) largest = side;
        }
        put8(rt, self + 0x43Eu, 1u);
        put8(rt, self + 0x438u, 0u);
        put_float(rt, self + 0x3C4u, std::sqrt(largest));
        ctx.gpr[2] = 1u;
    }
    tail_call(ctx, 0x088AB45Cu, {self});
}

// 0x08B99268 family (a0 = an object holding a holder pair at +0 / +4): builds a 0x2C (0x30) byte object from
// 0x08B62344 + 0x088B11D4 with the vtable `table1` (and a zero byte at +0x2C for the 0x30 one), a 0x10-byte holder
// `table2` around it, has 0x08B8E380 fill a holder from the pair (retaining the strong count), a 0x68-byte object
// from 0x08B62344 + 0x088B0418 with a `table3` holder around it (0x08B97820), lets 0x088B0C18 run on the 0x68 object,
// and releases the three holders ([sp+4], [sp+0x14], [sp+0xC]).
void make_and_release_object(Runtime &rt, AllegrexContext &ctx, u32 inner_size, u32 table1, u32 table2, u32 table3,
                             bool clear_tail) {
    const u32 self = ctx.gpr[4];
    SavedRegisters saved(ctx);
    GuestFrame frame(ctx, 0x30u);
    const u32 inner = call_set(rt, ctx, 0x08B62344u, {inner_size});
    (void)call_set(rt, ctx, 0x088B11D4u, {inner});
    put(rt, inner, table1);
    if (clear_tail) put8(rt, inner + 0x2Cu, 0u);
    put(rt, frame.at(8u), inner);
    const u32 first = call_set(rt, ctx, 0x08B62344u, {0x10u});
    put(rt, first, table2);
    put(rt, first + 4u, 1u);
    put(rt, first + 8u, 1u);
    put(rt, first + 0xCu, inner);
    put(rt, frame.at(0xCu), first);
    (void)call_set(rt, ctx, 0x08B8E380u, {frame.at(0xCu), inner, inner, 1u});
    put(rt, frame.at(0x10u), word(rt, self));
    const u32 strong = word(rt, self + 4u);
    put(rt, frame.at(0x14u), strong);
    if (strong != 0u) {
        const u32 count = word(rt, strong + 4u);
        put(rt, strong + 4u, count + 1u);
    }
    const u32 second = call_set(rt, ctx, 0x08B62344u, {0x68u});
    put(rt, frame.at(0u), second);
    (void)call_set(rt, ctx, 0x088B0418u, {second, frame.at(0x10u), frame.at(8u)});
    const u32 third = call_set(rt, ctx, 0x08B62344u, {0x10u});
    put(rt, third, table3);
    put(rt, third + 4u, 1u);
    put(rt, third + 8u, 1u);
    put(rt, third + 0xCu, second);
    put(rt, frame.at(4u), third);
    (void)call_set(rt, ctx, 0x08B97820u, {frame.at(4u), second == 0u ? 0u : second + 0x20u, second});
    ctx.gpr[2] = call_set(rt, ctx, 0x088B0C18u, {frame.at(0u)});
    ctx.gpr[2] = release_object(rt, ctx, word(rt, frame.at(4u)));
    ctx.gpr[2] = release_object(rt, ctx, word(rt, frame.at(0x14u)));
    ctx.gpr[2] = release_object(rt, ctx, word(rt, frame.at(0xCu)));
}

// The original's null-object debug assert: 0x08A5BB7C(message) before the dereference that will fault anyway.
inline void require_object(Runtime &rt, AllegrexContext &ctx, u32 object, u32 message) {
    if (object == 0u) (void)call_set(rt, ctx, 0x08A5BB7Cu, {message});
}

// 0x0881C89C (a0 = result object, a1 = source with a count at +0x00 and an element array at +0x30, a2 = a mode byte):
// for each of `count` 0x22-byte elements, sums the low nibbles of the 0x20 bytes at +2 (the mode byte makes the first
// non-zero nibble count as 1 and stops the scan); an element with no nibble is skipped. Then 0x08930EBC(element's
// halfword, 0, sp+0x10, sp+0x14), 0x0892C8B8([sp+0x14], its result) and 0x08B85EB8(sp+0xC, that, sp+1) build a
// string, 0x08A6D2D4(sp+0x18, sp+0xC) packs it, and the string's object virtual slot 0x98(sp+0x18) decides whether
// slot 0x9C(sp+8, object, sp+0x18) runs; the word at +0x3C of that result is added to the sum. Finally the result
// object's virtual slot 0xA0(sum, sp+0x18) runs. v0 = a0.

// 0x0884100C (a0 = output holder, a1 = count, a2 = an object): the object's virtual slot 0x0C(sp+0x0C, object) makes a
// table; 0x08931090(output, object) and 0x08A98C1C(sp+0x10, its result) give the table's size. For each of `count`
// entries, 0x0893119C(index, sp+0x18, 0x40) fills a 0x40-byte key (a negative answer skips it), 0x08930170(sp+0x18)
// returns a pair, 0x08A5DEE8(sp+0x14, sp+0x18, pair) and 0x0883B820(1, sp+0x14) build a name, and
// 0x08B35FD8(output, name) decides whether the entry lands in the table: 0x08A5DEE8(sp+8, name, pair) into
// table[0x14][index] and the holder loop of 0x08A5BAD8. The collected table is appended to the size at [object+0x14]
// through 0x08A76AA0(sp+4) with 0x08B85798 or 0x08B85F30, then the output holder is assigned the table. Releases follow
// the 0x08D74FD0 empty-string singleton / 0x08B60804 count check / 0x08B8542C path. v0 = the last call's result.

// 0x08A5BAD8(destination, *source) unless they are the same address (the original's `beq` guards).
inline void assign_if_different(Runtime &rt, AllegrexContext &ctx, u32 destination, u32 source) {
    if (destination != source) (void)call_set(rt, ctx, 0x08A5BAD8u, {destination, word(rt, source)});
}

// 0x08851420 (a0 = output holder): 0x088547C4(sp+0x10) gives an object, 0x08854678(object) a value, and
// 0x088A5C18(value, sp+0x24) fills three 12-entry halfword tables at sp+0x28 / sp+0x40 / sp+0x58. Three holders
// (sp+0x14, sp+0x18, sp+0x1C) are created with 0x08A98C1C(holder, 0xC) (`list[i]` at object+0x14 + 4i), a fourth
// (sp+0x20, size 4) after the 12 rounds: each round builds one word per table with 0x08A85B1C(temp, halfword) and
// assigns it into `list[i]` (0x08A5BAD8) when it isn't the temp holder, then releases the temp. The fourth holder
// takes the 12 element count (0x08A85B1C(sp, [sp+0x24])), and holders +4 / +8 / +0xC are assigned into its object's
// +0x14 array once each; the output holder gets the object. Everything is released. v0 = the last release's result.

// 0x088BC31C (a0 = object): a float. a0+0x24 holds a state record: its byte +0xA5 of 3 or 9 answers 5.0f; of 4 with
// a non-zero byte at +0x14 answers 5.0f when the word at a0+8 has a small float at +0x6C4, else 10.0f; otherwise the
// record's +0x0F byte (10.0f and a return when 1) and +0x6D byte pick a tail call of 0x088BB780 / 0x088BB704 with
// f12 = [word(a0+8)+0x6C4] (a1 = a0+4, a0 = [a0+0x18]), or 0x088BB704 runs inline with that float. Then the record's
// +0x08 word against 0x7530 / the byte at +0x0E add (5000 - n/6) * 200 / 5000 or (2000 - n/6) * 40 / 2000, and a
// non-zero byte at +0x52 that 0x088B1A18(*a0) accepts adds byte * 0.33333f. f0 is the sum.

// 0x089865DC (a0 = source): scans one comment from 0x089EC9C8(source)'s stream. "//" skips to 0x0A or -1; "/*" scans
// for the matching "*/" with a nesting counter (a '/' or '*' pair changes it) and pushes back -1 / '*' / '/' on
// end-of-input through 0x089EC958(source, char); a '#' collects its characters into a string built in place (length at
// +0, capacity at +4, flag at +8, buffer at +0xC, grown by 0x08B864EC(sp+4)), has 0x089861BC(source, sp+4) take it, and
// releases the buffer's object unless it is the 0x08D74FD0 singleton (0x08B60804 count check, 0x08B8542C). v0 = the
// last character read.

// 0x08B5D3DC (a0 = container, a1 = a source the index comes from, a2 = the new element): 0x08B5C2B0(a1) gives the
// slot. A slot past count-1 grows the container: 0x08B6461C allocates two `index+4`-word arrays, the old ones (at +4
// and +0xC) are copied and zero-filled, +8 / +4 / +0xC are stored, and the old arrays freed with 0x08B61FC0. Then
// 0x08B6085C(element+4, 1), the old slot element is released (0x08B60804(element+4, -1) == 1 -> virtual slot 4), the
// new element is stored, and every element of the second array (+0xC) is released and cleared the same way.

// 0x0889914C (a0 = object, a1 unused, a2 = a 3-float vector, a3 = a 2-float output, t0 = a float output): asks the
// member at a0+0xC: a virtual slot 8(target, sp) call gives the first float for [sp+0x10]; the manager's slot 0x2C
// gives an object whose slot 0x1C is a source and whose slot 0x18(sp, 5) must accept. Then that source's virtual
// slot 8(source, sp) runs with 0x55 / 5 / the vector at sp+0x28 and the first float at sp+0x10. With both outputs
// non-null and sp+0x4C non-null, the output pair is sp+0x34 / sp+0x38 and, when the byte at sp+0x4C+0 is set,
// the distance from the source (sp+0x4C+0x18) changes by 0x08B49D7C(dx*dx + dy*dy) depending on the side of the
// output pair the source lies on (a negated branch adds, the other subtracts); a closer source answers 0 instead
// of 1 and the distance is stored either way. v0 = 1 when stored, 0 when not.

} // namespace
} // namespace new_batch_main_23_s2
} // namespace gt::game

#define MAIN23(address, name, kind) GT_DECOMP(address, gt::game::new_batch_main_23_s2::name, gt::ReturnKind::kind)
MAIN23(0x088AD76Cu, func_088AD76C, Word);
