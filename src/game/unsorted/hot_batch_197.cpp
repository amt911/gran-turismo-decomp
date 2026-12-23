// Hot batch 197: thirty-two-instruction functions no route reaches, written by hand from `tools.disasm` and verified by
// synthetic cases (calls that set up an argument or adjust the result, guarded tail calls, fills and copies, copy loops and calls that keep a0 in s0).
// No names: none has evidence.
#include "decomp_registry.hpp"
#include "gt/game/hot_common.hpp"
#include "guest_call.hpp"

#include <bit>
#include <cstdint>
#include <initializer_list>

namespace gt::game {
namespace hot_batch_197 {
namespace {

using namespace gt::game::hot;

std::uint32_t sext(std::uint32_t value, unsigned bits) {
    const unsigned shift = 32u - bits;
    return static_cast<std::uint32_t>(static_cast<std::int32_t>(value << shift) >> shift);
}
std::uint32_t sra(std::uint32_t value, unsigned bits) { return static_cast<std::uint32_t>(static_cast<std::int32_t>(value) >> bits); }
// `ins value, source, position, 1`: the bit at `position` replaced by source's lowest bit.
constexpr std::uint32_t ins(std::uint32_t value, std::uint32_t source, unsigned position) {
    return (value & ~(1u << position)) | ((source & 1u) << position);
}
// The `lui` half of an address whose `lo` is added as a signed 16-bit immediate.
constexpr std::uint32_t high_half(std::uint32_t address) { return (address + 0x8000u) & 0xFFFF0000u; }
std::uint32_t bits_of(float value) { return std::bit_cast<std::uint32_t>(value); }
void jump(psprecomp::AllegrexContext &ctx, std::uint32_t target) { ctx.pc = target; }
// Allegrex `trunc.w.s`: toward zero; NaN and out of range give 0x7FFFFFFF.
std::int32_t trunc_w_s(float value) {
    if (value < -2147483648.0f) return static_cast<std::int32_t>(0x80000000u);  // Allegrex saturates both ways
    if (!(value < 2147483648.0f)) return 0x7FFFFFFF;
    return static_cast<std::int32_t>(value);
}
// `div`: lo the quotient, hi the remainder, both toward zero; INT_MIN / -1 gives INT_MIN and 0 (no host trap), and a
// zero divisor leaves hi = the dividend and lo = -1 (dividend >= 0) or 1, as Allegrex does.
void divide(psprecomp::AllegrexContext &ctx, std::uint32_t dividend, std::uint32_t divisor) {
    const auto a = static_cast<std::int32_t>(dividend);
    const auto b = static_cast<std::int32_t>(divisor);
    if (b == 0) { ctx.lo = a >= 0 ? 0xFFFFFFFFu : 1u; ctx.hi = dividend; return; }
    if (b == -1) { ctx.lo = static_cast<std::uint32_t>(0u - dividend); ctx.hi = 0u; return; }
    ctx.lo = static_cast<std::uint32_t>(a / b);
    ctx.hi = static_cast<std::uint32_t>(a % b);
}
// A `jal` with the registers as they stand (the caller's frame already open); v0 / v1 / f0 back as the callee left them.
void call_here(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx, std::uint32_t target) {
    const GuestResult result = call_guest(rt, ctx, target, {}, {});
    ctx.gpr[2] = result.v0;
    ctx.gpr[3] = result.v1;
    ctx.fpr[0] = result.f0;
}
// The same inside a frame of `bytes` (`addiu sp, sp, -bytes; sw ra; jal; ...; jr ra`).
void call_with(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx, std::uint32_t target, std::uint32_t bytes) {
    GuestFrame frame(ctx, bytes);
    call_here(rt, ctx, target);
}

using u32 = std::uint32_t;
using s32 = std::int32_t;
u32 call(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx, u32 target, std::initializer_list<u32> arguments = {}) {
    ctx.gpr[2] = call_guest(rt, ctx, target, arguments);
    return ctx.gpr[2];
}
// `count > 0`: a scratch pair (frame +0 / +4) is built (0x089AB370), 0x...(query)(frame +0, a1) fills frame +0 with a handle, the
// object at its address (0x08A5BB7C reports a null one) is given `receive(object, [frame + 4])`, and both frame slots are released
// with 0x08A5B9EC. a0 is unused; a1 / a2 / a3 = key, count, extra word.
void query_and_receive(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx, u32 query, u32 klass, u32 receive) {
    const u32 key = ctx.gpr[5];
    const u32 count = ctx.gpr[6];
    const u32 extra = ctx.gpr[7];
    GuestFrame frame(ctx, 0x20u);
    ctx.gpr[4] = frame.at(4u);
    ctx.gpr[5] = extra;
    if (static_cast<s32>(count) <= 0) return;
    call(rt, ctx, 0x089AB370u, {frame.at(4u), extra});
    call(rt, ctx, query, {frame.at(0u), key});
    const u32 object = word(rt, frame.at(0u));
    ctx.gpr[4] = klass;
    if (object == 0u) call(rt, ctx, 0x08A5BB7Cu, {klass});
    call(rt, ctx, receive, {object, word(rt, frame.at(4u))});
    call(rt, ctx, 0x08A5B9ECu, {frame.at(0u)});
    call(rt, ctx, 0x08A5B9ECu, {frame.at(4u)});
}
// `count > 0`: the virtual `slot` = 0x3C of the object at *list (0x08A5BB7C when it is null) gives a value that `convert` maps; it
// is stored into a scratch string (frame +0) with 0x08A85B1C, copied into `self` (0x08A5BAD8) when that is not the scratch itself,
// and the scratch is released (0x08A5B9EC).
void convert_virtual_into(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx, u32 self, u32 count, u32 list, u32 klass, u32 convert) {
    GuestFrame frame(ctx, 0x20u);
    if (static_cast<s32>(count) <= 0) return;
    const u32 object = word(rt, list);
    ctx.gpr[4] = klass;
    if (object == 0u) call(rt, ctx, 0x08A5BB7Cu, {klass});
    const u32 value = call_indirect(rt, ctx, word(rt, word(rt, object) + 0x3Cu), {object});
    const u32 converted = call(rt, ctx, convert, {value});
    call(rt, ctx, 0x08A85B1Cu, {frame.at(0u), converted});
    ctx.gpr[4] = self;
    if (self != frame.at(0u)) call(rt, ctx, 0x08A5BAD8u, {self, word(rt, frame.at(0u))});
    call(rt, ctx, 0x08A5B9ECu, {frame.at(0u)});
}
// The same with a field of `self` (byte at +0x14, signed or not) combined with the virtual's value by `combine`; `store` takes the
// scratch string and the combined value.
void store_combined(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx, u32 klass, u32 slot, bool is_signed,
                    u32 (*combine)(u32, u32), u32 store) {
    const u32 self = ctx.gpr[4];
    const u32 destination = ctx.gpr[5];
    const u32 list = ctx.gpr[7];
    GuestFrame frame(ctx, 0x20u);
    const u32 object = word(rt, list);
    const u32 field = is_signed ? sext(rt.memory().load8(self + 0x14u), 8) : rt.memory().load8(self + 0x14u);
    ctx.gpr[4] = klass;
    if (object == 0u) call(rt, ctx, 0x08A5BB7Cu, {klass});
    const u32 value = call_indirect(rt, ctx, word(rt, word(rt, object) + slot), {object});
    call(rt, ctx, store, {frame.at(0u), combine(field, value)});
    ctx.gpr[4] = destination;
    if (destination != frame.at(0u)) call(rt, ctx, 0x08A5BAD8u, {destination, word(rt, frame.at(0u))});
    call(rt, ctx, 0x08A5B9ECu, {frame.at(0u)});
}
u32 combine_add(u32 field, u32 value) { return field + value; }
u32 combine_and(u32 field, u32 value) { return field & value; }
u32 combine_or(u32 field, u32 value) { return field | value; }
u32 combine_less(u32 field, u32 value) { return static_cast<s32>(field) < static_cast<s32>(value) ? 1u : 0u; }
// Destructor tail of the first kind: set the vtable, release the object at +0x10 unless it is the one 0x08B5C274 names, call the
// virtual at +4 of the object at +8, destroy the member at +0xC (0x08B61BC8), then continue into 0x08B5C280(self).
void release_members_then_base(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    {
        GuestFrame frame(ctx, 0x10u);
        put(rt, self, 0x08CDB7F0u);
        const u32 held = word(rt, self + 0x10u);
        const u32 shared = call(rt, ctx, 0x08B5C274u, {self});
        if (held != shared) {
            const u32 current = word(rt, self + 0x10u);
            ctx.gpr[4] = current;
            if (current != 0u) call(rt, ctx, 0x08B61FC0u, {current});
        }
        const u32 owner = word(rt, self + 8u);
        ctx.gpr[4] = owner;
        if (owner != 0u) call_indirect(rt, ctx, word(rt, word(rt, owner) + 4u), {owner});
        ctx.gpr[4] = self + 0xCu;
        call(rt, ctx, 0x08B61BC8u, {self + 0xCu});
        ctx.gpr[4] = self;
    }
    tail_call(ctx, 0x08B5C280u, {self});
}
// A destructor of an object that owns a reference-counted buffer at `self + 4` (the body starts 0xC in front of the pointer, the
// shared empty body is `empty`): set the first vtable, drop one reference (0x08B60804(buffer - 4, -1)), release the body through
// `release(body, frame)` when the count was not positive, set the second vtable, run 0x08B64654(self).
void release_counted_buffer_then_base(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx, u32 vtable_before, u32 empty, u32 release) {
    const u32 self = ctx.gpr[4];
    GuestFrame frame(ctx, 0x20u);
    const u32 buffer = word(rt, self + 4u);
    const u32 body = buffer - 0xCu;
    ctx.gpr[3] = vtable_before;
    ctx.gpr[5] = 0xFFFFFFFFu;
    ctx.gpr[4] = buffer - 4u;
    put(rt, self, vtable_before);
    ctx.gpr[2] = empty;
    if (body != empty) {
        const u32 references = call(rt, ctx, 0x08B60804u, {buffer - 4u, 0xFFFFFFFFu});
        ctx.gpr[4] = body;
        ctx.gpr[5] = frame.at(0u);
        if (static_cast<s32>(references) <= 0) call(rt, ctx, release, {body, frame.at(0u)});
    }
    ctx.gpr[2] = 0x08CBFF70u;
    put(rt, self, 0x08CBFF70u);
    ctx.gpr[4] = self;
    call(rt, ctx, 0x08B64654u, {self});
}

// `count == 1`: `first(frame +0, a1)` and `second(frame +4, a3)` fill two scratch slots, the object at frame +0 (0x08A5BB7C reports
// a null one) is given `receive(object, [frame + 4])`, and frame +4 then +0 are released with 0x08A5B9EC.
void fill_pair_and_receive(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx, u32 first, u32 second, u32 klass, u32 receive) {
    const u32 key = ctx.gpr[5];
    const u32 count = ctx.gpr[6];
    const u32 extra = ctx.gpr[7];
    GuestFrame frame(ctx, 0x20u);
    ctx.gpr[2] = 1u;
    ctx.gpr[4] = frame.at(0u);
    if (count != 1u) return;
    call(rt, ctx, first, {frame.at(0u), key});
    call(rt, ctx, second, {frame.at(4u), extra});
    const u32 object = word(rt, frame.at(0u));
    ctx.gpr[4] = klass;
    if (object == 0u) call(rt, ctx, 0x08A5BB7Cu, {klass});
    call(rt, ctx, receive, {object, word(rt, frame.at(4u))});
    call(rt, ctx, 0x08A5B9ECu, {frame.at(4u)});
    call(rt, ctx, 0x08A5B9ECu, {frame.at(0u)});
}
// Copy-constructs `count` 0x10-byte records at a0 from the one at a2 (0x08B9432C(dest, source), then the words at +4, +8, +0xC);
// null slots are skipped.
void construct_records(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    u32 dest = ctx.gpr[4];
    const u32 count = ctx.gpr[5];
    const u32 source = ctx.gpr[6];
    GuestFrame frame(ctx, 0x20u);
    if (count == 0u) return;
    u32 done = 0u;
    do {
        ++done;
        if (dest != 0u) {
            call(rt, ctx, 0x08B9432Cu, {dest, source});
            const u32 second = word(rt, source + 4u);
            const u32 third = word(rt, source + 8u);
            const u32 fourth = word(rt, source + 0xCu);
            ctx.gpr[2] = second;
            ctx.gpr[3] = third;
            ctx.gpr[4] = fourth;
            put(rt, dest + 4u, second);
            put(rt, dest + 8u, third);
            put(rt, dest + 0xCu, fourth);
        }
        dest += 0x10u;
    } while (count != done);
}
// Walks the list whose head is the word at 0x08D4067C (node: next at +4; a node whose next has a negative word at +8 ends it) and
// stores into a0[] every node whose flag bit 1 (+0x8B) is clear and whose half at `half_offset` (a2 != 0), or else whose byte
// at +0xE9 is not positive and half at `half_offset`, equals a1; v0 = how many.
void collect_matching(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx, u32 half_offset) {
    u32 out = ctx.gpr[4];
    const u32 wanted = ctx.gpr[5];
    const u32 use_half = ctx.gpr[6];
    const u32 head = word(rt, 0x08D4067Cu);
    u32 node = static_cast<s32>(word(rt, head + 8u)) < 0 ? 0u : head;
    u32 found = 0u;
    while (node != 0u) {
        if ((rt.memory().load8(node + 0x8Bu) & 2u) == 0u) {
            bool skip = false;
            u32 value;
            if (use_half != 0u) {
                value = sext(rt.memory().load16(node + half_offset), 16u);
            } else {
                value = sext(rt.memory().load8(node + 0xE9u), 8u);
                if (static_cast<s32>(value) > 0) skip = true;
                else value = sext(rt.memory().load16(node + half_offset), 16u);
            }
            ctx.gpr[2] = value;
            if (!skip && value == wanted) {
                put(rt, out, node);
                ++found;
                out += 4u;
            }
        }
        u32 next = word(rt, node + 4u);
        if (static_cast<s32>(word(rt, next + 8u)) < 0) next = 0u;
        node = next;
    }
    ctx.gpr[2] = found;
}

} // namespace

#define G ctx.gpr
#define load8(address) rt.memory().load8(address)
#define load16(address) rt.memory().load16(address)
#define store8(address, value) rt.memory().store8((address), static_cast<std::uint8_t>(value))
#define store16(address, value) rt.memory().store16((address), static_cast<std::uint16_t>(value))

void func_0899FCE8(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    query_and_receive(rt, ctx, 0x0899DD60u, 0x08CA496Cu, 0x0899FCC8u);
}
void func_089A7C00(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    query_and_receive(rt, ctx, 0x089A6B34u, 0x08CA4F8Cu, 0x089A7A38u);
}
void func_089A7E7C(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    query_and_receive(rt, ctx, 0x089A6B34u, 0x08CA4F8Cu, 0x089A7E14u);
}
void func_089A7EFC(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    query_and_receive(rt, ctx, 0x089A6B34u, 0x08CA4F8Cu, 0x089A7C80u);
}
void func_089A8144(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    query_and_receive(rt, ctx, 0x089A6B34u, 0x08CA4F8Cu, 0x089A7F7Cu);
}
void func_089B7988(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    query_and_receive(rt, ctx, 0x089B6204u, 0x08CA5920u, 0x089B796Cu);
}
// Releases an object: the first callee fills frame +4 with a handle, the object there (0x08A5BB7C when null) is given to the second callee with the scratch string at frame +0, then `self` takes the scratch unless it is that string, and both slots are released.
void func_08A611C0(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; const std::uint32_t s2 = G[18]; { GuestFrame frame(ctx, 0x20u); G[18] = frame.at(4u); G[17] = G[4]; G[4] = G[18]; call_here(rt, ctx, 0x08A60D90u); G[4] = 0x08CB01D8u; G[16] = word(rt, frame.at(4u)); if (G[16] == 0u) call_here(rt, ctx, 0x08A5BB7Cu); G[4] = frame.at(0u); G[5] = G[16]; call_here(rt, ctx, 0x08A61018u); G[4] = G[17]; if (G[17] != frame.at(0u)) { G[5] = word(rt, frame.at(0u)); call_here(rt, ctx, 0x08A5BAD8u); } G[4] = frame.at(0u); call_here(rt, ctx, 0x08A5B9ECu); G[4] = G[18]; call_here(rt, ctx, 0x08A5B9ECu); } G[16] = s0; G[17] = s1; G[18] = s2; }
// Releases an object: the first callee fills frame +4 with a handle, the object there (0x08A5BB7C when null) is given to the second callee (0x08A99050) with the scratch string at frame +0; `self` takes the scratch unless it is that string, and both slots are released.
void func_08A9922C(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; const std::uint32_t s2 = G[18]; { GuestFrame frame(ctx, 0x20u); G[18] = frame.at(4u); G[17] = G[4]; G[4] = G[18]; call_here(rt, ctx, 0x08A98674u); G[4] = 0x08CB23CCu; G[16] = word(rt, frame.at(4u)); if (G[16] == 0u) call_here(rt, ctx, 0x08A5BB7Cu); G[4] = frame.at(0u); G[5] = G[16]; call_here(rt, ctx, 0x08A99050u); G[4] = G[17]; if (G[17] != frame.at(0u)) { G[5] = word(rt, frame.at(0u)); call_here(rt, ctx, 0x08A5BAD8u); } G[4] = frame.at(0u); call_here(rt, ctx, 0x08A5B9ECu); G[4] = G[18]; call_here(rt, ctx, 0x08A5B9ECu); } G[16] = s0; G[17] = s1; G[18] = s2; }
// Releases an object: the first callee fills frame +4 with a handle, the object there (0x08A5BB7C when null) is given to the second callee (0x08A983F0) with the scratch string at frame +0; `self` takes the scratch unless it is that string, and both slots are released.
void func_08A992AC(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; const std::uint32_t s2 = G[18]; { GuestFrame frame(ctx, 0x20u); G[18] = frame.at(4u); G[17] = G[4]; G[4] = G[18]; call_here(rt, ctx, 0x08A98674u); G[4] = 0x08CB23CCu; G[16] = word(rt, frame.at(4u)); if (G[16] == 0u) call_here(rt, ctx, 0x08A5BB7Cu); G[4] = frame.at(0u); G[5] = G[16]; call_here(rt, ctx, 0x08A983F0u); G[4] = G[17]; if (G[17] != frame.at(0u)) { G[5] = word(rt, frame.at(0u)); call_here(rt, ctx, 0x08A5BAD8u); } G[4] = frame.at(0u); call_here(rt, ctx, 0x08A5B9ECu); G[4] = G[18]; call_here(rt, ctx, 0x08A5B9ECu); } G[16] = s0; G[17] = s1; G[18] = s2; }
void func_089AB9FC(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    fill_pair_and_receive(rt, ctx, 0x089AB370u, 0x08969244u, 0x08CA50C4u, 0x089AB114u);
}
void func_089CF2B0(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    fill_pair_and_receive(rt, ctx, 0x089CD62Cu, 0x089AB370u, 0x08CA69B8u, 0x089CF190u);
}
void func_089E6FA0(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    fill_pair_and_receive(rt, ctx, 0x089E5E50u, 0x089AB370u, 0x08CA7A10u, 0x089E6EECu);
}
// Releases an object: the first callee fills frame +4 with a handle, the object there (0x08A5BB7C when null) is given to the second callee; the scratch string at frame +0 takes the object field +0x8C (0x08A85B1C), `self` takes it unless it is that string, and both slots are released.
void func_0896DCD4(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; const std::uint32_t s2 = G[18]; { GuestFrame frame(ctx, 0x20u); G[18] = frame.at(4u); G[17] = G[4]; G[4] = G[18]; call_here(rt, ctx, 0x08969244u); G[4] = 0x08CA2880u; G[16] = word(rt, frame.at(4u)); if (G[16] == 0u) call_here(rt, ctx, 0x08A5BB7Cu); G[5] = word(rt, G[16] + 0x8Cu); G[4] = frame.at(0u); call_here(rt, ctx, 0x08A85B1Cu); G[4] = G[17]; if (G[17] != frame.at(0u)) { G[5] = word(rt, frame.at(0u)); call_here(rt, ctx, 0x08A5BAD8u); } G[4] = frame.at(0u); call_here(rt, ctx, 0x08A5B9ECu); G[4] = G[18]; call_here(rt, ctx, 0x08A5B9ECu); } G[16] = s0; G[17] = s1; G[18] = s2; }
// Releases an object: the first callee fills frame +4 with a handle, the object there (0x08A5BB7C when null) is given to the second callee; the scratch string at frame +0 takes the object field +0x18 (0x08A85B1C), `self` takes it unless it is that string, and both slots are released.
void func_089740A4(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; const std::uint32_t s2 = G[18]; { GuestFrame frame(ctx, 0x20u); G[18] = frame.at(4u); G[17] = G[4]; G[4] = G[18]; call_here(rt, ctx, 0x08973EF8u); G[4] = 0x08CA2BF0u; G[16] = word(rt, frame.at(4u)); if (G[16] == 0u) call_here(rt, ctx, 0x08A5BB7Cu); G[5] = word(rt, G[16] + 0x18u); G[4] = frame.at(0u); call_here(rt, ctx, 0x08A85B1Cu); G[4] = G[17]; if (G[17] != frame.at(0u)) { G[5] = word(rt, frame.at(0u)); call_here(rt, ctx, 0x08A5BAD8u); } G[4] = frame.at(0u); call_here(rt, ctx, 0x08A5B9ECu); G[4] = G[18]; call_here(rt, ctx, 0x08A5B9ECu); } G[16] = s0; G[17] = s1; G[18] = s2; }
// Releases an object: the first callee fills frame +4 with a handle, the object there (0x08A5BB7C when null) is given to the second callee; the scratch string at frame +0 takes the object field +0x80 (0x08A85B1C), `self` takes it unless it is that string, and both slots are released.
void func_089FFCDC(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; const std::uint32_t s2 = G[18]; { GuestFrame frame(ctx, 0x20u); G[18] = frame.at(4u); G[17] = G[4]; G[4] = G[18]; call_here(rt, ctx, 0x089FF65Cu); G[4] = 0x08CA8A30u; G[16] = word(rt, frame.at(4u)); if (G[16] == 0u) call_here(rt, ctx, 0x08A5BB7Cu); G[5] = word(rt, G[16] + 0x80u); G[4] = frame.at(0u); call_here(rt, ctx, 0x08A85B1Cu); G[4] = G[17]; if (G[17] != frame.at(0u)) { G[5] = word(rt, frame.at(0u)); call_here(rt, ctx, 0x08A5BAD8u); } G[4] = frame.at(0u); call_here(rt, ctx, 0x08A5B9ECu); G[4] = G[18]; call_here(rt, ctx, 0x08A5B9ECu); } G[16] = s0; G[17] = s1; G[18] = s2; }
void func_08837A6C(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    convert_virtual_into(rt, ctx, ctx.gpr[4], ctx.gpr[5], ctx.gpr[6], 0x08C9BA2Cu, 0x0892B8F0u);
}
void func_08837AEC(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    convert_virtual_into(rt, ctx, ctx.gpr[4], ctx.gpr[5], ctx.gpr[6], 0x08C9BA2Cu, 0x0892B918u);
}
// `count > 0`: the virtual at +0x3C of the object at *list (klass 0x08C9BA2C) gives a value that 0x0892B940 converts, stored into
// the scratch string (0x08A85B1C), copied into `self` (0x08A5BAD8) when that is not the scratch, and the scratch is released.
void func_08837B6C(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    convert_virtual_into(rt, ctx, ctx.gpr[4], ctx.gpr[5], ctx.gpr[6], 0x08C9BA2Cu, 0x0892B940u);
}
void func_08C5A09C(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    release_members_then_base(rt, ctx);
}
void func_08C5A130(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    release_members_then_base(rt, ctx);
}
void func_08BE6CC4(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { G[7] = G[6]; if (G[4] != G[5]) { G[8] = 0x08CCE6E0u; G[6] = G[4]; for (;;) { if (G[7] != 0u) { ctx.fpr[0] = float_at(rt, G[4] + 0xCu); ctx.fpr[1] = float_at(rt, G[4] + 0x10u); G[2] = word(rt, G[4] + 4u); G[3] = word(rt, G[4] + 8u); ctx.fpr[2] = float_at(rt, G[4] + 0x14u); ctx.fpr[3] = float_at(rt, G[4] + 0x18u); ctx.fpr[4] = float_at(rt, G[4] + 0x1Cu); put(rt, G[7] + 4u, G[2]); put(rt, G[7] + 8u, G[3]); put_float(rt, G[7] + 0xCu, ctx.fpr[0]); put_float(rt, G[7] + 0x10u, ctx.fpr[1]); put_float(rt, G[7] + 0x14u, ctx.fpr[2]); put_float(rt, G[7] + 0x18u, ctx.fpr[3]); put_float(rt, G[7] + 0x1Cu, ctx.fpr[4]); ctx.fpr[1] = float_at(rt, G[4] + 0x24u); ctx.fpr[0] = float_at(rt, G[4] + 0x20u); put(rt, G[7], G[8]); put_float(rt, G[7] + 0x20u, ctx.fpr[0]); put_float(rt, G[7] + 0x24u, ctx.fpr[1]); } G[4] = G[6] + 0x28u; G[6] = G[4]; G[7] += 0x28u; if (G[4] == G[5]) break; } } G[2] = G[7]; }
void func_08BF4C70(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { G[7] = G[6]; if (G[4] != G[5]) { G[8] = 0x08CCE6E0u; G[6] = G[4]; for (;;) { if (G[7] != 0u) { ctx.fpr[0] = float_at(rt, G[4] + 0xCu); ctx.fpr[1] = float_at(rt, G[4] + 0x10u); G[2] = word(rt, G[4] + 4u); G[3] = word(rt, G[4] + 8u); ctx.fpr[2] = float_at(rt, G[4] + 0x14u); ctx.fpr[3] = float_at(rt, G[4] + 0x18u); ctx.fpr[4] = float_at(rt, G[4] + 0x1Cu); put(rt, G[7] + 4u, G[2]); put(rt, G[7] + 8u, G[3]); put_float(rt, G[7] + 0xCu, ctx.fpr[0]); put_float(rt, G[7] + 0x10u, ctx.fpr[1]); put_float(rt, G[7] + 0x14u, ctx.fpr[2]); put_float(rt, G[7] + 0x18u, ctx.fpr[3]); put_float(rt, G[7] + 0x1Cu, ctx.fpr[4]); ctx.fpr[1] = float_at(rt, G[4] + 0x24u); ctx.fpr[0] = float_at(rt, G[4] + 0x20u); put(rt, G[7], G[8]); put_float(rt, G[7] + 0x20u, ctx.fpr[0]); put_float(rt, G[7] + 0x24u, ctx.fpr[1]); } G[4] = G[6] + 0x28u; G[6] = G[4]; G[7] += 0x28u; if (G[4] == G[5]) break; } } G[2] = G[7]; }
void func_08BC3A40(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    release_counted_buffer_then_base(rt, ctx, 0x08CC4F50u, 0x08D77498u, 0x08C74884u);
}
void func_08BC3BC0(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    release_counted_buffer_then_base(rt, ctx, 0x08CC4F08u, 0x08D75298u, 0x08B93554u);
}
void func_08BBE850(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    construct_records(rt, ctx);
}
void func_08BBEFC8(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    construct_records(rt, ctx);
}
// Splits the byte range [a1, a2) of the buffer at a0: the even part (count = (a2 - a1) & ~3) goes to
// 0x08B79BAC(begin, end, size) with size = word(a0 + 4) - end, the rest to 0x08B9A584(size + begin, word(a0 + 4), sp).
// The size word at a0 + 4 then drops by count, and v0 = begin.
void func_08BA51C0(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 s0 = G[16];
    const u32 s1 = G[17];
    const u32 s2 = G[18];
    const u32 s3 = G[19];
    {
        GuestFrame frame(ctx, 0x30u);
        const u32 self = G[4];
        const u32 begin = G[5];
        const u32 end = G[6];
        const u32 count = (end - begin) & ~3u;
        const u32 size = word(rt, self + 4u) - end;
        G[4] = begin;
        G[5] = end;
        G[6] = size;
        call_here(rt, ctx, 0x08B79BACu);
        G[4] = size + begin;
        G[5] = word(rt, self + 4u);
        G[6] = frame.at(0u);
        call_here(rt, ctx, 0x08B9A584u);
        put(rt, self + 4u, word(rt, self + 4u) - count);
        G[2] = begin;
    }
    G[16] = s0;
    G[17] = s1;
    G[18] = s2;
    G[19] = s3;
}
void func_08BB1324(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; const std::uint32_t s2 = G[18]; const std::uint32_t s3 = G[19]; { GuestFrame frame(ctx, 0x30u); G[19] = G[4]; G[18] = G[5]; G[16] = G[6] - G[18]; G[16] = G[16] >> 2 << 2; G[17] = word(rt, G[4] + 4u); G[4] = G[5]; G[5] = G[6]; G[17] -= G[6]; G[6] = G[17]; call_here(rt, ctx, 0x08B79BACu); G[5] = word(rt, G[19] + 4u); G[4] = G[17] + G[18]; G[6] = frame.at(0u); call_here(rt, ctx, 0x08BB1314u); G[2] = word(rt, G[19] + 4u); G[2] -= G[16]; put(rt, G[19] + 4u, G[2]); G[2] = G[18]; } G[16] = s0; G[17] = s1; G[18] = s2; G[19] = s3; }
// Calls the vtable slot +0x4C of the object at *a2 (0x08A5BB7C reports a null one, given the class 0x08C97BA4) and hands
// its result to the virtual at +0x84 of the object at *a1 as (a0, a1, value). v0 = a0.
void func_08B858C8(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; const std::uint32_t s2 = G[18]; const std::uint32_t s3 = G[19]; { GuestFrame frame(ctx, 0x20u); G[18] = G[5]; G[17] = G[4]; G[4] = 0x08C97BA4u; G[2] = word(rt, G[5]); G[16] = word(rt, G[6]); G[19] = word(rt, G[2] + 0x84u); if (G[16] == 0u) call_here(rt, ctx, 0x08A5BB7Cu); G[3] = word(rt, G[16]); G[2] = word(rt, G[3] + 0x4Cu); G[4] = G[16]; call_here(rt, ctx, G[2]); G[6] = G[2]; G[4] = G[17]; G[5] = G[18]; call_here(rt, ctx, G[19]); G[2] = G[17]; } G[16] = s0; G[17] = s1; G[18] = s2; G[19] = s3; }
void func_08B89E7C(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; const std::uint32_t s2 = G[18]; const std::uint32_t s3 = G[19]; { GuestFrame frame(ctx, 0x20u); G[18] = G[5]; G[17] = G[4]; G[4] = 0x08C98D34u; G[2] = word(rt, G[5]); G[16] = word(rt, G[6]); G[19] = word(rt, G[2] + 0x84u); if (G[16] == 0u) call_here(rt, ctx, 0x08A5BB7Cu); G[3] = word(rt, G[16]); G[2] = word(rt, G[3] + 0x4Cu); G[4] = G[16]; call_here(rt, ctx, G[2]); G[6] = G[2]; G[4] = G[17]; G[5] = G[18]; call_here(rt, ctx, G[19]); G[2] = G[17]; } G[16] = s0; G[17] = s1; G[18] = s2; G[19] = s3; }
void func_08ADE328(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    collect_matching(rt, ctx, 0x12u);
}
void func_08ADE4AC(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    collect_matching(rt, ctx, 0x20u);
}
void func_08ACBF70(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; { GuestFrame frame(ctx, 0x60u); G[17] = G[4]; G[4] = 0x08D69170u; call_here(rt, ctx, 0x08B319A4u); G[4] = 0x08D69170u; G[5] = 1u; bool go = G[2] != 0u; if (!go) { call_here(rt, ctx, 0x08B327ACu); go = G[2] != 0u; if (!go) G[2] = 0u; } if (go) { G[4] = G[17]; G[5] = frame.at(0u); call_here(rt, ctx, 0x08ACB910u); G[4] = G[17]; G[5] = frame.at(0u); if (G[2] == 0u) G[2] = 0u; else { G[2] = 0x3u; put(rt, frame.at(0x30u), G[2]); call_here(rt, ctx, 0x08ACBC78u); } } } G[16] = s0; G[17] = s1; }
void func_08ACBFF0(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; { GuestFrame frame(ctx, 0x60u); G[17] = G[4]; G[4] = 0x08D69170u; call_here(rt, ctx, 0x08B319A4u); G[4] = 0x08D69170u; G[5] = 1u; bool go = G[2] != 0u; if (!go) { call_here(rt, ctx, 0x08B327ACu); go = G[2] != 0u; if (!go) G[2] = 0u; } if (go) { G[4] = G[17]; G[5] = frame.at(0u); call_here(rt, ctx, 0x08ACB910u); G[4] = G[17]; G[5] = frame.at(0u); if (G[2] == 0u) G[2] = 0u; else { G[2] = 0x1u; put(rt, frame.at(0x30u), G[2]); call_here(rt, ctx, 0x08ACBC78u); } } } G[16] = s0; G[17] = s1; }
void func_08AC4850(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; const std::uint32_t s2 = G[18]; { GuestFrame frame(ctx, 0x10u); G[17] = G[4] + 0x30u; G[16] = G[4]; G[4] = G[17]; G[18] = 1u; call_here(rt, ctx, 0x08B34888u); G[2] = word(rt, G[16] + 0x25CCu); bool one = false; while (G[2] != 0u) { G[4] = G[17]; store8(G[16] + 0x25DCu, G[18]); call_here(rt, ctx, 0x08B34B2Cu); G[2] = load8(G[16] + 0x25B2u); if (G[2] == 0u) { one = true; break; } G[2] = word(rt, G[16] + 0x25CCu); } G[16] = one ? 1u : 0u; G[4] = G[17]; call_here(rt, ctx, 0x08B34B24u); G[2] = G[16]; } G[16] = s0; G[17] = s1; G[18] = s2; }
void func_08AC7E5C(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; const std::uint32_t s2 = G[18]; { GuestFrame frame(ctx, 0x10u); G[17] = G[4] + 0x8u; G[16] = G[4]; G[4] = G[17]; G[18] = 1u; call_here(rt, ctx, 0x08B34888u); G[2] = word(rt, G[16] + 0x584u); bool one = false; while (G[2] != 0u) { G[4] = G[17]; store8(G[16] + 0x594u, G[18]); call_here(rt, ctx, 0x08B34B2Cu); G[2] = load8(G[16] + 0x566u); if (G[2] == 0u) { one = true; break; } G[2] = word(rt, G[16] + 0x584u); } G[16] = one ? 1u : 0u; G[4] = G[17]; call_here(rt, ctx, 0x08B34B24u); G[2] = G[16]; } G[16] = s0; G[17] = s1; G[18] = s2; }
// Virtual at +0x4C of the object at *a3 (0x08A5BB7C when it is null), its value xor the field at a0 +0x14, stored into the scratch string (0x08A5FA8C); `a1` takes the scratch unless it is that string, then the scratch is released.
void func_08A6071C(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; const std::uint32_t s2 = G[18]; { GuestFrame frame(ctx, 0x20u); G[16] = word(rt, G[7]); G[17] = G[5]; G[18] = word(rt, G[4] + 0x14u); G[4] = 0x08CB00F8u; if (G[16] == 0u) call_here(rt, ctx, 0x08A5BB7Cu); G[3] = word(rt, G[16]); G[2] = word(rt, G[3] + 0x4Cu); G[4] = G[16]; call_here(rt, ctx, G[2]); G[5] = G[18] ^ G[2]; G[4] = frame.at(0u); call_here(rt, ctx, 0x08A5FA8Cu); G[4] = G[17]; if (G[17] != frame.at(0u)) { G[5] = word(rt, frame.at(0u)); call_here(rt, ctx, 0x08A5BAD8u); } G[4] = frame.at(0u); call_here(rt, ctx, 0x08A5B9ECu); } G[16] = s0; G[17] = s1; G[18] = s2; }
// Virtual at +0x4C of the object at *a3 (0x08A5BB7C when it is null), its value xor the field at a0 +0x14, stored into the scratch string (0x08A85B1C); `a1` takes the scratch unless it is that string, then the scratch is released.
void func_08A86748(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; const std::uint32_t s2 = G[18]; { GuestFrame frame(ctx, 0x20u); G[16] = word(rt, G[7]); G[17] = G[5]; G[18] = word(rt, G[4] + 0x14u); G[4] = 0x08CB181Cu; if (G[16] == 0u) call_here(rt, ctx, 0x08A5BB7Cu); G[3] = word(rt, G[16]); G[2] = word(rt, G[3] + 0x4Cu); G[4] = G[16]; call_here(rt, ctx, G[2]); G[5] = G[18] ^ G[2]; G[4] = frame.at(0u); call_here(rt, ctx, 0x08A85B1Cu); G[4] = G[17]; if (G[17] != frame.at(0u)) { G[5] = word(rt, frame.at(0u)); call_here(rt, ctx, 0x08A5BAD8u); } G[4] = frame.at(0u); call_here(rt, ctx, 0x08A5B9ECu); } G[16] = s0; G[17] = s1; G[18] = s2; }
// Releases an object from the first callee (0x08A40E90 fills frame +0, its handle at +0; 0x08A5BB7C when null, klass 0x08CADBFC):
// 0x08A41554 is given the object and the scratch at frame +4; `self` takes that scratch unless it is that string, and both slots are released.
void func_08A4163C(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; const std::uint32_t s2 = G[18]; { GuestFrame frame(ctx, 0x20u); G[18] = G[4]; G[4] = frame.at(0u); G[17] = frame.at(4u); call_here(rt, ctx, 0x08A40E90u); G[4] = 0x08CADBFCu; G[16] = word(rt, frame.at(0u)); if (G[16] == 0u) call_here(rt, ctx, 0x08A5BB7Cu); G[4] = G[17]; G[5] = G[16]; call_here(rt, ctx, 0x08A41554u); G[4] = G[18]; if (G[18] != G[17]) { G[5] = word(rt, frame.at(4u)); call_here(rt, ctx, 0x08A5BAD8u); } G[4] = G[17]; call_here(rt, ctx, 0x08A5B9ECu); G[4] = frame.at(0u); call_here(rt, ctx, 0x08A5B9ECu); } G[16] = s0; G[17] = s1; G[18] = s2; }
// Fills a scratch pair (frame +0 / +4) through 0x08A40E90; the object at +0 (0x08A5BB7C when it is null) is passed with the
// scratch to 0x08A416BC; the scratch is copied into a0 (0x08A5BAD8) when they differ, and both are released (0x08A5B9EC).
void func_08A417A4(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; const std::uint32_t s2 = G[18]; { GuestFrame frame(ctx, 0x20u); G[18] = G[4]; G[4] = frame.at(0u); G[17] = frame.at(4u); call_here(rt, ctx, 0x08A40E90u); G[4] = 0x08CADBFCu; G[16] = word(rt, frame.at(0u)); if (G[16] == 0u) call_here(rt, ctx, 0x08A5BB7Cu); G[4] = G[17]; G[5] = G[16]; call_here(rt, ctx, 0x08A416BCu); G[4] = G[18]; if (G[18] != G[17]) { G[5] = word(rt, frame.at(4u)); call_here(rt, ctx, 0x08A5BAD8u); } G[4] = G[17]; call_here(rt, ctx, 0x08A5B9ECu); G[4] = frame.at(0u); call_here(rt, ctx, 0x08A5B9ECu); } G[16] = s0; G[17] = s1; G[18] = s2; }
// Loops over the rows of the object at a0: the count is the result of its virtual at +0x1C8 (called with a0 = object), and
// row i (0x30 bytes each, from the table at +0xA8) gets the floats of a1 at +0x20 and +0x24. Returns 0.
void func_08974618(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 object = ctx.gpr[4];
    const u32 source = ctx.gpr[5];
    GuestFrame frame(ctx, 0x20u);
    u32 index = 0u;
    u32 offset = 0u;
    for (;;) {
        const u32 vtable = word(rt, object);
        ctx.gpr[4] = object;
        call_here(rt, ctx, word(rt, vtable + 0x1C8u));
        const bool more = static_cast<s32>(index) < static_cast<s32>(ctx.gpr[2]);
        ++index;
        ctx.gpr[2] = more ? 1u : 0u;
        if (!more) break;
        const u32 row = offset + word(rt, object + 0xA8u);
        put_float(rt, row + 0x20u, float_at(rt, source));
        offset += 0x30u;
        put_float(rt, row + 0x24u, float_at(rt, source + 4u));
    }
}
// As 0x08974618, with the floats stored at row +0x28 and +0x2C. Returns 0.
void func_08974698(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 object = ctx.gpr[4];
    const u32 source = ctx.gpr[5];
    GuestFrame frame(ctx, 0x20u);
    u32 index = 0u;
    u32 offset = 0u;
    for (;;) {
        const u32 vtable = word(rt, object);
        ctx.gpr[4] = object;
        call_here(rt, ctx, word(rt, vtable + 0x1C8u));
        const bool more = static_cast<s32>(index) < static_cast<s32>(ctx.gpr[2]);
        ++index;
        ctx.gpr[2] = more ? 1u : 0u;
        if (!more) break;
        const u32 row = offset + word(rt, object + 0xA8u);
        put_float(rt, row + 0x28u, float_at(rt, source));
        offset += 0x30u;
        put_float(rt, row + 0x2Cu, float_at(rt, source + 4u));
    }
}
// Fills a scratch pair (frame +0 / +4) through 0x089FDB7C; the object at +0 (0x08A5BB7C when it is null) gives its field +0x14 to
// 0x08A85B1C on the scratch; the scratch is copied into a0 (0x08A5BAD8) when they differ, and both are released (0x08A5B9EC).
void func_089FDC8C(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; const std::uint32_t s2 = G[18]; { GuestFrame frame(ctx, 0x20u); G[18] = G[4]; G[4] = frame.at(0u); G[17] = frame.at(4u); call_here(rt, ctx, 0x089FDB7Cu); G[4] = 0x08CA8818u; G[16] = word(rt, frame.at(0u)); if (G[16] == 0u) call_here(rt, ctx, 0x08A5BB7Cu); G[5] = word(rt, G[16] + 0x14u); G[4] = G[17]; call_here(rt, ctx, 0x08A85B1Cu); G[4] = G[18]; if (G[18] != G[17]) { G[5] = word(rt, frame.at(4u)); call_here(rt, ctx, 0x08A5BAD8u); } G[4] = G[17]; call_here(rt, ctx, 0x08A5B9ECu); G[4] = frame.at(0u); call_here(rt, ctx, 0x08A5B9ECu); } G[16] = s0; G[17] = s1; G[18] = s2; }
// As 0x089FDC8C, with 0x08A39AF0 for the first call, klass 0x08CAD480 and the field +0x20 of the object.
void func_08A39C4C(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; const std::uint32_t s2 = G[18]; { GuestFrame frame(ctx, 0x20u); G[18] = G[4]; G[4] = frame.at(0u); G[17] = frame.at(4u); call_here(rt, ctx, 0x08A39AF0u); G[4] = 0x08CAD480u; G[16] = word(rt, frame.at(0u)); if (G[16] == 0u) call_here(rt, ctx, 0x08A5BB7Cu); G[5] = word(rt, G[16] + 0x20u); G[4] = G[17]; call_here(rt, ctx, 0x08A85B1Cu); G[4] = G[18]; if (G[18] != G[17]) { G[5] = word(rt, frame.at(4u)); call_here(rt, ctx, 0x08A5BAD8u); } G[4] = G[17]; call_here(rt, ctx, 0x08A5B9ECu); G[4] = frame.at(0u); call_here(rt, ctx, 0x08A5B9ECu); } G[16] = s0; G[17] = s1; G[18] = s2; }
// Calls 0x08930338 with a2 = the frame (0x60 bytes) and a3 = an index; on success returns the pair at frame + index * 8: for a2 = 0
// v0 / v1 = the words at +0 / +4 of that entry, for a2 = 1 or 2 the words at +0x18 / +0x1C. Any other a2, or a failed call, gives -1 / -1.
void func_0883A3DC(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 selector = ctx.gpr[6];
    const u32 index = ctx.gpr[7];
    GuestFrame frame(ctx, 0x60u);
    ctx.gpr[6] = frame.at(0u);
    call_here(rt, ctx, 0x08930338u);
    const bool ok = ctx.gpr[2] != 0u;
    const u32 entry = frame.at(0u) + (index << 3);
    bool fail = !ok;
    if (ok) {
        if (selector == 0u) {
            ctx.gpr[3] = word(rt, entry + 4u);
            ctx.gpr[2] = word(rt, entry);
        } else if (static_cast<s32>(selector) < 0 || static_cast<s32>(selector) >= 3) {
            fail = true;
        } else {
            ctx.gpr[3] = word(rt, entry + 0x1Cu);
            ctx.gpr[2] = word(rt, entry + 0x18u);
        }
    }
    if (fail) {
        ctx.gpr[2] = 0xFFFFFFFFu;
        ctx.gpr[3] = 0xFFFFFFFFu;
    }
}
// Finds the object of a0's table at +0x5AC through 0x088DA588. When there is one, 0x088DB6E4 takes it with a1 and the code at
// the vtable +0x34 of that object is tail-called (a0 = object, a1 = 0x088DB6E4's result); otherwise it returns 0x088DA588's result.
void func_0885F66C(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    const u32 key = ctx.gpr[5];
    u32 target = 0u;
    {
        GuestFrame frame(ctx, 0x10u);
        const u32 table = word(rt, self);
        const u32 object = word(rt, table + 0x5ACu);
        ctx.gpr[4] = object;
        call_here(rt, ctx, 0x088DA588u);
        const u32 found = ctx.gpr[2];
        ctx.gpr[4] = object;
        ctx.gpr[5] = key;
        if (found != 0u) {
            call_here(rt, ctx, 0x088DB6E4u);
            ctx.gpr[3] = word(rt, found);
            ctx.gpr[4] = found;
            ctx.gpr[25] = word(rt, ctx.gpr[3] + 0x34u);
            ctx.gpr[5] = ctx.gpr[2];
            target = ctx.gpr[25];
        }
    }
    if (target != 0u) jump(ctx, target);
}
// Calls 0x088D9B1C(object at a0+0 table +0x5AC, 1), then 0x0885E4AC, 0x08864A40, 0x08863D58 and 0x0885F3C8 on a0, and
// tail-jumps to 0x0885F428.
void func_08864A74(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; { GuestFrame frame(ctx, 0x10u); G[5] = 1u; G[16] = G[4]; G[2] = word(rt, G[4]); G[4] = word(rt, G[2] + 0x5ACu); call_here(rt, ctx, 0x088D9B1Cu); for (std::uint32_t fn : {0x0885E4ACu, 0x08864A40u, 0x08863D58u, 0x0885F3C8u}) { G[4] = G[16]; call_here(rt, ctx, fn); } G[4] = G[16]; } G[16] = s0; jump(ctx, 0x0885F428u); }
// Slot = word(a0 + 0x70) + 0xC. With a2 != 0, 0x08B7B8C4 (a1 = 0x08C9F790) must allow it. Then the virtual at +0xC of word(slot)
// is called on a scratch (frame +0, a1 = slot), 0x08B4E734 and 0x08B507B8 run on a1, and the result is 1 (0 when refused).
void func_0886EC54(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; { GuestFrame frame(ctx, 0x50u); G[17] = G[5]; G[5] = 0x08C9F790u; G[2] = word(rt, G[4] + 0x70u); G[4] = G[6]; G[16] = G[2] + 0xCu; bool go = true; if (G[6] != 0u) { call_here(rt, ctx, 0x08B7B8C4u); G[3] = 0u; go = G[2] != 0u; } if (go) { G[3] = word(rt, G[16]); G[5] = G[16]; G[2] = word(rt, G[3] + 0xCu); G[4] = frame.at(0u); call_here(rt, ctx, G[2]); G[4] = G[17]; G[5] = frame.at(0u); call_here(rt, ctx, 0x08B4E734u); G[4] = G[17]; call_here(rt, ctx, 0x08B507B8u); G[3] = 1u; } G[2] = G[3]; } G[16] = s0; G[17] = s1; }
// When the byte at a0+0x74 is set: 0x08B4E734 on a scratch (frame +0x40) and a0+0x80, 0x08AF4478 on a1 and the scratch with
// f12 = 1.0, 0x08B4E734 on a0+0xC0, then 0x08AF4504 on a1 and frame +0; the byte at +0x74 is cleared.
void func_088728C0(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    const u32 arg = ctx.gpr[5];
    GuestFrame frame(ctx, 0x90u);
    const u32 scratch = frame.at(0x40u);
    ctx.gpr[5] = self + 0x80u;
    ctx.gpr[2] = load8(self + 0x74u);
    ctx.gpr[4] = scratch;
    if (ctx.gpr[2] != 0u) {
        call_here(rt, ctx, 0x08B4E734u);
        ctx.gpr[1] = 0x3F800000u;
        ctx.fpr[12] = std::bit_cast<float>(ctx.gpr[1]);
        ctx.gpr[4] = arg;
        ctx.gpr[5] = scratch;
        call_here(rt, ctx, 0x08AF4478u);
        ctx.gpr[4] = frame.at(0u);
        ctx.gpr[5] = self + 0xC0u;
        call_here(rt, ctx, 0x08B4E734u);
        ctx.gpr[4] = arg;
        ctx.gpr[5] = frame.at(0u);
        call_here(rt, ctx, 0x08AF4504u);
        store8(self + 0x74u, 0u);
    }
}
// Calls 0x08AB85F0 and 0x08AB856C on a frame slot (+4), then 0x088757EC(a0, the result of 0x08AB856C). With the object at the
// slot's word, when object - 0xC is not the link 0x08D75298 it calls 0x08B60804(object - 4, -1) and, if that returns <= 0,
// 0x08B93554(object - 0xC, frame +0).
void func_08879990(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; { GuestFrame frame(ctx, 0x30u); G[16] = frame.at(4u); G[17] = G[4]; G[4] = G[16]; call_here(rt, ctx, 0x08AB85F0u); G[4] = G[16]; call_here(rt, ctx, 0x08AB856Cu); G[5] = G[2]; G[4] = G[17]; call_here(rt, ctx, 0x088757ECu); G[3] = word(rt, frame.at(4u)); G[2] = 0x08D75298u; G[16] = G[3] - 0xCu; G[5] = 0xFFFFFFFFu; G[4] = G[3] - 4u; if (G[16] != G[2]) { call_here(rt, ctx, 0x08B60804u); G[4] = G[16]; G[5] = frame.at(0u); if (static_cast<std::int32_t>(G[2]) <= 0) call_here(rt, ctx, 0x08B93554u); } } G[16] = s0; G[17] = s1; }
// Stores a2, 0x1F, a1 and a3 & 0xFF in a 0xC0-byte frame (+0xC, +0, +8, +0x10) and calls 0x088936A4 on a1 with the frame, the
// word at a0+0x18 as a0. Then, with target = word(a0+0x28), v0 = target; when it is set, target(a1, a2, a3 & 0xFF, word(a0+0x30)).
void func_0888B360(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; const std::uint32_t s2 = G[18]; const std::uint32_t s3 = G[19]; { GuestFrame frame(ctx, 0xC0u); G[19] = G[4]; G[2] = 0x1Fu; G[18] = G[7] % 0x100u; G[17] = G[6]; G[16] = G[5]; G[5] = frame.at(0u); G[4] = word(rt, G[4] + 0x18u); put(rt, frame.at(0xCu), G[6]); put(rt, frame.at(0u), G[2]); put(rt, frame.at(8u), G[16]); put(rt, frame.at(0x10u), G[18]); call_here(rt, ctx, 0x088936A4u); G[4] = G[16]; G[2] = word(rt, G[19] + 0x28u); G[5] = G[17]; G[6] = G[18]; if (G[2] != 0u) { G[7] = word(rt, G[19] + 0x30u); call_here(rt, ctx, G[2]); } } G[16] = s0; G[17] = s1; G[18] = s2; G[19] = s3; }
// When the byte at a0+0xA0 is set and the word at a0 is not 0, it is cleared; 0x08891D60 runs on a0+0x14, then the virtual at +0x20
// of the object at word(a0+0x94) is called, and the code at 0x08890E8C is tail-jumped with a0 = a0+8, a1 = word(a0+0x8C), a2 = a1 & 0xFF.
void func_08891E78(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    const u32 flag = ctx.gpr[5] % 0x100u;
    bool tail = false;
    {
        GuestFrame frame(ctx, 0x10u);
        ctx.gpr[2] = load8(self + 0xA0u);
        if (ctx.gpr[2] != 0u) {
            ctx.gpr[2] = word(rt, self);
            ctx.gpr[5] = 0u;
            ctx.gpr[4] = self + 0x14u;
            if (ctx.gpr[2] != 0u) {
                store8(self + 0xA0u, 0u);
                call_here(rt, ctx, 0x08891D60u);
                ctx.gpr[4] = word(rt, self + 0x94u);
                ctx.gpr[3] = word(rt, ctx.gpr[4]);
                ctx.gpr[2] = word(rt, ctx.gpr[3] + 0x20u);
                call_here(rt, ctx, ctx.gpr[2]);
                ctx.gpr[5] = word(rt, self + 0x8Cu);
                ctx.gpr[6] = flag;
                ctx.gpr[4] = self + 8u;
                tail = true;
            }
        }
    }
    if (tail) jump(ctx, 0x08890E8Cu);
}
// Calls 0x08B344E0 on the object word(a0); when its count (+0x30) is set, for each entry i of the table at +0x28 (8 bytes:
// object at +0, function at +4) it calls the function with (object, a1), then tail-jumps to 0x08B3457C.
void func_0889D6B8(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; const std::uint32_t s2 = G[18]; { GuestFrame frame(ctx, 0x10u); G[18] = G[5]; G[16] = word(rt, G[4]); G[4] = G[16]; call_here(rt, ctx, 0x08B344E0u); G[2] = word(rt, G[16] + 0x30u); G[4] = G[16]; if (G[2] != 0u) { G[17] = 0u; G[3] = word(rt, G[16] + 0x28u); for (;;) { G[2] = (G[17] << 3) + G[3]; G[5] = G[18]; G[4] = word(rt, G[2]); G[3] = word(rt, G[2] + 4u); G[17] += 1u; call_here(rt, ctx, G[3]); G[2] = word(rt, G[16] + 0x30u); G[2] = G[17] < G[2] ? 1u : 0u; if (G[2] == 0u) break; G[3] = word(rt, G[16] + 0x28u); } G[4] = G[16]; } } G[16] = s0; G[17] = s1; G[18] = s2; jump(ctx, 0x08B3457Cu); }
// Searches the rows of a0 (at +0xA4, 0x48 bytes each, count = word(+0x188)): 0x088B6A3C(a1, row) is called for each row in turn
// until one returns nonzero. Returns that row's index, or -1 when none does.
void func_088B6AC8(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    const u32 arg = ctx.gpr[5];
    GuestFrame frame(ctx, 0x20u);
    ctx.gpr[2] = word(rt, self + 0x188u);
    bool found = false;
    u32 index = 0u;
    if (ctx.gpr[2] != 0u) {
        u32 row = self + 0xA4u;
        ctx.gpr[5] = row;
        for (;;) {
            ctx.gpr[4] = arg;
            call_here(rt, ctx, 0x088B6A3Cu);
            row += 0x48u;
            if (ctx.gpr[2] != 0u) {
                found = true;
                break;
            }
            ctx.gpr[2] = word(rt, self + 0x188u);
            ++index;
            ctx.gpr[2] = index < ctx.gpr[2] ? 1u : 0u;
            ctx.gpr[5] = row;
            if (ctx.gpr[2] == 0u) break;
        }
    }
    ctx.gpr[2] = found ? index : 0xFFFFFFFFu;
}
// Stores a1 at a0+4 and reads the byte at a0+8. When it is clear: 0x08B344E0 on a0+0x1C, 0x088C93C4(a0, a2), the byte is set to 1
// and the code at 0x08B3457C is tail-jumped.
void func_088C9544(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    const u32 field = self + 0x1Cu;
    const u32 value = ctx.gpr[6];
    bool tail = false;
    {
        GuestFrame frame(ctx, 0x10u);
        ctx.gpr[4] = field;
        ctx.gpr[2] = load8(self + 8u);
        put(rt, self + 4u, ctx.gpr[5]);
        if (ctx.gpr[2] == 0u) {
            call_here(rt, ctx, 0x08B344E0u);
            ctx.gpr[4] = self;
            ctx.gpr[5] = value;
            call_here(rt, ctx, 0x088C93C4u);
            ctx.gpr[2] = 1u;
            store8(self + 8u, ctx.gpr[2]);
            ctx.gpr[4] = field;
            tail = true;
        }
    }
    if (tail) jump(ctx, 0x08B3457Cu);
}
// When the word at a0+0x640 is set: 0x088F8A14 on word(a0+0x14C) gives a3; then the code at 0x088E4878 is tail-jumped with a0 = the
// object, a1, a2 as they came, a3 = 0x088F8A14's result and a4 = the old a3. Otherwise the code at 0x088DD714 is tail-jumped.
void func_088D69D0(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    const u32 a1 = ctx.gpr[5];
    const u32 a2 = ctx.gpr[6];
    const u32 a3 = ctx.gpr[7];
    u32 target = 0x088DD714u;
    {
        GuestFrame frame(ctx, 0x20u);
        const u32 object = word(rt, self + 0x640u);
        if (object != 0u) {
            ctx.gpr[4] = word(rt, self + 0x14Cu);
            call_here(rt, ctx, 0x088F8A14u);
            ctx.gpr[7] = ctx.gpr[2];
            ctx.gpr[4] = object;
            ctx.gpr[5] = a1;
            ctx.gpr[6] = a2;
            ctx.gpr[8] = a3;
            target = 0x088E4878u;
        }
    }
    jump(ctx, target);
}
// Calls 0x088D9B9C(a0, a1, a2). When the word at its result +0x1C is 0, 0x088E85C4(result) is called and, if its v0 is 3 or 4,
// the code at 0x088D6A50 is tail-jumped with a0, a1, a2 as they came.
void func_088D7560(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    const u32 a1 = ctx.gpr[5];
    const u32 a2 = ctx.gpr[6];
    bool tail = false;
    {
        GuestFrame frame(ctx, 0x10u);
        call_here(rt, ctx, 0x088D9B9Cu);
        ctx.gpr[3] = word(rt, ctx.gpr[2] + 0x1Cu);
        ctx.gpr[4] = ctx.gpr[2];
        if (ctx.gpr[3] == 0u) {
            call_here(rt, ctx, 0x088E85C4u);
            ctx.gpr[2] = (ctx.gpr[2] - 3u) < 2u ? 1u : 0u;
            ctx.gpr[4] = self;
            ctx.gpr[5] = a1;
            ctx.gpr[6] = a2;
            tail = ctx.gpr[2] != 0u;
        }
    }
    if (tail) jump(ctx, 0x088D6A50u);
}
// 0x089624FC on a0+0x6A4 (a1..a3 as they came); when it returns nonzero: 0x088D5ED0(a0+4), a2 and a3 are stored at +0x6C0 and
// +0x6C4 of a0, 0x088FE2B4 runs on word(a0+0x14) and 0x08B28C74 on a0+0x6CC. Returns 1 when it ran that, else 0.
void func_088D80D4(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    GuestFrame frame(ctx, 0x10u);
    ctx.gpr[4] = self + 0x6A4u;
    call_here(rt, ctx, 0x089624FCu);
    ctx.gpr[8] = 0u;
    ctx.gpr[4] = self + 4u;
    ctx.gpr[3] = 0u;
    if (ctx.gpr[2] != 0u) {
        call_here(rt, ctx, 0x088D5ED0u);
        ctx.gpr[4] = word(rt, self + 0x14u);
        put(rt, self + 0x6C0u, ctx.gpr[6]);
        put(rt, self + 0x6C4u, ctx.gpr[7]);
        call_here(rt, ctx, 0x088FE2B4u);
        ctx.gpr[4] = self + 0x6CCu;
        call_here(rt, ctx, 0x08B28C74u);
        ctx.gpr[3] = 1u;
    }
    ctx.gpr[2] = ctx.gpr[3];
}
// flag = a1 & 0xFF. v0 = (0x088D8918(a0, flag) & 0x088D9178(a0, flag)) != 0, ANDed with 0x088D9588(a0, flag) and then with
// 0x088D7F94(a0, flag): a conjunction of four checks on the same object.
void func_088D9B1C(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    const u32 flag = ctx.gpr[5] % 0x100u;
    GuestFrame frame(ctx, 0x20u);
    ctx.gpr[5] = flag;
    call_here(rt, ctx, 0x088D8918u);
    const u32 first = ctx.gpr[2];
    ctx.gpr[4] = self;
    ctx.gpr[5] = flag;
    call_here(rt, ctx, 0x088D9178u);
    const u32 second = ctx.gpr[2];
    ctx.gpr[4] = self;
    ctx.gpr[5] = flag;
    const u32 both = (first & second) != 0u ? 1u : 0u;
    call_here(rt, ctx, 0x088D9588u);
    const u32 gate = both & ctx.gpr[2];
    ctx.gpr[4] = self;
    ctx.gpr[5] = flag;
    call_here(rt, ctx, 0x088D7F94u);
    ctx.gpr[2] = gate & ctx.gpr[2];
}
void func_088D9D50(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4] + 4u;
    GuestFrame frame(ctx, 0x10u);
    ctx.gpr[4] = self;
    call_here(rt, ctx, 0x088D63D4u);
    const u32 state = ctx.gpr[2];
    ctx.gpr[3] = state;
    if (state == 1u) {
        ctx.gpr[4] = self;
        call_here(rt, ctx, 0x088D5D88u);
        ctx.gpr[2] = ctx.gpr[2] == 0u ? 1u : 0u;
    } else if (state == 2u) {
        ctx.gpr[2] = 1u;
    } else if (state == 0u) {
        ctx.gpr[4] = self;
        call_here(rt, ctx, 0x088D5D98u);
        ctx.gpr[2] = ctx.gpr[2] == 0u ? 1u : 0u;
    } else {
        ctx.gpr[2] = 0u;
    }
}
void func_088DA0CC(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    GuestFrame frame(ctx, 0x10u);
    u32 rate = ctx.gpr[6];
    s32 extra = static_cast<s32>(ctx.gpr[7]);
    if (static_cast<s32>(ctx.gpr[7]) < 0) {
        rate = word(rt, self + 0xA0u);
        extra = static_cast<s32>(word(rt, self + 0xA4u));
    }
    call_here(rt, ctx, 0x088D9C70u);
    const std::uint64_t product = static_cast<std::uint64_t>(rate) * 1000u;
    const std::uint32_t product_high = static_cast<std::uint32_t>(product >> 32);
    const std::uint64_t wide = ((static_cast<std::uint64_t>(product_high) << 32) | product_high)
                             + static_cast<std::uint64_t>(static_cast<std::int64_t>(1000) * extra);
    const std::uint32_t low = ctx.gpr[2] + static_cast<std::uint32_t>(product);
    const std::uint32_t carry = low < ctx.gpr[2] ? 1u : 0u;
    put(rt, self + 0xA8u, low);
    put(rt, self + 0xACu, ctx.gpr[3] + static_cast<std::uint32_t>(wide) + carry);
}
void func_088E5B9C(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    GuestFrame frame(ctx, 0x10u);
    const u32 object = word(rt, self);
    ctx.gpr[3] = word(rt, object + 0x534u);
    u32 result = 0u;
    if (ctx.gpr[3] == 1u) {
        result = 1u;
    } else {
        ctx.gpr[3] = word(rt, object + 0x548u);
        if (ctx.gpr[3] == 0xFFFFFFFFu) {
            result = 0u;
        } else if (ctx.gpr[3] != word(rt, object + 0x54Cu)) {
            result = 1u;
        } else if (static_cast<s32>(word(rt, object + 0x550u)) < 2) {
            result = 0u;
        } else {
            ctx.gpr[4] = word(rt, object + 0xA8u);
            call_here(rt, ctx, 0x08B08A58u);
            result = ctx.gpr[2] != 0u ? 1u : load8(word(rt, self) + 0x524u);
        }
    }
    ctx.gpr[2] = result;
}
void func_088EB644(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    const u32 other = ctx.gpr[5];
    bool tail = false;
    u32 object = 0u;
    u32 vtable = 0u;
    u32 target = 0u;
    u32 tail_arg = 0u;
    {
        GuestFrame frame(ctx, 0x10u);
        const u32 first = word(rt, self + 0x538u);
        call_indirect(rt, ctx, word(rt, word(rt, first) + 0x80u), {first, word(rt, other + 4u)});
        const u32 second = word(rt, self + 0x538u);
        call_indirect(rt, ctx, word(rt, word(rt, second) + 0x80u), {second, word(rt, other + 8u)});
        if (word(rt, other + 0x10u) != 0u) {
            object = word(rt, self + 0x538u);
            vtable = word(rt, object);
            target = word(rt, vtable + 0x80u);
            tail_arg = word(rt, other + 0xCu);
            tail = true;
        }
    }
    if (tail) {
        ctx.gpr[2] = target;
        ctx.gpr[3] = vtable;
        tail_call(ctx, target, {object, tail_arg});
    }
}
void func_088ED374(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    const u32 flag = ctx.gpr[5] & 0xFFu;
    const u32 index = word(rt, self + 0x540u);
    const s32 next = static_cast<s32>(index) + 1;
    const s32 slot = next % 32;
    ctx.gpr[3] = next < 0 ? 31u : 0u;
    u32 result = 0u;
    bool accept = false;
    if (flag == 0u) {
        if (static_cast<u32>(slot) != word(rt, self + 0x53Cu)) {
            ctx.gpr[3] = word(rt, self + 0x544u);
            accept = true;
        }
    } else {
        const u32 difference = static_cast<u32>(slot) - word(rt, self + 0x53Cu);
        const s32 offset = static_cast<s32>(difference) < 0 ? static_cast<s32>(difference + 0x20u) : static_cast<s32>(difference);
        ctx.gpr[3] = static_cast<s32>(difference) < 0 ? 1u : 0u;
        if (offset < 17) {
            if (static_cast<u32>(slot) != word(rt, self + 0x53Cu)) {
                ctx.gpr[3] = word(rt, self + 0x544u);
                accept = true;
            }
        }
    }
    if (accept) {
        put(rt, self + 0x540u, static_cast<u32>(slot));
        result = ctx.gpr[3] + (index << 5);
    }
    ctx.gpr[2] = result;
}
void func_088EF2C4(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    const u32 source = ctx.gpr[5];
    u32 last_v1 = 0u;
    u32 last_a1 = 0u;
    {
        GuestFrame frame(ctx, 0x10u);
        ctx.gpr[4] = self + 4u;
        call_here(rt, ctx, 0x08B344E0u);
        u32 from = source;
        u32 to = self + 0x160u;
        const u32 end = source + 0x120u;
        do {
            const u32 w0 = word(rt, from);
            const u32 w1 = word(rt, from + 4u);
            const u32 w2 = word(rt, from + 8u);
            const u32 w3 = word(rt, from + 0xCu);
            put(rt, to, w0);
            put(rt, to + 4u, w1);
            put(rt, to + 8u, w2);
            put(rt, to + 0xCu, w3);
            last_v1 = w1;
            last_a1 = w3;
            from += 0x10u;
            to += 0x10u;
        } while (from != end);
        store8(self + 0x280u, 1u);
        ctx.gpr[2] = 1u;
    }
    ctx.gpr[3] = last_v1;
    tail_call(ctx, 0x08B3457Cu, {self + 4u, last_a1});
}
void func_088F6678(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 point = ctx.gpr[4];
    const u32 vector = ctx.gpr[5];
    const u32 other = ctx.gpr[6];
    const u32 out = ctx.gpr[7];
    const float px = float_at(rt, point);
    const float py = float_at(rt, point + 4u);
    const float pz = float_at(rt, point + 8u);
    const float dot = float_at(rt, other) * px + float_at(rt, other + 4u) * py + float_at(rt, other + 8u) * pz;
    ctx.gpr[2] = 0u;
    ctx.fpr[0] = 0.0f;
    if (dot == 0.0f) return;
    const float sum = float_at(rt, vector) * px + float_at(rt, vector + 4u) * py + float_at(rt, vector + 8u) * pz
                    + float_at(rt, point + 0xCu);
    const float value = -sum / dot;
    ctx.gpr[2] = 1u;
    ctx.fpr[0] = value;
    put_float(rt, out, value);
}
void func_088F8804(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 out = ctx.gpr[4];
    const u32 a = ctx.gpr[5];
    const u32 b = ctx.gpr[6];
    const float denominator = float_at(rt, b + 0x130u) + float_at(rt, b + 0x130u);
    const float x = (float_at(rt, a) * float_at(rt, a + 0xCu) * float_at(rt, b + 0x110u)
                     - float_at(rt, a + 8u) * float_at(rt, b + 0x114u)) / denominator;
    put_float(rt, out, x);
    const float y = (float_at(rt, a + 4u) * float_at(rt, a + 0xCu) * float_at(rt, b + 0x118u)
                     - float_at(rt, a + 8u) * float_at(rt, b + 0x11Cu)) / (float_at(rt, b + 0x130u) + float_at(rt, b + 0x130u));
    put_float(rt, out + 4u, y);
    const float z = float_at(rt, a + 8u);
    ctx.fpr[0] = 1.0f;
    ctx.fpr[1] = z;
    put_float(rt, out + 0xCu, 1.0f);
    put_float(rt, out + 8u, z);
}
void func_088FA58C(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    const u32 out = ctx.gpr[5];
    GuestFrame frame(ctx, 0x50u);
    put(rt, frame.at(0x30u), 0u);
    put(rt, frame.at(0x34u), 0xFFFFFFFFu);
    ctx.gpr[4] = word(rt, self + 4u);
    ctx.gpr[5] = frame.at(0u);
    call_here(rt, ctx, 0x088FAC2Cu);
    u32 result = 0xFFFFFFFFu;
    if (ctx.gpr[2] != 0u) {
        ctx.gpr[4] = out;
        ctx.gpr[5] = frame.at(0x1Cu);
        call_here(rt, ctx, 0x08BBBE68u);
        const s32 status = static_cast<s32>(word(rt, frame.at(0x34u)));
        result = status < 0 ? 0xFFFFFFFFu : word(rt, frame.at(0x30u));
        put_float(rt, out + 0x14u, 0.5f);
        put(rt, out + 0x18u, 0u);
        put_float(rt, out + 0x10u, 0.5f);
    }
    ctx.gpr[3] = result;
    ctx.gpr[2] = result;
}
// Classifies the object at a0 + 4 by 0x088D63D4 (state in v1 after it). State 1 answers `0x088D5D88 == 0`, state 0 answers
// `0x088D5D98 == 0`, state 2 answers 1, any other state 0.
// Stores a 64-bit value at a0 + 0xA8 (low word) and + 0xAC (high word): the pair 0x088D9C70 returns (v0 low, v1 high), plus
// `rate * 1000` (rate = a2, or the words at a0 + 0xA0 / + 0xA4 when a3 is negative; a3 is the signed extra word). Carry from the low sum.
// Answers 1 or 0 for the object at [a0]: 1 when its word +0x534 is 1; 0 when +0x548 is -1; 1 when +0x548 differs from +0x54C;
// 0 when +0x550 is below 2 (signed); otherwise 0x08B08A58(+0xA8 word) when nonzero gives 1, else the byte at +0x524.
// Calls the virtual at +0x80 of the object at [a0 + 0x538] with ([a1 + 4]), then of the same object (re-read) with ([a1 + 8]). When
// the word at a1 + 0x10 is set, it tail-calls the virtual of the object with (object, [a1 + 0xC]) instead of returning.
// Ring-buffer step on the word at a0 + 0x540 (index, 0..31 with a signed remainder for the sign-adjusted step): a1 & 0xFF
// selects between the two checks against the word at +0x53C (a1 != 0: the offset from it must be below 17). When the step is
// accepted, the new index is stored at +0x540 and the answer is the word at +0x544 + index * 32; otherwise 0. v1 keeps the
// sign flag or the +0x544 word, as the asm leaves it.
// Calls 0x08B344E0(self + 4, a1), then copies 18 records of 0x10 bytes from a1 to self + 0x160 (a word-by-word copy that keeps the
// last loads in v1 / a1 for the tail), sets the byte at self + 0x280 to 1 and tail-calls 0x08B3457C(self + 4, ...).
// Dot product of the vector at a2 with the one at a0 (xyz). When it is 0, the answer is 0 (f0 = 0). Otherwise the answer is 1 and
// the word at a3 gets -(a1 . a0 + the float at a0 + 0xC) / dot.
// Writes four floats to a0: x = (a1.x * a1.w * b[0x110] - a1.z * b[0x114]) / (2 b[0x130]), y = (a1.y * a1.w * b[0x118] - a1.z *
// b[0x11C]) / (2 b[0x130]) (b = a2), then 1.0 at +0xC and a1.z at +8. The reads of a1 come after the earlier stores, as in the asm.
// Calls 0x088FAC2C(word a0 + 4, frame) and, when it answers nonzero, 0x08BBBE68(a1, frame + 0x1C); then the two floats at a1 + 0x10 and
// + 0x14 become 0.5, the word at + 0x18 becomes 0, and the answer is -1 when the frame's word at +0x34 is negative, else the word
// at +0x30 (both preset to 0 and -1). Without the first success the answer is -1 and nothing is stored.
// The entry at a0 + 4 * a1 holds a handle at +8. Answers 1 when 0x089277BC(handle) is 0 and the object 0x08918040(a0, 0) gives has
// a zero word at +0x9C; otherwise 0 when 0x089277BC(handle) is nonzero, else 1 when 0x0891FF94(handle) is nonzero, else 0.
void func_08918068(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; { GuestFrame frame(ctx, 0x10u); G[5] = (G[5] << 2) + G[4]; G[16] = G[4]; G[17] = word(rt, G[5] + 8u); G[4] = G[17]; call_here(rt, ctx, 0x089277BCu); G[4] = G[16]; G[5] = 0u; bool done = false; if (G[2] == 0u) { call_here(rt, ctx, 0x08918040u); G[3] = word(rt, G[2] + 0x9Cu); G[2] = 1u; if (G[3] == 0u) done = true; } if (!done) { G[4] = G[17]; call_here(rt, ctx, 0x089277BCu); G[4] = G[17]; if (G[2] != 0u) G[2] = 0u; else { call_here(rt, ctx, 0x0891FF94u); G[2] = G[2] != 0u ? 1u : 0u; } } } G[16] = s0; G[17] = s1; }
// Stores the vtable 0x08CC5DC8 at a0, then for the 13 words at a0 + 0x250 + 4 i: a nonzero object is destroyed through its
// vtable slot +4 (called with the object) and its word cleared. Tail-calls 0x08925FF8(a0).
void func_0891FDE8(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; const std::uint32_t s2 = G[18]; const std::uint32_t s3 = G[19]; { GuestFrame frame(ctx, 0x20u); G[2] = 0x08CC5DC8u; G[19] = G[4]; G[18] = 0xDu; G[17] = 0u; G[16] = G[4]; put(rt, G[4], G[2]); do { G[2] = word(rt, G[16] + 0x250u); G[17] += 1u; G[4] = G[2]; if (G[2] != 0u) { G[2] = word(rt, G[2]); G[3] = word(rt, G[2] + 4u); call_here(rt, ctx, G[3]); put(rt, G[16] + 0x250u, 0u); } G[16] += 4u; } while (G[17] != G[18]); G[4] = G[19]; } G[16] = s0; G[17] = s1; G[18] = s2; G[19] = s3; jump(ctx, 0x08925FF8u); }
// Answers 1 only when a2 is not negative, 0x088DC90C(a1, a2) is 1, the object 0x088DCD90(a1, a2) gives is not null and its virtual
// +0x7C returns nonzero; otherwise 0. v0 and v1 both carry the answer.
void func_089261BC(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 first = ctx.gpr[5];
    const u32 second = ctx.gpr[6];
    u32 answer = 0u;
    {
        GuestFrame frame(ctx, 0x10u);
        if (static_cast<s32>(second) >= 0) {
            ctx.gpr[4] = first;
            ctx.gpr[5] = second;
            call_here(rt, ctx, 0x088DC90Cu);
            if (ctx.gpr[2] == 1u) {
                ctx.gpr[4] = first;
                ctx.gpr[5] = second;
                call_here(rt, ctx, 0x088DCD90u);
                const u32 object = ctx.gpr[2];
                if (object != 0u) {
                    ctx.gpr[4] = object;
                    const u32 slot = word(rt, word(rt, object) + 0x7Cu);
                    answer = call_indirect(rt, ctx, slot, {object}) != 0u ? 1u : 0u;
                }
            }
        }
    }
    ctx.gpr[2] = answer;
    ctx.gpr[3] = answer;
}
// Two ring slots (a0 * 4 + 0x08CF297C and + 0x08CF296C): a nonzero object in each gets its virtual +4 called on it and the slot
// cleared. The answer in v0 is the last slot's word (0, or the last call's result).
void func_08930888(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 offset = ctx.gpr[4] << 2;
    auto release_slot = [&](u32 base) {
        const u32 slot = offset + base;
        const u32 object = word(rt, slot);
        ctx.gpr[2] = object;
        if (object != 0u) {
            ctx.gpr[4] = object;
            call_indirect(rt, ctx, word(rt, word(rt, object) + 4u), {object});
            put(rt, slot, 0u);
        }
    };
    GuestFrame frame(ctx, 0x10u);
    release_slot(0x08CF297Cu);
    release_slot(0x08CF296Cu);
}
// Calls 0x089363FC(a0), then 0x089368DC(that, a1, [a0 + 0x68], [a0 + 0x6C]). When it answers nonzero, 0x089363FC(a0) again, then
// 0x08936584(that, a1, [a0 + 0x68], [a0 + 0x6C], frame) and the byte the frame gets at +0x25 is stored at a0 + 0x155. Answers 1 in that
// case, 0 otherwise.
void func_08934120(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    const u32 word_68 = word(rt, self + 0x68u);
    const u32 word_6c = word(rt, self + 0x6Cu);
    GuestFrame frame(ctx, 0x40u);
    call_here(rt, ctx, 0x089363FCu);
    const u32 first = ctx.gpr[2];
    ctx.gpr[4] = first;
    ctx.gpr[6] = word_68;
    ctx.gpr[7] = word_6c;
    call_here(rt, ctx, 0x089368DCu);
    u32 answer = 0u;
    if (ctx.gpr[2] != 0u) {
        ctx.gpr[4] = first;
        call_here(rt, ctx, 0x089363FCu);
        ctx.gpr[4] = ctx.gpr[2];
        ctx.gpr[6] = word_68;
        ctx.gpr[7] = word_6c;
        ctx.gpr[8] = frame.at(0u);
        call_here(rt, ctx, 0x08936584u);
        store8(self + 0x155u, load8(frame.at(0x25u)));
        answer = 1u;
    }
    ctx.gpr[2] = answer;
    ctx.gpr[3] = answer;
}
// Counts with 0x0893273C(a0, a1) (its answer n); for i = 0 .. n-1 calls 0x08935D44(a0, i, frame) and answers i at the first one whose
// frame word +0x10 has a bit of a1 set. Otherwise -1.
void func_08935EC4(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    const u32 mask = ctx.gpr[5];
    GuestFrame frame(ctx, 0x40u);
    call_here(rt, ctx, 0x0893273Cu);
    const s32 count = static_cast<s32>(ctx.gpr[2]);
    s32 answer = -1;
    for (s32 index = 0; index < count; ++index) {
        ctx.gpr[4] = self;
        ctx.gpr[5] = static_cast<u32>(index);
        ctx.gpr[6] = frame.at(0u);
        call_here(rt, ctx, 0x08935D44u);
        ctx.gpr[3] = mask & word(rt, frame.at(0x10u));
        if (ctx.gpr[3] != 0u) {
            answer = index;
            break;
        }
    }
    ctx.gpr[2] = static_cast<u32>(answer);
}
// Calls 0x08B10204(frame, a1, 1) with a fresh 0x30-byte frame area, copies its 0x30 bytes to a0 (4 words per step), then copies
// the words at frame +0x30 / +0x34 / +0x38 to a0 + 0x30 / + 0x34 / + 0x38. Answers a0.
void func_08938DC8(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    GuestFrame frame(ctx, 0x50u);
    ctx.gpr[4] = frame.at(0u);
    ctx.gpr[6] = 1u;
    call_here(rt, ctx, 0x08B10204u);
    u32 from = frame.at(0u);
    u32 to = self;
    do {
        const u32 w0 = word(rt, from);
        const u32 w1 = word(rt, from + 4u);
        const u32 w2 = word(rt, from + 8u);
        const u32 w3 = word(rt, from + 0xCu);
        put(rt, to, w0);
        put(rt, to + 4u, w1);
        put(rt, to + 8u, w2);
        put(rt, to + 0xCu, w3);
        from += 0x10u;
        to += 0x10u;
    } while (from != frame.at(0x30u));
    const u32 last_v1 = word(rt, from);
    const u32 last_a0 = word(rt, from + 4u);
    const u32 last_v0 = word(rt, from + 8u);
    put(rt, to + 8u, last_v0);
    put(rt, to, last_v1);
    put(rt, to + 4u, last_a0);
    ctx.gpr[2] = self;
    ctx.gpr[3] = last_v1;
}
// Reads the signed byte at a1 + 4 as a kind and maps it to a mode (2 -> 2; 0 -> 0; 3 -> 3; 4 -> 4; other -> 1), calls
// 0x089525D4(a0, mode), then stores the byte at a1 + 0xD into the byte at [a0 + 8] + 0xB. Answers that byte.
void func_0894052C(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    const u32 arg = ctx.gpr[5];
    GuestFrame frame(ctx, 0x10u);
    const s32 kind = static_cast<std::int8_t>(load8(arg + 4u));
    u32 mode = 1u;
    if (kind == 2) {
        mode = 2u;
    } else if (kind < 3) {
        mode = kind == 0 ? 0u : 1u;
    } else if (kind == 3) {
        mode = 3u;
    } else if (kind == 4) {
        mode = 4u;
    }
    const u32 target = word(rt, self + 8u);
    ctx.gpr[4] = self;
    ctx.gpr[5] = mode;
    call_here(rt, ctx, 0x089525D4u);
    const u32 value = load8(arg + 0xDu);
    ctx.gpr[2] = value;
    store8(target + 0xBu, value);
}
// Float answer: the 0x08949D40(a0) float scales the byte record at [a0 + 8] + 0x5F8 (clamped to 1 when 0x0895BBB4(table) is nonzero)
// indexed into the table at [a0 + 0xC] + 0x270 (word +0x58 of entry n), and the product is clamped to 0 when not positive.
void func_0894A0DC(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    GuestFrame frame(ctx, 0x20u);
    const u32 table = word(rt, self + 0xCu) + 0x270u;
    ctx.gpr[4] = self;
    call_here(rt, ctx, 0x08949D40u);
    const float scale = ctx.fpr[0];
    const u32 record = word(rt, self + 8u);
    u32 index = load8(record + 0x5F8u);
    ctx.gpr[4] = table;
    call_here(rt, ctx, 0x0895BBB4u);
    if (ctx.gpr[2] != 0u && index > 1u) index = 1u;
    const u32 address = table + (index << 2);
    float value = scale * float_at(rt, address + 0x58u);
    if (value <= 0.0f) value = 0.0f;
    ctx.gpr[2] = address;
    ctx.fpr[0] = value;
    ctx.fpr[1] = 0.0f;
}
// Calls the virtual +0x19C (with the object itself) of every object on the list at [a0 + 0x84] (linked through +0x54). Then the virtual
// +0x1A4 of a0 answers: nonzero stores the word at +0x88 into +0x9C, zero stores the word at +0x84; the answer is the stored word.
void func_08991E44(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; const std::uint32_t s2 = G[18]; { GuestFrame frame(ctx, 0x10u); G[18] = G[4] + 0x78u; G[16] = word(rt, G[18] + 0xCu); G[17] = G[4]; while (G[16] != 0u) { G[2] = word(rt, G[16]); G[3] = word(rt, G[2] + 0x19Cu); G[4] = G[16]; call_here(rt, ctx, G[3]); G[2] = word(rt, G[16] + 0x54u); G[16] = G[2]; } G[3] = word(rt, G[17]); G[2] = word(rt, G[3] + 0x1A4u); G[4] = G[17]; call_here(rt, ctx, G[2]); if (G[2] != 0u) G[2] = word(rt, G[18] + 0x10u); else G[2] = word(rt, G[18] + 0xCu); put(rt, G[17] + 0x9Cu, G[2]); } G[16] = s0; G[17] = s1; G[18] = s2; }
// The word at a2 + 0x28 is the second argument of 0x0899D3D8(a0, it). When that answers 0, 0x0899D48C(a0, it) is asked; a nonzero answer
// from either calls 0x0899D108(a0) with the float at a0 + 0x120 (f12). Then tail-calls 0x0896EFAC(a0, a1, a2).
void func_0899D540(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    const u32 arg1 = ctx.gpr[5];
    const u32 arg2 = ctx.gpr[6];
    {
        GuestFrame frame(ctx, 0x20u);
        const u32 item = word(rt, arg2 + 0x28u);
        ctx.gpr[4] = self;
        ctx.gpr[5] = item;
        call_here(rt, ctx, 0x0899D3D8u);
        bool draw = ctx.gpr[2] != 0u;
        if (!draw) {
            ctx.gpr[4] = self;
            ctx.gpr[5] = item;
            call_here(rt, ctx, 0x0899D48Cu);
            draw = ctx.gpr[2] != 0u;
        }
        if (draw) {
            ctx.gpr[4] = self;
            ctx.gpr[5] = item;
            const GuestResult result = call_guest(rt, ctx, 0x0899D108u, {self}, {float_at(rt, self + 0x120u)});
            ctx.gpr[2] = result.v0;
            ctx.gpr[3] = result.v1;
            ctx.fpr[0] = result.f0;
        }
    }
    tail_call(ctx, 0x0896EFACu, {self, arg1, arg2});
}
void func_089AC020(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 key = ctx.gpr[5];
    const u32 count = ctx.gpr[6];
    const u32 extra = ctx.gpr[7];
    GuestFrame frame(ctx, 0x20u);
    ctx.gpr[2] = 1u;
    ctx.gpr[4] = frame.at(0u);
    if (count != 1u) return;
    ctx.gpr[5] = key;
    call_here(rt, ctx, 0x089AB370u);
    ctx.gpr[4] = frame.at(4u);
    ctx.gpr[5] = extra;
    call_here(rt, ctx, 0x089A6B34u);
    const u32 object = word(rt, frame.at(0u));
    ctx.gpr[4] = 0x08CA50C4u;
    if (object == 0u) call_here(rt, ctx, 0x08A5BB7Cu);
    ctx.gpr[4] = object;
    ctx.gpr[5] = frame.at(4u);
    call_here(rt, ctx, 0x089ABDCCu);
    ctx.gpr[4] = frame.at(4u);
    call_here(rt, ctx, 0x08A5B9ECu);
    ctx.gpr[4] = frame.at(0u);
    call_here(rt, ctx, 0x08A5B9ECu);
}
// `count == 1`: 0x089AB370(frame +0, key) and 0x089A6B34(frame +4, extra) fill two scratch slots; the object at frame +0
// (0x08A5BB7C reports a null one) goes to 0x089ABDCC(object, frame +4); both slots are released with 0x08A5B9EC. a0 unused.
// Calls 0x089AB800(self, a1, ...), then 0x089B14F0, 0x089B1874 and 0x089AFA10 on self with its +0x30 and +0x18 blocks
// (the third with 0 and a1 as the last word), and tail-calls 0x089AB8A8(self).
void func_089B22A4(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; const std::uint32_t s2 = G[18]; const std::uint32_t s3 = G[19]; { GuestFrame frame(ctx, 0x20u); G[19] = G[4] + 0x18u; G[17] = G[4] + 0x30u; G[16] = G[4]; G[18] = G[5]; call_here(rt, ctx, 0x089AB800u); G[6] = G[19]; G[4] = G[16]; G[5] = G[17]; call_here(rt, ctx, 0x089B14F0u); G[4] = G[16]; G[5] = G[17]; G[7] = G[18]; G[6] = 0u; call_here(rt, ctx, 0x089B1874u); G[4] = G[16]; G[5] = G[17]; G[6] = G[19]; call_here(rt, ctx, 0x089AFA10u); G[4] = G[16]; } G[16] = s0; G[17] = s1; G[18] = s2; G[19] = s3; jump(ctx, 0x089AB8A8u); }
// `count > 0`: 0x08A94DA0(frame +4, extra) and 0x089BEE4C(frame +0, key) fill two scratch slots; the object at frame +0
// (0x08A5BB7C reports a null one) goes to 0x089BF818(object, frame +4); both slots are released with 0x08A5B9EC.
void func_089BF86C(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 key = ctx.gpr[5];
    const u32 count = ctx.gpr[6];
    const u32 extra = ctx.gpr[7];
    GuestFrame frame(ctx, 0x20u);
    ctx.gpr[4] = frame.at(4u);
    ctx.gpr[5] = extra;
    if (static_cast<s32>(count) <= 0) return;
    call_here(rt, ctx, 0x08A94DA0u);
    ctx.gpr[4] = frame.at(0u);
    ctx.gpr[5] = key;
    call_here(rt, ctx, 0x089BEE4Cu);
    const u32 object = word(rt, frame.at(0u));
    ctx.gpr[4] = 0x08CA5EB4u;
    if (object == 0u) call_here(rt, ctx, 0x08A5BB7Cu);
    ctx.gpr[4] = object;
    ctx.gpr[5] = frame.at(4u);
    call_here(rt, ctx, 0x089BF818u);
    ctx.gpr[4] = frame.at(0u);
    call_here(rt, ctx, 0x08A5B9ECu);
    ctx.gpr[4] = frame.at(4u);
    call_here(rt, ctx, 0x08A5B9ECu);
}
// Forwards to a virtual of a2 when a2 is not null and 0x089660E8(a2, a1) answers 0: tail-jumps to the vtable slot +0x1EC
// with (a2, a1, a0). Otherwise v0 = 0.
void func_089C36D4(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    const u32 source = ctx.gpr[5];
    const u32 object = ctx.gpr[6];
    u32 target = 0u;
    bool forward = false;
    {
        GuestFrame frame(ctx, 0x10u);
        if (object != 0u) {
            ctx.gpr[4] = object;
            call_here(rt, ctx, 0x089660E8u);
            if (ctx.gpr[2] == 0u) {
                const u32 vtable = word(rt, object);
                ctx.gpr[3] = vtable;
                target = word(rt, vtable + 0x1ECu);
                forward = true;
            }
        }
        if (!forward) ctx.gpr[2] = 0u;
    }
    if (forward) {
        ctx.gpr[2] = target;
        ctx.gpr[25] = target;
        tail_call(ctx, target, {object, source, self});
    }
}
// func_089C36D4 with other constants:
void func_089D503C(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    const u32 source = ctx.gpr[5];
    const u32 object = ctx.gpr[6];
    u32 target = 0u;
    bool forward = false;
    {
        GuestFrame frame(ctx, 0x10u);
        if (object != 0u) {
            ctx.gpr[4] = object;
            call_here(rt, ctx, 0x089660E8u);
            if (ctx.gpr[2] == 0u) {
                const u32 vtable = word(rt, object);
                ctx.gpr[3] = vtable;
                target = word(rt, vtable + 0x1D8u);
                forward = true;
            }
        }
        if (!forward) ctx.gpr[2] = 0u;
    }
    if (forward) {
        ctx.gpr[2] = target;
        ctx.gpr[25] = target;
        tail_call(ctx, target, {object, source, self});
    }
}
void func_089D549C(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    const u32 source = ctx.gpr[5];
    const u32 object = ctx.gpr[6];
    u32 target = 0u;
    bool forward = false;
    {
        GuestFrame frame(ctx, 0x10u);
        if (object != 0u) {
            ctx.gpr[4] = object;
            call_here(rt, ctx, 0x089660E8u);
            if (ctx.gpr[2] == 0u) {
                const u32 vtable = word(rt, object);
                ctx.gpr[3] = vtable;
                target = word(rt, vtable + 0x1D4u);
                forward = true;
            }
        }
        if (!forward) ctx.gpr[2] = 0u;
    }
    if (forward) {
        ctx.gpr[2] = target;
        ctx.gpr[25] = target;
        tail_call(ctx, target, {object, source, self});
    }
}
void func_08A0C0A4(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    const u32 source = ctx.gpr[5];
    const u32 object = ctx.gpr[6];
    u32 target = 0u;
    bool forward = false;
    {
        GuestFrame frame(ctx, 0x10u);
        if (object != 0u) {
            ctx.gpr[4] = object;
            call_here(rt, ctx, 0x089660E8u);
            if (ctx.gpr[2] == 0u) {
                const u32 vtable = word(rt, object);
                ctx.gpr[3] = vtable;
                target = word(rt, vtable + 0x1E0u);
                forward = true;
            }
        }
        if (!forward) ctx.gpr[2] = 0u;
    }
    if (forward) {
        ctx.gpr[2] = target;
        ctx.gpr[25] = target;
        tail_call(ctx, target, {object, source, self});
    }
}
void func_08A0C500(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    const u32 source = ctx.gpr[5];
    const u32 object = ctx.gpr[6];
    u32 target = 0u;
    bool forward = false;
    {
        GuestFrame frame(ctx, 0x10u);
        if (object != 0u) {
            ctx.gpr[4] = object;
            call_here(rt, ctx, 0x089660E8u);
            if (ctx.gpr[2] == 0u) {
                const u32 vtable = word(rt, object);
                ctx.gpr[3] = vtable;
                target = word(rt, vtable + 0x1DCu);
                forward = true;
            }
        }
        if (!forward) ctx.gpr[2] = 0u;
    }
    if (forward) {
        ctx.gpr[2] = target;
        ctx.gpr[25] = target;
        tail_call(ctx, target, {object, source, self});
    }
}
// 0x089C39D4(frame +4) first. The object there (0x08A5BB7C with 0x08CA62A0 when null) has its float at +0x28 passed to
// 0x08A87EEC(frame +0); frame +0 is stored into self with 0x08A5BAD8 unless it is self; both slots are released with 0x08A5B9EC.
void func_089C3A14(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; const std::uint32_t s2 = G[18]; { GuestFrame frame(ctx, 0x20u); G[18] = frame.at(4u); G[17] = G[4]; G[4] = G[18]; call_here(rt, ctx, 0x089C39D4u); G[4] = 0x08CA62A0u; G[16] = word(rt, frame.at(4u)); if (G[16] == 0u) call_here(rt, ctx, 0x08A5BB7Cu); ctx.fpr[12] = float_at(rt, G[16] + 0x28u); G[4] = frame.at(0u); call_here(rt, ctx, 0x08A87EECu); G[4] = G[17]; if (G[17] != frame.at(0u)) { G[5] = word(rt, frame.at(0u)); call_here(rt, ctx, 0x08A5BAD8u); } G[4] = frame.at(0u); call_here(rt, ctx, 0x08A5B9ECu); G[4] = G[18]; call_here(rt, ctx, 0x08A5B9ECu); } G[16] = s0; G[17] = s1; G[18] = s2; }
// Destructor body: vtable 0x08CBCDE0 at self and 0x08CBCFCC at +0x38. When the buffer at +0x78 is not the shared empty body
// (buffer - 0xC == 0x08D74FD0), 0x08B60804(buffer - 4, -1) drops a reference and 0x08B8542C releases the body once none is
// left. Then 0x08A101F8(self) runs the base.
void func_089D8CB0(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    GuestFrame frame(ctx, 0x20u);
    ctx.gpr[5] = 0xFFFFFFFFu;
    const u32 buffer = word(rt, self + 0x78u);
    put(rt, self, 0x08CBCDE0u);
    put(rt, self + 0x38u, 0x08CBCFCCu);
    const u32 body = buffer - 0xCu;
    if (body != 0x08D74FD0u) {
        ctx.gpr[4] = buffer - 4u;
        call_here(rt, ctx, 0x08B60804u);
        const s32 references = static_cast<s32>(ctx.gpr[2]);
        ctx.gpr[4] = body;
        ctx.gpr[5] = frame.at(0u);
        if (references <= 0) call_here(rt, ctx, 0x08B8542Cu);
    }
    ctx.gpr[4] = self;
    call_here(rt, ctx, 0x08A101F8u);
}
// 0x08B344E0(0x08CF575C) first and 0x08B3457C(0x08CF575C) last. For index a1 >= 0 below the count 0x089E6B00(self),
// 0x089E5A1C(self, index) gives a record whose signed halfword at +0x20 is the result; otherwise the result is 0.
void func_089E716C(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    const u32 index = ctx.gpr[5];
    GuestFrame frame(ctx, 0x10u);
    ctx.gpr[4] = 0x08CF575Cu;
    call_here(rt, ctx, 0x08B344E0u);
    u32 result = 0u;
    if (static_cast<s32>(index) >= 0) {
        ctx.gpr[4] = self;
        call_here(rt, ctx, 0x089E6B00u);
        if (static_cast<s32>(index) < static_cast<s32>(ctx.gpr[2])) {
            ctx.gpr[4] = self;
            ctx.gpr[5] = index;
            call_here(rt, ctx, 0x089E5A1Cu);
            result = sext(load16(ctx.gpr[2] + 0x20u), 16u);
        }
    }
    ctx.gpr[4] = 0x08CF575Cu;
    ctx.gpr[5] = index;
    call_here(rt, ctx, 0x08B3457Cu);
    ctx.gpr[2] = result;
}
// Sets the vtable 0x08CBA5F8 at self, then 0x08B856B0(word(self+0x20), word(self+0x24), frame +0). Then the bytes between
// self+0x20 and self+0x28 (rounded down to words) go to 0x08A5BC54(begin, bytes, 4) when begin is not null; self+0x1C is
// released with 0x08A5B9EC and 0x089FDE00(self) answers v0.
void func_089F10A0(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    put(rt, self, 0x08CBA5F8u);
    GuestFrame frame(ctx, 0x20u);
    ctx.gpr[4] = word(rt, self + 0x20u);
    ctx.gpr[5] = word(rt, self + 0x24u);
    ctx.gpr[6] = frame.at(0u);
    call_here(rt, ctx, 0x08B856B0u);
    const u32 begin = word(rt, self + 0x20u);
    const u32 bytes = sra(word(rt, self + 0x28u) - begin, 2u) << 2u;
    ctx.gpr[4] = begin;
    ctx.gpr[5] = bytes;
    ctx.gpr[6] = 4u;
    if (begin != 0u) call_here(rt, ctx, 0x08A5BC54u);
    ctx.gpr[4] = self + 0x1Cu;
    call_here(rt, ctx, 0x08A5B9ECu);
    ctx.gpr[4] = self;
    call_here(rt, ctx, 0x089FDE00u);
}
// A 0x2C-byte block from 0x08A5BC20(0x2C, 4) is filled by 0x089F12C4(block, a1, a2, a3); the block is then stored at
// frame +0 and 0x089FDAB0(self, frame +0) answers v0.
void func_089F13E8(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; const std::uint32_t s2 = G[18]; const std::uint32_t s3 = G[19]; const std::uint32_t s4 = G[20]; { GuestFrame frame(ctx, 0x30u); G[20] = G[4]; G[4] = 0x2Cu; G[17] = G[5]; G[5] = 4u; G[19] = G[7]; G[18] = G[6]; call_here(rt, ctx, 0x08A5BC20u); G[4] = G[2]; G[5] = G[17]; G[6] = G[18]; G[7] = G[19]; G[16] = G[2]; call_here(rt, ctx, 0x089F12C4u); G[4] = G[20]; G[5] = frame.at(0u); put(rt, frame.at(0u), G[16]); call_here(rt, ctx, 0x089FDAB0u); } G[16] = s0; G[17] = s1; G[18] = s2; G[19] = s3; G[20] = s4; }
// One-time registration of the record at 0x08CF5B2C, guarded by the flag byte at 0x08CF5B10: while it is 0, 0x08B6441C(flag block)
// must answer nonzero; then the record gets the vtable 0x08CF5B30 and zeroed words, 0x08B64494(flag block) runs and
// 0x08B77B1C(0x089F9E44) is registered. v0 = the record.
void func_089F9E54(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 block = 0x08CF5B10u;
    const u32 record = 0x08CF5B2Cu;
    GuestFrame frame(ctx, 0x10u);
    if (load8(block) == 0u) {
        ctx.gpr[4] = block;
        call_here(rt, ctx, 0x08B6441Cu);
        if (ctx.gpr[2] != 0u) {
            put(rt, record + 0x10u, 0x08CF5B30u);
            put(rt, record + 0x14u, 0u);
            put(rt, record + 4u, 0u);
            put(rt, record + 8u, 0u);
            put(rt, record + 0xCu, 0x08CF5B30u);
            ctx.gpr[4] = block;
            call_here(rt, ctx, 0x08B64494u);
            ctx.gpr[4] = 0x089F9E44u;
            call_here(rt, ctx, 0x08B77B1Cu);
        }
    }
    ctx.gpr[2] = record;
}
// Destructor tail: vtable 0x08CB9110 at self and 0x08CB92DC at +0x38. The owner at +0x74 (when not null) goes to 0x08A5B930;
// the members at +0x70, +0x6C, +0x68 and +0x64 are released with 0x08A5B9EC; then 0x089BBAC8(self) runs and a tail call
// 0x08A5BC54(self, 0x78, 4) frees the block.
void func_08A102D8(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; { GuestFrame frame(ctx, 0x10u); G[3] = 0x08CB9110u; G[5] = 0x08CB92DCu; G[16] = G[4]; G[2] = word(rt, G[4] + 0x74u); put(rt, G[16], G[3]); G[4] = G[2]; put(rt, G[16] + 0x38u, G[5]); if (G[2] != 0u) call_here(rt, ctx, 0x08A5B930u); G[4] = G[16] + 0x70u; call_here(rt, ctx, 0x08A5B9ECu); G[4] = G[16] + 0x6Cu; call_here(rt, ctx, 0x08A5B9ECu); G[4] = G[16] + 0x68u; call_here(rt, ctx, 0x08A5B9ECu); G[4] = G[16] + 0x64u; call_here(rt, ctx, 0x08A5B9ECu); G[4] = G[16]; call_here(rt, ctx, 0x089BBAC8u); G[4] = G[16]; G[5] = 0x78u; G[6] = 4u; } G[16] = s0; jump(ctx, 0x08A5BC54u); }
// 0x08B34888(self + 0x10) first and 0x08B34B24(self + 0x10) last. Stores a1 at +0xC unless a1 is 2 and a flag byte (+0x40 or
// +0x41) is set; v0 = 0 when a flag stopped it, else 1.
void func_08A1369C(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; const std::uint32_t s2 = G[18]; const std::uint32_t s3 = G[19]; { GuestFrame frame(ctx, 0x20u); G[18] = G[4] + 0x10u; G[16] = G[4]; G[4] = G[18]; G[19] = 1u; G[17] = G[5]; call_here(rt, ctx, 0x08B34888u); G[2] = 2u; if (G[17] != G[2]) put(rt, G[16] + 0xCu, G[17]); else { G[2] = load8(G[16] + 0x40u); if (G[2] != 0u) G[19] = 0u; else { G[2] = load8(G[16] + 0x41u); if (G[2] != 0u) G[19] = 0u; else put(rt, G[16] + 0xCu, G[17]); } } G[4] = G[18]; call_here(rt, ctx, 0x08B34B24u); G[2] = G[19]; } G[16] = s0; G[17] = s1; G[18] = s2; G[19] = s3; }
void func_08A2F530(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    convert_virtual_into(rt, ctx, ctx.gpr[4], ctx.gpr[6], ctx.gpr[7], 0x08CAC378u, 0x08B0AB0Cu);
}
// 0x08A3A9D0(frame +0) first; the object there (0x08A5BB7C with 0x08CAD544 when null) has its float at +0x28 passed to
// 0x08A87EEC(frame +4); frame +4 is stored into self with 0x08A5BAD8 unless it is self; both slots are released with 0x08A5B9EC.
void func_08A3B160(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; const std::uint32_t s2 = G[18]; { GuestFrame frame(ctx, 0x20u); G[18] = G[4]; G[4] = frame.at(0u); G[17] = frame.at(4u); call_here(rt, ctx, 0x08A3A9D0u); G[4] = 0x08CAD544u; G[16] = word(rt, frame.at(0u)); if (G[16] == 0u) call_here(rt, ctx, 0x08A5BB7Cu); ctx.fpr[12] = float_at(rt, G[16] + 0x28u); G[4] = G[17]; call_here(rt, ctx, 0x08A87EECu); G[4] = G[18]; if (G[18] != G[17]) { G[5] = word(rt, frame.at(4u)); call_here(rt, ctx, 0x08A5BAD8u); } G[4] = G[17]; call_here(rt, ctx, 0x08A5B9ECu); G[4] = frame.at(0u); call_here(rt, ctx, 0x08A5B9ECu); } G[16] = s0; G[17] = s1; G[18] = s2; }
// 0x08A3F544(frame +4, a1) first. The object at frame +4 (0x08A5BB7C with 0x08CADA5C when null) gives its halfword at +0x16
// to 0x08A85B1C(frame +0, half); frame +0 is stored into self with 0x08A5BAD8 unless it is self; both slots are released.
void func_08A3F9D8(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; const std::uint32_t s2 = G[18]; { GuestFrame frame(ctx, 0x20u); G[18] = frame.at(4u); G[17] = G[4]; G[4] = G[18]; call_here(rt, ctx, 0x08A3F544u); G[4] = 0x08CADA5Cu; G[16] = word(rt, frame.at(4u)); if (G[16] == 0u) call_here(rt, ctx, 0x08A5BB7Cu); G[5] = load16(G[16] + 0x16u); G[4] = frame.at(0u); call_here(rt, ctx, 0x08A85B1Cu); G[4] = G[17]; if (G[17] != frame.at(0u)) { G[5] = word(rt, frame.at(0u)); call_here(rt, ctx, 0x08A5BAD8u); } G[4] = frame.at(0u); call_here(rt, ctx, 0x08A5B9ECu); G[4] = G[18]; call_here(rt, ctx, 0x08A5B9ECu); } G[16] = s0; G[17] = s1; G[18] = s2; }
// 0x08A3F5E4(frame +4, a1) first. The object at frame +4 (0x08A5BB7C with 0x08CADA70 when null) gives its byte at +0x18
// to 0x08A85B1C(frame +0, byte); frame +0 is stored into self with 0x08A5BAD8 unless it is self; both slots are released.
void func_08A3FA58(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; const std::uint32_t s2 = G[18]; { GuestFrame frame(ctx, 0x20u); G[18] = frame.at(4u); G[17] = G[4]; G[4] = G[18]; call_here(rt, ctx, 0x08A3F5E4u); G[4] = 0x08CADA70u; G[16] = word(rt, frame.at(4u)); if (G[16] == 0u) call_here(rt, ctx, 0x08A5BB7Cu); G[5] = load8(G[16] + 0x18u); G[4] = frame.at(0u); call_here(rt, ctx, 0x08A85B1Cu); G[4] = G[17]; if (G[17] != frame.at(0u)) { G[5] = word(rt, frame.at(0u)); call_here(rt, ctx, 0x08A5BAD8u); } G[4] = frame.at(0u); call_here(rt, ctx, 0x08A5B9ECu); G[4] = G[18]; call_here(rt, ctx, 0x08A5B9ECu); } G[16] = s0; G[17] = s1; G[18] = s2; }
// 0x08A3F76C(frame +4, a1) first. The object at frame +4 (0x08A5BB7C with 0x08CADA50 when null) gives 0x08A6D2D4(frame +0,
// object + 0x108); frame +0 is stored into self with 0x08A5BAD8 unless it is self; both slots are released with 0x08A5B9EC.
void func_08A3FC30(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; const std::uint32_t s2 = G[18]; { GuestFrame frame(ctx, 0x20u); G[18] = frame.at(4u); G[17] = G[4]; G[4] = G[18]; call_here(rt, ctx, 0x08A3F76Cu); G[4] = 0x08CADA50u; G[16] = word(rt, frame.at(4u)); if (G[16] == 0u) call_here(rt, ctx, 0x08A5BB7Cu); G[4] = frame.at(0u); G[5] = G[16] + 0x108u; call_here(rt, ctx, 0x08A6D2D4u); G[4] = G[17]; if (G[17] != frame.at(0u)) { G[5] = word(rt, frame.at(0u)); call_here(rt, ctx, 0x08A5BAD8u); } G[4] = frame.at(0u); call_here(rt, ctx, 0x08A5B9ECu); G[4] = G[18]; call_here(rt, ctx, 0x08A5B9ECu); } G[16] = s0; G[17] = s1; G[18] = s2; }
// Lower-bound search over the table at self+0xC (10-byte records, signed halfword key at +0; count = the byte at +7) for key a1:
// low = 0 and high = count - 1 (the search runs only when high > 0). v0 = the record at low when its key equals a1, else 0.
void func_08A4DC8C(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    const u32 key = ctx.gpr[5];
    const u32 table = word(rt, self + 0xCu);
    s32 low = 0;
    s32 high = static_cast<s32>(sext(load8(self + 7u), 8)) - 1;
    if (high > 0) {
        do {
            const u32 sum = static_cast<u32>(low) + static_cast<u32>(high);
            const s32 middle = static_cast<s32>(sra(sum + (sum >> 31u), 1u));
            const s32 record_key = static_cast<s32>(sext(load16(table + static_cast<u32>(middle) * 10u), 16));
            if (record_key < static_cast<s32>(key)) {
                low = middle + 1;
            } else {
                high = middle;
            }
        } while (low < high);
    }
    const u32 record = table + static_cast<u32>(low) * 10u;
    const u32 difference = sext(load16(record), 16u) ^ key;
    ctx.gpr[2] = difference == 0u ? record : 0u;
    ctx.gpr[3] = difference;
    ctx.gpr[4] = table;
}
// Virtual call on the object whose pointer is in the fourth argument's slot (vtable +0x4C; 0x08CB00F8 when null) with the
// result added to self's word at +0x14: 0x08A5FA8C(frame +0, that sum). The scratch goes to a1 through 0x08A5BAD8 unless it is a1.
void func_08A5FCE8(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; const std::uint32_t s2 = G[18]; { GuestFrame frame(ctx, 0x20u); G[16] = word(rt, G[7]); G[17] = G[5]; G[18] = word(rt, G[4] + 0x14u); G[4] = 0x08CB00F8u; if (G[16] == 0u) call_here(rt, ctx, 0x08A5BB7Cu); G[3] = word(rt, G[16]); G[2] = word(rt, G[3] + 0x4Cu); G[4] = G[16]; call_here(rt, ctx, G[2]); G[5] = G[18] + G[2]; G[4] = frame.at(0u); call_here(rt, ctx, 0x08A5FA8Cu); G[4] = G[17]; if (G[17] != frame.at(0u)) { G[5] = word(rt, frame.at(0u)); call_here(rt, ctx, 0x08A5BAD8u); } G[4] = frame.at(0u); call_here(rt, ctx, 0x08A5B9ECu); } G[16] = s0; G[17] = s1; G[18] = s2; }
// As 0x08A5FCE8, with base - result: 0x08A5FA8C(frame +0, self's word at +0x14 minus the virtual's result).
void func_08A5FD68(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; const std::uint32_t s2 = G[18]; { GuestFrame frame(ctx, 0x20u); G[16] = word(rt, G[7]); G[17] = G[5]; G[18] = word(rt, G[4] + 0x14u); G[4] = 0x08CB00F8u; if (G[16] == 0u) call_here(rt, ctx, 0x08A5BB7Cu); G[3] = word(rt, G[16]); G[2] = word(rt, G[3] + 0x4Cu); G[4] = G[16]; call_here(rt, ctx, G[2]); G[5] = G[18] - G[2]; G[4] = frame.at(0u); call_here(rt, ctx, 0x08A5FA8Cu); G[4] = G[17]; if (G[17] != frame.at(0u)) { G[5] = word(rt, frame.at(0u)); call_here(rt, ctx, 0x08A5BAD8u); } G[4] = frame.at(0u); call_here(rt, ctx, 0x08A5B9ECu); } G[16] = s0; G[17] = s1; G[18] = s2; }
// As 0x08A5FCE8, with (result < self's word at +0x14) unsigned as the argument of 0x08A97A6C(frame +0, flag).
void func_08A601EC(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; const std::uint32_t s2 = G[18]; { GuestFrame frame(ctx, 0x20u); G[16] = word(rt, G[7]); G[17] = G[5]; G[18] = word(rt, G[4] + 0x14u); G[4] = 0x08CB00F8u; if (G[16] == 0u) call_here(rt, ctx, 0x08A5BB7Cu); G[3] = word(rt, G[16]); G[2] = word(rt, G[3] + 0x4Cu); G[4] = G[16]; call_here(rt, ctx, G[2]); G[5] = G[2] < G[18] ? 1u : 0u; G[4] = frame.at(0u); call_here(rt, ctx, 0x08A97A6Cu); G[4] = G[17]; if (G[17] != frame.at(0u)) { G[5] = word(rt, frame.at(0u)); call_here(rt, ctx, 0x08A5BAD8u); } G[4] = frame.at(0u); call_here(rt, ctx, 0x08A5B9ECu); } G[16] = s0; G[17] = s1; G[18] = s2; }
// Object at *a3 (null: 0x08A5BB7C reports it): `value` = its vtable +0x4C method on it. The field at a0+0x14
// (word) and `value` give `out` = unsigned operand < result, which goes to
// 0x08A97A6C with the frame slot. Then out is released (0x08A5BAD8) when it is not the slot, and the slot with 0x08A5B9EC.
void func_08A602F0(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; const std::uint32_t s2 = G[18]; { GuestFrame frame(ctx, 0x20u); G[16] = word(rt, G[7]); G[17] = G[5]; G[18] = word(rt, G[4] + 0x14u); G[4] = 0x08CB00F8u; if (G[16] == 0u) call_here(rt, ctx, 0x08A5BB7Cu); G[3] = word(rt, G[16]); G[2] = word(rt, G[3] + 0x4Cu); G[4] = G[16]; call_here(rt, ctx, G[2]); G[5] = G[18] < G[2] ? 1u : 0u; G[4] = frame.at(0u); call_here(rt, ctx, 0x08A97A6Cu); G[4] = G[17]; if (G[17] != frame.at(0u)) { G[5] = word(rt, frame.at(0u)); call_here(rt, ctx, 0x08A5BAD8u); } G[4] = frame.at(0u); call_here(rt, ctx, 0x08A5B9ECu); } G[16] = s0; G[17] = s1; G[18] = s2; }
// Object at *a3 (null: 0x08A5BB7C reports it): `value` = its vtable +0x4C method on it. The field at a0+0x14
// (word) and `value` give `out` = operand << result, which goes to
// 0x08A5FA8C with the frame slot. Then out is released (0x08A5BAD8) when it is not the slot, and the slot with 0x08A5B9EC.
void func_08A6079C(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; const std::uint32_t s2 = G[18]; { GuestFrame frame(ctx, 0x20u); G[16] = word(rt, G[7]); G[17] = G[5]; G[18] = word(rt, G[4] + 0x14u); G[4] = 0x08CB00F8u; if (G[16] == 0u) call_here(rt, ctx, 0x08A5BB7Cu); G[3] = word(rt, G[16]); G[2] = word(rt, G[3] + 0x4Cu); G[4] = G[16]; call_here(rt, ctx, G[2]); G[5] = G[18] << (G[2] & 31u); G[4] = frame.at(0u); call_here(rt, ctx, 0x08A5FA8Cu); G[4] = G[17]; if (G[17] != frame.at(0u)) { G[5] = word(rt, frame.at(0u)); call_here(rt, ctx, 0x08A5BAD8u); } G[4] = frame.at(0u); call_here(rt, ctx, 0x08A5B9ECu); } G[16] = s0; G[17] = s1; G[18] = s2; }
// Object at *a3 (null: 0x08A5BB7C reports it): `value` = its vtable +0x4C method on it. The field at a0+0x14
// (word) and `value` give `out` = operand >>> result, which goes to
// 0x08A5FA8C with the frame slot. Then out is released (0x08A5BAD8) when it is not the slot, and the slot with 0x08A5B9EC.
void func_08A6081C(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; const std::uint32_t s2 = G[18]; { GuestFrame frame(ctx, 0x20u); G[16] = word(rt, G[7]); G[17] = G[5]; G[18] = word(rt, G[4] + 0x14u); G[4] = 0x08CB00F8u; if (G[16] == 0u) call_here(rt, ctx, 0x08A5BB7Cu); G[3] = word(rt, G[16]); G[2] = word(rt, G[3] + 0x4Cu); G[4] = G[16]; call_here(rt, ctx, G[2]); G[5] = G[18] >> (G[2] & 31u); G[4] = frame.at(0u); call_here(rt, ctx, 0x08A5FA8Cu); G[4] = G[17]; if (G[17] != frame.at(0u)) { G[5] = word(rt, frame.at(0u)); call_here(rt, ctx, 0x08A5BAD8u); } G[4] = frame.at(0u); call_here(rt, ctx, 0x08A5B9ECu); } G[16] = s0; G[17] = s1; G[18] = s2; }
// Object at *a3 (null: 0x08A5BB7C reports it): `value` = its vtable +0x38 method on it. The field at a0+0x14
// (half) and `value` give `out` = operand + result, which goes to
// 0x08A85B1C with the frame slot. Then out is released (0x08A5BAD8) when it is not the slot, and the slot with 0x08A5B9EC.
void func_08A735A8(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; const std::uint32_t s2 = G[18]; { GuestFrame frame(ctx, 0x20u); G[16] = word(rt, G[7]); G[17] = G[5]; G[18] = sext(load16(G[4] + 0x14u), 16); G[4] = 0x08CB0BA8u; if (G[16] == 0u) call_here(rt, ctx, 0x08A5BB7Cu); G[3] = word(rt, G[16]); G[2] = word(rt, G[3] + 0x38u); G[4] = G[16]; call_here(rt, ctx, G[2]); G[5] = G[18] + G[2]; G[4] = frame.at(0u); call_here(rt, ctx, 0x08A85B1Cu); G[4] = G[17]; if (G[17] != frame.at(0u)) { G[5] = word(rt, frame.at(0u)); call_here(rt, ctx, 0x08A5BAD8u); } G[4] = frame.at(0u); call_here(rt, ctx, 0x08A5B9ECu); } G[16] = s0; G[17] = s1; G[18] = s2; }
// Object at a0 (message 0x08CFF060 first). When it is not null, its body (buffer = word(object + 4), body = buffer - 0xC;
// 0x08D74FD0 is the shared empty body) is dropped with 0x08B60804(buffer - 4, -1) unless it is empty, and a
// non-positive count releases it through 0x08B8542C. Then 0x08A69528(object, 0xC). v0 is 0x08D70000 for a null object.
void func_08A69CBC(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x20u);
    const u32 object = G[4];
    G[4] = 0x08CFF060u;
    G[5] = object;
    call_here(rt, ctx, 0x08AACD84u);
    const u32 empty = 0x08D74FD0u;
    G[2] = 0x08D70000u;
    if (object != 0u) {
        G[2] = empty;
        G[3] = word(rt, object + 4u);
        const u32 body = G[3] - 0xCu;
        G[4] = G[3] - 4u;
        G[5] = 0xFFFFFFFFu;
        if (body != empty) {
            call_here(rt, ctx, 0x08B60804u);
            G[4] = body;
            G[5] = frame.at(0u);
            if (static_cast<s32>(G[2]) <= 0) call_here(rt, ctx, 0x08B8542Cu);
        }
        G[4] = object;
        G[5] = 0xCu;
        call_here(rt, ctx, 0x08A69528u);
    }
}
// Object at a0 (its record at +0x1C goes to 0x08BEEF60 through a frame slot that starts as the empty body + 0xC). The
// slot's body (slot - 0xC, 0x08D74FD0 is the shared empty body) is dropped like 0x08A69CBC's (0x08B60804, then
// 0x08B8542C when the count is not positive). The object's word at +0x20 is then cleared.
void func_08A6AFBC(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x20u);
    const u32 empty = 0x08D74FD0u;
    const u32 self = G[4];
    put(rt, frame.at(4u), empty + 0xCu);
    G[4] = frame.at(4u);
    G[5] = self + 0x1Cu;
    call_here(rt, ctx, 0x08BEEF60u);
    G[5] = 0xFFFFFFFFu;
    G[2] = word(rt, frame.at(4u));
    const u32 body = G[2] - 0xCu;
    G[4] = G[2] - 4u;
    if (body != empty) {
        call_here(rt, ctx, 0x08B60804u);
        G[4] = body;
        G[5] = frame.at(0u);
        if (static_cast<s32>(G[2]) <= 0) call_here(rt, ctx, 0x08B8542Cu);
    }
    put(rt, self + 0x20u, 0u);
}
// Object at a0+0x14: when set, its virtual +0x11C method runs on it. Then 0x08A71E18(frame slot, 0x08CF6ED8) fills
// the frame slot, the object's own slot (a0+0x14) is released with 0x08A5BAD8 when it is not the frame slot, and the
// frame slot with 0x08A5B9EC. Last, 0x08C24A70 is called on a0+0x18 with its word as a1 and the word at +4 as a2.
void func_08A71214(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x20u);
    const u32 self = G[4];
    const u32 slot = self + 0x14u;
    const u32 object = word(rt, slot);
    G[4] = object;
    if (object != 0u) {
        G[3] = word(rt, word(rt, object) + 0x11Cu);
        call_here(rt, ctx, G[3]);
    }
    G[4] = frame.at(0u);
    G[5] = 0x08CF6ED8u;
    call_here(rt, ctx, 0x08A71E18u);
    G[4] = slot;
    if (slot != frame.at(0u)) {
        G[5] = word(rt, frame.at(0u));
        call_here(rt, ctx, 0x08A5BAD8u);
    }
    G[4] = frame.at(0u);
    call_here(rt, ctx, 0x08A5B9ECu);
    G[4] = self + 0x18u;
    G[5] = word(rt, self + 0x18u);
    G[6] = word(rt, G[4] + 4u);
    call_here(rt, ctx, 0x08C24A70u);
}
// Object at *a3 (null: 0x08A5BB7C reports it): `value` = its vtable +0x38 method on it. The field at a0+0x14
// (half) and `value` give `out` = operand - result, which goes to
// 0x08A85B1C with the frame slot. Then out is released (0x08A5BAD8) when it is not the slot, and the slot with 0x08A5B9EC.
void func_08A73628(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; const std::uint32_t s2 = G[18]; { GuestFrame frame(ctx, 0x20u); G[16] = word(rt, G[7]); G[17] = G[5]; G[18] = sext(load16(G[4] + 0x14u), 16); G[4] = 0x08CB0BA8u; if (G[16] == 0u) call_here(rt, ctx, 0x08A5BB7Cu); G[3] = word(rt, G[16]); G[2] = word(rt, G[3] + 0x38u); G[4] = G[16]; call_here(rt, ctx, G[2]); G[5] = G[18] - G[2]; G[4] = frame.at(0u); call_here(rt, ctx, 0x08A85B1Cu); G[4] = G[17]; if (G[17] != frame.at(0u)) { G[5] = word(rt, frame.at(0u)); call_here(rt, ctx, 0x08A5BAD8u); } G[4] = frame.at(0u); call_here(rt, ctx, 0x08A5B9ECu); } G[16] = s0; G[17] = s1; G[18] = s2; }
// Object at *a3 (null: 0x08A5BB7C reports it): `value` = its vtable +0x38 method on it. The field at a0+0x14
// (half) and `value` give `out` = result < operand (signed), which goes to
// 0x08A97A6C with the frame slot. Then out is released (0x08A5BAD8) when it is not the slot, and the slot with 0x08A5B9EC.
void func_08A73A4C(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; const std::uint32_t s2 = G[18]; { GuestFrame frame(ctx, 0x20u); G[16] = word(rt, G[7]); G[17] = G[5]; G[18] = sext(load16(G[4] + 0x14u), 16); G[4] = 0x08CB0BA8u; if (G[16] == 0u) call_here(rt, ctx, 0x08A5BB7Cu); G[3] = word(rt, G[16]); G[2] = word(rt, G[3] + 0x38u); G[4] = G[16]; call_here(rt, ctx, G[2]); G[5] = static_cast<std::int32_t>(G[2]) < static_cast<std::int32_t>(G[18]) ? 1u : 0u; G[4] = frame.at(0u); call_here(rt, ctx, 0x08A97A6Cu); G[4] = G[17]; if (G[17] != frame.at(0u)) { G[5] = word(rt, frame.at(0u)); call_here(rt, ctx, 0x08A5BAD8u); } G[4] = frame.at(0u); call_here(rt, ctx, 0x08A5B9ECu); } G[16] = s0; G[17] = s1; G[18] = s2; }
// Object at *a3 (null: 0x08A5BB7C reports it): `value` = its vtable +0x38 method on it. The field at a0+0x14
// (half) and `value` give `out` = operand < result (signed), which goes to
// 0x08A97A6C with the frame slot. Then out is released (0x08A5BAD8) when it is not the slot, and the slot with 0x08A5B9EC.
void func_08A73B50(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; const std::uint32_t s2 = G[18]; { GuestFrame frame(ctx, 0x20u); G[16] = word(rt, G[7]); G[17] = G[5]; G[18] = sext(load16(G[4] + 0x14u), 16); G[4] = 0x08CB0BA8u; if (G[16] == 0u) call_here(rt, ctx, 0x08A5BB7Cu); G[3] = word(rt, G[16]); G[2] = word(rt, G[3] + 0x38u); G[4] = G[16]; call_here(rt, ctx, G[2]); G[5] = static_cast<std::int32_t>(G[18]) < static_cast<std::int32_t>(G[2]) ? 1u : 0u; G[4] = frame.at(0u); call_here(rt, ctx, 0x08A97A6Cu); G[4] = G[17]; if (G[17] != frame.at(0u)) { G[5] = word(rt, frame.at(0u)); call_here(rt, ctx, 0x08A5BAD8u); } G[4] = frame.at(0u); call_here(rt, ctx, 0x08A5B9ECu); } G[16] = s0; G[17] = s1; G[18] = s2; }
// Object at *a3 (null: 0x08A5BB7C reports it): `value` = its vtable +0x4C method on it. The field at a0+0x14
// (half) and `value` give `out` = operand & result, which goes to
// 0x08A85B1C with the frame slot. Then out is released (0x08A5BAD8) when it is not the slot, and the slot with 0x08A5B9EC.
void func_08A73E84(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; const std::uint32_t s2 = G[18]; { GuestFrame frame(ctx, 0x20u); G[16] = word(rt, G[7]); G[17] = G[5]; G[18] = sext(load16(G[4] + 0x14u), 16); G[4] = 0x08CB0BA8u; if (G[16] == 0u) call_here(rt, ctx, 0x08A5BB7Cu); G[3] = word(rt, G[16]); G[2] = word(rt, G[3] + 0x4Cu); G[4] = G[16]; call_here(rt, ctx, G[2]); G[5] = G[18] & G[2]; G[4] = frame.at(0u); call_here(rt, ctx, 0x08A85B1Cu); G[4] = G[17]; if (G[17] != frame.at(0u)) { G[5] = word(rt, frame.at(0u)); call_here(rt, ctx, 0x08A5BAD8u); } G[4] = frame.at(0u); call_here(rt, ctx, 0x08A5B9ECu); } G[16] = s0; G[17] = s1; G[18] = s2; }
// Object at *a3 (null: 0x08A5BB7C reports it): `value` = its vtable +0x4C method on it. The field at a0+0x14
// (half) and `value` give `out` = operand | result, which goes to
// 0x08A85B1C with the frame slot. Then out is released (0x08A5BAD8) when it is not the slot, and the slot with 0x08A5B9EC.
void func_08A73F04(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; const std::uint32_t s2 = G[18]; { GuestFrame frame(ctx, 0x20u); G[16] = word(rt, G[7]); G[17] = G[5]; G[18] = sext(load16(G[4] + 0x14u), 16); G[4] = 0x08CB0BA8u; if (G[16] == 0u) call_here(rt, ctx, 0x08A5BB7Cu); G[3] = word(rt, G[16]); G[2] = word(rt, G[3] + 0x4Cu); G[4] = G[16]; call_here(rt, ctx, G[2]); G[5] = G[18] | G[2]; G[4] = frame.at(0u); call_here(rt, ctx, 0x08A85B1Cu); G[4] = G[17]; if (G[17] != frame.at(0u)) { G[5] = word(rt, frame.at(0u)); call_here(rt, ctx, 0x08A5BAD8u); } G[4] = frame.at(0u); call_here(rt, ctx, 0x08A5B9ECu); } G[16] = s0; G[17] = s1; G[18] = s2; }
// Object at *a3 (null: 0x08A5BB7C reports it): `value` = its vtable +0x4C method on it. The field at a0+0x14
// (half) and `value` give `out` = operand ^ result, which goes to
// 0x08A85B1C with the frame slot. Then out is released (0x08A5BAD8) when it is not the slot, and the slot with 0x08A5B9EC.
void func_08A73F84(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; const std::uint32_t s2 = G[18]; { GuestFrame frame(ctx, 0x20u); G[16] = word(rt, G[7]); G[17] = G[5]; G[18] = sext(load16(G[4] + 0x14u), 16); G[4] = 0x08CB0BA8u; if (G[16] == 0u) call_here(rt, ctx, 0x08A5BB7Cu); G[3] = word(rt, G[16]); G[2] = word(rt, G[3] + 0x4Cu); G[4] = G[16]; call_here(rt, ctx, G[2]); G[5] = G[18] ^ G[2]; G[4] = frame.at(0u); call_here(rt, ctx, 0x08A85B1Cu); G[4] = G[17]; if (G[17] != frame.at(0u)) { G[5] = word(rt, frame.at(0u)); call_here(rt, ctx, 0x08A5BAD8u); } G[4] = frame.at(0u); call_here(rt, ctx, 0x08A5B9ECu); } G[16] = s0; G[17] = s1; G[18] = s2; }
// Object at *a3 (null: 0x08A5BB7C reports it): `value` = its vtable +0x4C method on it. The field at a0+0x14
// (half) and `value` give `out` = operand << result, which goes to
// 0x08A85B1C with the frame slot. Then out is released (0x08A5BAD8) when it is not the slot, and the slot with 0x08A5B9EC.
void func_08A74004(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; const std::uint32_t s2 = G[18]; { GuestFrame frame(ctx, 0x20u); G[16] = word(rt, G[7]); G[17] = G[5]; G[18] = sext(load16(G[4] + 0x14u), 16); G[4] = 0x08CB0BA8u; if (G[16] == 0u) call_here(rt, ctx, 0x08A5BB7Cu); G[3] = word(rt, G[16]); G[2] = word(rt, G[3] + 0x4Cu); G[4] = G[16]; call_here(rt, ctx, G[2]); G[5] = G[18] << (G[2] & 31u); G[4] = frame.at(0u); call_here(rt, ctx, 0x08A85B1Cu); G[4] = G[17]; if (G[17] != frame.at(0u)) { G[5] = word(rt, frame.at(0u)); call_here(rt, ctx, 0x08A5BAD8u); } G[4] = frame.at(0u); call_here(rt, ctx, 0x08A5B9ECu); } G[16] = s0; G[17] = s1; G[18] = s2; }
// Object at *a3 (null: 0x08A5BB7C reports it): `value` = its vtable +0x4C method on it. The field at a0+0x14
// (half) and `value` give `out` = operand >> result (arithmetic), which goes to
// 0x08A85B1C with the frame slot. Then out is released (0x08A5BAD8) when it is not the slot, and the slot with 0x08A5B9EC.
void func_08A74084(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; const std::uint32_t s2 = G[18]; { GuestFrame frame(ctx, 0x20u); G[16] = word(rt, G[7]); G[17] = G[5]; G[18] = sext(load16(G[4] + 0x14u), 16); G[4] = 0x08CB0BA8u; if (G[16] == 0u) call_here(rt, ctx, 0x08A5BB7Cu); G[3] = word(rt, G[16]); G[2] = word(rt, G[3] + 0x4Cu); G[4] = G[16]; call_here(rt, ctx, G[2]); G[5] = static_cast<std::uint32_t>(static_cast<std::int32_t>(G[18]) >> (G[2] & 31u)); G[4] = frame.at(0u); call_here(rt, ctx, 0x08A85B1Cu); G[4] = G[17]; if (G[17] != frame.at(0u)) { G[5] = word(rt, frame.at(0u)); call_here(rt, ctx, 0x08A5BAD8u); } G[4] = frame.at(0u); call_here(rt, ctx, 0x08A5B9ECu); } G[16] = s0; G[17] = s1; G[18] = s2; }
// Three-argument call: the a0 and a1 values go to frame records (sp+4 / sp+8 and sp+0 = a2), 0x08A924F0 fills the
// first record from them, 0x08A91A38 takes the second with a1 = a2's record, 0x08A7C5C8 takes the a0 owner and the
// second record, and both records are released with 0x08A5B9EC.
void func_08A7CA54(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; const std::uint32_t s2 = G[18]; const std::uint32_t s3 = G[19]; { GuestFrame frame(ctx, 0x30u); G[17] = frame.at(4u); G[19] = G[4]; G[4] = G[17]; G[18] = G[5]; G[5] = frame.at(0u); G[16] = frame.at(8u); put(rt, frame.at(0u), G[6]); call_here(rt, ctx, 0x08A924F0u); G[6] = G[17]; G[5] = G[18]; G[4] = G[16]; call_here(rt, ctx, 0x08A91A38u); G[5] = G[16]; G[4] = G[19]; call_here(rt, ctx, 0x08A7C5C8u); G[4] = G[16]; call_here(rt, ctx, 0x08A5B9ECu); G[4] = G[17]; call_here(rt, ctx, 0x08A5B9ECu); } G[16] = s0; G[17] = s1; G[18] = s2; G[19] = s3; }
// Object at *a3 (null: 0x08A5BB7C reports it): `value` = its vtable +0x4C method on it. The field at a0+0x14
// (word) and `value` give `out` = operand >> result (arithmetic), which goes to
// 0x08A85B1C with the frame slot. Then out is released (0x08A5BAD8) when it is not the slot, and the slot with 0x08A5B9EC.
void func_08A86848(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; const std::uint32_t s2 = G[18]; { GuestFrame frame(ctx, 0x20u); G[16] = word(rt, G[7]); G[17] = G[5]; G[18] = word(rt, G[4] + 0x14u); G[4] = 0x08CB181Cu; if (G[16] == 0u) call_here(rt, ctx, 0x08A5BB7Cu); G[3] = word(rt, G[16]); G[2] = word(rt, G[3] + 0x4Cu); G[4] = G[16]; call_here(rt, ctx, G[2]); G[5] = static_cast<std::uint32_t>(static_cast<std::int32_t>(G[18]) >> (G[2] & 31u)); G[4] = frame.at(0u); call_here(rt, ctx, 0x08A85B1Cu); G[4] = G[17]; if (G[17] != frame.at(0u)) { G[5] = word(rt, frame.at(0u)); call_here(rt, ctx, 0x08A5BAD8u); } G[4] = frame.at(0u); call_here(rt, ctx, 0x08A5B9ECu); } G[16] = s0; G[17] = s1; G[18] = s2; }
void func_08A9631C(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    store_combined(rt, ctx, 0x08CB21E8u, 0x34u, true, combine_add, 0x08A85B1Cu);
}
// Object at *a3 (null: 0x08A5BB7C reports it): `value` = its vtable +0x34 method on it. The field at a0+0x14
// (byte) and `value` give `out` = operand - result, which goes to
// 0x08A85B1C with the frame slot. Then out is released (0x08A5BAD8) when it is not the slot, and the slot with 0x08A5B9EC.
void func_08A9639C(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; const std::uint32_t s2 = G[18]; { GuestFrame frame(ctx, 0x20u); G[16] = word(rt, G[7]); G[17] = G[5]; G[18] = sext(load8(G[4] + 0x14u), 8); G[4] = 0x08CB21E8u; if (G[16] == 0u) call_here(rt, ctx, 0x08A5BB7Cu); G[3] = word(rt, G[16]); G[2] = word(rt, G[3] + 0x34u); G[4] = G[16]; call_here(rt, ctx, G[2]); G[5] = G[18] - G[2]; G[4] = frame.at(0u); call_here(rt, ctx, 0x08A85B1Cu); G[4] = G[17]; if (G[17] != frame.at(0u)) { G[5] = word(rt, frame.at(0u)); call_here(rt, ctx, 0x08A5BAD8u); } G[4] = frame.at(0u); call_here(rt, ctx, 0x08A5B9ECu); } G[16] = s0; G[17] = s1; G[18] = s2; }
// Object at *a3 (null: 0x08A5BB7C reports it): `value` = its vtable +0x34 method on it. The field at a0+0x14
// (byte) and `value` give `out` = result < operand (signed), which goes to
// 0x08A97A6C with the frame slot. Then out is released (0x08A5BAD8) when it is not the slot, and the slot with 0x08A5B9EC.
void func_08A967C0(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; const std::uint32_t s2 = G[18]; { GuestFrame frame(ctx, 0x20u); G[16] = word(rt, G[7]); G[17] = G[5]; G[18] = sext(load8(G[4] + 0x14u), 8); G[4] = 0x08CB21E8u; if (G[16] == 0u) call_here(rt, ctx, 0x08A5BB7Cu); G[3] = word(rt, G[16]); G[2] = word(rt, G[3] + 0x34u); G[4] = G[16]; call_here(rt, ctx, G[2]); G[5] = static_cast<std::int32_t>(G[2]) < static_cast<std::int32_t>(G[18]) ? 1u : 0u; G[4] = frame.at(0u); call_here(rt, ctx, 0x08A97A6Cu); G[4] = G[17]; if (G[17] != frame.at(0u)) { G[5] = word(rt, frame.at(0u)); call_here(rt, ctx, 0x08A5BAD8u); } G[4] = frame.at(0u); call_here(rt, ctx, 0x08A5B9ECu); } G[16] = s0; G[17] = s1; G[18] = s2; }
void func_08A968C4(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    store_combined(rt, ctx, 0x08CB21E8u, 0x34u, true, combine_less, 0x08A97A6Cu);
}
void func_08A96BF8(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    store_combined(rt, ctx, 0x08CB21E8u, 0x4Cu, true, combine_and, 0x08A85B1Cu);
}
void func_08A96C78(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    store_combined(rt, ctx, 0x08CB21E8u, 0x4Cu, true, combine_or, 0x08A85B1Cu);
}
// Object at *a3 (null: 0x08A5BB7C reports it): `value` = its vtable +0x4C method on it. The field at a0+0x14
// (byte) and `value` give `out` = operand ^ result, which goes to
// 0x08A85B1C with the frame slot. Then out is released (0x08A5BAD8) when it is not the slot, and the slot with 0x08A5B9EC.
void func_08A96CF8(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; const std::uint32_t s2 = G[18]; { GuestFrame frame(ctx, 0x20u); G[16] = word(rt, G[7]); G[17] = G[5]; G[18] = sext(load8(G[4] + 0x14u), 8); G[4] = 0x08CB21E8u; if (G[16] == 0u) call_here(rt, ctx, 0x08A5BB7Cu); G[3] = word(rt, G[16]); G[2] = word(rt, G[3] + 0x4Cu); G[4] = G[16]; call_here(rt, ctx, G[2]); G[5] = G[18] ^ G[2]; G[4] = frame.at(0u); call_here(rt, ctx, 0x08A85B1Cu); G[4] = G[17]; if (G[17] != frame.at(0u)) { G[5] = word(rt, frame.at(0u)); call_here(rt, ctx, 0x08A5BAD8u); } G[4] = frame.at(0u); call_here(rt, ctx, 0x08A5B9ECu); } G[16] = s0; G[17] = s1; G[18] = s2; }
// Scratch string = (signed byte << v), v = virtual +0x4C of *list (0x08A5BB7C with the klass constant when the object is null), copied to dest, scratch released.
void func_08A96D78(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; const std::uint32_t s2 = G[18]; { GuestFrame frame(ctx, 0x20u); G[16] = word(rt, G[7]); G[17] = G[5]; G[18] = sext(load8(G[4] + 0x14u), 8); G[4] = 0x08CB21E8u; if (G[16] == 0u) call_here(rt, ctx, 0x08A5BB7Cu); G[3] = word(rt, G[16]); G[2] = word(rt, G[3] + 0x4Cu); G[4] = G[16]; call_here(rt, ctx, G[2]); G[5] = G[18] << (G[2] & 31u); G[4] = frame.at(0u); call_here(rt, ctx, 0x08A85B1Cu); G[4] = G[17]; if (G[17] != frame.at(0u)) { G[5] = word(rt, frame.at(0u)); call_here(rt, ctx, 0x08A5BAD8u); } G[4] = frame.at(0u); call_here(rt, ctx, 0x08A5B9ECu); } G[16] = s0; G[17] = s1; G[18] = s2; }
// Scratch string = (signed byte >> v (arithmetic)), v = virtual +0x4C of *list (0x08A5BB7C with the klass constant when the object is null), copied to dest, scratch released.
void func_08A96DF8(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; const std::uint32_t s2 = G[18]; { GuestFrame frame(ctx, 0x20u); G[16] = word(rt, G[7]); G[17] = G[5]; G[18] = sext(load8(G[4] + 0x14u), 8); G[4] = 0x08CB21E8u; if (G[16] == 0u) call_here(rt, ctx, 0x08A5BB7Cu); G[3] = word(rt, G[16]); G[2] = word(rt, G[3] + 0x4Cu); G[4] = G[16]; call_here(rt, ctx, G[2]); G[5] = static_cast<std::uint32_t>(static_cast<std::int32_t>(G[18]) >> (G[2] & 31u)); G[4] = frame.at(0u); call_here(rt, ctx, 0x08A85B1Cu); G[4] = G[17]; if (G[17] != frame.at(0u)) { G[5] = word(rt, frame.at(0u)); call_here(rt, ctx, 0x08A5BAD8u); } G[4] = frame.at(0u); call_here(rt, ctx, 0x08A5B9ECu); } G[16] = s0; G[17] = s1; G[18] = s2; }
// Scratch string = (halfword + v), v = virtual +0x48 of *list (0x08A5BB7C with the klass constant when the object is null), copied to dest, scratch released.
void func_08AB0488(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; const std::uint32_t s2 = G[18]; { GuestFrame frame(ctx, 0x20u); G[16] = word(rt, G[7]); G[17] = G[5]; G[18] = load16(G[4] + 0x14u); G[4] = 0x08CB3A78u; if (G[16] == 0u) call_here(rt, ctx, 0x08A5BB7Cu); G[3] = word(rt, G[16]); G[2] = word(rt, G[3] + 0x48u); G[4] = G[16]; call_here(rt, ctx, G[2]); G[5] = G[18] + G[2]; G[4] = frame.at(0u); call_here(rt, ctx, 0x08A85B1Cu); G[4] = G[17]; if (G[17] != frame.at(0u)) { G[5] = word(rt, frame.at(0u)); call_here(rt, ctx, 0x08A5BAD8u); } G[4] = frame.at(0u); call_here(rt, ctx, 0x08A5B9ECu); } G[16] = s0; G[17] = s1; G[18] = s2; }
// Scratch string = (halfword - v), v = virtual +0x48 of *list (0x08A5BB7C with the klass constant when the object is null), copied to dest, scratch released.
void func_08AB0508(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; const std::uint32_t s2 = G[18]; { GuestFrame frame(ctx, 0x20u); G[16] = word(rt, G[7]); G[17] = G[5]; G[18] = load16(G[4] + 0x14u); G[4] = 0x08CB3A78u; if (G[16] == 0u) call_here(rt, ctx, 0x08A5BB7Cu); G[3] = word(rt, G[16]); G[2] = word(rt, G[3] + 0x48u); G[4] = G[16]; call_here(rt, ctx, G[2]); G[5] = G[18] - G[2]; G[4] = frame.at(0u); call_here(rt, ctx, 0x08A85B1Cu); G[4] = G[17]; if (G[17] != frame.at(0u)) { G[5] = word(rt, frame.at(0u)); call_here(rt, ctx, 0x08A5BAD8u); } G[4] = frame.at(0u); call_here(rt, ctx, 0x08A5B9ECu); } G[16] = s0; G[17] = s1; G[18] = s2; }
// Scratch string = (unsigned v < halfword), v = virtual +0x48 of *list (0x08A5BB7C with the klass constant when the object is null), copied to dest, scratch released.
void func_08AB092C(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; const std::uint32_t s2 = G[18]; { GuestFrame frame(ctx, 0x20u); G[16] = word(rt, G[7]); G[17] = G[5]; G[18] = load16(G[4] + 0x14u); G[4] = 0x08CB3A78u; if (G[16] == 0u) call_here(rt, ctx, 0x08A5BB7Cu); G[3] = word(rt, G[16]); G[2] = word(rt, G[3] + 0x48u); G[4] = G[16]; call_here(rt, ctx, G[2]); G[5] = G[2] < G[18] ? 1u : 0u; G[4] = frame.at(0u); call_here(rt, ctx, 0x08A97A6Cu); G[4] = G[17]; if (G[17] != frame.at(0u)) { G[5] = word(rt, frame.at(0u)); call_here(rt, ctx, 0x08A5BAD8u); } G[4] = frame.at(0u); call_here(rt, ctx, 0x08A5B9ECu); } G[16] = s0; G[17] = s1; G[18] = s2; }
// Scratch string = (unsigned halfword < v), v = virtual +0x48 of *list (0x08A5BB7C with the klass constant when the object is null), copied to dest, scratch released.
void func_08AB0A30(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; const std::uint32_t s2 = G[18]; { GuestFrame frame(ctx, 0x20u); G[16] = word(rt, G[7]); G[17] = G[5]; G[18] = load16(G[4] + 0x14u); G[4] = 0x08CB3A78u; if (G[16] == 0u) call_here(rt, ctx, 0x08A5BB7Cu); G[3] = word(rt, G[16]); G[2] = word(rt, G[3] + 0x48u); G[4] = G[16]; call_here(rt, ctx, G[2]); G[5] = G[18] < G[2] ? 1u : 0u; G[4] = frame.at(0u); call_here(rt, ctx, 0x08A97A6Cu); G[4] = G[17]; if (G[17] != frame.at(0u)) { G[5] = word(rt, frame.at(0u)); call_here(rt, ctx, 0x08A5BAD8u); } G[4] = frame.at(0u); call_here(rt, ctx, 0x08A5B9ECu); } G[16] = s0; G[17] = s1; G[18] = s2; }
// Scratch string = (halfword & v), v = virtual +0x4C of *list (0x08A5BB7C with the klass constant when the object is null), copied to dest, scratch released.
void func_08AB0D64(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; const std::uint32_t s2 = G[18]; { GuestFrame frame(ctx, 0x20u); G[16] = word(rt, G[7]); G[17] = G[5]; G[18] = load16(G[4] + 0x14u); G[4] = 0x08CB3A78u; if (G[16] == 0u) call_here(rt, ctx, 0x08A5BB7Cu); G[3] = word(rt, G[16]); G[2] = word(rt, G[3] + 0x4Cu); G[4] = G[16]; call_here(rt, ctx, G[2]); G[5] = G[18] & G[2]; G[4] = frame.at(0u); call_here(rt, ctx, 0x08A85B1Cu); G[4] = G[17]; if (G[17] != frame.at(0u)) { G[5] = word(rt, frame.at(0u)); call_here(rt, ctx, 0x08A5BAD8u); } G[4] = frame.at(0u); call_here(rt, ctx, 0x08A5B9ECu); } G[16] = s0; G[17] = s1; G[18] = s2; }
// Scratch string = (halfword | v), v = virtual +0x4C of *list (0x08A5BB7C with the klass constant when the object is null), copied to dest, scratch released.
void func_08AB0DE4(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; const std::uint32_t s2 = G[18]; { GuestFrame frame(ctx, 0x20u); G[16] = word(rt, G[7]); G[17] = G[5]; G[18] = load16(G[4] + 0x14u); G[4] = 0x08CB3A78u; if (G[16] == 0u) call_here(rt, ctx, 0x08A5BB7Cu); G[3] = word(rt, G[16]); G[2] = word(rt, G[3] + 0x4Cu); G[4] = G[16]; call_here(rt, ctx, G[2]); G[5] = G[18] | G[2]; G[4] = frame.at(0u); call_here(rt, ctx, 0x08A85B1Cu); G[4] = G[17]; if (G[17] != frame.at(0u)) { G[5] = word(rt, frame.at(0u)); call_here(rt, ctx, 0x08A5BAD8u); } G[4] = frame.at(0u); call_here(rt, ctx, 0x08A5B9ECu); } G[16] = s0; G[17] = s1; G[18] = s2; }
// Scratch string = (halfword ^ v), v = virtual +0x4C of *list (0x08A5BB7C with the klass constant when the object is null), copied to dest, scratch released.
void func_08AB0E64(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; const std::uint32_t s2 = G[18]; { GuestFrame frame(ctx, 0x20u); G[16] = word(rt, G[7]); G[17] = G[5]; G[18] = load16(G[4] + 0x14u); G[4] = 0x08CB3A78u; if (G[16] == 0u) call_here(rt, ctx, 0x08A5BB7Cu); G[3] = word(rt, G[16]); G[2] = word(rt, G[3] + 0x4Cu); G[4] = G[16]; call_here(rt, ctx, G[2]); G[5] = G[18] ^ G[2]; G[4] = frame.at(0u); call_here(rt, ctx, 0x08A85B1Cu); G[4] = G[17]; if (G[17] != frame.at(0u)) { G[5] = word(rt, frame.at(0u)); call_here(rt, ctx, 0x08A5BAD8u); } G[4] = frame.at(0u); call_here(rt, ctx, 0x08A5B9ECu); } G[16] = s0; G[17] = s1; G[18] = s2; }
// Scratch string = (halfword << v), v = virtual +0x4C of *list (0x08A5BB7C with the klass constant when the object is null), copied to dest, scratch released.
void func_08AB0EE4(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; const std::uint32_t s2 = G[18]; { GuestFrame frame(ctx, 0x20u); G[16] = word(rt, G[7]); G[17] = G[5]; G[18] = load16(G[4] + 0x14u); G[4] = 0x08CB3A78u; if (G[16] == 0u) call_here(rt, ctx, 0x08A5BB7Cu); G[3] = word(rt, G[16]); G[2] = word(rt, G[3] + 0x4Cu); G[4] = G[16]; call_here(rt, ctx, G[2]); G[5] = G[18] << (G[2] & 31u); G[4] = frame.at(0u); call_here(rt, ctx, 0x08A85B1Cu); G[4] = G[17]; if (G[17] != frame.at(0u)) { G[5] = word(rt, frame.at(0u)); call_here(rt, ctx, 0x08A5BAD8u); } G[4] = frame.at(0u); call_here(rt, ctx, 0x08A5B9ECu); } G[16] = s0; G[17] = s1; G[18] = s2; }
// Scratch string = (halfword >> v (arithmetic)), v = virtual +0x4C of *list (0x08A5BB7C with the klass constant when the object is null), copied to dest, scratch released.
void func_08AB0F64(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; const std::uint32_t s2 = G[18]; { GuestFrame frame(ctx, 0x20u); G[16] = word(rt, G[7]); G[17] = G[5]; G[18] = load16(G[4] + 0x14u); G[4] = 0x08CB3A78u; if (G[16] == 0u) call_here(rt, ctx, 0x08A5BB7Cu); G[3] = word(rt, G[16]); G[2] = word(rt, G[3] + 0x4Cu); G[4] = G[16]; call_here(rt, ctx, G[2]); G[5] = static_cast<std::uint32_t>(static_cast<std::int32_t>(G[18]) >> (G[2] & 31u)); G[4] = frame.at(0u); call_here(rt, ctx, 0x08A85B1Cu); G[4] = G[17]; if (G[17] != frame.at(0u)) { G[5] = word(rt, frame.at(0u)); call_here(rt, ctx, 0x08A5BAD8u); } G[4] = frame.at(0u); call_here(rt, ctx, 0x08A5B9ECu); } G[16] = s0; G[17] = s1; G[18] = s2; }
void func_08AB1C0C(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    store_combined(rt, ctx, 0x08CB3AF0u, 0x44u, false, combine_add, 0x08A85B1Cu);
}
// Scratch string = (byte - v), v = virtual +0x44 of *list (0x08A5BB7C with the klass constant when the object is null), copied to dest, scratch released.
void func_08AB1C8C(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; const std::uint32_t s2 = G[18]; { GuestFrame frame(ctx, 0x20u); G[16] = word(rt, G[7]); G[17] = G[5]; G[18] = load8(G[4] + 0x14u); G[4] = 0x08CB3AF0u; if (G[16] == 0u) call_here(rt, ctx, 0x08A5BB7Cu); G[3] = word(rt, G[16]); G[2] = word(rt, G[3] + 0x44u); G[4] = G[16]; call_here(rt, ctx, G[2]); G[5] = G[18] - G[2]; G[4] = frame.at(0u); call_here(rt, ctx, 0x08A85B1Cu); G[4] = G[17]; if (G[17] != frame.at(0u)) { G[5] = word(rt, frame.at(0u)); call_here(rt, ctx, 0x08A5BAD8u); } G[4] = frame.at(0u); call_here(rt, ctx, 0x08A5B9ECu); } G[16] = s0; G[17] = s1; G[18] = s2; }
// Scratch string = (unsigned v < byte), v = virtual +0x44 of *list (0x08A5BB7C with the klass constant when the object is null), copied to dest, scratch released.
void func_08AB20D8(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; const std::uint32_t s2 = G[18]; { GuestFrame frame(ctx, 0x20u); G[16] = word(rt, G[7]); G[17] = G[5]; G[18] = load8(G[4] + 0x14u); G[4] = 0x08CB3AF0u; if (G[16] == 0u) call_here(rt, ctx, 0x08A5BB7Cu); G[3] = word(rt, G[16]); G[2] = word(rt, G[3] + 0x44u); G[4] = G[16]; call_here(rt, ctx, G[2]); G[5] = G[2] < G[18] ? 1u : 0u; G[4] = frame.at(0u); call_here(rt, ctx, 0x08A97A6Cu); G[4] = G[17]; if (G[17] != frame.at(0u)) { G[5] = word(rt, frame.at(0u)); call_here(rt, ctx, 0x08A5BAD8u); } G[4] = frame.at(0u); call_here(rt, ctx, 0x08A5B9ECu); } G[16] = s0; G[17] = s1; G[18] = s2; }
// Scratch string = (unsigned byte < v), v = virtual +0x44 of *list (0x08A5BB7C with the klass constant when the object is null), copied to dest, scratch released.
void func_08AB21DC(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; const std::uint32_t s2 = G[18]; { GuestFrame frame(ctx, 0x20u); G[16] = word(rt, G[7]); G[17] = G[5]; G[18] = load8(G[4] + 0x14u); G[4] = 0x08CB3AF0u; if (G[16] == 0u) call_here(rt, ctx, 0x08A5BB7Cu); G[3] = word(rt, G[16]); G[2] = word(rt, G[3] + 0x44u); G[4] = G[16]; call_here(rt, ctx, G[2]); G[5] = G[18] < G[2] ? 1u : 0u; G[4] = frame.at(0u); call_here(rt, ctx, 0x08A97A6Cu); G[4] = G[17]; if (G[17] != frame.at(0u)) { G[5] = word(rt, frame.at(0u)); call_here(rt, ctx, 0x08A5BAD8u); } G[4] = frame.at(0u); call_here(rt, ctx, 0x08A5B9ECu); } G[16] = s0; G[17] = s1; G[18] = s2; }
// Scratch string = (byte & v), v = virtual +0x4C of *list (0x08A5BB7C with the klass constant when the object is null), copied to dest, scratch released.
void func_08AB2510(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; const std::uint32_t s2 = G[18]; { GuestFrame frame(ctx, 0x20u); G[16] = word(rt, G[7]); G[17] = G[5]; G[18] = load8(G[4] + 0x14u); G[4] = 0x08CB3AF0u; if (G[16] == 0u) call_here(rt, ctx, 0x08A5BB7Cu); G[3] = word(rt, G[16]); G[2] = word(rt, G[3] + 0x4Cu); G[4] = G[16]; call_here(rt, ctx, G[2]); G[5] = G[18] & G[2]; G[4] = frame.at(0u); call_here(rt, ctx, 0x08A85B1Cu); G[4] = G[17]; if (G[17] != frame.at(0u)) { G[5] = word(rt, frame.at(0u)); call_here(rt, ctx, 0x08A5BAD8u); } G[4] = frame.at(0u); call_here(rt, ctx, 0x08A5B9ECu); } G[16] = s0; G[17] = s1; G[18] = s2; }
// Scratch string = (byte | v), v = virtual +0x4C of *list (0x08A5BB7C with the klass constant when the object is null), copied to dest, scratch released.
void func_08AB2590(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; const std::uint32_t s2 = G[18]; { GuestFrame frame(ctx, 0x20u); G[16] = word(rt, G[7]); G[17] = G[5]; G[18] = load8(G[4] + 0x14u); G[4] = 0x08CB3AF0u; if (G[16] == 0u) call_here(rt, ctx, 0x08A5BB7Cu); G[3] = word(rt, G[16]); G[2] = word(rt, G[3] + 0x4Cu); G[4] = G[16]; call_here(rt, ctx, G[2]); G[5] = G[18] | G[2]; G[4] = frame.at(0u); call_here(rt, ctx, 0x08A85B1Cu); G[4] = G[17]; if (G[17] != frame.at(0u)) { G[5] = word(rt, frame.at(0u)); call_here(rt, ctx, 0x08A5BAD8u); } G[4] = frame.at(0u); call_here(rt, ctx, 0x08A5B9ECu); } G[16] = s0; G[17] = s1; G[18] = s2; }
// Scratch string = (byte ^ v), v = virtual +0x4C of *list (0x08A5BB7C with the klass constant when the object is null), copied to dest, scratch released.
void func_08AB2610(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; const std::uint32_t s2 = G[18]; { GuestFrame frame(ctx, 0x20u); G[16] = word(rt, G[7]); G[17] = G[5]; G[18] = load8(G[4] + 0x14u); G[4] = 0x08CB3AF0u; if (G[16] == 0u) call_here(rt, ctx, 0x08A5BB7Cu); G[3] = word(rt, G[16]); G[2] = word(rt, G[3] + 0x4Cu); G[4] = G[16]; call_here(rt, ctx, G[2]); G[5] = G[18] ^ G[2]; G[4] = frame.at(0u); call_here(rt, ctx, 0x08A85B1Cu); G[4] = G[17]; if (G[17] != frame.at(0u)) { G[5] = word(rt, frame.at(0u)); call_here(rt, ctx, 0x08A5BAD8u); } G[4] = frame.at(0u); call_here(rt, ctx, 0x08A5B9ECu); } G[16] = s0; G[17] = s1; G[18] = s2; }
// Scratch string = (byte << v), v = virtual +0x4C of *list (0x08A5BB7C with the klass constant when the object is null), copied to dest, scratch released.
void func_08AB2690(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; const std::uint32_t s2 = G[18]; { GuestFrame frame(ctx, 0x20u); G[16] = word(rt, G[7]); G[17] = G[5]; G[18] = load8(G[4] + 0x14u); G[4] = 0x08CB3AF0u; if (G[16] == 0u) call_here(rt, ctx, 0x08A5BB7Cu); G[3] = word(rt, G[16]); G[2] = word(rt, G[3] + 0x4Cu); G[4] = G[16]; call_here(rt, ctx, G[2]); G[5] = G[18] << (G[2] & 31u); G[4] = frame.at(0u); call_here(rt, ctx, 0x08A85B1Cu); G[4] = G[17]; if (G[17] != frame.at(0u)) { G[5] = word(rt, frame.at(0u)); call_here(rt, ctx, 0x08A5BAD8u); } G[4] = frame.at(0u); call_here(rt, ctx, 0x08A5B9ECu); } G[16] = s0; G[17] = s1; G[18] = s2; }
// Scratch string = (byte >> v (arithmetic)), v = virtual +0x4C of *list (0x08A5BB7C with the klass constant when the object is null), copied to dest, scratch released.
void func_08AB2710(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; const std::uint32_t s2 = G[18]; { GuestFrame frame(ctx, 0x20u); G[16] = word(rt, G[7]); G[17] = G[5]; G[18] = load8(G[4] + 0x14u); G[4] = 0x08CB3AF0u; if (G[16] == 0u) call_here(rt, ctx, 0x08A5BB7Cu); G[3] = word(rt, G[16]); G[2] = word(rt, G[3] + 0x4Cu); G[4] = G[16]; call_here(rt, ctx, G[2]); G[5] = static_cast<std::uint32_t>(static_cast<std::int32_t>(G[18]) >> (G[2] & 31u)); G[4] = frame.at(0u); call_here(rt, ctx, 0x08A85B1Cu); G[4] = G[17]; if (G[17] != frame.at(0u)) { G[5] = word(rt, frame.at(0u)); call_here(rt, ctx, 0x08A5BAD8u); } G[4] = frame.at(0u); call_here(rt, ctx, 0x08A5B9ECu); } G[16] = s0; G[17] = s1; G[18] = s2; }
// Constructor: vtable 0x08CCF110 at +0, 0x08A719F0(self, arg) first, then vtable 0x08D74FDC at +0x1C and 0x08B0CC04(self+0x20);
// +0x138 = arg, +0x13C and +0x140 = 0, and +0x144 = 0. When arg is 0, 0x08B6461C(0x1000) fills +0x138 and +0x144 becomes 1.
void func_08A89448(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 self = G[4];
    const u32 argument = G[5];
    GuestFrame frame(ctx, 0x10u);
    call_here(rt, ctx, 0x08A719F0u);
    put(rt, self, 0x08CCF110u);
    G[2] = 0x08D74FDCu;
    put(rt, self + 0x1Cu, G[2]);
    G[4] = self + 0x20u;
    call_here(rt, ctx, 0x08B0CC04u);
    G[4] = 0x1000u;
    put(rt, self + 0x138u, argument);
    put(rt, self + 0x13Cu, 0u);
    put(rt, self + 0x140u, 0u);
    store8(self + 0x144u, 0u);
    if (argument == 0u) {
        call_here(rt, ctx, 0x08B6461Cu);
        G[3] = 1u;
        store8(self + 0x144u, G[3]);
        put(rt, self + 0x138u, G[2]);
    }
}
// Reads a value one byte at a time through 0x08AA64DC: a byte whose top bit is set continues it (each
// step shifts the accumulator left 8 and the mask right 8, keeping 0xFF); v0 = mask & value.
void func_08AA65E4(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; const std::uint32_t s2 = G[18]; const std::uint32_t s3 = G[19]; { GuestFrame frame(ctx, 0x20u); G[19] = G[4]; G[18] = 0x7Fu; call_here(rt, ctx, 0x08AA64DCu); G[17] = G[2]; G[2] = G[2] & 0x80u; const bool more = G[2] != 0u; G[2] = G[18] & G[17]; if (more) { G[16] = G[17]; do { G[4] = G[19]; call_here(rt, ctx, 0x08AA64DCu); G[16] <<= 1; G[3] = G[18] >> 1; G[4] = G[17] << 8; G[3] <<= 8; G[5] = G[16] & 0x80u; G[17] = G[4] | G[2]; G[18] = G[3] | 0xFFu; } while (G[5] != 0u); G[2] = G[18] & G[17]; } } G[16] = s0; G[17] = s1; G[18] = s2; G[19] = s3; }
// Fills the 0x3C-byte record 0x08B0EC60 builds at frame +0x40 (its second word is *a0), copies it down
// to frame +0 and returns its words +0x10 / +0x14 in v0 / v1.
void func_08AB6A50(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; { GuestFrame frame(ctx, 0x90u); G[16] = frame.at(0x40u); G[5] = word(rt, G[4]); G[4] = G[16]; call_here(rt, ctx, 0x08B0EC60u); G[6] = frame.at(0u); G[7] = frame.at(0x70u); do { G[2] = word(rt, G[16]); G[3] = word(rt, G[16] + 4u); G[4] = word(rt, G[16] + 8u); G[5] = word(rt, G[16] + 0xCu); put(rt, G[6], G[2]); G[16] += 0x10u; G[6] += 0x10u; put(rt, G[6] - 0xCu, G[3]); put(rt, G[6] - 8u, G[4]); put(rt, G[6] - 4u, G[5]); } while (G[16] != G[7]); G[2] = word(rt, G[16] + 8u); G[3] = word(rt, G[16]); G[4] = word(rt, G[16] + 4u); put(rt, G[6] + 8u, G[2]); put(rt, G[6], G[3]); put(rt, G[6] + 4u, G[4]); G[2] = word(rt, frame.at(0x10u)); G[3] = word(rt, frame.at(0x14u)); } G[16] = s0; }
// Pumps the stream *self through 0x08C7A858(self->stream, frame +0): a negative entry stores -1 in
// self->+4 and gives 0, the first empty one stores the cursor (+8) in +4 and +8 and gives 1.
void func_08AC2D6C(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 s0 = G[16];
    const u32 s1 = G[17];
    {
        GuestFrame frame(ctx, 0x170u);
        const u32 self = G[4];
        u32 stream = word(rt, self);
        u32 result = 0u;
        if (static_cast<s32>(stream) >= 0) {
            u32 cursor = word(rt, self + 8u);
            put(rt, frame.at(0x158u), 0u);
            for (;;) {
                G[4] = stream;
                G[5] = frame.at(0u);
                call_here(rt, ctx, 0x08C7A858u);
                const u32 entry = G[2];
                if (static_cast<s32>(entry) < 0) {
                    put(rt, self + 4u, 0xFFFFFFFFu);
                    result = 0u;
                    break;
                }
                if (entry == 0u) {
                    put(rt, self + 8u, cursor);
                    result = 1u;
                    put(rt, self + 4u, cursor);
                    break;
                }
                stream = word(rt, self);
                cursor += 1u;
            }
        }
        G[2] = result;
    }
    G[16] = s0;
    G[17] = s1;
}
// Pumps up to `count` entries of the stream *self through 0x08C7A858, advancing self->+8 each time:
// a negative stream gives 0, a non-positive entry gives 0, and exhausting the count gives 1.
void func_08AC3570(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 s0 = G[16];
    const u32 s1 = G[17];
    const u32 s2 = G[18];
    {
        GuestFrame frame(ctx, 0x170u);
        const u32 self = G[4];
        const u32 count = G[5];
        u32 stream = word(rt, self);
        u32 result;
        if (static_cast<s32>(stream) < 0) {
            result = 0u;
        } else {
            put(rt, frame.at(0x158u), 0u);
            u32 done = 0u;
            result = 1u;
            if (static_cast<s32>(count) > 0) {
                for (;;) {
                    G[4] = stream;
                    G[5] = frame.at(0u);
                    call_here(rt, ctx, 0x08C7A858u);
                    put(rt, self + 8u, word(rt, self + 8u) + 1u);
                    ++done;
                    if (static_cast<s32>(G[2]) <= 0) {
                        result = 0u;
                        break;
                    }
                    if (count == done) {
                        result = 1u;
                        break;
                    }
                    stream = word(rt, self);
                }
            }
        }
        G[2] = result;
    }
    G[16] = s0;
    G[17] = s1;
    G[18] = s2;
}
// One read of the stream at self+0x2C (0x08C7AB68): a nonzero result sets the flag at self+0x28; an
// empty read gives 1 when the count at frame +0 is positive and below self+0x38. Always 0x08B3457C(self).
void func_08AC7488(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; { GuestFrame frame(ctx, 0x20u); G[16] = G[4]; call_here(rt, ctx, 0x08B344E0u); G[5] = frame.at(0u); G[4] = word(rt, G[16] + 0x2Cu); put(rt, frame.at(0u), 0u); G[17] = 0u; call_here(rt, ctx, 0x08C7AB68u); G[3] = word(rt, frame.at(0u)); if (G[2] != 0u) { G[2] = 1u; store8(G[16] + 0x28u, G[2]); } else { G[17] = 1u; if (static_cast<std::int32_t>(G[3]) <= 0) G[17] = 0u; else { G[2] = word(rt, G[16] + 0x38u); G[2] = static_cast<std::int32_t>(G[3]) < static_cast<std::int32_t>(G[2]) ? 1u : 0u; if (G[2] == 0u) G[17] = 0u; } } G[4] = G[16]; call_here(rt, ctx, 0x08B3457Cu); G[2] = G[17]; } G[16] = s0; G[17] = s1; }
// Drops the object held at self+0x300 through the queue at self+0x164 (lock 0x08B344E0, the flags
// +0x305 / +0x306, unlock 0x08B3457C), then hands it to 0x08B1B99C.
void func_08ACE6E0(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; const std::uint32_t s2 = G[18]; bool tail = false; { GuestFrame frame(ctx, 0x10u); G[17] = G[4] + 0x164u; G[16] = G[4]; G[4] = G[17]; G[18] = word(rt, G[16] + 0x300u); put(rt, G[16] + 0x300u, 0u); if (G[18] != 0u) { call_here(rt, ctx, 0x08B344E0u); G[2] = 1u; store8(G[16] + 0x305u, 0u); G[4] = G[17]; store8(G[16] + 0x306u, G[2]); call_here(rt, ctx, 0x08B3457Cu); G[4] = G[18]; tail = true; } } G[16] = s0; G[17] = s1; G[18] = s2; if (tail) jump(ctx, 0x08B1B99Cu); }
void func_08AD3CFC(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { if (G[5] == 0u) return; for (const std::uint32_t off : {0u, 8u, 0xCu, 0x10u, 0x14u, 0x18u, 0x1Cu}) { const std::uint32_t old = word(rt, G[4] + off); G[2] = G[5] + old; if (old != 0u) put(rt, G[4] + off, G[2]); } }
// Feeds the motion of the object at +0x10 (scale +0x1C times +0x20, +0x24, +0x14 halved and +0x18) to
// 0x08AE0520, 0x08AE0620, the virtual at 0x08CDFA84 and finally 0x08AE06B8.
void func_08AD56AC(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 s0 = G[16];
    const u32 s1 = G[17];
    {
        GuestFrame frame(ctx, 0x20u);
        const u32 self = G[4];
        put_float(rt, frame.at(0x10u), ctx.fpr[20]);
        ctx.fpr[20] = float_at(rt, self + 0x1Cu);
        const u32 target = word(rt, self + 0x10u);
        ctx.fpr[12] = ctx.fpr[20] * float_at(rt, self + 0x20u);
        G[4] = target;
        call_here(rt, ctx, 0x08AE0520u);
        ctx.fpr[12] = ctx.fpr[20] * float_at(rt, self + 0x24u);
        G[4] = target;
        call_here(rt, ctx, 0x08AE0620u);
        const u32 hook = word(rt, 0x08CDFA84u);
        ctx.fpr[0] = float_at(rt, self + 0x14u);
        G[1] = 0x3E800000u;
        ctx.fpr[12] = std::bit_cast<float>(G[1]);
        ctx.fpr[12] = ctx.fpr[0] * ctx.fpr[12];
        G[2] = 0x08CE0000u;
        G[3] = hook;
        G[4] = target;
        call_here(rt, ctx, G[3]);
        ctx.fpr[12] = float_at(rt, self + 0x18u);
        G[4] = target;
        ctx.fpr[20] = float_at(rt, frame.at(0x10u));
    }
    G[16] = s0;
    G[17] = s1;
    jump(ctx, 0x08AE06B8u);
}
// Builds a stack array of 4 * the count at 0x08D4069C bytes, fills it through 0x08ADE3A8, then runs
// 0x08AEB82C and 0x08ADFD8C(array, count, a1).
void func_08ADFEA0(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 s0 = G[16];
    const u32 s1 = G[17];
    const u32 s8 = G[30];
    {
        GuestFrame frame(ctx, 0x20u);
        const u32 self = G[4];
        const u32 second = G[5];
        G[4] = self;
        call_here(rt, ctx, 0x08AEB808u);
        G[30] = G[29];
        ctx.gpr[29] -= (word(rt, 0x08D4069Cu) * 4u + 0xFu) & ~0xFu;
        const u32 array = G[29];
        G[4] = array;
        G[5] = self;
        G[6] = 0u;
        call_here(rt, ctx, 0x08ADE3A8u);
        const u32 count = G[2];
        G[4] = array;
        call_here(rt, ctx, 0x08AEB82Cu);
        G[4] = array;
        G[5] = count;
        G[6] = second;
        call_here(rt, ctx, 0x08ADFD8Cu);
        G[29] = G[30];
    }
    G[16] = s0;
    G[17] = s1;
    G[30] = s8;
}
// Stores the 16-bit value into the 16-bit table at a0: index a1 when it is a direct slot (a1-0xD < 0x18),
// otherwise the entry at 2*a1 when a1-2 < 0xB and the entry differs, setting the slot's bit in a0[1];
// v0 = the slot address (the entry's old value on the last path).
void func_08AE6920(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 table = G[4];
    const u32 index = G[5];
    const u32 value = G[6];
    const bool direct = (index - 0xDu) < 0x18u;
    const bool indirect = (index - 2u) < 0xBu;
    const u32 slot = (index << 1) + table;
    G[2] = slot;
    if (direct) {
        store16(slot, value);
        return;
    }
    G[3] = 1u;
    if (!indirect) return;
    const u32 bit = 1u << (index & 31u);
    const bool set = (sra(sext(load16(table + 2u), 16), index & 31u) & 1u) != 0u;
    if (set) {
        G[2] = slot;
        G[3] = sext(load16(slot), 16);
        if (G[3] == value) return;
    }
    G[2] = slot;
    store16(slot, value);
    G[3] = sext(load16(table), 16);
    G[2] = sext(load16(table + 2u), 16);
    G[3] |= bit;
    G[2] |= bit;
    store16(table + 2u, G[2]);
    store16(table, G[3]);
}
// Releases the node at self: when self+0x10 is set it first clears that index of the 16-bit table at
// self (0x08AE6920), then unlinks self from its ring and pushes it onto the list 0x08D409BC.
void func_08AE6DCC(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 s0 = G[16];
    {
        GuestFrame frame(ctx, 0x10u);
        const u32 self = G[4];
        const u32 handle = word(rt, self + 0x10u);
        G[4] = handle;
        if (handle != 0u) {
            G[5] = sext(load16(self + 0x14u), 16);
            G[6] = sext(load16(self + 0x16u), 16);
            call_here(rt, ctx, 0x08AE6920u);
        }
        const u32 node = word(rt, self);
        const u32 head = 0x08D409BCu;
        if (node != self) {
            put(rt, node + 4u, word(rt, self + 4u));
            const u32 next = word(rt, self + 4u);
            put(rt, self + 4u, self);
            put(rt, next, node);
            put(rt, self, self);
        }
        const u32 list = word(rt, head);
        put(rt, self + 4u, head);
        put(rt, list + 4u, self);
        G[2] = word(rt, self + 4u);
        put(rt, self, list);
        put(rt, G[2], self);
    }
    G[16] = s0;
}
// Calls the virtual at self+0xD4, fills the first of the 16 free 8-byte slots at self+0x20 with (a1, a2),
// then tail calls the virtual at self+0xD8.
void func_08B087C0(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; const std::uint32_t s2 = G[18]; std::uint32_t target = 0u; { GuestFrame frame(ctx, 0x10u); G[18] = G[6]; G[17] = G[5]; G[3] = word(rt, G[4]); G[2] = word(rt, G[3] + 0xD4u); G[16] = G[4]; call_here(rt, ctx, G[2]); G[4] = 0u; G[6] = 0x10u; G[3] = G[16] + 0x20u; for (;;) { G[2] = word(rt, G[3] + 0xCu); G[4] += 1u; G[5] = G[3] + 0xCu; if (G[2] == 0u) { put(rt, G[3] + 0xCu, G[17]); put(rt, G[5] + 4u, G[18]); break; } G[3] += 8u; if (G[4] == G[6]) break; } G[2] = word(rt, G[16]); G[4] = G[16]; G[25] = word(rt, G[2] + 0xD8u); target = G[25]; } G[16] = s0; G[17] = s1; G[18] = s2; jump(ctx, target); }
// Walks the list at 0x08D47460 (next at +8) under the lock 0x08D47468, calling the virtual at +0x30 of
// each object (+0); v0 = 1 when any of those calls returned nonzero, else 0.
void func_08B113B4(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 s0 = G[16];
    const u32 s1 = G[17];
    const u32 s2 = G[18];
    {
        GuestFrame frame(ctx, 0x10u);
        u32 any = 0u;
        G[4] = 0x08D47468u;
        call_here(rt, ctx, 0x08B34888u);
        u32 node = word(rt, 0x08D47460u);
        while (node != 0u) {
            const u32 object = word(rt, node);
            const u32 target = word(rt, word(rt, object) + 0x30u);
            G[2] = target;
            G[4] = object;
            call_here(rt, ctx, target);
            node = word(rt, node + 8u);
            if (G[2] != 0u) any = 1u;
        }
        G[4] = 0x08D47468u;
        call_here(rt, ctx, 0x08B34B24u);
        G[2] = any;
    }
    G[16] = s0;
    G[17] = s1;
    G[18] = s2;
}
// Mode switch (a0 = 1 or 0, a1 = 0xFFFF): re-enables the driver at 0x08D47468 (0x08B28D34, then
// 0x08C4C85C on 0x08D4745C), or installs 0x08CD7D50 at 0x08D4745C (0x08B1FD74, then 0x08B28BE0).
void func_08B1171C(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 kind = G[4];
    const u32 code = G[5];
    u32 target = 0u;
    {
        GuestFrame frame(ctx, 0x10u);
        G[2] = 1u;
        if (kind == 1u) {
            G[2] = 0xFFFFu;
            G[4] = 0x08D47468u;
            if (code == 0xFFFFu) {
                call_here(rt, ctx, 0x08B28D34u);
                G[4] = 0x08D4745Cu;
                target = 0x08C4C85Cu;
            }
        } else if (kind == 0u) {
            G[3] = 0x08D40000u;
            G[2] = 0xFFFFu;
            G[4] = 0x08D4745Cu;
            if (code == 0xFFFFu) {
                G[2] = 0x08CD7D50u;
                put(rt, 0x08D4745Cu, G[2]);
                call_here(rt, ctx, 0x08B1FD74u);
                G[4] = 0x08D47468u;
                target = 0x08B28BE0u;
            }
        } else {
            G[3] = 0x08D40000u;
        }
    }
    if (target != 0u) jump(ctx, target);
}
// Runs 0x08B26D0C(self, previous, index) over the `count` 0x10-byte records at self whose first word is
// set; v0 = the last result, or -1 when no record was set.
void func_08B26D94(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; const std::uint32_t s2 = G[18]; const std::uint32_t s3 = G[19]; { GuestFrame frame(ctx, 0x20u); G[3] = 0xFFFFFFFFu; G[19] = G[4]; G[18] = G[5]; if (static_cast<std::int32_t>(G[5]) > 0) { G[16] = G[4]; G[17] = 0u; G[2] = word(rt, G[16]); for (;;) { G[6] = G[17]; G[5] = G[3]; G[17] += 1u; G[4] = G[19]; const std::uint32_t cur = G[2]; G[16] += 0x10u; if (cur != 0u) { call_here(rt, ctx, 0x08B26D0Cu); G[3] = G[2]; } if (G[18] == G[17]) break; G[2] = word(rt, G[16]); } } G[2] = G[3]; } G[16] = s0; G[17] = s1; G[18] = s2; G[19] = s3; }
// Writes the 2-byte header of the object at a0 into a1: byte 0 = 0x78, byte 1 = the row code from
// *(a0+4) (0x40 below 6, 0x80 below 9, 0xC0 from 9, 0 when 0) plus the position within the 31-slot row.
void func_08B27E00(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 value = word(rt, G[4] + 4u);
    u32 row = 0u;
    if (value != 0u) {
        if (static_cast<s32>(value) < 6) {
            row = 0x40u;
        } else if (static_cast<s32>(value) < 9) {
            row = 0x80u;
        } else {
            row = 0xC0u;
        }
    }
    const u32 span = row + 0x7800u;
    const u32 high = static_cast<u32>((static_cast<std::uint64_t>(span) * 0x08421085u) >> 32);
    const u32 quotient = (high + ((span - high) >> 1)) >> 4;
    const u32 remainder = (span - quotient * 31u) & 0xFFu;
    const u32 column = 0x1Fu - remainder;
    if (remainder != 0u) row = (column | row) & 0xFFu;
    G[2] = 0x78u;
    store8(G[5] + 1u, row);
    store8(G[5], G[2]);
}
// Destructor: sets the vtables at +0 and +0xC, destroys the members at +0x1C and +0x14, then drops the
// reference count of the object at +0x10 (releasing it through its virtual at +4 when it reaches 0).
void func_08B38D70(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 s0 = G[16];
    {
        GuestFrame frame(ctx, 0x10u);
        const u32 self = G[4];
        put(rt, self, 0x08CDA928u);
        G[4] = self + 0x1Cu;
        call_here(rt, ctx, 0x08C50CCCu);
        G[4] = self + 0x14u;
        call_here(rt, ctx, 0x08C50CCCu);
        const u32 counted = word(rt, self + 0x10u);
        put(rt, self + 0xCu, 0x08CDA8F8u);
        if (counted != 0u) {
            const u32 references = word(rt, counted + 4u) - 1u;
            put(rt, counted + 4u, references);
            if (references == 0u) {
                const u32 release = word(rt, word(rt, counted) + 4u);
                G[4] = counted;
                call_here(rt, ctx, release);
            }
        }
        G[2] = 0x08CD9428u;
        put(rt, self, G[2]);
    }
    G[16] = s0;
}
// Sets a slot: the virtual at self+0x14 of self's vtable, then 0x08B2CB18(self+0x28, 0xC, 0x10) gives a
// buffer (0x08C52354(buffer, a1) when not null) that goes to 0x08B1FBEC(self+0x2C); then the virtual at
// +0x18 of the vtable.
void func_08B46904(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; const std::uint32_t s2 = G[18]; std::uint32_t target = 0u; { GuestFrame frame(ctx, 0x10u); G[18] = G[4]; G[2] = word(rt, G[4]); G[3] = word(rt, G[2] + 0x14u); G[16] = G[5]; call_here(rt, ctx, G[3]); G[4] = word(rt, G[18] + 0x28u); G[5] = 0xCu; G[6] = 0x10u; call_here(rt, ctx, 0x08B2CB18u); G[17] = G[2]; G[5] = G[16]; G[4] = G[2]; if (G[2] != 0u) call_here(rt, ctx, 0x08C52354u); G[4] = G[18] + 0x2Cu; G[5] = G[17]; call_here(rt, ctx, 0x08B1FBECu); G[2] = word(rt, G[18]); G[4] = G[18]; G[25] = word(rt, G[2] + 0x18u); target = G[25]; } G[16] = s0; G[17] = s1; G[18] = s2; jump(ctx, target); }
// Packs the four (low, high) 16-bit argument pairs into 32-bit words, asks 0x08B59118 for command 0xBFD
// on the graphics state, then hands the four words to 0x08B552EC.
void func_08B55378(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 s0 = G[16];
    const u32 s1 = G[17];
    const u32 s2 = G[18];
    const u32 s3 = G[19];
    const u32 s4 = G[20];
    {
        GuestFrame frame(ctx, 0x20u);
        const u32 first = (G[4] & 0xFFFFu) | (G[5] << 16);
        const u32 second = (G[6] & 0xFFFFu) | (G[7] << 16);
        const u32 third = (G[8] & 0xFFFFu) | (G[9] << 16);
        const u32 fourth = (G[10] & 0xFFFFu) | (G[11] << 16);
        G[4] = 0x08D6CE00u;
        G[5] = 0xBFDu;
        call_here(rt, ctx, 0x08B59118u);
        G[4] = 0x08D6CE00u;
        G[5] = first;
        G[6] = second;
        G[7] = third;
        G[8] = fourth;
    }
    G[16] = s0;
    G[17] = s1;
    G[18] = s2;
    G[19] = s3;
    G[20] = s4;
    jump(ctx, 0x08B552ECu);
}
// Sets the handlers 0x08B785A4 / 1 / 3 / self+0x268 at +0x3C, +0x38, +0x260, +0x264 and registers the
// objects at +4, +8 and +0xC with 0x08B78360 (codes 4, 9 and 0xA); then continues into 0x08B78360.
void func_08B78430(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 s0 = G[16];
    {
        GuestFrame frame(ctx, 0x10u);
        const u32 self = G[4];
        put(rt, self + 0x3Cu, 0x08B785A4u);
        put(rt, self + 0x38u, 1u);
        put(rt, self + 0x260u, 3u);
        put(rt, self + 0x264u, self + 0x268u);
        put(rt, self + 0x25Cu, 0u);
        G[4] = word(rt, self + 4u);
        G[5] = 4u;
        G[6] = 0u;
        G[7] = self;
        call_here(rt, ctx, 0x08B78360u);
        G[4] = word(rt, self + 8u);
        G[5] = 9u;
        G[6] = 1u;
        G[7] = self;
        call_here(rt, ctx, 0x08B78360u);
        G[4] = word(rt, self + 0xCu);
        G[5] = 0xAu;
        G[6] = 2u;
        G[7] = self;
    }
    G[16] = s0;
    jump(ctx, 0x08B78360u);
}
// Multiplies a1 by a2 (64-bit), then runs 0x08B79074(a3, &frame[8]) with frame[0] = a0, frame[4] =
// frame[0x10] = the product's low word, frame[8] = sp and frame[0xC] = 1: on success v0 = the low word
// minus the one it wrote back, divided by a1; otherwise v0 = a2.
void func_08B79618(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 s0 = G[16];
    const u32 s1 = G[17];
    const u32 s2 = G[18];
    const std::int64_t product = static_cast<std::int64_t>(static_cast<s32>(G[6])) * static_cast<s32>(G[5]);
    ctx.lo = static_cast<u32>(product);
    ctx.hi = static_cast<u32>(static_cast<std::uint64_t>(product) >> 32);
    {
        GuestFrame frame(ctx, 0x30u);
        const u32 divisor = G[5];
        const u32 fallback = G[6];
        const u32 low = ctx.lo;
        put(rt, frame.at(0u), G[4]);
        G[4] = G[7];
        G[5] = frame.at(8u);
        G[17] = fallback;
        put(rt, frame.at(0xCu), 1u);
        put(rt, frame.at(8u), G[29]);
        put(rt, frame.at(4u), low);
        put(rt, frame.at(0x10u), low);
        call_here(rt, ctx, 0x08B79074u);
        if (G[2] != 0u) {
            const u32 difference = low - word(rt, frame.at(0x10u));
            if (divisor != 0u) {
                ctx.lo = difference / divisor;
                ctx.hi = difference % divisor;
            }
            G[17] = ctx.lo;
        }
        G[2] = G[17];
    }
    G[16] = s0;
    G[17] = s1;
    G[18] = s2;
}
void func_08B7AD4C(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x10u);
    call_here(rt, ctx, 0x08B796C4u);
    const u32 self = G[2];
    call_here(rt, ctx, 0x08B796C4u);
    const u32 state = G[2];
    const u32 low = word(rt, state + 0xA8u);
    const u32 high = word(rt, state + 0xACu);
    const std::uint64_t product = static_cast<std::uint64_t>(low) * 0x4C957F2Du;
    const u32 product_low = static_cast<u32>(product);
    const u32 product_high = static_cast<u32>(product >> 32);
    const u32 next_low = product_low + 1u;
    const u32 carry = next_low < product_low ? 1u : 0u;
    const u32 accumulated = product_high + low * 0x5851F42Du + high * 0x4C957F2Du;
    const u32 next_high = carry + accumulated;
    put(rt, self + 0xA8u, next_low);
    put(rt, self + 0xACu, next_high);
    G[2] = next_low;
    G[3] = next_high;
    G[4] = carry;
    G[5] = product_high;
    G[6] = accumulated;
    G[7] = 0x4C957F2Du;
    G[8] = low;
    G[9] = high;
    call_here(rt, ctx, 0x08B796C4u);
    G[3] = word(rt, G[2] + 0xACu);
    G[2] = G[3] & 0x7FFFFFFFu;
}
void func_08B81D1C(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    (void)rt;
    const u32 exponent = (G[5] & 0x7FF00000u) + 0xFCC00000u;
    if (static_cast<s32>(exponent) > 0) {
        G[2] = 0u;
        G[3] = exponent;
        return;
    }
    const s32 shift = static_cast<s32>(0u - exponent) >> 20;
    if (shift < 0x14) {
        G[2] = 0u;
        G[3] = 0x80000u >> (static_cast<u32>(shift) & 31u);
        return;
    }
    const u32 n = static_cast<u32>(shift) - 0x14u;
    G[2] = 1u;
    if (static_cast<s32>(n) < 0x1F) G[2] = 1u << (~n & 31u);
    G[3] = 0u;
}
// One step of a 64-bit LCG kept in the object 0x08B796C4 returns (low word +0xA8, high +0xAC):
// state = state * 0x5851F42D4C957F2D + 1. Returns the new high word with bit 31 cleared (v1 keeps the high word).
// Works on the high word a1 alone: e = (a1 & 0x7FF00000) - 0x03400000. e > 0 gives (v0, v1) = (0, e). Otherwise
// n = (-e) >> 20: n < 0x14 gives (0, 0x80000 >> (n & 31)); n >= 0x14 gives (1 << (~(n - 0x14) & 31), 0), or (1, 0)
// when n - 0x14 >= 0x1F.
// Splits the byte range [begin, end) of the buffer at a0: the even part (count = (end - begin) & ~1) is handed to 0x08B79BAC
// with the remaining size at +4 minus end, the tail to 0x08B8A7C0 (frame +0 as its last argument). The size at +4 then
// drops by count, and v0 = begin.
void func_08B8A828(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; const std::uint32_t s2 = G[18]; const std::uint32_t s3 = G[19]; { GuestFrame frame(ctx, 0x30u); G[19] = G[4]; G[18] = G[5]; G[16] = G[6]; G[16] -= G[18]; G[16] &= ~1u; G[17] = word(rt, G[4] + 4u); G[4] = G[5]; G[5] = G[6]; G[17] -= G[6]; G[6] = G[17]; call_here(rt, ctx, 0x08B79BACu); G[5] = word(rt, G[19] + 4u); G[4] = G[17] + G[18]; G[6] = frame.at(0u); call_here(rt, ctx, 0x08B8A7C0u); G[2] = word(rt, G[19] + 4u); G[2] -= G[16]; put(rt, G[19] + 4u, G[2]); G[2] = G[18]; } G[16] = s0; G[17] = s1; G[18] = s2; G[19] = s3; }
// Looks the object's table up through its displacement word (at -0xC from *a0): when a2 + a3 is past it, v0 = -1. Otherwise
// 0x08B8D5D8(*a0 + a2, table end, a1, a3 + a1) gives a pointer, v0 = that minus *a0, and -1 when it is the table end with
// a3 != 0.
void func_08B8D750(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x10u);
    const u32 self = word(rt, G[4]);
    const u32 displacement = word(rt, self - 0xCu);
    const u32 end = self + displacement;
    const u32 a1 = G[5];
    const u32 a2 = G[6];
    const u32 a3 = G[7];
    u32 result = 0xFFFFFFFFu;
    if (!(displacement < a2 + a3)) {
        G[4] = self + a2;
        G[5] = end;
        G[6] = a1;
        G[7] = a3 + a1;
        G[8] = 0x08B8D5C4u; // the comparison the search calls
        G[2] = 0u;
        call_here(rt, ctx, 0x08B8D5D8u);
        result = G[2] - self;
        if (end == G[2] && a3 != 0u) result = 0xFFFFFFFFu;
    }
    G[2] = result;
}
// Releases the two owned pointers of the object at a1 (each through 0x08B61FC0 when not null), clearing its slots, then
// tail-calls the base destructor 0x08B64654(a1). A null object returns at once.
void func_08BB8C5C(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    bool tail = false;
    {
        GuestFrame frame(ctx, 0x10u);
        const u32 self = G[5];
        if (self != 0u) {
            const u32 first = word(rt, self + 8u);
            G[2] = first;
            G[4] = first;
            if (first != 0u) call_here(rt, ctx, 0x08B61FC0u);
            put(rt, self + 0xCu, 0u);
            const u32 second = word(rt, self);
            put(rt, self + 8u, 0u);
            G[2] = second;
            G[4] = second;
            if (second != 0u) call_here(rt, ctx, 0x08B61FC0u);
            put(rt, self, 0u);
            G[4] = self;
            put(rt, self + 4u, 0u);
            tail = true;
        }
    }
    if (tail) jump(ctx, 0x08B64654u);
}
// Destructor-like: sets the vtable 0x08CC40C0, tears down the member at +0x10 (0x08BBB838 fills a scratch slot, then
// 0x08B35254 releases its result when not null), then the member at +4 (0x08BBBA34, then 0x08B35254), and finally sets
// the vtable 0x08CC4040. Returns 0x08CC4040.
void func_08BBBD1C(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 self = G[4];
    {
        GuestFrame frame(ctx, 0x20u);
        G[6] = frame.at(1u);
        G[4] = word(rt, self + 0x10u);
        G[5] = word(rt, self + 0x14u);
        G[2] = 0x08CC40C0u;
        put(rt, self, G[2]);
        call_here(rt, ctx, 0x08BBB838u);
        const u32 first = word(rt, self + 0x10u);
        G[2] = first;
        G[4] = first;
        if (first != 0u) call_here(rt, ctx, 0x08B35254u);
        G[4] = word(rt, self + 4u);
        G[5] = word(rt, self + 8u);
        G[6] = frame.at(0u);
        call_here(rt, ctx, 0x08BBBA34u);
        const u32 second = word(rt, self + 4u);
        G[2] = second;
        G[4] = second;
        if (second != 0u) call_here(rt, ctx, 0x08B35254u);
        G[2] = 0x08CC4040u;
        put(rt, self, G[2]);
    }
}
// Copy-constructs the records from the source (a2) into the array from a0 up to a1, 0x14 bytes apiece: each goes through
// 0x08B957D8(dest, source) and 0x08BBECF0(dest + 4, source + 4), then the source word at +0x10 is stored at dest +0x10.
void func_08BBEED0(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; const std::uint32_t s2 = G[18]; const std::uint32_t s3 = G[19]; const std::uint32_t s4 = G[20]; { GuestFrame frame(ctx, 0x20u); G[20] = G[5]; G[17] = G[6]; if (G[5] != G[4]) { G[16] = G[4]; G[18] = G[4]; G[19] = G[6] + 4u; do { G[4] = G[16]; G[5] = G[17]; call_here(rt, ctx, 0x08B957D8u); G[4] = G[16] + 4u; G[5] = G[19]; call_here(rt, ctx, 0x08BBECF0u); G[3] = word(rt, G[17] + 0x10u); put(rt, G[16] + 0x10u, G[3]); G[16] = G[18] + 0x14u; G[18] = G[16]; } while (G[20] != G[16]); } } G[16] = s0; G[17] = s1; G[18] = s2; G[19] = s3; G[20] = s4; }
// The pointer at a1 names an array of a2 elements: 0x08BD5B3C runs first, then 0x08BD5B54(a0, element) for each element
// in turn when the array is not null and a2 != 0. v0 is the array pointer, or the last call's result.
void func_08BD5B6C(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 target = G[4];
    const u32 slot = G[5];
    const u32 count = G[6];
    GuestFrame frame(ctx, 0x20u);
    call_here(rt, ctx, 0x08BD5B3Cu);
    G[2] = word(rt, slot);
    if (G[2] != 0u && count != 0u) {
        u32 index = 0u;
        for (;;) {
            G[5] = G[2] + (index << 2);
            ++index;
            G[4] = target;
            call_here(rt, ctx, 0x08BD5B54u);
            if (count == index) break;
            G[2] = word(rt, slot);
        }
    }
}
// Appends a float to the vector at a0 (begin +0, end +4, capacity +8) when the value at a1 is at the end and there is room,
// storing *a2 there; otherwise 0x08C13880 grows it. v0 = the element at index (a1 - begin) / 4 of the new begin.
void func_08C139E8(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x10u);
    const u32 self = G[4];
    const u32 position = G[5];
    u32 begin = word(rt, self);
    u32 end = word(rt, self + 4u);
    const u32 capacity = word(rt, self + 8u);
    const u32 offset = position - begin;
    const u32 index = static_cast<u32>(static_cast<s32>(offset) >> 2);
    if (end != capacity && end == position) {
        u32 new_end = end + 4u;
        if (end != 0u) {
            ctx.fpr[0] = float_at(rt, G[6]);
            put_float(rt, end, ctx.fpr[0]);
            end = word(rt, self + 4u);
            begin = word(rt, self);
            new_end = end + 4u;
        }
        put(rt, self + 4u, new_end);
    } else {
        G[2] = offset;
        G[3] = capacity;
        G[7] = end;
        G[9] = begin;
        call_here(rt, ctx, 0x08C13880u);
        begin = word(rt, self);
    }
    G[2] = begin + (index << 2);
}
// The same vector append as 0x08C139E8 for a value copied by 0x08A76ABC(end, a2) at the end; the grow path is 0x08B8A03C.
// v0 = the element at index (a1 - begin) / 4 of the new begin.
void func_08C2F2E4(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x10u);
    const u32 self = G[4];
    const u32 position = G[5];
    const u32 value = G[6];
    u32 begin = word(rt, self);
    u32 end = word(rt, self + 4u);
    const u32 capacity = word(rt, self + 8u);
    const u32 offset = position - begin;
    const u32 index = static_cast<u32>(static_cast<s32>(offset) >> 2);
    if (end != capacity && end == position) {
        G[4] = end;
        G[5] = value;
        G[2] = end + 4u;
        G[3] = capacity;
        G[7] = end;
        G[9] = begin;
        if (end != 0u) {
            call_here(rt, ctx, 0x08A76ABCu);
            end = word(rt, self + 4u);
            begin = word(rt, self);
            G[2] = end + 4u;
        }
        put(rt, self + 4u, G[2]);
    } else {
        G[2] = offset;
        G[3] = capacity;
        G[7] = end;
        G[9] = begin;
        call_here(rt, ctx, 0x08B8A03Cu);
        begin = word(rt, self);
    }
    G[2] = begin + (index << 2);
}
// Calls the virtual at +0x18 of the member at +0x78 of the (base-adjusted) object with the member as this; when it returns
// -1 the object is released through 0x08C54CFC(this, flags | 1). Returns the object (v0).
void func_08C70238(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 self = G[4];
    GuestFrame frame(ctx, 0x10u);
    const u32 base = self + word(rt, word(rt, self) - 0xCu);
    const u32 member = word(rt, base + 0x78u);
    G[2] = self;
    if (member != 0u) {
        G[4] = member;
        G[3] = word(rt, member);
        const u32 result = call_indirect(rt, ctx, word(rt, G[3] + 0x18u), {});
        G[3] = 0xFFFFFFFFu;
        if (result == 0xFFFFFFFFu) {
            G[2] = word(rt, self);
            G[4] = self + word(rt, G[2] - 0xCu);
            G[5] = word(rt, G[4] + 0x14u) | 1u;
            call_here(rt, ctx, 0x08C54CFCu);
        }
    }
    G[2] = self;
}
// Constructor of the object at a0 (its member at +4): 0x08B65660(member), then the vtables 0x08CDBDA8 (member) and
// 0x08CDBD94 (self), the member's fields at +0x70..+0x84 cleared, and 0x08C54A7C(member, a1).
void func_08C708E8(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x10u);
    const u32 self = G[4];
    const u32 member = self + 4u;
    const u32 value = G[5];
    G[4] = member;
    call_here(rt, ctx, 0x08B65660u);
    put(rt, self + 4u, 0x08CDBDA8u);
    store8(member + 0x74u, 0u);
    put(rt, self, 0x08CDBD94u);
    put(rt, member + 0x70u, 0u);
    store8(member + 0x75u, 0u);
    put(rt, member + 0x78u, 0u);
    put(rt, member + 0x7Cu, 0u);
    put(rt, member + 0x80u, 0u);
    put(rt, member + 0x84u, 0u);
    G[2] = 0x08CDBD94u;
    G[4] = member;
    G[5] = value;
    call_here(rt, ctx, 0x08C54A7Cu);
}
// Constructor of the object at a0: its vtable becomes 0x08D77498 + 0xC; then 0x08C75840(self, word(source vtable - 0xC) + 1),
// 0x08C7598C(self, sign-extended byte a1, 1) and 0x08C75D90(self, source). Returns self.
void func_08C76488(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x30u);
    const u32 self = G[4];
    const u32 flag = sext(G[5] & 0xFFu, 8);
    const u32 source = G[6];
    put(rt, self, 0x08D77498u + 0xCu);
    G[2] = word(rt, source);
    G[5] = word(rt, G[2] - 0xCu) + 1u;
    G[4] = self;
    call_here(rt, ctx, 0x08C75840u);
    G[4] = self;
    G[6] = flag;
    G[5] = 1u;
    call_here(rt, ctx, 0x08C7598Cu);
    G[4] = self;
    G[5] = source;
    call_here(rt, ctx, 0x08C75D90u);
    G[2] = self;
}
// Constructor of the object at a0: vtable 0x08CDC374 at +0, 0x08CDC388 at +0xA8; 0x08C786B4(self + 4); the base table
// 0x08CDC358 gives a vtable (stored at +0), a payload (stored at +offset, the offset read from that vtable's -0xC) and
// the 0x08CDB088 vtable at +0xA8; 0x08B6543C(self + 0xA8), then the tail call 0x08B64654(self).
void func_08C79FA4(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; { GuestFrame frame(ctx, 0x10u); G[2] = 0x08CDC374u; G[17] = G[4]; put(rt, G[4], G[2]); G[2] = 0x08CDC388u; put(rt, G[17] + 0xA8u, G[2]); G[4] = G[4] + 4u; call_here(rt, ctx, 0x08C786B4u); G[2] = 0x08CDC358u; G[4] = word(rt, G[2] + 4u); G[5] = word(rt, G[2] + 8u); G[3] = word(rt, G[4] - 0xCu); G[2] = 0x08CDB088u; put(rt, G[17], G[4]); G[3] = G[17] + G[3]; G[4] = G[17] + 0xA8u; put(rt, G[3], G[5]); put(rt, G[17] + 0xA8u, G[2]); call_here(rt, ctx, 0x08B6543Cu); G[4] = G[17]; } G[16] = s0; G[17] = s1; jump(ctx, 0x08B64654u); }

#undef G
#undef load8
#undef load16
#undef store8
#undef store16

} // namespace hot_batch_197
} // namespace gt::game

#define HOT197(address, name, kind) GT_DECOMP(address, gt::game::hot_batch_197::name, gt::ReturnKind::kind)
HOT197(0x0899FCE8u, func_0899FCE8, Word);
HOT197(0x089A7C00u, func_089A7C00, Word);
HOT197(0x089A7E7Cu, func_089A7E7C, Word);
HOT197(0x089A7EFCu, func_089A7EFC, Word);
HOT197(0x089A8144u, func_089A8144, Word);
HOT197(0x089B7988u, func_089B7988, Word);
// HOT197(0x08A611C0u, func_08A611C0, Word);  // no comparable synthetic case yet
// HOT197(0x08A9922Cu, func_08A9922C, Word);  // no comparable synthetic case yet
// HOT197(0x08A992ACu, func_08A992AC, Word);  // no comparable synthetic case yet
HOT197(0x089AB9FCu, func_089AB9FC, Word);
HOT197(0x089CF2B0u, func_089CF2B0, Word);
HOT197(0x089E6FA0u, func_089E6FA0, Word);
// HOT197(0x0896DCD4u, func_0896DCD4, Word);  // no comparable synthetic case yet
// HOT197(0x089740A4u, func_089740A4, Word);  // no comparable synthetic case yet
// HOT197(0x089FFCDCu, func_089FFCDC, Word);  // no comparable synthetic case yet
HOT197(0x08837A6Cu, func_08837A6C, Word);
HOT197(0x08837AECu, func_08837AEC, Word);
HOT197(0x08837B6Cu, func_08837B6C, Word);
HOT197(0x08C5A09Cu, func_08C5A09C, Word);
HOT197(0x08C5A130u, func_08C5A130, Word);
// HOT197(0x08BE6CC4u, func_08BE6CC4, Word);  // no comparable synthetic case yet
// HOT197(0x08BF4C70u, func_08BF4C70, Word);  // no comparable synthetic case yet
HOT197(0x08BC3A40u, func_08BC3A40, Word);
HOT197(0x08BC3BC0u, func_08BC3BC0, Word);
HOT197(0x08BBE850u, func_08BBE850, Word);
HOT197(0x08BBEFC8u, func_08BBEFC8, Word);
HOT197(0x08BA51C0u, func_08BA51C0, Word);
// HOT197(0x08BB1324u, func_08BB1324, Word);  // no comparable synthetic case yet
HOT197(0x08B858C8u, func_08B858C8, Word);
// HOT197(0x08B89E7Cu, func_08B89E7C, Word);  // no comparable synthetic case yet
HOT197(0x08ADE328u, func_08ADE328, Word);
HOT197(0x08ADE4ACu, func_08ADE4AC, Word);
// HOT197(0x08ACBF70u, func_08ACBF70, Word);  // no comparable synthetic case yet
// HOT197(0x08ACBFF0u, func_08ACBFF0, Word);  // no comparable synthetic case yet
// HOT197(0x08AC4850u, func_08AC4850, Word);  // no comparable synthetic case yet
// HOT197(0x08AC7E5Cu, func_08AC7E5C, Word);  // no comparable synthetic case yet
// HOT197(0x08A6071Cu, func_08A6071C, Word);  // no comparable synthetic case yet
// HOT197(0x08A86748u, func_08A86748, Word);  // no comparable synthetic case yet
// HOT197(0x08A4163Cu, func_08A4163C, Word);  // no comparable synthetic case yet
// HOT197(0x08A417A4u, func_08A417A4, Word);  // no comparable synthetic case yet
HOT197(0x08974618u, func_08974618, Word);
HOT197(0x08974698u, func_08974698, Word);
// HOT197(0x089FDC8Cu, func_089FDC8C, Word);  // no comparable synthetic case yet
// HOT197(0x08A39C4Cu, func_08A39C4C, Word);  // no comparable synthetic case yet
HOT197(0x0883A3DCu, func_0883A3DC, DoubleWord);
HOT197(0x0885F66Cu, func_0885F66C, Word);
// HOT197(0x08864A74u, func_08864A74, Word);  // no comparable synthetic case yet
// HOT197(0x0886EC54u, func_0886EC54, Word);  // no comparable synthetic case yet
HOT197(0x088728C0u, func_088728C0, Word);
// HOT197(0x08879990u, func_08879990, Word);  // no comparable synthetic case yet
// HOT197(0x0888B360u, func_0888B360, Word);  // no comparable synthetic case yet
HOT197(0x08891E78u, func_08891E78, Word);
// HOT197(0x0889D6B8u, func_0889D6B8, Word);  // no comparable synthetic case yet
HOT197(0x088B6AC8u, func_088B6AC8, Word);
HOT197(0x088C9544u, func_088C9544, Word);
HOT197(0x088D69D0u, func_088D69D0, Word);
HOT197(0x088D7560u, func_088D7560, Word);
HOT197(0x088D80D4u, func_088D80D4, Word);
HOT197(0x088D9B1Cu, func_088D9B1C, Word);
HOT197(0x088D9D50u, func_088D9D50, Word);
HOT197(0x088DA0CCu, func_088DA0CC, Word);
HOT197(0x088E5B9Cu, func_088E5B9C, Word);
HOT197(0x088EB644u, func_088EB644, Word);
HOT197(0x088ED374u, func_088ED374, Word);
HOT197(0x088EF2C4u, func_088EF2C4, Word);
HOT197(0x088F6678u, func_088F6678, Word);
HOT197(0x088F8804u, func_088F8804, Word);
HOT197(0x088FA58Cu, func_088FA58C, Word);
// HOT197(0x08918068u, func_08918068, Word);  // no comparable synthetic case yet
HOT197(0x0891FDE8u, func_0891FDE8, Word);
HOT197(0x089261BCu, func_089261BC, Word);
HOT197(0x08930888u, func_08930888, Word);
HOT197(0x08934120u, func_08934120, Word);
HOT197(0x08935EC4u, func_08935EC4, Word);
HOT197(0x08938DC8u, func_08938DC8, Word);
HOT197(0x0894052Cu, func_0894052C, Word);
HOT197(0x0894A0DCu, func_0894A0DC, Float);
// HOT197(0x08991E44u, func_08991E44, Word);  // no comparable synthetic case yet
HOT197(0x0899D540u, func_0899D540, Word);
HOT197(0x089AC020u, func_089AC020, Word);
// HOT197(0x089B22A4u, func_089B22A4, Word);  // no comparable synthetic case yet
HOT197(0x089BF86Cu, func_089BF86C, Word);
HOT197(0x089C36D4u, func_089C36D4, Word);
HOT197(0x089D503Cu, func_089D503C, Word);
HOT197(0x089D549Cu, func_089D549C, Word);
HOT197(0x08A0C0A4u, func_08A0C0A4, Word);
HOT197(0x08A0C500u, func_08A0C500, Word);
// HOT197(0x089C3A14u, func_089C3A14, Word);  // no comparable synthetic case yet
HOT197(0x089D8CB0u, func_089D8CB0, Word);
HOT197(0x089E716Cu, func_089E716C, Word);
HOT197(0x089F10A0u, func_089F10A0, Word);
// HOT197(0x089F13E8u, func_089F13E8, Word);  // no comparable synthetic case yet
HOT197(0x089F9E54u, func_089F9E54, Word);
HOT197(0x08A102D8u, func_08A102D8, Word);
// HOT197(0x08A1369Cu, func_08A1369C, Word);  // no comparable synthetic case yet
HOT197(0x08A2F530u, func_08A2F530, Word);
// HOT197(0x08A3B160u, func_08A3B160, Word);  // no comparable synthetic case yet
// HOT197(0x08A3F9D8u, func_08A3F9D8, Word);  // no comparable synthetic case yet
// HOT197(0x08A3FA58u, func_08A3FA58, Word);  // no comparable synthetic case yet
// HOT197(0x08A3FC30u, func_08A3FC30, Word);  // no comparable synthetic case yet
HOT197(0x08A4DC8Cu, func_08A4DC8C, Word);
// HOT197(0x08A5FCE8u, func_08A5FCE8, Word);  // no comparable synthetic case yet
// HOT197(0x08A5FD68u, func_08A5FD68, Word);  // no comparable synthetic case yet
// HOT197(0x08A601ECu, func_08A601EC, Word);  // no comparable synthetic case yet
// HOT197(0x08A602F0u, func_08A602F0, Word);  // no comparable synthetic case yet
// HOT197(0x08A6079Cu, func_08A6079C, Word);  // no comparable synthetic case yet
// HOT197(0x08A6081Cu, func_08A6081C, Word);  // no comparable synthetic case yet
// HOT197(0x08A735A8u, func_08A735A8, Word);  // no comparable synthetic case yet
HOT197(0x08A69CBCu, func_08A69CBC, Word);
HOT197(0x08A6AFBCu, func_08A6AFBC, Word);
HOT197(0x08A71214u, func_08A71214, Word);
// HOT197(0x08A73628u, func_08A73628, Word);  // no comparable synthetic case yet
// HOT197(0x08A73A4Cu, func_08A73A4C, Word);  // no comparable synthetic case yet
// HOT197(0x08A73B50u, func_08A73B50, Word);  // no comparable synthetic case yet
// HOT197(0x08A73E84u, func_08A73E84, Word);  // no comparable synthetic case yet
// HOT197(0x08A73F04u, func_08A73F04, Word);  // no comparable synthetic case yet
// HOT197(0x08A73F84u, func_08A73F84, Word);  // no comparable synthetic case yet
// HOT197(0x08A74004u, func_08A74004, Word);  // no comparable synthetic case yet
// HOT197(0x08A74084u, func_08A74084, Word);  // no comparable synthetic case yet
// HOT197(0x08A7CA54u, func_08A7CA54, Word);  // no comparable synthetic case yet
// HOT197(0x08A86848u, func_08A86848, Word);  // no comparable synthetic case yet
HOT197(0x08A9631Cu, func_08A9631C, Word);
// HOT197(0x08A9639Cu, func_08A9639C, Word);  // no comparable synthetic case yet
// HOT197(0x08A967C0u, func_08A967C0, Word);  // no comparable synthetic case yet
HOT197(0x08A968C4u, func_08A968C4, Word);
HOT197(0x08A96BF8u, func_08A96BF8, Word);
HOT197(0x08A96C78u, func_08A96C78, Word);
// HOT197(0x08A96CF8u, func_08A96CF8, Word);  // no comparable synthetic case yet
// HOT197(0x08A96D78u, func_08A96D78, Word);  // no comparable synthetic case yet
// HOT197(0x08A96DF8u, func_08A96DF8, Word);  // no comparable synthetic case yet
// HOT197(0x08AB0488u, func_08AB0488, Word);  // no comparable synthetic case yet
// HOT197(0x08AB0508u, func_08AB0508, Word);  // no comparable synthetic case yet
// HOT197(0x08AB092Cu, func_08AB092C, Word);  // no comparable synthetic case yet
// HOT197(0x08AB0A30u, func_08AB0A30, Word);  // no comparable synthetic case yet
// HOT197(0x08AB0D64u, func_08AB0D64, Word);  // no comparable synthetic case yet
// HOT197(0x08AB0DE4u, func_08AB0DE4, Word);  // no comparable synthetic case yet
// HOT197(0x08AB0E64u, func_08AB0E64, Word);  // no comparable synthetic case yet
// HOT197(0x08AB0EE4u, func_08AB0EE4, Word);  // no comparable synthetic case yet
// HOT197(0x08AB0F64u, func_08AB0F64, Word);  // no comparable synthetic case yet
HOT197(0x08AB1C0Cu, func_08AB1C0C, Word);
// HOT197(0x08AB1C8Cu, func_08AB1C8C, Word);  // no comparable synthetic case yet
// HOT197(0x08AB20D8u, func_08AB20D8, Word);  // no comparable synthetic case yet
// HOT197(0x08AB21DCu, func_08AB21DC, Word);  // no comparable synthetic case yet
// HOT197(0x08AB2510u, func_08AB2510, Word);  // no comparable synthetic case yet
// HOT197(0x08AB2590u, func_08AB2590, Word);  // no comparable synthetic case yet
// HOT197(0x08AB2610u, func_08AB2610, Word);  // no comparable synthetic case yet
// HOT197(0x08AB2690u, func_08AB2690, Word);  // no comparable synthetic case yet
// HOT197(0x08AB2710u, func_08AB2710, Word);  // no comparable synthetic case yet
HOT197(0x08A89448u, func_08A89448, Word);
// HOT197(0x08AA65E4u, func_08AA65E4, Word);  // no comparable synthetic case yet
HOT197(0x08AB6A50u, func_08AB6A50, DoubleWord);
HOT197(0x08AC2D6Cu, func_08AC2D6C, Word);
HOT197(0x08AC3570u, func_08AC3570, Word);
// HOT197(0x08AC7488u, func_08AC7488, Word);  // no comparable synthetic case yet
HOT197(0x08ACE6E0u, func_08ACE6E0, Word);
HOT197(0x08AD3CFCu, func_08AD3CFC, Word);
HOT197(0x08AD56ACu, func_08AD56AC, Word);
HOT197(0x08ADFEA0u, func_08ADFEA0, Word);
HOT197(0x08AE6920u, func_08AE6920, Word);
HOT197(0x08AE6DCCu, func_08AE6DCC, Word);
HOT197(0x08B087C0u, func_08B087C0, Word);
HOT197(0x08B113B4u, func_08B113B4, Word);
HOT197(0x08B1171Cu, func_08B1171C, Word);
// HOT197(0x08B26D94u, func_08B26D94, Word);  // no comparable synthetic case yet
HOT197(0x08B27E00u, func_08B27E00, Word);
HOT197(0x08B38D70u, func_08B38D70, Word);
// HOT197(0x08B46904u, func_08B46904, Word);  // no comparable synthetic case yet
HOT197(0x08B55378u, func_08B55378, Word);
HOT197(0x08B78430u, func_08B78430, Word);
HOT197(0x08B79618u, func_08B79618, Word);
HOT197(0x08B7AD4Cu, func_08B7AD4C, Word);
HOT197(0x08B81D1Cu, func_08B81D1C, DoubleWord);
// HOT197(0x08B8A828u, func_08B8A828, Word);  // no comparable synthetic case yet
HOT197(0x08B8D750u, func_08B8D750, Word);
HOT197(0x08BB8C5Cu, func_08BB8C5C, Word);
HOT197(0x08BBBD1Cu, func_08BBBD1C, Word);
HOT197(0x08BBEED0u, func_08BBEED0, Word);
HOT197(0x08BD5B6Cu, func_08BD5B6C, Word);
HOT197(0x08C139E8u, func_08C139E8, Word);
HOT197(0x08C2F2E4u, func_08C2F2E4, Word);
HOT197(0x08C70238u, func_08C70238, Word);
HOT197(0x08C708E8u, func_08C708E8, Word);
HOT197(0x08C76488u, func_08C76488, Word);
// HOT197(0x08C79FA4u, func_08C79FA4, Word);  // no comparable synthetic case yet
